#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../includes/doctor.h"
#include "../includes/appointment.h"
#include "../includes/emergency.h"
#include "../includes/system.h"

/// Patient-related functions.
/*
* Creates a new appointment and inserts it into the corresponding doctor's sublist.
*
* This function creates a new patient appointment node, assigns a unique
* appointment ID, and searches for doctors whose specialization matches
* the patient's requested specialization.
*
* Once a valid doctor is selected, the appointment is inserted into that
* doctor's sublist in ascending order by appointment ID.
*
* If no matching doctor is found, or the selected doctor is invalid,
* the new node is released from memory.
*/
void create_new_appointment(TDoctorList **L) {
    TDoctorList *aux;
    TPatientList *newNode, *subAux, *subAnt;
    int searchDr, doctorFound;

    doctorFound = 0;
    if(*L != NULL) {
        aux = *L;
        newNode = create_appointment_node();
        if(newNode) {
            // Assign the next available appointment ID.
            newNode->dataP.appointmentId = get_next_appointment_id(*L); // This function returns the next available appointment ID from all sublists.

            // Show the doctors that match the specialization requested by the patient.
            printf("\nThe following doctors have the specialization the patient is looking for\n");
            while(aux != NULL) {
                if(strcmp(newNode->dataP.whatSpecialization, aux->data.specialization) == 0) {
                    printf("Doctor ID: %d\n", aux->data.doctorId);
                    printf("Doctor name: %s\n", aux->data.name);
                    printf("---------------------------------------------\n");
                    doctorFound = 1;
                }
                aux = aux->next;
            }

            if(doctorFound == 1) {

                // Search for the selected doctor and store the doctor's name in the new node.
                printf("Enter the doctor's ID to schedule an appointment\n");
                searchDr = read_int();

                aux = *L;
                while(aux != NULL && aux->data.doctorId != searchDr) {
                    aux = aux->next;
                }

                if(aux != NULL) {
                    strcpy(newNode->dataP.drName, aux->data.name);

                    // Locate the doctor node that matches both the selected ID and specialization.
                    aux = *L;
                    while(aux != NULL && (aux->data.doctorId != searchDr || strcmp(newNode->dataP.whatSpecialization, aux->data.specialization) != 0)) {
                        aux = aux->next;
                    }

                    if(aux != NULL) { // Insert the appointment into the doctor's sublist.
                        if(aux->sub == NULL) {
                            aux->sub = newNode;
                        } else {
                            subAnt = NULL;
                            subAux = aux->sub;
                            while(subAux != NULL && subAux->dataP.appointmentId < newNode->dataP.appointmentId) {
                                subAnt = subAux;
                                subAux = subAux->next;
                            }

                            if(subAnt == NULL) {
                                aux->sub = newNode;
                                newNode->next = subAux;
                            } else {
                                subAnt->next = newNode;
                                newNode->next = subAux;
                            }
                        }
                    } else {
                        printf("Invalid doctor ID for that specialization\n");
                        free(newNode);
                    }
                } else {
                    printf("The doctor could not be found.\n");
                    free(newNode);
                }
            } else {
                printf("No doctors were found for that specialization\n");
                free(newNode);
            }

        } else {
            printf("Error: unable to add a new patient to the list\n");
        }
    } else {
        printf("The doctors list is empty\n");
    }

}

/*
* Creates and initializes a new appointment node.
*
* This function allocates memory for a new patient appointment node,
* fills its data structure using user input, and initializes its next
* pointer to NULL.
*
* Returns:
*     A pointer to the new appointment node, or NULL if memory allocation fails.
*/
TPatientList *create_appointment_node() {
    TPatientList *node = malloc(sizeof(TPatientList));
    int flag = 1;

    if(node) {
        node->dataP = fill_patient_data(flag);
        node->next = NULL;
    } else {
        printf("Error: memory allocation failed for patient node\n");
    }

    return node;
}


