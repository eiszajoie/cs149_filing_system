#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "filesystem.h"

//Helper function: Frees all sectors of multisectored userfiles
void recursiveSectorDeleteFile(int sectorNum){
    //Recurse until end of file line chain reached
    if (sector[sectorNum].data.frwdf != 0 && sector[sectorNum].data.frwdf <= 100) {
        recursiveSectorDeleteFile(sector[sectorNum].data.frwdf);
        //empty file array
            sector[sectorNum].data.frwdf = 0;
            sector[sectorNum].data.backf = 0;
            memset(sector[sectorNum].data.userdata, '\0', sizeof(sector[sectorNum].data.userdata));
    }
    
}


void deleteFile(char *name){
    
    int searchDir = currentDir;
    

        for (int i = 0; i < 25; i++){
            //check name exists
            if(strcmp(sector[searchDir].directory.dir[i].name, name) == 0){
                //check if file is either textfile or directory that is still in use
                if(sector[searchDir].directory.dir[i].type != 'F')
                {
                    if(sector[searchDir].directory.dir[i].type == 'U'){
                        //recursively empty sectors
                        recursiveSectorDeleteFile(sector[searchDir].directory.dir[i].link);
                        sector[searchDir].directory.dir[i].type = 'F';
                        //memset(sector[searchDir].directory.dir[i].name, '\0', sizeof(sector[searchDir].directory.dir[i].name));
                        sector[searchDir].directory.free++; //increase free counter
                        printf("%s successfully deleted.\n", name);
                        return;
                    }
                    if(sector[searchDir].directory.dir[i].type == 'D'){
                        if(sector[searchDir].directory.dir[i].link == 0){
                            printf("Process failed: Cannot delete root.\n");
                            return;
                        }
                        //check if empty
                        if(sector[sector[searchDir].directory.dir[i].link].directory.free != 25){
                            printf("Process failed: Directory not empty.\n");
                            return;
                        }
                        else{
                            sector[searchDir].directory.dir[i].type = 'F';
                            memset(sector[searchDir].directory.dir[i].name, '\0', sizeof(sector[searchDir].directory.dir[i].name));
                            sector[searchDir].directory.dir[i].link = 0;
                            sector[searchDir].directory.dir[i].size = 0;
                            
                            sector[searchDir].directory.free++;
                            
                            printf("%s successfully deleted.\n", name);
                            return;
                        }
                        
                    }
                }
            }
        }
        //Doesn't exist, cancel action
        printf("Error: \"%s\" not found.\n", name);
        return;
    }

