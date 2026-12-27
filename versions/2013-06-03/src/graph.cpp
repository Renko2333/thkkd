#include "../include/GV.h"

int DrawRotaGraphF(double x, double y, double scale, double angle, int graph, int trans, int turn = FALSE)
{
    return DrawRotaGraphF((float)x, (float)y, scale, angle, graph, trans, turn);
}

int DrawModiGraphF(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans)
{
    return DrawModiGraphF((float)x1, (float)y1, (float)x2, (float)y2, (float)x3, (float)y3, (float)x4, (float)y4, graph, trans);
}

int DrawGraphFd(int x, int y, int graph, int trans)
{
    return DrawGraph(x + (int)dn.x + FX, y + (int)dn.y + FY, graph, trans);
}

void drawCenterText(double x, double y, const char *text, int color, int font)
{
    DrawStringToHandle((int)x - GetDrawFormatStringWidthToHandle(font, text) / 2, (int)y,
                       text, color, font);
}

void drawCenterFormat(double x, double y, int color, const char *text)
{
    DrawFormatString((int)x - GetDrawStringWidth(text, strlen(text)) / 2, (int)y, color, text);
}

void drawRightText(double x, double y, const char *text, int color, int font)
{
    DrawStringToHandle((int)x - GetDrawFormatStringWidthToHandle(font, text) + FX, (int)y + FY,
                       text, color, font);
}

void setScaledDrawBright(double r, double g, double b)
{
    SetDrawBright((int)(bright_set.brt * r), (int)(bright_set.brt * g), (int)(bright_set.brt * b));
}

int DrawRotaGraphFdF(double x, double y, double scale, double angle, int graph, int trans, int turn)
{
    return DrawRotaGraphF((float)x + FX + dn.x, (float)y + FY + dn.y,
                        scale, angle, graph, trans, turn);
}

int DrawModiGraphFdF(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans)
{
    return DrawModiGraphF((float)x1 + FX + dn.x, (float)y1 + FY + dn.y,
                        (float)x2 + FX + dn.x, (float)y2 + FY + dn.y,
                        (float)x3 + FX + dn.x, (float)y3 + FY + dn.y,
                        (float)x4 + FX + dn.x, (float)y4 + FY + dn.y, graph, trans);
}

int decimalDigit(int number, int place)
{
    if (place == 0)
        return number % 10;
    else
        return number / (int)pow(10.0, place) % 10;
}

void drawItems()
{
    for(int i=0;i<ITEM_MAX;i++)
        if(items[i].active==1)
            DrawRotaGraphFdF(items[i].x,items[i].y,1.0,0.0,itemGraphs[items[i].kind],TRUE);
}

