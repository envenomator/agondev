/* ef_exp.c -- float version of e_exp.c.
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
one	= 1.0f,
halF[2]	= {0.5f,-0.5f,},
huge	= 1.0e+30f,
twom100 = 7.8886090522e-31f,      /* 2**-100=0x0d800000L */
ln2HI[2]   ={ 6.9313812256e-01f,		/* 0x3f317180L */
             -6.9313812256e-01f,},	/* 0xbf317180L */
ln2LO[2]   ={ 9.0580006145e-06f,  	/* 0x3717f7d1L */
             -9.0580006145e-06f,},	/* 0xb717f7d1L */
invln2 =  1.4426950216e+00f, 		/* 0x3fb8aa3bL */
P1   =  1.6666667163e-01f, /* 0x3e2aaaabL */
P2   = -2.7777778450e-03f, /* 0xbb360b61L */
P3   =  6.6137559770e-05f, /* 0x388ab355L */
P4   = -1.6533901999e-06f, /* 0xb5ddea0eL */
P5   =  4.1381369442e-08f; /* 0x3331bb4cL */

        float expf(float x)	/* default IEEE double exp */
{
        float y,hi,lo,c,t;
        int32_t k = 0,xsb,sx;
        uint32_t hx;

        GET_FLOAT_WORD(sx,x);
        xsb = (sx>>31)&1;		/* sign bit of x */
        hx = sx & 0x7fffffffL;		/* high word of |x| */

    /* filter out non-finite argument */
        if(FLT_UWORD_IS_NAN(hx))
            return x+x;	 	/* NaN */
        if(FLT_UWORD_IS_INFINITE(hx))
            return (xsb==0)? x:0.0f;		/* exp(+-inf)={inf,0} */
        if(sx > FLT_UWORD_LOG_MAX)
            return __math_oflowf(0); /* overflow */
        if(sx < 0 && hx > FLT_UWORD_LOG_MIN)
            return __math_uflowf(0); /* underflow */

    /* argument reduction */
        if(hx > 0x3eb17218L) {		/* if  |x| > 0.5 ln2 */
            if(hx < 0x3F851592L) {	/* and |x| < 1.5 ln2 */
                hi = x-ln2HI[xsb]; lo=ln2LO[xsb]; k = 1-xsb-xsb;
            } else {
                k  = invln2*x+halF[xsb];
                t  = k;
                hi = x - t*ln2HI[0];	/* t*ln2HI is exact here */
                lo = t*ln2LO[0];
            }
            x  = hi - lo;
        }
        else if(hx < 0x34000000L)  {	/* when |x|<2**-23 */
            if(huge+x>one) return one+x;/* trigger inexact */
        }

    /* x is now in primary range */
        t  = x*x;
        c  = x - t*(P1+t*(P2+t*(P3+t*(P4+t*P5))));
        if(k==0) 	return one-((x*c)/(c-(float)2.0f)-x);
        else 		y = one-((lo-(x*c)/((float)2.0f-c))-hi);
        if(k >= -125) {
            uint32_t hy;
            GET_FLOAT_WORD(hy,y);
            SET_FLOAT_WORD(y,hy+((uint32_t)k << 23));	/* add k to y's exponent */
            return y;
        } else {
            uint32_t hy;
            GET_FLOAT_WORD(hy,y);
            SET_FLOAT_WORD(y,hy+((uint32_t)(k+100)<<23));	/* add k to y's exponent */
            return y*twom100;
        }
}
