// Force-included in the Wii U build.
#pragma once

#include <SDL3/SDL.h>

// Inside a .wuhb SDL_GetBasePath() may be the SD root, so name the data folder
#define SDL_GetBasePath() "fs:/vol/external01/wiiu/apps/blocks/"

// Sends SDL_Log to blocks_log.txt on the SD root, one flushed line at a time
void Wiiu_LogInit(void);
