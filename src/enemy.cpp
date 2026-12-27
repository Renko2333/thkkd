#include "../include/GV.h"

int enemyInsidePlayfield(int index)
{
    if (0.0 < enemies[index].x && enemies[index].x < FMX &&
        0.0 < enemies[index].y && enemies[index].y < FMY)
        return 1;
    return 0;
}

int allocateBasicEnemy()
{
    for (int i=0; i<ENEMY_MAX; i++)
    {
        if (enemies[i].active==0)
        {
            enemies[i].active=1;
            enemies[i].count=0;
            enemies[i].kind=0;
            enemies[i].maxHealth=60;
            enemies[i].health=60;
            enemies[i].dropCount=1;
            enemies[i].serial=enemySerial;
            enemies[i].noContact=0;
            enemySerial++;
            if (enemySerial==1000) enemySerial=0;
            return i;
        }
    }
    return -1;
}

int allocateSpecialEnemy(BossId kind)
{
    for (int i=0; i<ENEMY_MAX; i++)
    {
        if (enemies[i].active==0)
        {
            enemies[i].active=1;
            enemies[i].kind=kind+BOSS_KIND_BASE;
            enemies[i].count=0;
            bossState.active=1;
            bossState.enemyIndex=i;
            bossState.portraitGraph=bossPortraitGraphs[kind][0];
            bossState.showMarker=1;
            bossState.alpha=255;
            bossState.phase=BOSS_PHASE_NONE;
            bossState.damageMode=0;
            bossState.kind=kind;
            enemies[i].serial=1000;
            enemies[i].noContact=1;
            enemies[i].bossMotion=BOSS_IDLE;
            enemies[i].bossFrameTime=0;
            enemies[i].bossFrame=0;
            switch (sceneMode)
            {
            case 0:
                if (subMode==1) bossState.spellsLeft=0;
                else bossState.spellsLeft=1;
                break;
            case 1:
                if (subMode==1) bossState.spellsLeft=0;
                else bossState.spellsLeft=2;
                break;
            case 2:
                if (subMode==1) bossState.spellsLeft=0;
                else bossState.spellsLeft=2;
                break;
            case 3:
                if (subMode==1) bossState.spellsLeft=0;
                else bossState.spellsLeft=3;
                break;
            case 4:
                if (subMode==1) bossState.spellsLeft=0;
                else bossState.spellsLeft=3;
                break;
            case 5:
                if (subMode==1) bossState.spellsLeft=0;
                else bossState.spellsLeft=4;
                break;
            case STAGE_EXTRA:
                if (subMode==1) bossState.spellsLeft=2;
                else if (sceneProgress==0) bossState.spellsLeft=9;
                else bossState.spellsLeft=0;
                break;
            case STAGE_OMNIVERSE:
                bossState.spellsLeft=0;
                break;
            }
            return i;
        }
    }
    return -1;
}

int countEnemiesInsidePlayfield()
{
    int count=0;
    for (int i=0; i<ENEMY_MAX; i++)
    {
        if (enemies[i].active==1 && enemyInsidePlayfield(i))
            count++;
    }
    return count;
}

void beginBossIntro()
{
    bossState.redMode = BOSS_RED_GROW;
    bossState.redSpeed = 16.0;
    bossState.redDamping = 1.0;
    bossState.redAngle = 0.0;
    bossState.redPulseAngle = 0.0;
    bossState.redPercent = 0.0;
    bossState.redTriple = 0;
}

