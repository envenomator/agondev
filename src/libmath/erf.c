#include <math.h>

float erff(float x)
{
    return 1 - erfcf(x);
}


//long double erfl(long double x)
//{
//    return 1 - erfcl(x);
//}