void drawEnemies()
{
    int i;
    for(i=0;i<ENEMY_MAX;i++)
    {
        if(enemies[i].active==1)
        {
            if(enemies[i].kind>=FAIRY_NO_DROP)
            {
                DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,fairyGraphs[enemies[i].kind-FAIRY_NO_DROP][enemies[i].spriteFrame],TRUE,enemies[i].direction==ENEMY_LEFT);
                unsigned int color;
                switch(enemies[i].kind-FAIRY_NO_DROP)
                {
                case FAIRY_RED: color=GetColor(255,64,64);break;
                case FAIRY_BLUE: color=GetColor(64,64,255);break;
                case FAIRY_GREEN: color=GetColor(64,255,64);break;
                case FAIRY_CYAN: color=GetColor(64,255,255);break;
                case FAIRY_YELLOW: color=GetColor(255,255,64);break;
                case FAIRY_MAGENTA: color=GetColor(255,64,255);break;
                }
                int width=(int)((double)enemies[i].health/enemies[i].maxHealth*24.0);
                DrawLine((int)enemies[i].x+FX-12,(int)enemies[i].y+FY-25,(int)enemies[i].x+FX-12+width,(int)enemies[i].y+FY-25,GetColor(32,32,32));
                DrawLine((int)enemies[i].x+FX-12,(int)enemies[i].y+FY-26,(int)enemies[i].x+FX-12+width,(int)enemies[i].y+FY-26,color);
            }
            else if(enemies[i].kind>=BOSS_KIND_BASE)
            {
                int kind=enemies[i].kind-BOSS_KIND_BASE;
                SetDrawBlendMode(DX_BLENDMODE_ALPHA,bossState.alpha);
                switch(kind)
                {
                case BOSS_KONOHA:

                    if(enemies[i].bossMotion==BOSS_ATTACK)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].lastDrawX+0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_RIGHT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].lastDrawX-0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_LEFT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].bossMotion==BOSS_MOVE_RIGHT || enemies[i].bossMotion==BOSS_MOVE_LEFT)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_IDLE;

                        if(enemies[i].bossFrame==-1)
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                                else if(enemies[i].bossFrame==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].bossFrame=-1;
                                }
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    break;
                case BOSS_NARUKO:

                    if(enemies[i].bossMotion==BOSS_ATTACK)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==8)
                        {
                            enemies[i].bossFrame++;
                            if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                            enemies[i].bossFrameTime=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].lastDrawX+0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_RIGHT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].lastDrawX-0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_LEFT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].bossMotion==BOSS_MOVE_RIGHT || enemies[i].bossMotion==BOSS_MOVE_LEFT)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_IDLE;

                        if(enemies[i].bossFrame==-1)
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==8)
                            {
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==8)
                            {
                                enemies[i].bossFrame++;
                                if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                                else if(enemies[i].bossFrame==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].bossFrame=-1;
                                }
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    break;
                case BOSS_MIYO:

                        if(enemies[i].bossFrame==-1)
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                                else if(enemies[i].bossFrame==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].bossFrame=-1;
                                }
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    break;
                case BOSS_TUBAME:

                    if(enemies[i].bossMotion==BOSS_ATTACK)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==10)
                        {
                            enemies[i].bossFrame++;
                            if(enemies[i].bossFrame==4)
                            {
                                enemies[i].bossMotion=BOSS_IDLE;
                                enemies[i].bossFrame=0;
                            }
                            enemies[i].bossFrameTime=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].lastDrawX+0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_RIGHT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].lastDrawX-0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_LEFT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].bossMotion==BOSS_MOVE_RIGHT || enemies[i].bossMotion==BOSS_MOVE_LEFT)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_IDLE;

                        if(enemies[i].bossFrame==-1)
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                                else if(enemies[i].bossFrame==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].bossFrame=-1;
                                }
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    break;
                case BOSS_KASUMI:
                {
                    double scale;
                    if(sceneMode==3 && subMode==3 && sceneProgress==6) scale=scratchValues[0];
                    else scale=1.0;

                    if(enemies[i].bossMotion==BOSS_ATTACK)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==10)
                        {
                            enemies[i].bossFrame++;
                            if(enemies[i].bossFrame==4)
                            {
                                enemies[i].bossMotion=BOSS_IDLE;
                                enemies[i].bossFrame=0;
                            }
                            enemies[i].bossFrameTime=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].lastDrawX+0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_RIGHT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][4+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].lastDrawX-0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_LEFT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][8+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].bossMotion==BOSS_MOVE_RIGHT || enemies[i].bossMotion==BOSS_MOVE_LEFT)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_IDLE;

                        if(enemies[i].bossFrame==-1)
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][1],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                                else if(enemies[i].bossFrame==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].bossFrame=-1;
                                }
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    break;
                }
                case BOSS_MEGUMI:

                    if(enemies[i].bossMotion==BOSS_ATTACK)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        if(enemies[i].bossFrame<=2)
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==8)
                            {
                                enemies[i].bossFrame++;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==16)
                            {
                                enemies[i].bossMotion=BOSS_IDLE;
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    else if(enemies[i].bossMotion==BOSS_ATTACK_LOOP)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        if(enemies[i].bossFrame<=2)
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==40)
                            {
                                enemies[i].bossMotion=BOSS_ATTACK_LOOP_FLIPPED;
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    else if(enemies[i].bossMotion==BOSS_ATTACK_LOOP_FLIPPED)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE,TRUE);
                        if(enemies[i].bossFrame<=2)
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==40)
                            {
                                enemies[i].bossMotion=BOSS_ATTACK_LOOP;
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }

                    else if(enemies[i].x>enemies[i].lastDrawX+0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_RIGHT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].lastDrawX-0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_LEFT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].bossMotion==BOSS_MOVE_RIGHT || enemies[i].bossMotion==BOSS_MOVE_LEFT)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_IDLE;

                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==8)
                        {
                            enemies[i].bossFrame++;
                            if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    break;
                case BOSS_MIKOTO:

                    if(enemies[i].bossMotion==BOSS_ATTACK)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        if(enemies[i].bossFrame<=1)
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else if(enemies[i].bossFrame==2)
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==3)
                            {
                                enemies[i].bossFrame=3;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==3)
                            {
                                enemies[i].bossFrame=2;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }

                    else if(enemies[i].x>enemies[i].lastDrawX+0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_RIGHT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].lastDrawX-0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_LEFT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].bossMotion==BOSS_MOVE_RIGHT || enemies[i].bossMotion==BOSS_MOVE_LEFT)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_IDLE;

                        if(enemies[i].bossFrame==-1)
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                                else if(enemies[i].bossFrame==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].bossFrame=-1;
                                }
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    break;
                case BOSS_OTOHIME:

                    if(enemies[i].bossMotion==BOSS_ATTACK)
                    {
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==10)
                        {
                            enemies[i].bossFrame++;
                            if(enemies[i].bossFrame==4)
                            {
                                enemies[i].bossMotion=BOSS_IDLE;
                                enemies[i].bossFrame=0;
                            }
                            enemies[i].bossFrameTime=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].lastDrawX+0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_RIGHT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].lastDrawX-0.1)
                    {
                        if(enemies[i].bossMotion==BOSS_IDLE)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_MOVE_LEFT;
                        DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].bossFrame],TRUE);
                        enemies[i].bossFrameTime++;
                        if(enemies[i].bossFrameTime==5)
                        {
                            if(enemies[i].bossFrame<=2) enemies[i].bossFrame++;
                            enemies[i].bossFrameTime=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].bossMotion==BOSS_MOVE_RIGHT || enemies[i].bossMotion==BOSS_MOVE_LEFT)
                        {
                            enemies[i].bossFrameTime=0;
                            enemies[i].bossFrame=0;
                        }
                        enemies[i].bossMotion=BOSS_IDLE;

                        if(enemies[i].bossFrame==-1)
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame=0;
                                enemies[i].bossFrameTime=0;
                            }
                        }
                        else
                        {
                            DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].bossFrame],TRUE);
                            enemies[i].bossFrameTime++;
                            if(enemies[i].bossFrameTime==10)
                            {
                                enemies[i].bossFrame++;
                                if(enemies[i].bossFrame==4) enemies[i].bossFrame=0;
                                else if(enemies[i].bossFrame==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].bossFrame=-1;
                                }
                                enemies[i].bossFrameTime=0;
                            }
                        }
                    }
                    break;
                }
                enemies[i].lastDrawX=enemies[i].x;
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            }
            else
            {
                DrawRotaGraphFdF(enemies[i].x,enemies[i].y,1.0,0.0,fairyGraphs[enemies[i].kind][enemies[i].spriteFrame],TRUE,enemies[i].direction==ENEMY_LEFT);
                unsigned int color;
                switch(enemies[i].kind)
                {
                case FAIRY_RED: color=GetColor(255,64,64);break;
                case FAIRY_BLUE: color=GetColor(64,64,255);break;
                case FAIRY_GREEN: color=GetColor(64,255,64);break;
                case FAIRY_CYAN: color=GetColor(64,255,255);break;
                case FAIRY_YELLOW: color=GetColor(255,255,64);break;
                case FAIRY_MAGENTA: color=GetColor(255,64,255);break;
                }
                int width=(int)((double)enemies[i].health/enemies[i].maxHealth*24.0);
                DrawLine((int)enemies[i].x+FX-12,(int)enemies[i].y+FY-25,(int)enemies[i].x+FX-12+width,(int)enemies[i].y+FY-25,GetColor(32,32,32));
                DrawLine((int)enemies[i].x+FX-12,(int)enemies[i].y+FY-26,(int)enemies[i].x+FX-12+width,(int)enemies[i].y+FY-26,color);
            }
        }
    }
}