/*
* Collects and validates patient appointment data from user input.
*
* This function prompts the user to enter the patient's full name, age,
* phone number, appointment date, and optionally the requested specialization.
*
* The specialization field is only requested when specializationFlag is non-zero.
* This allows the function to be reused in different contexts, such as
* creating a new appointment or adding records directly to the file.
*
* The appointment date is validated by day, month, and year before confirmation.
*
* Returns:
*     A populated TPatientData structure with the entered information.
*/
TPatientData fill_patient_data(int specializationFlag) {
    TPatientData info;
    int confirmation;

    // Initialize the structure to avoid undefined values.
    memset(&info, 0, sizeof(info));

    // The appointment ID is assigned later by the caller.
    info.appointmentId = 0;

    do {
        printf("Enter patient full name\n");
        read_string_capitalizing(info.fullName, sizeof(info.fullName));

        do {
            printf("The patient name is: [%s].\n (1) Confirm the name\n(0) retry\n", info.fullName);
            confirmation = read_int();

            if(confirmation != 1 && confirmation != 0)
                printf("Invalid option\n");

        } while(confirmation != 1 && confirmation != 0);
    } while(confirmation != 1);

    printf("Enter the patient age\n");
    info.age = read_int();

    // Request specialization only when required by the current workflow.
    if(specializationFlag) {
        do {
            printf("Enter the specialization the patient is looking for\n");
            read_string_capitalizing(info.whatSpecialization, sizeof(info.whatSpecialization));

            do {
                printf("The specialization is: [%s].\n(1) Confirm\n(0) retry\n", info.whatSpecialization);
                confirmation = read_int();

                if(confirmation != 1 && confirmation != 0)
                    printf("Invalid option\n");

            } while(confirmation != 1 && confirmation != 0);
        } while(confirmation != 1);
    }

    do {
        printf("Enter phone number\n");
        read_string(info.phone, sizeof(info.phone));

        do {
            printf("The patient phone number is: [%s].\n (1) Confirm phone number\n(0) retry\n", info.phone);
            confirmation = read_int();

            if(confirmation != 1 && confirmation != 0)
                printf("Invalid option\n");

        } while(confirmation != 1 && confirmation != 0);
    } while(confirmation != 1);

    // Collect and validate the scheduled appointment date.
    do {
        do {
            printf("Enter appointment the date\n");
            printf("day: ");
            info.appointmentDate.day = read_int();

            if(info.appointmentDate.day < 1 || info.appointmentDate.day > 31)
                printf("Invalid day\n");
        } while(info.appointmentDate.day < 1 || info.appointmentDate.day > 31);

        do {
            printf("\nmonth:");
            info.appointmentDate.month = read_int();

            if(info.appointmentDate.month < 1 || info.appointmentDate.month > 12)
                printf("Invalid month\n");
        } while(info.appointmentDate.month < 1 || info.appointmentDate.month > 12);

        do {
            printf("\nyear:");
            info.appointmentDate.year = read_int();

            if(info.appointmentDate.year < 2026 || info.appointmentDate.year > 2027)
                printf("Appointment only available for 2026 and 2027\n");
        } while(info.appointmentDate.year < 2026 || info.appointmentDate.year > 2027);

        do {
            printf("The appointment day is: [%d/%d/%d].\n(1) Confirm appointment\n(0) retry\n", info.appointmentDate.day, info.appointmentDate.month, info.appointmentDate.year);
            confirmation = read_int();

            if(confirmation != 1 && confirmation != 0)
                printf("Invalid option\n");
        } while(confirmation != 1 && confirmation != 0);

    } while(confirmation != 1);

    strcpy(info.status, "Scheduled");

    return info;
}

/*
* Creates the appointments binary file from the doctors list and sublists.
*
* This function traverses the main doctors list and, for each doctor,
* traverses its appointment sublist.
*
* Every appointment record is written to "appointment.dat", rebuilding
* the binary file from the data currently stored in memory.
*/
void create_appointment_binary_file(TDoctorList *L) {
    FILE *arch;
    TDoctorList *aux;
    TPatientList *subAux;
    TPatientData subData;

    arch = fopen("./data/appointment.dat","wb");
    if(arch) {

        if(L != NULL) {

            // Traverse the doctors list and write every appointment from each sublist.
            aux = L;
            while(aux != NULL) {

                if(aux->sub != NULL) {
                    subAux = aux->sub;

                    while(subAux != NULL) {
                        subData = read_appointment_list(subAux);

                        // Write the current appointment record to the binary file.
                        fwrite(&subData, sizeof(TPatientData), 1, arch);

                        subAux = subAux->next;
                    }
                }

                aux = aux->next;
            }
        } else {
            printf("The doctors list is empty\n");
            printf("Returning to the main menu\n");
        }


        if(fclose(arch) != 0)
            printf("The file 'appointment.dat' couldn't be closed\n");
        else
            printf("The file 'appointment.dat' was closed successfully\n");
    } else {
        printf("The file 'appointment.dat' couldn't be created\n");
    }
}

