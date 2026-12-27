#include "../include/GV.h"

#define CSHOT_RANGE_MAX 2

int enemy_range[20] = {
    16,16,16,16,16,24,32,32,32,32,
    32,32,32,32,32,32,32,32,32,32
};
int cshot_range[CSHOT_RANGE_MAX] = {6};

int circlesOverlap(double x1, double y1, double x2, double y2, double radius1, double radius2)
{
    double deltaX = x1 - x2;
    double deltaY = y1 - y2;
    double radius = radius1 + radius2;
    if (deltaX * deltaX + deltaY * deltaY < radius * radius)
        return 1;
    return 0;
}

int attackOverlapsEnemy(int attack,int enemy,int left,int right,int top,int bottom)
{
    if (weaponShots[attack].x-left > enemies[enemy].x+enemy_range[enemies[enemy].kind] ||
        weaponShots[attack].x+right < enemies[enemy].x-enemy_range[enemies[enemy].kind] ||
        weaponShots[attack].y-top > enemies[enemy].y+enemy_range[enemies[enemy].kind] ||
        weaponShots[attack].y+bottom < enemies[enemy].y-enemy_range[enemies[enemy].kind])
        return 0;
    return 1;
}

int findItemSlot()
{
    for (int i = 0; i < ITEM_MAX; i++)
    {
        if (items[i].active == 0)
            return i;
    }
    return -1;
}

void setOptionParameters(Option *option, double slowX, double slowY, double normalX, double normalY)
{
    option->slow.x = slowX;
    option->slow.y = slowY;
    option->normal.x = normalX;
    option->normal.y = normalY;
}