void drawPlayerSprite()
{
    if(player.invulnerabilityTimer!=0)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,128);
        if(player.bombTimer!=0)
        {
            if(player.bombTimer%6<=1) SetDrawBright(255,96,96);
            else if(player.bombTimer%6<=3) SetDrawBright(96,255,96);
            else SetDrawBright(96,96,255);
        }
    }
    DrawRotaGraphFdF(player.x,player.y,1.0,0.0,playerGraphs[playerCharacter][player.animationIndex],TRUE);
    SetDrawBright(254,254,254);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawPlayerAttacks()
{
    int i,light;
    int optionCount=(int)floor(player.power*0.01);
    for(i=0;i<MAIN_SHOT_MAX;i++)
        if(mainShots[i].active>=1)
            DrawRotaGraphFdF(mainShots[i].x,mainShots[i].y,1.0,0.0,mainShotGraphs[playerCharacter],TRUE);
    switch(playerCharacter*10+playerShot)
    {
    case 0:
        for(i=0;i<SHOT00_MAX;i++)
            if(weaponShots[i].active>=1)
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,1.0,0.0,weaponShotGraphs[0][0],TRUE);
        for(i=0;i<optionCount;i++)
            DrawRotaGraphFdF(options[i].x,options[i].y,1.0,player.animationFrame*0.1,optionGraphs[0][0],TRUE);
        break;
    case 1:
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        for(i=0;i<WEAPON_SHOT_MAX;i++)
            if(weaponShots[i].active>=1)
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,0.8,weaponShots[i].angle,weaponShotGraphs[0][1],TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=0;i<optionCount;i++)
            DrawRotaGraphFdF(options[i].x,options[i].y,1.0,player.animationFrame*0.1,optionGraphs[0][1],TRUE);
        break;
    case 2:
        for(i=0;i<SHOT02_MAX;i++)
            if(weaponShots[i].active>=1)
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,1.0,weaponShots[i].angle,weaponShotGraphs[0][2],TRUE);
        for(i=0;i<optionCount;i++)
            DrawRotaGraphFdF(options[i].x,options[i].y,1.0,player.animationFrame*0.1,optionGraphs[0][2],TRUE);
        break;
    case 10:
        for(i=0;i<SHOT10_MAX;i++)
            if(weaponShots[i].active>=1)
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,1.0,0.0,weaponShotGraphs[1][0],TRUE);
        for(i=0;i<optionCount;i++)
            DrawRotaGraphFdF(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[1][0],TRUE);
        break;
    case 11:
        if(CheckStatePadOrKey(configpad.shot)!=0 && dialogue.lineStep==0)
        {
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            int secondCount=(int)floor(player.power*0.01);
            for(i=0;i<secondCount;i++)
            {
                int j=0;
                double y=options[i].y-8.0-j*16;
                while(y>=-8.0)
                {
                    light=(player.animationFrame-j)%32*8;
                    SetDrawBright(light,light,light);
                    DrawRotaGraphFdF(options[i].x,y,1.0,0.0,weaponShotGraphs[1][1],TRUE);
                    j++;
                    y=options[i].y-8.0-j*16;
                }
            }
            SetDrawBright(254,254,254);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        }
        for(i=0;i<optionCount;i++)
            DrawRotaGraphFdF(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[1][1],TRUE);
        break;
    case 12:
        for(i=0;i<SHOT12_MAX;i++)
            if(weaponShots[i].active>=1)
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,1.0,weaponShots[i].angle,weaponShotGraphs[1][2],TRUE);
        for(i=0;i<optionCount;i++)
            DrawRotaGraphFdF(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[1][2],TRUE);
        break;
    case 20:
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        if(CheckStatePadOrKey(configpad.shot)!=0 && CheckStatePadOrKey(configpad.slow)==0 && player.power>=100 && dialogue.lineStep==0)
        {
            DrawCircle((int)options[0].x,(int)options[0].y,64,GetColor(128,16,16),TRUE);
            DrawCircle((int)options[1].x,(int)options[1].y,64,GetColor(16,128,16),TRUE);
            DrawCircle((int)options[2].x,(int)options[2].y,64,GetColor(16,16,128),TRUE);
        }
        else
        {
            DrawCircle((int)options[0].x,(int)options[0].y,64,GetColor(128,16,16),FALSE);
            DrawCircle((int)options[1].x,(int)options[1].y,64,GetColor(16,128,16),FALSE);
            DrawCircle((int)options[2].x,(int)options[2].y,64,GetColor(16,16,128),FALSE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=0;i<WEAPON_SHOT_MAX;i++)
            if(weaponShots[i].active>=1)
            {
                switch(weaponShots[i].count)
                {
                case 0: SetDrawBright(255,0,0); break;
                case 1: SetDrawBright(0,223,0); break;
                case 2: SetDrawBright(32,32,255); break;
                }
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,1.0,-PI/2,bulletGraphs[16][0],TRUE);
                SetDrawBright(254,254,254);
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,1.0,-PI/2,bulletGraphs[16][1],TRUE);
            }
        SetDrawBright(254,254,254);
        break;
    case 21:
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        if(CheckStatePadOrKey(configpad.shot)!=0 && dialogue.lineStep==0)
        {
            for(i=0;i<optionCount;i++)
                for(int j=0;j<=15;j++)
                    DrawCircle((int)player.x+FX,(int)player.y+FY,(int)(options[i].offset.y-7.5)+j,GetColor(96,96,96),FALSE);
        }
        else
        {
            for(i=0;i<optionCount;i++)
                DrawCircle((int)player.x+FX,(int)player.y+FY,(int)options[i].offset.y,GetColor(96,96,96),FALSE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        break;
    case 22:
        for(i=0;i<SHOT22_MAX;i++)
            if(weaponShots[i].active>=1)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA,255);
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,weaponShots[i].scale,player.animationFrame*0.1,weaponShotGraphs[2][1],TRUE);
            }
        for(i=0;i<SHOT22_MAX;i++)
            if(weaponShots[i].active>=1)
            {
                SetDrawBlendMode(DX_BLENDMODE_ADD,255);
                DrawRotaGraphFdF(weaponShots[i].x,weaponShots[i].y,weaponShots[i].scale,player.animationFrame*0.1,weaponShotGraphs[2][2],TRUE);
            }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=0;i<optionCount;i++)
            DrawRotaGraphFdF(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[2][2],TRUE);
        break;
    }
}

