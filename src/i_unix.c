// I_unix.c, Doom for UNIX

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#ifndef LINUX
#include <sys/filio.h>
#endif
#include <netinet/in.h>
#include <errno.h>
#include <unistd.h>

#include <SDL2/SDL.h>

#include "doomdef.h"

#include "i_midi.h"

int isCyberPresent;

void NetSend (void);
boolean NetListen (void);

typedef union { short a; unsigned char b[sizeof(short)]; } s_endian;
typedef union { long a; unsigned char b[sizeof(long)]; } l_endian;

static s_endian endianness = { 1 };

int mb_used = 6;

void I_ReadCyberCmd(ticcmd_t *cmd)
{
}
void I_Tactile(int on, int off, int total)
{
}
ticcmd_t emptycmd;
ticcmd_t *I_BaseTiccmd(void)
{
    return &emptycmd;
}

short ShortSwap (short dat)
{

//  if (endianness.b[0])
//    return dat; // do not flip little-endian
//  else
    return ((dat&0xff)<<8) | ((dat>>8)&0xff);

}

long LongSwap (long dat)
{

//  if (endianness.b[0])
//    return dat; // do not flip little-endian
//  else // otherwise flip it
//    return    ((l_endian) dat).b[0]
//          + (((l_endian) dat).b[1] << 8)
//          + (((l_endian) dat).b[2] << 16)
//          + (((l_endian) dat).b[3] << 24);
    return  (((unsigned)dat)>>24) |
            ((dat>>8)&0xff00) |
            ((dat<<8)&0xff0000) |
            (dat<<24);

}

#if !defined(USEASM) && (!defined(__WATCOMC__) || !defined(__i386) || defined(NORMALUNIX))

fixed_t  FixedMul (fixed_t a, fixed_t b)
{
  return ((long long) a * (long long) b) >> FRACBITS;
}

fixed_t FixedDiv2 (fixed_t a, fixed_t b)
{
#if 0
    long long c;
    c = ((long long)a<<16) / ((long long)b);
    return (fixed_t) c;
#endif

    double c;

    c = ((double)a) / ((double)b) * FRACUNIT;

    if (c >= 2147483648.0 || c < -2147483648.0)
        I_Error("FixedDiv: divide by zero");
    return (fixed_t) c;

}

#endif

int  I_GetHeapSize (void)
{
  return mb_used*1024*1024;
}

byte *I_ZoneBase (int *size)
{
    *size = mb_used*1024*1024;
    return (byte *) malloc (*size);
}

/*
=================
=
= I_GetTime
=
= returns time in 1/70th second tics
=================
*/

int  I_GetTime (void)
{
  struct timeval tp;
  struct timezone tzp;
  int       newtics;
  static int basetime=0;

  gettimeofday(&tp, &tzp);
  if (!basetime)
    basetime = tp.tv_sec;
  newtics = (tp.tv_sec-basetime)*TICRATE + tp.tv_usec*TICRATE/1000000;
  return newtics;
}

/*
 *      MUSIC & SFX API
 */

static SDL_AudioDeviceID    sdlAudio;

typedef struct
{
    short       type;
    short       rate;
    int         length;
    byte        data;
}
type3_t;

typedef struct
{
    byte    *sample;
    int     length;
    int     left, right;
}
channel_t;

static channel_t    sndChannel[8]; // the set of channels available

static int      volumeLUT[16] =
{
    0, 1, 3, 6, 10, 15, 21, 28, 36, 46, 57, 69, 82, 96, 111, 127
};

void I_SetMusicVolume(int volume)
{
    Midiplay_SetVolume(volumeLUT[volume]);
}

void I_SetSfxVolume(int volume) { }

// GENERAL SFX API

