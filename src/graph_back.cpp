#include "../include/GV.h"

void updateBossEffects()
{
    if (bossState.blueMode == BOSS_BLUE_SHRINK) {
        approachValue(&bossState.blueX,enemies[bossState.enemyIndex].x,20.0);
        approachValue(&bossState.blueY,enemies[bossState.enemyIndex].y,20.0);
        bossState.blueScale -= bossState.blueDecay;
    } else if (bossState.blueMode == BOSS_BLUE_GROW) {
        approachValue(&bossState.blueX,enemies[bossState.enemyIndex].x,20.0);
        approachValue(&bossState.blueY,enemies[bossState.enemyIndex].y,20.0);
        approachValue(&bossState.blueScale,1.01,24.0);
        if (bossState.blueScale >= 1.0) {
            bossState.blueMode = BOSS_BLUE_SHRINK;
            bossState.blueScale = 1.0;
        }
    }
    if (bossState.redMode == BOSS_RED_PULSE || bossState.redMode == BOSS_RED_DETACHED) {
        bossState.redAngle -= 6.0;
        bossState.redPulseAngle += 0.052;
    } else if (bossState.redMode == BOSS_RED_GROW) {
        bossState.redPercent += 2.0;
        bossState.redAngle -= bossState.redSpeed;
        bossState.redSpeed *= bossState.redDamping;
        bossState.redDamping -= 0.002;
        if (bossState.redPercent >= 100.0) {
            bossState.redMode = BOSS_RED_PULSE;
            bossState.redPercent = 100.0;
            bossState.redPulseAngle = PI/2;
        }
    } else if (bossState.redMode == BOSS_RED_SHRINK) {
        approachValue(&bossState.redPercent,0.0,40.0);
        bossState.redAngle -= 6.0;
        bossState.redPulseAngle += 0.052;
    }
}

void startSceneMovies(int rewind)
{
    switch (sceneMode) {
    case 0:
    case 2:
        if (rewind)
            SeekMovieToGraph(sceneGraphs[0], 0);
        PlayMovieToGraph(sceneGraphs[0]);
        break;
    case 1:
        if (rewind)
            SeekMovieToGraph(sceneGraphs[NARUKO_STAGE_MOVIE], 0);
        switch (backgroundCounters[0]) {
        case NARUKO_APPROACH:
            PlayMovieToGraph(sceneGraphs[NARUKO_STAGE_MOVIE]);
            break;
        case NARUKO_FADE_IN:
            PlayMovieToGraph(sceneGraphs[NARUKO_STAGE_MOVIE]);
            PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_A]);
            break;
        case NARUKO_PLAY_A:
            PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_A]);
            break;
        case NARUKO_FADE_TO_B:
            PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_A]);
            PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_B]);
            break;
        case NARUKO_PLAY_B:
            PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_B]);
            break;
        case NARUKO_FADE_TO_A:
            PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_B]);
            // Slot 5 is not loaded with the two copies of back201.wmv.
            PlayMovieToGraph(sceneGraphs[5]);
            break;
        }
        break;
    }
}

void pauseSceneMovies()
{
    switch (sceneMode) {
    case 0:
    case 2:
        PauseMovieToGraph(sceneGraphs[0]);
        break;
    case 1:
        PauseMovieToGraph(sceneGraphs[NARUKO_STAGE_MOVIE]);
        PauseMovieToGraph(sceneGraphs[NARUKO_MOVIE_A]);
        PauseMovieToGraph(sceneGraphs[NARUKO_MOVIE_B]);
        break;
    }
}

void drawStageBackground0()
{
    DrawGraphFd(0,0,sceneGraphs[0],0);
}