void drawLiveBullet(int i)
{
    double angle;
    switch(bullets[i].kind)
    {
        double x, y, radius;
    case 1:
        SetDrawBright(0,0,0);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE);
        break;
    case 2:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[2][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[2][1],TRUE);
        break;
    case 5:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[5][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 14:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[10][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 15:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[11][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 17:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,bullets[i].scale,bullets[i].angle,bulletGraphs[17][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,bullets[i].scale,bullets[i].angle,bulletGraphs[17][1],TRUE);
        break;
    case 18:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.5,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.5,bullets[i].angle,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.5,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 19:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,4.3,0.0,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,4.0,0.0,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,4.0,0.0,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 20:
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][0],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.8,0.0,bulletGraphs[0][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 21:
        if(bullets[i].noCollision==0)
        {
            SetDrawBright(254,254,254);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][1],TRUE);
        }
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_ILLUSION:
        if(sceneMode==3 && subMode==3 && sceneProgress==6)
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0*scratchValues[0],0.0,bossGraphs[ILLUSION_GRAPH][bullets[i].counter[ILLUSION_PLAYER]*ILLUSION_FRAMES+bullets[i].counter[ILLUSION_FRAME]],TRUE);
        else
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bossGraphs[ILLUSION_GRAPH][bullets[i].counter[ILLUSION_PLAYER]*ILLUSION_FRAMES+bullets[i].counter[ILLUSION_FRAME]],TRUE);
        bullets[i].counter[ILLUSION_TIMER]++;
        if(bullets[i].counter[ILLUSION_TIMER]==10)
        {
            bullets[i].counter[ILLUSION_FRAME]++;
            if(bullets[i].counter[ILLUSION_FRAME]==ILLUSION_FRAMES) bullets[i].counter[ILLUSION_FRAME]=0;
            bullets[i].counter[ILLUSION_TIMER]=nextSequenceValue(5);
        }
        break;
    case 23:
        if(bullets[i].noCollision==0)
        {
            SetDrawBright(254,254,254);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][1],TRUE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE);
            SetDrawBright(254,254,254);
        }
        else
        {
            SetDrawBright(254,254,254);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.5,0.0,bulletGraphs[0][1],TRUE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.125,0.0,bulletGraphs[2][1],TRUE);
            SetDrawBright(254,254,254);
        }
        break;
    case 24:
        if(bullets[i].noCollision==0)
        {
            SetDrawBright(254,254,254);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][1],TRUE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE);
            SetDrawBright(254,254,254);
        }
        else
        {
            SetDrawBright(254,254,254);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,4.0,0.0,bulletGraphs[0][1],TRUE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[2][1],TRUE);
            SetDrawBright(254,254,254);
        }
        break;
    case BULLET_HEXAGRAM:
    {
        x=bullets[i].x+FX; y=bullets[i].y+FY;
        angle=bullets[i].value[0];
        radius=16.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        angle+=PI;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        radius=13.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(255,255,255),TRUE);
        angle+=PI;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(255,255,255),TRUE);
        break;
    }
    case 26:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,3.0,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,3.0,bullets[i].angle,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,3.0,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_BLACK_STONE:
        SetDrawBright(96,96,96);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.9,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[2][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_WHITE_STONE:
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.9,bullets[i].angle,bulletGraphs[2][1],TRUE);
        break;
    case BULLET_TRANSFER_RING:
    {
        if(bullets[i].counter[0]==RING_CAPTURE)
        {
            if(bullets[i].count<=29) radius=bullets[i].value[0]*bullets[i].count/30.0;
            else radius=bullets[i].value[0]*(60-bullets[i].count)/30.0;
            for(int j=-7;j<=7;j++)
                DrawCircle((int)bullets[i].x+FX,(int)bullets[i].y+FY,(int)(j+radius),0x00ffff,FALSE);
        }
        else if(bullets[i].counter[0]==RING_RELEASE)
        {
            if(bullets[i].count<=29) radius=bullets[i].value[0]*bullets[i].count/30.0;
            else radius=bullets[i].value[0]*(60-bullets[i].count)/30.0;
            for(int j=-7;j<=7;j++)
                DrawCircle((int)bullets[i].x+FX,(int)bullets[i].y+FY,(int)(j+radius),0xff00ff,FALSE);
        }
        break;
    }
    case 30:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,2.0,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,2.0,bullets[i].angle,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,2.0,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 31:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[18][0],TRUE);
        break;
    case BULLET_ALLY:
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,playerGraphs[bullets[i].counter[ALLY_PLAYER]][0],TRUE);
        break;
    case 33:
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE);
        SetDrawBright(0,0,0);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE);
        break;
    case BULLET_OXYGEN_DRAIN:
        if(bullets[i].counter[9]==0)
        {
            SetDrawBright(64,64,64);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[0][0],TRUE);
            SetDrawBright(0,0,0);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.1,bullets[i].angle,bulletGraphs[0][1],TRUE);
        }
        else
        {
            SetDrawBright(254,254,254);
            DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,itemGraphs[ITEM_OXYGEN],TRUE);
        }
        break;
    case 35:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[0][0],TRUE);
        SetDrawBright(0,0,0);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.1,bullets[i].angle,bulletGraphs[0][1],TRUE);
        break;
    case 36:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[4][0],TRUE);
        SetDrawBright(0,0,0);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[4][1],TRUE);
        break;
    case BULLET_DARKNESS:
        SetDrawBright(0,0,0);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[18][0],TRUE);
        bullets[i].blendParam=255;
        break;
    default:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[bullets[i].kind][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[bullets[i].kind][1],TRUE);
        break;
    }
}

void drawAppearingBullet(int i)
{
    double scale=3.0-bullets[i].lifecycleCount*0.2;
    SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(bullets[i].lifecycleCount/10.0)));
    switch(bullets[i].kind)
    {
    case 0: goto drawFirstGraphPair;
    case 3: goto drawFirstGraphPair;
    case 10: goto drawFirstGraphPair;
    case 12: goto drawFirstGraphPair;
    case 16: goto drawFirstGraphPair;
    case 21:
    case 23:
    case 24:
    drawFirstGraphPair:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[0][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[0][1],TRUE);
        break;
    case 1: goto drawSecondGraphPair;
    case 11: goto drawSecondGraphPair;
    case BULLET_HEXAGRAM:
    drawSecondGraphPair:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][1],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][2],TRUE);
        break;
    case 2:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE);
        break;
    case 5:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[5][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 14:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[0][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 15:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 17:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,bullets[i].scale,bullets[i].angle,bulletGraphs[17][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,bullets[i].scale,bullets[i].angle,bulletGraphs[17][1],TRUE);
        break;
    case 18:
        scale=bullets[i].lifecycleCount*0.05;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_ILLUSION:
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(bullets[i].lifecycleCount/(double)ILLUSION_FADE*255.0));
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bossGraphs[ILLUSION_GRAPH][bullets[i].counter[ILLUSION_PLAYER]*ILLUSION_FRAMES+bullets[i].counter[ILLUSION_FRAME]],TRUE);
        bullets[i].counter[ILLUSION_TIMER]++;
        if(bullets[i].counter[ILLUSION_TIMER]==10)
        {
            bullets[i].counter[ILLUSION_FRAME]++;
            if(bullets[i].counter[ILLUSION_FRAME]==ILLUSION_FRAMES) bullets[i].counter[ILLUSION_FRAME]=0;
            bullets[i].counter[ILLUSION_TIMER]=nextSequenceValue(5);
        }
        break;
    case 26:
        scale=bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_BLACK_STONE:
        scale=bullets[i].lifecycleCount*0.05;
        SetDrawBright(96,96,96);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale*0.9,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_WHITE_STONE:
        scale=bullets[i].lifecycleCount*0.05;
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale*0.9,bullets[i].angle,bulletGraphs[2][1],TRUE);
        break;
    case BULLET_TRANSFER_RING:
        break;
    case 30:
        scale=bullets[i].lifecycleCount*0.06667;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 31:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,bullets[i].lifecycleCount*0.05,bullets[i].angle,bulletGraphs[18][0],TRUE);
        break;
    default:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][1],TRUE);
        break;
    }
}

