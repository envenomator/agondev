/* ef_acos.c -- float version of e_acos.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

#include "fdlibm.h"

static const float
one =  1.0000000000e+00f, /* 0x3F800000L */
pi =  3.1415925026e+00f, /* 0x40490fdaL */
pio2_hi =  1.5707962513e+00f, /* 0x3fc90fdaL */
pio2_lo =  7.5497894159e-08f, /* 0x33a22168L */
pS0 =  1.6666667163e-01f, /* 0x3e2aaaabL */
pS1 = -3.2556581497e-01f, /* 0xbea6b090L */
pS2 =  2.0121252537e-01f, /* 0x3e4e0aa8L */
pS3 = -4.0055535734e-02f, /* 0xbd241146L */
pS4 =  7.9153501429e-04f, /* 0x3a4f7f04L */
pS5 =  3.4793309169e-05f, /* 0x3811ef08L */
qS1 = -2.4033949375e+00f, /* 0xc019d139L */
qS2 =  2.0209457874e+00f, /* 0x4001572dL */
qS3 = -6.8828397989e-01f, /* 0xbf303361L */
qS4 =  7.7038154006e-02f; /* 0x3d9dc62eL */

        float acosf(float x)
{
        float z,p,q,r,w,s,c,df;
        int32_t hx,ix;
        GET_FLOAT_WORD(hx,x);
        ix = hx&0x7fffffffL;
        if(ix==0x3f800000L) {		/* |x|==1 */
            if(hx>0) return 0.0f;	/* acos(1) = 0  */
            else return pi+(float)2.0f*pio2_lo;	/* acos(-1)= pi */
        } else if(ix>0x3f800000L) {	/* |x| >= 1 */
            return (x-x)/(x-x);		/* acos(|x|>1) is NaN */
        }
        if(ix<0x3f000000L) {	/* |x| < 0.5 */
            if(ix<=0x23000000L) return pio2_hi+pio2_lo;/*if|x|<2**-57*/
            z = x*x;
            p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
            q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
            r = p/q;
            return pio2_hi - (x - (pio2_lo-x*r));
        } else  if (hx<0) {		/* x < -0.5 */
            z = (one+x)*(float)0.5f;
            p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
            q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
            s = sqrtf(z);
            r = p/q;
            w = r*s-pio2_lo;
            return pi - (float)2.0f*(s+w);
        } else {			/* x > 0.5 */
            int32_t idf;
            z = (one-x)*(float)0.5f;
            s = sqrtf(z);
            df = s;
            GET_FLOAT_WORD(idf,df);
            SET_FLOAT_WORD(df,idf&0xfffff000L);
            c  = (z-df*df)/(s+df);
            p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
            q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
            r = p/q;
            w = r*s+c;
            return (float)2.0f*(df+w);
        }
}
