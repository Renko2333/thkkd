#include "../include/GV.h"

int mainShotX[2]={-12,12};

int findMainShotSlot() {
    for (int i = 0; i < MAIN_SHOT_MAX; i++) {
        if (mainShots[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findInfraredSlot() {
    for (int i = 0; i < SHOT00_MAX; i++) {
        if (weaponShots[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findScarletFlameSlot() {
    for (int i = 0; i < SHOT02_MAX; i++) {
        if (weaponShots[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findStarSlot() {
    for (int i = 0; i < SHOT10_MAX; i++) {
        if (weaponShots[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findAngledSlot() {
    for (int i = 0; i < SHOT12_MAX; i++) {
        if (weaponShots[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findDriftingSlot() {
    for (int i = 0; i < WEAPON_SHOT_MAX; i++) {
        if (weaponShots[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findRisingSlot() {
    for (int i = 0; i < SHOT22_MAX; i++) {
        if (weaponShots[i].active == 0) {
            return i;
        }
    }
    return -1;
}

void updateMainShots() {
    for (int i = 0; i < MAIN_SHOT_MAX; i++) {
        if (mainShots[i].active == 1) {
            mainShots[i].y -= 24.0;
            if (mainShots[i].y < -56.0) {
                mainShots[i].active = 0;
            }
        }
    }
}

void updateInfraredShots() {
    for (int i = 0; i < SHOT00_MAX; i++) {
        if (weaponShots[i].active == 1) {
            weaponShots[i].y -= 24.0;
            if (weaponShots[i].y < -56.0) {
                weaponShots[i].active = 0;
            }
        }
    }
}

void updateScarletFlameShots() {
    for (int i = 0; i < SHOT02_MAX; i++) {
        if (weaponShots[i].active == 1) {
            weaponShots[i].y -= 24.0;
            if (weaponShots[i].y < -40.0) {
                weaponShots[i].active = 0;
            }
        }
    }
}

void updateStarShots() {
    for (int i = 0; i < SHOT10_MAX; i++) {
        if (weaponShots[i].active == 1) {
            weaponShots[i].y -= 24.0;
            if (weaponShots[i].y < -32.0) {
                weaponShots[i].active = 0;
            }
        }
    }
}

void updateAngled() {
    for (int i = 0; i < SHOT12_MAX; i++) {
        if (weaponShots[i].active == 1) {
            weaponShots[i].x += cos(weaponShots[i].angle) * 24.0;
            weaponShots[i].y += sin(weaponShots[i].angle) * 24.0;
            if (weaponShots[i].y < -48.0 || weaponShots[i].x < -48.0 || weaponShots[i].x > 432.0) {
                weaponShots[i].active = 0;
            }
        }
    }
}

void updateDrifting() {
    for (int i = 0; i < WEAPON_SHOT_MAX; i++) {
        if (weaponShots[i].active == 1) {
            weaponShots[i].x += weaponShots[i].move;
            weaponShots[i].y -= 24.0;
            if (weaponShots[i].y < -46.0) {
                weaponShots[i].active = 0;
            }
        }
    }
}

void updateRising() {
    for (int i = 0; i < SHOT22_MAX; i++) {
        if (weaponShots[i].active == 1) {
            weaponShots[i].y -= weaponShots[i].move;
            if (weaponShots[i].count++ <= 7) {
                weaponShots[i].scale += 0.24;
            } else {
                weaponShots[i].scale -= 0.04;
            }
            if (weaponShots[i].scale < 0.04) {
                weaponShots[i].active = 0;
            }
        }
    }
}

void fireMainShots()
{
    player.shotFrame++;
    if(player.shotFrame%3!=0) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<=1;i++) {
        index=findMainShotSlot();
        if(index!=-1) {
            mainShots[index].active=1;
            mainShots[index].x=mainShotX[i]+player.x;
            mainShots[index].y=player.y-36.0;
            mainShots[index].damage=selectCharacter(30-powerLevel*3,30-powerLevel*3,36-powerLevel*4);
        }
    }
    soundRequests[10]=1;
}

void fireInfraredShots()
{
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<powerLevel;i++) {
        index=findInfraredSlot();
        if(index!=-1) {
            weaponShots[index].active=1;
            weaponShots[index].x=options[i].x;
            weaponShots[index].y=options[i].y-24.0;
            weaponShots[index].damage=6;
        }
    }
    soundRequests[10]=1;
}

void fireScarletFlameShots()
{
    if(player.shotFrame%5!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<powerLevel;i++) {
        index=findScarletFlameSlot();
        if(index!=-1) {
            weaponShots[index].active=1;
            weaponShots[index].angle=player.animationFrame*0.08;
            weaponShots[index].x=options[i].x;
            weaponShots[index].y=options[i].y;
            weaponShots[index].damage=10;
        }
    }
    soundRequests[10]=1;
}

void fireStarShots()
{
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<powerLevel;i++) {
        index=findStarSlot();
        if(index!=-1) {
            weaponShots[index].active=1;
            weaponShots[index].x=options[i].x;
            weaponShots[index].y=options[i].y;
            weaponShots[index].damage=6;
        }
    }
    soundRequests[10]=1;
}

void fireAngledShots()
{
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    double direction=PI*3.0/2.0+options[0].historyAngle[0];
    for(int i=0;i<powerLevel;i++) {
        index=findAngledSlot();
        if(index!=-1) {
            weaponShots[index].active=1;
            weaponShots[index].x=options[i].x;
            weaponShots[index].y=options[i].y;
            weaponShots[index].angle=direction;
            weaponShots[index].move=24.0;
            weaponShots[index].damage=6;
        }
    }
    soundRequests[10]=1;
}

void fireDriftingShots()
{
    if(CheckStatePadOrKey(configpad.slow)==0) return;
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    double move;
    if(powerLevel>=4) move=-0.36;
    else if(powerLevel==3) move=-0.24;
    else if(powerLevel==2) move=-0.12;
    else move=0.0;
    for(int i=0;i<powerLevel;i++) {
        index=findDriftingSlot();
        if(index!=-1) {
            weaponShots[index].active=1;
            weaponShots[index].x=player.x;
            weaponShots[index].y=player.y-16.0;
            weaponShots[index].move=move;
            move+=0.24;
            weaponShots[index].damage=5;
            weaponShots[index].count=(int)floor((player.shotFrame%180)/60.0);
        }
    }
    soundRequests[10]=1;
}

void fireRisingShots()
{
    if(CheckStatePadOrKey(configpad.slow)) {
        if(player.shotFrame%60!=0) return;
        if(player.power<100) return;
        int index=findRisingSlot();
        if(index!=-1) {
            weaponShots[index].active=1;
            weaponShots[index].x=player.x;
            weaponShots[index].y=player.y;
            weaponShots[index].move=0.0;
            weaponShots[index].damage=player.bombTimer!=0
                ? (int)floor(player.power*0.01)
                : (int)floor(player.power*0.1)+10;
            weaponShots[index].scale=0.16;
            weaponShots[index].count=0;
        }
    } else {
        if(player.shotFrame%12!=0) return;
        int powerLevel=(int)floor(player.power*0.01);
        int i=(int)floor((player.animationFrame%48)/12.0);
        if(i>=powerLevel) return;
        int index=findRisingSlot();
        if(index!=-1) {
            weaponShots[index].active=1;
            weaponShots[index].x=options[i].x;
            weaponShots[index].y=options[i].y;
            weaponShots[index].move=10.0;
            weaponShots[index].damage=3;
            weaponShots[index].scale=0.16;
            weaponShots[index].count=0;
        }
    }
    soundRequests[10]=1;
}

void updateOptionPositions()
{
    int i;
    double radius;
    int numOptions=(int)floor(player.power*0.01);
    switch(playerCharacter*10+playerShot) {
    case 0:
    case 1:
    case 11:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].rate,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondRate,5.0);
                options[i].x=player.x+options[i].currentOffsetX;
                options[i].y=player.y+options[i].currentOffsetY;
            }
        } else {
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].distance,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondDistance,5.0);
                options[i].x=player.x+options[i].currentOffsetX;
                options[i].y=player.y+options[i].currentOffsetY;
            }
        }
        break;
    case 2: {
        double angle;
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                angle=player.animationFrame*0.02+i*PI*options[0].distance;
                if(options[i].currentOffsetX>48.0) options[i].currentOffsetX-=1.0;
                if(options[i].currentOffsetY<32.0) options[i].currentOffsetY+=1.0;
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=player.y-fabs(sin(angle))*options[i].currentOffsetY;
            }
        } else {
            for(i=0;i<numOptions;i++) {
                angle=player.animationFrame*0.02+i*PI*options[0].distance;
                if(options[i].currentOffsetX<192.0) options[i].currentOffsetX+=1.0;
                if(options[i].currentOffsetY<32.0) options[i].currentOffsetY+=1.0;
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=player.y-fabs(sin(angle))*options[i].currentOffsetY;
            }
        }
        break;
    }
    case 10:
        if(CheckStatePadOrKey(configpad.slow)==0) {
            for(i=0;i<numOptions;i++) {
                if(i==0) {
                    approachValue(&options[i].x,player.x,40.0);
                    approachValue(&options[i].y,player.y+32.0,40.0);
                } else {
                    approachValue(&options[i].x,options[i-1].x,40.0);
                    approachValue(&options[i].y,options[i-1].y+16.0,40.0);
                }
            }
        }
        break;
    case 12:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].rate,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondRate,5.0);
                double angle=PI/2.0+options[0].historyAngle[0]+options[i].currentOffsetX;
                options[i].x=cos(angle)*options[i].currentOffsetY+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetY+player.y;
            }
        } else {
            if(CheckStatePadOrKey(configpad.down)) {
                if(CheckStatePadOrKey(configpad.left))
                    approachValue(&options[0].historyAngle[0],0.6,20.0);
                else if(CheckStatePadOrKey(configpad.right))
                    approachValue(&options[0].historyAngle[0],-0.6,20.0);
                else
                    approachValue(&options[0].historyAngle[0],0.0,10.0);
            } else {
                if(CheckStatePadOrKey(configpad.left))
                    approachValue(&options[0].historyAngle[0],1.2,35.0);
                else if(CheckStatePadOrKey(configpad.right))
                    approachValue(&options[0].historyAngle[0],-1.2,35.0);
            }
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].distance,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondDistance,5.0);
                double angle=PI/2.0+options[0].historyAngle[0]+options[i].currentOffsetX;
                options[i].x=cos(angle)*options[i].currentOffsetY+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetY+player.y;
            }
        }
        break;
    case 20:
        options[0].historyAngle[0]+=0.018;
        options[0].historyAngle[1]+=sin(options[0].historyAngle[2])*0.015+0.025;
        options[0].historyAngle[2]+=0.01;
        radius=sin(options[0].historyAngle[1])*256.0;
        for(i=0;i<=2;i++) {
            double angle=i*PI*2.0/3.0+options[0].historyAngle[0];
            options[i].x=32.0+player.x+cos(angle)*radius;
            options[i].y=16.0+player.y+sin(angle)*radius;
        }
        break;
    case 21:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++)
                approachValue(&options[i].currentOffsetY,options[i].secondRate,5.0);
        } else {
            for(i=0;i<numOptions;i++)
                approachValue(&options[i].currentOffsetY,options[i].secondDistance,5.0);
        }
        break;
    case 22:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                double angle=player.animationFrame*options[i].rate+PI/2.0;
                approachValue(&options[i].currentOffsetX,0.0,5.0);
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetX+player.y;
            }
        } else {
            for(i=0;i<numOptions;i++) {
                double angle=player.animationFrame*options[i].rate+PI/2.0;
                approachValue(&options[i].currentOffsetX,options[i].distance,5.0);
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetX+player.y;
            }
        }
        break;
    }
}

void updateHomingShots()
{
    for(int i=0;i<=OPTION_MAX-1;i++) {
        for(int j=HOMING_LENGTH-1;j>=1;j--) {
            options[i].historyX[j]=options[i].historyX[j-1];
            options[i].historyY[j]=options[i].historyY[j-1];
            options[i].historyAngle[j]=options[i].historyAngle[j-1];
        }
        int first=0;
        for(int k=0;k<HOMING_LENGTH;k++) {
            int index=i*HOMING_LENGTH+k;
            if(weaponShots[index].active==1) {
                if(weaponShots[index].count!=0) {
                    weaponShots[index].count--;
                    continue;
                }
                if(first==0) {
                    first=1;
                    int target=options[i].targetEnemy;
                    if(enemies[target].active!=0 && enemies[target].serial==options[i].targetSerial &&
                       enemyInsidePlayfield(target))
                        weaponShots[index].angle=atan2(enemies[target].y-weaponShots[index].y,enemies[target].x-weaponShots[index].x);
                    weaponShots[index].x+=cos(weaponShots[index].angle)*weaponShots[index].move;
                    weaponShots[index].y+=sin(weaponShots[index].angle)*weaponShots[index].move;
                    options[i].historyX[0]=weaponShots[index].x;
                    options[i].historyY[0]=weaponShots[index].y;
                    options[i].historyAngle[0]=weaponShots[index].angle;
                    if(weaponShots[index].x< -20.0 || weaponShots[index].x>404.0 || weaponShots[index].y< -20.0 || weaponShots[index].y>468.0)
                        weaponShots[index].active=0;
                } else {
                    weaponShots[index].x=options[i].historyX[k];
                    weaponShots[index].y=options[i].historyY[k];
                    weaponShots[index].angle=options[i].historyAngle[k];
                }
            }
        }
    }
}

void fireHomingShots()
{
    if(player.animationFrame%20!=0) return;
    int index,n,totalCount;
    int enemyCounter=0;
    int powerLevel=(int)floor(player.power*0.01);
    int i=(int)floor((player.animationFrame%80)/20.0);
    if(i>=powerLevel) return;
    for(index=i*HOMING_LENGTH;index<i*HOMING_LENGTH+HOMING_LENGTH;index++)
        if(weaponShots[index].active!=0) return;
    for(index=i*HOMING_LENGTH;index<i*HOMING_LENGTH+HOMING_LENGTH;index++) {
        weaponShots[index].active=1;
        weaponShots[index].damage=7;
        weaponShots[index].move=8.0;
        weaponShots[index].count=index-i*HOMING_LENGTH;
        if(index==i*HOMING_LENGTH) {
            switch(i) {
            case 0:
                for(n=0;n<ENEMY_MAX;n++)
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) break;
                break;
            case 1:
                for(n=ENEMY_MAX-1;n>=0;n--)
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) break;
                break;
            case 2:
                totalCount=countEnemiesInsidePlayfield();
                for(n=0;n<ENEMY_MAX;n++) {
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) {
                        enemyCounter++;
                        if(enemyCounter>=(int)floor(totalCount/2.0)) break;
                    }
                }
                break;
            case 3:
                totalCount=countEnemiesInsidePlayfield();
                for(n=ENEMY_MAX-1;n>=0;n--) {
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) {
                        enemyCounter++;
                        if(enemyCounter>=(int)floor(totalCount/2.0)) break;
                    }
                }
                break;
            }
            weaponShots[index].x=options[i].x;
            weaponShots[index].y=options[i].y;
            if(n>=0 && n<ENEMY_MAX) {
                weaponShots[index].angle=atan2(enemies[n].y-weaponShots[index].y,enemies[n].x-weaponShots[index].x);
                options[i].targetSerial=enemies[n].serial;
            } else {
                weaponShots[index].angle=-PI/2.0;
                options[i].targetSerial=-1;
            }
            options[i].targetEnemy=n;
            options[i].historyX[0]=weaponShots[index].x;
            options[i].historyY[0]=weaponShots[index].y;
            options[i].historyAngle[0]=weaponShots[index].angle;
        } else {
            weaponShots[index].x=options[i].historyX[0];
            weaponShots[index].y=options[i].historyY[0];
            weaponShots[index].angle=options[i].historyAngle[0];
        }
    }
    soundRequests[10]=1;
}

void updatePlayerShots()
{
    updateMainShots();
    switch(playerCharacter*10+playerShot) {
    case 0: updateInfraredShots(); break;
    case 1: updateHomingShots(); break;
    case 2: updateScarletFlameShots(); break;
    case 10: updateStarShots(); break;
    case 12: updateAngled(); break;
    case 20: updateDrifting(); break;
    case 22: updateRising(); break;
    }
}

void firePlayerShots()
{
    if(CheckStatePadOrKey(configpad.shot)==0 || dialogue.lineStep!=0) {
        player.shotFrame=0;
    } else {
        fireMainShots();
        switch(playerCharacter*10+playerShot) {
        case 0: fireInfraredShots(); break;
        case 1: fireHomingShots(); break;
        case 2: fireScarletFlameShots(); break;
        case 10: fireStarShots(); break;
        case 11: break;
        case 12: fireAngledShots(); break;
        case 20: fireDriftingShots(); break;
        case 21: break;
        case 22: fireRisingShots(); break;
        }
    }
}

void updatePlayerAttacks()
{
    updateOptionPositions();
    updatePlayerShots();
    firePlayerShots();
}
