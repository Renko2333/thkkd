#include "../include/GV.h"

BombEffect bombEffects[BOMB_EFFECT_MAX] = {0};
int playerGraphs[3][12] = {0};
int portraitGraphs[PLAYER_COUNT][8] = {0};
DialogueState dialogue = {};
TitleLetter titleLetters[5] = {0};
int soundRequests[SE_MAX] = {0};
int sceneProgress = 0;
int rankGraphs[RANK_COUNT] = {0};
configpad_t configpad = {0};
double backgroundValues[20] = {0};
RankTitle rankTitle[RANK_COUNT] = {0};
Effect effects[EFFECT_MAX] = {0};
int fonts[FONT_COUNT] = {0};
int bombGraphs[3][3] = {0};
int sequenceIndex = 0;
int playerCharacter = 0;
BulletRadius bulletRadius[BULLET_RADIUS_MAX] = {0};
int stage_title_count[STAGE_NUM] = {0};
int bossPortraitGraphs[BOSS_COUNT][5] = {0};
int focusGraphs[10] = {0};
Option options[OPTION_MAX] = {0};
int backgroundCounters[10] = {0};
int overlayGraphs[20] = {0};
double shotPanelAlpha = 0.0;
Item items[ITEM_MAX] = {0};
int bulletGraphs[BULLET_GRAPH_MAX][4] = {0};
int subMode = 0;
int itemGraphs[ITEM_KIND_COUNT] = {0};
configpad_t editPad = {0};
int ObjectNum = 0;
int practiceStartPart = 0;
MenuLight menuLights[5] = {0};
CharacterPortrait characterPortrait[PLAYER_COUNT] = {0};
flash_t flash = {0};
int sequenceTable[SEQUENCE_LENGTH] = {0};
int scratchCounters[40] = {0};
MenuParticle menuParticles[50] = {0};
int fairyGraphs[FAIRY_COUNT][4] = {0};
int currentMusic = BGM_TITLE;
PauseState pauseState = PAUSE_NONE;
int dialogueTitleAlpha = 0;
int titleLetterGraphs[5] = {0};
int soundEffects[SE_MAX] = {0};
stage_title_t stageTitle = {0};
int nextBulletSlot[BULLET_GROUPS+1] = {0};
int bossColorGraphs[2] = {0};
MusicBanner musicBanner = {0};
int stageNameGraphs[STAGE_EXTRA+1] = {0};
int weaponShotGraphs[3][3] = {0};
WeaponShot weaponShots[WEAPON_SHOT_MAX] = {0};
int optionGraphs[3][3] = {0};
int enemySerial = 0;
SaveData editData = {0};
int sceneGraphs[8] = {0};
bright_set_t bright_set = {0};
dn_t dn = {0};
int difficulty = 0;
int playerShot = 0;
int practiceMode = 0;
int endingGraphs[3][5] = {0};
EndingScene ending = {0};
int dialogueTitleTimer = 0;
int bossGraphs[BOSS_COUNT+1][16] = {0};
BossPhaseState bossState = {0};
SaveData saveData = {0};
int sceneMultiplier = 0;
Object_t Object[OBJECT_NUM_MAX] = {0};
MainShot mainShots[MAIN_SHOT_MAX] = {0};
double scratchValues[40] = {0};
int frameGraphs[4] = {0};
int mainShotGraphs[3] = {0};
int totalFrames = 0;
int menuValues[16] = {0};
double musicListX[MUSIC_ROOM_TRACKS] = {0};
Enemy enemies[ENEMY_MAX] = {0};
Player player = {PLAYER_NORMAL};
Scene func_state = SCENE_LOAD;
int musicHandle = 0;
Bubble bubbles[BUBBLE_MAX] = {0};
Bullet bullets[BULLET_MAX] = {BULLET_FREE};
double shotPanelTargetAlpha = 0.0;
int sceneFrame = 0;
int sceneMode = 0;
ShotChoice shotChoice[PLAYER_SHOT_COUNT] = {0};
VECTOR stageVectors[ORBIT_SHOTS] = {0};
VECTOR spherePoints[SPHERE_DIVISIONS*SPHERE_DIVISIONS] = {0};

