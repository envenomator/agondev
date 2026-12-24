/*
 * gamma.c  - public domain implementation of function tgamma(3m)
 * reference - Haruhiko Okumura: C-gengo niyoru saishin algorithm jiten
 *  (New Algorithm handbook in C language) (Gijyutsu hyouronsha, Tokyo, 1991) [in Japanese]
 *  http://oku.edu.mie-u.ac.jp/~okumura/algo/
*/

#include "fdlibm.h"
#include <errno.h>

float tgammaf(float x) { /* Gamma function */
    if (x == 0.0f) { /* Pole Error */
        errno = ERANGE;
        return 1/x < 0 ? -HUGE_VALF : HUGE_VALF;
    }
    if (x < 0) {
        int sign;
	static float zero = 0.0f;
        float i, f;
        f = modff(-x, &i);
        if (f == 0.0f) { /* Domain Error */
            errno = EDOM;
            return zero/zero;
        }
        sign = (fmodf(i, 2.0f) != 0.0f) ? 1 : -1;
        return sign * AGON_PI_F / (sinf(AGON_PI_F * f) * expf(lgammaf(1 - x)));
    }
    return expf(lgammaf(x));
}