/*
* Extracts appointment data from a patient node.
*
* This function copies all relevant fields from a patient list node
* into a TPatientData structure, which can then be written to a file.
*
* Returns:
*     A fully populated TPatientData structure.
*/
TPatientData read_appointment_list(TPatientList *subAux) {
    TPatientData infoP;

    // Copy all fields from the linked list node into a plain structure.
    infoP.appointmentId = subAux->dataP.appointmentId;
    infoP.age = subAux->dataP.age;
    infoP.appointmentDate.day = subAux->dataP.appointmentDate.day;
    infoP.appointmentDate.month = subAux->dataP.appointmentDate.month;
    infoP.appointmentDate.year = subAux->dataP.appointmentDate.year;
    strcpy(infoP.fullName, subAux->dataP.fullName);
    strcpy(infoP.phone, subAux->dataP.phone);
    strcpy(infoP.whatSpecialization, subAux->dataP.whatSpecialization);
    strcpy(infoP.drName, subAux->dataP.drName);
    strcpy(infoP.status, subAux->dataP.status);

    return infoP;
}

/*
* Displays all appointment records stored in the binary file.
*
* This function reads each record from "appointment.dat" and prints
* its contents in a readable format.
*
* The file is processed using fread(...) == 1 in the loop condition,
* which is safer and more reliable than using feof().
*/
void show_appointment_file() {
    FILE *arch;
    TPatientData infoP;

    arch = fopen("./data/appointment.dat", "rb");
    if(arch) {

        // Read and display each appointment record from the file.
        while(fread(&infoP, sizeof(TPatientData), 1, arch) == 1) {
            printf("Appointment ID: %d\n", infoP.appointmentId);
            printf("Patient name: %s\n", infoP.fullName);
            printf("Age: %d\n", infoP.age);
            printf("Date: %02d/%02d/%d\n", infoP.appointmentDate.day,
                   infoP.appointmentDate.month,
                   infoP.appointmentDate.year);
            printf("Phone: %s\n", infoP.phone);
            printf("Specialization: %s\n", infoP.whatSpecialization);
            printf("Doctor name: %s\n", infoP.drName);
            printf("Status: %s\n", infoP.status);
            printf("---------------------------\n");
        }


        if(fclose(arch) != 0)
            printf("The file 'appointment.dat' couldn't be closed\n");
        else
            printf("The file 'appointment.dat' was closed successfully\n");
    } else {
        printf("The file 'appointment.dat' couldn't be opened\n");
    }
}

/*
* Returns the next available appointment ID from all doctors' sublists.
*
* This function traverses the main doctors list and each doctor's
* appointment sublist to find the highest appointment ID currently
* stored in memory.
*
* Returns:
*     The next available appointment ID.
*/
int get_next_appointment_id(TDoctorList *L) {
    int newId;
    TDoctorList *aux;
    TPatientList *subAux;

    newId = 0;

    if(L != NULL) {
        aux = L;
        while(aux != NULL) {

            if(aux->sub != NULL) {
                subAux = aux->sub;

                while(subAux != NULL) {
                    if(newId < subAux->dataP.appointmentId)
                        newId = subAux->dataP.appointmentId;

                    subAux = subAux->next;
                }
            }

            aux = aux->next;
        }
    }

    return newId + 1;
}

// Displays the available options for editing appointments.
void editing_appointment_menu_msg() {
    printf("(1) Add a new appointment\n");
    printf("(2) Modify appointment\n");
    printf("(3) Delete an appointment\n");
    printf("(0) Exit to main menu\n");
}

