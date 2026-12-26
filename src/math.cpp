#include "../include/GV.h"

int nextSequenceValue(int maximum)
{
    sequenceIndex++;
    if (sequenceIndex >= SEQUENCE_LENGTH)
        sequenceIndex = 0;
    return (int)(sequenceTable[sequenceIndex] / 10000.0 * (maximum + 1));
}

double nextSequenceValue(double maximum)
{
    sequenceIndex++;
    if (sequenceIndex >= SEQUENCE_LENGTH)
        sequenceIndex = 0;
    return (double)sequenceTable[sequenceIndex] / 10000.0 * (maximum + 1.0);
}

double radiansToDegrees(double angle)
{
    return angle * 180.0 / PI;
}

double degreesToRadians(double angle)
{
    return angle * PI / 180.0;
}
