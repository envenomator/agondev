#include <math.h>

float nexttowardf(float x,long double y)
{
    if (isnan(x) || isnan(y)) return x+(float)y;
    if (x==y) return (float)y;
    return nextafterf(x,x<y ? INFINITY : -INFINITY);
}
