#include <stdio.h>
#include <stdlib.h>
#include "filesystem.h"

//build initial linked list of free sectors (1-99)
void buildList(void) {
    struct nodeType *newNode;
    struct nodeType *lastNode = NULL;

    //create node for each free disk sector
    for (int i = 1; i <= 99; i++) {
        newNode = (struct nodeType *) malloc(sizeof(struct nodeType));

        //stop program if mem allocation fails
        if (newNode == NULL) {
            printf("Memory allocation failed. \n");
            exit(1);
        }

        //store available sector# in the new node
        newNode->info = i;

        //first node becomes head of list of free sectors
        if (i == 1){
            freeList = newNode;
        } 
        
        //link previous node to new node
        else {
            lastNode->link = newNode;
        }

        //update end of list
        lastNode = newNode;
    }

    //mark end of list of free sectors
    lastNode->link = NULL; 
}

int Remove(void) {
    //if no free sectors available, return -1
    if (freeList == NULL) {
        return -1;
    }

    //save sector number and update list to point to new first node
    struct nodeType *temp = freeList; 
    freeList = freeList->link;
    int sectorNum = temp->info;

    free(temp);

    return sectorNum;
}

void Insert(int sectorNum) {
    //create a new node for the released sector
    struct nodeType *newNode;
    newNode = (struct nodeType *) malloc(sizeof(struct nodeType));

    //stop program if mem allocation fails
    if (newNode == NULL) {
        printf("Memory allocation failed. \n");
        exit(1);
    }

    newNode->info = sectorNum;

    //add released sector to head of free sector list
    newNode->link = freeList;
    freeList = newNode;
} 