void drawDisappearingBullet(int i)
{
    double scale, angle;
    switch(bullets[i].kind)
    {
        double x, y, radius;
    case 1:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(0,0,0);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE);
        break;
    case 2:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBlendMode(bullets[i].blendMode,bullets[i].blendParam);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE);
        break;
    case 14:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[10][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 18:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.5*scale,0.0,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.5*scale,0.0,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.5*scale,0.0,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 19:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,4.3*scale,0.0,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,4.0*scale,0.0,bulletGraphs[2][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,4.0*scale,0.0,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 20:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,0.0,bulletGraphs[0][0],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.8*scale,0.0,bulletGraphs[0][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case 21:
    case 24:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_ILLUSION:
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)((1.0-bullets[i].lifecycleCount/(double)ILLUSION_FADE)*255.0));
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,0.0,bossGraphs[ILLUSION_GRAPH][bullets[i].counter[ILLUSION_PLAYER]*ILLUSION_FRAMES+bullets[i].counter[ILLUSION_FRAME]],TRUE);
        bullets[i].counter[ILLUSION_TIMER]++;
        if(bullets[i].counter[ILLUSION_TIMER]==10)
        {
            bullets[i].counter[ILLUSION_FRAME]++;
            if(bullets[i].counter[ILLUSION_FRAME]==ILLUSION_FRAMES) bullets[i].counter[ILLUSION_FRAME]=0;
            bullets[i].counter[ILLUSION_TIMER]=nextSequenceValue(5);
        }
        break;
    case 23:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.125,0.0,bulletGraphs[2][1],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_HEXAGRAM:
    {
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        x=bullets[i].x+FX; y=bullets[i].y+FY;
        angle=bullets[i].value[0];
        radius=16.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        angle+=PI;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        radius=13.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(255,255,255),TRUE);
        angle+=PI;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+PI2/3)*radius+x),(int)(sin(angle+PI2/3)*radius+y),(int)(cos(angle+PI*4/3)*radius+x),(int)(sin(angle+PI*4/3)*radius+y),GetColor(255,255,255),TRUE);
        break;
    }
    case BULLET_BLACK_STONE:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(96,96,96);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.9*scale,0.0,bulletGraphs[2][1],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0*scale,0.0,bulletGraphs[1][0],TRUE);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0*scale,0.0,bulletGraphs[2][0],TRUE);
        SetDrawBright(254,254,254);
        break;
    case BULLET_WHITE_STONE:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,0.9*scale,0.0,bulletGraphs[2][1],TRUE);
        break;
    case BULLET_TRANSFER_RING:
        break;
    case 33:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE);
        SetDrawBright(0,0,0);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE);
        break;
    default:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][0],TRUE);
        SetDrawBright(254,254,254);
        DrawRotaGraphFdF(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][1],TRUE);
        break;
    }
}

