#include "fps.h"

#define WIDTH 216
#define HEIGHT 12
#define MARGIN 32 // keeps the text inside the TV overscan
#define INTERVAL_NS (SDL_NS_PER_SECOND / 2)

static SDL_Surface* surface;
static SDL_Renderer* renderer;
static SDL_GPUTexture* texture;
static SDL_GPUTransferBuffer* transfer_buffer;
static Uint64 start_ns;
static int frames;
static bool has_text;
static Uint32 screen_width;
static Uint32 screen_height;

static bool Init(SDL_GPUDevice* device)
{
    if (texture)
    {
        return true;
    }
    surface = SDL_CreateSurface(WIDTH, HEIGHT, SDL_PIXELFORMAT_RGBA32);
    renderer = surface ? SDL_CreateSoftwareRenderer(surface) : NULL;
    SDL_GPUTransferBufferCreateInfo buffer_info = {0};
    buffer_info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    buffer_info.size = WIDTH * HEIGHT * 4;
    transfer_buffer = SDL_CreateGPUTransferBuffer(device, &buffer_info);
    SDL_GPUTextureCreateInfo info = {0};
    info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = WIDTH;
    info.height = HEIGHT;
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    texture = renderer && transfer_buffer ? SDL_CreateGPUTexture(device, &info) : NULL;
    if (!texture)
    {
        SDL_Log("Failed to create fps counter: %s", SDL_GetError());
        return false;
    }
    start_ns = SDL_GetTicksNS();
    return true;
}

static void Update(SDL_GPUDevice* device, SDL_GPUCommandBuffer* command_buffer, float fps)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugTextFormat(renderer, 2, 2, "%.1f FPS %.1fms %ux%u", fps, 1000.0f / fps,
        (unsigned) screen_width, (unsigned) screen_height);
    SDL_RenderPresent(renderer);
    Uint8* pixels = SDL_MapGPUTransferBuffer(device, transfer_buffer, true);
    if (!pixels)
    {
        return;
    }
    for (int y = 0; y < HEIGHT; y++)
    {
        SDL_memcpy(pixels + y * WIDTH * 4, (Uint8*) surface->pixels + y * surface->pitch, WIDTH * 4);
    }
    SDL_UnmapGPUTransferBuffer(device, transfer_buffer);
    SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(command_buffer);
    SDL_GPUTextureTransferInfo source = {0};
    SDL_GPUTextureRegion region = {0};
    source.transfer_buffer = transfer_buffer;
    region.texture = texture;
    region.w = WIDTH;
    region.h = HEIGHT;
    region.d = 1;
    SDL_UploadToGPUTexture(copy_pass, &source, &region, true);
    SDL_EndGPUCopyPass(copy_pass);
    has_text = true;
}

void Fps_Draw(SDL_GPUDevice* device, SDL_GPUCommandBuffer* command_buffer, SDL_GPUTexture* target, Uint32 width, Uint32 height)
{
    if (!Init(device))
    {
        return;
    }
    if (width != screen_width || height != screen_height)
    {
        screen_width = width;
        screen_height = height;
        SDL_Log("resolution: %ux%u", (unsigned) width, (unsigned) height);
    }
    frames++;
    Uint64 elapsed = SDL_GetTicksNS() - start_ns;
    if (elapsed >= INTERVAL_NS)
    {
        Update(device, command_buffer, frames * (float) SDL_NS_PER_SECOND / elapsed);
        start_ns += elapsed;
        frames = 0;
    }
    if (!has_text)
    {
        return;
    }
    int scale = height >= 720 ? 3 : 2; // the text has to fit in 640x480 too
    SDL_GPUBlitInfo info = {0};
    info.source.texture = texture;
    info.source.w = WIDTH;
    info.source.h = HEIGHT;
    info.destination.texture = target;
    info.destination.x = MARGIN;
    info.destination.y = MARGIN;
    info.destination.w = WIDTH * scale;
    info.destination.h = HEIGHT * scale;
    info.load_op = SDL_GPU_LOADOP_LOAD;
    info.filter = SDL_GPU_FILTER_NEAREST;
    SDL_BlitGPUTexture(command_buffer, &info);
}

void Fps_Free(SDL_GPUDevice* device)
{
    SDL_ReleaseGPUTexture(device, texture);
    SDL_ReleaseGPUTransferBuffer(device, transfer_buffer);
    SDL_DestroyRenderer(renderer);
    SDL_DestroySurface(surface);
}