/*
* Handles the appointment editing menu workflow.
*
* This function loads the doctors file into a temporary linked list,
* displays the available appointment operations, and executes the
* selected action.
*
* Supported operations include:
* - Adding a new appointment
* - Modifying an existing appointment
* - Deleting an appointment from the binary file
*
* The temporary list is released from memory when the menu ends.
*/
void editing_appointment_menu(TDoctorList **DL) {
    int option;

    // Load doctors into a temporary list to support appointment-related operations.
    read_doctors_file_create_temp_list(DL);
    if(*DL != NULL) {

        printf("Welcome to the editing patient appointment menu\n");
        printf("Please select one of the following options\n");
        do {
            editing_appointment_menu_msg();
            option = read_int();

            switch(option) {
            case 1:
                add_new_appointment_to_file(DL);
                break;
            case 2:
                modify_appointment_file(*DL);
                break;
            case 3:
                // Delete the selected appointment by rebuilding the binary file without that record.
                read_appointment_file();
                recreate_appointment_file();
                break;
            default:
                if(option != 0)
                    printf("Invalid option\n");
                break;
            }

        } while(option != 0);

        delete_principal_list(DL);
    } else {
        printf("The temporary doctors list couldn´t be created\n");
    }


}

/*
* Returns the last appointment ID stored in the binary file.
*
* This function reads all records from "appointment.dat" and keeps
* the ID of the last appointment found.
*
* If the file is empty or no records are found, the function returns 0.
*/
int last_appointment_id() {
    FILE *readArch;
    TPatientData infoDat;
    int lastId;

    lastId = 0;
    readArch = fopen("./data/appointment.dat", "rb");
    if(readArch) {
        while(fread(&infoDat, sizeof(TPatientData), 1, readArch) == 1) {
            lastId = infoDat.appointmentId;
        }

        if(fclose(readArch) != 0) {
            printf("The file 'appointment.dat' couldn't be closed\n");
        }
    } else {
        printf("The file 'appointment.dat' couldn't be opened for reading\n");
    }

    return lastId;
}

/*
* Appends a new appointment record directly to the binary file.
*
* This function asks for the requested specialization, displays all doctors
* that match it, and lets the user select one by ID.
*
* Then it collects the patient data, assigns a new appointment ID,
* completes the doctor and specialization fields, and writes the record
* to the end of "appointment.dat".
*/
void add_new_appointment_to_file(TDoctorList **L) {
    FILE *arch;
    TDoctorList *aux;
    TPatientData info;
    char speciality[MAX_CHAR_ESP];
    int id, drID, doctorFound, sFlag;

    sFlag = doctorFound = 0;

    arch = fopen("./data/appointment.dat","ab");
    if(arch) {

        // Ask for the specialization requested by the patient.
        printf("Enter the specialization search by the patient\n");
        read_string_capitalizing(speciality, sizeof(speciality));

        printf("Showing available doctors\n");
        aux = *L;
        while(aux != NULL) {
            if(strcmp(aux->data.specialization, speciality) == 0) {
                printf("Doctor ID: %d\n", aux->data.doctorId);
                printf("Doctor name: %s\n", aux->data.name);
                printf("---------------------------------------------\n");
                doctorFound = 1; // flag ---> At least one doctor matches the specialization.
            }
            aux = aux->next;
        }

        if(doctorFound) {
            printf("\nEnter doctor ID\n");
            drID = read_int();

            id = last_appointment_id();
            info = fill_patient_data(sFlag);
            info.appointmentId = ++id;
            strcpy(info.whatSpecialization, speciality);

            aux = *L; // Reset the pointer to the beginning of the doctors list.
            while(aux != NULL && aux->data.doctorId != drID) {
                aux = aux->next;
            }

            if(aux != NULL) { // The selected doctor was found in the list.
                strcpy(info.drName, aux->data.name);
                fwrite(&info, sizeof(TPatientData), 1, arch);
            } else {
                printf("Doctor is not on the file or the ID is incorrect\n");
            }

        } else {
            printf("The specialization is not available in the system\n");
        }

        if(fclose(arch) != 0)
            printf("The file 'appointment.dat' couldn't be closed\n");
    } else {
        printf("The file 'appointment.dat' couldn't be opened\n");
    }

}


// Displays the available appointment fields that can be modified.
void message_editing_appointment() {
    printf("Select one of the following patient fields to modify\n");
    printf("(1) Phone number\n");
    printf("(2) Search specialization\n");
    printf("(3) Patient age\n");
    printf("(4) Appointment date\n");
    printf("(0) Exit\n");
}

