#include <stdlib.h> 
#include <stdio.h>
#include "filesystem.h"

void writeFile(int numOfBytes, char *data){
    //validate file is open
    if (currOpenFile.isOpen == 0) {
        printf("No file is currently open.\n");
        return;
    }

    //validate writing is permitted for the open file
    if (currOpenFile.mode != 'O' && currOpenFile.mode != 'U') {
        printf("File is not open for writing.\n");
        return;
    }

    //find file's directory entry
    int dirSector = currOpenFile.dirSector;
    int dirIndex = currOpenFile.dirIndex;
    int currSector;

    //allocate first sector if no data sector yet (empty file)
    if (sector[dirSector].directory.dir[dirIndex].link == 0) {
        currSector = Remove();

        if (currSector == -1) {
            printf("No free sectors available. Terminating WRITE function.\n");
            return;
        }

        sector[dirSector].directory.dir[dirIndex].link = currSector;
        sector[currSector].data.backf = 0;
        sector[currSector].data.frwdf = 0;
    }

    else {
        currSector = sector[dirSector].directory.dir[dirIndex].link;
    }

    //find sector + offset for current position
    int steps = currOpenFile.position / 504;
    for (int i = 0; i < steps; i ++) {

        //if no next data sector exists yet
        if (sector[currSector].data.frwdf == 0) {
            //allocate one with Remove()
            int temp = Remove();

            //if allocation fails, stop writing
            if (temp == -1) {
                printf("Allocation failed. Terminating WRITE function.\n");
                return;
            }

            //link current sector to the new one
            sector[currSector].data.frwdf = temp;

            //set new sector's backf/frwdf
            sector[temp].data.backf = currSector;
            sector[temp].data.frwdf = 0;
        }

        //currSector is now data sector where writing should start
        currSector = sector[currSector].data.frwdf; 
    }

    //offset is the byte position inside userdata[504]
    int offset = currOpenFile.position % 504;

    //variables used for writing in file
    int bytesWritten = 0;
    int bytesThisSector = 0; //bytes to be written in current sector

    //write data
    while (numOfBytes > 0) {
        int sectorBytesLeft = 504 - offset; //empty bytes left in the sector
        
        if (numOfBytes < sectorBytesLeft) {
            bytesThisSector = numOfBytes; 
        }
        else {
            bytesThisSector = sectorBytesLeft;
        }

        //write as many bytes as will fit in the current sector
        for (int i = 0; i < bytesThisSector; i++) {
            sector[currSector].data.userdata[offset] = *data;
            offset++;
            data++;
            bytesWritten++;
            numOfBytes--;
        }

        //if more bytes left
        if (numOfBytes > 0){
            //if there's already a next data sector
            if (sector[currSector].data.frwdf != 0){
                //move to next data sector
                currSector = sector[currSector].data.frwdf;
            }

            //else, need to create new data sector
            else {
                //allocate a new sector
                int temp = Remove();
            
                //if allocation fails, stop writing
                if (temp == -1) {
                    printf("Allocation failed. Terminating WRITE function.\n");
                    return;
                }

                //link new sector
                sector[currSector].data.frwdf = temp;
                sector[temp].data.backf = currSector;
                sector[temp].data.frwdf = 0;
                    
                //move to new sector
                currSector = sector[currSector].data.frwdf;
            }
                
            //initialize offset to 0
            offset = 0;
        }
    }

    //update position and file size
    currOpenFile.position += bytesWritten;
    if (currOpenFile.position > sector[dirSector].directory.dir[dirIndex].size) {
        sector[dirSector].directory.dir[dirIndex].size = currOpenFile.position; 
    }
}

void seekFile(int position) {
    //validate if file is open
    if (currOpenFile.isOpen == 0) {
        printf("No file is currently open.");
        return;
    }

    //get file size
    int dirSector = currOpenFile.dirSector;
    int dirIndex = currOpenFile.dirIndex;
    int fileSize = sector[dirSector].directory.dir[dirIndex].size;
    
    //validate if position <= file size
    if (position > fileSize) {
        printf("Requested position is out of range. Terminating SEEK command./n");
        return;
    }

    //update current position
    currOpenFile.position = position; 
}

void exitFS(void) {
    //pointer used to point to nodes in freeList
    struct nodeType *currNode;

    //while freeList is not empty
    while (freeList != NULL) {
        //save current first node
        currNode = freeList; 

        //move freeList to next node
        freeList = freeList->link;

        //free current node
        free(currNode);
    }
}