void drawBossHud()
{
    int attempts,captures;
    char hudText[12];
    if(musicBanner.frames!=0)
    {
        drawRightText(musicBanner.x+1.0,431.0,musicBanner.title,GetColor(0,0,0),fonts[FONT_BOMB_NAME]);
        drawRightText(musicBanner.x,430.0,musicBanner.title,GetColor(240,240,240),fonts[FONT_BOMB_NAME]);
    }
    if(bossState.phaseResultTimer!=0)
    {
        if(bossState.phaseResultTimer>=SPELL_RESULT_TIME-25)
        {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA,(SPELL_RESULT_TIME-bossState.phaseResultTimer)*10);
            DrawModiGraphFdF(0.0,120.0,FMX,120.0,FMX,136.0,0.0,136.0,overlayGraphs[bossState.phaseResult],TRUE);
            if(bossState.phaseResult!=SPELL_FAILED)
            {
                char text[12];
                sprintf(text,"%d",bossState.bonus);
                drawCenterText(224.0,166.0,text,GetColor(255,196,128),fonts[FONT_SCORE]);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        }
        else if(bossState.phaseResultTimer<=24)
        {
            double width=bossState.phaseResultTimer/3.0;
            DrawModiGraphFdF(0.0,128.0-width,FMX,128.0-width,FMX,128.0+width,0.0,128.0+width,overlayGraphs[bossState.phaseResult],TRUE);
            if(bossState.phaseResult!=SPELL_FAILED)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA,bossState.phaseResultTimer*10);
                char text[12];
                sprintf(text,"%d",bossState.bonus);
                drawCenterText(224.0,166.0,text,GetColor(255,196,128),fonts[FONT_SCORE]);
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            }
        }
        else
        {
            DrawModiGraphFdF(0.0,120.0,FMX,120.0,FMX,136.0,0.0,136.0,overlayGraphs[bossState.phaseResult],TRUE);
            if(bossState.phaseResult!=SPELL_FAILED)
            {
                char text[12];
                sprintf(text,"%d",bossState.bonus);
                drawCenterText(224.0,166.0,text,GetColor(255,196,128),fonts[FONT_SCORE]);
            }
        }
    }
    if(bossState.phase==BOSS_PHASE_NONE)return;
    if(bossState.phase==BOSS_PHASE_SPELL)
    {
        if(bossState.phaseTitleActive!=0)
        {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)bossState.titleOpacity);
            if(bossState.kind==BOSS_KASUMI)
                DrawRotaGraphFdF(bossState.titleSlide-70.0,224.0,1.0,0.0,bossState.portraitGraph,TRUE);
            else if(bossState.kind==BOSS_MEGUMI)
                DrawRotaGraphFdF(bossState.titleSlide-100.0,224.0,1.0,0.0,bossState.portraitGraph,TRUE);
            else if(bossState.kind==BOSS_OTOHIME)
                DrawRotaGraphFdF(bossState.titleSlide-35.0,174.0,1.0,0.0,bossState.portraitGraph,TRUE);
            else
                DrawRotaGraphFdF(bossState.titleSlide,224.0,1.0,0.0,bossState.portraitGraph,TRUE);
        }
        if(player.y<96.0) SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(player.y*255.0/96.0));
        else SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        drawRightText(bossState.titleX+1.0,bossState.titleY+1.0,bossState.phaseDisplayName,GetColor(0,0,0),fonts[FONT_BOMB_NAME]);
        drawRightText(bossState.titleX,bossState.titleY,bossState.phaseDisplayName,GetColor(240,240,240),fonts[FONT_BOMB_NAME]);
        drawRightText(bossState.titleX-42.0,bossState.titleY+20.0,"History",GetColor(255,220,160),fonts[FONT_HISTORY]);
        if(difficulty==RANK_OMNIVERSE)
        {
            attempts=saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS];
            captures=saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_CAPTURES];
        }
        else
        {
            attempts=saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS];
            captures=saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_CAPTURES];
        }
        if(attempts>=1000)attempts=999;
        if(captures>=1000)captures=999;
        sprintf(hudText,"%d/%d",captures,attempts);
        drawRightText(bossState.titleX-5.0,bossState.titleY+20.0,hudText,GetColor(240,240,240),fonts[FONT_HISTORY]);
        drawRightText(bossState.titleX-126.0,bossState.titleY+20.0,"Bonus",GetColor(255,220,160),fonts[FONT_HISTORY]);
        if(bossState.phaseMiss!=0 || bossState.phaseBomb!=0) sprintf(hudText,"%s","Failed ");
        else sprintf(hudText,"%d",bossState.bonus);
        drawRightText(bossState.titleX-84.0,bossState.titleY+20.0,hudText,GetColor(240,240,240),fonts[FONT_HISTORY]);
    }
    else
    {
        if(player.y<96.0) SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(player.y*255.0/96.0));
        else SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    }
    if(enemies[bossState.enemyIndex].maxHealth==0)
    {
        DrawBox(40,23,42,25,GetColor(255,240,240),TRUE);
        DrawBox(40,25,42,26,GetColor(0,0,0),TRUE);
    }
    else
    {
        int right=(int)((double)enemies[bossState.enemyIndex].health/enemies[bossState.enemyIndex].maxHealth*320.0)+40;
        DrawBox(40,23,right,25,GetColor(255,240,240),TRUE);
        DrawBox(40,25,right,26,GetColor(0,0,0),TRUE);
    }
    DrawStringToHandle(41,27,bossState.bossDisplayName,GetColor(0,0,0),fonts[FONT_HISTORY],0,FALSE);
    DrawStringToHandle(40,26,bossState.bossDisplayName,GetColor(255,255,32),fonts[FONT_HISTORY],0,FALSE);
    for(int i=1;i<=bossState.spellsLeft;i++)
    {
        if(i<=5) DrawRotaGraph(i*10+32,41,0.7,0.0,overlayGraphs[9],TRUE);
        else DrawRotaGraph((i-5)*10+32,49,0.7,0.0,overlayGraphs[9],TRUE);
    }
    if(bossState.phaseSeconds>=100)
    {
        strcpy(hudText,"99.");
        drawRightText(370.0,0.0,hudText,GetColor(255,255,255),fonts[FONT_TIMER_INTEGER]);
        strcpy(hudText,"99");
        drawRightText(FMX,4.5,hudText,GetColor(255,255,255),fonts[FONT_TIMER_FRACTION]);
    }
    else if(bossState.phaseSeconds>=0)
    {
        int fraction=(59-bossState.phaseFrame)*166/100;
        unsigned int color=bossState.phaseSeconds>=10?GetColor(255,255,255):GetColor(240,0,0);
        if(bossState.phaseSeconds<=9) sprintf(hudText,"0%d.",bossState.phaseSeconds);
        else sprintf(hudText,"%d.",bossState.phaseSeconds);
        drawRightText(370.0,0.0,hudText,color,fonts[FONT_TIMER_INTEGER]);
        if(fraction<=9) sprintf(hudText,"0%d",fraction);
        else sprintf(hudText,"%d",fraction);
        drawRightText(FMX,4.5,hudText,color,fonts[FONT_TIMER_FRACTION]);
    }
    else
    {
        strcpy(hudText,"00.");
        drawRightText(370.0,0.0,hudText,GetColor(240,0,0),fonts[FONT_TIMER_INTEGER]);
        strcpy(hudText,"00");
        drawRightText(FMX,4.5,hudText,GetColor(240,0,0),fonts[FONT_TIMER_FRACTION]);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawStageBanners()
{
    if(stageTitle.active!=0)
    {
        if(stageTitle.frame<=128) SetDrawBlendMode(DX_BLENDMODE_ALPHA,192);
        else SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(stageTitle.alpha*0.75));
        DrawBox(FX,64,(int)(stageTitle.frame*stageTitle.frame*0.08)+FX,192,GetColor(16,16,16),TRUE);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,stageTitle.alpha);
        DrawRotaGraphFdF(192.0,160.0,1.0,0.0,stageTitle.graph,TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    }
    if(player.clearBonusFrame!=0)
    {
        player.clearBonusFrame--;
        if(player.clearBonusFrame>=CLEAR_BONUS_TIME-25) SetDrawBlendMode(DX_BLENDMODE_ALPHA,(CLEAR_BONUS_TIME-player.clearBonusFrame)*10);
        else if(player.clearBonusFrame<=25) SetDrawBlendMode(DX_BLENDMODE_ALPHA,player.clearBonusFrame*10);
        char text[12];
        sprintf(text,"%d",player.clearBonus);
        drawCenterText(225.0,113.0,"Stage Clear",GetColor(48,0,0),fonts[FONT_TITLE]);
        drawCenterText(224.0,112.0,"Stage Clear",GetColor(207,0,0),fonts[FONT_TITLE]);
        drawCenterText(224.0,166.0,"CLEAR BONUS",GetColor(175,175,175),fonts[FONT_SCORE]);
        drawCenterText(224.0,191.0,text,GetColor(175,175,175),fonts[FONT_SCORE]);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    }
    if(musicBanner.frames!=0)
    {
        musicBanner.frames--;
        if(musicBanner.frames>=360)return;
        if(musicBanner.frames>=100) approachValue(&musicBanner.x,380.0,20.0);
        else if(musicBanner.frames<=60) approachValue(&musicBanner.x,800.0,30.0);
    }
}

