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

#ifndef __DMX__
#define __DMX__

#define AHW_PC_SPEAKER      1
#define AHW_ADLIB           2
#define AHW_AWE32           4
#define AHW_SOUND_BLASTER   8
#define AHW_MPU_401         16
#define AHW_ULTRA_SOUND     32
#define AHW_MEDIA_VISION    64
#define AHW_ENSONIQ         256
#define AHW_CODEC           512

int TSM_Install(int);
int TSM_NewService(int (*)(void), int, int, int);
void TSM_DelService(int);
void TSM_Remove(void);

int ENS_Detect(void);
int CODEC_Detect(int *, int *);
int GF1_Detect(void);
void GF1_SetMap(char *, int);
int SB_Detect(int *, int *, int *, int);
void SB_SetCard(int, int, int);
int AL_Detect(void *, int *);
void AL_SetCard(int, void *);
int MPU_Detect(int *, int *);
void MPU_SetCard(int);

void WAV_PlayMode(int, short);

int DMX_Init(int, int, long, long);
void DMX_DeInit(void);

long SFX_PlayPatch(void *, int, int, int, int, int);
void SFX_StopPatch(long);
int SFX_Playing(long);
void SFX_SetOrigin(long, int, int, int);

int MUS_ChainSong(int, int);
int MUS_PlaySong(int, int);
int MUS_StopSong(int);
int MUS_PauseSong(int);
int MUS_ResumeSong(int);
void MUS_SetMasterVolume(int);
int MUS_RegisterSong(byte *);
int MUS_UnregisterSong(int);
int MUS_QrySongPlaying(int);

#endif
