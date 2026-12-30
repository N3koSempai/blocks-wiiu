#include <stdio.h>

#define LOG_PATH "fs:/vol/external01/blocks_log.txt"

static void SDLCALL WriteLog(void* userdata, int category, SDL_LogPriority priority, const char* message)
{
    FILE* file = fopen(LOG_PATH, "a");
    if (file)
    {
        fprintf(file, "%s\n", message);
        fclose(file);
    }
}

void Wiiu_LogInit(void)
{
    remove(LOG_PATH);
    SDL_SetLogOutputFunction(WriteLog, NULL);
}
