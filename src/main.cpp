#include "../include/GV.h"

BombEffect bombEffects[30] = {0};
int playerGraphs[3][12] = {0};
int portraitGraphs[3][8] = {0};
DialogueState dialogue = {0};
TitleLetter titleLetters[5] = {0};
int soundRequests[100] = {0};
int sceneProgress = 0;
int rankGraphs[6] = {0};
configpad_t configpad = {0};
double backgroundValues[20] = {0};
RankTitle rankTitle[6] = {0};
Effect effects[50] = {0};
int titleMenuFont = 0;
int titleFont = 0;
int hintFont = 0;
int nameFont = 0;
int descriptionFont = 0;
int stageFont = 0;
int scoreFont = 0;
int decimalFont = 0;
int difficultyFont = 0;
int timerIntegerFont = 0;
int timerFractionFont = 0;
int bombNameFont = 0;
int historyFont = 0;
int dialogueFont = 0;
int storyFont = 0;
int pauseFont = 0;
int extraFont = 0;
int bombGraphs[3][3] = {0};
int sequenceIndex = 0;
int playerCharacter = 0;
double bulletRadius[40][2] = {0};
int initialValues[6] = {0};
int bossPortraitGraphs[8][5] = {0};
int focusGraphs[10] = {0};
Option options[4] = {0};
int backgroundCounters[10] = {0};
int overlayGraphs[20] = {0};
double shotPanelAlpha = 0.0;
Item items[100] = {0};
int bulletGraphs[30][4] = {0};
int subMode = 0;
int itemGraphs[ITEM_KIND_COUNT] = {0};
configpad_t editPad = {0};
int backgroundPanelCount = 0;
int practiceStartPart = 0;
MenuLight menuLights[5] = {0};
CharacterPortrait characterPortrait[3] = {0};
int whiteFlashActive = 0;
int whiteFlashFrame = 0;
int whiteFlashMode = 0;
int whiteFlashDuration = 0;
double whiteFlashAlpha = 0.0;
int sequenceTable[1024] = {0};
int scratchCounters[40] = {0};
MenuParticle menuParticles[50] = {0};
int fairyGraphs[6][4] = {0};
int currentMusic = 0;
PauseState pauseState = PAUSE_NONE;
int dialogueTitleAlpha = 0;
int titleLetterGraphs[5] = {0};
int soundEffects[100] = {0};
StageTitleState stageTitle = {0};
int nextBulletSlot[4] = {0};
int bossColorGraphs[2] = {0};
MusicBanner musicBanner = {0};
int stageNameGraphs[7] = {0};
int attackGraphs[3][3] = {0};
PlayerAttack moving[80] = {0};
int optionGraphs[3][3] = {0};
int enemySerial = 0;
SaveData editData = {0};
int sceneGraphs[8] = {0};
unsigned char drawBrightness = 0;
ScreenShakeState shakeState = {0};
int difficulty = 0;
int playerShot = 0;
int practiceMode = 0;
int endingGraphs[3][5] = {0};
EndingScene ending = {0};
int dialogueTitleTimer = 0;
int bossGraphs[9][16] = {0};
BossPhaseState bossState = {0};
SaveData saveData = {0};
int sceneMultiplier = 0;
BackgroundPanel backgroundPanels[11] = {0};
SmallPlayerAttack smallShots[20] = {0};
double scratchValues[40] = {0};
int frameGraphs[4] = {0};
int smallAttackGraphs[3] = {0};
int totalFrames = 0;
int menuValues[16] = {0};
double musicListX[17] = {0};
Enemy enemies[80] = {0};
Player player = {0};
int scene = 0;
int musicHandle = 0;
Bubble bubbles[32] = {0};
Bullet bullets[3000] = {0};
double shotPanelTargetAlpha = 0.0;
int sceneFrame = 0;
int sceneMode = 0;
ShotChoice shotChoice[3] = {0};
VECTOR stageVectors[12] = {0};
VECTOR spherePoints[100] = {0};

