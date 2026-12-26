#include "../include/GV.h"

const int FLAME = 60;

int fps_count, count0t;
int f[FLAME];
double ave;

void waitFrame()
{
    int term, i, gnt;
    static int t=0;
    if (fps_count == 0) {
        if (t == 0)
            term = 0;
        else
            term = count0t + 1000 - GetNowCount();
    } else {
        term = (int)(count0t + fps_count * (1000.0/FLAME)) - GetNowCount();
    }
    if (term > 0)
        Sleep(term);
    gnt = GetNowCount();
    if (fps_count == 0)
        count0t = gnt;
    f[fps_count] = gnt - t;
    t = gnt;
    if (fps_count == FLAME-1) {
        ave = 0.0;
        for (i=0; i<FLAME; i++)
            ave += f[i];
        ave /= FLAME;
    }
    fps_count = (++fps_count) % FLAME;
}

void drawFPS(int x, int y)
{
    if (ave != 0.0)
        DrawFormatString(x, y, GetColor(255,255,255), "%.1fFPS", 1000.0/ave);
}
