#pragma once

#include "struct.h"

// background.cpp
void addBackgroundPanel(int graph, int textureSize, int left, int top, int right, int bottom,
    float halfWidth, float halfHeight, int mode, float front, float frontLimit, float backLimit,
    float back, float x, float y, int slices);
void drawBackgroundPanels();

// viewport.cpp
void setFieldViewport(double offsetX, double offsetY);

// bomb.cpp
void processBombHits();
void updateBombState();
void drawBombCaption();
void drawBombEffect();

// camera_shake.cpp
void startScreenShake(int strength, int frames);
void updateScreenShake();

// check_time.cpp
void recordFunctionTime(const char *label, int finish = 0);

// effect.cpp
void updateVisualEffects();
int createEffect(int kind, int color, double x, double y);
void updateEffectLifetimes();

// ending.cpp
void drawEndingStory();
void drawStaffRoll();

// fps.cpp
void waitFrame();
void drawFPS(int x, int y);

// collision.cpp
int enemyCollisionExtent(int category);
int circlesOverlap(double x1, double y1, double x2, double y2, double radius1, double radius2);
int findItemSlot();
void checkEnemyDeath(int index);
void createEnemyDrops(int index);
void scatterPlayerPowerItems();
void damageEnemy(int index, int damage);
void initializeOptions(int first, int count);
void processCollisions();
void checkPlayerAttackHits();
void collectItems();

// point.cpp
int circleIntersectsQuad(Point *corners, Point incomingCenter, double radius);
double directedAngle(Point originPoint, Point firstPoint, Point secondPoint);
void subtractPoints(Point *result, Point *a, Point *b);
double dotProduct(Point *a, Point *b);
double crossProduct(Point *a, Point *b);
double pointSegmentDistance(double x, double y, double x1, double y1, double x2, double y2);
double pointWithinRadius(Point a, Point b, double radius);

// ini.cpp
void resetStage(int keepStage);
void initializeMenuAndSaveState();

// key.cpp
int updateKeyboardTime();
int CheckStatePadOrKey(unsigned int key);
void updatePadOrKeyTime();

// load.cpp
void loadResources(int loadSound);

// sequence.cpp
void initializeSequenceTable();

// music.cpp
void clearSoundRequests();
void playRequestedEffects();
void stopMusic();
void playMusic(int index, int fromStart);

// talk.cpp
void initializeDialogue(int event);
void drawDialogue();

// enemy.cpp
int enemyInsidePlayfield(int index);
int allocateBasicEnemy();
int allocateSpecialEnemy(int kind);
int countEnemiesInsidePlayfield();
void beginBossIntro();
void finishBossPhase(int outcome);
void beginBossPhase(int spell, int duration, int hp, int record);
void removeBoss(int mode);
void updateEnemies();

// draw.cpp
void drawFieldGraph(int x, int y, int graph, int trans);
void drawCenterText(double x, double y, const char *text, int color, int font);
void drawCenterFormat(double x, double y, int color, const char *text);
void setScaledDrawBright(double r, double g, double b);
void drawFieldRotaGraph(double x, double y, double scale, double angle, int graph, int trans, int turn);
void updateBossPhaseTimer();
void drawScene();

// scene.cpp
void startSceneMovies(int rewind);
void pauseSceneMovies();
void updateScenery();
void loadSceneGraphics(int scene);
void drawScenery();

// bullet.cpp
int bulletInsidePlayfield(int index);
void clearProjectile(int index, int command);
int markBubblesContainingPlayer();
void setBulletColor(int index, int red, int green, int blue);
void updateProjectiles();
void clearAllProjectiles(int command);
int allocateProjectile(int kind, int pool, int red, int green, int blue, int blendMode, int blendParam,
    int animated, int sound = 41);
void createProjectileSpread(int kind, int pool, int red, int green, int blue, int blendMode,
    int blendParam, double x, double y, int count, double spacing, double speed, double angle,
    int useAbsoluteAngle, int movement, int animated, int sound = 41);

// bullet_setup.cpp
void initializeProjectileMotion(int index, int movement);

