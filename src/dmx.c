/* Copyright 2026       by Steve Clark

    This software is provided 'as-is', without any express or implied
    warranty.  In no event will the authors be held liable for any damages
    arising from the use of this software.

    Permission is granted to anyone to use this software for any purpose,
    including commercial applications, and to alter it and redistribute it
    freely, subject to the following restrictions:

    1. The origin of this software must not be misrepresented; you must not
       claim that you wrote the original software. If you use this software
       in a product, an acknowledgment in the product documentation would be
       appreciated but is not required.
    2. Altered source versions must be plainly marked as such, and must not be
       misrepresented as being the original software.
    3. This notice may not be removed or altered from any source distribution.
                                                                              */

#include "doomdef.h"

int         ticcount = 0;

static int  musicInit = -1;

int TSM_Install(int frequency)
{
    return 0;
}

int TSM_NewService(int (*proc)(void), int frequency, int priority, int pause)
{
    return 0;
}

void TSM_DelService(int serviceid)
{
}

void TSM_Remove()
{
}

int I_TimerISR()
{
    ticcount++;

    return 0;
}

int ENS_Detect()
{
    return 1;
}

int CODEC_Detect(int *baseaddr, int *dma)
{
    return 1;
}

int GF1_Detect()
{
    return 1;
}

void GF1_SetMap(char *gf1ini_map, int map_size)
{
}

int SB_Detect(int *baseaddr, int *irq, int *dma, int version)
{
    return 0;
}

void SB_SetCard(int baseaddr, int irq, int dma)
{
}

int AL_Detect(void *waitstates, int *type)
{
    return 0; // 0 = success
}

void AL_SetCard(int waitstates, void *bankdata)
{
}

int MPU_Detect(int *port, int *type)
{
    return 1;
}

void MPU_SetCard(int port)
{
}

void WAV_PlayMode(int channels, short samplerate)
{
}

void INT_OutputSounds(short output[2])
{
}

int DMX_Init(int ticrate, int max_songs, long music_device, long sfx_device)
{
    return music_device | sfx_device;
}

void DMX_DeInit()
{
}

void SFX_SetOrigin(long handle, int pitch, int x, int volume)
{
}

// newer versions of DMX swapped the separation and pitch parameters but DOOM devs didn't
//long SFX_PlayPatch(void *data, int pitch, int x, int volume, int flags, int priority)
long SFX_PlayPatch(void *data, int x, int pitch, int volume, int flags, int priority)
{
    return 0;
}

void SFX_StopPatch(long handle)
{
}

int SFX_Playing(long handle)
{
    return 0;
}

int MUS_ChainSong(int handle, int to)
{
    return musicInit;
}

int MUS_PlaySong(int handle, int volume)
{
    return musicInit;
}

int MUS_StopSong(int handle)
{
    return musicInit;
}

int MUS_PauseSong(int handle)
{
    return musicInit;
}

int MUS_ResumeSong(int handle)
{
    return musicInit;
}

void MUS_SetMasterVolume(int volumelevel) // 0 - 127
{
}

int MUS_RegisterSong(byte *songdata)
{
    return -1;
}

int MUS_UnregisterSong(int handle)
{
    return 0;
}

int MUS_QrySongPlaying(int handle)
{
    return 0;
}
