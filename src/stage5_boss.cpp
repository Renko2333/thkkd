#include "../include/GV.h"

int createEnemyMarker(int kind,int colorIndex,int health,int update,double x,double y)
{
    int slot;
    switch(colorIndex)
    {
    case FAIRY_RED: slot = createEffect(kind,GetColor(255,0,0),x,y); break;
    case FAIRY_BLUE: slot = createEffect(kind,GetColor(0,0,255),x,y); break;
    case FAIRY_GREEN: slot = createEffect(kind,GetColor(0,255,0),x,y); break;
    case FAIRY_CYAN: slot = createEffect(kind,GetColor(0,128,128),x,y); break;
    case FAIRY_YELLOW: slot = createEffect(kind,GetColor(128,128,0),x,y); break;
    case FAIRY_MAGENTA: slot = createEffect(kind,GetColor(128,0,128),x,y); break;
    }
    effects[slot].enemyKind = colorIndex+FAIRY_NO_DROP;
    effects[slot].enemyHealth = health;
    effects[slot].enemyUpdate = update;
    return slot;
}

const int FAIRY_RING_INTERVAL = 42;

const int ORBIT_SHOTS = 12;
VECTOR stageVectors[ORBIT_SHOTS] = {0};

void stageFiveFinalEncounter()
{
    int enemy=bossState.enemyIndex;
    switch(sceneProgress) {
    case 0:
        approachValue(&backgroundValues[4],150.0,60.0);
        if(sceneFrame==300) initializeDialogue(TALK_MIKOTO);
        nextSequenceValue(0.0);
        break;
    case 1:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=80.0;
            beginBossIntro();
        }
        else if(sceneFrame==81) {
            enemies[enemy].x=192.0;
            enemies[enemy].y=80.0;
            scratchCounters[0]=0;
            scratchCounters[1]=120;
            scratchCounters[2]=selectDifficulty(11,7,9,7);
            scratchCounters[4]=selectDifficulty(13,11,11,11);
            scratchCounters[3]=selectDifficulty(220,210,200,190);
            scratchValues[0]=selectDifficulty(2.0,2.3,2.5,2.6);
            beginBossPhase(0,40,sceneMultiplier*15000);
            enemies[enemy].update=difficulty>1?110:109;
            enemies[enemy].counter[0]=1;
        }
        break;
    case 2:
        if(sceneFrame==1) {
            enemies[enemy].update=17;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=120.0;
            enemies[enemy].value[2]=40.0;
            enemies[enemy].value[3]=40.0;
        }
        else if(sceneFrame==100) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"誕生「瞬く光は子の息吹」"); break;
            case 1: strcpy(bossState.phaseDisplayName,"誕生「瞬く光は子の息吹」"); break;
            case 2: strcpy(bossState.phaseDisplayName,"海塩「光り輝く愛の結晶」"); break;
            case 3: strcpy(bossState.phaseDisplayName,"海水「命創造」"); break;
            }
            beginBossPhase(1,60,sceneMultiplier*13000,94);
            scratchCounters[0]=selectDifficulty(16,14,12,10);
            scratchCounters[1]=selectDifficulty(6,8,10,12);
            scratchValues[0]=selectDifficulty(260,280,300,320);
            scratchValues[1]=selectDifficulty(2.7,3.0,3.3,3.4);
        }
        else if(sceneFrame==160) {
            createEffect(12,GetColor(255,255,255),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].bossMotion=BOSS_ATTACK;
            enemies[enemy].bossFrameTime=0;
            enemies[enemy].bossFrame=0;
        }
        if(sceneFrame>=200) {
            if(sceneFrame==200) enemies[enemy].bossMotion=BOSS_IDLE;
            if(sceneFrame%scratchCounters[0]==0) {
                double enemyX,enemyY,deltaX,deltaY;
                do {
                    enemyX=nextSequenceValue(384.0);
                    enemyY=nextSequenceValue(scratchValues[0]);
                    deltaX=player.x-enemyX;
                    deltaY=player.y-enemyY;
                } while(sqrt(deltaX*deltaX+deltaY*deltaY)<=140.0);
                int colorIndex=nextSequenceValue(difficulty>2?5:4);
                int effectSlot=createEnemyMarker(14,colorIndex,colorIndex==FAIRY_MAGENTA?200:30,111,enemyX,enemyY);
                int n=allocateBasicEnemy();
                if(n!=-1) {
                    enemies[n].kind=effects[effectSlot].enemyKind;
                    enemies[n].maxHealth=effects[effectSlot].enemyHealth;
                    enemies[n].health=enemies[n].maxHealth;
                    enemies[n].update=effects[effectSlot].enemyUpdate;
                    enemies[n].x=effects[effectSlot].x;
                    enemies[n].y=effects[effectSlot].y;
                }
                switch(enemies[n].kind-FAIRY_NO_DROP) {
                case FAIRY_RED:
                    createProjectileSpread(15,1,255,0,0,0,255,enemies[n].x,enemies[n].y,scratchCounters[1],PI2/scratchCounters[1],3.5,0.0,0,2,0);
                    break;
                case FAIRY_BLUE:
                    createProjectileSpread(15,1,0,0,255,0,255,enemies[n].x,enemies[n].y,scratchCounters[1],PI2/scratchCounters[1],3.5,0.0,0,2,0);
                    break;
                case FAIRY_GREEN:
                    createProjectileSpread(15,1,0,255,0,0,255,enemies[n].x,enemies[n].y,scratchCounters[1],PI2/scratchCounters[1],3.5,0.0,0,2,0);
                    break;
                case FAIRY_CYAN:
                    createProjectileSpread(15,1,0,255,255,0,255,enemies[n].x,enemies[n].y,scratchCounters[1],PI2/scratchCounters[1],3.5,0.0,0,2,0);
                    break;
                case FAIRY_YELLOW:
                    createProjectileSpread(15,1,255,255,0,0,255,enemies[n].x,enemies[n].y,scratchCounters[1],PI2/scratchCounters[1],3.5,0.0,0,2,0);
                    break;
                case FAIRY_MAGENTA:
                    createProjectileSpread(15,1,255,0,255,0,255,enemies[n].x,enemies[n].y,scratchCounters[1],PI2/scratchCounters[1],3.5,0.0,0,2,0);
                    break;
                }
                if(difficulty>=2) {
                    createProjectileSpread(4,2,255,255,255,0,255,nextSequenceValue(4240.0)*0.1+(-20.0),-16.0-nextSequenceValue(400.0)*0.01,1,0.0,nextSequenceValue(200.0)*0.001+1.8,nextSequenceValue(120.0)*0.001+(PI/2-0.06),1,0,0);
                }
            }
            if(sceneFrame%480==190) {
                enemies[enemy].value[0]=player.x;
                enemies[enemy].value[1]=nextSequenceValue(600.0)*0.1+90.0;
                if(enemies[enemy].value[0]<120.0) enemies[enemy].value[0]=120.0;
                else if(enemies[enemy].value[0]>264.0) enemies[enemy].value[0]=264.0;
                enemies[enemy].value[0] += -10.0 + nextSequenceValue(20.0);
            }
        }
        break;
    case 3:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=selectDifficulty(100,100,100,224);
        }
        else if(sceneFrame==81) {
            enemies[enemy].x=192.0;
            enemies[enemy].y=selectDifficulty(100,100,100,224);
            scratchCounters[0]=0;
            scratchCounters[1]=120;
            scratchCounters[2]=selectDifficulty(15,13,7,7);
            scratchCounters[3]=selectDifficulty(19,15,13,13);
            scratchValues[0]=selectDifficulty(2.0,2.3,2.7,2.7);
            beginBossPhase(0,45,sceneMultiplier*15000);
        }
        else if(sceneFrame==100) {
            createEffect(12,GetColor(0,0,255),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].bossMotion=BOSS_ATTACK;
            enemies[enemy].bossFrameTime=0;
            enemies[enemy].bossFrame=0;
        }
        else if(sceneFrame==140) {
            int bulletIndex;
            if(difficulty==3) {
                bulletIndex=allocateProjectile(18,0,0,0,255,2,255,0);
                if(bulletIndex!=-1) {
                    bullets[bulletIndex].counter[0]=1;
                    bullets[bulletIndex].value[0]=224.0-enemies[enemy].y;
                    bullets[bulletIndex].value[1]=190.0;
                    bullets[bulletIndex].value[2]=0.0;
                    bullets[bulletIndex].value[3]=selectDifficulty(0.7,0.8,1.0,1.0)*0.021;
                    bullets[bulletIndex].value[4]=0.0;
                    bullets[bulletIndex].x=enemies[enemy].x;
                    bullets[bulletIndex].y=enemies[enemy].y;
                    bullets[bulletIndex].update=94;
                    bullets[bulletIndex].clearProtection=1;
                }
                bulletIndex=allocateProjectile(18,0,0,0,255,2,255,0);
                if(bulletIndex!=-1) {
                    bullets[bulletIndex].counter[0]=1;
                    bullets[bulletIndex].value[0]=224.0-enemies[enemy].y;
                    bullets[bulletIndex].value[1]=190.0;
                    bullets[bulletIndex].value[2]=0.0;
                    bullets[bulletIndex].value[3]=selectDifficulty(0.7,0.8,1.0,1.0)*0.021;
                    bullets[bulletIndex].value[4]=PI;
                    bullets[bulletIndex].x=enemies[enemy].x;
                    bullets[bulletIndex].y=enemies[enemy].y;
                    bullets[bulletIndex].update=94;
                    bullets[bulletIndex].clearProtection=1;
                }
            }
            else {
                bulletIndex=allocateProjectile(18,0,0,0,255,2,255,0);
                if(bulletIndex!=-1) {
                    bullets[bulletIndex].counter[0]=1;
                    bullets[bulletIndex].value[0]=224.0-enemies[enemy].y;
                    bullets[bulletIndex].value[1]=190.0;
                    bullets[bulletIndex].value[2]=0.0;
                    bullets[bulletIndex].value[3]=selectDifficulty(0.7,0.8,1.0,1.0)*0.021;
                    bullets[bulletIndex].value[4]=-PI/2;
                    bullets[bulletIndex].x=enemies[enemy].x;
                    bullets[bulletIndex].y=enemies[enemy].y;
                    bullets[bulletIndex].update=94;
                    bullets[bulletIndex].clearProtection=1;
                }
            }
            enemies[enemy].bossMotion=BOSS_IDLE;
        }
        else if(sceneFrame==200) enemies[enemy].value[1]=100.0;
        else if(sceneFrame==360) {
            createEffect(12,GetColor(255,0,0),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].bossMotion=BOSS_ATTACK;
            enemies[enemy].bossFrameTime=0;
            enemies[enemy].bossFrame=0;
        }
        else if(sceneFrame==400) {
            int bulletIndex=allocateProjectile(18,0,255,0,0,2,255,0);
            if(bulletIndex!=-1) {
                bullets[bulletIndex].counter[0]=-1;
                bullets[bulletIndex].value[0]=224.0-enemies[enemy].y;
                bullets[bulletIndex].value[1]=90.0;
                bullets[bulletIndex].value[2]=0.0;
                bullets[bulletIndex].value[3]=selectDifficulty(0.7,0.8,1.0,1.0)*(-0.033);
                bullets[bulletIndex].value[4]=-PI/2;
                bullets[bulletIndex].x=enemies[enemy].x;
                bullets[bulletIndex].y=enemies[enemy].y;
                bullets[bulletIndex].update=94;
                bullets[bulletIndex].clearProtection=1;
            }
            enemies[enemy].bossMotion=BOSS_IDLE;
        }
        break;
    case 4:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=100.0;
            scratchCounters[9]=sceneFrame;
        }
        else if(sceneFrame==100) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"進化「異端者の生存」"); break;
            case 1: strcpy(bossState.phaseDisplayName,"進化「異端者の生存」"); break;
            case 2: strcpy(bossState.phaseDisplayName,"進化「４６億年の歳月」"); break;
            case 3: strcpy(bossState.phaseDisplayName,"進化「４６億年の歳月」"); break;
            }
            beginBossPhase(1,60,sceneMultiplier*14000,98);
            scratchCounters[0]=0;
            scratchCounters[1]=selectDifficulty(15,20,20,25);
            scratchCounters[2]=selectDifficulty(9,15,10,12);
        }
        if(sceneFrame>=200) {
            if(difficulty<=1) {
                int frame=scratchCounters[9]%400;
                if(scratchCounters[0]==0) {
                    if(frame==200 || (countEnemiesInsidePlayfield()==1 && player.bombTimer==0)) {
                        scratchCounters[0]=1;
                        createEffect(12,GetColor(255,255,255),enemies[enemy].x,enemies[enemy].y);
                        scratchCounters[9]=200;
                        enemies[enemy].bossMotion=BOSS_ATTACK;
                        enemies[enemy].bossFrameTime=0;
                        enemies[enemy].bossFrame=0;
                    }
                }
                else if(scratchCounters[0]++==40) {
                    scratchCounters[0]=0;
                    int markerIndex=createEnemyMarker(14,FAIRY_BLUE,120,112,enemies[enemy].x,enemies[enemy].y);
                    double angle, speed;
                    int enemyIndex;
                    for(int i=0;i<=scratchCounters[1];i++) {
                        angle=nextSequenceValue(6283.0)*0.001;
                        speed=nextSequenceValue(100.0)*0.01+1.2;
                        enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            if(i==0) {
                                enemies[enemyIndex].kind=FAIRY_MAGENTA+FAIRY_NO_DROP;
                                enemies[enemyIndex].maxHealth=difficulty==0?1000:1200;
                                enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            }
                            else {
                                enemies[enemyIndex].kind=i%5+FAIRY_NO_DROP;
                                enemies[enemyIndex].maxHealth=difficulty==0?80:90;
                                enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            }
                            enemies[enemyIndex].update=112;
                            enemies[enemyIndex].count=1000;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].moveX=cos(angle)*speed;
                            enemies[enemyIndex].moveY=sin(angle)*speed;
                            enemies[enemyIndex].counter[0]=60;
                        }
                    }
                    createProjectileSpread(11,0,32,32,255,0,255,enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y,scratchCounters[2],2.5/scratchCounters[2],0.3,0.0,0,0,0);
                    enemies[enemy].bossMotion=BOSS_IDLE;
                }
            }
            else {
                int frame=scratchCounters[9]%600;
                if(scratchCounters[0]==0) {
                    if(frame==200 || (countEnemiesInsidePlayfield()==1 && player.bombTimer==0)) {
                        scratchCounters[0]=1;
                        createEffect(12,GetColor(255,255,255),enemies[enemy].x,enemies[enemy].y);
                        scratchCounters[9]=200;
                        enemies[enemy].bossMotion=BOSS_ATTACK;
                        enemies[enemy].bossFrameTime=0;
                        enemies[enemy].bossFrame=0;
                    }
                }
                else if(scratchCounters[0]++==40) {
                    scratchCounters[0]=0;
                    int markerIndex=createEnemyMarker(14,FAIRY_BLUE,100,112,enemies[enemy].x,enemies[enemy].y);
                    double angle, speed;
                    int enemyIndex;
                    for(int i=0;i<=scratchCounters[1];i++) {
                        angle=nextSequenceValue(6283.0)*0.001;
                        speed=nextSequenceValue(100.0)*0.01+1.2;
                        enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].moveX=cos(angle)*speed;
                            enemies[enemyIndex].moveY=sin(angle)*speed;
                            enemies[enemyIndex].counter[0]=90;
                        }
                    }
                    createProjectileSpread(11,0,0,0,255,0,255,enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y,scratchCounters[2],-2.5/scratchCounters[2],0.15,0.0,0,0,0);
                    createProjectileSpread(11,0,32,32,255,0,255,enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y,scratchCounters[2],2.5/scratchCounters[2],0.3,0.0,0,0,0);
                    createProjectileSpread(11,0,64,64,255,0,255,enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y,scratchCounters[2],-2.5/scratchCounters[2],0.45,0.0,0,0,0);
                    enemies[enemy].bossMotion=BOSS_IDLE;
                }
            }
        }
        scratchCounters[9]++;
        break;
    case 5:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=224.0;
        }
        else if(sceneFrame==81) {
            enemies[enemy].x=192.0;
            enemies[enemy].y=224.0;
            scratchCounters[2]=selectDifficulty(7,5,3,3);
            scratchCounters[3]=selectDifficulty(8,7,5,4);
            scratchCounters[4]=1;
            scratchCounters[5]=selectDifficulty(23,25,27,29);
            scratchValues[0]=2.8;
            scratchValues[1]=selectDifficulty(0.942,0.942,0.942,0.942);
            beginBossPhase(0,60,sceneMultiplier*18000);
        }
        if(sceneFrame>=90) {
            if(sceneFrame%300==90) {
                scratchCounters[0]=340;
                scratchCounters[1]=scratchCounters[0]+60;
                scratchCounters[4]=1-scratchCounters[4];
                if(scratchCounters[4]==0)
                    createEffect(12,GetColor(0,0,255),enemies[enemy].x,enemies[enemy].y);
                else
                    createEffect(12,GetColor(255,0,0),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].bossMotion=BOSS_ATTACK;
                enemies[enemy].bossFrameTime=0;
                enemies[enemy].bossFrame=0;
            }
            else if(sceneFrame%300==130) {
                int bulletIndex;
                if(scratchCounters[4]==0) {
                    bulletIndex=allocateProjectile(18,0,0,0,255,2,255,0);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].counter[0]=0;
                        bullets[bulletIndex].value[0]=292.0;
                        bullets[bulletIndex].value[1]=224.0;
                        bullets[bulletIndex].value[2]=nextSequenceValue(6283.0)*0.001;
                        bullets[bulletIndex].value[3]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0005+0.111:-0.111-nextSequenceValue(100.0)*0.0005;
                        bullets[bulletIndex].value[4]=scratchValues[0];
                        bullets[bulletIndex].x=enemies[enemy].x;
                        bullets[bulletIndex].y=enemies[enemy].y;
                        bullets[bulletIndex].update=95;
                        bullets[bulletIndex].clearProtection=1;
                    }
                    bulletIndex=allocateProjectile(18,0,0,0,255,2,255,0);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].counter[0]=0;
                        bullets[bulletIndex].value[0]=92.0;
                        bullets[bulletIndex].value[1]=224.0;
                        bullets[bulletIndex].value[2]=nextSequenceValue(6283.0)*0.001;
                        bullets[bulletIndex].value[3]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0005+0.111:-0.111-nextSequenceValue(100.0)*0.0005;
                        bullets[bulletIndex].value[4]=scratchValues[0];
                        bullets[bulletIndex].x=enemies[enemy].x;
                        bullets[bulletIndex].y=enemies[enemy].y;
                        bullets[bulletIndex].update=95;
                        bullets[bulletIndex].clearProtection=1;
                    }
                }
                else {
                    bulletIndex=allocateProjectile(18,0,255,0,0,2,255,0);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].counter[0]=1;
                        bullets[bulletIndex].value[0]=192.0;
                        bullets[bulletIndex].value[1]=324.0;
                        bullets[bulletIndex].value[2]=nextSequenceValue(6283.0)*0.001;
                        bullets[bulletIndex].value[3]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0005+0.111:-0.111-nextSequenceValue(100.0)*0.0005;
                        bullets[bulletIndex].value[4]=scratchValues[0]*1.18;
                        bullets[bulletIndex].x=enemies[enemy].x;
                        bullets[bulletIndex].y=enemies[enemy].y;
                        bullets[bulletIndex].update=95;
                        bullets[bulletIndex].clearProtection=1;
                    }
                    bulletIndex=allocateProjectile(18,0,255,0,0,2,255,0);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].counter[0]=1;
                        bullets[bulletIndex].value[0]=192.0;
                        bullets[bulletIndex].value[1]=124.0;
                        bullets[bulletIndex].value[2]=nextSequenceValue(6283.0)*0.001;
                        bullets[bulletIndex].value[3]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0005+0.111:-0.111-nextSequenceValue(100.0)*0.0005;
                        bullets[bulletIndex].value[4]=scratchValues[0]*0.83;
                        bullets[bulletIndex].x=enemies[enemy].x;
                        bullets[bulletIndex].y=enemies[enemy].y;
                        bullets[bulletIndex].update=95;
                        bullets[bulletIndex].clearProtection=1;
                    }
                }
                enemies[enemy].bossMotion=BOSS_IDLE;
            }
            scratchCounters[0]--;
            scratchCounters[1]--;
        }
        break;
    case 6:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=60.0;
        }
        else if(sceneFrame==100) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"海底「日本海溝　－８０２０」"); break;
            case 1: strcpy(bossState.phaseDisplayName,"海溝「マリアナ　－１０９０２」"); break;
            case 2: strcpy(bossState.phaseDisplayName,"圧縮「ノーチラス　－２００００」"); break;
            case 3: strcpy(bossState.phaseDisplayName,"水圧「水圧臨界値突破」"); break;
            }
            beginBossPhase(1,60,sceneMultiplier*16000,102);
            scratchValues[0]=1.0;
            scratchValues[1]=0.0;
        }
        else if(sceneFrame==160) {
            createEffect(12,GetColor(0,0,255),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].bossMotion=BOSS_ATTACK;
            enemies[enemy].bossFrameTime=0;
            enemies[enemy].bossFrame=0;
        }
        if(sceneFrame>=200) {
            if(difficulty==0) {
                scratchValues[0]+=0.006;
                enemies[enemy].x=sin(scratchValues[0]-1.0)*120.0+192.0;
                enemies[enemy].y=sin((scratchValues[0]-1.0)*2.3)*20.0+60.0;
                if(sceneFrame%100==0) {
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x,enemies[enemy].y,7,0.2,2.0,0.0,0,0,1);
                }
                if(sceneFrame%60==0) {
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=12.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*90.0+192.0-45.0;
                        enemies[enemy].value[1]=20.0;
                        enemies[enemy].value[2]=65.0;
                        enemies[enemy].counter[0]=8;
                        enemies[enemy].count=nextSequenceValue(7);
                    }
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=372.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*90.0+192.0+45.0;
                        enemies[enemy].value[1]=20.0;
                        enemies[enemy].value[2]=65.0;
                        enemies[enemy].counter[0]=8;
                        enemies[enemy].count=nextSequenceValue(7);
                    }
                }
            }
            else if(difficulty==1) {
                scratchValues[0]+=0.006;
                enemies[enemy].x=sin(scratchValues[0]-1.0)*120.0+192.0;
                enemies[enemy].y=sin((scratchValues[0]-1.0)*2.3)*20.0+60.0;
                if(sceneFrame%100==0) {
                    double angle=atan2(player.y-enemies[enemy].y,player.x-enemies[enemy].x);
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x,enemies[enemy].y,1,0.0,2.2,angle,1,0,1);
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x+cos(angle+PI/2)*32.0,enemies[enemy].y+sin(angle+PI/2)*28.0,1,0.0,2.2,angle,1,0,1);
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x+cos(angle-PI/2)*32.0,enemies[enemy].y+sin(angle-PI/2)*28.0,1,0.0,2.2,angle,1,0,1);
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x+cos(angle+PI/2)*64.0,enemies[enemy].y+sin(angle+PI/2)*56.0,1,0.0,2.2,angle,1,0,1);
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x+cos(angle-PI/2)*64.0,enemies[enemy].y+sin(angle-PI/2)*56.0,1,0.0,2.2,angle,1,0,1);
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x+cos(angle+PI/2)*96.0,enemies[enemy].y+sin(angle+PI/2)*84.0,1,0.0,2.2,angle,1,0,1);
                    createProjectileSpread(11,2,220,0,255,0,255,enemies[enemy].x+cos(angle-PI/2)*96.0,enemies[enemy].y+sin(angle-PI/2)*84.0,1,0.0,2.2,angle,1,0,1);
                }
                if(sceneFrame%60==0) {
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=12.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*100.0+192.0-40.0;
                        enemies[enemy].value[1]=20.0;
                        enemies[enemy].value[2]=80.0;
                        enemies[enemy].counter[0]=7;
                        enemies[enemy].count=nextSequenceValue(6);
                    }
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=372.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*100.0+192.0+40.0;
                        enemies[enemy].value[1]=20.0;
                        enemies[enemy].value[2]=80.0;
                        enemies[enemy].counter[0]=7;
                        enemies[enemy].count=nextSequenceValue(6);
                    }
                }
            }
            else if(difficulty==2) {
                scratchValues[0]+=0.01;
                enemies[enemy].x=sin(scratchValues[0]-1.0)*80.0+192.0;
                enemies[enemy].y=sin((scratchValues[0]-1.0)*2.3)*20.0+60.0;
                if(sceneFrame%16==0) {
                    createProjectileSpread(10,2,0,220,0,0,255,enemies[enemy].x-6.0,enemies[enemy].y-8.0,1,0.0,1.4,0.0,0,0,1);
                }
                if(sceneFrame%60==0) {
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=6.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*60.0+192.0;
                        enemies[enemy].value[1]=60.0;
                        enemies[enemy].value[2]=190.0;
                        enemies[enemy].counter[0]=12;
                        enemies[enemy].count=nextSequenceValue(11);
                    }
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=378.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*60.0+192.0;
                        enemies[enemy].value[1]=60.0;
                        enemies[enemy].value[2]=190.0;
                        enemies[enemy].counter[0]=12;
                        enemies[enemy].count=nextSequenceValue(11);
                    }
                }
            }
            else {
                scratchValues[0]+=0.01;
                scratchValues[1]+=0.007;
                enemies[enemy].x=sin(scratchValues[0]-1.0)*80.0+192.0;
                enemies[enemy].y=sin((scratchValues[0]-1.0)*2.3)*20.0+60.0;
                if(sceneFrame%8==0) {
                    createProjectileSpread(10,2,0,220,0,0,255,enemies[enemy].x-6.0,enemies[enemy].y-8.0,1,0.0,1.4,0.0,0,0,1);
                }
                if(sceneFrame%60==0) {
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=6.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*60.0+192.0;
                        enemies[enemy].value[1]=70.0;
                        enemies[enemy].value[2]=250.0;
                        enemies[enemy].counter[0]=25;
                        enemies[enemy].count=nextSequenceValue(24);
                    }
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=500;
                        enemies[enemy].health=500;
                        enemies[enemy].update=113;
                        enemies[enemy].x=378.0;
                        enemies[enemy].y=-30.0;
                        enemies[enemy].value[0]=sin(scratchValues[0])*60.0+192.0;
                        enemies[enemy].value[1]=70.0;
                        enemies[enemy].value[2]=250.0;
                        enemies[enemy].counter[0]=25;
                        enemies[enemy].count=nextSequenceValue(24);
                    }
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=100;
                        enemies[enemy].health=100;
                        enemies[enemy].update=114;
                        enemies[enemy].x=414.0;
                        enemies[enemy].y=10.0;
                        enemies[enemy].value[0]=sin(scratchValues[1])*60.0+224.0;
                        enemies[enemy].value[1]=70.0;
                        enemies[enemy].value[2]=250.0;
                        enemies[enemy].counter[0]=25;
                        enemies[enemy].count=nextSequenceValue(24);
                    }
                    enemy=allocateBasicEnemy();
                    if(enemy!=-1) {
                        enemies[enemy].kind=nextSequenceValue(4)+FAIRY_NO_DROP;
                        enemies[enemy].maxHealth=100;
                        enemies[enemy].health=100;
                        enemies[enemy].update=114;
                        enemies[enemy].x=414.0;
                        enemies[enemy].y=440.0;
                        enemies[enemy].value[0]=sin(scratchValues[1])*60.0+224.0;
                        enemies[enemy].value[1]=70.0;
                        enemies[enemy].value[2]=250.0;
                        enemies[enemy].counter[0]=25;
                        enemies[enemy].count=nextSequenceValue(24);
                    }
                }
            }
            enemies[enemy].bossMotion=BOSS_IDLE;
        }
        break;
    case 7:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=130.0;
        }
        else if(sceneFrame==81) {
            enemies[enemy].x=192.0;
            enemies[enemy].y=130.0;
            scratchCounters[0]=0;
            scratchCounters[1]=140;
            scratchCounters[2]=selectDifficulty(15,15,9,7);
            scratchCounters[3]=selectDifficulty(19,19,13,11);
            scratchValues[0]=selectDifficulty(2.3,2.6,3.4,3.6);
            scratchValues[1]=PI*3/2;
            scratchValues[2]=0.0;
            scratchValues[3]=0.0;
            beginBossPhase(0,60,sceneMultiplier*13000);
        }
        else if(sceneFrame==90) {
            createEffect(12,GetColor(0,0,255),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].bossMotion=BOSS_ATTACK;
            enemies[enemy].bossFrameTime=0;
            enemies[enemy].bossFrame=0;
        }
        else if(sceneFrame==120) {
            createEffect(12,GetColor(255,0,0),enemies[enemy].x,enemies[enemy].y);
        }
        else if(sceneFrame==160) {
            int bulletIndex=allocateProjectile(18,0,0,0,255,2,255,0);
            if(bulletIndex!=-1) {
                bullets[bulletIndex].counter[0]=1;
                bullets[bulletIndex].value[0]=-PI/2;
                bullets[bulletIndex].value[1]=0.0;
                bullets[bulletIndex].x=enemies[enemy].x;
                bullets[bulletIndex].y=enemies[enemy].y;
                bullets[bulletIndex].update=97;
                bullets[bulletIndex].clearProtection=1;
            }
            bulletIndex=allocateProjectile(18,0,255,0,0,2,255,0);
            if(bulletIndex!=-1) {
                bullets[bulletIndex].counter[0]=-1;
                bullets[bulletIndex].value[0]=-PI/2;
                bullets[bulletIndex].value[1]=PI;
                bullets[bulletIndex].x=enemies[enemy].x;
                bullets[bulletIndex].y=enemies[enemy].y;
                bullets[bulletIndex].update=97;
                bullets[bulletIndex].clearProtection=1;
            }
            enemies[enemy].bossMotion=BOSS_IDLE;
        }
        else if(sceneFrame==350) {
            createEffect(12,GetColor(0,255,0),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].bossMotion=BOSS_ATTACK;
            enemies[enemy].bossFrameTime=0;
            enemies[enemy].bossFrame=0;
        }
        else if(sceneFrame==390) {
            int bulletIndex=allocateProjectile(18,0,0,255,0,2,255,0);
            if(bulletIndex!=-1) {
                bullets[bulletIndex].x=enemies[enemy].x;
                bullets[bulletIndex].y=enemies[enemy].y;
                bullets[bulletIndex].update=98;
                bullets[bulletIndex].value[0]=-PI/2;
                bullets[bulletIndex].clearProtection=1;
            }
            enemies[enemy].bossMotion=BOSS_IDLE;
        }
        if(sceneFrame>=170) {
            scratchValues[1]+=0.015-cos(scratchValues[2])*0.002-cos(scratchValues[3])*0.0015;
            scratchValues[2]+=0.025;
            scratchValues[3]+=0.009;
        }
        break;
    case 8:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=selectCharacter(224,224,80);
            sceneProgress=9;
            sceneFrame=0;
        }
        break;
    case 9:
        if(playerCharacter==0) {
            if(sceneFrame==70) {
                switch(difficulty) {
                case 0: strcpy(bossState.phaseDisplayName,"動物「赤色の熱き血潮」"); break;
                case 1: strcpy(bossState.phaseDisplayName,"動物「赤色の熱き血潮」"); break;
                case 2: strcpy(bossState.phaseDisplayName,"動物「赤色の星を求める者」"); break;
                case 3: strcpy(bossState.phaseDisplayName,"動物「赤色の星を求める者」"); break;
                }
                beginBossPhase(1,60,16000,106);
            }
            else if(sceneFrame==160) {
                enemies[enemy].update=ENEMY_HOLD;
                enemies[enemy].x=192.0;
                enemies[enemy].y=224.0;
                createEffect(12,GetColor(255,0,0),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].bossMotion=BOSS_ATTACK;
                enemies[enemy].bossFrameTime=0;
                enemies[enemy].bossFrame=0;
            }
            else if(sceneFrame==200) {
                scratchCounters[0]=60;
                scratchCounters[1]=120;
                scratchCounters[19]=selectDifficulty(5,9,13,15);
                scratchValues[0]=2.3;
                scratchValues[1]=0.91;
                scratchValues[3]=0.0;
                scratchValues[4]=selectDifficulty(2.1,2.1,2.1,2.2);
                double angle=0.0;
                int bulletIndex;
                for(int i=0;i<=ORBIT_SHOTS-1;i++) {
                    bulletIndex=allocateProjectile(1,0,255,0,0,2,255,1);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].update=102;
                        bullets[bulletIndex].clearProtection=1;
                        bullets[bulletIndex].counter[0]=selectDifficulty(64,50,44,38);
                        bullets[bulletIndex].value[0]=selectDifficulty(2.2,2.3,2.4,2.5);
                        bullets[bulletIndex].value[1]=angle;
                        scratchCounters[3+i]=bulletIndex;
                    }
                    stageVectors[i].x=(float)cos(angle);
                    stageVectors[i].y=(float)sin(angle);
                    stageVectors[i].z=0.0f;
                    angle+=PI2/ORBIT_SHOTS;
                }
                enemies[enemy].bossMotion=BOSS_IDLE;
            }
            if(sceneFrame>=200) {
                approachValue(&scratchValues[3],160.0,90.0);
                int bulletIndex;
                for(int i=0;i<=ORBIT_SHOTS-1;i++) {
                    VectorRotationY(&stageVectors[i],&stageVectors[i],0.008);
                    VectorRotationZ(&stageVectors[i],&stageVectors[i],0.013);
                    bulletIndex=scratchCounters[3+i];
                    bullets[bulletIndex].x=stageVectors[i].x*scratchValues[3]+192.0;
                    bullets[bulletIndex].y=enemies[enemy].y+stageVectors[i].y*scratchValues[3];
                    bullets[bulletIndex].blendParam=(int)(stageVectors[i].z*120.0/1.732)+200;
                }
                if(sceneFrame%70==60) {
                    if(difficulty==3)
                        createProjectileSpread(2,0,255,0,0,2,255,enemies[enemy].x,enemies[enemy].y,scratchCounters[19],PI2/scratchCounters[19],scratchValues[4],nextSequenceValue(6283.0)*0.001,0,1,1,43);
                    else
                        createProjectileSpread(2,0,255,0,0,2,255,enemies[enemy].x,enemies[enemy].y,scratchCounters[19],PI2/scratchCounters[19],scratchValues[4],0.0,0,1,1,43);
                }
            }
        }
        else if(playerCharacter==1) {
            if(sceneFrame==70) {
                switch(difficulty) {
                case 0: strcpy(bossState.phaseDisplayName,"鉱物「青色のブライトハライト」"); break;
                case 1: strcpy(bossState.phaseDisplayName,"鉱物「青色のブライトハライト」"); break;
                case 2: strcpy(bossState.phaseDisplayName,"鉱物「青色の星を愛する者」"); break;
                case 3: strcpy(bossState.phaseDisplayName,"鉱物「青色の星を愛する者」"); break;
                }
                beginBossPhase(1,60,23000,110);
            }
            else if(sceneFrame==160) {
                enemies[enemy].update=ENEMY_HOLD;
                enemies[enemy].x=192.0;
                enemies[enemy].y=224.0;
                createEffect(12,GetColor(0,0,255),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].bossMotion=BOSS_ATTACK;
                enemies[enemy].bossFrameTime=0;
                enemies[enemy].bossFrame=0;
            }
            else if(sceneFrame==200) {
                scratchValues[0]=nextSequenceValue(6283.0)*0.001;
                scratchValues[1]=nextSequenceValue(6283.0)*0.001;
                scratchValues[2]=nextSequenceValue(6283.0)*0.001;
                scratchValues[3]=PI;
                scratchValues[5]=0.0;
                scratchValues[7]=0.0;
                scratchValues[6]=selectDifficulty(4,5,7,8);
                scratchValues[10]=selectDifficulty(0.0035,0.0048,-0.0061,-0.0074);
                scratchValues[11]=selectDifficulty(0.004,0.0053,-0.0066,-0.0079);
                scratchValues[12]=selectDifficulty(0.0045,0.0059,-0.007,-0.0081);
                int bulletIndex;
                for(int i=0;i<=7;i++) {
                    bulletIndex=allocateProjectile(2,0,0,0,255,2,255,1);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].x=192.0;
                        bullets[bulletIndex].x=224.0;
                        bullets[bulletIndex].update=BULLET_HOLD;
                        bullets[bulletIndex].clearProtection=1;
                        scratchCounters[i]=bulletIndex;
                    }
                }
                // The low three bits of each corner number select the signs of z, y and x.
                stageVectors[0].x=1.0f;
                stageVectors[0].y=1.0f;
                stageVectors[0].z=1.0f;
                stageVectors[1].x=1.0f;
                stageVectors[1].y=1.0f;
                stageVectors[1].z=-1.0f;
                stageVectors[2].x=1.0f;
                stageVectors[2].y=-1.0f;
                stageVectors[2].z=1.0f;
                stageVectors[3].x=1.0f;
                stageVectors[3].y=-1.0f;
                stageVectors[3].z=-1.0f;
                stageVectors[4].x=-1.0f;
                stageVectors[4].y=1.0f;
                stageVectors[4].z=1.0f;
                stageVectors[5].x=-1.0f;
                stageVectors[5].y=1.0f;
                stageVectors[5].z=-1.0f;
                stageVectors[6].x=-1.0f;
                stageVectors[6].y=-1.0f;
                stageVectors[6].z=1.0f;
                stageVectors[7].x=-1.0f;
                stageVectors[7].y=-1.0f;
                stageVectors[7].z=-1.0f;
                enemies[enemy].bossMotion=BOSS_IDLE;
            }
            else if(sceneFrame==201) {
                int first, last, bulletIndex;
                for(int i=0;i<=11;i++) {
                    switch(i) {
                    case 0: first=0; last=1; break;
                    case 1: first=0; last=2; break;
                    case 2: first=0; last=4; break;
                    case 3: first=1; last=3; break;
                    case 4: first=1; last=5; break;
                    case 5: first=2; last=3; break;
                    case 6: first=2; last=6; break;
                    case 7: first=3; last=7; break;
                    case 8: first=4; last=5; break;
                    case 9: first=4; last=6; break;
                    case 10: first=5; last=7; break;
                    case 11: first=6; last=7; break;
                    }
                    for(int j=1;j<(int)scratchValues[6];j++) {
                        bulletIndex=allocateProjectile(9,0,0,0,255,2,255,1);
                        if(bulletIndex!=-1) {
                            bullets[bulletIndex].update=103;
                            bullets[bulletIndex].clearProtection=1;
                            bullets[bulletIndex].counter[0]=scratchCounters[first];
                            bullets[bulletIndex].counter[1]=scratchCounters[last];
                            bullets[bulletIndex].value[0]=j/scratchValues[6];
                            bullets[bulletIndex].x=192.0;
                            bullets[bulletIndex].y=224.0;
                        }
                    }
                }
            }
            if(sceneFrame>=200) {
                scratchValues[0]+=0.0105;
                scratchValues[1]+=0.0138;
                scratchValues[2]+=0.0171;
                scratchValues[3]+=0.0152;
                approachValue(&scratchValues[5],scratchValues[6],150.0);
                approachValue(&scratchValues[6],170.0,150.0);
                double radius=sin(scratchValues[3])*30.0+scratchValues[5];
                int bulletIndex;
                for(int i=0;i<=7;i++) {
                    VectorRotationX(&stageVectors[i],&stageVectors[i],sin(scratchValues[0])*0.0025+scratchValues[10]);
                    VectorRotationY(&stageVectors[i],&stageVectors[i],sin(scratchValues[1])*0.0025+scratchValues[11]);
                    VectorRotationZ(&stageVectors[i],&stageVectors[i],sin(scratchValues[2])*0.0025+scratchValues[12]);
                    bulletIndex=scratchCounters[i];
                    bullets[bulletIndex].x=stageVectors[i].x*radius+192.0;
                    bullets[bulletIndex].y=stageVectors[i].y*radius+224.0;
                    bullets[bulletIndex].blendParam=(int)(stageVectors[i].z*86.5/1.732)+168;
                }
            }
        }
        else {
            if(sceneFrame==70) {
                switch(difficulty) {
                case 0: strcpy(bossState.phaseDisplayName,"植物「緑色のＣＯ２フィルター」"); break;
                case 1: strcpy(bossState.phaseDisplayName,"植物「緑色のＣＯ２フィルター」"); break;
                case 2: strcpy(bossState.phaseDisplayName,"植物「緑色の星を目指す者」"); break;
                case 3: strcpy(bossState.phaseDisplayName,"植物「緑色の星を目指す者」"); break;
                }
                beginBossPhase(1,60,14000,114);
            }
            else if(sceneFrame==160) {
                enemies[enemy].update=ENEMY_HOLD;
                enemies[enemy].x=192.0;
                enemies[enemy].y=80.0;
                createEffect(12,GetColor(0,255,0),enemies[enemy].x,enemies[enemy].y);
                scratchCounters[0]=selectDifficulty(15,11,16,13);
                scratchCounters[1]=selectDifficulty(28,22,17,14);
                scratchCounters[2]=128;
                scratchValues[0]=selectDifficulty(1.8,2.1,2.3,2.5);
                scratchValues[1]=selectDifficulty(348,378,388,398);
                enemies[enemy].bossMotion=BOSS_ATTACK;
                enemies[enemy].bossFrameTime=0;
                enemies[enemy].bossFrame=0;
            }
            if(sceneFrame>=200) {
                if(sceneFrame==200) enemies[enemy].bossMotion=BOSS_IDLE;
                if(sceneFrame%scratchCounters[0]==0) {
                    if(scratchCounters[2]<scratchValues[1]) scratchCounters[2]+=12;
                    int bulletIndex=allocateProjectile(11,1,0,255,0,0,255,0);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].update=104;
                        bullets[bulletIndex].x=nextSequenceValue(200.0)*0.01+(-28.0);
                        bullets[bulletIndex].y=nextSequenceValue((double)(scratchCounters[2]*10))*0.1+32.0;
                        bullets[bulletIndex].moveX=nextSequenceValue(140.0)*0.01+2.0;
                        bullets[bulletIndex].angle=0.0;
                    }
                    if(difficulty>=2) {
                        bulletIndex=allocateProjectile(11,1,0,255,0,0,255,0);
                        if(bulletIndex!=-1) {
                            bullets[bulletIndex].update=104;
                            bullets[bulletIndex].x=412.0-nextSequenceValue(200.0)*0.01;
                            bullets[bulletIndex].y=nextSequenceValue((double)(scratchCounters[2]*10))*0.1+32.0;
                            bullets[bulletIndex].moveX=-2.0-nextSequenceValue(140.0)*0.01;
                            bullets[bulletIndex].angle=PI;
                        }
                    }
                }
                if(sceneFrame>=300 && sceneFrame%scratchCounters[1]==0) {
                    int bulletIndex=allocateProjectile(2,2,nextSequenceValue(127)+128,0,nextSequenceValue(127)+128,2,255,1);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].update=105;
                        bullets[bulletIndex].x=nextSequenceValue(4160.0)*0.1+(-16.0);
                        bullets[bulletIndex].y=nextSequenceValue(40.0)+(-16.0);
                        bullets[bulletIndex].moveX=nextSequenceValue(400.0)*0.001+(-0.2);
                        bullets[bulletIndex].moveY=nextSequenceValue(150.0)*0.01+scratchValues[0];
                    }
                }
            }
        }
        break;
    case 10:
        nextSequenceValue(0.0);
        if(sceneFrame==0) bossState.damageMode=2;
        else if(sceneFrame==60) {
            enemies[enemy].update=90;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=160.0;
            enemies[enemy].value[2]=210.0;
        }
        else if(sceneFrame==160) {
            bubbles[0].active=1;
            soundRequests[18]=1;
            bubbles[0].x=192.0;
            bubbles[0].y=330.0;
            bubbles[0].radius=800.0;
            bubbles[0].targetRadius=120.0;
            bubbles[0].red=1.0;
            bubbles[0].green=1.0;
            bubbles[0].blue=1.0;
            bubbles[0].update=106;
            bubbles[0].rangeMarker=0;
            bubbles[0].counter[0]=BUBBLE_START;
            enemies[enemy].bossMotion=BOSS_ATTACK;
            enemies[enemy].bossFrameTime=0;
            enemies[enemy].bossFrame=0;
        }
        if(bubbles[0].targetRadius+1.0>bubbles[0].radius && markBubblesContainingPlayer()!=0) {
            sceneProgress++;
            sceneFrame=0;
            bubbles[0].counter[0]=BUBBLE_NORMAL;
            bubbles[0].radius=bubbles[0].targetRadius;
        }
        break;
    case 11:
        if(player.bombTimer==0) bubbles[0].targetRadius-=0.02;
        scratchValues[1]=selectDifficulty(70.0,55.0,40.0,30.0);
        if(bubbles[0].targetRadius<0.0) bubbles[0].targetRadius=0.0;
        if(sceneFrame==1) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"「マリンベネフィット」"); break;
            case 1: strcpy(bossState.phaseDisplayName,"「マリンベネフィット」"); break;
            case 2: strcpy(bossState.phaseDisplayName,"「海の恩恵」"); break;
            case 3: strcpy(bossState.phaseDisplayName,"「海の恩恵」"); break;
            }
            beginBossPhase(1,180,26000,118);
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=160.0;
            enemies[enemy].value[2]=60.0;
            scratchCounters[0]=0;
            scratchCounters[1]=0;
            scratchCounters[2]=selectDifficulty(1,1,3,3);
            scratchCounters[3]=selectDifficulty(1,2,3,5);
            scratchCounters[4]=selectDifficulty(1,2,2,3);
            scratchCounters[5]=selectDifficulty(1,1,3,3);
            scratchValues[0]=selectDifficulty(2.35,2.45,2.55,2.65);
        }
        else if(sceneFrame==61) {
            createEffect(12,GetColor(255,0,0),enemies[enemy].x,enemies[enemy].y);
        }
        else if(sceneFrame==101) {
            enemies[enemy].x=192.0;
            enemies[enemy].y=160.0;
            double angle,speed;
            int itemSlot;
            double theta;
            for(int i=0;i<=2;i++) {
                theta=nextSequenceValue(6283.0)*0.001;
                for(int j=0;j<=19;j++) {
                    itemSlot=findItemSlot();
                    if(itemSlot!=-1) {
                        items[itemSlot].active=1;
                        items[itemSlot].collectState=ITEM_BUBBLE_POWER;
                        items[itemSlot].kind=ITEM_POWER;
                        items[itemSlot].count=0;
                        items[itemSlot].moveState=ITEM_FALLING;
                        items[itemSlot].x=enemies[enemy].x;
                        if(items[itemSlot].x<0.0) items[itemSlot].x=0.0;
                        else if(items[itemSlot].x>384.0) items[itemSlot].x=384.0;
                        items[itemSlot].y=enemies[enemy].y;
                        angle=j*PI*2/20.0+theta;
                        speed=(i*12+48)/20.0;
                        items[itemSlot].moveX=cos(angle)*speed;
                        items[itemSlot].moveY=sin(angle)*speed;
                        items[itemSlot].fallSpeed=-3.0;
                    }
                }
            }
            itemSlot=findItemSlot();
            if(itemSlot!=-1) {
                items[itemSlot].active=1;
                items[itemSlot].collectState=ITEM_BUBBLE_POWER;
                items[itemSlot].kind=ITEM_LARGE_POWER;
                items[itemSlot].count=0;
                items[itemSlot].moveState=ITEM_FALLING;
                items[itemSlot].x=enemies[enemy].x;
                if(items[itemSlot].x<0.0) items[itemSlot].x=0.0;
                else if(items[itemSlot].x>384.0) items[itemSlot].x=384.0;
                items[itemSlot].y=enemies[enemy].y;
                angle=0.0;
                speed=0.0;
                items[itemSlot].moveX=cos(angle)*speed;
                items[itemSlot].moveY=sin(angle)*speed;
                items[itemSlot].fallSpeed=-3.0;
            }
        }
        else if(sceneFrame==240) createEffect(12,GetColor(255,255,255),enemies[enemy].x,enemies[enemy].y);
        if(sceneFrame<280) {
            bubbles[0].targetRadius-=0.12;
            if(bubbles[0].targetRadius<0.0) bubbles[0].targetRadius=0.0;
        }
        else {
            if(player.bombTimer!=0) {
                bossState.damageMode=1;
                bossState.showMarker=0;
            }
            else {
                bossState.damageMode=0;
                bossState.showMarker=1;
            }
            if(difficulty>=1) {
                double dx=enemies[bossState.enemyIndex].x-player.x;
                double dy=enemies[bossState.enemyIndex].y-player.y;
                if(sqrt(dx*dx+dy*dy)<=70.0) {
                    if(sceneFrame%50==0) {
                        int markerIndex=createEnemyMarker(14,FAIRY_MAGENTA,1,138,40.0,20.0);
                        int enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=2.0;
                        }
                    }
                    else if(sceneFrame%50==25) {
                        int markerIndex=createEnemyMarker(14,FAIRY_MAGENTA,1,138,344.0,20.0);
                        int enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=2.0;
                        }
                    }
                }
            }
            if(scratchCounters[0]==0) {
                bubbles[0].targetRadius-=0.006;
                if(bubbles[0].targetRadius<0.0) bubbles[0].targetRadius=0.0;
                if(sceneFrame%FAIRY_RING_INTERVAL==0) {
                    int markerIndex=createEnemyMarker(14,FAIRY_RED,160,116,192.0,120.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=40.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_BLUE,160,117,192.0,100.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=60.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL*2/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_GREEN,160,116,192.0,80.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=80.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                }
                if(scratchCounters[1]!=0) {
                    if(--scratchCounters[1]==0) scratchCounters[0]++;
                }
                else {
                    if(enemies[bossState.enemyIndex].health<=18000) {
                        for(int i=0;i<ENEMY_MAX;i++) {
                            if(enemies[i].active==1 && (enemies[i].kind<=9 || enemies[i].kind>=100)) {
                                enemies[i].health=0;
                                enemies[i].dropCount=0;
                                checkEnemyDeath(i);
                            }
                        }
                        scratchCounters[1]=40;
                        createEffect(12,GetColor(0,255,255),enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y);
                    }
                }
            }
            else if(scratchCounters[0]==1) {
                bubbles[0].targetRadius-=0.032;
                if(bubbles[0].targetRadius<0.0) bubbles[0].targetRadius=0.0;
                if(sceneFrame%FAIRY_RING_INTERVAL==0) {
                    int markerIndex=createEnemyMarker(14,FAIRY_RED,120,116,192.0,120.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=40.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                    markerIndex=createEnemyMarker(14,FAIRY_CYAN,320,117,192.0,60.0);
                    enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=100.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*10;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_BLUE,120,117,192.0,100.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=60.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL*2/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_GREEN,120,116,192.0,80.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=80.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                }
                if(scratchCounters[1]!=0) {
                    if(--scratchCounters[1]==0) scratchCounters[0]++;
                }
                else {
                    if(enemies[bossState.enemyIndex].health<=12000) {
                        for(int i=0;i<ENEMY_MAX;i++) {
                            if(enemies[i].active==1 && (enemies[i].kind<=9 || enemies[i].kind>=100)) {
                                enemies[i].health=0;
                                enemies[i].dropCount=0;
                                checkEnemyDeath(i);
                            }
                        }
                        scratchCounters[1]=40;
                        createEffect(12,GetColor(255,0,255),enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y);
                    }
                }
            }
            else if(scratchCounters[0]==2) {
                bubbles[0].targetRadius-=0.11;
                if(bubbles[0].targetRadius<0.0) bubbles[0].targetRadius=0.0;
                if(sceneFrame%FAIRY_RING_INTERVAL==0) {
                    int markerIndex=createEnemyMarker(14,FAIRY_RED,80,116,192.0,120.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=40.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                    markerIndex=createEnemyMarker(14,FAIRY_CYAN,160,117,192.0,60.0);
                    enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=100.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*10;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_BLUE,80,117,192.0,100.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=60.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                    markerIndex=createEnemyMarker(14,FAIRY_YELLOW,320,116,192.0,40.0);
                    enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=120.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*11;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL*2/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_GREEN,80,116,192.0,80.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=80.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                }
                if(scratchCounters[1]!=0) {
                    if(--scratchCounters[1]==0) scratchCounters[0]++;
                }
                else {
                    if(enemies[bossState.enemyIndex].health<=6000) {
                        for(int i=0;i<ENEMY_MAX;i++) {
                            if(enemies[i].active==1 && (enemies[i].kind<=9 || enemies[i].kind>=100)) {
                                enemies[i].health=0;
                                enemies[i].dropCount=0;
                                checkEnemyDeath(i);
                            }
                        }
                        scratchCounters[1]=40;
                        createEffect(12,GetColor(255,0,255),enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y);
                    }
                }
            }
            else if(scratchCounters[0]==3) {
                bubbles[0].targetRadius-=0.18;
                if(bubbles[0].targetRadius<0.0) bubbles[0].targetRadius=0.0;
                if(sceneFrame%FAIRY_RING_INTERVAL==0) {
                    int markerIndex=createEnemyMarker(14,FAIRY_RED,20,116,192.0,120.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=40.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                    markerIndex=createEnemyMarker(14,FAIRY_CYAN,40,117,192.0,60.0);
                    enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=100.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*10;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_BLUE,20,117,192.0,100.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=60.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                    markerIndex=createEnemyMarker(14,FAIRY_YELLOW,60,116,192.0,40.0);
                    enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=120.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*11;
                    }
                }
                else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL*2/3) {
                    int markerIndex=createEnemyMarker(14,FAIRY_GREEN,20,116,192.0,80.0);
                    int enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=80.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                    }
                    markerIndex=createEnemyMarker(14,FAIRY_MAGENTA,330,117,192.0,20.0);
                    enemyIndex=allocateBasicEnemy();
                    if(enemyIndex!=-1) {
                        enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                        enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                        enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                        enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                        enemies[enemyIndex].x=effects[markerIndex].x;
                        enemies[enemyIndex].y=effects[markerIndex].y;
                        enemies[enemyIndex].value[0]=-PI/2;
                        enemies[enemyIndex].value[1]=140.0;
                        enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*12;
                    }
                }
            }
            else if(scratchCounters[0]==4) {
                bubbles[0].targetRadius-=0.2;
                if(bubbles[0].targetRadius<0.0) bubbles[0].targetRadius=0.0;
                if(scratchCounters[1]!=0) scratchCounters[1]--;
                else {
                    if(sceneFrame%360==0) {
                        createProjectileSpread(11,0,0,0,255,0,255,enemies[enemy].x,enemies[enemy].y,9,0.08,5.0,0.0,0,0,1);
                    }
                    else if(sceneFrame%360==120) {
                        createProjectileSpread(11,0,0,255,0,0,255,enemies[enemy].x,enemies[enemy].y,9,0.08,5.0,0.0,0,0,1);
                    }
                    else if(sceneFrame%360==240) {
                        createProjectileSpread(11,0,255,0,0,0,255,enemies[enemy].x,enemies[enemy].y,9,0.08,5.0,0.0,0,0,1);
                    }
                    if(sceneFrame%FAIRY_RING_INTERVAL==0) {
                        int markerIndex=createEnemyMarker(14,FAIRY_RED,40,116,192.0,120.0);
                        int enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=-PI/2;
                            enemies[enemyIndex].value[1]=40.0;
                            enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                        }
                        markerIndex=createEnemyMarker(14,FAIRY_CYAN,100,117,192.0,60.0);
                        enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=-PI/2;
                            enemies[enemyIndex].value[1]=100.0;
                            enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*10;
                        }
                    }
                    else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL/3) {
                        int markerIndex=createEnemyMarker(14,FAIRY_BLUE,40,117,192.0,100.0);
                        int enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=-PI/2;
                            enemies[enemyIndex].value[1]=60.0;
                            enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                        }
                        markerIndex=createEnemyMarker(14,FAIRY_YELLOW,200,116,192.0,40.0);
                        enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=-PI/2;
                            enemies[enemyIndex].value[1]=120.0;
                            enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*11;
                        }
                    }
                    else if(sceneFrame%FAIRY_RING_INTERVAL==FAIRY_RING_INTERVAL*2/3) {
                        int markerIndex=createEnemyMarker(14,FAIRY_GREEN,40,116,192.0,80.0);
                        int enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=-PI/2;
                            enemies[enemyIndex].value[1]=80.0;
                            enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*8;
                        }
                        markerIndex=createEnemyMarker(14,FAIRY_MAGENTA,500,117,192.0,20.0);
                        enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind-FAIRY_NO_DROP;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].value[0]=-PI/2;
                            enemies[enemyIndex].value[1]=140.0;
                            enemies[enemyIndex].counter[0]=FAIRY_RING_INTERVAL*12;
                        }
                    }
                }
            }
            if(scratchCounters[0]<=2 && bossState.phaseSeconds<=29) {
                scratchCounters[0]=4;
                for(int i=0;i<ENEMY_MAX;i++) {
                    if(enemies[i].active==1 && (enemies[i].kind<=9 || enemies[i].kind>=100)) {
                        enemies[i].health=0;
                        enemies[i].dropCount=0;
                        checkEnemyDeath(i);
                    }
                }
                scratchCounters[1]=40;
                createEffect(12,GetColor(255,0,255),enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y);
            }
        }
        break;
    case 12:
        if(sceneFrame==32) removeBoss(BOSS_DEFEAT_COLLECT);
        else if(sceneFrame==196) {
            sceneProgress++;
            sceneFrame=0;
        }
        break;
    case 13:
        if(sceneFrame==1) awardStageClearBonus();
        else if(sceneFrame==256) ending.fade=1;
        else if(sceneFrame==511) {
            pauseSceneMovies();
            playMusic(BGM_ENDING);
            func_state=SCENE_ENDING;
            if(player.continueCount!=0) {
                ending.storyKind=playerCharacter*2+1;
                ending.picture=3;
            }
            else {
                ending.storyKind=playerCharacter*2;
                ending.picture=0;
            }
            ending.fade=300;
            ending.frame=0;
            ending.line=0;
            strcpy(ending.text[0],"");
            strcpy(ending.text[1],"");
            strcpy(ending.text[2],"");
            strcpy(ending.text[3],"");
        }
        break;
    }
}
