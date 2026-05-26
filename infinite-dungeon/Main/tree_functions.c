#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "room.h"

struct room* readInputFile(FILE* file_in, int index);



struct room* createDungeon(FILE* file_in, FILE* file_out) {
    struct room* head = NULL;

    char line[256];
    int count = 0;
    while ((fgets(line, sizeof(line), file_out)) != NULL) {
        if (count == 0) {
            count++;;
            continue;
        }

        struct room* node;

        line[strcspn(line, "\n")] = '\0';

        char* token = strtok(line, ",");

        while (token != NULL) {
            token = strtok(NULL, ",");
            
            // Read file_in, fill node with respective values
            node = readInputFile(file_in, atoi(token));
        }
    }
}

/*
struct room {
   int index;
   char name[64];
   char description[1048];
   char secrets[1048];
   char notable_aspects[1048];
   int num_doors;
   float danger_level;

   struct* room up = NULL;
   struct* room right = NULL;
   struct* room down = NULL;
   struct room left = NULL;
};
*/
struct room* readInputFile(FILE* file_in, int index) {
    char line[4096];
    int count = 0;
    struct room* node;
    while(fgets(line, sizeof(line), file_in) != NULL) {
        if (count == 0) {
            count++;
            continue;
        }

        line[strcspn(line, "\n")] = '\0';

        char* token = strtok(line, ",");

        if (atoi(token) == -1) {
            return NULL;
        }

        if (atoi(token) != index) {
            free(token);
            continue;
        }
        
        /*
        node->index = atoi(token);
        strtok(NULL, ",");
        node->name = token;
        strtok(NULL, ",");
        node->description = token;
        strtok(NULL, ",");
        node->secrets = token;
        strtok(NULL, ",");
        node->notable_aspects = token;
        strtok(NULL, ",");
        node->num_doors = atoi(token);
        strtok(NULL, ",");
        node->danger_level = atof(token);
        */
        
        // POPULATE TREE DOORS WITH RECURSION
    }

    return NULL;
}


