#include "../include/GV.h"

unsigned int stateKey[256];

int GetHitKeyStateAll_2()
{
    char state[256];
    GetHitKeyStateAll(state);
    for (int i = 0; i < 256; i++) {
        if (state[i] == 1)
            stateKey[i]++;
        else
            stateKey[i] = 0;
    }
    return 0;
}

int CheckStateKey(unsigned char key)
{
    return stateKey[key];
}

pad_t pad;

void input_pad_or_key(int *current, int value)
{
    *current = *current > value ? *current : value;
}

void GetHitPadStateAll()
{
    int i, PadInput, mul = 1;
    PadInput = GetJoypadInputState(DX_INPUT_PAD1);
    for (i = 0; i < PAD_MAX; i++) {
        if (PadInput & mul)
            pad.key[i]++;
        else
            pad.key[i] = 0;
        mul *= 2;
    }
    input_pad_or_key(&pad.key[configpad.left], CheckStateKey(KEY_INPUT_LEFT));
    input_pad_or_key(&pad.key[configpad.up], CheckStateKey(KEY_INPUT_UP));
    input_pad_or_key(&pad.key[configpad.right], CheckStateKey(KEY_INPUT_RIGHT));
    input_pad_or_key(&pad.key[configpad.down], CheckStateKey(KEY_INPUT_DOWN));
    input_pad_or_key(&pad.key[configpad.shot], CheckStateKey(KEY_INPUT_Z));
    input_pad_or_key(&pad.key[configpad.bomb], CheckStateKey(KEY_INPUT_X));
    input_pad_or_key(&pad.key[configpad.slow], CheckStateKey(KEY_INPUT_LSHIFT));
    input_pad_or_key(&pad.key[configpad.pause], CheckStateKey(KEY_INPUT_ESCAPE));
    input_pad_or_key(&pad.key[configpad.skip], CheckStateKey(KEY_INPUT_LCONTROL));
}

int CheckStatePadOrKey(unsigned int key)
{
    if (0 <= key && key < PAD_MAX)
        return pad.key[key];
    else {
        printfDx("CheckStatePadOrKey‚É“n‚µ‚½’l‚ª•s³‚Å‚·\n");
        return -1;
    }
}