void finishBossPhase(BossPhaseEnd outcome)
{
    if (bossState.phase == BOSS_PHASE_SPELL)
        startSceneMovies(0);
    sceneProgress++;
    sceneFrame = 0;
    enemies[bossState.enemyIndex].update = ENEMY_HOLD;
    enemies[bossState.enemyIndex].noContact = 1;
    enemies[bossState.enemyIndex].bossMotion = BOSS_IDLE;
    if (bossState.phase == BOSS_PHASE_SPELL)
        bossState.spellsLeft--;
    switch (outcome) {
    case BOSS_HP_DEPLETED:
        if (bossState.phase == BOSS_PHASE_SPELL) {
            if (difficulty == RANK_OMNIVERSE)
                saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
            else
                saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
            bossState.phaseResultTimer = SPELL_RESULT_TIME;
            if (bossState.phaseMiss != 0 || bossState.phaseBomb != 0)
                bossState.phaseResult = SPELL_FAILED;
            else {
                bossState.phaseResult = SPELL_CAPTURED;
                if (difficulty == RANK_OMNIVERSE)
                    saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_CAPTURES]++;
                else
                    saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_CAPTURES]++;
                player.score += bossState.bonus;
            }
            saveSpellRecords();
        }
        if (bossState.phaseMiss == 0)
            createEnemyDrops(bossState.enemyIndex);
        createEffect(2,GetColor(255,255,255),enemies[bossState.enemyIndex].x,enemies[bossState.enemyIndex].y);
        if (sceneMode == STAGE_EXTRA && subMode == 1 && sceneProgress == 2) {
            clearAllProjectiles(CLEAR_BULLET);
            for (int i=0;i<BULLET_MAX;i++)
                if (bullets[i].kind == 18) {
                    bullets[i].update = BULLET_HOLD;
                    break;
                }
        } else {
            clearAllProjectiles(FORCE_CLEAR_BULLET);
            clearAllProjectiles(FORCE_CLEAR_BUBBLE);
        }
        break;
    case BOSS_TIME_UP:
        if (bossState.phase == BOSS_PHASE_SPELL) {
            if (difficulty == RANK_OMNIVERSE)
                saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
            else
                saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
            if (enemies[bossState.enemyIndex].maxHealth != 0) {
                bossState.phaseResultTimer = SPELL_RESULT_TIME;
                bossState.phaseResult = SPELL_FAILED;
            } else {
                bossState.phaseResultTimer = SPELL_RESULT_TIME;
                if (bossState.phaseMiss != 0 || bossState.phaseBomb != 0)
                    bossState.phaseResult = SPELL_FAILED;
                else {
                    bossState.phaseResult = SPELL_CAPTURED;
                    player.score += bossState.bonus;
                    if (difficulty == RANK_OMNIVERSE)
                        saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_CAPTURES]++;
                    else
                        saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_CAPTURES]++;
                }
                if (bossState.phaseMiss == 0)
                    createEnemyDrops(bossState.enemyIndex);
            }
            saveSpellRecords();
        }
        if (sceneMode == STAGE_EXTRA && subMode == 1 && sceneProgress == 2) {
            clearAllProjectiles(CLEAR_BULLET);
            for (int j=0;j<BULLET_MAX;j++)
                if (bullets[j].kind == 18) {
                    bullets[j].update = BULLET_HOLD;
                    break;
                }
        } else {
            clearAllProjectiles(FORCE_CLEAR_BULLET);
            clearAllProjectiles(FORCE_CLEAR_BUBBLE);
        }
        break;
    }
    bossState.phase = BOSS_PHASE_NONE;
    bossState.blueMode = BOSS_BLUE_OFF;
    for (int k=0;k<ENEMY_MAX;k++)
        if (enemies[k].active == 1)
            if (enemies[k].kind <= 9 || enemies[k].kind >= 100) {
                enemies[k].health = 0;
                enemies[k].dropCount = 0;
                checkEnemyDeath(k);
            }
}

void beginBossPhase(int spell,int duration,int hp,int record)
{
    int i = bossState.enemyIndex;
    enemies[i].maxHealth = hp;
    enemies[i].health = hp;
    enemies[i].count = 0;
    enemies[i].noContact = 0;
    bossState.phaseMiss = 0;
    bossState.phaseBomb = 0;
    bossState.showMarker = 1;
    bossState.phaseSeconds = duration - 1;
    bossState.phaseFrame = 0;
    bossState.phaseDuration = duration;
    bossState.damageDelay = 2;
    bossState.damageMode = 0;
    if (spell == 0) {
        bossState.phase = BOSS_PHASE_NORMAL;
    } else {
        pauseSceneMovies();
        bossState.phase = BOSS_PHASE_SPELL;
        bossState.phaseTitleActive = 1;
        bossState.titleSlide = 512.0;
        bossState.titleOpacity = 255.0;
        bossState.titleX = FMX;
        bossState.titleY = 424.0;
        bossState.blueMode = BOSS_BLUE_GROW;
        bossState.blueScale = 0.0;
        bossState.blueX = enemies[i].x;
        bossState.blueY = enemies[i].y;
        bossState.blueDecay = 0.84 / (duration * 60.0);
        bossState.spellRecordIndex = difficulty >= RANK_EXTRA ? record : record + difficulty;
        bossState.bonus = difficulty == RANK_OMNIVERSE ? 8000000 : (sceneMode + difficulty + 1) * 2000000;
        if (enemies[bossState.enemyIndex].maxHealth != 0)
            bossState.bonusDecay = (int)ceil(bossState.bonus / (bossState.phaseDuration - 5.0) * 0.075 / 60.0) * 10;
        else
            bossState.bonusDecay = 0;
    }
    switch (enemies[i].kind - BOSS_KIND_BASE) {
    case BOSS_KONOHA: strcpy(bossState.bossDisplayName,"Susanomori Konoha");break;
    case BOSS_NARUKO: strcpy(bossState.bossDisplayName,"Uzushima Naruko");break;
    case BOSS_MIYO: strcpy(bossState.bossDisplayName,"Amazu Miyo");break;
    case BOSS_TUBAME: strcpy(bossState.bossDisplayName,"Minazuki Tubame");break;
    case BOSS_KASUMI: strcpy(bossState.bossDisplayName,"Sindou Kasumi");break;
    case BOSS_MEGUMI: strcpy(bossState.bossDisplayName,"Yaobi Megumi");break;
    case BOSS_MIKOTO: strcpy(bossState.bossDisplayName,"Yaobi Mikoto");break;
    case BOSS_OTOHIME: strcpy(bossState.bossDisplayName,"Kanpukugu xxxx");break;
    }
}

