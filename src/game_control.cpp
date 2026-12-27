#include "../include/GV.h"

int pauseGate()
{
    switch(pauseState)
    {
    case PAUSE_NONE:
        if(CheckStatePadOrKey(configpad.pause)==1)
        {
            pauseState = PAUSE_MENU;
            menuValues[MENU_STATE]=0;
            menuValues[MENU_PAUSE_SELECTION]=0;
            pauseSceneMovies();
            stopMusic();
            drawScene();
            return 1;
        }
        return 0;
    case PAUSE_MENU:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=2;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==2)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if((CheckStatePadOrKey(configpad.shot)==1 && menuValues[MENU_PAUSE_SELECTION]==0) ||
                CheckStatePadOrKey(configpad.bomb)==1 || CheckStatePadOrKey(configpad.pause)==1)
            {
                startSceneMovies(0);
                playMusic(currentMusic,FALSE);
                pauseState = PAUSE_NONE;
            }
            else if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=1;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==2)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 1:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                func_state=SCENE_TITLE;
                returnToTitle();
                initializeTitle();
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                resetStage(0);
            }
            break;
        }
        drawScene();
        DrawStringToHandle(50,260,"àÍéûí‚é~",GetColor(255,255,255),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,300,"àÍéûí‚é~ÇâèúÇ∑ÇÈ",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,340,"É^ÉCÉgÉãÇ÷ñﬂÇÈ",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,380,"ç≈èâÇ©ÇÁÇ‚ÇËíºÇ∑",menuValues[MENU_PAUSE_SELECTION]==2?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        return 1;
    case PAUSE_GAME_OVER:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            pauseSceneMovies();
            drawScene();
            SetDrawBlendMode(3,menuValues[MENU_TIME]*2);
            DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
            SetDrawBlendMode(0,255);
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==90)
            {
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
                saveData.score[difficulty][playerCharacter][playerShot]=player.score;
                saveSettingsAndScores();
            }
            return 1;
        case 1:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=2;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==2)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)
                {
                    resetStage(1);
                    player.continueCount++;
                    player.power=sceneMode==0?200:POWER_MAX;
                    if(sceneMode==STAGE_EXTRA)
                    {
                        player.lives=2;
                        player.bombs=2;
                    }
                    else
                    {
                        player.lives=4;
                        player.bombs=4;
                    }
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==2)
                {
                    menuValues[MENU_STATE]=3;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                func_state=SCENE_TITLE;
                returnToTitle();
                initializeTitle();
            }
            break;
        case 3:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                resetStage(0);
            }
            break;
        }
        drawScene();
        SetDrawBlendMode(3,180);
        DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
        SetDrawBlendMode(0,255);
        DrawStringToHandle(50,260,"ñûêgën·w",GetColor(255,255,255),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,300,"ë±ÇØÇƒçƒíßêÌÇ∑ÇÈ",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,340,"É^ÉCÉgÉãÇ÷ñﬂÇÈ",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,380,"ç≈èâÇ©ÇÁÇ‚ÇËíºÇ∑",menuValues[MENU_PAUSE_SELECTION]==2?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        return 1;
    case PAUSE_PRACTICE_OVER:
    case PAUSE_PRACTICE_CLEAR:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            pauseSceneMovies();
            drawScene();
            SetDrawBlendMode(3,menuValues[MENU_TIME]*2);
            DrawBox(0,0,640,480,pauseState == PAUSE_PRACTICE_OVER?GetColor(0,255,255):GetColor(255,0,255),TRUE);
            SetDrawBlendMode(0,255);
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==90)
            {
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
            }
            return 1;
        case 1:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=1;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==1)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=3;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                func_state=SCENE_TITLE;
                returnToTitle();
                initializeTitle();
            }
            break;
        case 3:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                resetStage(0);
            }
            break;
        }
        drawScene();
        SetDrawBlendMode(3,180);
        DrawBox(0,0,640,480,pauseState == PAUSE_PRACTICE_OVER?GetColor(0,255,255):GetColor(255,0,255),TRUE);
        SetDrawBlendMode(0,255);
        if(pauseState == PAUSE_PRACTICE_OVER)
            DrawStringToHandle(50,260,"ñûêgën·w",GetColor(255,255,255),fonts[FONT_PAUSE],0,FALSE);
        else
            DrawStringToHandle(50,260,"ó˚èKèIóπ",GetColor(255,255,255),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,300,"É^ÉCÉgÉãÇ÷ñﬂÇÈ",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,340,"ç≈èâÇ©ÇÁÇ‚ÇËíºÇ∑",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        return 1;
    case PAUSE_OMNIVERSE_OVER:
    case PAUSE_OMNIVERSE_CLEAR:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            pauseSceneMovies();
            drawScene();
            SetDrawBlendMode(3,menuValues[MENU_TIME]*2);
            DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
            SetDrawBlendMode(0,255);
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==90)
            {
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
            }
            return 1;
        case 1:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=1;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==1)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=3;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                resetStage(0);
                player.continueCount++;
            }
            break;
        case 3:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.phase==BOSS_PHASE_SPELL)
                {
                    if(difficulty==RANK_OMNIVERSE)saveData.omniverseSpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-FIRST_OMNIVERSE_SPELL][SPELL_ATTEMPTS]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][SPELL_ATTEMPTS]++;
                }
                func_state=SCENE_TITLE;
                returnToTitle();
                initializeTitle();
            }
            break;
        }
        drawScene();
        SetDrawBlendMode(3,180);
        DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
        SetDrawBlendMode(0,255);
        if(pauseState == PAUSE_PRACTICE_OVER)
            DrawStringToHandle(50,260,"ñûêgën·w",GetColor(255,255,255),fonts[FONT_PAUSE],0,FALSE);
        else
            DrawStringToHandle(50,260,"èIóπ",GetColor(255,255,255),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,300,"çƒíßêÌÇ∑ÇÈ",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        DrawStringToHandle(100,340,"É^ÉCÉgÉãÇ÷ñﬂÇÈ",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),fonts[FONT_PAUSE],0,FALSE);
        return 1;
    }
    return 0;
}

double selectDifficulty(double easy, double normal, double hard, double lunatic, double extra, double omniverse)
{
    switch (difficulty) {
    case RANK_EASY: return easy;
    case RANK_NORMAL: return normal;
    case RANK_HARD: return hard;
    case RANK_LUNATIC: return lunatic;
    case RANK_EXTRA: return extra;
    case RANK_OMNIVERSE: return omniverse;
    default: return lunatic;
    }
}

int selectDifficulty(int easy, int normal, int hard, int lunatic, int extra, int omniverse)
{
    switch (difficulty) {
    case RANK_EASY: return easy;
    case RANK_NORMAL: return normal;
    case RANK_HARD: return hard;
    case RANK_LUNATIC: return lunatic;
    case RANK_EXTRA: return extra;
    case RANK_OMNIVERSE: return omniverse;
    default: return lunatic;
    }
}

double selectCharacter(double a, double b, double c)
{
    switch (playerCharacter) {
    case 0: return a;
    case 1: return b;
    case 2: return c;
    default: return a;
    }
}

int selectCharacter(int a, int b, int c)
{
    switch (playerCharacter) {
    case 0: return a;
    case 1: return b;
    case 2: return c;
    default: return a;
    }
}
