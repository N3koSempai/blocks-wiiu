// Force-included in the Wii U build.
#pragma once

#include <SDL3/SDL.h>

// The data is packed inside the .wuhb, which is mounted at /vol/content
#define SDL_GetBasePath() "fs:/vol/content/"

// Sends SDL_Log to blocks_log.txt on the SD root, one flushed line at a time
void Wiiu_LogInit(void);