void applyDisplayConfig()
{
    int windowedMode, graphWidth, graphHeight, colorDepth, use3D;
    double rate;
    FILE *fp;
    char config[6];

    fp = fopen("config.txt", "r");
    if (fp == NULL)
    {
        strcpy(config, "00100");
        fp = fopen("config.txt", "w");
        fputs(config, fp);
        fclose(fp);
    }
    else
    {
        fgets(config, 6, fp);
    }

    if (config[0] == '0') windowedMode = 1;
    else if (config[0] == '1') windowedMode = 0;
    else windowedMode = 1;

    if (config[1] == '0') rate = 1.0;
    else if (config[1] == '1') rate = 1.5;
    else if (config[1] == '2') rate = 1.6;
    else if (config[1] == '3') rate = 2.0;
    else rate = 1.0;

    if (config[2] == '0') { graphWidth = 320; graphHeight = 240; }
    else if (config[2] == '1') { graphWidth = 640; graphHeight = 480; }
    else if (config[2] == '2') { graphWidth = 800; graphHeight = 600; }
    else if (config[2] == '3') { graphWidth = 1024; graphHeight = 768; }
    else if (config[2] == '4') { graphWidth = 1280; graphHeight = 800; }
    else if (config[2] == '5') { graphWidth = 1280; graphHeight = 1024; }
    else { graphWidth = 640; graphHeight = 480; }

    if (config[3] == '0') colorDepth = 16;
    else if (config[3] == '1') colorDepth = 32;
    else colorDepth = 16;

    if (config[4] == '0') use3D = 1;
    else if (config[4] == '1') use3D = 0;
    else use3D = 1;

    DxLib::SetGraphMode(graphWidth, graphHeight, colorDepth, 60);
    if (windowedMode)
    {
        DxLib::ChangeWindowMode(TRUE);
        DxLib::SetWindowSizeExtendRate(rate);
        DxLib::SetWindowInitPosition(16, 16);
    }
    if (!use3D) DxLib::SetUseDirectDrawFlag(FALSE);
}

int prepareFrame()
{
    if (DxLib::ProcessMessage() != 0)
        return -1;
    if (DxLib::ClearDrawScreen() != 0)
        return -1;
    updateKeyboardTime();
    updatePadOrKeyTime();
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
    while (prepareFrame() == 0)
    {
        clearSoundRequests();
        switch (scene)
        {
        case 0:
            DxLib::SetUseDXArchiveFlag(TRUE);
            loadSaveData();
            loadResources(1);
            initializeSequenceTable();
            initializeMenuAndSaveState();
            returnToTitle();
            initializeTitle();
            drawProjectWebsite(2, 2);
            break;
        case 10:
            if (drawTitleScene())
            {
                DxLib::DxLib_End();
                return 0;
            }
            drawProjectWebsite(2, 2);
            break;
        case 11:
            drawRankSelectScene();
            drawProjectWebsite(2, 463);
            break;
        case 12:
            drawCharacterSelectScene();
            drawProjectWebsite(2, 463);
            break;
        case 13:
            drawExtraStartScene();
            drawProjectWebsite(2, 463);
            break;
        case 17:
            drawOmniverseStartScene();
            drawProjectWebsite(2, 463);
            break;
        case 14:
            drawMusicRoomScene();
            drawProjectWebsite(2, 463);
            break;
        case 15:
            drawKeyConfigScene();
            drawProjectWebsite(2, 463);
            break;
        case 16:
            drawOptionsScene();
            drawProjectWebsite(2, 463);
            break;
        case 99:
            resetStage(0);
            scene = 100;
            break;
        case 100:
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
        case 101:
            drawEndingStory();
            break;
        case 102:
            drawStaffRoll();
            break;
        }
        playRequestedEffects();
        drawFanworkNotice(534, 2);
        waitFrame();
        DxLib::ScreenFlip();
        totalFrames++;
    }
    DxLib::DxLib_End();
    return 0;
}