void checkEnemyDeath(int index)
{
    if (enemies[index].health <= 0) {
    if (enemies[index].kind >= FAIRY_NO_DROP) {
        enemies[index].active = 0;
        switch (enemies[index].kind - FAIRY_NO_DROP) {
        case FAIRY_RED: createEffect(0,GetColor(255,0,0),enemies[index].x,enemies[index].y);break;
        case FAIRY_BLUE: createEffect(0,GetColor(0,0,255),enemies[index].x,enemies[index].y);break;
        case FAIRY_GREEN: createEffect(0,GetColor(0,255,0),enemies[index].x,enemies[index].y);break;
        case FAIRY_CYAN: createEffect(0,GetColor(0,255,255),enemies[index].x,enemies[index].y);break;
        case FAIRY_YELLOW: createEffect(0,GetColor(255,128,0),enemies[index].x,enemies[index].y);break;
        case FAIRY_MAGENTA: createEffect(0,GetColor(255,0,255),enemies[index].x,enemies[index].y);break;
        }
    } else if (enemies[index].kind >= BOSS_KIND_BASE) {
        if (sceneMode == STAGE_EXTRA && subMode == 3 && sceneProgress == 22) {
            scratchCounters[5]++;
            if (scratchCounters[5] == 3) {
                enemies[scratchCounters[2]].update = ENEMY_HOLD;
                enemies[scratchCounters[3]].update = ENEMY_HOLD;
                enemies[scratchCounters[4]].update = ENEMY_HOLD;
                enemies[scratchCounters[2]].noContact = 1;
                enemies[scratchCounters[3]].noContact = 1;
                enemies[scratchCounters[4]].noContact = 1;
                enemies[scratchCounters[2]].bossMotion = BOSS_IDLE;
                enemies[scratchCounters[3]].bossMotion = BOSS_IDLE;
                enemies[scratchCounters[4]].bossMotion = BOSS_IDLE;
                finishBossPhase(BOSS_HP_DEPLETED);
            } else {
                int n = allocateProjectile(18,1,0,0,0,0,255,0);
                if (n != -1) {
                    bullets[n].x = enemies[index].x;
                    bullets[n].y = enemies[index].y;
                    bullets[n].update = 191;
                    bullets[n].value[0] = enemies[index].value[0];
                    bullets[n].value[1] = enemies[index].value[1];
                    bullets[n].value[2] = enemies[index].value[2];
                    bullets[n].value[3] = enemies[index].value[3];
                    bullets[n].value[4] = 100.0;
                    bullets[n].value[5] = player.x;
                    bullets[n].value[6] = player.y;
                    bullets[n].counter[0] = 0;
                    bullets[n].counter[1] = 180;
                    bullets[n].counter[2] = nextSequenceValue(1) * 2 - 1;
                    bullets[n].clearProtection = 1;
                }
                startScreenShake(10,8);
                createEffect(1,GetColor(0,0,0),enemies[index].x,enemies[index].y);
                enemies[index].active = 0;
            }
        } else if (bossState.phase != BOSS_PHASE_NONE && enemies[index].maxHealth != 0) {
            finishBossPhase(BOSS_HP_DEPLETED);
        }
    } else {
        enemies[index].active = 0;
        switch (enemies[index].kind) {
        case FAIRY_RED: createEffect(0,GetColor(255,0,0),enemies[index].x,enemies[index].y);break;
        case FAIRY_BLUE: createEffect(0,GetColor(0,0,255),enemies[index].x,enemies[index].y);break;
        case FAIRY_GREEN: createEffect(0,GetColor(0,255,0),enemies[index].x,enemies[index].y);break;
        case FAIRY_CYAN: createEffect(0,GetColor(0,255,255),enemies[index].x,enemies[index].y);break;
        case FAIRY_YELLOW: createEffect(0,GetColor(255,128,0),enemies[index].x,enemies[index].y);break;
        case FAIRY_MAGENTA: createEffect(0,GetColor(255,0,255),enemies[index].x,enemies[index].y);break;
        }
        if (sceneMode == 5 && subMode == 3 && sceneProgress == 11 && enemies[index].dropCount != 0) {
            switch (enemies[index].kind) {
            case FAIRY_RED: createProjectileSpread(4,0,255,0,0,0,255,enemies[index].x,enemies[index].y,scratchCounters[2],0.02,scratchValues[0],0,0,0,1);break;
            case FAIRY_BLUE: createProjectileSpread(4,0,0,0,255,0,255,enemies[index].x,enemies[index].y,scratchCounters[2],0.07,scratchValues[0],0,0,0,1);break;
            case FAIRY_GREEN: createProjectileSpread(4,0,0,255,0,0,255,enemies[index].x,enemies[index].y,scratchCounters[2],0.12,scratchValues[0],0,0,0,1);break;
            case FAIRY_CYAN: createProjectileSpread(0,0,0,255,255,0,255,enemies[index].x,enemies[index].y,scratchCounters[3],0.05,scratchValues[0],0,0,0,1);break;
            case FAIRY_YELLOW: createProjectileSpread(1,0,255,255,0,0,255,enemies[index].x,enemies[index].y,scratchCounters[4],0.05,scratchValues[0],0,0,0,1);break;
            case FAIRY_MAGENTA: createProjectileSpread(2,0,255,0,255,2,255,enemies[index].x,enemies[index].y,scratchCounters[5],0.75,scratchValues[0],0,0,0,1);break;
            }
            if (player.bombTimer == 0)
                createEnemyDrops(index);
        } else {
            createEnemyDrops(index);
        }
    }
}
}