void drawStageBackground1()
{
    switch(backgroundCounters[0]) {
    case NARUKO_APPROACH:
        DrawGraphFd(0,0,sceneGraphs[NARUKO_STAGE_MOVIE],0);
        break;
    case NARUKO_FADE_IN:
        setScaledDrawBright(0.1,0.7,1.0);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_MOVIE_A],1);
        SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,backgroundCounters[1]);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_STAGE_MOVIE],0);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        break;
    case NARUKO_PLAY_A:
        setScaledDrawBright(0.1,0.7,1.0);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_MOVIE_A],1);
        SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
        break;
    case NARUKO_FADE_TO_B:
        setScaledDrawBright(0.1,0.7,1.0);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_MOVIE_B],0);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,backgroundCounters[1]);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_MOVIE_A],1);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
        break;
    case NARUKO_PLAY_B:
        setScaledDrawBright(0.1,0.7,1.0);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_MOVIE_B],0);
        SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
        break;
    case NARUKO_FADE_TO_A:
        setScaledDrawBright(0.1,0.7,1.0);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_MOVIE_A],1);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,backgroundCounters[1]);
        DrawGraphFd(0,0,sceneGraphs[NARUKO_MOVIE_B],0);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
        break;
    }
}

void drawStageBackground2()
{
    if(pauseState == PAUSE_NONE && GetMovieStateToGraph(sceneGraphs[0])==0)
        startSceneMovies(1);
    setScaledDrawBright(0.8,1.0,1.0);
    DrawGraphFd(0,0,sceneGraphs[0],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground2Variant()
{
    DrawGraphFd(0,0,sceneGraphs[1],0);
}

void drawBossBackground2Default()
{
    setScaledDrawBright(0.8,0.2,0.5);
    DrawGraphFd(0,0,sceneGraphs[2],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground7Sub3()
{
    setScaledDrawBright(0.4,0.2,0.3);
    DrawGraphFd(0,0,sceneGraphs[2],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawStageBackground3()
{
    DrawGraphFd(0,(int)backgroundValues[0],sceneGraphs[0],0);
}

void drawBossBackground5Default()
{
    setScaledDrawBright(0.3,0.3,0.3);
    DrawGraphFd(-160,-80,sceneGraphs[3],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground7Sub6()
{
    SetDrawBlendMode(DX_BLENDMODE_ADD,76);
    DrawGraphFd(-160,-80,sceneGraphs[3],0);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawBossBackground6Variant()
{
    setScaledDrawBright(0.3,0.3,0.3);
    DrawGraphFd(-160,-80,sceneGraphs[4],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground7Sub7()
{
    SetDrawBlendMode(DX_BLENDMODE_ADD,255);
    setScaledDrawBright(backgroundValues[7],backgroundValues[8],backgroundValues[9]);
    DrawGraphFd((int)backgroundValues[2],(int)backgroundValues[3],sceneGraphs[3],0);
    setScaledDrawBright(1.0,1.0,1.0);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

const int NARUKO_HOLD_FRAMES = 1920;
const int EXTRA_SCROLL_SPAN = 768;

void updateScenery()
{
    switch(sceneMode) {
    case 0:
        backgroundValues[0]+=2.5;
        backgroundValues[1]+=2.5;
        if(backgroundValues[0]>=FMY+KONOHA_MARGIN) backgroundValues[0]-=FMY+2*KONOHA_MARGIN;
        if(backgroundValues[1]>=FMY+KONOHA_MARGIN) backgroundValues[1]-=FMY+2*KONOHA_MARGIN;
        break;
    case 1:
        backgroundValues[0]+=0.02;
        switch(backgroundCounters[0]) {
        case NARUKO_FADE_IN:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=NARUKO_PLAY_A; backgroundCounters[1]=NARUKO_HOLD_FRAMES;
                DeleteGraph(sceneGraphs[NARUKO_STAGE_MOVIE]);
            }
            break;
        case NARUKO_PLAY_A:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=NARUKO_FADE_TO_B; backgroundCounters[1]=255;
                SeekMovieToGraph(sceneGraphs[NARUKO_MOVIE_B],0);
                PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_B]);
            }
            break;
        case NARUKO_FADE_TO_B:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=NARUKO_PLAY_B; backgroundCounters[1]=NARUKO_HOLD_FRAMES;
                PauseMovieToGraph(sceneGraphs[NARUKO_MOVIE_A]);
            }
            break;
        case NARUKO_PLAY_B:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=NARUKO_FADE_TO_A; backgroundCounters[1]=255;
                SeekMovieToGraph(sceneGraphs[NARUKO_MOVIE_A],0);
                PlayMovieToGraph(sceneGraphs[NARUKO_MOVIE_A]);
            }
            break;
        case NARUKO_FADE_TO_A:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=NARUKO_PLAY_A; backgroundCounters[1]=NARUKO_HOLD_FRAMES;
                PauseMovieToGraph(sceneGraphs[NARUKO_MOVIE_B]);
            }
            break;
        }
        break;
    case 3:
        if(bossState.phase==BOSS_PHASE_SPELL) {
            backgroundValues[1]+=0.0065;
            backgroundValues[2]=sin(backgroundValues[1])*192.0;
        } else if(subMode==0 && sceneFrame>=450 && sceneFrame<=949) {
            backgroundValues[0]-=(sceneFrame-450)/2500.0;
        } else if(sceneFrame>=950 && backgroundValues[0]>-1552.0) {
            backgroundValues[0]-=0.2;
        }
        break;
    case 4:
        setFieldViewport(backgroundValues[5],backgroundValues[6]);
        break;
    case 5:
        if(bossState.phase==BOSS_PHASE_SPELL) {
            if(sceneProgress==1) {
                backgroundValues[5]+=0.0065;
                backgroundValues[6]=sin(backgroundValues[5])*192.0;
            }
        } else {
            approachValue(&backgroundValues[0],192.0-(player.x-192.0)*1.2,40.0);
            approachValue(&backgroundValues[1],backgroundValues[0],40.0);
            approachValue(&backgroundValues[2],backgroundValues[4]-(player.y-224.0)*0.02,40.0);
            approachValue(&backgroundValues[3],backgroundValues[2],40.0);
            setFieldViewport(backgroundValues[1],backgroundValues[3]);
        }
        break;
    case STAGE_EXTRA:
        if(bossState.phase==BOSS_PHASE_SPELL) {
            backgroundValues[4]-=0.002;
            backgroundValues[2]=cos(backgroundValues[4])*500.0+192.0-1075.0;
            backgroundValues[3]=sin(backgroundValues[4])*500.0+224.0-1075.0;
        } else if(subMode<=1 && sceneProgress<=3) {
            if(backgroundValues[0]<EXTRA_SCROLL_SPAN) backgroundValues[0]+=1.2;
            else {
                backgroundValues[0]-=2*EXTRA_SCROLL_SPAN;
                backgroundCounters[0]=-nextSequenceValue(300);
            }
            if(backgroundValues[1]<EXTRA_SCROLL_SPAN) backgroundValues[1]+=1.2;
            else {
                backgroundValues[1]-=2*EXTRA_SCROLL_SPAN;
                backgroundCounters[1]=-nextSequenceValue(300);
            }
            if(--backgroundCounters[2]==0) {
                backgroundCounters[2]=60;
                int color;
                do { color=nextSequenceValue(5); } while(color==backgroundCounters[3]);
                backgroundCounters[3]=color;
            }
        } else {
            backgroundValues[5]+=0.0039;
            backgroundValues[6]+=0.0055;
            double angle, radius, distance;
            radius=sin(backgroundValues[5])*40.0+50.0;
            distance=sqrt((player.x-192.0)*(player.x-192.0)+(player.y-224.0)*(player.y-224.0))*0.2;
            angle=atan2(224.0-player.y,192.0-player.x);
            setFieldViewport(cos(angle)*distance+192.0+cos(backgroundValues[6])*radius,
                             sin(angle)*distance+224.0+sin(backgroundValues[6])*radius);
        }
        break;
    case STAGE_OMNIVERSE:
        switch(subMode) {
        case BOSS_KONOHA:
            backgroundValues[0]+=2.5;
            backgroundValues[1]+=2.5;
            if(backgroundValues[0]>=FMY+KONOHA_MARGIN) backgroundValues[0]-=FMY+2*KONOHA_MARGIN;
            if(backgroundValues[1]>=FMY+KONOHA_MARGIN) backgroundValues[1]-=FMY+2*KONOHA_MARGIN;
            break;
        case BOSS_NARUKO: backgroundValues[0]+=0.02; break;
        case BOSS_KASUMI:
            backgroundValues[1]+=0.0065;
            backgroundValues[2]=sin(backgroundValues[1])*192.0;
            break;
        case BOSS_OTOHIME:
            backgroundValues[4]-=0.002;
            backgroundValues[2]=cos(backgroundValues[4])*500.0+192.0-1075.0;
            backgroundValues[3]=sin(backgroundValues[4])*500.0+224.0-1075.0;
            break;
        }
        break;
    }
}

void loadSceneGraphics(int stage)
{
    int graph;
    for (int i = 0; i <= 7; i++)
        DeleteGraph(sceneGraphs[i]);
    switch (stage) {
    case -1:
        sceneGraphs[0] = LoadGraph("dat/img/back/back000.jpg");
        sceneGraphs[1] = LoadGraph("dat/img/back/back001.png");
        sceneGraphs[2] = LoadGraph("dat/img/back/back002.png");
        break;
    case 0:
        backgroundValues[0] = -KONOHA_MARGIN;
        backgroundValues[1] = FMY/2;
        sceneGraphs[0] = LoadGraph("dat/img/back/back100.wmv");
        sceneGraphs[1] = LoadGraph("dat/img/back/back110.jpg");
        sceneGraphs[2] = LoadGraph("dat/img/back/back111.png");
        sceneGraphs[3] = LoadGraph("dat/img/back/back112.png");
        break;
    case 1:
        sceneGraphs[0] = LoadGraph("dat/img/back/back210.jpg");
        sceneGraphs[1] = LoadGraph("dat/img/back/back211.png");
        sceneGraphs[NARUKO_STAGE_MOVIE] = LoadGraph("dat/img/back/back200.wmv");
        sceneGraphs[NARUKO_MOVIE_A] = LoadGraph("dat/img/back/back201.wmv");
        sceneGraphs[NARUKO_MOVIE_B] = LoadGraph("dat/img/back/back201.wmv");
        break;
    case 2:
        sceneGraphs[0] = LoadGraph("dat/img/back/back300.wmv");
        sceneGraphs[1] = LoadGraph("dat/img/back/back310.jpg");
        sceneGraphs[2] = LoadGraph("dat/img/back/back311.png");
        break;
    case 3:
        sceneGraphs[0] = LoadGraph("dat/img/back/back400.jpg");
        sceneGraphs[1] = LoadGraph("dat/img/back/back410.jpg");
        sceneGraphs[2] = LoadGraph("dat/img/back/back411.jpg");
        backgroundValues[0] = 0.0;
        backgroundValues[1] = 0.0;
        backgroundValues[2] = sin(backgroundValues[1]) * 192.0;
        break;
    case 4:
        ObjectNum = 0;
        graph = LoadGraph("dat/img/back/back500.jpg");
        IniObj(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,124,40,1);
        graph = LoadGraph("dat/img/back/back501.jpg");
        IniObj(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,324,40,1);
        graph = LoadGraph("dat/img/back/back502.jpg");
        IniObj(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,524,40,1);
        graph = LoadGraph("dat/img/back/back500.jpg");
        IniObj(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,124,440,1);
        graph = LoadGraph("dat/img/back/back501.jpg");
        IniObj(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,324,440,1);
        graph = LoadGraph("dat/img/back/back502.jpg");
        IniObj(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,524,440,1);
        graph = LoadGraph("dat/img/back/back503.jpg");
        IniObj(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,24,340,1);
        IniObj(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,24,140,1);
        IniObj(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,624,340,1);
        IniObj(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,624,140,1);
        backgroundValues[0] = 0.0;
        backgroundValues[1] = 0.0;
        backgroundValues[2] = 0.0;
        backgroundValues[3] = 0.0;
        backgroundValues[4] = sin(backgroundValues[2]) * 60.0;
        backgroundValues[5] = cos(backgroundValues[0]) * backgroundValues[4] + 192.0;
        backgroundValues[6] = sin(backgroundValues[0]) * backgroundValues[4] + 224.0;
        backgroundValues[10] = 1.0;
        backgroundValues[11] = 1.0;
        backgroundValues[12] = 1.0;
        sceneGraphs[0] = LoadGraph("dat/img/back/back510.jpg");
        sceneGraphs[1] = LoadGraph("dat/img/back/back002.png");
        sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp");
        break;
    case 5:
        ObjectNum = 0;
        graph = LoadGraph("dat/img/back/back600.png");
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,324,-40,3);
        graph = LoadGraph("dat/img/back/back601.png");
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,-476,-40,3);
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,-276,-40,3);
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,-76,-40,3);
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,124,-40,3);
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,524,-40,3);
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,724,-40,3);
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,924,-40,3);
        IniObj(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,1124,-40,3);
        backgroundValues[0] = 192.0 - (player.x - 192.0) * 1.2;
        backgroundValues[1] = backgroundValues[0];
        backgroundValues[4] = -150.0;
        backgroundValues[2] = backgroundValues[4] - (player.y - 224.0) * 0.02;
        backgroundValues[3] = backgroundValues[2];
        sceneGraphs[1] = LoadGraph("dat/img/back/back002.png");
        sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp");
        sceneGraphs[3] = LoadGraph("dat/img/back/back610.jpg");
        sceneGraphs[4] = LoadGraph("dat/img/back/back510.jpg");
        sceneGraphs[5] = LoadGraph("dat/img/back/back410.jpg");
        sceneGraphs[6] = LoadGraph("dat/img/back/back411.jpg");
        backgroundValues[1] = 0.0;
        backgroundValues[2] = sin(backgroundValues[1]) * 192.0;
        break;
    case STAGE_EXTRA:
        sceneGraphs[0] = LoadGraph("dat/img/back/back700.png");
        sceneGraphs[5] = LoadGraph("dat/img/back/back700.png");
        backgroundValues[0] = 0.0;
        backgroundValues[1] = -EXTRA_SCROLL_SPAN;
        backgroundCounters[0] = -nextSequenceValue(300);
        backgroundCounters[1] = -nextSequenceValue(300);
        backgroundCounters[2] = 60;
        backgroundCounters[3] = nextSequenceValue(5);
        sceneGraphs[4] = LoadGraph("dat/img/back/back610.jpg");
        if (playerCharacter == 0) {
            sceneGraphs[3] = LoadGraph("dat/img/back/back710.png");
            backgroundValues[7] = 0.3;
            backgroundValues[8] = 0.3;
            backgroundValues[9] = 0.3;
        } else if (playerCharacter == 1) {
            sceneGraphs[3] = LoadGraph("dat/img/back/back712.png");
            backgroundValues[7] = 0.7;
            backgroundValues[8] = 0.7;
            backgroundValues[9] = 0.7;
        } else {
            sceneGraphs[3] = LoadGraph("dat/img/back/back711.png");
            backgroundValues[7] = 0.5;
            backgroundValues[8] = 0.5;
            backgroundValues[9] = 0.5;
        }
        backgroundValues[4] = GetRand(6283) * 0.001;
        backgroundValues[2] = cos(backgroundValues[4]) * 500.0 + 192.0 - 1075.0;
        backgroundValues[3] = sin(backgroundValues[4]) * 500.0 + 224.0 - 1075.0;
        sceneGraphs[1] = LoadGraph("dat/img/back/back002.png");
        sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp");
        ObjectNum = 0;
        graph = LoadGraph("dat/img/back/back701.bmp");
        IniObj(graph,512,0,0,512,512,100,100,0,200,0,-200,-400,324,234,8);
        backgroundValues[5] = 0.0;
        backgroundValues[6] = 0.0;
        break;
    case STAGE_OMNIVERSE:
        switch (subMode) {
        case BOSS_KONOHA:
            backgroundValues[0] = -KONOHA_MARGIN;
            backgroundValues[1] = FMY/2;
            sceneGraphs[1] = LoadGraph("dat/img/back/back110.jpg");
            sceneGraphs[2] = LoadGraph("dat/img/back/back111.png");
            sceneGraphs[3] = LoadGraph("dat/img/back/back112.png");
            break;
        case BOSS_NARUKO:
            backgroundValues[0] = 0.0;
            sceneGraphs[0] = LoadGraph("dat/img/back/back210.jpg");
            sceneGraphs[1] = LoadGraph("dat/img/back/back211.png");
            break;
        case BOSS_MIYO:
            sceneGraphs[1] = LoadGraph("dat/img/back/back310.jpg");
            break;
        case BOSS_TUBAME:
            sceneGraphs[2] = LoadGraph("dat/img/back/back311.png");
            break;
        case BOSS_KASUMI:
            sceneGraphs[1] = LoadGraph("dat/img/back/back410.jpg");
            sceneGraphs[2] = LoadGraph("dat/img/back/back411.jpg");
            break;
        case BOSS_MEGUMI:
            sceneGraphs[0] = LoadGraph("dat/img/back/back510.jpg");
            sceneGraphs[1] = LoadGraph("dat/img/back/back002.png");
            sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp");
            if (playerCharacter == 0) {
                backgroundValues[10] = 0.4;
                backgroundValues[11] = 0.1;
                backgroundValues[12] = 0.1;
            } else if (playerCharacter == 1) {
                backgroundValues[10] = 0.1;
                backgroundValues[11] = 0.1;
                backgroundValues[12] = 0.4;
            } else {
                backgroundValues[10] = 0.1;
                backgroundValues[11] = 0.4;
                backgroundValues[12] = 0.1;
            }
            break;
        case BOSS_MIKOTO:
            sceneGraphs[3] = LoadGraph("dat/img/back/back610.jpg");
            break;
        case BOSS_OTOHIME:
            if (playerCharacter == 0) {
                sceneGraphs[3] = LoadGraph("dat/img/back/back710.png");
                backgroundValues[7] = 0.15;
                backgroundValues[8] = 0.15;
                backgroundValues[9] = 0.15;
            } else if (playerCharacter == 1) {
                sceneGraphs[3] = LoadGraph("dat/img/back/back712.png");
                backgroundValues[7] = 0.3;
                backgroundValues[8] = 0.3;
                backgroundValues[9] = 0.3;
            } else {
                sceneGraphs[3] = LoadGraph("dat/img/back/back711.png");
                backgroundValues[7] = 0.15;
                backgroundValues[8] = 0.15;
                backgroundValues[9] = 0.15;
            }
            sceneGraphs[1] = LoadGraph("dat/img/back/back002.png");
            sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp");
            backgroundValues[4] = GetRand(6283) * 0.001;
            backgroundValues[2] = cos(backgroundValues[4]) * 500.0 + 192.0 - 1075.0;
            backgroundValues[3] = sin(backgroundValues[4]) * 500.0 + 224.0 - 1075.0;
            break;
        }
        break;
    }
}