static void OutputSound(void *unused, Uint8 *stream, int length)
{
    (void)unused;

    short       *output = (short *)stream;

    channel_t   *channel;
    int         sample;
    int         buffer[2], *dl = &buffer[0], *dr = &buffer[1];
    int         i;

    length /= sizeof(short) * 2;

    while (length--)
    {
        *dl = *dr = 0;
        Midiplay_Output(buffer);

        channel = &sndChannel[0];
        for (i = 0; i < 8; i++, channel++)
        {
            if (channel->length > 0)
            {
                sample = *channel->sample - 128;
                channel->sample++;
                channel->length--;

                *dl += channel->left * sample;
                *dr += channel->right * sample;
            }
        }

        if (*dl > 0x7fff)
        {
            *dl = 0x7fff;
        }
        else if (*dl < -0x8000)
        {
            *dl = -0x8000;
        }

        if (*dr > 0x7fff)
        {
            *dr = 0x7fff;
        }
        else if (*dr < -0x8000)
        {
            *dr = -0x8000;
        }

        *output++ = *dl;
        *output++ = *dr;
    }
}

void I_SetChannels(int channels) { }
int I_GetSfxLumpNum(sfxinfo_t *sfx)
{
  char namebuf[9];
  sprintf(namebuf, "ds%s", sfx->name);
  return W_GetNumForName(namebuf);
}

void I_UpdateSoundParams(int handle, int vol, int sep, int pitch)
{
    (void)pitch;

    channel_t   *channel = &sndChannel[handle];

    channel->left = vol * (255 - sep) >> 8;
    channel->right = vol * sep >> 8;
}

int I_StartSound(int handle, void *data, int vol, int sep, int pitch, int priority)
{
    (void)priority;

    channel_t   *channel = &sndChannel[handle];
    type3_t     *type3 = (type3_t *)data;

    channel->sample = &type3->data;
    channel->length = type3->length;
    I_UpdateSoundParams(handle, vol, sep, pitch);

    return handle;
}

void I_StopSound (int handle)
{
    sndChannel[handle].length = 0;
}

int I_SoundIsPlaying(int handle)
{
    return sndChannel[handle].length > 0;
}

// MUSIC API

void I_StopSong(int handle)
{
    (void)handle;

    Midiplay_Play(0);
}

void I_PauseSong(int handle)
{
    (void)handle;

    Midiplay_Play(0);
}

void I_ResumeSong(int handle)
{
    (void)handle;

    Midiplay_Play(1);
}

void I_PlaySong(int handle, int looping)
{
    Midiplay_Loop(looping);
    Midiplay_Play(1);
}
void I_UnRegisterSong(int handle) {}

int I_RegisterSong(void *data, int size)
{
    Midiplay_Load(data, size);
}

int I_QrySongPlaying(int handle)
{
    (void)handle;

    return Midiplay_IsPlaying();
}

void I_ShutdownSound(void)
{
    SDL_CloseAudioDevice(sdlAudio);
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

void I_StartupSound()
{
    SDL_AudioSpec   want;

    SDL_InitSubSystem(SDL_INIT_AUDIO);

    want.freq = 11025;
    want.channels = 2;
    want.format = AUDIO_S16SYS;
    want.samples = 128;
    want.callback = OutputSound;
    sdlAudio = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);

    Midiplay_Init(11025, W_CacheLumpName("GENMIDI", PU_STATIC));

    SDL_PauseAudioDevice(sdlAudio, SDL_FALSE);
}

/*
 *      GFX & INPUT API
 */

static SDL_Window       *sdlWindow;
static SDL_Renderer     *sdlRenderer;
static SDL_Texture      *sdlTexture;
static SDL_Surface      *sdlSurface, *sdlSurface8;

byte                    *destscreen;

