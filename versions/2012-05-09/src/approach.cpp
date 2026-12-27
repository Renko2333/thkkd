#include "../include/GV.h"

void approachValue(double *value, double target, double divisor)
{
    *value = (target - *value) / divisor + *value;
}
