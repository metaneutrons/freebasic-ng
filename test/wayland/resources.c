/* Count per-process Linux resources after SCREEN 0. */
#include <dirent.h>
#include <string.h>

int count_entries(const char *path)
{
    DIR *dir = opendir(path);
    if (!dir) return -1;
    int count = 0;
    const struct dirent *entry;
    while ((entry = readdir(dir))) {
        if (strcmp(entry->d_name, ".") && strcmp(entry->d_name, "..")) ++count;
    }
    closedir(dir);
    return count;
}