const int GAUGE_Y = 10;

void drawHud()
{
    char scoreText[12];
    int i, scoreNum;
    char decimalText[4], difficultyText[12];
    int grazeNum=player.graze;
    char powerText[4], grazeText[12];
    scoreNum=player.score;
    sprintf(scoreText,"%d%d%d%d%d%d%d%d%d",decimalDigit(scoreNum,8),decimalDigit(scoreNum,7),decimalDigit(scoreNum,6),decimalDigit(scoreNum,5),decimalDigit(scoreNum,4),decimalDigit(scoreNum,3),decimalDigit(scoreNum,2),decimalDigit(scoreNum,1),decimalDigit(scoreNum,0));
    DrawStringToHandle(506,59,scoreText,GetColor(240,240,240),fonts[FONT_SCORE],0,FALSE);
    if(difficulty==RANK_OMNIVERSE) scoreNum=saveData.omniverseScore[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL];
    else scoreNum=saveData.score[difficulty][playerCharacter][playerShot];
    if(scoreNum>player.score)
    {
        sprintf(scoreText,"%d%d%d%d%d%d%d%d%d",decimalDigit(scoreNum,8),decimalDigit(scoreNum,7),decimalDigit(scoreNum,6),decimalDigit(scoreNum,5),decimalDigit(scoreNum,4),decimalDigit(scoreNum,3),decimalDigit(scoreNum,2),decimalDigit(scoreNum,1),decimalDigit(scoreNum,0));
        DrawStringToHandle(506,38,scoreText,GetColor(240,240,240),fonts[FONT_SCORE],0,FALSE);
    }
    else DrawStringToHandle(506,38,scoreText,GetColor(240,240,240),fonts[FONT_SCORE],0,FALSE);
    for(i=0;i<player.lives;i++) DrawGraph(i*12+508,98,overlayGraphs[8],TRUE);
    for(i=0;i<player.bombs;i++) DrawGraph(i*12+508,130,overlayGraphs[9],TRUE);
    sprintf(powerText,"%d.",player.power/100);
    sprintf(decimalText,"%d%d",player.power/10%10,player.power%10);
    DrawStringToHandle(508,157,powerText,GetColor(240,240,240),fonts[FONT_SCORE],0,FALSE);
    DrawStringToHandle(530,160,decimalText,GetColor(240,240,240),fonts[FONT_DECIMAL],0,FALSE);
    sprintf(grazeText,"%d",player.graze);
    DrawStringToHandle(508,190,grazeText,GetColor(240,240,240),fonts[FONT_SCORE],0,FALSE);
    switch(difficulty)
    {
    case RANK_EASY:
        strcpy(difficultyText,"EASY");
        DrawStringToHandle(505,13,difficultyText,GetColor(240,240,240),fonts[FONT_DIFFICULTY],GetColor(32,196,32),FALSE);break;
    case RANK_NORMAL:
        strcpy(difficultyText,"NORMAL");
        DrawStringToHandle(490,13,difficultyText,GetColor(240,240,240),fonts[FONT_DIFFICULTY],GetColor(32,128,128),FALSE);break;
    case RANK_HARD:
        strcpy(difficultyText,"HARD");
        DrawStringToHandle(505,13,difficultyText,GetColor(240,240,240),fonts[FONT_DIFFICULTY],GetColor(32,32,196),FALSE);break;
    case RANK_LUNATIC:
        strcpy(difficultyText,"LUNATIC");
        DrawStringToHandle(485,13,difficultyText,GetColor(240,240,240),fonts[FONT_DIFFICULTY],GetColor(140,32,140),FALSE);break;
    case RANK_EXTRA:
        strcpy(difficultyText,"EXTRA");
        DrawStringToHandle(500,13,difficultyText,GetColor(16,16,16),fonts[FONT_DIFFICULTY],GetColor(240,240,240),FALSE);break;
    case RANK_OMNIVERSE:
        strcpy(difficultyText,"OMNIVERSE");
        DrawStringToHandle(470,13,difficultyText,GetColor(240,240,240),fonts[FONT_DIFFICULTY],GetColor(32,32,32),FALSE);break;
    }
    DrawGraph(1,player.oxygen+GAUGE_Y,overlayGraphs[10],TRUE);
    DrawGraph(1,player.oxygen+GAUGE_Y+player.hydrogen,overlayGraphs[12],TRUE);
    DrawGraph(1,GAUGE_Y+OXYGEN_MAX,overlayGraphs[11],TRUE);
    DrawGraph(1,player.oxygen+(GAUGE_Y+HYDROGEN_MAX),overlayGraphs[13],TRUE);
}

void drawEffectsEarly()
{
    for (int i = 0; i < EFFECT_MAX; i++) {
        if (effects[i].active != 1)
            continue;
        switch (effects[i].kind) {
        case 0:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 10);
            DrawCircle((int)effects[i].x + FX, (int)effects[i].y + FY,
                       effects[i].frame * 3, effects[i].color, TRUE);
            break;
        case 1:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 8);
            DrawCircle((int)effects[i].x + FX, (int)effects[i].y + FY,
                       effects[i].frame * 14, effects[i].color, TRUE);
            break;
        case 2:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 8);
            DrawCircle((int)effects[i].x + FX, (int)effects[i].y + FY,
                       effects[i].frame * 12, effects[i].color, TRUE);
            break;
        }
    }
    for (int j = 0; j < BUBBLE_MAX; j++) {
        if (bubbles[j].active != 1)
            continue;
        SetDrawBlendMode(DX_BLENDMODE_ADD, 255);
        DrawRotaGraphFdF((float)bubbles[j].x, (float)bubbles[j].y, bubbles[j].radius * 0.0196,
                           1.0, sceneGraphs[1], FALSE);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
}

