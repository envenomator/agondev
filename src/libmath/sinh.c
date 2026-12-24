/* ef_sinh.c -- float version of e_sinh.c.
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

static const float one = 1.0f, shuge = 1.0e37f;

        float sinhf(float x)
{
        float t,w,h;
        int32_t ix,jx;

        GET_FLOAT_WORD(jx,x);
        ix = jx&0x7fffffffL;

    /* x is INF or NaN */
        if(!FLT_UWORD_IS_FINITE(ix)) return x+x;

        h = 0.5f;
        if (jx<0) h = -h;
    /* |x| in [0,22], return sign(x)*0.5*(E+E/(E+1))) */
        if (ix < 0x41b00000L) {		/* |x|<22 */
            if (ix<0x31800000L) 		/* |x|<2**-28 */
                if(shuge+x>one) return x;/* sinh(tiny) = tiny with inexact */
            t = expm1f(fabsf(x));
            if(ix<0x3f800000L) return h*((float)2.0f*t-t*t/(t+one));
            return h*(t+t/(t+one));
        }

    /* |x| in [22, log(maxdouble)] return 0.5*exp(|x|) */
        if (ix<=FLT_UWORD_LOG_MAX)  return h*expf(fabsf(x));

    /* |x| in [log(maxdouble), overflowthresold] */
        if (ix<=FLT_UWORD_LOG_2MAX) {
            w = expf((float)0.5f*fabsf(x));
            t = h*w;
            return t*w;
        }

    /* |x| > overflowthresold, sinh(x) overflow */
        return x*shuge;
}
