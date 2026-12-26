#pragma once

#include <DxLib.h>

struct Point {
    double x, y;
};

struct pad_t {
    int key[16];
};

struct configpad_t {
    int left, right, up, down;
    int shot, bomb, slow, pause, skip;
};

struct SaveData {
    int matchless, musicVolume, effectVolume, showBackground, optionValue;
    int highScore[5][3][3];
    int secondaryScore[3][3][40];
    int stageProgress[5][3][3][7];
    int spellRecord[3][3][160][2];
    int secondarySpellRecord[3][3][40][2];
};

enum MenuSlot {
    MENU_TITLE,
    MENU_DIFFICULTY,
    MENU_CHARACTER,
    MENU_SHOT,
    MENU_STAGE,
    MENU_MUSIC,
    MENU_MUSIC_TOP,
    MENU_KEY_CONFIG,
    MENU_OPTION,
    MENU_CHARACTER_FLAG,
    MENU_STATE,
    MENU_TIME,
    MENU_PAUSE_SELECTION
};

struct TitleLetter {
    int settled;
    double x,y,velocity,acceleration,angle,angleStep;
};

struct MenuLight { double x, y; int red, green, blue; };

struct MenuParticle { double x, y, vx, vy, scale; };

struct RankTitle {
    double position, scale, alpha;
    double targetPosition, targetScale, targetAlpha;
};

struct CharacterPortrait {
    double x,y,scale,alpha;
    double targetX,targetY,targetScale,targetAlpha;
};

struct ShotChoice { double position,targetPosition,alpha,targetAlpha; };

struct Player {
    int state,stateFrame,power,unknown12,score,lives,bombs,fieldMeterPosition,fieldMeterLength,continueCount,invulnerabilityTimer,bombTimer;
    double bombNameX,bombNameY;
    char bombName[72];
    int animationIndex;
    unsigned char unrecovered140[4];
    double x,y;
    int shotFrame,animationFrame;
    int graze,unknown172;
    double fastSpeed,fastDiagonalSpeed,slowSpeed,slowDiagonalSpeed;
    double itemDistance,optionRate;
    int optionPeriod,initialResource,clearBonusFrame,clearBonus;
};

struct Option {
    unsigned char unrecovered0[8];
    double x,y,distance,secondDistance,rate,secondRate,currentOffsetX,currentOffsetY;
    int targetEnemy,targetSerial;
    double historyX[20],historyY[20],historyAux[20];
};

struct PlayerAttack {
    int active;
    int damage;
    int count;
    double x;
    double y;
    double move;
    double angle;
    double scale;
};

struct SmallPlayerAttack {
    int active;
    int damage;
    double x;
    double y;
};

struct Enemy
{
    int active;
    int kind;
    int update;
    int count;
    int unknown16;
    int health;
    int maxHealth;
    int unknown28;
    int unknown32;
    int serial;
    int unknown40;
    int unknown44;
    int unknown48;
    int unknown52;
    double x;
    double y;
    double unknown72;
    double unknown80;
    unsigned char unrecovered88to111[24];
    double unknown112;
    double unknown120;
    int counter[10];
    double value[10];
};

struct Bullet
{
    int active;
    int kind;
    int update;
    int count;
    int lifecycleCount;
    int unknown20;
    int red;
    int green;
    int blue;
    unsigned char unresolved36to43[8];
    int blendMode;
    int blendParam;
    int clearProtection;
    int unknown56;
    int unknown60;
    double x;
    double y;
    double moveX;
    double moveY;
    double angle;
    double speed;
    double unknown112;
    int counter[10];
    double value[10];
};

struct Bubble
{
    int active;
    int update;
    int count;
    int rangeMarker;
    double x;
    double y;
    double radius;
    double targetRadius;
    double red;
    double green;
    double blue;
    int counter[10];
    double value[10];
};

struct Item
{
    int active;
    int count;
    int kind;
    int moveState;
    int collectState;
    double x;
    double y;
    double moveX;
    double moveY;
    double fallSpeed;
};

struct Effect {
    int active;
    int frame;
    int color;
    int kind;
    int enemyKind, enemyHealth, enemyUpdate;
    unsigned char unresolved28[68];
    double x, y;
};

struct BombEffect
{
    int active, stripeColumn, stripeRow, unknown12;
    double x,y, scaleOrAngle, radiusOrScale, unknown48, brightnessGreen, alpha, angle, commonScale;
    double centerX,centerY;
    unsigned char unresolved104to111[8];
};

struct ScreenShakeState {
    int shakeActive;
    int shakeFrames;
    unsigned char unrecovered8[4];
    int shakeStrength;
    double screenOffsetX;
    double screenOffsetY;
};

struct BossPhaseState {
    int specialIndex;
    int specialData;
    int specialFlag;
    unsigned char unrecovered12[4];
    int specialKind;
    unsigned char unrecovered20[4];
    int specialEnabled;
    int specialDisplayValue;
    int specialStatus;
    unsigned char unrecovered36[52];
    int specialCounter;
    int phaseMiss;
    int phaseBomb;
    int phaseSeconds;
    int phaseFrame;
    int phaseDuration;
    int damageDelay;
    int phaseTitleActive;
    char phaseDisplayName[64];
    char bossDisplayName[32];
    double titleX;
    double titleY;
    double titleSlide;
    double titleOpacity;
    int introMode;
    int effectMode;
    int introVariant;
    unsigned char unrecovered260[4];
    double introPercent;
    double introOffset;
    double introAngle;
    double introVelocity;
    double introDamping;
    double effectX;
    double effectY;
    double effectScale;
    double effectDecay;
    int phaseResult;
    int phaseResultTimer;
    int bonus;
    int bonusDecay;
    int specialLevel;
    int spellRecordIndex;
    unsigned char unrecovered360[80];
};

struct StageTitleState {
    int stageTitleActive;
    int stageTitleGraph;
    int stageTitleFrame;
    int stageTitleAlpha;
};

struct BackgroundSlice {
    VECTOR center;
    VERTEX_3D vertices[6];
};

struct BackgroundPanel {
    int mode;
    int graph;
    int textureSize;
    int left, right, top, bottom;
    float halfWidth, halfHeight;
    float step;
    float front, back, frontLimit, backLimit;
    int sliceCount;
    BackgroundSlice slices[11];
};

struct MusicBanner
{
    double x;
    int frames;
    char title[64];
};

struct DialoguePosition { double x,y; };

struct DialogueState
{
    int event, frame, lineStep, waitFrames, speaker;
    int playerIds[3], enemyIds[3];
    int playerExpressions[3], enemyExpressions[3];
    int speakingCharacter;
    DialoguePosition playerPosition[3];
    double playerOffset;
    DialoguePosition enemyPosition[3];
    double enemyOffset,scale;
};

struct EndingScene
{
    int frame;
    int line;
    int storyKind;
    int picture;
    unsigned int color[4];
    int fade;
    char text[4][96];
};

typedef void (*EnemyUpdateHandler)(int);
typedef void (*UpdateHandler)(int);
