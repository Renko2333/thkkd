#include "../include/GV.h"

int bombDuration[PLAYER_COUNT*PLAYER_SHOT_COUNT]={320,280,280,280,280,300,360,340,340};

void activateBomb()
{
    player.bombs--;
    player.state=PLAYER_NORMAL;
    player.bombTimer=bombDuration[playerCharacter*PLAYER_SHOT_COUNT+playerShot];
    player.bombNameX=-384.0;
    player.bombNameY=128.0;
    bossState.phaseBomb=1;
    switch(playerCharacter*10+playerShot) {
    case 0:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].x=player.x;
        bombEffects[0].y=player.y;
        bombEffects[0].value[0]=0.0;
        bombEffects[0].value[1]=0.1;
        bombEffects[0].value[2]=0.0;
        bombEffects[0].value[3]=14.0;
        bombEffects[0].value[4]=255.0;
        bombEffects[0].value[5]=sin(bombEffects[0].value[2])*bombEffects[0].value[3];
        break;
    case 1:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].value[7]=player.x;
        bombEffects[0].value[8]=player.y;
        bombEffects[0].value[0]=PI/4.0;
        bombEffects[0].value[1]=128.0;
        bombEffects[0].value[2]=10.0;
        bombEffects[0].value[3]=0.0;
        bombEffects[0].value[4]=10.0;
        bombEffects[0].value[5]=0.18;
        bombEffects[0].value[6]=1.0;
        break;
    case 2:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].x=player.x;
        bombEffects[0].y=player.y;
        bombEffects[0].value[0]=0.0;
        bombEffects[0].value[1]=0.0;
        break;
    case 10:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].value[0]=0.0;
        bombEffects[1].value[0]=2.0;
        bombEffects[0].value[2]=0.0;
        bombEffects[0].value[3]=0.0;
        bombEffects[0].value[4]=0.0;
        bombEffects[0].value[5]=0.0;
        break;
    case 11:
        player.invulnerabilityTimer=player.bombTimer+60;
        setMovementScale(0.1);
        startScreenShake(4,bombDuration[4]);
        break;
    case 12:
        player.invulnerabilityTimer=player.bombTimer+60;
        setMovementScale(0.3);
        startScreenShake(4,bombDuration[5]);
        break;
    case 20:
        player.invulnerabilityTimer=player.bombTimer+60;
        setMovementScale(0.3);
        startScreenShake(4,bombDuration[6]);
        break;
    case 21:
        player.invulnerabilityTimer=player.bombTimer+20;
        break;
    case 22:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].x=player.x;
        bombEffects[0].y=player.y;
        bombEffects[0].value[0]=0.0;
        bombEffects[0].value[1]=0.0;
        bombEffects[0].param[0]=32;
        break;
    }
}

