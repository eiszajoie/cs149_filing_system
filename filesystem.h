#ifndef FILESYSTEM_H
#define FILESYSTEM_H

// =============================
// Disk Structures
// =============================

union block {
    struct {
        int back;
        int frwd;
        int free;
        struct {
            char type;
            char name[9];
            int link;
            short size;
        } dir[25];
    } directory;

    struct {
        int backf;
        int frwdf;
        char userdata[504];
    } data;
};

// =============================
// Free-Sector List
// =============================

struct nodeType {
    int info;
    struct nodeType *link; 
};

// =============================
// Open-File Information
// =============================
struct openFileInfo {
    int isOpen; //0 = no file open; 1 = file open
    int dirSector; //which directory sector contains the file's directory entry
    int dirIndex; //which dir[] entry inside that sector
    char mode; //'I', 'O', or 'U'
    int position; //current byte position for next read/write
};

// =============================
// Shared Global State
// =============================

extern union block sector[100];
extern struct nodeType *freeList;
extern int currentDir;
extern struct openFileInfo currOpenFile;

// ===========================================
// FUNCTION PROTOTYPES
// ===========================================

// -------------------------------------------
// File System Initialization (filesystem.c)
// -------------------------------------------

//Initialize directory
void initDir(int sectorNum);

//Initialize file system
void initFS(void);

// -------------------------------------------
// Free Sector Management (allocation.c)
// -------------------------------------------

//builds initial list of available sector numbers (1-99)
void buildList(void);

//remove 1 free sector # from the list and return that # for allocation
int Remove(void);

//add a released sector # back to the free list
void Insert(int sectorNum);

// -------------------------------------------
// Directory Commands
// -------------------------------------------

//CREATE command
void createFile(char type, char *name);

//DELETE command
void deleteFile(char *name);

//CD command
void changeDirectory(char *name);

//ROOT command
void rootDirectory(void);

//DIR command
void listDirectory(void);

// -------------------------------------------
// File IO Commands
// -------------------------------------------

//OPEN command
void openFile(char mode, char *name);

//CLOSE command
void closeFile(void);

//READ command
void readFile(int numOfBytes);

//WRITE command
void writeFile(int numOfBytes, char *data);

//SEEK command
void seekFile(int position);

// -------------------------------------------
// Program Exit (filesystem.c)
// -------------------------------------------

//EXIT command
void exitFS(void);

#endif