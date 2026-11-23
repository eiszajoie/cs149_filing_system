#include "filesystem.h"
#include <stdio.h>

void listDirectory(void) {
    int s = currentDir;

    // While it is a directory
    while (s != -1) {
        for (int i = 0; i < 25; i++) {
            // Skip if F
            if (sector[s].directory.dir[i].type == 'F') {
                continue;
            }
            // Print name and type
            printf("%c %s ", sector[s].directory.dir[i].type, sector[s].directory.dir[i].name);
            // Print size if type is U: file
            if (sector[s].directory.dir[i].type == 'U') {
                printf("%hd", sector[s].directory.dir[i].size);
            }
            printf("\n");
        }
        s = sector[s].directory.frwd;
    }
}