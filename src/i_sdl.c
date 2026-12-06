#include <SDL2/SDL.h>

#include "doomdef.h"

static SDL_Window       *sdlWindow;
static SDL_Surface      *sdlSurface, *sdlSurface8;

byte                    *destscreen;

void I_Error(char *error, ...)
{
}

void I_StartFrame()
{
}

void I_StartTic()
{
}

void I_ReadScreen(byte *dest)
{
    memcpy(dest, screens[0], SCREENWIDTH * SCREENHEIGHT);
}

void I_UpdateNoBlit()
{
}

void I_FinishUpdate()
{
    I_ReadScreen(destscreen);

    SDL_BlitSurface(sdlSurface8, NULL, sdlSurface, NULL);
    SDL_SoftStretch(sdlSurface, NULL, SDL_GetWindowSurface(sdlWindow), NULL);
    SDL_UpdateWindowSurface(sdlWindow);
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

void I_ShutdownGraphics()
{
    SDL_FreeSurface(sdlSurface8);
    SDL_FreeSurface(sdlSurface);
    SDL_DestroyWindow(sdlWindow);

    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

void I_InitGraphics()
{
    SDL_InitSubSystem(SDL_INIT_VIDEO);

    sdlWindow = SDL_CreateWindow("Omega", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP);
    sdlSurface = SDL_CreateRGBSurface(0, SCREENWIDTH, SCREENHEIGHT, 32, 0, 0, 0, 0);
    sdlSurface8 = SDL_CreateRGBSurface(0, SCREENWIDTH, SCREENHEIGHT, 8, 0, 0, 0, 0);
    destscreen = (byte *)sdlSurface8->pixels;
}
