#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "helper_functions.h"

/* Function: userInput(char* message)
 * Parameter: message: message outputted to the terminal
 * Description: uses getline() to grab user input */
char* userInput(char* message) {
    char* line = NULL;
    size_t len = 0;
    ssize_t length;

    printf("%s", message);
    length = getline(&line, &len, stdin);

    if (length != -1) {
        if (length > 0 && 
                line[length - 1] == '\n') {
            line [length - 1] = '\0';
        }
    }

    return line;
}

int userInputInt(char* message) {
    char* line = NULL;
    size_t len = 0;
    printf("%s", message);
    getline(&line, &len, stdin);
    int integer = atoi(line);
    free(line);
    return integer;
}

/* Function: clearScreen()
 * Description: clears the screen */
void clearScreen() {
    printf("\033[2J\033[H");
}

void pauseProgram(int time) {
    sleep(time);
}