void createEnemyDrops(int index)
{
    double angle,speed;
    int slot;
    ItemKind type;
    if (enemies[index].kind >= BOSS_KIND_BASE) {
        for (int i=0;i<=2;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                items[slot].collectState = ITEM_NORMAL;
                items[slot].count = 0;
                items[slot].moveState = ITEM_FALLING;
                if (i >= 1) {
                    items[slot].kind = ITEM_LARGE_HYDROGEN;
                    items[slot].x = enemies[index].x + i * 48 - 72.0;
                    items[slot].y = enemies[index].y + 20.0;
                } else {
                    items[slot].kind = ITEM_LARGE_OXYGEN;
                    items[slot].x = enemies[index].x;
                    items[slot].y = enemies[index].y - 4.0;
                }
                items[slot].moveX = 0.0;
                items[slot].moveY = 0.0;
                items[slot].fallSpeed = -3.0;
            }
        }
        for (int i=0;i<=19;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                items[slot].collectState = ITEM_NORMAL;
                items[slot].kind = ITEM_POINT;
                items[slot].count = 0;
                items[slot].moveState = ITEM_FALLING;
                items[slot].x = enemies[index].x;
                if (items[slot].x < 0.0)
                    items[slot].x = 0.0;
                else if (items[slot].x > FMX)
                    items[slot].x = FMX;
                items[slot].y = enemies[index].y;
                angle = degreesToRadians(nextSequenceValue(359.0));
                speed = (nextSequenceValue(32.0) + 48.0) / 20.0;
                items[slot].moveX = cos(angle) * speed;
                items[slot].moveY = sin(angle) * speed;
                items[slot].fallSpeed = -3.0;
            }
        }
        for (int i=0;i<=9;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                items[slot].collectState = ITEM_NORMAL;
                items[slot].kind = ITEM_POWER;
                items[slot].count = 0;
                items[slot].moveState = ITEM_FALLING;
                items[slot].x = enemies[index].x;
                if (items[slot].x < 0.0)
                    items[slot].x = 0.0;
                else if (items[slot].x > FMX)
                    items[slot].x = FMX;
                items[slot].y = enemies[index].y;
                angle = degreesToRadians(nextSequenceValue(359.0));
                speed = (nextSequenceValue(32.0) + 48.0) / 20.0;
                items[slot].moveX = cos(angle) * speed;
                items[slot].moveY = sin(angle) * speed;
                items[slot].fallSpeed = -3.0;
            }
        }
    }
    if (enemies[index].kind == FAIRY_MAGENTA) {
        if (enemies[index].dropCount >= 1) {
            for (int i=0;i<=2;i++) {
                slot = findItemSlot();
                if (slot != -1) {
                    items[slot].active = 1;
                    if (sceneMode == 5 && subMode == 3 && sceneProgress == 11)
                        items[slot].collectState = ITEM_BUBBLE;
                    else
                        items[slot].collectState = ITEM_NORMAL;
                    items[slot].count = 0;
                    items[slot].moveState = ITEM_FALLING;
                    if (i >= 1) {
                        items[slot].kind = ITEM_LARGE_HYDROGEN;
                        items[slot].x = enemies[index].x + i * 48 - 72.0;
                        items[slot].y = enemies[index].y + 20.0;
                    } else {
                        items[slot].kind = ITEM_LARGE_OXYGEN;
                        items[slot].x = enemies[index].x;
                        items[slot].y = enemies[index].y - 4.0;
                    }
                    items[slot].moveX = 0.0;
                    items[slot].moveY = 0.0;
                    items[slot].fallSpeed = -3.0;
                }
            }
        }
    } else {
        switch (enemies[index].kind) {
        case FAIRY_RED:
            type = sceneMode == 5 && subMode == 3 && sceneProgress == 11 ? ITEM_POWER : (player.power < POWER_MAX ? ITEM_POWER : ITEM_HYDROGEN);
            break;
        case FAIRY_BLUE: type = ITEM_POINT; break;
        case FAIRY_GREEN: type = ITEM_HYDROGEN; break;
        case FAIRY_CYAN: type = ITEM_LARGE_HYDROGEN; break;
        case FAIRY_YELLOW: type = ITEM_LARGE_OXYGEN; break;
        default: return;
        }
        for (int i=0;i<enemies[index].dropCount;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                if (sceneMode == 5 && subMode == 3 && sceneProgress == 11)
                    items[slot].collectState = ITEM_BUBBLE;
                else
                    items[slot].collectState = ITEM_NORMAL;
                items[slot].kind = type;
                items[slot].count = 0;
                items[slot].moveState = ITEM_FALLING;
                items[slot].x = enemies[index].x;
                if (items[slot].x < 0.0)
                    items[slot].x = 0.0;
                else if (items[slot].x > FMX)
                    items[slot].x = FMX;
                items[slot].y = enemies[index].y;
                if (enemies[index].dropCount == 1) {
                    angle = 0.0;
                    speed = 0.0;
                } else {
                    angle = degreesToRadians(nextSequenceValue(359.0));
                    speed = nextSequenceValue(60.0) / 20.0;
                }
                items[slot].moveX = cos(angle) * speed;
                items[slot].moveY = sin(angle) * speed;
                items[slot].fallSpeed = -3.0;
            }
        }
    }
}