void drawBossBackground0()
{
    setScaledDrawBright(0.02,0.1,0.0);
    DrawGraphFd(0,0,sceneGraphs[1],1);
    double rate=backgroundValues[0]<=0.0?0.0:backgroundValues[0]/(FMY+KONOHA_MARGIN);
    setScaledDrawBright(rate*0.55,0.3,0.1-rate*0.1);
    DrawRotaGraphFdF(192.0,backgroundValues[0],1.0,0.0,sceneGraphs[2],1);
    rate=backgroundValues[1]<=0.0?0.0:backgroundValues[1]/(FMY+KONOHA_MARGIN);
    setScaledDrawBright(rate*0.55,0.3,0.1-rate*0.1);
    DrawRotaGraphFdF(192.0,backgroundValues[1],1.0,0.0,sceneGraphs[3],1);
    SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
}

void drawBossBackground1()
{
    setScaledDrawBright(0.1,0.1,0.5);
    DrawGraphFd(0,0,sceneGraphs[0],1);
    setScaledDrawBright(1.0,1.0,1.0);
    SetDrawBlendMode(DX_BLENDMODE_ADD,255);
    DrawRotaGraphFdF(192.0,224.0,1.2,backgroundValues[0],sceneGraphs[1],1);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    SetDrawBright(bright_set.brt,bright_set.brt,bright_set.brt);
}