void drawEffectsLate()
{
    for (int i = 0; i < EFFECT_MAX; i++) {
        if (effects[i].active != 1)
            continue;
        switch (effects[i].kind) {
        case 10:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)effects[i].x + FX, (int)effects[i].y + FY,
                       256 - (int)(effects[i].frame * (256.0/CHARGE_TIME)), effects[i].color, TRUE);
            break;
        case 11:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 10);
            DrawCircle((int)effects[i].x + FX, (int)effects[i].y + FY,
                       effects[i].frame * 12, effects[i].color, TRUE);
            break;
        case 12:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)enemies[bossState.enemyIndex].x + FX, (int)enemies[bossState.enemyIndex].y + FY,
                       256 - (int)(effects[i].frame * (256.0/CHARGE_TIME)), effects[i].color, TRUE);
            break;
        case 13:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)player.x + FX, (int)player.y + FY,
                       256 - (int)(effects[i].frame * (256.0/CHARGE_TIME)), effects[i].color, TRUE);
            break;
        case 14:
            SetDrawBlendMode(DX_BLENDMODE_ADD, 255 - effects[i].frame * 4);
            DrawCircle((int)effects[i].x + FX, (int)effects[i].y + FY,
                       effects[i].frame * 3, effects[i].color, TRUE);
            break;
        case 15:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)bubbles[0].x + FX, (int)bubbles[0].y + FY,
                       256 - (int)(effects[i].frame * (256.0/CHARGE_TIME)), effects[i].color, TRUE);
            break;
        }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
    for (int j = 0; j < BUBBLE_MAX; j++) {
        if (bubbles[j].active != 1)
            continue;
        setScaledDrawBright(bubbles[j].red, bubbles[j].green, bubbles[j].blue);
        DrawRotaGraphFdF((float)bubbles[j].x, (float)bubbles[j].y, bubbles[j].radius * 0.01,
                           (double)sceneFrame, sceneGraphs[2], TRUE);
    }
    SetDrawBright(254, 254, 254);
}

void drawWhiteFlash()
{
    if(flash.active>0)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)flash.alpha);
        DrawBox(FX,FY,FX+FMX,FY+FMY,GetColor(255,255,255),TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,0);
    }
}

void drawBullets()
{
    int begin,group,end;
    for(group=0;group<=BULLET_GROUPS-1;group++)
    {
        int i;
        begin=group*BULLET_GROUP_SIZE; end=begin+BULLET_GROUP_SIZE;
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=begin;i<end;i++)
            if(bullets[i].state==BULLET_ACTIVE && bullets[i].blendMode==DX_BLENDMODE_NOBLEND) drawLiveBullet(i);
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        for(i=begin;i<end;i++)
            if(bullets[i].state==BULLET_ACTIVE && bullets[i].blendMode==DX_BLENDMODE_ADD &&
               bullets[i].blendParam==255) drawLiveBullet(i);
        for(i=begin;i<end;i++)
            if(bullets[i].state==BULLET_APPEARING || bullets[i].state==BULLET_DISAPPEARING ||
               (bullets[i].state==BULLET_ACTIVE && bullets[i].blendMode!=DX_BLENDMODE_NOBLEND &&
                (bullets[i].blendMode!=DX_BLENDMODE_ADD || bullets[i].blendParam!=255)))
            {
                if(bullets[i].state==BULLET_ACTIVE)
                {
                    SetDrawBlendMode(bullets[i].blendMode,bullets[i].blendParam);
                    drawLiveBullet(i);
                }
                else if(bullets[i].state==BULLET_APPEARING) drawAppearingBullet(i);
                else if(bullets[i].state==BULLET_DISAPPEARING) drawDisappearingBullet(i);
            }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void updateBossPhaseTimer()
{
    if (bossState.phaseResultTimer != 0)
        bossState.phaseResultTimer--;
    if (bossState.phase == BOSS_PHASE_NONE)
        return;
    if (bossState.phase == BOSS_PHASE_SPELL) {
        if (bossState.phaseTitleActive != 0) {
            if (184.0 <= bossState.titleSlide && bossState.titleSlide <= 216.0) {
                bossState.titleSlide -= 0.6;
                bossState.titleOpacity -= 1.5;
            } else if (bossState.titleSlide <= 0.0) {
                bossState.titleSlide -= 12.0;
                bossState.titleOpacity -= 3.0;
                if (bossState.titleOpacity <= 0.0)
                    bossState.phaseTitleActive = 0;
            } else {
                bossState.titleSlide -= 12.0;
            }
        }
        if (bossState.titleY > 19.0) {
            if (bossState.titleX > FMX)
                approachValue(&bossState.titleX,383.0,12.0);
            else
                approachValue(&bossState.titleY,19.0,12.0);
        }
        if (bossState.phaseSeconds < bossState.phaseDuration - 5)
            bossState.bonus -= bossState.bonusDecay;
    }
    if (bossState.phaseFrame++ == 59) {
        bossState.phaseFrame = 0;
        if (bossState.phaseSeconds-- == 0)
            finishBossPhase(BOSS_TIME_UP);
    }
}

void drawFieldFrame()
{
    DrawGraph(0,0,frameGraphs[0],FALSE);
    DrawGraph(FX,0,frameGraphs[1],FALSE);
    DrawGraph(FX,FY+FMY,frameGraphs[2],FALSE);
    DrawGraph(FX+FMX,0,frameGraphs[3],FALSE);
    drawHud();
    if(bossState.active!=0 && bossState.showMarker!=0 && 0.0<enemies[bossState.enemyIndex].x && enemies[bossState.enemyIndex].x<FMX)
        DrawRotaGraph((int)enemies[bossState.enemyIndex].x+FX,472,1.0,0.0,overlayGraphs[6],TRUE);
}

void graph_develop()
{
    DrawFormatString(0,0,GetColor(255,255,255),"%d",sceneFrame);
}

void drawScene()
{
    if(bright_set.brt!=255) SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
    drawScenery();
    if(pauseState != PAUSE_MENU || practiceMode!=0 || false)
    {
        if(bright_set.brt!=255) SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
        drawEffectsEarly();
        drawPlayerAttacks();
        drawItems();
        drawEnemies();
        if(bright_set.brt!=255) SetDrawBright(254,254,254);
        drawBombEffect();
        drawPlayerSprite();
        if(bright_set.brt!=255) SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
        drawBullets();
        drawEffectsLate();
        if(bright_set.brt!=255) SetDrawBright(254,254,254);
        if(CheckStatePadOrKey(configpad.slow)>0)
            DrawRotaGraphFdF(player.x,player.y,1.0,0.0,focusGraphs[0],TRUE);
    }
    if(bright_set.brt!=255) SetDrawBright(254,254,254);
    drawDialogue();
    drawBossHud();
    drawBombCaption();
    drawStageBanners();
    drawFieldFrame();
    drawWhiteFlash();
#ifndef NDEBUG
    graph_develop();
#endif
    draw_fps(572,465);
    if(ending.fade>=1)
    {
        SetDrawBlendMode(DX_BLENDMODE_SUB,ending.fade);
        DrawBox(0,0,640,480,GetColor(255,255,255),TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        ending.fade++;
    }
}