const int SMALL_POWER = 5;
const int LARGE_POWER = 100;

void scatterPlayerPowerItems()
{
    double direction = radiansToDegrees(atan2(-128.0,192.0-player.x));
    ItemKind type;
    int slot;
    double angle;
    for (int i=0;i<=6;i++) {
        if (playerCharacter == PLAYER_SANAE) {
            if (player.power >= POWER_MAX)
                type = i==3 ? ITEM_FULL_POWER : (i==1 || i==5 ? ITEM_LARGE_POWER : ITEM_POWER);
            else if (player.power >= 3*LARGE_POWER + 4*SMALL_POWER)
                type = i==1 || i==3 || i==5 ? ITEM_LARGE_POWER : ITEM_POWER;
            else if (player.power >= 2*LARGE_POWER + 5*SMALL_POWER)
                type = i==2 || i==4 ? ITEM_LARGE_POWER : ITEM_POWER;
            else if (player.power >= LARGE_POWER + 6*SMALL_POWER)
                type = i==3 ? ITEM_LARGE_POWER : ITEM_POWER;
            else
                type = ITEM_POWER;
        } else {
            if (player.power >= POWER_MAX)
                type = i==1 || i==3 || i==5 ? ITEM_LARGE_POWER : ITEM_POWER;
            else if (player.power >= 300)
                type = i==2 || i==4 ? ITEM_LARGE_POWER : ITEM_POWER;
            else if (player.power >= 200)
                type = i==3 ? ITEM_LARGE_POWER : ITEM_POWER;
            else
                type = ITEM_POWER;
        }
        slot = findItemSlot();
        if (slot != -1) {
            items[slot].active = 1;
            items[slot].collectState = ITEM_NORMAL;
            items[slot].kind = type;
            items[slot].count = 0;
            items[slot].moveState = ITEM_FALLING;
            items[slot].x = player.x;
            items[slot].y = player.y;
            angle = degreesToRadians((i-3)*12 + direction);
            items[slot].moveX = cos(angle) * 8.0;
            items[slot].moveY = sin(angle) * 8.0;
            items[slot].fallSpeed = -3.0;
        }
    }
}

void damageEnemy(int index,int damage)
{
    soundRequests[22] = 1;
    if (enemies[index].kind >= 10 && enemies[index].kind <= 99 &&
        (bossState.phaseDuration - bossState.phaseSeconds <= bossState.damageDelay || bossState.damageMode >= 1)) {
        if (bossState.damageMode != 2)
            player.score += 10;
    } else {
        enemies[index].health -= damage;
        player.score += 10;
        checkEnemyDeath(index);
    }
}

