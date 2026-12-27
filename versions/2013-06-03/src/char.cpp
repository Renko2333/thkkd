#include "../include/GV.h"

void movePlayer()
{
    int leftDuration=CheckStatePadOrKey(configpad.left);
    int rightDuration=CheckStatePadOrKey(configpad.right);
    int upDuration=CheckStatePadOrKey(configpad.up);
    int downDuration=CheckStatePadOrKey(configpad.down);
    if(player.state==PLAYER_HIT) return;
    if(leftDuration && rightDuration) {
        leftDuration=0;
        rightDuration=0;
    }
    if(upDuration && downDuration) {
        upDuration=0;
        downDuration=0;
    }
    if(leftDuration>0) player.animationIndex+=PLAYER_FRAMES*2;
    else if(rightDuration>0) player.animationIndex+=PLAYER_FRAMES;
    if(CheckStatePadOrKey(configpad.slow)>0) {
        if(leftDuration) {
            if(upDuration) {
                player.x-=player.slowDiagonalSpeed;
                player.y-=player.slowDiagonalSpeed;
            } else if(downDuration) {
                player.x-=player.slowDiagonalSpeed;
                player.y+=player.slowDiagonalSpeed;
            } else {
                player.x-=player.slowSpeed;
            }
        } else if(rightDuration) {
            if(upDuration) {
                player.x+=player.slowDiagonalSpeed;
                player.y-=player.slowDiagonalSpeed;
            } else if(downDuration) {
                player.x+=player.slowDiagonalSpeed;
                player.y+=player.slowDiagonalSpeed;
            } else {
                player.x+=player.slowSpeed;
            }
        } else if(upDuration) {
            player.y-=player.slowSpeed;
        } else if(downDuration) {
            player.y+=player.slowSpeed;
        }
    } else {
        if(leftDuration) {
            if(upDuration) {
                player.x-=player.fastDiagonalSpeed;
                player.y-=player.fastDiagonalSpeed;
            } else if(downDuration) {
                player.x-=player.fastDiagonalSpeed;
                player.y+=player.fastDiagonalSpeed;
            } else {
                player.x-=player.fastSpeed;
            }
        } else if(rightDuration) {
            if(upDuration) {
                player.x+=player.fastDiagonalSpeed;
                player.y-=player.fastDiagonalSpeed;
            } else if(downDuration) {
                player.x+=player.fastDiagonalSpeed;
                player.y+=player.fastDiagonalSpeed;
            } else {
                player.x+=player.fastSpeed;
            }
        } else if(upDuration) {
            player.y-=player.fastSpeed;
        } else if(downDuration) {
            player.y+=player.fastSpeed;
        }
    }
    if(player.x<8.0) player.x=8.0;
    else if(FMX-8.0<player.x) player.x=FMX-8.0;
    if(player.y<16.0) player.y=16.0;
    else if(FMY-16.0<player.y && (player.state!=PLAYER_RESPAWN || player.stateFrame>39))
        player.y=FMY-16.0;
}

void updatePlayerLife()
{
    if(player.state==PLAYER_HIT) {
        bright_set.brt=80;
        nextSequenceValue(1);
        if(player.stateFrame>selectCharacter(16,8,8)) {
            player.state=PLAYER_RESPAWN;
            player.stateFrame=0;
            player.invulnerabilityTimer=310;
            bossState.phaseMiss=1;
            bright_set.brt=255;
            if(difficulty==RANK_OMNIVERSE) {
                pauseState = PAUSE_OMNIVERSE_OVER;
                menuValues[MENU_STATE]=0;
                menuValues[MENU_PAUSE_SELECTION]=0;
            } else if(player.lives--==0) {
                pauseState = practiceMode ? PAUSE_PRACTICE_OVER : PAUSE_GAME_OVER;
                playMusic(BGM_GAME_OVER);
                menuValues[MENU_STATE]=0;
                menuValues[MENU_PAUSE_SELECTION]=0;
            } else {
                scatterPlayerPowerItems();
                createEffect(11,GetColor(255,255,255),player.x,player.y);
                player.power=0;
                initializeOptions(0,0);
                if(player.bombs<=1) player.bombs=2;
                player.x=FMX/2;
                player.y=480.0;
                if(sceneMode==5 && subMode==3 && sceneProgress==11 && bossState.phase==BOSS_PHASE_SPELL)
                    bubbles[0].targetRadius=50.0;
            }
        }
    }
    if(player.state==PLAYER_RESPAWN) {
        nextSequenceValue(1);
        if(player.stateFrame<=39) player.y-=1.5;
        else if(player.stateFrame>=280) {
            player.state=PLAYER_NORMAL;
            player.stateFrame=0;
        }
    }
    if(player.invulnerabilityTimer>=1) {
        player.invulnerabilityTimer--;
        if(player.bombTimer>=1 && --player.bombTimer==0) {
            bright_set.brt=255;
            setMovementScale(1.0);
        }
    }
    player.stateFrame++;
    player.animationFrame++;
    player.animationIndex=(int)(player.stateFrame*0.1)%PLAYER_FRAMES;
    if(player.clearBonusFrame!=0 && --player.clearBonusFrame==0 && practiceMode!=0) {
        pauseState = PAUSE_PRACTICE_CLEAR;
        menuValues[MENU_STATE]=0;
        menuValues[MENU_PAUSE_SELECTION]=0;
    }
}
