#include "../include/GV.h"

const bool testStart = false;
const bool testOmniverse = true;
const bool startAtFullPower = false;

void setBulletRadius(BulletRadius *radius, double hit)
{
    radius->graze = hit + 32.0;
    radius->hit = hit;
}

void resetStage(int keepStage)
{
    sequenceIndex = 0;
    pauseState = PAUSE_NONE;
    enemySerial = 0;
    nextBulletSlot[0] = 0;
    nextBulletSlot[1] = 0;
    nextBulletSlot[2] = BULLET_GROUP_SIZE;
    nextBulletSlot[3] = 2*BULLET_GROUP_SIZE;
    if (practiceMode == 0 && sceneMode != STAGE_EXTRA && sceneMode != STAGE_OMNIVERSE && keepStage == 0)
        sceneMode = 0;
    if (testStart) {
        if (testOmniverse) {
            sceneMode = STAGE_OMNIVERSE;
            subMode = menuValues[MENU_STAGE];
        } else {
            sceneMode = 0;
            subMode = 3;
        }
        sceneProgress = 0;
        sceneFrame = 0;
        sceneMultiplier = 1;
    } else if (selectPracticePart) {
        subMode = practiceStartPart;
        sceneProgress = 0;
        sceneFrame = 0;
        sceneMultiplier = 1;
    } else {
        if (sceneMode == STAGE_OMNIVERSE)
            subMode = menuValues[MENU_STAGE];
        else
            subMode = 0;
        sceneProgress = 0;
        sceneFrame = 0;
        sceneMultiplier = 1;
    }
    memset(&player, 0, sizeof(player));
    memset(enemies, 0, sizeof(enemies));
    memset(bullets, 0, sizeof(bullets));
    memset(mainShots, 0, sizeof(mainShots));
    memset(weaponShots, 0, sizeof(weaponShots));
    memset(options, 0, sizeof(options));
    memset(effects, 0, sizeof(effects));
    memset(bubbles, 0, sizeof(bubbles));
    memset(bombEffects, 0, sizeof(bombEffects));
    memset(&dialogue, 0, sizeof(dialogue));
    memset(&ending, 0, sizeof(ending));
    memset(&bright_set, 0, sizeof(bright_set_t));
    memset(&dn, 0, sizeof(dn_t));
    memset(&bossState, 0, sizeof(bossState));
    memset(&stageTitle, 0, sizeof(stageTitle));
    memset(items, 0, sizeof(items));
    memset(&musicBanner, 0, sizeof(musicBanner));
    dialogueTitleTimer = 0;
    memset(scratchCounters, 0, sizeof(scratchCounters));
    memset(scratchValues, 0, sizeof(scratchValues));
    memset(backgroundCounters, 0, sizeof(backgroundCounters));
    memset(backgroundValues, 0, sizeof(backgroundValues));
    player.x = FMX/2;
    player.y = 384.0;
    setMovementScale(1.0);
    player.itemDistance = selectCharacter(48, 96, 48);
    player.hitRadius = selectCharacter(0.1, 0.2, 0.2);
    player.grazeInterval = selectDifficulty(6, 8, 10, 12, 10, 12);
    player.initialHydrogen = selectDifficulty(32, 0, -32, -64, -32, -64) + 128;
    player.hydrogen = player.initialHydrogen;
    if (practiceMode != 0) {
        player.lives = 8;
        player.bombs = 8;
        player.power = 200;
    } else if (difficulty == RANK_OMNIVERSE) {
        player.lives = 0;
        player.bombs = 0;
        player.power = POWER_MAX;
        // The last three encounters have a different spell for each character.
        if (menuValues[MENU_STAGE] <= BOSS_KASUMI)
            bossState.spellRecordIndex = menuValues[MENU_STAGE] + FIRST_OMNIVERSE_SPELL;
        else
            bossState.spellRecordIndex = (menuValues[MENU_STAGE] - BOSS_MEGUMI) * PLAYER_COUNT
                                        + playerCharacter + FIRST_OMNIVERSE_VARIANT;
    } else {
        player.lives = 2;
        player.bombs = 2;
        player.power = 200;
    }
    if (startAtFullPower)
        player.power = POWER_MAX;
    initializeOptions(0, (int)floor(player.power * 0.01));
    switch (playerCharacter * 10 + playerShot) {
    case 0: strcpy(player.bombName, "赤符「赤外結界」"); break;
    case 1: strcpy(player.bombName, "朱符「夢想妙朱」"); break;
    case 2: strcpy(player.bombName, "緋符「陰陽緋玉」"); break;
    case 10: strcpy(player.bombName, "青符「シリウスムーヴメント」"); break;
    case 11: strcpy(player.bombName, "藍符「ブルースパーク」"); break;
    case 12: strcpy(player.bombName, "蒼符「ブルースカイサンライト」"); break;
    case 20:
        strcpy(player.bombName, "緑符「スプリングイーストウィンド」");
        options[0].historyAngle[0] = 0.0;
        options[0].historyAngle[1] = PI/2;
        options[0].historyAngle[2] = 0.0;
        break;
    case 21: strcpy(player.bombName, "翠符「翡翠色の海」"); break;
    case 22:
        strcpy(player.bombName, "碧符「グリーンフラッシュ」");
        // This formation uses normal.x for the radius and slow.x for angular speed.
        options[0].normal.x = 32.0;
        options[1].normal.x = 48.0;
        options[2].normal.x = 64.0;
        options[3].normal.x = 80.0;
        options[0].slow.x = 0.08;
        options[1].slow.x = 0.05;
        options[2].slow.x = 0.03;
        options[3].slow.x = 0.02;
        break;
    }
    loadSceneGraphics(sceneMode);
    startSceneMovies(1);
    bright_set.brt = 255;
}