void processPlayerHits()
{
    if (saveData.matchless && (practiceMode || false))
        return;

    for (int i = 0; i < BULLET_MAX; i++)
    {
        if (bullets[i].state == BULLET_ACTIVE && bullets[i].noCollision == 0 &&
            circlesOverlap(bullets[i].x, bullets[i].y, player.x, player.y,
                           bulletRadius[bullets[i].kind].graze, player.hitRadius))
        {
            if (bullets[i].grazeTimer-- == 0)
            {
                bullets[i].grazeTimer = 60;
                player.graze++;
                player.score += 10;
                soundRequests[14] = 1;
                if (player.graze % player.grazeInterval == 0)
                    player.oxygen++;
            }
            if (circlesOverlap(bullets[i].x, bullets[i].y, player.x, player.y,
                               bulletRadius[bullets[i].kind].hit, player.hitRadius))
            {
                clearProjectile(i, CLEAR_BULLET);
                if (player.state == PLAYER_NORMAL && player.invulnerabilityTimer == 0)
                {
                    player.state = PLAYER_HIT;
                    player.stateFrame = 0;
                    soundRequests[11] = 1;
                    return;
                }
            }
        }
    }

    if (player.state != PLAYER_NORMAL || player.invulnerabilityTimer != 0)
        return;

    for (int j = 0; j < ENEMY_MAX; j++)
    {
        if (enemies[j].active == 1 && enemies[j].noContact == 0)
        {
            if (circlesOverlap(enemies[j].x, enemies[j].y, player.x, player.y,
                               enemy_range[enemies[j].kind] - 8, player.hitRadius))
            {
                player.state = PLAYER_HIT;
                player.stateFrame = 0;
                soundRequests[11] = 1;
                return;
            }
        }
    }

    if (((sceneMode == 4 && subMode == 3) ||
         (sceneMode == 5 && subMode == 1 && sceneProgress == 5) ||
         (sceneMode == 5 && subMode == 3 && sceneProgress == 11) ||
         (sceneMode == STAGE_EXTRA && subMode == 3 && (sceneProgress == 9 || sceneProgress == 14))) &&
        bossState.phase == BOSS_PHASE_SPELL && markBubblesContainingPlayer() == 0)
    {
        player.state = PLAYER_HIT;
        player.stateFrame = 0;
        soundRequests[11] = 1;
    }
}

