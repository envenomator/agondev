/* Private nanoprintf conversion for the Agon binary32 and binary64 ABIs.
   Work in little-endian bytes so the formatter needs no FP runtime calls. */
static int npf_scale(unsigned char *d,int n,int multiplier,int carry)
{
    for (int i=0;i<n;++i) {
        carry+=d[i]*multiplier;
        d[i]=carry%10;
        carry/=10;
    }
    while (carry) {
        d[n++]=carry%10;
        carry/=10;
    }
    return n;
}

static int npf_exponent(char *out,int e,int digits)
{
    int n=0;
    out[n++]=e<0 ? '-' : '+';
    if (e<0) e=-e;
    if (e>=1000) out[n++]='0'+e/1000;
    if (e>=100) out[n++]='0'+e/100%10;
    if (e>=10 || digits==2) out[n++]='0'+e/10%10;
    out[n++]='0'+e%10;
    return n;
}

static int npf_ftoa_rev(char *buf,const npf_format_spec_t *spec,
                        unsigned char *v,int bytes,char *sign)
{
    int wide=bytes==8;
    int bits=wide ? 52 : 23;
    int bias=wide ? 1023 : 127;
    int p=spec->prec, adjust=spec->case_adjust;
    int alt=spec->alt_form;
    int n=0;
    *sign=(v[bytes-1]&128) ? '-' : spec->prepend;
    v[bytes-1]&=127;
    int ex=wide ? v[7]*16+(v[6]>>4) : v[3]*2+(v[2]>>7);
    v[bytes-1]=0;
    v[bytes-2]&=wide ? 15 : 127;
    int nonzero=0;
    for (int i=0;i<bytes;i++) nonzero|=v[i];
    if (ex==2*bias+1 || p>36 || p<0) {
        const char *s=ex==2*bias+1 ? (nonzero ? "NAN" : "FNI") : "RRE";
        for (int i=0;i<3;i++) buf[i]=s[i]+adjust;
        return -3;
    }
    int e=(ex ? ex : 1)-bias;
    if (ex) v[bits/8]|=1<<(bits%8);
    else if (!nonzero) e=0;

    if (spec->conv_spec==NPF_FMT_SPEC_CONV_FLOAT_HEX) {
        unsigned char h[38]={0};
        for (int i=0;i<=bits;i++) {
            int k=bits-i;
            if (v[k/8]&(1<<(k%8))) h[(i+3)/4]|=1<<((-i)&3);
        }
        if (spec->prec_opt==NPF_FMT_SPEC_OPT_NONE) {
            p=(bits+3)/4;
            while (p && !h[p]) --p;
        } else if (p<13) {
            int tail=h[p]&1;
            for (int i=p+2;i<=13;i++) tail|=h[i];
            if (h[p+1]>8 || (h[p+1]==8 && tail)) {
                for (int i=p;i>=0 && ++h[i]==16;i--) h[i]=0;
            }
        }
        buf[n++]='0';
        buf[n++]='X'+adjust;
        for (int i=0;i<=p;i++) {
            buf[n++]=h[i]<10 ? '0'+h[i] : 'A'+adjust+h[i]-10;
            if (!i && (p || alt)) buf[n++]='.';
        }
        buf[n++]='P'+adjust;
        n+=npf_exponent(buf+n,e,1);
    } else {
        /* m * 2^-k = (m * 5^k) * 10^-k. Binary64 requires at most
           768 significant digits. Strip powers of two first. */
        unsigned char d[770];
        int low=0,len=0;
        while (low<=bits && !(v[low/8]&(1<<(low%8)))) ++low;
        if (low>bits) { d[0]=0; len=1; e=0; }
        else {
            for (int i=bits;i>=low;--i)
                len=npf_scale(d,len,2,(v[i/8]>>(i%8))&1);
            int shift=e-bits+low;
            int scale=shift<0 ? -shift : 0;
            while (shift>=12) { len=npf_scale(d,len,4096,0); shift-=12; }
            while (shift>0) { len=npf_scale(d,len,2,0); --shift; }
            while (shift<=-5) { len=npf_scale(d,len,3125,0); shift+=5; }
            while (shift<0) { len=npf_scale(d,len,5,0); ++shift; }
            e=len-1-scale;
        }
        int general=spec->conv_spec==NPF_FMT_SPEC_CONV_FLOAT_SHORTEST;
        int science=spec->conv_spec==NPF_FMT_SPEC_CONV_FLOAT_SCI;
        if (general && !p) p=1;
        int keep=general ? p : science ? p+1 : p+1+e;
        int discard=len-keep;
        if (discard>0 && discard<=len) {
            int tail=discard<len ? d[discard]&1 : 0;
            for (int i=0;i<discard-1;i++) tail|=d[i];
            if (d[discard-1]>5 || (d[discard-1]==5 && tail)) {
                int i=discard;
                while (i<len && d[i]==9) d[i++]=0;
                if (i==len) { d[len++]=1; ++e; }
                else ++d[i];
            }
            for (int i=0;i<discard;i++) d[i]=0;
        } else if (discard>len) { d[0]=0; len=1; e=0; }
        if (general) {
            science=e< -4 || e>=p;
            p-=science ? 1 : e+1;
        }
        int point=science ? 0 : e;
        for (int i=point>0 ? point : 0;i>=-p;i--) {
            int j=len-1-point+i;
            buf[n++]='0'+((j>=0 && j<len) ? d[j] : 0);
            if (!i && (p || alt)) buf[n++]='.';
        }
        if (general && !alt && p) {
            while (buf[n-1]=='0') --n;
            if (buf[n-1]=='.') --n;
        }
        if (science) {
            buf[n++]='E'+adjust;
            n+=npf_exponent(buf+n,e,2);
        }
    }
    for (int i=0;i<n/2;i++) {
        char c=buf[i];
        buf[i]=buf[n-i-1];
        buf[n-i-1]=c;
    }
    return n;
}
