#include "../include/GV.h"

int fps_count, count0t;
int f[60];
double ave;

void waitFrame()
{
    int term, i, gnt;
    static int t=0;
    if (fps_count == 0) {
        if (t == 0)
            term = 0;
        else
            term = count0t + 1000 - GetNowCount(0);
    } else {
        term = (int)(count0t + fps_count * (1000.0/60.0)) - GetNowCount(0);
    }
    if (term > 0)
        Sleep(term);
    gnt = GetNowCount(0);
    if (fps_count == 0)
        count0t = gnt;
    f[fps_count] = gnt - t;
    t = gnt;
    if (fps_count == 59) {
        ave = 0.0;
        for (i=0; i<60; i++)
            ave += f[i];
        ave /= 60.0;
    }
    fps_count++;
    fps_count %= 60;
}

void drawFPS(int x, int y)
{
    if (ave != 0.0)
        DrawFormatString(x, y, GetColor(255,255,255), "%.1fFPS", 1000.0/ave);
}