void initializeOptions(int first, int count)
{
    int i;
    switch (playerCharacter * 10 + playerShot) {
    case 0:
        for (i = first; i < count; i++) {
            options[i].offset.x = 0.0;
            options[i].offset.y = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -16, -20, -32, 0);
            setOptionParameters(&options[1], 16, -20, 32, 0);
            setOptionParameters(&options[2], -8, -32, -16, -32);
            setOptionParameters(&options[3], 8, -32, 16, -32);
        } else if (count >= 3) {
            setOptionParameters(&options[0], -16, -20, -32, 0);
            setOptionParameters(&options[1], 16, -20, 32, 0);
            setOptionParameters(&options[2], 0, -32, 0, -32);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -16, -20, -32, 0);
            setOptionParameters(&options[1], 16, -20, 32, 0);
        } else {
            setOptionParameters(&options[0], 0, -32, 0, -32);
        }
        break;
    case 1:
        for (i = first; i < count; i++) {
            options[i].offset.x = 0.0;
            options[i].offset.y = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -16, 20, -32, 0);
            setOptionParameters(&options[1], 16, 20, 32, 0);
            setOptionParameters(&options[2], -8, 32, -16, 32);
            setOptionParameters(&options[3], 8, 32, 16, 32);
        } else if (count >= 3) {
            setOptionParameters(&options[0], -16, 20, -32, 0);
            setOptionParameters(&options[1], 0, 32, 0, 32);
            setOptionParameters(&options[2], 16, 20, 32, 0);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -16, 20, -32, 0);
            setOptionParameters(&options[1], 16, 20, 32, 0);
        } else {
            setOptionParameters(&options[0], 0, 32, 0, 32);
        }
        break;
    case 2:
        for (i = first; i < count; i++) {
            options[i].offset.x = 0.0;
            options[i].offset.y = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        // Angular spacing in units of PI.
        if (count >= 4)
            options[0].normal.x = 0.5;
        else if (count >= 3)
            options[0].normal.x = 2.0 / 3;
        else if (count >= 2)
            options[0].normal.x = 1.0;
        break;
    case 10:
        for (i = first; i < count; i++) {
            options[i].x = player.x;
            options[i].y = player.y;
        }
        break;
    case 11:
        for (i = first; i < count; i++) {
            options[i].offset.x = 0.0;
            options[i].offset.y = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -16, 0, -32, 0);
            setOptionParameters(&options[1], 16, 0, 32, 0);
            setOptionParameters(&options[2], -8, -32, -8, -32);
            setOptionParameters(&options[3], 8, -32, 8, -32);
        } else if (count >= 3) {
            setOptionParameters(&options[0], -16, 0, -32, 0);
            setOptionParameters(&options[1], 16, 0, 32, 0);
            setOptionParameters(&options[2], 0, -32, 0, -32);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -16, 0, -32, 0);
            setOptionParameters(&options[1], 16, 0, 32, 0);
        } else {
            setOptionParameters(&options[0], 0, -32, 0, -32);
        }
        break;
    case 12:
        for (i = first; i < count; i++) {
            options[i].offset.x = 0.0;
            options[i].offset.y = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -0.08, 64, -0.39, 64);
            setOptionParameters(&options[1], 0.08, 64, 0.39, 64);
            setOptionParameters(&options[2], -0.24, 64, -1.17, 64);
            setOptionParameters(&options[3], 0.24, 64, 1.17, 64);
        } else if (count >= 3) {
            setOptionParameters(&options[0], 0.0, 64, 0.0, 64);
            setOptionParameters(&options[1], -0.16, 64, -0.78, 64);
            setOptionParameters(&options[2], 0.16, 64, 0.78, 64);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -0.08, 64, -0.39, 64);
            setOptionParameters(&options[1], 0.08, 64, 0.39, 64);
        } else {
            setOptionParameters(&options[0], 0.0, 64, 0.0, 64);
        }
        break;
    case 20:
        if (count >= 4)
            options[0].historyX[0] = 32.0;
        else if (count >= 3)
            options[0].historyX[0] = 24.0;
        else if (count >= 2)
            options[0].historyX[0] = 16.0;
        else
            options[0].historyX[0] = 8.0;
        break;
    case 21:
        for (i = first; i < count; i++)
            options[i].offset.y = 0.0;
        if (count >= 4) {
            options[0].offset.x = 4.0;
            options[1].offset.x = 4.0;
            options[2].offset.x = 4.0;
            options[3].offset.x = 2.0;
            setOptionParameters(&options[0], 0, 112, 0, 208);
            setOptionParameters(&options[1], 0, 96, 0, 160);
            setOptionParameters(&options[2], 0, 80, 0, 112);
            setOptionParameters(&options[3], 0, 64, 0, 64);
        } else if (count >= 3) {
            options[0].offset.x = 5.0;
            options[1].offset.x = 5.0;
            options[2].offset.x = 4.0;
            setOptionParameters(&options[0], 0, 96, 0, 160);
            setOptionParameters(&options[1], 0, 80, 0, 112);
            setOptionParameters(&options[2], 0, 64, 0, 64);
        } else if (count >= 2) {
            options[0].offset.x = 6.0;
            options[1].offset.x = 6.0;
            setOptionParameters(&options[0], 0, 80, 0, 112);
            setOptionParameters(&options[1], 0, 64, 0, 64);
        } else {
            options[0].offset.x = 8.0;
            setOptionParameters(&options[0], 0, 64, 0, 64);
        }
        break;
    case 22:
        for (i = first; i < count; i++) {
            options[i].offset.x = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        break;
    }
}