static void PostKey(evtype_t type, int sym)
{
    event_t     event;

    switch (sym)
    {
      case SDLK_LEFT:
        event.data1 = KEY_LEFTARROW;
        break;

      case SDLK_RIGHT:
        event.data1 = KEY_RIGHTARROW;
        break;

      case SDLK_UP:
        event.data1 = KEY_UPARROW;
        break;

      case SDLK_DOWN:
        event.data1 = KEY_DOWNARROW;
        break;

      case SDLK_ESCAPE:
        event.data1 = KEY_ESCAPE;
        break;

      case SDLK_RETURN:
        event.data1 = KEY_ENTER;
        break;

      case SDLK_TAB:
        event.data1 = KEY_TAB;
        break;

      case SDLK_F1:
        event.data1 = KEY_F1;
        break;

      case SDLK_F2:
        event.data1 = KEY_F2;
        break;

      case SDLK_F3:
        event.data1 = KEY_F3;
        break;

      case SDLK_F4:
        event.data1 = KEY_F4;
        break;

      case SDLK_F5:
        event.data1 = KEY_F5;
        break;

      case SDLK_F6:
        event.data1 = KEY_F6;
        break;

      case SDLK_F7:
        event.data1 = KEY_F7;
        break;

      case SDLK_F8:
        event.data1 = KEY_F8;
        break;

      case SDLK_F9:
        event.data1 = KEY_F9;
        break;

      case SDLK_F10:
        event.data1 = KEY_F10;
        break;

      case SDLK_F11:
        event.data1 = KEY_F11;
        break;

      case SDLK_F12:
        event.data1 = KEY_F12;
        break;

      case SDLK_BACKSPACE:
        event.data1 = KEY_BACKSPACE;
        break;

      case SDLK_PAUSE:
        event.data1 = KEY_PAUSE;
        break;

      case SDLK_KP_EQUALS:
      case SDLK_EQUALS:
        event.data1 = KEY_EQUALS;
        break;

      case SDLK_KP_MINUS:
      case SDLK_MINUS:
        event.data1 = KEY_MINUS;
        break;

      case SDLK_LSHIFT:
      case SDLK_RSHIFT:
        event.data1 = KEY_RSHIFT;
        break;

      case SDLK_LCTRL:
      case SDLK_RCTRL:
        event.data1 = KEY_RCTRL;
        break;

      case SDLK_LALT:
      case SDLK_RALT:
        event.data1 = KEY_RALT;
        break;

      default:
        event.data1 = sym;
        break;
    }

    event.type = type;
    D_PostEvent(&event);
}

void I_StartTic()
{
    SDL_Event       event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
          case SDL_KEYDOWN:
            PostKey(ev_keydown, event.key.keysym.sym);
            break;

          case SDL_KEYUP:
            PostKey(ev_keyup, event.key.keysym.sym);
            break;

          default:
            break;
        }
    }
}

void I_ReadScreen(byte *screen)
{
    memcpy(screen, screens[0], SCREENWIDTH * SCREENHEIGHT);
}

void I_SetPalette(byte *palette)
{
    int         i;
    SDL_Color   colors[256];

    for (i = 0; i < 256; i++)
    {
        colors[i].r = gammatable[usegamma][*palette++];
        colors[i].g = gammatable[usegamma][*palette++];
        colors[i].b = gammatable[usegamma][*palette++];
    }

    SDL_SetPaletteColors(sdlSurface8->format->palette, colors, 0, 256);
}

void I_StartFrame()
{
}

void I_UpdateNoBlit()
{
}

void I_FinishUpdate()
{
    I_ReadScreen(destscreen);

    SDL_LockTextureToSurface(sdlTexture, NULL, &sdlSurface);
    SDL_BlitSurface(sdlSurface8, NULL, sdlSurface, NULL);
    SDL_UnlockTexture(sdlTexture);

    SDL_RenderCopy(sdlRenderer, sdlTexture, NULL, NULL);
    SDL_RenderPresent(sdlRenderer);
}

