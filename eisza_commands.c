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
    //helper variables
    int dirSector = currOpenFile.dirSector;
    int dirIndex = currOpenFile.dirIndex;
    int currSector; //data sector currently being accessed

    //if no data sector yet (empty file)
    if (sector[dirSector].directory.dir[dirIndex].link == 0) {
        //allocate first data sector and set as current data sector
        currSector = Remove();

        //if allocation fails
        if (currSector == -1) {
            printf("No free sectors available. Terminating WRITE function.\n");
            return;
        }

        //update file's new link in directory entry
        sector[dirSector].directory.dir[dirIndex].link = currSector;
        //first data sector has no previous sector
        sector[currSector].data.backf = 0;
        //first data sector has no next sector yet
        sector[currSector].data.frwdf = 0;
        
    } //file now has its first data sector

    //else file already has existing data sector
    else {
        //get first data sector from directory entry link
        currSector = sector[dirSector].directory.dir[dirIndex].link;
    }

    //current data sector now found
    //next, find current byte position in data sector

    //find number of data sectors to move from first sector to sector containing open file's current position
    int steps = currOpenFile.position / 504;

    //follow data sectors' next data sectors to get to sector containing open file's current position
    for (int i = 0; i < steps; i ++) {

        //if current data sector has no next data sector
        if (sector[currSector].data.frwdf == 0) {
            //allocate one data sector that will be the next one
            int temp = Remove();

            //if allocation fails, stop writing
            if (temp == -1) {
                printf("Allocation failed. Terminating WRITE function.\n");
                return;
            }

            //link current data sector to the new one
            sector[currSector].data.frwdf = temp;

            //set new data sector's previous data sector as the current data sector
            sector[temp].data.backf = currSector;
            //new data sector has no next data sector
            sector[temp].data.frwdf = 0;
        }

        //move on to the next data sector
        currSector = sector[currSector].data.frwdf; 
    } //data sector currently accessed is now the data sector containing open file's current position

    //offset is the byte position inside userdata[504]
    int offset = currOpenFile.position % 504;

    //variables used for writing in file
    int bytesWritten = 0;
    int bytesThisSector = 0; //bytes to be written in current sector

    //write data
    //while there are still bytes to write
    while (numOfBytes > 0) {
        //find number of bytes left in the data sector
        int sectorBytesLeft = 504 - offset; 
        
        //if the remaining bytes to write fits in the current data sector
        if (numOfBytes < sectorBytesLeft) {
            //all remaining bytes will be written in current data sector
            bytesThisSector = numOfBytes; 
        }
        //else the current data sector will be filled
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

        //if there are still remaining bytes to write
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

                //link current data sector to new one and vice versa
                sector[currSector].data.frwdf = temp;
                sector[temp].data.backf = currSector;
                sector[temp].data.frwdf = 0;
                    
                //move to new sector
                currSector = sector[currSector].data.frwdf;
            }
                
            //reset offset to 0 since starting at beginning of the next sector
            offset = 0;
        }
    }

    //move file position forward by the number of bytes written
    currOpenFile.position += bytesWritten;

    //because it's possible to write over existing bytes, size may remain the same
    //so verify if size changed and update if necessary
    //if the new position is past the old end of the file (the file size increased)
    if (currOpenFile.position > sector[dirSector].directory.dir[dirIndex].size) {
        //update size
        sector[dirSector].directory.dir[dirIndex].size = currOpenFile.position; 
    }
}

void seekFile(int position) {
    //validate if there is a file open
    if (currOpenFile.isOpen == 0) {
        printf("No file is currently open.");
        return;
    }

    //helper variables
    int dirSector = currOpenFile.dirSector;
    int dirIndex = currOpenFile.dirIndex;
    //get file size from directory entry
    int fileSize = sector[dirSector].directory.dir[dirIndex].size;
    
    //validate that requested position is within the file
    if (position > fileSize) {
        printf("Requested position is out of range. Terminating SEEK command./n");
        return;
    }

    //set current file position to requested position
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