void updateBomb()
{
    int i,j;
    if(player.bombs!=0 && (player.state==PLAYER_NORMAL || player.state==PLAYER_HIT || (player.state==PLAYER_RESPAWN && player.stateFrame>=40)) &&
       player.bombTimer==0 && CheckStatePadOrKey(configpad.bomb)==1 && dialogue.lineStep==0)
        activateBomb();
    if(player.bombTimer==0) return;
    if(bossState.phaseDuration-bossState.phaseSeconds>bossState.damageDelay)
        bossState.phaseBomb=1;
    if(player.bombTimer>=30) {
        if(player.bombNameY<428.0) {
            if(player.bombNameX<0.0)
                approachValue(&player.bombNameX,1.0,12.0);
            else
                approachValue(&player.bombNameY,429.0,12.0);
        }
    } else {
        approachValue(&player.bombNameX,-384.0,20.0);
    }
    if(player.bombTimer>bombDuration[playerCharacter*PLAYER_SHOT_COUNT+playerShot]-32)
        bright_set.brt=255-32*6+(player.bombTimer-(bombDuration[playerCharacter*PLAYER_SHOT_COUNT+playerShot]-32))*6;
    else if(player.bombTimer<32)
        bright_set.brt=255-32*6+(32-player.bombTimer)*6;
    switch(playerCharacter*10+playerShot) {
        double y,x;
    case 0:
        if(player.bombTimer<=40) {
            bombEffects[0].value[3]*=0.707;
            bombEffects[0].value[4]-=6.2;
        } else {
            bombEffects[0].value[0]+=bombEffects[0].value[1];
            bombEffects[0].value[1]*=0.96;
            bombEffects[0].value[2]+=0.043;
        }
        bombEffects[0].value[5]=sin(bombEffects[0].value[2])*bombEffects[0].value[3];
        break;
    case 1: {
        double angle,rad,theta;
        if(player.bombTimer<=bombDuration[1]-10) {
            bombEffects[0].value[5]+=0.0001;
            if(player.bombTimer<=19) bombEffects[0].value[6]-=0.05;
        }
        for(j=0;j<ENEMY_MAX;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                angle=atan2(enemies[j].y-bombEffects[0].value[8],enemies[j].x-bombEffects[0].value[7]);
                bombEffects[0].value[7]+=cos(angle)*bombEffects[0].value[4];
                bombEffects[0].value[8]+=sin(angle)*bombEffects[0].value[4];
                break;
            }
        }
        for(i=0;i<=7;i++) {
            theta=i*PI/4.0+bombEffects[0].value[0];
            rad=sin(bombEffects[0].value[3])*bombEffects[0].value[1];
            bombEffects[i].x=cos(theta)*rad+bombEffects[0].value[7];
            bombEffects[i].y=sin(theta)*rad+bombEffects[0].value[8];
        }
        bombEffects[0].value[0]+=bombEffects[0].value[5];
        bombEffects[0].value[3]+=0.05;
        break;
    }
    case 2:
        bombEffects[0].y-=2.0;
        bombEffects[0].value[0]-=0.07;
        if(player.bombTimer>=bombDuration[2]-20)
            bombEffects[0].value[1]+=0.05;
        else if(player.bombTimer<=19)
            bombEffects[0].value[1]-=0.05;
        break;
    case 10:
        if(player.bombTimer>=bombDuration[3]-19)
            bombEffects[0].value[2]+=12.75;
        else if(player.bombTimer<=19)
            bombEffects[0].value[2]-=12.75;
        x=cos(bombEffects[0].value[3])*128.0;
        y=sin(bombEffects[0].value[3])*128.0;
        bombEffects[0].x=player.x+x;
        bombEffects[0].y=player.y+y;
        bombEffects[1].x=player.x-x;
        bombEffects[1].y=player.y-y;
        bombEffects[0].value[3]-=0.1;
        bombEffects[0].value[0]+=0.00714;
        bombEffects[1].value[0]-=0.00714;
        break;
    case 11:
        for(i=0;i<BOMB_EFFECT_MAX;i++) {
            if(bombEffects[i].active==1) {
                bombEffects[i].y-=32.0;
                bombEffects[i].value[0]+=bombEffects[i].value[1];
                bombEffects[i].value[1]*=0.6;
                if(bombEffects[i].y< -256.0) bombEffects[i].active=0;
            }
        }
        if(player.bombTimer>=20) {
            for(i=0;i<BOMB_EFFECT_MAX;i++) {
                if(bombEffects[i].active==0) {
                    bombEffects[i].active=1;
                    bombEffects[i].x=player.x;
                    bombEffects[i].y=player.y;
                    bombEffects[i].value[0]=0.6;
                    bombEffects[i].value[1]=0.4;
                    break;
                }
            }
        }
        break;
    case 12:
        bombEffects[0].param[0]=(int)floor((player.x+32.0)/64.0);
        bombEffects[0].param[1]=(int)floor(player.y/64.0);
        break;
    case 20:
        for(i=0;i<BOMB_EFFECT_MAX;i++) {
            if(bombEffects[i].active==1) {
                bombEffects[i].x+=bombEffects[i].value[1];
                bombEffects[i].y+=bombEffects[i].value[2];
                if(bombEffects[i].x< -32.0) bombEffects[i].active=0;
            }
        }
        if(player.bombTimer>=40) {
            for(i=0;i<BOMB_EFFECT_MAX;i++) {
                if(bombEffects[i].active==0) {
                    bombEffects[i].active=1;
                    bombEffects[i].x=416.0;
                    y=nextSequenceValue(128.0)-64.0;
                    bombEffects[i].y=player.y+y;
                    bombEffects[i].value[0]=sin(player.bombTimer*0.1)*0.2+PI;
                    bombEffects[i].value[1]=cos(bombEffects[i].value[0])*16.0;
                    bombEffects[i].value[2]=sin(bombEffects[i].value[0])*16.0;
                    bombEffects[i].value[3]=255.0-fabs(y)*3.0;
                    break;
                }
            }
        }
        break;
    case 21:
        for(i=0;i<BOMB_EFFECT_MAX;i++) {
            if(bombEffects[i].active==1) {
                bombEffects[i].y+=bombEffects[i].value[0];
                if(bombEffects[i].y< -90.0) bombEffects[i].active=0;
            }
        }
        if(player.bombTimer>=20 && player.bombTimer%4!=0) {
            for(i=0;i<BOMB_EFFECT_MAX;i++) {
                if(bombEffects[i].active==0) {
                    bombEffects[i].active=1;
                    bombEffects[i].x=nextSequenceValue(400.0)+(-8.0);
                    bombEffects[i].y=538.0;
                    bombEffects[i].value[0]=(player.bombTimer-bombDuration[7])*0.07-17.0;
                    bombEffects[i].value[1]=90.0;
                    break;
                }
            }
        }
        break;
    case 22:
        if(player.bombTimer>=bombDuration[8]-99) {
            bombEffects[0].value[0]+=bombEffects[0].value[1];
            bombEffects[0].value[1]+=0.00015;
        } else if(player.bombTimer>=bombDuration[8]-119) {
            bombEffects[0].value[0]*=1.147;
            if(player.bombTimer==bombDuration[8]-100)
                startScreenShake(4,player.bombTimer);
        } else if(player.bombTimer<=20) {
            bombEffects[0].value[0]*=0.85;
            if(player.bombTimer==20) bombEffects[0].param[0]=16;
        } else if(player.bombTimer==bombDuration[8]-120) {
            bombEffects[0].param[0]=20;
        }
        break;
    }
}

