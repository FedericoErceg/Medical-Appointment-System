#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../includes/doctor.h"
#include "../includes/appointment.h"
#include "../includes/emergency.h"
#include "../includes/system.h"

/*
* Creates and initializes the doctors CSV file.
*
* This function allows the user to enter multiple doctors from the console.
* Each doctor is assigned an incremental ID starting from 1, and all data
* is written to a CSV file ("doctors.csv").
*
* The file is overwritten each time the function is executed.
*/
void create_doctor_file() {
    FILE *arch;
    TDoctorData infoDr;
    int option, nextDoctorId;

    nextDoctorId = 1;
    arch = fopen("./data/doctors.csv", "w");
    if(arch) {
        fprintf(arch, "Id,Full Name,Specialty,License Number,Phone,Email\n");
        do {
            infoDr = enter_doctor_data();

            infoDr.doctorId = nextDoctorId;
            nextDoctorId++;

            fprintf(arch, "%d,%s,%s,%s,%s,%s\n", infoDr.doctorId,
                    infoDr.name,
                    infoDr.specialization,
                    infoDr.licenseNumber,
                    infoDr.phoneNumber,
                    infoDr.email);

            do {
                printf("(1) Enter another doctor\n(0) Finish\n");
                option = read_int();

                if(option != 1 && option != 0)
                    printf("Invalid option\n");
            } while(option != 1 && option != 0);

        } while(option != 0);

        if(fclose(arch) != 0)
            printf("The file 'doctors.csv' couldn't be closed\n");
        else
            printf("The file 'doctors.csv' was closed successfully\n");
    } else {
        printf("The file 'doctors.csv' couldn't be opened\n");
    }
}

/*
* Prompts the user to enter doctor data with validation.
*
* Each field is entered through the console and validated using a confirmation loop,
* allowing the user to review and re-enter the information if necessary.
*
* The collected data is stored in a TDoctorData structure, which is initialized
* before use to avoid undefined values.
*
* Returns:
*     A fully populated and validated TDoctorData structure.
*/
TDoctorData enter_doctor_data() {
    TDoctorData info;
    int op;

    memset(&info, 0, sizeof(info));
    do {
        printf("Enter doctor's full name\n");
        read_string_capitalizing(info.name, sizeof(info.name));

        do {
            printf("The doctor's name is: [%s].\n(1) Confirm\n(0) Try again\n", info.name);
            op = read_int();

            if(op != 1 && op != 0)
                printf("Invalid option\n");
        } while(op != 1 && op != 0);
    } while(op != 1);

    do {
        printf("Enter doctor's specialization\n");
        read_string(info.specialization, sizeof(info.specialization));

        do {
            printf("The specialization is: [%s].\n(1) Confirm\n(0) Try again\n", info.specialization);
            op = read_int();

            if(op != 1 && op != 0)
                printf("Invalid option\n");
        } while(op != 1 && op != 0);
    } while(op != 1);

    do {
        printf("Enter doctor's license number\n");
        read_string(info.licenseNumber, sizeof(info.licenseNumber));

        do {
            printf("The license number is: [%s].\n(1) Confirm\n(0) Try again\n", info.licenseNumber);
            op = read_int();

            if(op != 1 && op != 0)
                printf("Invalid option\n");
        } while(op != 1 && op != 0);
    } while(op != 1);

    do {
        printf("Enter doctor's phone number\n");
        read_string(info.phoneNumber, sizeof(info.phoneNumber));

        do {
            printf("The phone number is: [%s].\n(1) Confirm\n(0) Try again\n", info.phoneNumber);
            op = read_int();

            if(op != 1 && op != 0)
                printf("Invalid option\n");
        } while(op != 1 && op != 0);
    } while(op != 1);

    do {
        printf("Enter doctor's email\n");
        read_string(info.email, sizeof(info.email));

        do {
            printf("The email is: [%s].\n(1) Confirm\n(0) Try again\n", info.email);
            op = read_int();

            if(op != 1 && op != 0)
                printf("Invalid option\n");
        } while(op != 1 && op != 0);
    } while(op != 1);

    return info;
}

