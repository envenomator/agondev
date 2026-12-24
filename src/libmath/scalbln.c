#include <math.h>

float scalblnf(float x, long exp)
{
    return x * exp2f(exp);
}
