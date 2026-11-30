#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#include "filesystem.h"

int main (void) {
    //input buffer so enough room for full line esp. for WRITE command
    char input[1024];
    
    initFS();

    while (1) {
        printf("> ");

        //input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        //remove '/n' at end of input
        int len = strlen(input);
        if (len > 0 && input[len-1] == '\n') {
            input[len-1] = '\0';
        }

        //CREATE command
        if (strncmp(input, "CREATE ", 7) == 0) {
            char type = input[7];
            char *name = &input[9];

            //validate input
            if ((type != 'U' && type != 'D') || input[8] != ' ' || name[0] == '\0') {
                printf("Invalid CREATE command.\n");
            }

            //create file
            else {
                //createFile(type, name);
            }
        }

        //DELETE command
        else if (strncmp(input, "DELETE ", 7) == 0) {
            char *name = &input[7];

            //validate input
            if (name[0] == '\0') {
                printf("Invalid DELETE command.\n");
            }

            //delete file
            else {
                //deleteFile(name);
            }
        }

        //OPEN command
        else if (strncmp(input, "OPEN ", 5) == 0) {
            char mode = input[5];
            char *name = &input[7];

            //validate input
            if ((mode != 'I' && mode != 'O' && mode != 'U') || input[6] != ' ' || name[0] == '\0') {
                printf("Invalid OPEN command.\n");
            }

            //open file
            else {
                //openFile(mode, name);
            }
        }

        //CLOSE command
        else if (strcmp(input, "CLOSE") == 0) {
            //closeFile();
        }

        //READ command
        else if (strncmp(input, "READ ", 5) == 0) {
            int numOfBytes = atoi(&input[5]);

            //validate input
            if (numOfBytes <= 0) {
                printf("Invalid READ command.\n");
            }

            //read file
            else {
                //readFile(numOfBytes);
            }
        }

        //WRITE command
        else if (strncmp(input, "WRITE ", 6) == 0) {
            char *ptr = &input[6];
            int numOfBytes = atoi(ptr);

            //finds starting position of data in input
            while (*ptr != ' ' && *ptr != '\0') {
                ptr++;
            }
            //if (*ptr == ' ') {
            //    ptr++;
            //}

            char *data = ptr;

            //validate input
            if (numOfBytes <= 0 || data[0] == '\0') {
                printf("Invalid WRITE command.\n");
            }

            //reject command if fewer data bytes provided than requested
            else if (strlen(data) < numOfBytes) {
                printf("Not enough data provided.\n");
            }

            //write file
            else {
                //writeFile(numOfBytes, data);
            }
        }

        //SEEK command
        else if (strncmp(input, "SEEK ", 5) == 0) {
            int position = atoi(&input[5]);

            //validate input
            if (position < 0) {
                printf("Invalid SEEK command.\n");
            }

            //SEEK file
            else {
                //seekFile(position);
            }
        }

        //DIR command
        else if (strcmp(input, "DIR") == 0) {
            listDirectory();
        }

        //CD command
        else if (strncmp(input, "CD", 3) == 0) {
            char *name = &input[3];

            //validate input
            if (name[0] == '\0') {
                printf("Invalid CD command.\n");
            }

            //change directory
            else {
            //changeDirectory(name);
            }
        }

        //ROOT command
        else if (strcmp(input, "ROOT") == 0) {
            //rootDirectory();
        }

        //EXIT command
        else if (strcmp(input, "EXIT") == 0) {
            //exitFS();
            break;
        }

        else {
            printf("Invalid command.\n");
        }

    }

    return 0;
}