/*
* Displays all doctors stored in the CSV file.
*
* This function reads the "doctors.csv" file, skips the header line,
* and then parses each record using formatted input.
*
* Each doctor's information is printed in a readable format.
* Field width specifiers are used in fscanf to prevent buffer overflow.
*/
void show_doctors_file() {
    FILE *arch;
    int id;
    char drName[MAX_CHAR_NAME], drSpe[MAX_CHAR_ESP], drLicN[MAX_CHAR_LICENCE], drPhone[MAX_CHAR_PHONE], drEmail[MAX_CHAR_EMAIL];
    char header[200];

    arch = fopen("./data/doctors.csv", "r");
    if(arch) {
        fgets(header, sizeof(header), arch);
        while(fscanf(arch, "%d,%33[^,],%20[^,],%20[^,],%18[^,],%40[^\n]", &id, drName, drSpe, drLicN, drPhone, drEmail) == 6) {
            printf("ID: %d\n", id);
            printf("Doctor name: %s\n", drName);
            printf("Doctor specialization: %s\n", drSpe);
            printf("Doctor license number: %s\n", drLicN);
            printf("Doctor phone number: %s\n", drPhone);
            printf("Doctor email: %s\n", drEmail);
            printf("-----------------------------\n");
        }


        if(fclose(arch) != 0)
            printf("The file 'doctors.csv' couldn't be closed\n");
        else
            printf("The file 'doctors.csv' was closed successfully\n");
    } else {
        printf("The file 'doctors.csv' couldn't be opened\n");
    }
}

/*
* Reads the doctors CSV file and builds a temporary linked list in memory.
*
* This function opens "doctors.csv", skips the header line, reads each doctor
* record, stores the data in a temporary TDoctorData structure, and inserts
* each node into the linked list.
*
* The temporary list is used to edit doctor records in memory before rewriting
* the file.
*/
void read_doctors_file_create_temp_list(TDoctorList **L) {
    FILE *arch;
    TDoctorData drInfo;
    int id;
    char drName[MAX_CHAR_NAME], drSpe[MAX_CHAR_ESP], drLicN[MAX_CHAR_LICENCE], drPhone[MAX_CHAR_PHONE], drEmail[MAX_CHAR_EMAIL];
    char header[200];

    arch = fopen("./data/doctors.csv", "r");
    if(arch) {
        fgets(header, sizeof(header), arch); //Read CSV header field for skiped.
        while(fscanf(arch, "%d,%33[^,],%20[^,],%20[^,],%18[^,],%40[^\n]", &id, drName, drSpe, drLicN, drPhone, drEmail) == 6) {
            drInfo.doctorId = id;
            strcpy(drInfo.name, drName);
            strcpy(drInfo.specialization, drSpe);
            strcpy(drInfo.licenseNumber, drLicN);
            strcpy(drInfo.phoneNumber, drPhone);
            strcpy(drInfo.email, drEmail);

            locate_the_nodes(L,drInfo); // Create the temporary list used to modify the file.
        }


        if(fclose(arch) != 0)
            printf("The file 'doctors.csv' couldn't be closed\n");
        else
            printf("The file 'doctors.csv' was closed successfully\n");
    } else {
        printf("The file 'doctors.csv' couldn't be opened\n");
    }
}

/*
* Inserts a doctor node into the linked list in ascending order by doctor ID.
*
* This function creates a new node using the provided doctor data and inserts it
* into the list while maintaining the order based on doctorId.
*
* If the list is empty, the new node becomes the first element.
* Otherwise, the node is inserted in its correct position.
*/
void locate_the_nodes(TDoctorList **L, TDoctorData drData) {
    TDoctorList *tempNode, *act, *prev;

    tempNode = create_doctor_node(drData);
    if(tempNode) {

        if(*L == NULL) {
            *L = tempNode;
        } else {
            prev = NULL;
            act = *L;

            while(act != NULL && act->data.doctorId < tempNode->data.doctorId) {
                prev = act;
                act = act->next;
            }

            if(prev == NULL) {
                tempNode->next = *L;
                *L = tempNode;
            } else {
                prev->next = tempNode;
                tempNode->next = act;
            }
        }
    } else {
        printf("Error: unable to add a new doctor to the list\n");
    }
}


/*
* Creates and initializes a new doctor node.
*
* This function allocates memory for a new TDoctorList node and initializes
* its fields with the provided doctor data.
*
* The next and sub pointers are set to NULL.
*
* Returns:
*     A pointer to the newly created node, or NULL if memory allocation fails.
*/
TDoctorList *create_doctor_node(TDoctorData info) {
    TDoctorList *node = malloc(sizeof(TDoctorList));

    if(node) {
        node->data = info;
        node->next = NULL;
        node->sub = NULL;
    } else {
        printf("Error: memory allocation failed for doctors node\n");
    }

    return node;
}

/*
* Displays and handles the doctor editing menu.
*
* This menu allows the user to:
* - Modify an existing doctor
* - Add a new doctor
* - Delete a doctor
*
* All changes are applied to a temporary list in memory and then written
* back to the CSV file when the user exits the menu.
*/

