#pragma once

#include <DxLib.h>
#include "define.h"

struct pt_t {
    double x, y;
};

struct pad_t {
    int key[PAD_MAX];
};

struct configpad_t {
    int left, right, up, down;
    int shot, bomb, slow, pause, skip;
};

enum RankId {
    RANK_EASY,
    RANK_NORMAL,
    RANK_HARD,
    RANK_LUNATIC,
    RANK_EXTRA,
    RANK_OMNIVERSE,
    RANK_COUNT
};

enum PlayerId {
    PLAYER_REIMU,
    PLAYER_MARISA,
    PLAYER_SANAE,
    PLAYER_COUNT
};

const int PLAYER_SHOT_COUNT = 3;
const int PLAYER_FRAMES = 4;

enum StageResult {
    STAGE_UNCLEARED,
    STAGE_CLEAR_WITH_CONTINUE,
    STAGE_CLEAR_NO_CONTINUE
};

enum SpellStat {
    SPELL_ATTEMPTS,
    SPELL_CAPTURES,
    SPELL_STAT_COUNT
};

struct SaveData {
    int matchless, musicVolume, effectVolume, showBackground, optionValue;
    int score[RANK_EXTRA+1][PLAYER_COUNT][PLAYER_SHOT_COUNT];
    int omniverseScore[PLAYER_COUNT][PLAYER_SHOT_COUNT][OMNIVERSE_RECORDS];
    StageResult stageProgress[RANK_EXTRA+1][PLAYER_COUNT][PLAYER_SHOT_COUNT][STAGE_EXTRA+1];
    int spellRecord[PLAYER_COUNT][PLAYER_SHOT_COUNT][SPELL_RECORDS][SPELL_STAT_COUNT];
    int omniverseSpellRecord[PLAYER_COUNT][PLAYER_SHOT_COUNT][OMNIVERSE_RECORDS][SPELL_STAT_COUNT];
};

enum Scene {
    SCENE_LOAD,
    SCENE_TITLE = 10,
    SCENE_RANK_SELECT,
    SCENE_CHARACTER_SELECT,
    SCENE_EXTRA,
    SCENE_MUSIC_ROOM,
    SCENE_KEY_CONFIG,
    SCENE_OPTIONS,
    SCENE_OMNIVERSE,
    SCENE_GAME_INIT = 99,
    SCENE_GAME,
    SCENE_ENDING,
    SCENE_STAFF_ROLL
};

enum PauseState {
    PAUSE_NONE,
    PAUSE_MENU,
    PAUSE_GAME_OVER,
    PAUSE_PRACTICE_OVER,
    PAUSE_PRACTICE_CLEAR,
    PAUSE_OMNIVERSE_OVER,
    PAUSE_OMNIVERSE_CLEAR
};

enum MusicTrack {
    BGM_TITLE,
    BGM_STAGE1,
    BGM_BOSS1,
    BGM_STAGE2,
    BGM_BOSS2,
    BGM_STAGE3,
    BGM_BOSS3,
    BGM_STAGE4,
    BGM_BOSS4,
    BGM_STAGE5,
    BGM_BOSS5,
    BGM_STAGE6,
    BGM_BOSS6,
    BGM_EXTRA,
    BGM_EXTRA_BOSS,
    BGM_ENDING,
    BGM_STAFF_ROLL,
    BGM_GAME_OVER
};

const int MUSIC_ROOM_TRACKS = BGM_STAFF_ROLL + 1;
const int MUSIC_ROOM_ROWS = 10;

