#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../includes/doctor.h"
#include "../includes/appointment.h"
#include "../includes/emergency.h"
#include "../includes/system.h"

/**
* Program developed by:
* Federico Hernán Erceg
* Bachelor’s Degree in Computer Science / Informatics – Mar del Plata, Argentina
*/

/*
*  Medical Appointment Manager
*
*   The purpose of this personal project is to simulate a medical consultation center,
*   where the user acts as a receptionist with the ability to create, modify, and delete
*   doctors, patient appointments, and emergency cases.
*
*   Doctor data is stored in a CSV file, while both scheduled appointments and emergency
*   appointments are stored in binary files (.dat).
*
*   The system is designed using dynamic memory structures:
*   - A queue for emergency cases (handled in main memory)
*   - A singly linked list for doctors
*   - A sublist (linked list) of appointments associated with each doctor
*
*   All these structures are loaded from and written back to their corresponding files.
*
*   Different file handling techniques are applied:
*   - Binary files (.dat) use append mode to add new records, and functions like fseek
*     for direct access and modifications.
*   - Text files (.csv) are read to reconstruct the linked list in memory, modified there,
*     and then rewritten entirely.
*
*   Note: All functions and source files are documented to improve readability and
*   understanding of the implementation.
*/

int main() {
    menu();
    return 0;
}