void I_ShutdownGraphics()
{
    SDL_FreeSurface(sdlSurface8);
    SDL_DestroyTexture(sdlTexture);
    SDL_DestroyRenderer(sdlRenderer);
    SDL_DestroyWindow(sdlWindow);

    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

void I_InitGraphics()
{
    SDL_InitSubSystem(SDL_INIT_VIDEO);

    sdlWindow = SDL_CreateWindow("Omega", 0, 0, 0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP);
    sdlRenderer = SDL_CreateRenderer(sdlWindow, -1, 0);

    sdlTexture = SDL_CreateTexture(sdlRenderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, SCREENWIDTH, SCREENHEIGHT);

    sdlSurface8 = SDL_CreateRGBSurface(0, SCREENWIDTH, SCREENHEIGHT, 8, 0, 0, 0, 0);
    destscreen = (byte *)sdlSurface8->pixels;

    SDL_ShowCursor(SDL_DISABLE);
}

/*
====================
=
= I_Init
=
====================
*/

void I_Init (void)
{
    I_StartupSound();

//  I_InitGraphics();

}

/*
================
=
= I_Quit
=
================
*/

void I_ShutdownGraphics(void);

void I_Quit (void)
{
  D_QuitNetGame ();
  I_ShutdownSound();
  M_SaveDefaults ();
  I_ShutdownGraphics();
  exit(0);
}

void I_WaitVBL(int count)
{
#ifdef SGI
  sginap(1);
#else
    #ifdef SUN
      sleep(0);
    #else
      usleep (count * (1000000/70) );
    #endif
#endif
}

void I_BeginRead(void)
{
}

void I_EndRead(void)
{
}

byte *I_AllocLow(int length)
{
  byte    *mem;

  mem = (byte *)malloc (length);
  memset (mem,0,length);
  return mem;
}

/*
==============================================================================

                            NETWORKING

==============================================================================
*/

#include <netdb.h>
#include <sys/ioctl.h>

int DOOMPORT =  (IPPORT_USERRESERVED +0x1d );

int         sendsocket, insocket;

struct  sockaddr_in sendaddress[MAXNETNODES];

void    (*netget) (void);
void    (*netsend) (void);

/*
===============
=
= UDPsocket
=
===============
*/

int UDPsocket (void)
{
    int s;

// allocate a socket
    s = socket (PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s<0)
        I_Error ("can't create socket: %s",strerror(errno));

    return s;
}

/*
===============
=
= BindToLocalPort
=
===============
*/

void BindToLocalPort (int s, int port)
{
    int                 v;
    struct  sockaddr_in address;

    memset (&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = port;

    v = bind (s, (void *)&address, sizeof(address));
    if (v == -1)
        I_Error ("BindToPort: bind: %s", strerror(errno));
}

/*
==============
=
= PacketSend
=
==============
*/

void PacketSend (void)
{
    int         c;
    doomdata_t  sw;

// byte swap
    sw.checksum = htonl(netbuffer->checksum);
    sw.player = netbuffer->player;
    sw.retransmitfrom = netbuffer->retransmitfrom;
    sw.starttic = netbuffer->starttic;
    sw.numtics = netbuffer->numtics;
    for (c=0 ; c< netbuffer->numtics ; c++)
    {
        sw.cmds[c].forwardmove = netbuffer->cmds[c].forwardmove;
        sw.cmds[c].sidemove = netbuffer->cmds[c].sidemove;
        sw.cmds[c].angleturn = htons(netbuffer->cmds[c].angleturn);
        sw.cmds[c].consistancy = htons(netbuffer->cmds[c].consistancy);
        sw.cmds[c].chatchar = netbuffer->cmds[c].chatchar;
        sw.cmds[c].buttons = netbuffer->cmds[c].buttons;
    }

//printf ("sending %i\n",gametic);
    c = sendto (sendsocket , &sw, doomcom->datalength
    ,0,(void *)&sendaddress[doomcom->remotenode]
    ,sizeof(sendaddress[doomcom->remotenode]));

//  if (c == -1)
//      I_Error ("SendPacket error: %s",strerror(errno));
}

/*
==============
=
= PacketGet
=
==============
*/

void PacketGet (void)
{
    int         i,c;
    struct      sockaddr_in fromaddress;
    int         fromlen;
    doomdata_t  sw;

    fromlen = sizeof(fromaddress);
    c = recvfrom (insocket, &sw, sizeof(sw), 0
        , (struct sockaddr *)&fromaddress, &fromlen );
    if (c == -1 )
    {
        if (errno != EWOULDBLOCK)
            I_Error ("GetPacket: %s",strerror(errno));
        doomcom->remotenode = -1;       // no packet
        return;
    }

    {
        static int first=1;
        if (first)
        printf("len=%d:p=[0x%x 0x%x] \n", c, *(int*)&sw, *((int*)&sw+1));
        first = 0;
    }

// find remote node number
    for (i=0 ; i<doomcom->numnodes ; i++)
        if ( fromaddress.sin_addr.s_addr == sendaddress[i].sin_addr.s_addr )
            break;

    if (i == doomcom->numnodes)
    {   // packet isn't from one of the players (new game broadcast)
        doomcom->remotenode = -1;       // no packet
        return;
    }

    doomcom->remotenode = i;            // good packet from a game player
    doomcom->datalength = c;

// byte swap
    netbuffer->checksum = ntohl(sw.checksum);
    netbuffer->player = sw.player;
    netbuffer->retransmitfrom = sw.retransmitfrom;
    netbuffer->starttic = sw.starttic;
    netbuffer->numtics = sw.numtics;
    for (c=0 ; c< netbuffer->numtics ; c++)
    {
        netbuffer->cmds[c].forwardmove = sw.cmds[c].forwardmove;
        netbuffer->cmds[c].sidemove = sw.cmds[c].sidemove;
        netbuffer->cmds[c].angleturn = ntohs(sw.cmds[c].angleturn);
        netbuffer->cmds[c].consistancy = ntohs(sw.cmds[c].consistancy);
        netbuffer->cmds[c].chatchar = sw.cmds[c].chatchar;
        netbuffer->cmds[c].buttons = sw.cmds[c].buttons;
    }

}

int GetLocalAddress (void)
{
    char                hostname[1024];
    struct hostent      *hostentry; // host information entry
    int         v;

// get local address
    v = gethostname (hostname, sizeof(hostname));
    if (v == -1)
        I_Error ("GetLocalAddress : gethostname: errno %d",errno);

    hostentry = gethostbyname (hostname);
    if (!hostentry)
        I_Error ("GetLocalAddress : gethostbyname: couldn't get local host");

    return *(int *)hostentry->h_addr_list[0];
}

/*
====================
=
= I_InitNetwork
=
====================
*/

void I_InitNetwork (void)
{
    boolean     trueval = true;
    int         i,p;
    struct hostent      *hostentry; // host information entry

    doomcom = malloc (sizeof (*doomcom) );
    memset (doomcom, 0, sizeof(*doomcom) );

//
// set up for network
//
    i = M_CheckParm ("-dup");
    if (i && i< myargc-1)
    {
        doomcom->ticdup = myargv[i+1][0]-'0';
        if (doomcom->ticdup < 1)
            doomcom->ticdup = 1;
        if (doomcom->ticdup > 9)
            doomcom->ticdup = 9;
    }
    else
        doomcom-> ticdup = 1;

    if (M_CheckParm ("-extratic"))
        doomcom-> extratics = 1;
    else
        doomcom-> extratics = 0;

    p = M_CheckParm ("-port");
    if (p && p<myargc-1)
    {
        DOOMPORT = atoi (myargv[p+1]);
        printf ("using alternate port %i\n",DOOMPORT);
    }

//
// parse network game options -net <consoleplayer> <host> <host> ...
//
    i = M_CheckParm ("-net");
    if (!i)
    {
    //
    // single player game
    //
        netgame = false;
        doomcom->id = DOOMCOM_ID;
        doomcom->numplayers = doomcom->numnodes = 1;
        doomcom->deathmatch = false;
        doomcom->consoleplayer = 0;
        return;
    }

    netsend = PacketSend;
    netget = PacketGet;
    netgame = true;

//
// parse player number and host list
//
    doomcom->consoleplayer = myargv[i+1][0]-'1';

    doomcom->numnodes = 1;      // this node for sure

    i++;
    while (++i < myargc && myargv[i][0] != '-')
    {
        sendaddress[doomcom->numnodes].sin_family = AF_INET;
        sendaddress[doomcom->numnodes].sin_port = htons(DOOMPORT);
        if (myargv[i][0] == '.')
        {
            sendaddress[doomcom->numnodes].sin_addr.s_addr
                = inet_addr (myargv[i]+1);
        }
        else
        {
            hostentry = gethostbyname (myargv[i]);
            if (!hostentry)
                I_Error ("gethostbyname: couldn't find %s", myargv[i]);
            sendaddress[doomcom->numnodes].sin_addr.s_addr
                = *(int *)hostentry->h_addr_list[0];
        }
        doomcom->numnodes++;
    }

    doomcom->id = DOOMCOM_ID;
    doomcom->numplayers = doomcom->numnodes;

//
// build message to receive
//
    insocket = UDPsocket ();
    BindToLocalPort (insocket,htons(DOOMPORT));
    ioctl (insocket, FIONBIO, &trueval);

    sendsocket = UDPsocket ();
}

void I_NetCmd (void)
{
    if (doomcom->command == CMD_SEND)
    {
        netsend ();
    }
    else if (doomcom->command == CMD_GET)
    {
        netget ();
    }
    else
        I_Error ("Bad net cmd: %i\n",doomcom->command);
}
