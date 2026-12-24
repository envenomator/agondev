#include <math.h>
#include "binary32.h"

float scalbnf(float x, int n)
{
    return ldexpf(x, n);
}
