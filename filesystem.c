#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filesystem.h"

union block sector[100]; //simulated disk with 100 sectors
struct nodeType *freeList = NULL; //pointer to 1st free sector
int currentDir = 0; //sector number of current directory
struct openFileInfo currOpenFile; //info about the currently open file

//initialize directory sector as empty directory
void initDir(int sectorNum) {

    //initialize directory sector links and free-entry count
    sector[sectorNum].directory.back = 0;
    sector[sectorNum].directory.frwd = 0;
    sector[sectorNum].directory.free = 25;

    //initialize all directory entries as unused
    for (int i = 0; i < 25; i++) {
        sector[sectorNum].directory.dir[i].type = 'F';
        sector[sectorNum].directory.dir[i].name[0] = '\0';
        sector[sectorNum].directory.dir[i].link = 0;
        sector[sectorNum].directory.dir[i].size = 0;
    }
}

//initialize the file system
void initFS(void){
    //Verify the size of the directory entry
    if (sizeof(sector[0].directory.dir[0]) != 20) {
        printf("Error: directory entry size is not 20 bytes.\n");
        exit(1);
    }

    //Verify the size of the union
    if (sizeof(union block) != 512) {
        printf("Error: sector size is not 512 bytes.\n");
        exit(1);
    }

    //Initialize sector[0] as the root directory
    initDir(0);

    //Set its back and frwd fields to -1
    sector[0].directory.back = -1;
    sector[0].directory.frwd = -1;

    //Create the free-sector linked list for sectors 1 through 99.
    buildList();

    //Set the current directory to the root directory.
    currentDir = 0;

    //Set the open-file state to indicate that no file is open.
    currOpenFile.isOpen = 0;
    currOpenFile.dirSector = -1;
    currOpenFile.dirIndex = -1;
    currOpenFile.mode = '\0';
    currOpenFile.position = -0;

}