enum FontSlot {
    FONT_TITLE_MENU,
    FONT_TITLE,
    FONT_HINT,
    FONT_NAME,
    FONT_DESCRIPTION,
    FONT_STAGE,
    FONT_SCORE,
    FONT_DECIMAL,
    FONT_DIFFICULTY,
    FONT_TIMER_INTEGER,
    FONT_TIMER_FRACTION,
    FONT_BOMB_NAME,
    FONT_HISTORY,
    FONT_DIALOGUE,
    FONT_STORY,
    FONT_PAUSE,
    FONT_SIMSUN,
    FONT_COUNT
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

enum PlayerState {
    PLAYER_NORMAL,
    PLAYER_HIT,
    PLAYER_RESPAWN
};

struct Player {
    PlayerState state;
    int stateFrame, power, point;
    int score, lives, bombs;
    int oxygen, hydrogen;
    int continueCount, invulnerabilityTimer, bombTimer;
    double bombNameX, bombNameY;
    char bombName[72];
    int animationIndex;
    double x, y;
    int shotFrame, animationFrame;
    int graze;
    double fastSpeed, fastDiagonalSpeed, slowSpeed, slowDiagonalSpeed;
    double itemDistance, hitRadius;
    int grazeInterval, initialHydrogen, clearBonusFrame, clearBonus;
};

struct Option {
    unsigned char unrecovered0[8];
    double x, y;
    pt_t normal, slow, offset;
    int targetEnemy,targetSerial;
    double historyX[HOMING_LENGTH], historyY[HOMING_LENGTH], historyAngle[HOMING_LENGTH];
};

struct WeaponShot {
    int active;
    int damage;
    int count;
    double x;
    double y;
    double move;
    double angle;
    double scale;
};

struct MainShot {
    int active;
    int damage;
    double x;
    double y;
};

enum FairyColor {
    FAIRY_RED,
    FAIRY_BLUE,
    FAIRY_GREEN,
    FAIRY_CYAN,
    FAIRY_YELLOW,
    FAIRY_MAGENTA,
    FAIRY_COUNT
};

const int BOSS_KIND_BASE = 10;
const int FAIRY_NO_DROP = 100;

enum EnemyDirection {
    ENEMY_FRONT,
    ENEMY_LEFT,
    ENEMY_RIGHT
};

enum BossMotion {
    BOSS_IDLE,
    BOSS_MOVE_RIGHT,
    BOSS_MOVE_LEFT,
    BOSS_ATTACK,
    BOSS_ATTACK_LOOP,
    BOSS_ATTACK_LOOP_FLIPPED
};

struct Enemy
{
    int active;
    int kind;
    int update;
    int count;
    EnemyDirection direction;
    int health;
    int maxHealth;
    int dropCount;
    int spriteFrame;
    int serial;
    int noContact;
    BossMotion bossMotion;
    int bossFrameTime;
    int bossFrame;
    double x;
    double y;
    double moveX;
    double moveY;
    unsigned char unrecovered88to111[24];
    double lastDrawX;
    double lastMoveX;
    int counter[10];
    double value[10];
};

enum DWeaponMode {
    DW_IDLE,
    DW_COLUMN,
    DW_MIX_COLUMNS,
    DW_ROW,
    DW_MIX_ROWS,
    DW_SWING
};

struct BulletRadius {
    double graze, hit;
};

enum IllusionCounter {
    ILLUSION_PLAYER,
    ILLUSION_COLOR,
    ILLUSION_TIMER = 8,
    ILLUSION_FRAME
};

const int ILLUSION_FRAMES = 4;
const int ILLUSION_FADE = 90;

enum ReversiCell {
    STONE_BLACK = -1,
    STONE_EMPTY,
    STONE_WHITE
};

const int REVERSI_CELL = 48;
const int WHITE_STONE_BASE = 200;

enum TransferRingPhase {
    RING_CAPTURE,
    RING_WAIT,
    RING_RELEASE
};

enum TransferPhase {
    TRANSFER_MOVING,
    TRANSFER_FADE_OUT,
    TRANSFER_HIDDEN,
    TRANSFER_FADE_IN
};

enum TrackCounter {
    TRACK_RING,
    TRACK_TARGET,
    TRACK_STEP,
    TRACK_DIRECTION,
    TRACK_REVERSE_DELAY
};

const int FIRST_TRACK_BULLET = 100;
const int TRACK_SPACING = 40;
const int INNER_TRACK_RADIUS = 80;

enum AllyCounter {
    ALLY_PLAYER,
    ALLY_FOLLOW
};

const int ALLY_RADIUS = 50;

enum BulletState {
    BULLET_FREE,
    BULLET_ACTIVE,
    BULLET_APPEARING,
    BULLET_DISAPPEARING
};

enum ClearCommand {
    CLEAR_BULLET,
    CLEAR_BUBBLE,
    FORCE_CLEAR_BULLET = 100,
    FORCE_CLEAR_BUBBLE
};

struct Bullet
{
    BulletState state;
    int kind;
    int update;
    int count;
    int lifecycleCount;
    int grazeTimer;
    int red;
    int green;
    int blue;
    unsigned char unresolved36to43[8];
    int blendMode;
    int blendParam;
    int clearProtection;
    int slot;
    int noCollision;
    double x;
    double y;
    double moveX;
    double moveY;
    double angle;
    double speed;
    double scale;
    int counter[10];
    double value[10];
};

enum BubblePhase {
    BUBBLE_CLOSE = -1,
    BUBBLE_START,
    BUBBLE_NORMAL,
    BUBBLE_BURST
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

enum ItemKind {
    ITEM_POWER,
    ITEM_LARGE_POWER,
    ITEM_FULL_POWER,
    ITEM_POINT,
    ITEM_HYDROGEN,
    ITEM_LARGE_HYDROGEN,
    ITEM_OXYGEN,
    ITEM_LARGE_OXYGEN,
    ITEM_KIND_COUNT
};

enum ItemMovement {
    ITEM_FALLING,
    ITEM_AUTO_COLLECT,
    ITEM_ATTRACTED
};

enum ItemCollection {
    ITEM_NORMAL,
    ITEM_BUBBLE,
    ITEM_BUBBLE_POWER,
    ITEM_OMNIVERSE
};

struct Item
{
    int active;
    int count;
    ItemKind kind;
    ItemMovement moveState;
    ItemCollection collectState;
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
    int active;
    int param[2];
    double x, y;
    double value[10];
};

struct bright_set_t {
    unsigned char brt;
};

struct dn_t {
    int flag, cnt, time, size;
    double x, y;
};

enum BossId {
    BOSS_KONOHA,
    BOSS_NARUKO,
    BOSS_MIYO,
    BOSS_TUBAME,
    BOSS_KASUMI,
    BOSS_MEGUMI,
    BOSS_MIKOTO,
    BOSS_OTOHIME,
    BOSS_COUNT
};

const int ILLUSION_GRAPH = BOSS_COUNT;

enum NarukoMovie {
    NARUKO_STAGE_MOVIE = 2,
    NARUKO_MOVIE_A,
    NARUKO_MOVIE_B
};

enum NarukoBackground {
    NARUKO_APPROACH,
    NARUKO_FADE_IN,
    NARUKO_PLAY_A,
    NARUKO_FADE_TO_B,
    NARUKO_PLAY_B,
    NARUKO_FADE_TO_A
};

enum BossRedMode {
    BOSS_RED_OFF,
    BOSS_RED_GROW,
    BOSS_RED_PULSE,
    BOSS_RED_SHRINK,
    BOSS_RED_DETACHED
};

enum BossBlueMode {
    BOSS_BLUE_OFF,
    BOSS_BLUE_GROW,
    BOSS_BLUE_SHRINK
};

enum BossPhase {
    BOSS_PHASE_NONE,
    BOSS_PHASE_NORMAL,
    BOSS_PHASE_SPELL
};

enum BossPhaseEnd {
    BOSS_HP_DEPLETED,
    BOSS_TIME_UP
};

enum BossExit {
    BOSS_DEFEAT_COLLECT,
    BOSS_DEFEAT,
    BOSS_RETREAT
};

enum SpellResult {
    SPELL_FAILED,
    SPELL_CAPTURED
};

struct BossPhaseState {
    int enemyIndex;
    int portraitGraph;
    int active;
    unsigned char unrecovered12[4];
    BossId kind;
    unsigned char unrecovered20[4];
    int showMarker;
    int alpha;
    int damageMode;
    unsigned char unrecovered36[52];
    BossPhase phase;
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
    BossRedMode redMode;
    BossBlueMode blueMode;
    int redTriple;
    double redPercent;
    double redAngle;
    double redPulseAngle;
    double redSpeed;
    double redDamping;
    double blueX;
    double blueY;
    double blueScale;
    double blueDecay;
    SpellResult phaseResult;
    int phaseResultTimer;
    int bonus;
    int bonusDecay;
    int spellsLeft;
    int spellRecordIndex;
    unsigned char unrecovered360[80];
};

struct flash_t {
    int active, frame, mode, duration;
    double alpha;
};

struct stage_title_t {
    int active, graph, frame, alpha;
};

struct ObChild_t {
    float x, y, z;
    VERTEX_3D Vertex[6];
};

struct Object_t {
    int Type;
    int Img;
    int ImgSize;
    int ImgX1, ImgX2, ImgY1, ImgY2;
    float LargeX, LargeY;
    float Zhaba;
    float FromZ, ToZ, FadeFromZ, FadeToZ;
    int ObchindMax;
    ObChild_t ObChild[OBCHILD_MAX];
};

struct MusicBanner
{
    double x;
    int frames;
    char title[64];
};

struct DialoguePosition { double x,y; };

const int NO_PORTRAIT = -1;
const int ALL_PLAYERS = PLAYER_COUNT;
const int BOSS_TRIO = BOSS_COUNT;

enum DialogueEvent {
    TALK_KONOHA_BEFORE,
    TALK_KONOHA_AFTER,
    TALK_NARUKO_BEFORE,
    TALK_NARUKO_AFTER,
    TALK_MIYO,
    TALK_TUBAME_BATTLE,
    TALK_TUBAME_AFTER,
    TALK_KASUMI_BEFORE,
    TALK_KASUMI_AFTER,
    TALK_MEGUMI_MID,
    TALK_MEGUMI_BEFORE,
    TALK_MEGUMI_AFTER,
    TALK_MIKOTO,
    TALK_OTOHIME_BEFORE,
    TALK_OTOHIME_BATTLE,
    TALK_OTOHIME_AFTER,
    TALK_BUBBLE_1 = 20,
    TALK_BUBBLE_2,
    TALK_BUBBLE_3,
    TALK_BUBBLE_4
};

enum DialogueMode {
    DIALOGUE_NONE,
    DIALOGUE_PLAYER,
    DIALOGUE_ENEMY,
    DIALOGUE_END,
    DIALOGUE_HIDE
};

struct DialogueState
{
    DialogueEvent event;
    int frame, lineStep, waitFrames;
    DialogueMode mode;
    int playerIds[3], enemyIds[3];
    int playerExpressions[3], enemyExpressions[3];
    PlayerId speakingCharacter;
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
