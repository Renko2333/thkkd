#include "../include/GV.h"

void startScreenShake(int strength, int frames)
{
    dn.flag = 1;
    dn.cnt = frames;
    dn.size = strength;
}

void updateScreenShake()
{
    if (dn.flag == 1) {
        dn.x = nextSequenceValue((double)(dn.size * 20)) / 10.0 - dn.size;
        dn.y = nextSequenceValue((double)(dn.size * 20)) / 10.0 - dn.size;
        if (dn.cnt-- == 0) {
            dn.cnt = 0;
            dn.flag = 0;
            dn.x = 0.0;
            dn.y = 0.0;
        }
    }
}
