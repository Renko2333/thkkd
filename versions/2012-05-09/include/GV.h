#pragma once

#include <DxLib.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#include "define.h"
#include "struct.h"
#include "function.h"

const bool selectPracticePart = false;

extern BombEffect bombEffects[BOMB_EFFECT_MAX];
extern int playerGraphs[PLAYER_COUNT][PLAYER_FRAMES*3];
extern int portraitGraphs[PLAYER_COUNT][8];
extern DialogueState dialogue;
extern TitleLetter titleLetters[5];
extern int soundRequests[SE_MAX];
extern int sceneProgress;
extern int rankGraphs[RANK_COUNT];
extern configpad_t configpad;
extern double backgroundValues[20];
extern RankTitle rankTitle[RANK_COUNT];
extern Effect effects[EFFECT_MAX];
extern int fonts[FONT_COUNT];
extern int bombGraphs[PLAYER_COUNT][PLAYER_SHOT_COUNT];
extern int sequenceIndex;
extern BulletRadius bulletRadius[BULLET_RADIUS_MAX];
extern int stage_title_count[STAGE_NUM];
extern int bossPortraitGraphs[BOSS_COUNT][5];
extern int focusGraphs[10];
extern Option options[OPTION_MAX];
extern int backgroundCounters[10];
extern int overlayGraphs[20];
extern double shotPanelAlpha;
extern int playerCharacter;
extern Item items[ITEM_MAX];
extern int bulletGraphs[BULLET_GRAPH_MAX][4];
extern int subMode;
extern int itemGraphs[ITEM_KIND_COUNT];
extern configpad_t editPad;
extern int ObjectNum;
extern MenuLight menuLights[5];
extern CharacterPortrait characterPortrait[PLAYER_COUNT];
extern flash_t flash;
extern int sequenceTable[SEQUENCE_LENGTH];
extern int practiceStartPart;
extern int scratchCounters[40];
extern MenuParticle menuParticles[50];
extern int fairyGraphs[FAIRY_COUNT][4];
extern int currentMusic;
extern PauseState pauseState;
extern int dialogueTitleAlpha;
extern int soundEffects[SE_MAX];
extern stage_title_t stageTitle;
extern int nextBulletSlot[BULLET_GROUPS+1];
extern int bossColorGraphs[2];
extern MusicBanner musicBanner;
extern int titleLetterGraphs[5];
extern int stageNameGraphs[STAGE_EXTRA+1];
extern WeaponShot weaponShots[WEAPON_SHOT_MAX];
extern int weaponShotGraphs[PLAYER_COUNT][3];
extern int optionGraphs[PLAYER_COUNT][PLAYER_SHOT_COUNT];
extern SaveData editData;
extern int sceneGraphs[8];
extern int enemySerial;
extern dn_t dn;
extern bright_set_t bright_set;
extern int difficulty;
extern int playerShot;
extern int practiceMode;
extern EndingScene ending;
extern int endingGraphs[PLAYER_COUNT][5];
extern int bossGraphs[BOSS_COUNT+1][16];
extern BossPhaseState bossState;
extern SaveData saveData;
extern int dialogueTitleTimer;
extern Object_t Object[OBJECT_NUM_MAX];
extern MainShot mainShots[MAIN_SHOT_MAX];
extern double scratchValues[40];
extern int frameGraphs[4];
extern int sceneMultiplier;
extern int mainShotGraphs[PLAYER_COUNT];
extern int menuValues[16];
extern int totalFrames;
extern double musicListX[MUSIC_ROOM_TRACKS];
extern Enemy enemies[ENEMY_MAX];
extern Player player;
extern Scene func_state;
extern Bubble bubbles[BUBBLE_MAX];
extern int musicHandle;
extern Bullet bullets[BULLET_MAX];
extern double shotPanelTargetAlpha;
extern int sceneFrame;
extern ShotChoice shotChoice[PLAYER_SHOT_COUNT];
extern int sceneMode;
extern VECTOR stageVectors[ORBIT_SHOTS];
extern VECTOR spherePoints[SPHERE_DIVISIONS*SPHERE_DIVISIONS];

extern int enemy_range[20];
extern void (*enemy_pattern[ENEMY_PATTERN_MAX])(int);
extern void (*shot_bullet[SHOT_KND_MAX])(int);