/*
* Modifies a specific appointment record directly in the binary file.
*
* This function searches for an appointment by ID in "appointment.dat".
* Once the record is found, the user can modify selected fields such as:
* - Phone number
* - Requested specialization
* - Patient age
* - Appointment date
*
* After the selected field is updated, the file pointer is repositioned
* to the beginning of the current record using fseek, and the modified
* structure is written back to the file.
*/
void modify_appointment_file(TDoctorList *L) {
    FILE *arch;
    TDoctorList *aux;
    int searchId, op, confirmation;
    TPatientData info;

    arch = fopen("./data/appointment.dat","r+b");
    if(arch) {
        printf("Enter appointment ID\n");
        searchId = read_int();

        // Search for the appointment record by ID.
        while(fread(&info, sizeof(TPatientData), 1, arch) == 1) {

            if(info.appointmentId == searchId) {

                message_editing_appointment();
                op = read_int();

                switch(op) {
                case 1: // Modify phone number.
                    do {
                        printf("Enter phone number\n");
                        read_string(info.phone, sizeof(info.phone));

                        do {
                            printf("The patient phone number is: [%s].\n (1) Confirm phone number\n(0) retry\n", info.phone);
                            confirmation = read_int();

                            if(confirmation != 1 && confirmation != 0)
                                printf("Invalid option\n");

                        } while(confirmation != 1 && confirmation != 0);
                    } while(confirmation != 1);

                    break;
                case 2: // Modify requested specialization.
                    if(L != NULL) {
                        option_two(&info, L);
                    } else {
                        printf("Doctors list is empty\n");
                    }

                    break;
                case 3: // Modify patient age.
                    do {
                        printf("Enter patient age\n");
                        info.age = read_int();

                        do {
                            printf("The age of the patient is: [%d].\n(1) Confirm\n(0) Retry\n", info.age);
                            confirmation = read_int();

                            if(confirmation != 1 && confirmation != 0)
                                printf("Invalid option\n");

                        } while(confirmation != 1 && confirmation != 0);
                    } while(confirmation != 1);

                    break;
                case 4: // Modify appointment date.
                    do {
                        printf("Enter appointment the date\n");
                        printf("day: ");
                        info.appointmentDate.day = read_int();

                        printf("\nmonth:");
                        info.appointmentDate.month = read_int();

                        printf("\nyear:");
                        info.appointmentDate.year = read_int();

                        do {
                            printf("The appointment day is: [%d/%d/%d].\n(1) Confirm appointment\n(0) retry\n", info.appointmentDate.day, info.appointmentDate.month, info.appointmentDate.year);
                            confirmation = read_int();

                            if(confirmation != 1 && confirmation != 0)
                                printf("Invalid option\n");

                        } while(confirmation != 1 && confirmation != 0);
                    } while(confirmation != 1);

                    break;
                default:
                    printf("Invalid option\n");
                    break;
                }

                // Move the file pointer back to the current record position
                // and overwrite it with the updated data.
                fseek(arch, -sizeof(TPatientData), SEEK_CUR);
                fwrite(&info, sizeof(TPatientData), 1, arch);
                break; // Stop reading after updating the selected record.
            }
        }

        if(fclose(arch) != 0)
            printf("The file 'appointment.dat' couldn't be closed\n");
    } else {
        printf("The file 'appointment.dat' couldn't be opened\n");
    }
}