// Displays the available options for editing doctors.
void message_editing_menu() {
    printf("(1) Edit doctor from the file\n");
    printf("(2) Add doctor to the file\n");
    printf("(3) Delete a doctor from the file\n");
    printf("(0) Exit editing menu\n");
}

// Handles user input for the editing menu and executes the selected operation.
void case_editing_menu(TDoctorList **L) {
    int option;

    do {
        message_editing_menu();
        option = read_int();

        switch(option) {
        case 1:
            modify_the_temporary_list(L);
            break;
        case 2:
            add_doctor(L);
            break;
        case 3:
            delete_doctor(L);
            break;
        default:
            if(option != 0)
                printf("Invalid option\n");
            break;
        }

    } while(option != 0);
    // Persist all changes made in memory to the file.
    replace_doctors_file(*L);
}

///modify
// Displays the available fields that can be modified.
void message_temporary_list() {
    printf("Modify menu\nChoose one of the following options\n");
    printf("(1) Name\n");
    printf("(2) Specialization\n");
    printf("(3) License number\n");
    printf("(4) Phone number\n");
    printf("(5) Email\n");
}

/*
* Modifies doctor data within the temporary linked list.
*
* This function allows the user to search for a doctor by ID and update
* specific fields such as name, specialization, license number, phone,
* or email.
*
* Each modification is validated through a confirmation loop before being applied.
* Changes are made directly in memory and later persisted to the file.
*/
void modify_the_temporary_list(TDoctorList **L) {
    int searchId, option, choice;
    TDoctorList *aux;
    char newName[MAX_CHAR_NAME], newSpecialization[MAX_CHAR_ESP], newLicenseNumber[MAX_CHAR_LICENCE];
    char newPhoneNumber[MAX_CHAR_PHONE], newEmail[MAX_CHAR_EMAIL];

    if(*L != NULL) {
        do {
            aux = *L;

            printf("Enter doctor ID\n");
            searchId = read_int();

            while(aux != NULL && aux->data.doctorId != searchId) {
                aux = aux->next;
            }

            if(aux != NULL) {
                message_temporary_list();
                choice = read_int();

                switch(choice) {
                case 1:
                    do {
                        printf("Enter name\n");
                        read_string_capitalizing(newName, sizeof(newName));

                        do {
                            printf("The new name is: [%s]\n(1) Confirm\n(0) Retry\n", newName);
                            option = read_int();

                            if(option != 1 && option != 0)
                                printf("Invalid option\n");
                        } while(option != 1 && option != 0);
                    } while(option != 1);
                    strcpy(aux->data.name, newName);

                    break;
                case 2:
                    do {
                        printf("Enter specialization\n");
                        read_string_capitalizing(newSpecialization, sizeof(newSpecialization));

                        do {
                            printf("The new specialization is: [%s]\n(1) Confirm\n(0) Retry\n", newSpecialization);
                            option = read_int();

                            if(option != 1 && option != 0)
                                printf("Invalid option\n");
                        } while(option != 1 && option != 0);
                    } while(option != 1);
                    strcpy(aux->data.specialization, newSpecialization);

                    break;
                case 3:
                    do {
                        printf("Enter license number\n");
                        read_string_capitalizing(newLicenseNumber, sizeof(newLicenseNumber));

                        do {
                            printf("The new license number is: [%s]\n(1) Confirm\n(0) Retry\n", newLicenseNumber);
                            option = read_int();

                            if(option != 1 && option != 0)
                                printf("Invalid option\n");
                        } while(option != 1 && option != 0);
                    } while(option != 1);
                    strcpy(aux->data.licenseNumber, newLicenseNumber);

                    break;
                case 4:
                    do {
                        printf("Enter phone number\n");
                        read_string(newPhoneNumber, sizeof(newPhoneNumber));

                        do {
                            printf("The new phone number is: [%s]\n(1) Confirm\n(0) Retry\n", newPhoneNumber);
                            option = read_int();

                            if(option != 1 && option != 0)
                                printf("Invalid option\n");
                        } while(option != 1 && option != 0);
                    } while(option != 1);
                    strcpy(aux->data.phoneNumber, newPhoneNumber);

                    break;
                case 5:
                    do {
                        printf("Enter email\n");
                        read_string(newEmail, sizeof(newEmail));

                        do {
                            printf("The new email is: [%s]\n(1) Confirm\n(0) Retry\n", newEmail);
                            option = read_int();

                            if(option != 1 && option != 0)
                                printf("Invalid option\n");
                        } while(option != 1 && option != 0);
                    } while(option != 1);
                    strcpy(aux->data.email, newEmail);

                    break;
                default:
                    printf("Invalid option\n");
                    break;
                }
            } else {
                printf("The ID [%d] is not in the file\n", searchId);
            }

            do {
                printf("(1) Continue editing\n(0) Exit\n");
                option = read_int();

                if(option != 1 && option != 0)
                    printf("Invalid option\n");

            } while(option != 1 && option != 0);

        } while(option != 0);

    } else {
        printf("*Error*: The temporary list could not be created");
    }

}