// menu.cpp
void initializeTitle();
int drawTitleScene();
int updateTitleMenu();
void drawMenuBackground();
void updateMenuParticles();
int extraUnlocked(int character, int shot);
int omniverseUnlocked();
const char *titleMenuLabel(int index);
void returnToTitle();
void drawRankSelectScene();
void updateRankSelect();
void drawCharacterSelectScene();
void updateCharacterSelect();
void drawTitleLetters();
void openRankSelect();
void openCharacterSelect();
void updatePortraits();
void drawPortraits(int a, int b, int c);
void setPortraitTarget(int character, double x, double y, double scale, double alpha);
double characterScale(int character, double scale);
const char *characterDescription(int character, int category, int line);
void drawExtraStartScene();
void updateExtraStart();
void drawOmniverseStartScene();
void updateOmniverseStart();
void drawMusicRoomScene();
void updateMusicRoom();
void drawKeyConfigScene();
void updateKeyConfig();
void drawOptionsScene();
void updateOptions();
void openExtraStart();
void openOmniverseStart();
void openMusicRoom();
void openKeyConfig();
void openOptions();

// save.cpp
void saveSettingsAndScores();
void saveSpellRecords();
void loadSaveData();
void setMusicVolume(int percent);
void setEffectVolume(int percent);
const char *musicTitle(int index);
const char *themeDescription(int index);
const char *keyName(int index);
int keyAssignment(int index);
const char *stageName(int index);
const char *bossName(int index);
void drawProjectWebsite(int x, int y);
void drawFanworkNotice(int x, int y);

// approach.cpp
void approachValue(double *value, double target, double divisor);

// game_control.cpp
int pauseGate();
double selectDifficulty(double easy, double normal, double hard, double lunatic, double extra = 0.0, double omniverse = 0.0);
int selectDifficulty(int easy, int normal, int hard, int lunatic, int extra = 0, int omniverse = 0);
double selectCharacter(double a, double b, double c);
int selectCharacter(int a, int b, int c);

// math.cpp
int nextSequenceValue(int maximum);
double nextSequenceValue(double maximum);
double radiansToDegrees(double angle);
double degreesToRadians(double angle);

// stage.cpp
void startStageTitle();
void updateStageTitle();
void updateWhiteFlash();
void setMovementScale(double scale);
void updateItems();
void awardStageClearBonus();

// stage0_1.cpp
void stageZeroOpening();

// stage0_2.cpp
void stageZeroMiddleEncounter();
void stageZeroLaterWaves();

// stage0_boss.cpp
void stageZeroFinalEncounter();

// stage1_1.cpp
void stageOneOpening();

// stage1_2.cpp
void stageOneMiddleEncounter();
void stageOneLaterWaves();

// stage1_boss.cpp
void stageOneFinalEncounter();

// stage2_1.cpp
void stageTwoOpening();

// stage2_2.cpp
void stageTwoMiddleEncounter();
void stageTwoLaterWaves();

// stage2_boss.cpp
void stageTwoFinalEncounter();

// stage3_1.cpp
void stageThreeOpening();

// stage3_2.cpp
void stageThreeMiddleEncounter();
void stageThreeLaterWaves();

// stage3_boss.cpp
void stageThreeFinalEncounter();

// stage4_1.cpp
void stageFourOpening();

// stage4_2.cpp
void stageFourMiddleEncounter();
void stageFourLaterWaves();

// stage4_boss.cpp
void stageFourFinalEncounter();

// stage5_1.cpp
void stageFiveOpening();

// stage5_2.cpp
void stageFiveMiddleEncounter();

// stage5_boss.cpp
int createEnemyMarker(int kind, int colorIndex, int health, int update, double x, double y);
void stageFiveFinalEncounter();

// stage6_1.cpp
void stageSixOpening();

// stage6_2.cpp
void stageSixMiddleEncounter();

// stage6_3.cpp
void stageSixLaterWaves();

// stage6_boss.cpp
void updateSpecialStageScript();

// stage7.cpp
void updateSpecialChallenge();

// player.cpp
void movePlayer();
void updatePlayerLife();

// shot.cpp
void updatePlayerAttacks();
