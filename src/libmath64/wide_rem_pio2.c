/* @(#)e_rem_pio2.c 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 *
 */

/* rem_pio2(x,y)
 *
 * return the remainder of x rem pi/2 in y[0]+y[1]
 * use __kernel_rem_pio2()
 */

#include "fdlibm.h"


/*
 * Table of constants for 2/pi, 396 Hex digits (476 decimal) of 2/pi
 */
static const int32_t two_over_pi[] = {
0xA2F983L, 0x6E4E44L, 0x1529FCL, 0x2757D1L, 0xF534DDL, 0xC0DB62L,
0x95993CL, 0x439041L, 0xFE5163L, 0xABDEBBL, 0xC561B7L, 0x246E3AL,
0x424DD2L, 0xE00649L, 0x2EEA09L, 0xD1921CL, 0xFE1DEBL, 0x1CB129L,
0xA73EE8L, 0x8235F5L, 0x2EBB44L, 0x84E99CL, 0x7026B4L, 0x5F7E41L,
0x3991D6L, 0x398353L, 0x39F49CL, 0x845F8BL, 0xBDF928L, 0x3B1FF8L,
0x97FFDEL, 0x05980FL, 0xEF2F11L, 0x8B5A0AL, 0x6D1F6DL, 0x367ECFL,
0x27CB09L, 0xB74F46L, 0x3F669EL, 0x5FEA2DL, 0x7527BAL, 0xC7EBE5L,
0xF17B3DL, 0x0739F7L, 0x8A5292L, 0xEA6BFBL, 0x5FB11FL, 0x8D5D08L,
0x560330L, 0x46FC7BL, 0x6BABF0L, 0xCFBC20L, 0x9AF436L, 0x1DA9E3L,
0x91615EL, 0xE61B08L, 0x659985L, 0x5F14A0L, 0x68408DL, 0xFFD880L,
0x4D7327L, 0x310606L, 0x1556CAL, 0x73A8C9L, 0x60E27BL, 0xC08C6BL,
};

static const int32_t npio2_hw[] = {
0x3FF921FBL, 0x400921FBL, 0x4012D97CL, 0x401921FBL, 0x401F6A7AL, 0x4022D97CL,
0x4025FDBBL, 0x402921FBL, 0x402C463AL, 0x402F6A7AL, 0x4031475CL, 0x4032D97CL,
0x40346B9CL, 0x4035FDBBL, 0x40378FDBL, 0x403921FBL, 0x403AB41BL, 0x403C463AL,
0x403DD85AL, 0x403F6A7AL, 0x40407E4CL, 0x4041475CL, 0x4042106CL, 0x4042D97CL,
0x4043A28CL, 0x40446B9CL, 0x404534ACL, 0x4045FDBBL, 0x4046C6CBL, 0x40478FDBL,
0x404858EBL, 0x404921FBL,
};

/*
 * invpio2:  53 bits of 2/pi
 * pio2_1:   first  33 bit of pi/2
 * pio2_1t:  pi/2 - pio2_1
 * pio2_2:   second 33 bit of pi/2
 * pio2_2t:  pi/2 - (pio2_1+pio2_2)
 * pio2_3:   third  33 bit of pi/2
 * pio2_3t:  pi/2 - (pio2_1+pio2_2+pio2_3)
 */