void drawBossBackground3()
{
    SetDrawBlendMode(DX_BLENDMODE_ADD,64);
    DrawRotaGraphFdF(192.0+backgroundValues[2],224.0,1.024,0.0,sceneGraphs[1],0);
    DrawRotaGraphFdF(192.0-backgroundValues[2],224.0,1.024,0.0,sceneGraphs[2],0);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawBossBackground4()
{
    setScaledDrawBright(backgroundValues[10],backgroundValues[11],backgroundValues[12]);
    DrawRotaGraphFdF(192.0,224.0,1.0,0.0,sceneGraphs[0],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground5First()
{
    SetDrawBlendMode(DX_BLENDMODE_ADD,64);
    DrawRotaGraphFdF(192.0+backgroundValues[6],224.0,1.024,0.0,sceneGraphs[5],0);
    DrawRotaGraphFdF(192.0-backgroundValues[6],224.0,1.024,0.0,sceneGraphs[6],0);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawBossBackground5Later()
{
    setScaledDrawBright(0.5,0.5,0.5);
    DrawRotaGraphFdF(192.0,224.0,1.0,0.0,sceneGraphs[4],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground6Phase17()
{
    setScaledDrawBright(backgroundValues[7],backgroundValues[8],backgroundValues[9]);
    if(playerCharacter==2) {
        DrawRotaGraphFdF(192.0,144.0,12.0,-sceneFrame*0.0033,bulletGraphs[18][0],1);
        DrawRotaGraphFdF(192.0,304.0,12.0,-sceneFrame*0.006,bulletGraphs[18][0],1);
        DrawRotaGraphFdF(232.0,224.0,12.0,sceneFrame*0.005,bulletGraphs[18][0],1);
        DrawRotaGraphFdF(152.0,224.0,12.0,sceneFrame*0.008,bulletGraphs[18][0],1);
    } else {
        DrawRotaGraphFdF(192.0,224.0,6.0,-sceneFrame*0.0033,bulletGraphs[18][0],1);
        DrawRotaGraphFdF(192.0,224.0,4.0,sceneFrame*0.005,bulletGraphs[18][0],1);
    }
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground6Default()
{
    SetDrawBlendMode(DX_BLENDMODE_ALPHA,32);
    DrawGraphFd((int)backgroundValues[2],(int)backgroundValues[3],sceneGraphs[3],0);
    if(sceneProgress!=16)
        DrawRotaGraphFdF(157.0,174.0,1.0,0.0,bossPortraitGraphs[BOSS_OTOHIME][0],1);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawBackgroundOverlay()
{
    SetDrawBlendMode(DX_BLENDMODE_ADD,255);
    if(bossState.blueMode!=BOSS_BLUE_OFF) {
        DrawRotaGraphFdF(bossState.blueX,bossState.blueY,bossState.blueScale,sceneFrame*0.5,bossColorGraphs[1],1);
        DrawRotaGraphFdF(bossState.blueX,bossState.blueY,bossState.blueScale,sceneFrame*0.5,bossColorGraphs[1],1);
    }
    if(bossState.redMode==BOSS_RED_PULSE) {
        if(bossState.redTriple==0)
            DrawRotaGraphFdF(enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y,1.0+sin(bossState.redPulseAngle)*0.14,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
        else {
            for(int i=2;i<=4;i++) {
                if(enemies[scratchCounters[i]].active==1)
                    DrawRotaGraphFdF(enemies[scratchCounters[i]].x,enemies[scratchCounters[i]].y,1.0+sin(bossState.redPulseAngle)*0.14,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
            }
        }
    } else if(bossState.redMode==BOSS_RED_GROW) {
        if(bossState.redTriple==0)
            DrawRotaGraphFdF(enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y,bossState.redPercent*0.01+0.0014*bossState.redPercent,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
        else {
            DrawRotaGraphFdF(enemies[scratchCounters[2]].x,enemies[scratchCounters[2]].y,bossState.redPercent*0.01+0.0014*bossState.redPercent,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
            DrawRotaGraphFdF(enemies[scratchCounters[3]].x,enemies[scratchCounters[3]].y,bossState.redPercent*0.01+0.0014*bossState.redPercent,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
            DrawRotaGraphFdF(enemies[scratchCounters[4]].x,enemies[scratchCounters[4]].y,bossState.redPercent*0.01+0.0014*bossState.redPercent,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
        }
    } else if(bossState.redMode==BOSS_RED_DETACHED) {
        DrawRotaGraphFdF(scratchValues[0],scratchValues[1],1.0+sin(bossState.redPulseAngle)*0.14,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
    } else if(bossState.redMode==BOSS_RED_SHRINK) {
        DrawRotaGraphFdF(enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y,bossState.redPercent*0.01+0.0014*bossState.redPercent,degreesToRadians(bossState.redAngle),bossColorGraphs[0],1);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawStageBackground4()
{
    Main3Dbackground();
}

void drawStageBackground5()
{
    Main3Dbackground();
}

void drawStageBackground6()
{
    if(subMode<=1 && sceneProgress<=3) {
        switch(backgroundCounters[3]) {
        case 0: setScaledDrawBright(1.0,0.2,0.2); break;
        case 1: setScaledDrawBright(1.0,1.0,0.0); break;
        case 2: setScaledDrawBright(0.2,1.0,0.2); break;
        case 3: setScaledDrawBright(0.0,1.0,1.0); break;
        case 4: setScaledDrawBright(0.2,0.2,1.0); break;
        case 5: setScaledDrawBright(1.0,0.0,1.0); break;
        }
        DrawGraphFd(backgroundCounters[0],(int)backgroundValues[0],sceneGraphs[0],0);
        DrawGraphFd(backgroundCounters[1],(int)backgroundValues[1],sceneGraphs[5],0);
        setScaledDrawBright(1.0,1.0,1.0);
    } else Main3Dbackground();
}

void drawScenery()
{
    if(saveData.showBackground!=0)
    {
        SetDrawArea((int)dn.x+FX,(int)dn.y+FY,(int)dn.x+FX+FMX,(int)dn.y+FY+FMY);
        if(bossState.phase==BOSS_PHASE_SPELL || sceneMode==STAGE_OMNIVERSE)
        {
            switch(sceneMode)
            {
            case 0: drawBossBackground0();break;
            case 1: drawBossBackground1();break;
            case 2:
                if(subMode==1) drawBossBackground2Variant();
                else drawBossBackground2Default();
                break;
            case 3: drawBossBackground3();break;
            case 4: drawBossBackground4();break;
            case 5:
                if(subMode==1)
                {
                    if(sceneProgress==1) drawBossBackground5First();
                    else drawBossBackground5Later();
                }
                else drawBossBackground5Default();
                break;
            case STAGE_EXTRA:
                if(subMode==1) drawBossBackground6Variant();
                else if(sceneProgress==17) drawBossBackground6Phase17();
                else drawBossBackground6Default();
                break;
            case STAGE_OMNIVERSE:
                switch(subMode)
                {
                case BOSS_KONOHA: drawBossBackground0();break;
                case BOSS_NARUKO: drawBossBackground1();break;
                case BOSS_MIYO: drawBossBackground2Variant();break;
                case BOSS_TUBAME: drawBossBackground7Sub3();break;
                case BOSS_KASUMI: drawBossBackground3();break;
                case BOSS_MEGUMI: drawBossBackground4();break;
                case BOSS_MIKOTO: drawBossBackground7Sub6();break;
                case BOSS_OTOHIME: drawBossBackground7Sub7();break;
                }
                break;
            }
        }
        else
        {
            switch(sceneMode)
            {
            case 0: drawStageBackground0();break;
            case 1: drawStageBackground1();break;
            case 2: drawStageBackground2();break;
            case 3: drawStageBackground3();break;
            case 4: drawStageBackground4();break;
            case 5: drawStageBackground5();break;
            case STAGE_EXTRA: drawStageBackground6();break;
            }
        }
        SetDrawArea(0,0,640,480);
    }
    if(pauseState == PAUSE_NONE) updateBossEffects();
    drawBackgroundOverlay();
}