/*
* Modifies the requested specialization of an appointment and updates the assigned doctor.
*
* This function asks the user for a new specialization, displays all doctors
* that match it, and allows the user to select a doctor by ID.
*
* If no doctors are found for the new specialization, the previous specialization
* is restored and the appointment remains unchanged.
*/
void option_two(TPatientData *info, TDoctorList *L) {
    TDoctorList *aux;
    int confirmation, drFound, doctorID;
    char backUp[MAX_CHAR_ESP];

    drFound = 0;

    do {
        strcpy(backUp, info->whatSpecialization);

        printf("Enter the specialization the patient is looking for\n");
        read_string(info->whatSpecialization, sizeof(info->whatSpecialization));

        do {
            printf("The specialization is: [%s].\n(1) Confirm\n(0) retry\n", info->whatSpecialization);
            confirmation = read_int();

            if(confirmation != 1 && confirmation != 0)
                printf("Invalid option\n");

        } while(confirmation != 1 && confirmation != 0);
    } while(confirmation != 1);

    // Show all doctors that match the new specialization.
    aux = L;
    while(aux != NULL) {
        if(strcmp(aux->data.specialization, info->whatSpecialization) == 0) {
            printf("Doctor ID: %d\n", aux->data.doctorId);
            printf("Doctor name: %s\n", aux->data.name);
            printf("---------------------------------------------\n");
            drFound = 1; // flag --> At least one doctor matches the specialization.
        }
        aux = aux->next;
    }

    if(drFound) { // Proceed only if at least one matching doctor was found.
        do {
            printf("Enter the doctor ID\n(0) To exit\n");
            doctorID = read_int();

            if(doctorID != 0) {
                aux = L; // Reset the pointer to the beginning of the doctors list.
                while(aux != NULL && (aux->data.doctorId != doctorID || strcmp(info->whatSpecialization, aux->data.specialization) != 0)) {
                    aux = aux->next;
                }

                if(aux != NULL) { // Valid doctor found.
                    strcpy(info->drName, aux->data.name); // Update the assigned doctor name.
                } else {
                    printf("Doctor ID not found\nEnter the correct ID or enter (0) to exit\n");
                }
            } else {
                printf("Exit\n");
            }

        } while(aux == NULL && doctorID != 0);
    } else {
        printf("No doctors were found for that specialization\n");
        printf("Can't change the specialization that the patient is looking for\nYou will have to cancel the appointment.\n");
        strcpy(info->whatSpecialization, backUp);  // Restore the previous specialization.
    }

}

/*
* Releases all nodes from an appointment sublist.
*
* This function traverses the sublist and frees each node,
* leaving the sublist empty.
*/
void delete_subList(TPatientList **subAux) {
    TPatientList *act;
    act = *subAux;

    while(act != NULL) {
        act = act->next;
        free(*subAux);
        *subAux = act;
    }
}

/*
* Creates a temporary file excluding the appointment selected for deletion.
*
* This function reads all records from "appointment.dat" and writes them
* into "temp.dat", skipping the appointment ID chosen by the user.
*
* The temporary file is later used to rebuild the original file
* without the deleted record.
*/
void read_appointment_file() {
    FILE *original, *temp;
    TPatientData info;
    int searchId;

    original = fopen("./data/appointment.dat", "rb");
    if(original) {
        temp = fopen("./data/temp.dat", "wb");
        if(temp) {
            printf("Enter appointment ID to delete\n");
            searchId = read_int();

            // Copy all appointments except the one selected for deletion.
            while(fread(&info, sizeof(TPatientData), 1, original) == 1) {
                if(info.appointmentId != searchId) {
                    fwrite(&info, sizeof(TPatientData), 1, temp);
                } else {
                    printf("Appointment deleted\n");
                }
            }

            if(fclose(temp) != 0)
                printf("The file 'temp.dat' couldn't be closed\n");
        } else {
            printf("The file 'temp.dat' couldn't be opened\n");
        }

        if(fclose(original) != 0)
            printf("The file 'appointment.dat' couldn't be closed\n");
    } else {
        printf("The file 'appointment.dat' couldn't be opened\n");
    }
}

/*
* Rebuilds the appointments binary file from the temporary file.
*
* This function reads all records from "temp.dat" and writes them back
* to "appointment.dat", effectively recreating the original file
* without the deleted appointment.
*
* The temporary file is removed after the process is completed.
*/
void recreate_appointment_file() {
    FILE *original, *temp;
    TPatientData info;

    temp = fopen("./data/temp.dat", "rb");
    if(temp) {
        original = fopen("./data/appointment.dat", "wb");
        if(original) {

            // Copy all remaining appointment records back to the original file.
            while(fread(&info, sizeof(TPatientData), 1, temp) == 1) {
                fwrite(&info, sizeof(TPatientData), 1, original);
            }

            if(fclose(original) != 0)
                printf("The file 'appointment.dat' couldn't be closed\n");
        } else {
            printf("The file 'appointment.dat' couldn't be opened\n");
        }

        if(fclose(temp) != 0)
            printf("The file 'temp.dat' couldn't be closed\n");

    } else {
        printf("The file 'temp.dat' couldn't be opened\n");
    }
    // Remove the temporary file after rebuilding the original file.
    remove("./data/temp.dat");
}
