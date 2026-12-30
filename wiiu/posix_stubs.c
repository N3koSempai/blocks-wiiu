// POSIX calls SQLite references and wut does not provide. The SD card has no owners.
#include <sys/types.h>
#include <unistd.h>

int fchown(int fd, uid_t owner, gid_t group)
{
    return 0;
}

uid_t geteuid(void)
{
    return 0;
}
