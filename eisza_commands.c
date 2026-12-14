#include <stdlib.h> 
#include <stdio.h>
#include <string.h>
#include "filesystem.h"

void changeDirectory(char *name){
    //helper variables
    int searchDir = currentDir;

    while (1) {
        // search entries in the current directory sector
        for (int i = 0; i < 25; i++){
            //if the entry is a directory type and matches the name
            if (sector[searchDir].directory.dir[i].type == 'D'
                && strcmp(sector[searchDir].directory.dir[i].name, name) == 0) {
                    //update the currentDir as the requested directory
                    currentDir = sector[searchDir].directory.dir[i].link;
                    return;
            }
        }
        
        //if searching the root directory
        if (searchDir == 0) {
            //if no directory extension, search over
            if (sector[searchDir].directory.frwd == -1) {
                break;
            }
        }
        //else, searching a non-root directory
        else {
            //if no directory extension, search over
            if (sector[searchDir].directory.frwd == 0) {
                break;
            }
        }
        
        //search next directory extension
        searchDir = sector[searchDir].directory.frwd;

    }

    //directory not found
    printf("Directory not found.\n");
}

void rootDirectory(void) {
    currentDir = 0;
}

void createFile(char type, char *name) {
    //helper variables
    int searchDir = currentDir; //directory currently accessed
    int foundFE = 0; //found free entry
    int sectorFE = 0; //sector of free entry
    int idxFE = 0; //index of free entry
    int countFS = 0; //free sector counter
    int needFS = 0; //free sectors needed

    //search current directory chain
    while (1) {
        for (int i = 0; i < 25; i++){
            //check name does not already exist
            if (sector[searchDir].directory.dir[i].type != 'F') {
                if(strcmp(sector[searchDir].directory.dir[i].name, name) == 0){
                    printf("Name already exists. Try again.\n");
                    return;
                }
            }
            //no duplicates
            else {
                //look for a free directory entry if not already found
                if (foundFE == 0){
                    sectorFE = searchDir;
                    idxFE = i;
                    foundFE = 1;
                }
            }
        }

        //end of directory
        if (searchDir == 0) {
            if (sector[searchDir].directory.frwd == -1){
                break;
            }
        }
        else {
            if (sector[searchDir].directory.frwd == 0){
                break;
            }
        }

        //check next linked directory extension
        searchDir = sector[searchDir].directory.frwd;
    }

    //check if there's at least 2 free sectors available
    if (freeList != NULL) {
        countFS++;
        if (freeList->link != NULL) {
            countFS++;
        }
    }

    //check how many free sectors are needed
    if (type == 'U' && foundFE == 1) {
        needFS = 0;
    }
    if (type == 'U' && foundFE == 0) {
        needFS = 1;
    }
    if (type == 'D' && foundFE == 1) {
        needFS = 1;
    }
    if (type == 'D' && foundFE == 0) {
        needFS = 2;
    }

    //check if enough free sectors for whats needed, if not, terminate
    if (countFS < needFS) {
        printf("Not enough free sectors. Terminating CREATE command\n");
        return;
    }
    
    //if no free entry exists 
    if (foundFE == 0) {
        //extend the directory by allocating another sector
        int extendDir = Remove();
        //if allocation fails, terminate
        if(extendDir == -1) {
            printf("Directory extension failed. Terminating CREATE command.\n");
            return;
        }
        //initialize directory
        initDir(extendDir);
        //link new directory to last directory
        sector[extendDir].directory.back = searchDir;
        //link last directory to new directory
        sector[searchDir].directory.frwd = extendDir;
        //set new directory as the free entry's directory
        sectorFE = extendDir;
        //set first entry as the free entry index
        idxFE = 0;
    }
    
    //if regular file type
    if (type == 'U'){
        //create regular file directory entry
        //type = U
        sector[sectorFE].directory.dir[idxFE].type = 'U';
        //name = name
        strcpy(sector[sectorFE].directory.dir[idxFE].name, name);
        //link = 0
        sector[sectorFE].directory.dir[idxFE].link = 0;
        //size = 0
        sector[sectorFE].directory.dir[idxFE].size = 0;
        //decrease directory sector's free count
        sector[sectorFE].directory.free--; 
    }

    //else if type == D
    if (type == 'D') {
        //allocate a free sector with Remove()
        int dirCreated = Remove();
        //if no sector available, fail
        if (dirCreated == -1) {
            printf("Directory sector allocation failed. Terminating CREATE command.\n");
            return;
        }

        //initialize new sector as a directory
        initDir(dirCreated);

        //create subdirectory entry
        //type = D
        sector[sectorFE].directory.dir[idxFE].type = 'D';
        //name = name
        strcpy(sector[sectorFE].directory.dir[idxFE].name, name);
        //link = new directory sector
        sector[sectorFE].directory.dir[idxFE].link = dirCreated;
        //size = 0
        sector[sectorFE].directory.dir[idxFE].size = 0;
        //decrease parent directory sector's free count
        sector[sectorFE].directory.free--;
    }
}

void readFile(int numOfBytes){

    // validate there is an open file
    if (currOpenFile.isOpen == 0) {
        printf("No open file to read.\n");
        return;
    }

    // validate reading is permitted for the open file
    if (currOpenFile.mode != 'I' && currOpenFile.mode != 'U') {
        printf ("File is not open for reading.\n");
        return;
    }

    // helper variables
    int fileDir = currOpenFile.dirSector; // get directory entry
    int fileIndex = currOpenFile.dirIndex;
    int fileSize = sector[fileDir].directory.dir[fileIndex].size; // get file size
    int currPos = currOpenFile.position;
    int currSector = 0; //current data sector
    int steps = 0; // steps to start of file to current sector
    int offset = 0; // offset from current position
    int bytesLeftToRead = numOfBytes; // remaining bytes left to read

    // if current position is at EOF
    if (currPos == fileSize) {
        printf("Current position at EOF. Nothing to read.\n");
        return;
    }
        
    // find current data sector and offset from current position
    currSector = sector[fileDir].directory.dir[fileIndex].link;
    steps = currPos / 504;
    for (int i = 0; i < steps; i++) {
        currSector = sector[currSector].data.frwdf;
    }
    offset = currPos % 504;

    // while remaining num of bytes requested != 0 && current position < file size
    while (bytesLeftToRead != 0 && currPos < fileSize) {
        // print data at current byte position
        printf("%c", sector[currSector].data.userdata[offset]);
        // decrement num of bytes requested
        bytesLeftToRead--;
        // increment current byte position
        currPos++;
        // increment offset
        offset++;

        // if end of data sector is reached
        if (offset == 504) {
            // move to next data sector
            currSector = sector[currSector].data.frwdf;
            // reset offset to 0
            offset = 0; 
        }
    }

    printf("\n");

    //update current open file's position
    currOpenFile.position = currPos;
}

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
            printf("No free sectors available. Terminating WRITE command.\n");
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
                printf("Allocation failed. Terminating WRITE command.\n");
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
