#include "../include/GV.h"

void setFieldViewport(double offsetX,double offsetY)
{
    MATRIX matrix;
    CreateViewportMatrix(&matrix,(float)(FX+offsetX),(float)(FY+offsetY),640.0f,480.0f);
    SetTransformToViewport(&matrix);
}
