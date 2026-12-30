#pragma once

#include <SDL3/SDL.h>

typedef struct Light
{
    Sint32 x;
    Sint32 y;
    Sint32 z;
    // The shader reads these four bytes as one uint with red in the low byte
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    Uint8 radius;
    Uint8 blue;
    Uint8 green;
    Uint8 red;
#else
    Uint8 red;
    Uint8 green;
    Uint8 blue;
    Uint8 radius;
#endif
} Light;