/*
* Adds one or more doctors to the temporary linked list.
*
* This function prompts the user to enter doctor data, assigns a new
* incremental ID, and inserts the doctor into the list in the correct order.
*
* The process can be repeated until the user chooses to exit.
*/
void add_doctor(TDoctorList **L) {
    TDoctorData drInfo;
    int option;

    do {
        drInfo = enter_doctor_data();
        drInfo.doctorId = add_new_id(*L);

        locate_the_nodes(L, drInfo);

        do {
            printf("(1) Continue adding\n(0) Exit\n");
            option = read_int();

            if(option != 1 && option != 0)
                printf("Invalid option\n");
        } while(option != 1 && option != 0);

    } while(option != 0);

}

/*
* Returns the next available doctor ID.
*
* If the list is empty, the function returns 1, since the first doctor
* inserted into the system must start with ID 1.
*
* Otherwise, the function returns the last doctor's ID plus one.
*/
int add_new_id(TDoctorList *L) {
    int id;
    TDoctorList *aux;

    if(L != NULL) {
        aux = L;
        while(aux->next != NULL) {
            aux = aux->next;
        }

        id = aux->data.doctorId + 1;

    } else {
        return 1;
    }

    return id;
}

/*
* Deletes a doctor from the temporary linked list by ID.
*
* This function searches for a doctor node by its ID and removes it
* from the list if found.
*
* The deletion is performed in memory, and the file is updated later
* when the temporary list is written back to the CSV file.
*/
void delete_doctor(TDoctorList **L) {
    int searchId;
    TDoctorList *prev, *target;


    if(*L != NULL) {
        target = *L;
        prev = NULL;

        printf("Enter doctor ID to delete\n");
        searchId = read_int();

        while(target != NULL && target->data.doctorId != searchId) {
            prev = target;
            target = target->next;
        }

        if(prev == NULL && target != NULL) {
            *L = target->next;
            free(target);
        } else if(prev != NULL && target != NULL) {
            prev->next = target->next;
            free(target);
        } else {
            printf("Doctor ID [%d] not found\n", searchId);
        }

    } else {
        printf("The list is empty\n");
    }
}

/*
* Rewrites the doctors CSV file using the temporary linked list.
*
* This function overwrites "doctors.csv" with the current contents of
* the temporary list stored in memory.
*
* A new header line is written first, followed by all doctor records.
*/
void replace_doctors_file(TDoctorList *L) {
    FILE *arch;
    TDoctorData infoDr;
    TDoctorList *aux;

    if(L != NULL) {
        arch = fopen("./data/doctors.csv", "w");
        if(arch) {
            aux = L;
            fprintf(arch, "Id,Full Name,Specialty,License Number,Phone,Email\n"); // Add header to the file.
            while(aux != NULL) {
                infoDr = aux->data;

                fprintf(arch, "%d,%s,%s,%s,%s,%s\n", infoDr.doctorId,
                        infoDr.name,
                        infoDr.specialization,
                        infoDr.licenseNumber,
                        infoDr.phoneNumber,
                        infoDr.email);

                aux = aux->next;
            }

            if(fclose(arch) != 0)
                printf("The file 'doctors.csv' couldn't be closed\n");
            else
                printf("The file 'doctors.csv' was closed successfully\n");
        } else {
            printf("The file 'doctors.csv' couldn't be opened\n");
        }
    } else {
        printf("No temporary list was found to overwrite the file\n");
    }
}

// Delete full list.
void delete_principal_list(TDoctorList **L) {
    TDoctorList *target, *aux;
    TPatientList *subAux;
    if(*L != NULL) {
        aux = *L;
        while(aux != NULL) {
            target = aux;
            aux = aux->next;
            *L = aux;

            if(target->sub != NULL) {
                subAux = target->sub;
                delete_subList(&subAux); // This function is implemented in appointment.c.
            }

            free(target);

        }

    }
}
