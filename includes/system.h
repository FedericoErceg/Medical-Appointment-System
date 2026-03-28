#ifndef SYSTEM_H_INCLUDED
#define SYSTEM_H_INCLUDED

/*
    General system definitions and utility function prototypes.

    This header contains:
    - Shared constants for fixed-size character arrays
    - Main menu function prototypes
    - Input helper function prototypes
*/

// Maximum character sizes used across the system.
#define MAX_CHAR_NAME 34
#define MAX_CHAR_ESP 21
#define MAX_CHAR_LICENCE 21
#define MAX_CHAR_PHONE 19
#define MAX_CHAR_EMAIL 41
#define MAX_CHAR_REASON 61
#define MAX_CHAR_STATUS 13

// Main menu functions.
void main_menu_message(void);
void menu(void);

// Input helper functions.
void read_string(char *buffer, int sizeI);
void read_string_capitalizing(char *buffer, int sizeI);
int read_int(void);

#endif // SYSTEM_H_INCLUDED