void processBombHits()
{
    int i, j, k;
    if(player.bombTimer==0) return;
    switch(playerCharacter*10+playerShot) {
        int x, y;
        double theta, rad;
        pt_t center, corners[4];
        int columnDamage[7], rowDamage[7];
    case 0:
        for(i=0;i<=3;i++) {
            theta=i*PI/2.0+bombEffects[0].value[5]+PI/4.0;
            rad=bombEffects[0].value[0]*50.0*sqrt(2.0);
            corners[i].x=cos(theta)*rad+bombEffects[0].x;
            corners[i].y=sin(theta)*rad+bombEffects[0].y;
        }
        for(j=0;j<ENEMY_MAX;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                center.x=enemies[j].x;
                center.y=enemies[j].y;
                if(hitjudge_square_and_circle(corners,center,enemyCollisionExtent(enemies[j].kind)*0.5))
                    damageEnemy(j,24);
            }
        }
        for(k=0;k<BULLET_MAX;k++) {
            if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                center.x=bullets[k].x;
                center.y=bullets[k].y;
                if(hitjudge_square_and_circle(corners,center,0.0))
                    clearProjectile(k,CLEAR_BULLET);
            }
        }
        break;
    case 1:
        for(i=0;i<=7;i++) {
            for(j=0;j<ENEMY_MAX;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[6]*32.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                        damageEnemy(j,20);
                }
            }
            for(k=0;k<BULLET_MAX;k++) {
                if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[6]*32.0)
                        clearProjectile(k,CLEAR_BULLET);
                }
            }
        }
        break;
    case 2:
        for(j=0;j<ENEMY_MAX;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                double dx=bombEffects[0].x-enemies[j].x;
                double dy=bombEffects[0].y-enemies[j].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].value[1]*128.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                    damageEnemy(j,24);
            }
        }
        for(k=0;k<BULLET_MAX;k++) {
            if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                double dx=bombEffects[0].x-bullets[k].x;
                double dy=bombEffects[0].y-bullets[k].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].value[1]*128.0)
                    clearProjectile(k,CLEAR_BULLET);
            }
        }
        break;
    case 10:
        for(i=0;i<=1;i++) {
            for(j=0;j<ENEMY_MAX;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[0]*64.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                        damageEnemy(j,48);
                }
            }
            for(k=0;k<BULLET_MAX;k++) {
                if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[0]*64.0)
                        clearProjectile(k,CLEAR_BULLET);
                }
            }
        }
        break;
    case 11:
        for(i=0;i<BOMB_EFFECT_MAX;i++) {
            for(j=0;j<ENEMY_MAX;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j) && bombEffects[i].active==1) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[0]*128.0)
                        damageEnemy(j,2);
                }
            }
            for(k=0;k<BULLET_MAX;k++) {
                if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[0]*128.0)
                        clearProjectile(k,CLEAR_BULLET);
                }
            }
        }
        break;
    case 12:
        for(i=0;i<=6;i++) {
            columnDamage[i]=7-abs(bombEffects[0].param[0]-i);
            rowDamage[i]=7-abs(bombEffects[0].param[1]-i);
        }
        for(j=0;j<ENEMY_MAX;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                x=(int)floor((enemies[j].x+32.0)/64.0);
                y=(int)floor(enemies[j].y/64.0);
                damageEnemy(j,columnDamage[x]+rowDamage[y]);
            }
        }
        clearAllProjectiles(CLEAR_BULLET);
        break;
    case 20:
        for(i=0;i<BOMB_EFFECT_MAX;i++) {
            for(j=0;j<ENEMY_MAX;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j) && bombEffects[i].active==1) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[0]*16.0)
                        damageEnemy(j,8);
                }
            }
            for(k=0;k<BULLET_MAX;k++) {
                if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[0]*16.0)
                        clearProjectile(k,CLEAR_BULLET);
                }
            }
        }
        break;
    case 21:
        for(i=0;i<BOMB_EFFECT_MAX;i++) {
            for(j=0;j<ENEMY_MAX;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j) && bombEffects[i].active==1) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[1])
                        damageEnemy(j,12);
                }
            }
            for(k=0;k<BULLET_MAX;k++) {
                if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].value[1])
                        clearProjectile(k,CLEAR_BULLET);
                }
            }
        }
        break;
    case 22:
        for(j=0;j<ENEMY_MAX;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                double dx=bombEffects[0].x-enemies[j].x;
                double dy=bombEffects[0].y-enemies[j].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].value[0]*100.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                    damageEnemy(j,bombEffects[0].param[0]);
            }
        }
        for(k=0;k<BULLET_MAX;k++) {
            if(bullets[k].state==BULLET_ACTIVE && bulletInsidePlayfield(k)) {
                double dx=bombEffects[0].x-bullets[k].x;
                double dy=bombEffects[0].y-bullets[k].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].value[0]*100.0)
                    clearProjectile(k,CLEAR_BULLET);
            }
        }
        break;
    }
}

