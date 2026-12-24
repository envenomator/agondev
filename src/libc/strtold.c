#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

/* Keep more than the 768 significant decimal digits needed to distinguish
   binary64 rounding boundaries. For nontrivial exponents the largest
   denominator is 10^1123. 480 bytes also leave space for normalization. */
typedef struct { int n; unsigned char v[480]; } Integer;
typedef union { long double value; uint64_t bits; } WideNumber;

static void append(Integer *a, int base, int carry)
{
    for (int i=0;i<a->n;i++) {
        carry += a->v[i]*base;
        a->v[i] = carry;
        carry >>= 8;
    }
    if (carry) a->v[a->n++] = carry;
}

static int compare(const Integer *a, const Integer *b)
{
    if (a->n != b->n) return a->n - b->n;
    for (int i=a->n-1;i>=0;i--)
        if (a->v[i]!=b->v[i]) return a->v[i]-b->v[i];
    return 0;
}

static void subtract(Integer *a,const Integer *b)
{
    int borrow=0;
    for (int i=0;i<a->n;i++) {
        int d=a->v[i]-borrow-(i<b->n ? b->v[i] : 0);
        a->v[i]=d;
        borrow=d<0;
    }
    while (a->n && !a->v[a->n-1]) --a->n;
}

static long double range_error(int overflow)
{
    errno=ERANGE;
    return overflow ? HUGE_VALL : 0;
}

static long double convert(Integer *a,int digits,long scale,int hex,int sticky)
{
    Integer b;
    b.n=1;
    b.v[0]=1;
    if (!a->n) return 0;
    int e=0;
    if (hex) {
        if (scale+4*digits>1028) return range_error(1);
        if (scale+4*digits< -1074) return range_error(0);
        e=(int)scale;
    } else {
        if (scale+digits>309) return range_error(1);
        if (scale+digits< -323) return range_error(0);
        while (scale>0) { append(a,10,0); --scale; }
        while (scale<0) { append(&b,10,0); ++scale; }
    }
    /* Normalize a/b to [1,2). */
    if (compare(a,&b)<0) {
        do { append(a,2,0); --e; } while (compare(a,&b)<0);
    } else {
        do { append(&b,2,0); ++e; } while (compare(a,&b)>=0);
        append(a,2,0);
        --e;
    }
    if (e>1023) return range_error(1);
    if (e< -1075) return range_error(0);
    int keep=e< -1022 ? e+1075 : 53;
    uint64_t sig=0;
    for (int i=0;i<keep;i++) {
        sig <<= 1;
        if (compare(a,&b)>=0) { subtract(a,&b); ++sig; }
        append(a,2,0);
    }
    int guard=compare(a,&b);
    if (guard>0 || (!guard && (sticky || (sig&1)))) ++sig;
    if (e>=-1022) sig += (uint64_t)(e+1022)<<52;
    if (sig>=0x7ff0000000000000ULL || sig<0x0010000000000000ULL) errno=ERANGE;
    return (WideNumber){.bits=sig}.value;
}

static int hex_digit(int c)
{
    c=tolower((unsigned char)c);
    return (c>='0' && c<='9') || (c>='a' && c<='f');
}

static int starts(const char *p,const char *s)
{
    while (*s) if (tolower((unsigned char)*p++)!=*s++) return 0;
    return 1;
}

long double strtold(const char *start,char **end)
{
    const char *p=start;
    if (end) *end=(char *)start;
    while (isspace((unsigned char)*p)) ++p;
    int neg=*p=='-';
    if (neg || *p=='+') ++p;
    long double result;
    if (starts(p,"inf")) {
        p+=3;
        if (starts(p,"inity")) p+=5;
        result=HUGE_VALL;
    } else if (starts(p,"nan")) {
        p+=3;
        if (*p=='(') {
            const char *q=p+1;
            while (isalnum((unsigned char)*q) || *q=='_') ++q;
            if (*q==')') p=q+1;
        }
        result=__builtin_nanl("");
    } else {
        Integer a;
        a.n=0;
        int hex=p[0]=='0' && (p[1]=='x' || p[1]=='X') && (hex_digit((unsigned char)p[2]) ||
                    (p[2]=='.' && hex_digit((unsigned char)p[3])));
        if (hex) p+=2;
        long scale=0;
        int point=0,digits=0,any=0,sticky=0;
        for (;;++p) {
            if (*p=='.' && !point) { point=1; continue; }
            int c=tolower((unsigned char)*p);
            if (!(hex ? hex_digit(c) : isdigit(c))) break;
            int d=c<='9' ? c-'0' : c-'a'+10;
            any=1;
            scale-=point;
            if (!digits && !d) continue;
            if (digits<(hex ? 300 : 800)) {
                append(&a,hex ? 16 : 10,d);
                ++digits;
            } else {
                ++scale;
                sticky|=d;
            }
        }
        if (!any) return 0;
        if (hex) scale*=4;
        if (tolower((unsigned char)*p)==(hex ? 'p' : 'e')) {
            const char *q=p+1;
            int minus=*q=='-';
            if (minus || *q=='+') ++q;
            if (isdigit((unsigned char)*q)) {
                long n=0;
                do {
                    if (n<100000000L) n=n*10+(*q-'0');
                    ++q;
                } while (isdigit((unsigned char)*q));
                scale+=minus ? -n : n;
                p=q;
            }
        }
        result=convert(&a,digits,scale,hex,sticky);
    }
    if (end) *end=(char *)p;
    return neg ? -result : result;
}

double strtod(const char *,char **) __attribute__((alias("strtold")));
