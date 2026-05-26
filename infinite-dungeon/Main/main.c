#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <time.h>
#include <sys/stat.h>
#include "helper_functions.h"
#include "format_functions.h"
#include "tree_functions.h"
#include "room.h"

/*

Program requirements in order:
1. Ask the user if they want to load a pre-existing dungeon
2. Ask the user if they want to load in DM mode or PLAYER mode
    a. DM mode shows traps and secrets
    b. PLAYER mode doesn't
3. If yes, load dungeon. Save following outputs to pre-existing dungeon.
4. If no, create new dungeon.csv and save output to it.
5. Output the current dungeon. Options should be as follows:
    a. Choose to travel through any number of doors
        i. Whatever door you came through (assuming it is not the starting room)
           should be labeled.
        ii. Traps should be labeled if in DM mode
6. If the player chooses to venture through a new door, generate the next room

The program will have two view options once it is running. One where you can only
see your current room, and one where you can see the entire dungeon. 

The program will use a tree to simulate the dungeon.

*/

FILE* loadDungeonOutput();
FILE* loadDungeonInput();
int gameMode();
void generateDungeon(FILE* file_in, FILE* file_out);




int main(void) {
    clearScreen();
    programStart();
    
    FILE* file_out = loadDungeonOutput();
    int game_mode = gameMode();
    FILE* file_in = loadDungeonInput();

    clearScreen();

    generateDungeon(file_in, file_out); 
}





FILE* loadDungeonOutput() {
    struct dirent* firstEntry;
    DIR* firstDp = opendir("Output-files");
    struct stat file_stat;

    printf("\nDungeons available for load:\n\n");

    int count = 0;
    while((firstEntry = readdir(firstDp)) != NULL) {
        if (strcmp(firstEntry->d_name, ".") == 0 || strcmp(firstEntry->d_name, "..") == 0) 
            continue;

        printf("\t%s", firstEntry->d_name);
        
        if (firstEntry->d_name[16] == '\0')
            printf(" \t");
        else 
            printf("\t");

        count++;
        
        if (count == 5) {
            printf("\n");
            count = 0;
        }
    }
    
    closedir(firstDp);

    printf("\n\n");

    char* load_dungeon = userInput("Type a pre-existing dungeon to load one, or type a new name to create a new dungeon.\n"
            "(Leave blank to create a randomly named dungeon)\n"
            "Type \"exit\" to quit the program.\n\n\nLoad dungeon: ");

    FILE* file = NULL;
    char path[256];

    if (strcmp(load_dungeon, "exit") == 0) exit(0);
    
    if (strlen(load_dungeon) != 0) {
        snprintf(path, sizeof(path), "Output-files/%s.csv", load_dungeon);
        file = fopen(path, "a+");
    }
    else {
        srand(time(NULL));
        struct dirent* entry;
        DIR* dp = opendir("Output-files");

        if (dp == NULL) {
            perror("opendir");
            return NULL;
        }

        char dungeon_name[256];
        int done;;

        while (1) {
            rewinddir(dp);
            done = 1;

            //dungeon_name[0] = '\0';
            int seed = rand() % 10000;
            snprintf(dungeon_name, sizeof(dungeon_name), "dungeon-%d.csv", seed);
            while ((entry = readdir(dp)) != NULL) {
                if (strcmp(entry->d_name, dungeon_name) == 0) {
                    done = 0;
                    break;
                }
            }
            if (done == 1) {
                snprintf(path, sizeof(path), "Output-files/%s", dungeon_name);
                file = fopen(path, "a");
                printf("\nCreating new file named %s...\n", dungeon_name);
                return file;

            }
        }

        closedir(dp);
    }

    if (file != NULL) {
        printf("Opening %s...\n", load_dungeon);
    }
    else {
        file = fopen(path, "w");
        printf("Creating new dungeon named \"%s\"...\n", load_dungeon);
    }

    free(load_dungeon);
    return file;
}



int gameMode() {
    char* user_input = NULL;
    while (1) {
        user_input = userInput("\nWould you like to play in (1) DM mode or (2) PLAYER mode?\nChoice: ");
        if (strcmp(user_input, "1") == 0 || strcmp(user_input, "2") == 0) break;

        printf("Enter only one of the two values.\n");
    }
    int temp = atoi(user_input);
    free(user_input);
    return temp;
}

FILE* loadDungeonInput() {
    FILE* file = fopen("Input-files/dungeons.csv", "r");

    if (file == NULL) {
        printf("Error opening input file...\n");
    }

    return file;
}

void generateDungeon(FILE* file_in, FILE* file_out) {
    struct room* head = createDungeon(file_in, file_out); 
}