void applyDisplayConfig()
{
    int windowedMode, graphWidth, graphHeight, colorDepth, useDirectDraw;
    double rate;
    FILE *fp;
    char text0[6];

    fp = fopen("config.txt", "r");
    if (fp == NULL)
    {
        strcpy(text0, "00100");
        fp = fopen("config.txt", "w");
        fputs(text0, fp);
        fclose(fp);
    }
    else
    {
        fgets(text0, sizeof(text0), fp);
    }

    if (text0[0] == '0') windowedMode = 1;
    else if (text0[0] == '1') windowedMode = 0;
    else windowedMode = 1;

    if (text0[1] == '0') rate = 1.0;
    else if (text0[1] == '1') rate = 1.5;
    else if (text0[1] == '2') rate = 1.6;
    else if (text0[1] == '3') rate = 2.0;
    else rate = 1.0;

    if (text0[2] == '0') { graphWidth = 320; graphHeight = 240; }
    else if (text0[2] == '1') { graphWidth = 640; graphHeight = 480; }
    else if (text0[2] == '2') { graphWidth = 800; graphHeight = 600; }
    else if (text0[2] == '3') { graphWidth = 1024; graphHeight = 768; }
    else if (text0[2] == '4') { graphWidth = 1280; graphHeight = 800; }
    else if (text0[2] == '5') { graphWidth = 1280; graphHeight = 1024; }
    else { graphWidth = 640; graphHeight = 480; }

    if (text0[3] == '0') colorDepth = 16;
    else if (text0[3] == '1') colorDepth = 32;
    else colorDepth = 16;

    if (text0[4] == '0') useDirectDraw = 1;
    else if (text0[4] == '1') useDirectDraw = 0;
    else useDirectDraw = 1;

    DxLib::SetGraphMode(graphWidth, graphHeight, colorDepth);
    if (windowedMode)
    {
        DxLib::ChangeWindowMode(TRUE);
        DxLib::SetWindowSizeExtendRate(rate);
        DxLib::SetWindowInitPosition(16, 16);
    }
    if (!useDirectDraw) DxLib::SetUseDirectDrawFlag(FALSE);
}

int ProcessLoop()
{
    if (DxLib::ProcessMessage() != 0)
        return -1;
    if (DxLib::ClearDrawScreen() != 0)
        return -1;
    GetHitKeyStateAll_2();
    GetHitPadStateAll();
    return 0;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previousInstance,
                   LPSTR commandLine, int showCommand)
{
    applyDisplayConfig();
    DxLib::SetAlwaysRunFlag(TRUE);
    DxLib::SetMainWindowText("ìåï˚äCåbì∞Å@Å` Marine Benefit.");
    if (DxLib::DxLib_Init() == -1 || DxLib::SetDrawScreen(DX_SCREEN_BACK) != 0)
        return -1;
    DxLib::SetDrawArea(0, 0, 640, 480);
    DxLib::SetDrawMode(DX_DRAWMODE_BILINEAR);
    while (ProcessLoop() == 0)
    {
        clearSoundRequests();
        switch (func_state)
        {
        case SCENE_LOAD:
            DxLib::SetUseDXArchiveFlag(TRUE);
            loadSaveData();
            loadResources(1);
            initializeSequenceTable();
            initializeMenuAndSaveState();
            returnToTitle();
            initializeTitle();
            drawProjectWebsite(2, 2);
            break;
        case SCENE_TITLE:
            if (drawTitleScene())
            {
                DxLib::DxLib_End();
                return 0;
            }
            drawProjectWebsite(2, 2);
            break;
        case SCENE_RANK_SELECT:
            drawRankSelectScene();
            drawProjectWebsite(2, 463);
            break;
        case SCENE_CHARACTER_SELECT:
            drawCharacterSelectScene();
            drawProjectWebsite(2, 463);
            break;
        case SCENE_EXTRA:
            drawExtraStartScene();
            drawProjectWebsite(2, 463);
            break;
        case SCENE_OMNIVERSE:
            drawOmniverseStartScene();
            drawProjectWebsite(2, 463);
            break;
        case SCENE_MUSIC_ROOM:
            drawMusicRoomScene();
            drawProjectWebsite(2, 463);
            break;
        case SCENE_KEY_CONFIG:
            drawKeyConfigScene();
            drawProjectWebsite(2, 463);
            break;
        case SCENE_OPTIONS:
            drawOptionsScene();
            drawProjectWebsite(2, 463);
            break;
        case SCENE_GAME_INIT:
            resetStage(0);
            func_state = SCENE_GAME;
            break;
        case SCENE_GAME:
            if (pauseGate())
                break;
            updatePlayerLife();
            movePlayer();
            updatePlayerAttacks();
            updateBombState();
            updateEnemies();
            updateProjectiles();
            processCollisions();
            updateVisualEffects();
            updateBossPhaseTimer();
            updateItems();
            updateStageTitle();
            updateWhiteFlash();
            updateScenery();
            drawScene();
            sceneFrame++;
            break;
        case SCENE_ENDING:
            drawEndingStory();
            break;
        case SCENE_STAFF_ROLL:
            drawStaffRoll();
            break;
        }
        playRequestedEffects();
        drawFanworkNotice(534, 2);
        fps_wait();
        DxLib::ScreenFlip();
        totalFrames++;
    }
    DxLib::DxLib_End();
    return 0;
}
