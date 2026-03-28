#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../includes/doctor.h"
#include "../includes/appointment.h"
#include "../includes/emergency.h"
#include "../includes/system.h"

/**
* Utility input functions.
*
* These functions are designed to simplify and standardize user input handling.
* Instead of using scanf for strings, fgets is used to safely control the maximum
* number of characters read.
*
* Additionally, fflush(stdin) was originally used to clear the input buffer, but
* since it is not part of the C standard and may cause undefined behavior, it has
* been replaced with a portable solution:
*
*     while(getchar() != '\n');
*
* This ensures the input buffer is properly cleared after reading values.
*/

// Reads a string from the standar input (stdin) and removes the trailing newline character.
void read_string(char *buffer, int sizeI) {
    fgets(buffer, sizeI, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

// Reads a string and capitalizes the first letter of each word.
void read_string_capitalizing(char *buffer, int sizeI) {
    int i;
    int len;

    fgets(buffer, sizeI, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    len = strlen(buffer);
    for(i = 0; i < len; i++) {
        buffer[i] = tolower((unsigned char)buffer[i]);
        if(i == 0 || buffer[i - 1] == ' ')
            buffer[i] = toupper((unsigned char)buffer[i]);
    }
}

// Reads an integer value and clears the input buffer.
int read_int() {
    int value;
    scanf("%d", &value);
    while(getchar() != '\n');
    return value;
}
