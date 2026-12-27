#include "../include/GV.h"

void clearSoundRequests()
{
    memset(soundRequests, 0, sizeof(soundRequests));
}

void playRequestedEffects()
{
    for (int i = 0; i < SE_MAX; i++)
    {
        if (soundRequests[i] == 1)
        {
            if (CheckSoundMem(soundEffects[i]))
                StopSoundMem(soundEffects[i]);
            PlaySoundMem(soundEffects[i], DX_PLAYTYPE_BACK);
        }
    }
}

void stopMusic()
{
    StopSoundMem(musicHandle);
}

void playMusic(int index, int fromStart)
{
    char filename[32];
    SetCreateSoundDataType(DX_SOUNDDATATYPE_MEMPRESS);
    StopSoundMem(musicHandle);
    if (index != currentMusic)
    {
        if (fromStart)
        {
            DeleteSoundMem(musicHandle);
            if (func_state == SCENE_GAME && pauseState == PAUSE_NONE)
            {
                musicBanner.frames = 420;
                musicBanner.x = 800.0;
                sprintf(musicBanner.title, "BGM %s", musicTitle(index));
            }
        }
        if (index == BGM_TITLE)
            musicHandle = LoadSoundMem("bgm/bgm00.mp3");
        else
        {
            sprintf(filename, "bgm/bgm%d%d.mp3", (int)floor((index + 1) / 2.0), 1 - index % 2);
            musicHandle = LoadSoundMem(filename);
        }
        setMusicVolume(saveData.musicVolume);
    }
    PlaySoundMem(musicHandle, DX_PLAYTYPE_LOOP, fromStart);
    currentMusic = index;
}
