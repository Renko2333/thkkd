#include "../include/GV.h"

void loadResources(int loadSound)
{
    int n, i, j;
    char filename[64];
    int time = GetNowCount();
    frameGraphs[0] = LoadGraph("dat/img/board/frame00.png");
    frameGraphs[1] = LoadGraph("dat/img/board/frame01.png");
    frameGraphs[2] = LoadGraph("dat/img/board/frame02.png");
    frameGraphs[3] = LoadGraph("dat/img/board/frame03.png");
    focusGraphs[0] = LoadGraph("dat/img/char/atari.png");
    overlayGraphs[SPELL_FAILED] = LoadGraph("dat/img/board/getSpell0.png");
    overlayGraphs[SPELL_CAPTURED] = LoadGraph("dat/img/board/getSpell1.png");
    overlayGraphs[5] = LoadGraph("dat/img/board/talkBack.png");
    overlayGraphs[6] = LoadGraph("dat/img/enemy/enemy.png");
    overlayGraphs[7] = LoadGraph("dat/img/back/back610.jpg");
    overlayGraphs[8] = LoadGraph("dat/img/board/starLife.png");
    overlayGraphs[9] = LoadGraph("dat/img/board/starBomb.png");
    overlayGraphs[10] = LoadGraph("dat/img/board/lineO_Now.png");
    overlayGraphs[11] = LoadGraph("dat/img/board/lineO_Max.png");
    overlayGraphs[12] = LoadGraph("dat/img/board/lineH_Now.png");
    overlayGraphs[13] = LoadGraph("dat/img/board/lineH_Max.png");
    bulletGraphs[0][0] = LoadGraph("dat/img/tama/tama0_0.bmp");
    bulletGraphs[0][1] = LoadGraph("dat/img/tama/tama0_1.bmp");
    bulletGraphs[1][0] = LoadGraph("dat/img/tama/tama1_0.bmp");
    bulletGraphs[1][1] = LoadGraph("dat/img/tama/tama1_1.bmp");
    bulletGraphs[1][2] = LoadGraph("dat/img/tama/tama1_2.bmp");
    bulletGraphs[2][0] = LoadGraph("dat/img/tama/tama2_0.bmp");
    bulletGraphs[2][1] = LoadGraph("dat/img/tama/tama2_1.bmp");
    bulletGraphs[3][0] = LoadGraph("dat/img/tama/tama3_0.bmp");
    bulletGraphs[3][1] = LoadGraph("dat/img/tama/tama3_1.bmp");
    bulletGraphs[4][0] = LoadGraph("dat/img/tama/tama4_0.bmp");
    bulletGraphs[4][1] = LoadGraph("dat/img/tama/tama4_1.bmp");
    bulletGraphs[5][0] = LoadGraph("dat/img/tama/tama5_0.bmp");
    bulletGraphs[9][0] = LoadGraph("dat/img/tama/tama9_0.bmp");
    bulletGraphs[9][1] = LoadGraph("dat/img/tama/tama9_1.bmp");
    bulletGraphs[10][0] = LoadGraph("dat/img/tama/tama10_0.bmp");
    bulletGraphs[10][1] = LoadGraph("dat/img/tama/tama10_1.bmp");
    bulletGraphs[11][0] = LoadGraph("dat/img/tama/tama11_0.bmp");
    bulletGraphs[11][1] = LoadGraph("dat/img/tama/tama11_1.bmp");
    bulletGraphs[12][0] = LoadGraph("dat/img/tama/tama12_0.bmp");
    bulletGraphs[12][1] = LoadGraph("dat/img/tama/tama12_1.bmp");
    bulletGraphs[16][0] = LoadGraph("dat/img/tama/tama16_0.bmp");
    bulletGraphs[16][1] = LoadGraph("dat/img/tama/tama16_1.bmp");
    bulletGraphs[17][0] = LoadGraph("dat/img/tama/tama17_0.bmp");
    bulletGraphs[17][1] = LoadGraph("dat/img/tama/tama17_1.bmp");
    bulletGraphs[18][0] = LoadGraph("dat/img/tama/tama31_0.bmp");
    LoadDivGraph("dat/img/char/p0.png", PLAYER_FRAMES*3, PLAYER_FRAMES, 3, 48, 48, playerGraphs[0]);
    LoadDivGraph("dat/img/char/p1.png", PLAYER_FRAMES*3, PLAYER_FRAMES, 3, 48, 48, playerGraphs[1]);
    LoadDivGraph("dat/img/char/p2.png", PLAYER_FRAMES*3, PLAYER_FRAMES, 3, 48, 48, playerGraphs[2]);
    mainShotGraphs[0] = LoadGraph("dat/img/shot/main0.png");
    mainShotGraphs[1] = LoadGraph("dat/img/shot/main1.png");
    mainShotGraphs[2] = LoadGraph("dat/img/shot/main2.png");
    weaponShotGraphs[0][0] = LoadGraph("dat/img/shot/shot00.png");
    weaponShotGraphs[0][1] = LoadGraph("dat/img/shot/shot01.bmp");
    weaponShotGraphs[0][2] = LoadGraph("dat/img/shot/shot02.png");
    weaponShotGraphs[1][0] = LoadGraph("dat/img/shot/shot10.png");
    weaponShotGraphs[1][1] = LoadGraph("dat/img/shot/shot11.png");
    weaponShotGraphs[1][2] = LoadGraph("dat/img/shot/shot12.png");
    weaponShotGraphs[2][1] = LoadGraph("dat/img/shot/shot22_1.png");
    weaponShotGraphs[2][2] = LoadGraph("dat/img/shot/shot22_0.png");
    optionGraphs[0][0] = LoadGraph("dat/img/shot/option00.png");
    optionGraphs[0][1] = LoadGraph("dat/img/shot/option01.png");
    optionGraphs[0][2] = LoadGraph("dat/img/shot/option02.png");
    optionGraphs[1][0] = LoadGraph("dat/img/shot/option10.png");
    optionGraphs[1][1] = LoadGraph("dat/img/shot/option11.png");
    optionGraphs[1][2] = LoadGraph("dat/img/shot/option12.png");
    optionGraphs[2][2] = LoadGraph("dat/img/shot/option22.png");
    bombGraphs[0][0] = LoadGraph("dat/img/shot/bomb00.png");
    bombGraphs[0][1] = LoadGraph("dat/img/shot/bomb01.png");
    bombGraphs[0][2] = LoadGraph("dat/img/shot/bomb02.png");
    bombGraphs[1][0] = LoadGraph("dat/img/shot/bomb10.png");
    bombGraphs[1][1] = LoadGraph("dat/img/shot/bomb11.png");
    bombGraphs[1][2] = LoadGraph("dat/img/shot/bomb12.png");
    bombGraphs[2][0] = LoadGraph("dat/img/shot/bomb20.png");
    bombGraphs[2][2] = LoadGraph("dat/img/shot/bomb22.png");
    for (i = 0; i <= 5; i++)
    {
        for (j = 0; j <= 3; j++)
        {
            sprintf(filename, "dat/img/enemy/q%d%d.png", i, j);
            fairyGraphs[i][j] = LoadGraph(filename);
        }
    }
    LoadDivGraph("dat/img/enemy/b0.png", 16, 4, 4, 83, 119, bossGraphs[0]);
    LoadDivGraph("dat/img/enemy/b1.png", 16, 4, 4, 91, 110, bossGraphs[1]);
    LoadDivGraph("dat/img/enemy/b2.png", 4, 4, 1, 67, 100, bossGraphs[2]);
    LoadDivGraph("dat/img/enemy/b3.png", 16, 4, 4, 86, 100, bossGraphs[3]);
    LoadDivGraph("dat/img/enemy/b4.png", 16, 4, 4, 84, 107, bossGraphs[4]);
    LoadDivGraph("dat/img/enemy/b5.png", 16, 4, 4, 93, 111, bossGraphs[5]);
    LoadDivGraph("dat/img/enemy/b6.png", 16, 4, 4, 114, 125, bossGraphs[6]);
    LoadDivGraph("dat/img/enemy/b7.png", 16, 4, 4, 126, 96, bossGraphs[7]);
    LoadDivGraph("dat/img/enemy/b10.png", PLAYER_COUNT*ILLUSION_FRAMES, ILLUSION_FRAMES, PLAYER_COUNT,
                       63, 115, bossGraphs[ILLUSION_GRAPH]);
    for (i = 0; i <= 7; i++)
    {
        switch (i)
        {
        case 0: n = 2; break;
        case 1: n = 3; break;
        case 2: n = 0; break;
        case 3: n = 3; break;
        case 4: n = 4; break;
        case 5: n = 4; break;
        case 6: n = 3; break;
        case 7: n = 4; break;
        }
        for (j = 0; j <= n; j++)
        {
            sprintf(filename, "dat/img/enemy/boss%d%d.png", i, j);
            bossPortraitGraphs[i][j] = LoadGraph(filename);
        }
    }
    bossColorGraphs[0] = LoadGraph("dat/img/enemy/red.png");
    bossColorGraphs[1] = LoadGraph("dat/img/enemy/blue.png");
    for (i = 0; i <= STAGE_EXTRA; i++)
    {
        sprintf(filename, "dat/img/enemy/name%d.png", i);
        stageNameGraphs[i] = LoadGraph(filename);
    }
    for (i = 0; i <= 2; i++)
    {
        for (j = 0; j <= 7; j++)
        {
            sprintf(filename, "dat/img/char/player%d%d.png", i, j);
            portraitGraphs[i][j] = LoadGraph(filename);
        }
    }
    itemGraphs[ITEM_POWER] = LoadGraph("dat/img/item/item00.png");
    itemGraphs[ITEM_LARGE_POWER] = LoadGraph("dat/img/item/item01.png");
    itemGraphs[ITEM_FULL_POWER] = LoadGraph("dat/img/item/item02.png");
    itemGraphs[ITEM_POINT] = LoadGraph("dat/img/item/item10.png");
    itemGraphs[ITEM_HYDROGEN] = LoadGraph("dat/img/item/item20.png");
    itemGraphs[ITEM_LARGE_HYDROGEN] = LoadGraph("dat/img/item/item21.png");
    itemGraphs[ITEM_OXYGEN] = LoadGraph("dat/img/item/item30.png");
    itemGraphs[ITEM_LARGE_OXYGEN] = LoadGraph("dat/img/item/item31.png");
    endingGraphs[0][0] = LoadGraph("dat/img/ending/reimu good 1.png");
    endingGraphs[0][1] = LoadGraph("dat/img/ending/reimu good 2.png");
    endingGraphs[0][2] = LoadGraph("dat/img/ending/reimu good 3.png");
    endingGraphs[0][3] = LoadGraph("dat/img/ending/reimu bad 1.png");
    endingGraphs[0][4] = LoadGraph("dat/img/ending/reimu bad 2.png");
    endingGraphs[1][0] = LoadGraph("dat/img/ending/marisa good 1.png");
    endingGraphs[1][1] = LoadGraph("dat/img/ending/marisa good 2.png");
    endingGraphs[1][2] = LoadGraph("dat/img/ending/marisa good 3.png");
    endingGraphs[1][3] = LoadGraph("dat/img/ending/marisa bad 1.png");
    endingGraphs[1][4] = LoadGraph("dat/img/ending/marisa bad 2.png");
    endingGraphs[2][0] = LoadGraph("dat/img/ending/sanae good 1.png");
    endingGraphs[2][1] = LoadGraph("dat/img/ending/sanae good 2.png");
    endingGraphs[2][2] = LoadGraph("dat/img/ending/sanae good 3.png");
    endingGraphs[2][3] = LoadGraph("dat/img/ending/sanae bad 1.png");
    endingGraphs[2][4] = LoadGraph("dat/img/ending/sanae bad 2.png");
    titleLetterGraphs[0] = LoadGraph("dat/img/menu/title00.png");
    titleLetterGraphs[1] = LoadGraph("dat/img/menu/title01.png");
    titleLetterGraphs[2] = LoadGraph("dat/img/menu/title02.png");
    titleLetterGraphs[3] = LoadGraph("dat/img/menu/title03.png");
    titleLetterGraphs[4] = LoadGraph("dat/img/menu/title04.png");
    rankGraphs[RANK_EASY] = LoadGraph("dat/img/menu/level0.png");
    rankGraphs[RANK_NORMAL] = LoadGraph("dat/img/menu/level1.png");
    rankGraphs[RANK_HARD] = LoadGraph("dat/img/menu/level2.png");
    rankGraphs[RANK_LUNATIC] = LoadGraph("dat/img/menu/level3.png");
    rankGraphs[RANK_EXTRA] = LoadGraph("dat/img/menu/level4.png");
    rankGraphs[RANK_OMNIVERSE] = LoadGraph("dat/img/menu/level5.png");
    if (loadSound)
    {
        soundEffects[0] = LoadSoundMem("dat/se/ok.wav");
        soundEffects[1] = LoadSoundMem("dat/se/back.wav");
        soundEffects[2] = LoadSoundMem("dat/se/select.wav");
        soundEffects[11] = LoadSoundMem("dat/se/pDeath.wav");
        soundEffects[14] = LoadSoundMem("dat/se/graze.wav");
        soundEffects[15] = LoadSoundMem("dat/se/powerUp.wav");
        soundEffects[16] = LoadSoundMem("dat/se/oUp.wav");
        soundEffects[17] = LoadSoundMem("dat/se/hUp.wav");
        soundEffects[18] = LoadSoundMem("dat/se/awa00.wav");
        soundEffects[21] = LoadSoundMem("dat/se/qDeath.wav");
        soundEffects[22] = LoadSoundMem("dat/se/qHit.wav");
        soundEffects[23] = LoadSoundMem("dat/se/tame.wav");
        soundEffects[30] = LoadSoundMem("dat/se/bDeath.wav");
        soundEffects[43] = LoadSoundMem("dat/se/qShot02.wav");
        soundEffects[44] = LoadSoundMem("dat/se/maborosiKirikae.wav");
    }
    fonts[FONT_TITLE_MENU] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 26, 3, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_TITLE] = CreateFontToHandle("HGPs‘‘Ì", 40, 6, DX_FONTTYPE_ANTIALIASING);
    fonts[FONT_HINT] = CreateFontToHandle("HG‹³‰È‘‘Ì", 22, 6, DX_FONTTYPE_ANTIALIASING);
    fonts[FONT_NAME] = CreateFontToHandle("‚l‚r –¾’©", 36, 5, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_DESCRIPTION] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 5, DX_FONTTYPE_NORMAL);
    fonts[FONT_STAGE] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 28, 5, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_SCORE] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 21, 8, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_DECIMAL] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 17, 6, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_DIFFICULTY] = CreateFontToHandle("HGPs‘‘Ì", 21, 14, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_TIMER_INTEGER] = CreateFontToHandle("GungsuhChe", 18, 7, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_TIMER_FRACTION] = CreateFontToHandle("GungsuhChe", 14, 3, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_BOMB_NAME] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 0, DX_FONTTYPE_ANTIALIASING);
    fonts[FONT_HISTORY] = CreateFontToHandle("Courier New", 10, 1, DX_FONTTYPE_NORMAL);
    fonts[FONT_DIALOGUE] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 5, DX_FONTTYPE_ANTIALIASING);
    fonts[FONT_STORY] = CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 0, DX_FONTTYPE_ANTIALIASING);
    fonts[FONT_PAUSE] = CreateFontToHandle("HG‹³‰È‘‘Ì", 24, 8, DX_FONTTYPE_ANTIALIASING_EDGE);
    fonts[FONT_SIMSUN] = CreateFontToHandle("SimSun", 17, 5, DX_FONTTYPE_EDGE);
}
