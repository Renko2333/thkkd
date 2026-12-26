#include "../include/GV.h"

const int FUNC_MAX = 30;
const int STR_MAX = 64;

struct FunctionTime {
    int elapsed;
    char label[STR_MAX];
};

FunctionTime func_tm[FUNC_MAX];
int func_count;
LONGLONG lt;

void recordFunctionTime(const char *label, int finish)
{
    if (func_count >= FUNC_MAX) {
        printfDx("func_count‚Ì’l%d‚ªˆÙí‚Å‚·\n", func_count);
        return;
    }
    LONGLONG current = GetNowHiPerformanceCount();
    if (current - lt < INT_MAX) {
        func_tm[func_count].elapsed = (int)(current - lt);
        memcpy(func_tm[func_count].label, label, STR_MAX-1);
        func_tm[func_count].label[STR_MAX-1] = 0;
    } else
        func_tm[func_count].elapsed = -1;
    lt = current;
    if (finish) {
        for (int i = func_count+1; i < FUNC_MAX; ++i)
            func_tm[i].label[0] = 0;
        func_count = 0;
    } else
        func_count++;
}