void initializeMenuAndSaveState()
{
    loadSaveData();
    stage_title_count[0] = 200;
    setBulletRadius(&bulletRadius[0], 5.0);
    setBulletRadius(&bulletRadius[1], 7.5);
    setBulletRadius(&bulletRadius[2], 16.0);
    setBulletRadius(&bulletRadius[3], 5.0);
    setBulletRadius(&bulletRadius[4], 3.5);
    setBulletRadius(&bulletRadius[5], 14.0);
    setBulletRadius(&bulletRadius[6], 5.0);
    setBulletRadius(&bulletRadius[7], 30.0);
    setBulletRadius(&bulletRadius[8], 5.0);
    setBulletRadius(&bulletRadius[9], 5.0);
    setBulletRadius(&bulletRadius[10], 4.0);
    setBulletRadius(&bulletRadius[11], 6.0);
    setBulletRadius(&bulletRadius[12], 4.0);
    setBulletRadius(&bulletRadius[13], 5.0);
    setBulletRadius(&bulletRadius[14], 4.0);
    setBulletRadius(&bulletRadius[15], 6.0);
    setBulletRadius(&bulletRadius[16], 6.0);
    setBulletRadius(&bulletRadius[18], 40.0);
    setBulletRadius(&bulletRadius[19], 108.0);
    setBulletRadius(&bulletRadius[20], 5.0);
    setBulletRadius(&bulletRadius[21], 5.0);
    setBulletRadius(&bulletRadius[BULLET_ILLUSION], 6.0);
    setBulletRadius(&bulletRadius[23], 5.0);
    setBulletRadius(&bulletRadius[24], 5.0);
    setBulletRadius(&bulletRadius[BULLET_HEXAGRAM], 10.0);
    setBulletRadius(&bulletRadius[26], 78.0);
    setBulletRadius(&bulletRadius[BULLET_BLACK_STONE], 26.0);
    setBulletRadius(&bulletRadius[BULLET_WHITE_STONE], 0.0);
    setBulletRadius(&bulletRadius[BULLET_TRANSFER_RING], 0.0);
    setBulletRadius(&bulletRadius[30], 53.0);
    setBulletRadius(&bulletRadius[31], 0.0);
    setBulletRadius(&bulletRadius[BULLET_ALLY], 0.0);
    setBulletRadius(&bulletRadius[33], 7.5);
    setBulletRadius(&bulletRadius[BULLET_OXYGEN_DRAIN], 5.0);
    setBulletRadius(&bulletRadius[35], 5.0);
    setBulletRadius(&bulletRadius[36], 3.5);
    setBulletRadius(&bulletRadius[BULLET_DARKNESS], 0.0);
    menuValues[MENU_TITLE] = 0;
    menuValues[MENU_DIFFICULTY] = 1;
    difficulty = 1;
    menuValues[MENU_CHARACTER] = 0;
    playerCharacter = 0;
    menuValues[MENU_SHOT] = 0;
    playerShot = 0;
    menuValues[MENU_STAGE] = 0;
    sceneMode = 0;
    practiceMode = 0;
    menuValues[MENU_MUSIC] = 0;
    menuValues[MENU_KEY_CONFIG] = 0;
    menuValues[MENU_OPTION] = 0;
    currentMusic = -1;
}
