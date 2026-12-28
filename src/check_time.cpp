#include "../include/GV.h"

#define STR_MAX 64
#define FUNC_MAX 30

int func_count;
LONGLONG lt;

struct func_tm_t {
    int tm;
    char str[STR_MAX];
};

func_tm_t func_tm[FUNC_MAX];

void enter_func_tm(char label[], int finish)
{
    int i;
    LONGLONG current;

    if (func_count >= FUNC_MAX) {
        printfDx("func_count‚Ì’l%d‚ªˆÙí‚Å‚·\n", func_count);
        return;
    }
    current = GetNowHiPerformanceCount();
    if (current - lt < INT_MAX) {
        func_tm[func_count].tm = (int)(current - lt);
        memcpy(func_tm[func_count].str, label, STR_MAX-1);
        func_tm[func_count].str[STR_MAX-1] = 0;
    } else
        func_tm[func_count].tm = -1;
    lt = current;
    if (finish) {
        for (i = func_count+1; i < FUNC_MAX; ++i)
            func_tm[i].str[0] = 0;
        func_count = 0;
    } else
        func_count++;
}