static const long double
zero =  0.00000000000000000000e+00, /* 0x00000000, 0x00000000 */
half =  5.00000000000000000000e-01, /* 0x3FE00000, 0x00000000 */
two24 =  1.67772160000000000000e+07, /* 0x41700000, 0x00000000 */
invpio2 =  6.36619772367581382433e-01, /* 0x3FE45F30, 0x6DC9C883 */
pio2_1  =  1.57079632673412561417e+00, /* 0x3FF921FB, 0x54400000 */
pio2_1t =  6.07710050650619224932e-11, /* 0x3DD0B461, 0x1A626331 */
pio2_2  =  6.07710050630396597660e-11, /* 0x3DD0B461, 0x1A600000 */
pio2_2t =  2.02226624879595063154e-21, /* 0x3BA3198A, 0x2E037073 */
pio2_3  =  2.02226624871116645580e-21, /* 0x3BA3198A, 0x2E000000 */
pio2_3t =  8.47842766036889956997e-32; /* 0x397B839A, 0x252049C1 */

        int32_t rem_pio2(long double x, long double *y)
{
        long double z = 0.0,w,t,r,fn;
        long double tx[3];
        int32_t i,j,n,ix,hx;
        int e0,nx;
        uint32_t low;

        GET_HIGH_WORD(hx,x);            /* high word of x */
        ix = hx&0x7fffffffL;
        if(ix<=0x3fe921fbL)   /* |x| ~<= pi/4 , no need for reduction */
            {y[0] = x; y[1] = 0; return 0;}
        if(ix<0x4002d97cL) {  /* |x| < 3pi/4, special case with n=+-1 */
            if(hx>0) {
                z = x - pio2_1;
                if(ix!=0x3ff921fbL) {    /* 33+53 bit pi is good enough */
                    y[0] = z - pio2_1t;
                    y[1] = (z-y[0])-pio2_1t;
                } else {                /* near pi/2, use 33+33+53 bit pi */
                    z -= pio2_2;
                    y[0] = z - pio2_2t;
                    y[1] = (z-y[0])-pio2_2t;
                }
                return 1;
            } else {    /* negative x */
                z = x + pio2_1;
                if(ix!=0x3ff921fbL) {    /* 33+53 bit pi is good enough */
                    y[0] = z + pio2_1t;
                    y[1] = (z-y[0])+pio2_1t;
                } else {                /* near pi/2, use 33+33+53 bit pi */
                    z += pio2_2;
                    y[0] = z + pio2_2t;
                    y[1] = (z-y[0])+pio2_2t;
                }
                return -1;
            }
        }
        if(ix<=0x413921fbL) { /* |x| ~<= 2^19*(pi/2), medium size */
            t  = fabsl(x);
            n  = (int32_t) (t*invpio2+half);
            fn = (long double)n;
            r  = t-fn*pio2_1;
            w  = fn*pio2_1t;    /* 1st round good to 85 bit */
            if(n<32&&ix!=npio2_hw[n-1]) {
                y[0] = r-w;     /* quick check no cancellation */
            } else {
                uint32_t high;
                j  = ix>>20;
                y[0] = r-w;
                GET_HIGH_WORD(high,y[0]);
                i = j-((high>>20)&0x7ff);
                if(i>16) {  /* 2nd iteration needed, good to 118 */
                    t  = r;
                    w  = fn*pio2_2;
                    r  = t-w;
                    w  = fn*pio2_2t-((t-r)-w);
                    y[0] = r-w;
                    GET_HIGH_WORD(high,y[0]);
                    i = j-((high>>20)&0x7ff);
                    if(i>49)  { /* 3rd iteration need, 151 bits acc */
                        t  = r; /* will cover all possible cases */
                        w  = fn*pio2_3;
                        r  = t-w;
                        w  = fn*pio2_3t-((t-r)-w);
                        y[0] = r-w;
                    }
                }
            }
            y[1] = (r-y[0])-w;
            if(hx<0)    {y[0] = -y[0]; y[1] = -y[1]; return -n;}
            else         return n;
        }
    /*
     * all other (large) arguments
     */
        if(ix>=0x7ff00000L) {            /* x is inf or NaN */
            y[0]=y[1]=x-x; return 0;
        }
    /* set z = scalbn(|x|,ilogb(x)-23) */
        GET_LOW_WORD(low,x);
        SET_LOW_WORD(z,low);
        e0      = (int)((ix>>20)-1046); /* e0 = ilogb(z)-23; */
        SET_HIGH_WORD(z, ix - ((int32_t)e0<<20));
        for(i=0;i<2;i++) {
                tx[i] = (long double)((int32_t)(z));
                z     = (z-tx[i])*two24;
        }
        tx[2] = z;
        nx = 3;
        while(tx[nx-1]==zero) nx--;     /* skip zero term */
        n  =  __kernel_rem_pio2(tx,y,e0,nx,2,two_over_pi);
        if(hx<0) {y[0] = -y[0]; y[1] = -y[1]; return -n;}
        return n;
}
