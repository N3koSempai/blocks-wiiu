#pragma once

#include <SDL3/SDL.h>

// Draws the frame rate and resolution on the top left of the target. Call once per frame, outside any pass.
void Fps_Draw(SDL_GPUDevice* device, SDL_GPUCommandBuffer* command_buffer, SDL_GPUTexture* target, Uint32 width, Uint32 height);
void Fps_Free(SDL_GPUDevice* device);
