#pragma once

#include <DxLib.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#include "struct.h"
#include "function.h"

const bool selectPracticePart = false;

extern BombEffect bombEffects[30];
extern int playerGraphs[3][12];
extern int portraitGraphs[3][8];
extern DialogueState dialogue;
extern TitleLetter titleLetters[5];
extern int soundRequests[100];
extern int sceneProgress;
extern int rankGraphs[6];
extern configpad_t configpad;
extern double backgroundValues[20];
extern RankTitle rankTitle[6];
extern Effect effects[50];
extern int titleMenuFont;
extern int titleFont;
extern int hintFont;
extern int nameFont;
extern int descriptionFont;
extern int stageFont;
extern int scoreFont;
extern int decimalFont;
extern int difficultyFont;
extern int timerIntegerFont;
extern int timerFractionFont;
extern int bombNameFont;
extern int historyFont;
extern int dialogueFont;
extern int storyFont;
extern int pauseFont;
extern int extraFont;
extern int bombGraphs[3][3];
extern int sequenceIndex;
extern int playerCharacter;
extern double bulletRadius[40][2];
extern int initialValues[6];
extern int bossPortraitGraphs[8][5];
extern int focusGraphs[10];
extern Option options[4];
extern int backgroundCounters[10];
extern int overlayGraphs[20];
extern double shotPanelAlpha;
extern Item items[100];
extern int bulletGraphs[30][4];
extern int subMode;
extern int itemGraphs[ITEM_KIND_COUNT];
extern configpad_t editPad;
extern int backgroundPanelCount;
extern int practiceStartPart;
extern MenuLight menuLights[5];
extern CharacterPortrait characterPortrait[3];
extern int whiteFlashActive;
extern int whiteFlashFrame;
extern int whiteFlashMode;
extern int whiteFlashDuration;
extern double whiteFlashAlpha;
extern int sequenceTable[1024];
extern int scratchCounters[40];
extern MenuParticle menuParticles[50];
extern int fairyGraphs[6][4];
extern int currentMusic;
extern int suppressMusicBanner;
extern int dialogueTitleAlpha;
extern int titleLetterGraphs[5];
extern int soundEffects[100];
extern StageTitleState stageTitle;
extern int nextBulletSlot[4];
extern int bossColorGraphs[2];
extern MusicBanner musicBanner;
extern int stageNameGraphs[7];
extern int attackGraphs[3][3];
extern PlayerAttack moving[80];
extern int optionGraphs[3][3];
extern int enemySerial;
extern SaveData editData;
extern int sceneGraphs[8];
extern unsigned char drawBrightness;
extern ScreenShakeState shakeState;
extern int difficulty;
extern int playerShot;
extern int practiceMode;
extern int endingGraphs[3][5];
extern EndingScene ending;
extern int dialogueTitleTimer;
extern int bossGraphs[9][16];
extern BossPhaseState bossState;
extern SaveData saveData;
extern int sceneMultiplier;
extern BackgroundPanel backgroundPanels[11];
extern SmallPlayerAttack smallShots[20];
extern double scratchValues[40];
extern int frameGraphs[4];
extern int smallAttackGraphs[3];
extern int totalFrames;
extern int menuValues[16];
extern double musicListX[17];
extern Enemy enemies[80];
extern Player player;
extern int scene;
extern int musicHandle;
extern Bubble bubbles[32];
extern Bullet bullets[3000];
extern double shotPanelTargetAlpha;
extern int sceneFrame;
extern int sceneMode;
extern ShotChoice shotChoice[3];
extern VECTOR stageVectors[12];
extern VECTOR spherePoints[100];

extern float quad[6][4];
extern int bombDuration[9];
extern EnemyUpdateHandler enemyUpdateHandlers[170];
extern UpdateHandler updateHandlers[250];
extern double itemRadiusOffset[ITEM_KIND_COUNT];
extern int smallShotX[2];
