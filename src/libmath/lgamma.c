/*
 * gamma.c  - public domain implementation of function tgamma(3m)
 * reference - Haruhiko Okumura: C-gengo niyoru saishin algorithm jiten
 *  (New Algorithm handbook in C language) (Gijyutsu hyouronsha, Tokyo, 1991) [in Japanese]
 *  http://oku.edu.mie-u.ac.jp/~okumura/algo/
*/

#include "fdlibm.h"
#include <errno.h>

#define N       8

#define B0  1                 /* Bernoulli numbers */
#define B1  (-1.0f / 2.0f)
#define B2  ( 1.0f / 6.0f)
#define B4  (-1.0f / 30.0f)
#define B6  ( 1.0f / 42.0f)
#define B8  (-1.0f / 30.0f)
#define B10 ( 5.0f / 66.0f)
#define B12 (-691.0f / 2730.0f)
#define B14 ( 7.0f / 6.0f)
#define B16 (-3617.0f / 510.0f)

float lgammaf(float x) { /* the natural logarithm of the Gamma function. */
    float v, w;

    v = 1;
    while (x < N) {  v *= x;  x++;  }
    w = 1 / (x * x);
    return ((((((((B16 / (16 * 15))  * w + (B14 / (14 * 13))) * w
                + (B12 / (12 * 11))) * w + (B10 / (10 *  9))) * w
                + (B8  / ( 8 *  7))) * w + (B6  / ( 6 *  5))) * w
                + (B4  / ( 4 *  3))) * w + (B2  / ( 2 *  1))) / x
                + 0.5f * AGON_LOG_2PI_F - logf(v) - x + (x - 0.5f) * logf(x);
}
