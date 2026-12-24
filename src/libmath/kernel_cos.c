/* kf_cos.c -- float version of k_cos.c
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
one =  1.0000000000e+00f, /* 0x3f800000L */
C1  =  4.1666667908e-02f, /* 0x3d2aaaabL */
C2  = -1.3888889225e-03f, /* 0xbab60b61L */
C3  =  2.4801587642e-05f, /* 0x37d00d01L */
C4  = -2.7557314297e-07f, /* 0xb493f27cL */
C5  =  2.0875723372e-09f, /* 0x310f74f6L */
C6  = -1.1359647598e-11f; /* 0xad47d74eL */

        float __kernel_cosf(float x, float y)
{
        float a,hz,z,r,qx;
        int32_t ix;
        GET_FLOAT_WORD(ix,x);
        ix &= 0x7fffffffL;			/* ix = |x|'s high word*/
        if(ix<0x32000000L) {			/* if x < 2**27 */
            if(((int)x)==0) return one;		/* generate inexact */
        }
        z  = x*x;
        r  = z*(C1+z*(C2+z*(C3+z*(C4+z*(C5+z*C6)))));
        if(ix < 0x3e99999aL) 			/* if |x| < 0.3 */
            return one - ((float)0.5f*z - (z*r - x*y));
        else {
            if(ix > 0x3f480000L) {		/* x > 0.78125 */
                qx = (float)0.28125f;
            } else {
                SET_FLOAT_WORD(qx,ix-0x01000000L);	/* x/4 */
            }
            hz = (float)0.5f*z-qx;
            a  = one-qx;
            return a - (hz - (z*r-x*y));
        }
}
