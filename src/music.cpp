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
            if (DxLib::CheckSoundMem(soundEffects[i]))
                DxLib::StopSoundMem(soundEffects[i]);
            DxLib::PlaySoundMem(soundEffects[i], DX_PLAYTYPE_BACK);
        }
    }
}

void stopMusic()
{
    DxLib::StopSoundMem(musicHandle);
}

void playMusic(int index, int fromStart)
{
    char filename[32];
    DxLib::SetCreateSoundDataType(DX_SOUNDDATATYPE_MEMPRESS);
    DxLib::StopSoundMem(musicHandle);
    if (index != currentMusic)
    {
        if (fromStart)
        {
            DxLib::DeleteSoundMem(musicHandle);
            if (func_state == SCENE_GAME && pauseState == PAUSE_NONE)
            {
                musicBanner.frames = 420;
                musicBanner.x = 800.0;
                sprintf(musicBanner.title, "BGM %s", musicTitle(index));
            }
        }
        if (index == BGM_TITLE)
            musicHandle = DxLib::LoadSoundMem("bgm/bgm00.mp3");
        else
        {
            sprintf(filename, "bgm/bgm%d%d.mp3", (int)floor((index + 1) / 2.0), 1 - index % 2);
            musicHandle = DxLib::LoadSoundMem(filename);
        }
        setMusicVolume(saveData.musicVolume);
    }
    DxLib::PlaySoundMem(musicHandle, DX_PLAYTYPE_LOOP, fromStart);
    currentMusic = index;
}