void checkPlayerAttackHits()
{
    int i,j;
    for(i=0;i<MAIN_SHOT_MAX;i++) {
        if(mainShots[i].active==1) {
            for(j=0;j<ENEMY_MAX;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                    if(enemies[j].y+enemy_range[enemies[j].kind] < mainShots[i].y-32 ||
                       enemies[j].x+enemy_range[enemies[j].kind] < mainShots[i].x-6 ||
                       mainShots[i].x+6 < enemies[j].x-enemy_range[enemies[j].kind] ||
                       mainShots[i].y+32 < enemies[j].y-enemy_range[enemies[j].kind])
                        continue;
                    mainShots[i].active=0;
                    damageEnemy(j,mainShots[i].damage);
                    break;
                }
            }
        }
    }
    switch(playerCharacter*10+playerShot) {
    case 0:
        for(i=0;i<SHOT00_MAX;i++) {
            if(weaponShots[i].active==1) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,4,4,32,32)) {
                        weaponShots[i].active=0;
                        damageEnemy(j,weaponShots[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 1:
        for(i=0;i<=OPTION_MAX-1;i++) {
            j=options[i].targetEnemy;
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                int k,l;
                for(l=0;l<HOMING_LENGTH;l++) {
                    k=i*HOMING_LENGTH+l;
                    if(weaponShots[k].active==1 && attackOverlapsEnemy(k,j,2,2,2,2)) {
                        weaponShots[k].active=0;
                        damageEnemy(j,weaponShots[k].damage);
                    }
                }
            }
        }
        break;
    case 2:
        for(i=0;i<SHOT02_MAX;i++) {
            if(weaponShots[i].active==1) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,16,16,16,16)) {
                        weaponShots[i].active=0;
                        damageEnemy(j,weaponShots[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 10:
        for(i=0;i<SHOT10_MAX;i++) {
            if(weaponShots[i].active==1) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,8,8,8,8)) {
                        weaponShots[i].active=0;
                        damageEnemy(j,weaponShots[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 11:
        if(CheckStatePadOrKey(configpad.shot) && dialogue.lineStep==0) {
            int optionCount;
            optionCount=(int)floor(player.power*0.01);
            for(i=0;i<optionCount;i++) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                        if(enemies[j].x+enemy_range[enemies[j].kind] < options[i].x-2 ||
                           options[i].x+2 < enemies[j].x-enemy_range[enemies[j].kind] ||
                           options[i].y+8 < enemies[j].y-enemy_range[enemies[j].kind])
                            continue;
                        damageEnemy(j,2);
                    }
                }
            }
        }
        break;
    case 12:
        for(i=0;i<SHOT12_MAX;i++) {
            if(weaponShots[i].active==1) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,8,8,8,8)) {
                        weaponShots[i].active=0;
                        damageEnemy(j,weaponShots[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 20:
        if(CheckStatePadOrKey(configpad.shot) && CheckStatePadOrKey(configpad.slow)==0 && player.power>=100 && dialogue.lineStep==0) {
            int damage;
            damage=(int)ceil(options[0].historyX[0]/(countEnemiesInsidePlayfield()*0.1+1.0));
            if(player.bombTimer!=0) damage=(int)ceil(damage*0.5);
            for(i=0;i<=2;i++) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) &&
                       circlesOverlap(options[i].x,options[i].y,enemies[j].x,enemies[j].y,60,enemy_range[enemies[j].kind]))
                        damageEnemy(j,damage);
                }
            }
        }
        for(i=0;i<WEAPON_SHOT_MAX;i++) {
            if(weaponShots[i].active==1) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,8,8,8,8)) {
                        weaponShots[i].active=0;
                        damageEnemy(j,weaponShots[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 21:
        if(CheckStatePadOrKey(configpad.shot) && dialogue.lineStep==0) {
            int number;
            number=(int)floor(player.power*0.01);
            for(i=0;i<number;i++) {
                int attackDamage;
                if(player.shotFrame%(4-i)!=0) continue;
                attackDamage=(int)ceil(options[i].offset.x/(countEnemiesInsidePlayfield()*0.1+1.0)+1.0);
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                        double dx,dy,distance;
                        dx=player.x-enemies[j].x;
                        dy=player.y-enemies[j].y;
                        distance=sqrt(dx*dx+dy*dy);
                        if(options[i].offset.y-enemy_range[enemies[j].kind]<=distance &&
                           distance<=options[i].offset.y+enemy_range[enemies[j].kind])
                            damageEnemy(j,attackDamage);
                    }
                }
            }
        }
        break;
    case 22:
        for(i=0;i<40;i++) {
            if(weaponShots[i].active==1) {
                for(j=0;j<ENEMY_MAX;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                        double dx,dy,distance;
                        dx=weaponShots[i].x-enemies[j].x;
                        dy=weaponShots[i].y-enemies[j].y;
                        distance=sqrt(dx*dx+dy*dy);
                        if(distance<=weaponShots[i].scale*50+enemy_range[enemies[j].kind])
                            damageEnemy(j,weaponShots[i].damage);
                    }
                }
            }
        }
        break;
    }
}

