#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../includes/doctor.h"
#include "../includes/appointment.h"
#include "../includes/emergency.h"
#include "../includes/system.h"

// Displays the main menu options available to the user.
void main_menu_message() {
    printf("(1) Create doctors file\n");
    printf("(2) Read doctors file\n");
    printf("(3) Edit doctors file\n");
    printf("(4) Create an appointment\n");
    printf("(5) Show appointment file\n");
    printf("(6) Edit appointment file\n");
    printf("(7) Create emergency file\n");
    printf("(8) Show emergency file\n");
    printf("(9) Add new emergency\n");
    printf("(10) Delete an emergency from the file\n");
    printf("(0) Exit\n");
}

/**
* Controls the main workflow of the system.
*
* This function displays the main menu, reads the selected option,
* and calls the corresponding module function.
*
* Doctors are managed through a temporary linked list loaded from the CSV file,
* while emergencies are handled through a queue structure in main memory.
*/
void menu() {
    int option, op;
    TDoctorList *drList;
    TQueueHeader HQ;

    init_emergency_queue(&HQ);
    drList = NULL;

    do {
        main_menu_message();
        option = read_int();

        switch(option) {
        case 1:
            create_doctor_file();
            break;

        case 2:
            show_doctors_file();
            break;

        case 3:
            // Load the doctors file into a temporary list for in-memory editing.
            read_doctors_file_create_temp_list(&drList);
            if(drList != NULL) {
                case_editing_menu(&drList);

                // The temporary list is released after the editing process ends.
                delete_principal_list(&drList);
            } else {
                printf("*Error*: can't modify the file\n");
            }
            break;

        case 4:
            // Load doctors into memory, create appointments in the sublists,
            // and then generate the binary appointments file.
            read_doctors_file_create_temp_list(&drList);
            if(drList != NULL) {
                do {
                    create_new_appointment(&drList);
                    create_appointment_binary_file(drList);

                    do {
                        printf("(1) Continue adding new patients\n(0) Finish\n");
                        op = read_int();

                        if(op != 1 && op != 0)
                            printf("Invalid option\n");

                    } while(op != 1 && op != 0);

                } while(op != 0);
            } else {
                printf("*Error*: can't create the file appointment.dat\n");
            }

            delete_principal_list(&drList);
            break;

        case 5:
            show_appointment_file();
            break;

        case 6:
            // Edit scheduled appointments and update the binary file afterward.
            editing_appointment_menu(&drList);
            break;

        case 7:
            // Build the emergency queue in memory and then write it to the binary file.
            add_emergency(&HQ);
            create_emergency_file(&HQ);
            break;

        case 8:
            show_emergency();
            break;

        case 9:
            // Append new emergency records directly to the binary file.
            append_emergency_file();
            break;

        case 10:
            // Remove an emergency record by rebuilding the queue
            // and then rewriting the binary file.
            delete_emergency(&HQ);
            overwrite_emergency_file(&HQ);
            break;

        default:
            if(option != 0)
                printf("Invalid option\n");
        }

        delete_principal_list(&drList);

    } while(option != 0);
}
