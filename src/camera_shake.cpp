#include "../include/GV.h"

void startScreenShake(int strength, int frames)
{
    shakeState.shakeActive = 1;
    shakeState.shakeFrames = frames;
    shakeState.shakeStrength = strength;
}

void updateScreenShake()
{
    if (shakeState.shakeActive == 1) {
        shakeState.screenOffsetX = nextSequenceValue((double)(shakeState.shakeStrength * 20)) / 10.0 - shakeState.shakeStrength;
        shakeState.screenOffsetY = nextSequenceValue((double)(shakeState.shakeStrength * 20)) / 10.0 - shakeState.shakeStrength;
        if (shakeState.shakeFrames-- == 0) {
            shakeState.shakeFrames = 0;
            shakeState.shakeActive = 0;
            shakeState.screenOffsetX = 0.0;
            shakeState.screenOffsetY = 0.0;
        }
    }
}
