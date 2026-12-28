#include <SDL3/SDL.h>

#include "sound.h"

static const char* SOUNDS[SOUND_COUNT] =
{
    [SOUND_BREAK] = "footstep01.wav",
    [SOUND_PLACE] = "footstep08.wav",
    [SOUND_BUTTON] = "select_006.wav",
    [SOUND_FOOTSTEP] = "footstep05.wav",
    [SOUND_LAND] = "footstep07.wav",
};

static SDL_AudioDeviceID device;
static SDL_AudioStream* streams[SOUND_COUNT];
static Uint8* buffers[SOUND_COUNT];
static Uint32 sizes[SOUND_COUNT];

void Sound_Init()
{
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
    {
        SDL_Log("Failed to initialize audio: %s", SDL_GetError());
        return;
    }
    device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if (!device)
    {
        SDL_Log("Failed to open audio device: %s", SDL_GetError());
        return;
    }
    for (int i = 0; i < SOUND_COUNT; i++)
    {
        char path[1024] = {0};
        SDL_snprintf(path, sizeof(path), "%s%s", SDL_GetBasePath(), SOUNDS[i]);
        SDL_AudioSpec spec;
        if (!SDL_LoadWAV(path, &spec, &buffers[i], &sizes[i]))
        {
            SDL_Log("Failed to load sound: %s", SDL_GetError());
            return;
        }
        streams[i] = SDL_CreateAudioStream(&spec, NULL);
        if (!streams[i])
        {
            SDL_Log("Failed to create audio stream: %s", SDL_GetError());
            return;
        }
        if (!SDL_BindAudioStream(device, streams[i]))
        {
            SDL_Log("Failed to bind audio stream: %s", SDL_GetError());
            return;
        }
    }
}

void Sound_Free()
{
    for (int i = 0; i < SOUND_COUNT; i++)
    {
        SDL_DestroyAudioStream(streams[i]);
        SDL_free(buffers[i]);
        streams[i] = NULL;
        buffers[i] = NULL;
    }
    SDL_CloseAudioDevice(device);
    device = 0;
}

void Sound_Play(Sound sound)
{
    SDL_AudioStream* stream = streams[sound];
    if (!stream)
    {
        return;
    }
    SDL_ClearAudioStream(stream);
    SDL_SetAudioStreamFrequencyRatio(stream, 1.0f);
    SDL_PutAudioStreamData(stream, buffers[sound], sizes[sound]);
    SDL_FlushAudioStream(stream);
}
