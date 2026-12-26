#include "../include/GV.h"

void startStageTitle()
{
    stageTitle.active = 1;
    stageTitle.frame = 0;
    switch (sceneMode) {
    case 0: stageTitle.graph = LoadGraph("dat/img/board/title0.png", 0); break;
    case 1: stageTitle.graph = LoadGraph("dat/img/board/title1.png", 0); break;
    case 2: stageTitle.graph = LoadGraph("dat/img/board/title2_0.png", 0); break;
    case 3: stageTitle.graph = LoadGraph("dat/img/board/title3.png", 0); break;
    case 4: stageTitle.graph = LoadGraph("dat/img/board/title4.png", 0); break;
    case 5: stageTitle.graph = LoadGraph("dat/img/board/title5.png", 0); break;
    case 6: stageTitle.graph = LoadGraph("dat/img/board/title6.png", 0); break;
    }
}

void updateStageTitle()
{
    if (!stageTitle.active) return;
    if (sceneMode == 2 && stageTitle.frame % 6 == 0) {
        switch (stageTitle.frame % 36 / 6) {
        case 0: stageTitle.graph = LoadGraph("dat/img/board/title2_0.png", 0); break;
        case 1: stageTitle.graph = LoadGraph("dat/img/board/title2_1.png", 0); break;
        case 2: stageTitle.graph = LoadGraph("dat/img/board/title2_2.png", 0); break;
        case 3: stageTitle.graph = LoadGraph("dat/img/board/title2_3.png", 0); break;
        case 4: stageTitle.graph = LoadGraph("dat/img/board/title2_4.png", 0); break;
        case 5: stageTitle.graph = LoadGraph("dat/img/board/title2_5.png", 0); break;
        }
    }
    if (stageTitle.frame < 64) stageTitle.alpha += 4;
    if (stageTitle.frame > 192) stageTitle.alpha -= 4;
    if (stageTitle.frame > 256) {
        stageTitle.frame = 0;
        stageTitle.alpha = 0;
        stageTitle.active = 0;
        DeleteGraph(stageTitle.graph, 0);
    } else stageTitle.frame++;
}

void updateWhiteFlash()
{
    if (flash.active > 0) {
        if (flash.mode == 0) {
            if (flash.frame == 0) flash.alpha = 0.0;
            if (flash.frame < flash.duration)
                flash.alpha += 255.0 / flash.duration;
            else
                flash.alpha -= 255.0 / flash.duration;
        }
        if (flash.mode == 1) {
            if (flash.frame == 0) flash.alpha = 255.0;
            flash.alpha -= 255.0 / flash.duration;
        }
        flash.frame++;
        if (flash.mode == 0 && flash.frame > flash.duration * 2) flash.active = 0;
        if (flash.mode == 1 && flash.frame > flash.duration) flash.active = 0;
    }
}

void setMovementScale(double scale)
{
    player.fastSpeed = selectCharacter(4.5, 5.0, 4.5) * scale;
    player.slowSpeed = 2.0 * scale;
    player.fastDiagonalSpeed = player.fastSpeed / sqrt(2.0);
    player.slowDiagonalSpeed = player.slowSpeed / sqrt(2.0);
}

void updateItems()
{
    if (player.state == PLAYER_RESPAWN && player.stateFrame <= 39) {
        for (int i=0;i<ITEM_MAX;i++) {
            if (items[i].active == 0)
                continue;
            if (items[i].moveState == ITEM_ATTRACTED) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 5.1;
                items[i].y += sin(angle) * 5.1;
            } else if (items[i].moveState == ITEM_AUTO_COLLECT) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 8.0;
                items[i].y += sin(angle) * 8.0;
            } else {
                items[i].x += items[i].moveX;
                items[i].y += items[i].moveY + items[i].fallSpeed;
                items[i].count++;
                if (items[i].count <= 39) {
                    items[i].moveX *= 0.95;
                    items[i].moveY *= 0.95;
                } else if (items[i].count == 40) {
                    items[i].moveX = 0.0;
                    items[i].moveY = 0.0;
                }
                if (items[i].fallSpeed <= 1.4)
                    items[i].fallSpeed += 0.1;
                if (items[i].y > 480.0)
                    items[i].active = 0;
            }
        }
    } else {
        for (int i=0;i<ITEM_MAX;i++) {
            if (items[i].active == 0)
                continue;
            if (items[i].moveState == ITEM_FALLING) {
                double dx,dy;
                if (player.oxygen + player.hydrogen >= player.y) {
                    if (items[i].y > 0.0)
                        items[i].moveState = ITEM_AUTO_COLLECT;
                } else {
                    dx = player.x - items[i].x;
                    dy = player.y - items[i].y;
                    double radius = player.itemDistance + itemRadiusOffset[items[i].kind];
                    if (CheckStatePadOrKey(configpad.slow) >= 1) {
                        if (dx*dx + dy*dy <= radius*radius)
                            items[i].moveState = ITEM_ATTRACTED;
                    } else if (dx*dx + dy*dy <= radius*radius*0.3) {
                        items[i].moveState = ITEM_ATTRACTED;
                    }
                }
            }
            if (items[i].moveState == ITEM_ATTRACTED) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 5.1;
                items[i].y += sin(angle) * 5.1;
            } else if (items[i].moveState == ITEM_AUTO_COLLECT) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 8.0;
                items[i].y += sin(angle) * 8.0;
            } else {
                items[i].x += items[i].moveX;
                items[i].y += items[i].moveY + items[i].fallSpeed;
                items[i].count++;
                if (items[i].count <= 39) {
                    items[i].moveX *= 0.95;
                    items[i].moveY *= 0.95;
                } else if (items[i].count == 40) {
                    items[i].moveX = 0.0;
                    items[i].moveY = 0.0;
                }
                if (items[i].fallSpeed <= 1.4)
                    items[i].fallSpeed += 0.1;
                if (items[i].y > 480.0)
                    items[i].active = 0;
            }
        }
    }
}

void awardStageClearBonus()
{
    player.clearBonus = (sceneMode + 1 + player.lives) * 1000000;
    player.score += player.clearBonus;
    player.clearBonusFrame = 180;
    if (practiceMode == 0) {
        if (saveData.stageProgress[difficulty][playerCharacter][playerShot][sceneMode] <= STAGE_CLEAR_WITH_CONTINUE)
            saveData.stageProgress[difficulty][playerCharacter][playerShot][sceneMode] =
                player.continueCount == 0 ? STAGE_CLEAR_NO_CONTINUE : STAGE_CLEAR_WITH_CONTINUE;
        saveData.highScore[difficulty][playerCharacter][playerShot] = player.score;
        saveSettingsAndScores();
    }
}

double itemRadiusOffset[ITEM_KIND_COUNT]={6,8,8,6,6,12,10,22};