void collectItems()
{
    int i;
    int oldPower = player.power;
    int level1 = (int)floor(oldPower * 0.01);
    for (i=0;i<ITEM_MAX;i++) {
        if (items[i].active >= 1) {
            double dx = items[i].x - player.x;
            double dy = items[i].y - player.y;
            if (dx*dx + dy*dy < 256.0) {
                switch (items[i].kind) {
                case ITEM_POWER:
                    if (items[i].collectState != ITEM_NORMAL) {
                        if (items[i].collectState == ITEM_BUBBLE_POWER) {
                            player.power += SMALL_POWER;
                        } else {
                            player.score += 10;
                        }
                        bubbles[0].targetRadius += 1.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.power += SMALL_POWER;
                    }
                    break;
                case ITEM_LARGE_POWER:
                    if (items[i].collectState != ITEM_NORMAL) {
                        if (items[i].collectState == ITEM_BUBBLE_POWER) {
                            player.power += LARGE_POWER;
                        } else {
                            player.score += 10;
                        }
                        bubbles[0].targetRadius += 6.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.power += LARGE_POWER;
                    }
                    break;
                case ITEM_FULL_POWER:
                    if (items[i].collectState != ITEM_NORMAL) {
                        player.score += 10;
                        bubbles[0].targetRadius += 12.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.power += POWER_MAX;
                    }
                    break;
                case ITEM_POINT:
                    if (items[i].collectState != ITEM_NORMAL) {
                        player.score += 10;
                        bubbles[0].targetRadius += 1.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.score += player.oxygen * 10 + 100;
                    }
                    break;
                case ITEM_HYDROGEN:
                    if (items[i].collectState != ITEM_NORMAL) {
                        player.score += 10;
                        bubbles[0].targetRadius += 1.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.hydrogen += selectCharacter(1,2,1);
                        player.score += 10;
                    }
                    break;
                case ITEM_LARGE_HYDROGEN:
                    if (items[i].collectState != ITEM_NORMAL) {
                        player.score += 10;
                        bubbles[0].targetRadius += 4.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.hydrogen += selectCharacter(12,24,12);
                        player.score += 100;
                    }
                    break;
                case ITEM_OXYGEN:
                    if (items[i].collectState != ITEM_NORMAL) {
                        player.score += 10;
                        bubbles[0].targetRadius += 4.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.oxygen += selectCharacter(2,1,1);
                        player.score += 100;
                    }
                    break;
                case ITEM_LARGE_OXYGEN:
                    if (items[i].collectState != ITEM_NORMAL) {
                        player.score += 10;
                        bubbles[0].targetRadius += 12.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.oxygen += selectCharacter(4,2,2);
                        player.score += 1000;
                    }
                    break;
                }
                items[i].active = 0;
            }
        }
    }
    if (player.power > POWER_MAX)
        player.power = POWER_MAX;
    int level2 = (int)floor(player.power * 0.01);
    if (level2 - level1 >= 1) {
        initializeOptions(level1,level2);
        soundRequests[15] = 1;
    }
    if (player.hydrogen >= HYDROGEN_MAX) {
        player.hydrogen -= HYDROGEN_MAX - player.initialHydrogen;
        player.bombs++;
        soundRequests[17] = 1;
    }
    if (player.oxygen >= OXYGEN_MAX) {
        player.oxygen -= OXYGEN_MAX;
        player.lives++;
        soundRequests[16] = 1;
    }
    if (player.score > 999999999 || player.score < 0)
        player.score = 999999999;
}

void processCollisions()
{
    processBombHits();
    checkPlayerAttackHits();
    processPlayerHits();
    collectItems();
}
