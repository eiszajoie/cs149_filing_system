#include "filesystem.h"
#include <stdio.h>
#include <string.h>

void listDirectory(void) {
    int s = currentDir;

    // While it is a directory
    while (1) {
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

        // root directory ends with -1
        if (s == 0) {
            if (sector[s].directory.frwd == -1) {
                break;
            }
        }

        // normal directories end with 0
        else {
            if (sector[s].directory.frwd == 0) {
                break;
            }
        }

        s = sector[s].directory.frwd;
    }
}

void openFile(char mode, char *name) {
    // Ensure only one is open at at time
    if (currOpenFile.isOpen == 1) {
        printf("A file is already open.\n");
        return;
    }

    int s = currentDir;

    while (1) {
        for (int i = 0; i < 25; i++) {
            // Skip if F
            if (sector[s].directory.dir[i].type == 'F') {
                continue;
            }

            // Skip if name isn't matching
            if (strcmp(sector[s].directory.dir[i].name, name) != 0) {
                continue;
            }

            // Error if name is a subdirectory
            if (sector[s].directory.dir[i].type == 'D') {
                printf("The name is a directory.\n");
                return;
            }

            // Change currOpenFile to be open
            currOpenFile.isOpen = 1;
            currOpenFile.dirSector = s;
            currOpenFile.dirIndex = i;
            currOpenFile.mode = mode;
            currOpenFile.position = 0;
            return;
        }

        // Check if its the end of the chain
        if (s == 0) {
            if (sector[s].directory.frwd == -1) {
                break;
            }
        } else {
            if (sector[s].directory.frwd == 0) {
                break;
            }
        }

        s = sector[s].directory.frwd;
    }

    printf("File not found.\n");
}

void closeFile(void) {
    // Ensure that something is open
    if (currOpenFile.isOpen == 0) {
        printf("There is no file open.\n");
        return;
    }

    // Reset all states to be not open (from initFS)
    currOpenFile.isOpen = 0;
    currOpenFile.dirSector = -1;
    currOpenFile.dirIndex = -1;
    currOpenFile.mode = '\0';
    currOpenFile.position = 0;
    return;
}