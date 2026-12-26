#include "../include/GV.h"

void stageTwoOpening()
{
    int enemy;
    if(sceneFrame==1)playMusic(BGM_STAGE3);
    else if(sceneFrame==20)
    {
        for(int i=0;i<=9;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i<=1)enemies[enemy].kind=FAIRY_GREEN;
                else if(i<=3)enemies[enemy].kind=FAIRY_BLUE;
                else enemies[enemy].kind=FAIRY_RED;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].dropCount=1;
                enemies[enemy].update=43;
                enemies[enemy].x=192.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=i%2!=0?9.0-floor(i*0.5)*2.0:floor(i*0.5)*2.0+(-9.0);
                enemies[enemy].value[1]=enemies[enemy].value[0];
            }
        }
    }
    else if(sceneFrame==140)startStageTitle();
    else if(sceneFrame==400)
    {
        for(int i=0;i<=9;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i<=1)enemies[enemy].kind=FAIRY_GREEN;
                else if(i<=3)enemies[enemy].kind=FAIRY_BLUE;
                else enemies[enemy].kind=FAIRY_RED;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].dropCount=1;
                enemies[enemy].update=44;
                enemies[enemy].x=32.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=(9-i)*2;
                enemies[enemy].value[1]=enemies[enemy].value[0]*0.3;
                enemies[enemy].counter[0]=selectDifficulty(5,4,4,4);
            }
        }
    }
    else if(sceneFrame==520)
    {
        for(int i=0;i<=9;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i<=1)enemies[enemy].kind=FAIRY_GREEN;
                else if(i<=3)enemies[enemy].kind=FAIRY_BLUE;
                else enemies[enemy].kind=FAIRY_RED;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].dropCount=1;
                enemies[enemy].update=44;
                enemies[enemy].x=352.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=-(9-i)*2;
                enemies[enemy].value[1]=enemies[enemy].value[0]*0.3;
                enemies[enemy].counter[0]=selectDifficulty(5,4,4,4);
            }
        }
    }
    else if(sceneFrame==640 || sceneFrame==720 || sceneFrame==1200 || sceneFrame==1320)
    {
        int count,interval;
        if(sceneFrame<=720)
        {
            count=4;
            interval=selectDifficulty(25,14,10,8);
        }
        else
        {
            count=8;
            interval=selectDifficulty(35,25,16,12);
        }
        // Even with no kills or exits, only 55 fairies have entered by frame 1320.
        for(int i=0;i<count;i++)
        {
            if(sceneFrame==640 || sceneFrame==1200)
            {
                enemy=allocateBasicEnemy();
                if(enemy!=-1)enemies[enemy].kind=FAIRY_GREEN;
            }
            else
            {
                enemy=allocateBasicEnemy();
                if(enemy!=-1)enemies[enemy].kind=FAIRY_RED;
            }
            enemies[enemy].maxHealth=50;
            enemies[enemy].health=50;
            enemies[enemy].dropCount=1;
            enemies[enemy].value[0]=-256.0;
            enemies[enemy].value[1]=128.0;
            enemies[enemy].value[2]=i*(PI2)/count;
            enemies[enemy].x=enemies[enemy].value[0]+cos(enemies[enemy].value[2])*100.0;
            enemies[enemy].y=enemies[enemy].value[1]+sin(enemies[enemy].value[2])*100.0;
            enemies[enemy].counter[0]=interval;
            enemies[enemy].update=45;
        }
    }
    else if(sceneFrame==900)
    {
        enemy=allocateBasicEnemy();
        if(enemy!=-1)
        {
            enemies[enemy].kind=FAIRY_MAGENTA;
            enemies[enemy].maxHealth=2800;
            enemies[enemy].health=2800;
            enemies[enemy].dropCount=1;
            enemies[enemy].update=46;
            enemies[enemy].x=192.0;
            enemies[enemy].y=-20.0;
            enemies[enemy].moveY=12.0;
            enemies[enemy].value[0]=0.0;
            enemies[enemy].value[1]=selectDifficulty(0.32,0.288,0.26,0.23);
            enemies[enemy].value[2]=selectDifficulty(1.3,1.6,2.4,2.8);
            enemies[enemy].counter[0]=selectDifficulty(6,5,4,3);
            enemies[enemy].counter[1]=0;
            enemies[enemy].counter[2]=selectDifficulty(6,7,8,9);
            enemies[enemy].counter[3]=selectDifficulty(60,50,40,30);
        }
    }
    else if(sceneFrame>=1480 && sceneFrame<=1620)
    {
        if(sceneFrame%20==0)
        {
            if(sceneFrame==1480)
            {
                scratchCounters[0]=120;
                scratchCounters[1]=200;
                scratchCounters[2]=0;
            }
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=FAIRY_RED;
                enemies[enemy].maxHealth=60;
                enemies[enemy].health=60;
                enemies[enemy].dropCount=1;
                enemies[enemy].update=47;
                enemies[enemy].x=scratchCounters[2]*300+42;
                enemies[enemy].y=468.0;
                enemies[enemy].moveX=2-scratchCounters[2]*4;
                enemies[enemy].counter[0]=selectDifficulty(60,50,40,30);
                enemies[enemy].counter[1]=nextSequenceValue(enemies[enemy].counter[0]-1);
                scratchCounters[2]=1-scratchCounters[2];
            }
        }
    }
    else if(sceneFrame>=2000 && sceneFrame<=2300)
    {
        if(sceneFrame%15==0)
        {
            if(sceneFrame==1480)scratchCounters[2]=0;
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=scratchCounters[2];
                enemies[enemy].maxHealth=scratchCounters[2]>=3?300:150;
                enemies[enemy].health=enemies[enemy].maxHealth;
                enemies[enemy].dropCount=scratchCounters[2]<3?2:1;
                enemies[enemy].update=48;
                enemies[enemy].x=384.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].moveX=-0.8-sceneFrame%17*0.11;
                enemies[enemy].moveY=sceneFrame%6*1.5+1.2;
                scratchCounters[2]++;
                if(scratchCounters[2]==5)scratchCounters[2]=0;
            }
        }
    }
    else if(sceneFrame==2500)
    {
        for(int i=0;i<=30;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i==0)
                {
                    enemies[enemy].kind=FAIRY_MAGENTA;
                    enemies[enemy].maxHealth=2000;
                    enemies[enemy].health=2000;
                    enemies[enemy].dropCount=1;
                }
                else if(i<=4)
                {
                    enemies[enemy].kind=FAIRY_YELLOW;
                    enemies[enemy].maxHealth=200;
                    enemies[enemy].health=200;
                    enemies[enemy].dropCount=1;
                    enemies[enemy].counter[3]=255;
                    enemies[enemy].counter[4]=255;
                    enemies[enemy].counter[5]=0;
                }
                else if(i<=8)
                {
                    enemies[enemy].kind=FAIRY_CYAN;
                    enemies[enemy].maxHealth=200;
                    enemies[enemy].health=200;
                    enemies[enemy].dropCount=1;
                    enemies[enemy].counter[3]=0;
                    enemies[enemy].counter[4]=255;
                    enemies[enemy].counter[5]=255;
                }
                else if(i<=12)
                {
                    enemies[enemy].kind=FAIRY_GREEN;
                    enemies[enemy].maxHealth=100;
                    enemies[enemy].health=100;
                    enemies[enemy].dropCount=3;
                    enemies[enemy].counter[3]=0;
                    enemies[enemy].counter[4]=255;
                    enemies[enemy].counter[5]=0;
                }
                else if(i<=22)
                {
                    enemies[enemy].kind=FAIRY_BLUE;
                    enemies[enemy].maxHealth=100;
                    enemies[enemy].health=100;
                    enemies[enemy].dropCount=3;
                    enemies[enemy].counter[3]=0;
                    enemies[enemy].counter[4]=0;
                    enemies[enemy].counter[5]=255;
                }
                else
                {
                    enemies[enemy].kind=FAIRY_RED;
                    enemies[enemy].maxHealth=100;
                    enemies[enemy].health=100;
                    enemies[enemy].dropCount=3;
                    enemies[enemy].counter[3]=255;
                    enemies[enemy].counter[4]=0;
                    enemies[enemy].counter[5]=0;
                }
                enemies[enemy].update=49;
                enemies[enemy].x=192.0;
                enemies[enemy].y=i==0?-20.0:-35.0-ceil(i/2.0);
                enemies[enemy].moveY=7.0;
                scratchCounters[0]=selectDifficulty(80,45,28,20);
                if(i==0)enemies[enemy].value[0]=0.0;
                else if(i%2==1)
                {
                    enemies[enemy].value[0]=(-1.0-floor(i/2.0))*0.5;
                    enemies[enemy].counter[0]=0;
                    enemies[enemy].value[2]=-PI/2+enemies[enemy].value[0];
                }
                else
                {
                    enemies[enemy].value[0]=floor(i/2.0)*0.5;
                    enemies[enemy].counter[0]=scratchCounters[0]/2;
                    enemies[enemy].value[2]=-PI/2+enemies[enemy].value[0];
                }
                enemies[enemy].value[1]=enemies[enemy].value[0];
            }
        }
    }
    else if(sceneFrame==3000)
    {
        enemy=allocateBasicEnemy();
        if(enemy!=-1)
        {
            enemies[enemy].kind=FAIRY_MAGENTA;
            enemies[enemy].maxHealth=11000;
            enemies[enemy].health=11000;
            enemies[enemy].dropCount=1;
            enemies[enemy].update=50;
            enemies[enemy].x=232.0;
            enemies[enemy].y=-30.0;
            enemies[enemy].counter[0]=selectDifficulty(11,9,7,5);
            enemies[enemy].counter[1]=255;
            enemies[enemy].counter[2]=selectDifficulty(4,7,11,15);
            enemies[enemy].value[0]=PI2/enemies[enemy].counter[2];
            enemies[enemy].value[1]=selectDifficulty(1.5,2.0,2.5,2.8);
            enemies[enemy].value[2]=0.0;
            enemies[enemy].value[3]=0.1;
        }
    }
    else if(sceneFrame==3800)
    {
        clearAllProjectiles(FORCE_CLEAR_BULLET);
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