void removeBoss(BossExit mode)
{
    int i=bossState.enemyIndex;
    int j;
    switch (mode) {
    case BOSS_DEFEAT_COLLECT:
        for(j=0;j<ITEM_MAX;j++) {
            if (items[j].active == 0)
                continue;
            if (items[j].moveState == ITEM_FALLING)
                items[j].moveState = ITEM_AUTO_COLLECT;
        }
        // Fall through to the defeat effect.
    case BOSS_DEFEAT:
        bossState.active = 0;
        enemies[i].active = 0;
        bossState.redMode = BOSS_RED_OFF;
        startScreenShake(10,8);
        switch (enemies[i].kind - BOSS_KIND_BASE) {
        case BOSS_KONOHA: createEffect(1,GetColor(0,221,0),enemies[i].x,enemies[i].y);break;
        case BOSS_NARUKO: createEffect(1,GetColor(255,128,0),enemies[i].x,enemies[i].y);break;
        case BOSS_MIYO: createEffect(1,GetColor(0,255,255),enemies[i].x,enemies[i].y);break;
        case BOSS_TUBAME: createEffect(1,GetColor(128,128,128),enemies[i].x,enemies[i].y);break;
        case BOSS_KASUMI: createEffect(1,GetColor(221,0,255),enemies[i].x,enemies[i].y);break;
        case BOSS_MEGUMI: createEffect(1,GetColor(255,0,0),enemies[i].x,enemies[i].y);break;
        case BOSS_MIKOTO: createEffect(1,GetColor(0,0,255),enemies[i].x,enemies[i].y);break;
        case BOSS_OTOHIME: createEffect(1,GetColor(0,0,0),enemies[i].x,enemies[i].y);break;
        }
        break;
    case BOSS_RETREAT:
        bossState.active = 0;
        enemies[i].active = 0;
        bossState.redMode = BOSS_RED_OFF;
        break;
    }
}

void updateEnemies()
{
    switch(sceneMode) {
    case 0:
        switch(subMode) {
        case 0: stageZeroOpening();break;
        case 1: stageZeroMiddleEncounter();break;
        case 2: stageZeroLaterWaves();break;
        case 3: stageZeroFinalEncounter();break;
        }
        break;
    case 1:
        switch(subMode) {
        case 0: stageOneOpening();break;
        case 1: stageOneMiddleEncounter();break;
        case 2: stageOneLaterWaves();break;
        case 3: stageOneFinalEncounter();break;
        }
        break;
    case 2:
        switch(subMode) {
        case 0: stageTwoOpening();break;
        case 1: stageTwoMiddleEncounter();break;
        case 2: stageTwoLaterWaves();break;
        case 3: stageTwoFinalEncounter();break;
        }
        break;
    case 3:
        switch(subMode) {
        case 0: stageThreeOpening();break;
        case 1: stageThreeMiddleEncounter();break;
        case 2: stageThreeLaterWaves();break;
        case 3: stageThreeFinalEncounter();break;
        }
        break;
    case 4:
        switch(subMode) {
        case 0: stageFourOpening();break;
        case 1: stageFourMiddleEncounter();break;
        case 2: stageFourLaterWaves();break;
        case 3: stageFourFinalEncounter();break;
        }
        break;
    case 5:
        switch(subMode) {
        case 0: stageFiveOpening();break;
        case 1: stageFiveMiddleEncounter();break;
        case 2:
        case 3: stageFiveFinalEncounter();break;
        }
        break;
    case STAGE_EXTRA:
        switch(subMode) {
        case 0: stageSixOpening();break;
        case 1: stageSixMiddleEncounter();break;
        case 2: stageSixLaterWaves();break;
        case 3: updateSpecialStageScript();break;
        }
        break;
    case STAGE_OMNIVERSE: updateSpecialChallenge();break;
    }
    for(int i=0;i<ENEMY_MAX;i++) {
        if(enemies[i].active==1) {
            enemy_pattern[enemies[i].update](i);
            enemies[i].count++;
            if(enemies[i].kind>=10 && enemies[i].kind<=99) continue;
            if(enemies[i].x==enemies[i].lastMoveX) {
                    enemies[i].direction=ENEMY_FRONT;
                    enemies[i].spriteFrame=(int)floor(enemies[i].count*0.1)%2;
                } else {
                    enemies[i].direction=enemies[i].x<enemies[i].lastMoveX?ENEMY_LEFT:ENEMY_RIGHT;
                    enemies[i].spriteFrame=(int)floor(enemies[i].count*0.1)%2+2;
                }
            enemies[i].lastMoveX=enemies[i].x;
        }
    }
}