void updateBombState()
{
    updateBomb();
}

void drawBombCaption()
{
    if(player.bombTimer==0)return;
    {
        DrawStringToHandle((int)player.bombNameX+33,(int)player.bombNameY+17,player.bombName,GetColor(0,0,0),fonts[FONT_BOMB_NAME],0,FALSE);
        DrawStringToHandle((int)player.bombNameX+FX,(int)player.bombNameY+FY,player.bombName,GetColor(240,240,240),fonts[FONT_BOMB_NAME],0,FALSE);
    }
}

void drawBombEffect()
{
    int i;
    double light;
    if(player.bombTimer==0)return;
    {
        switch(playerCharacter*10+playerShot)
        {
        case 0:
            SetDrawBlendMode(DX_BLENDMODE_ADD,(int)bombEffects[0].value[4]);
            DrawRotaGraphFdF(bombEffects[0].x,bombEffects[0].y,bombEffects[0].value[0],bombEffects[0].value[5],bombGraphs[0][0],TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 1:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<=7;i++)
                DrawRotaGraphFdF(bombEffects[i].x,bombEffects[i].y,bombEffects[0].value[6],0.0,bombGraphs[0][1],TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 2:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            DrawRotaGraphFdF(bombEffects[0].x,bombEffects[0].y,bombEffects[0].value[1],bombEffects[0].value[0],bombGraphs[0][2],TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 10:
            for(i=0;i<=1;i++)
            {
                SetDrawBlendMode(DX_BLENDMODE_ADD,(int)(bombEffects[0].value[2]*0.3));
                DrawRotaGraphFdF(bombEffects[i].x,bombEffects[i].y,bombEffects[i].value[0]*1.4,-player.bombTimer*0.1,bombGraphs[1][0],TRUE);
                SetDrawBlendMode(DX_BLENDMODE_ADD,(int)(bombEffects[0].value[2]*0.6));
                DrawRotaGraphFdF(bombEffects[i].x,bombEffects[i].y,bombEffects[i].value[0],-player.bombTimer*0.1,bombGraphs[1][0],TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 11:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<BOMB_EFFECT_MAX;i++)
                if(bombEffects[i].active==1)
                    DrawRotaGraphFdF(bombEffects[i].x,bombEffects[i].y,bombEffects[i].value[0],0.0,bombGraphs[1][1],TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 12:
            if(player.bombTimer>bombDuration[5]-25)
                SetDrawBlendMode(DX_BLENDMODE_ADD,(bombDuration[5]-player.bombTimer)*10);
            else if(player.bombTimer<25)
                SetDrawBlendMode(DX_BLENDMODE_ADD,player.bombTimer*10);
            else
                SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<=6;i++)
            {
                light=255-abs(bombEffects[0].param[0]-i)*64;
                if(player.bombTimer%6==0) light*=1.5;
                if(light<0.0)light=0.0;
                DrawBox(i*64,FY,i*64+64,FY+FMY,GetColor((int)(light*0.1),(int)(light*0.3),(int)light),TRUE);
                light=255-abs(bombEffects[0].param[1]-i)*64;
                if(player.bombTimer%6==3) light*=1.5;
                if(light<0.0)light=0.0;
                DrawBox(FX,i*64+FY,FX+FMX,i*64+64+FY,GetColor((int)(light*0.3),(int)(light*0.1),(int)light),TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 20:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<BOMB_EFFECT_MAX;i++)
                if(bombEffects[i].active==1)
                {
                    SetDrawBright(32,(int)bombEffects[i].value[3],32);
                    DrawRotaGraphFdF(bombEffects[i].x,bombEffects[i].y,1.0,bombEffects[i].value[0],bombGraphs[2][0],TRUE);
                }
            SetDrawBright(254,254,254);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 21:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<BOMB_EFFECT_MAX;i++)
                if(bombEffects[i].active==1)
                    DrawCircle((int)bombEffects[i].x+FX,(int)bombEffects[i].y+FY,(int)bombEffects[i].value[1],GetColor(48,221,96),TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 22:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            DrawRotaGraphFdF(bombEffects[0].x,bombEffects[0].y,bombEffects[0].value[0],player.animationFrame*0.1,bombGraphs[2][2],TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        }
    }
}
