#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../includes/doctor.h"
#include "../includes/appointment.h"
#include "../includes/emergency.h"
#include "../includes/system.h"

/*
* Basic queue operations for managing emergency cases in memory.
*
* This queue is implemented with a header structure that stores
* pointers to the first and last nodes, allowing efficient insertion
* at the end and removal from the front.
*/
void init_emergency_queue(TQueueHeader *Q) {
    Q->first = NULL;
    Q->last = NULL;
}

// Returns 1 if the emergency queue is empty, otherwise returns 0.
int is_emergency_queue_empty(TQueueHeader Q) {
    return Q.first == NULL && Q.last == NULL;
}

/*
* Inserts a new emergency case at the end of the queue.
*
* If the queue is empty, the new node becomes both the first
* and last element. Otherwise, it is linked at the end of the queue.
*/
void enqueue_emergency(TQueueHeader *Q, TEmergencyData infoE) {
    TEmergencyNode *newNode;
    newNode = create_emergency_node(infoE);
    if(newNode) {
        if(is_emergency_queue_empty(*Q)) {
            Q->first = newNode;
            Q->last = newNode;
        } else {
            Q->last->next = newNode;
            Q->last = newNode;
        }
    } else {
        printf("Error: unable to add a new emergency to the queue\n");
    }
}

/*
* Creates and initializes a new emergency queue node.
*
* The node stores the provided emergency data and its next
* pointer is initialized to NULL.
*
* Returns:
*     A pointer to the new node, or NULL if memory allocation fails.
*/
TEmergencyNode *create_emergency_node(TEmergencyData info) {
    TEmergencyNode *node = malloc(sizeof(TEmergencyNode));
    if(node) {
        node->data = info;
        node->next = NULL;
    } else {
        printf("Error: memory allocation failed for emergency node\n");
    }
    return node;
}

/*
* Removes and returns the first emergency case from the queue.
*
* If the queue is not empty, the first node is removed and its data
* is returned. If the removed node was the only element, the queue's
* last pointer is also updated to NULL.
*
* If the queue is empty, the function returns a zero-initialized
* TEmergencyData structure.
*/
TEmergencyData dequeue_emergency(TQueueHeader *Q) {
    TEmergencyData info;
    TEmergencyNode *target;

    memset(&info, 0, sizeof(info)); // Initialize the structure in case the queue is empty.

    if(!is_emergency_queue_empty(*Q)) {
        target = Q->first;
        info = target->data;

        if(Q->first == Q->last)
            Q->last = NULL;

        Q->first = target->next;
        free(target);
    }

    return info;
}

/*
* Adds one or more emergency cases to the queue.
*
* This function repeatedly collects emergency data from the user,
* assigns a sequential emergency ID, and enqueues the new case
* into the emergency queue.
*
* The process continues until the user chooses to return
* to the emergency menu.
*/
void add_emergency(TQueueHeader *Q) {
    TEmergencyData infoQueue;
    int option, newId;

    newId = 1;
    do {
        infoQueue = charge_emergency_data();
        infoQueue.idEm = newId;
        newId++;

        enqueue_emergency(Q, infoQueue);

        do {
            printf("(1) Add new emergency\n(0) Exit to emergency menu\n");
            option = read_int();

            if(option != 1 && option != 0)
                printf("Invalid option\n");

        } while(option != 1 && option != 0);
    } while(option != 0);

}

/*
* Collects and validates emergency patient data from user input.
*
* This function prompts the user to enter the patient's name, age,
* motive, phone number, and priority level.
*
* Fields that require confirmation are validated through confirmation loops
* before being stored in the TEmergencyData structure.
*
* Returns:
*     A populated TEmergencyData structure with the entered information.
*/
TEmergencyData charge_emergency_data() {
    TEmergencyData info;
    int confirmation, option;

    memset(&info, 0, sizeof(info));

    do {
        printf("Enter patient full name\n");
        read_string_capitalizing(info.name, sizeof(info.name));

        do {
            printf("The patient name is: [%s].\n(1) Confirm the name\n(0) retry\n", info.name);
            confirmation = read_int();

            if(confirmation != 1 && confirmation != 0)
                printf("Invalid option\n");

        } while(confirmation != 1 && confirmation != 0);
    } while(confirmation != 1);

    printf("Enter the patient age\n");
    info.age = read_int();

    printf("Enter the motive\n");
    read_string(info.motive, sizeof(info.motive));

    do {
        printf("Enter phone number\n");
        read_string(info.phone, sizeof(info.phone));

        do {
            printf("The patient phone number is: [%s].\n(1) Confirm phone number\n(0) retry\n", info.phone);
            confirmation = read_int();

            if(confirmation != 1 && confirmation != 0)
                printf("Invalid option\n");

        } while(confirmation != 1 && confirmation != 0);
    } while(confirmation != 1);

    // Validate and assign the emergency priority level.
    do {
        printf("Priority\n");
        printf("(1) High\n(2) Medium\n(3) Low\n");
        option = read_int();

        switch(option) {
        case 1:
            info.priority = 1;
            break;
        case 2:
            info.priority = 2;
            break;
        case 3:
            info.priority = 3;
            break;
        default:
            printf("Invalid option\n");
        }
    } while(option != 1 && option != 2 && option != 3);

    return info;
}

/*
* Creates the emergency binary file from the queue contents.
*
* This function writes all emergency cases currently stored in the queue
* to "emergency.dat".
*
* Each node is removed from the queue as it is written, so the queue
* is emptied by the end of the process.
*/
void create_emergency_file(TQueueHeader *Q) {
    FILE *arch;
    TEmergencyData infoDat;

    arch = fopen("./data/emergency.dat", "wb");
    if(arch) {

        // Write each emergency case to the file while emptying the queue.
        while(!is_emergency_queue_empty(*Q)) {
            infoDat = dequeue_emergency(Q);
            fwrite(&infoDat, sizeof(TEmergencyData), 1, arch);
        }

        if(fclose(arch) != 0)
            printf("The file 'emergency.dat' couldn't be closed\n");
    } else {
        printf("The file 'emergency.dat' couldn't be opened\n");
    }
}

/*
* Displays all emergency records stored in the binary file.
*
* This function reads each record from "emergency.dat" and prints its contents
* in a readable format.
*
* The file is processed using fread(...) == 1 in the loop condition, which is
* safer and more reliable than using feof() as the loop condition.
*/
void show_emergency() {
    FILE *arch;
    TEmergencyData infoDat;

    arch = fopen("./data/emergency.dat", "rb");
    if(arch) {

        while(fread(&infoDat, sizeof(TEmergencyData), 1, arch) == 1) {
            printf("ID: %d\n", infoDat.idEm);
            printf("Name: %s\n", infoDat.name);
            printf("Age: %d\n", infoDat.age);
            printf("Phone number: %s\n", infoDat.phone);
            printf("Motive of the emergency: %s\n", infoDat.motive);

            // Display the priority level in text form.
            switch(infoDat.priority) {
            case 1:
                printf("High\n");
                break;
            case 2:
                printf("Medium\n");
                break;
            case 3:
                printf("Low\n");
                break;
            default:
                printf("Invalid priority type\n");
                break;
            }

            printf("--------------------------------------------\n");
        }

        if(fclose(arch) != 0)
            printf("The file 'emergency.dat' couldn't be closed\n");
    } else {
        printf("The file 'emergency.dat' couldn't be opened\n");
    }
}

/*
* Returns the last emergency ID stored in the binary file.
*
* This function reads all emergency records from "emergency.dat"
* and keeps the ID of the last record found.
*
* If the file is empty or no records are found, the function returns 0.
*/
int last_emergency_id() {
    FILE *readArch;
    TEmergencyData infoDat;
    int lastId;

    lastId = 0;
    readArch = fopen("./data/emergency.dat", "rb");
    if(readArch) {
        // Read all records and keep the last ID found in the file.
        while(fread(&infoDat, sizeof(TEmergencyData), 1, readArch) == 1) {
            lastId = infoDat.idEm;
        }

        if(fclose(readArch) != 0) {
            printf("The file 'emergency.dat' couldn't be closed\n");
        }
    } else {
        printf("The file 'emergency.dat' couldn't be opened for reading\n");
    }

    return lastId;
}

/*
* Appends one or more emergency records to the binary file.
*
* This function opens "emergency.dat" in append mode, retrieves the last
* stored emergency ID, and assigns new sequential IDs to each new record
* entered by the user.
*
* New emergency cases are written directly to the end of the file.
*/
void append_emergency_file() {
    FILE *arch;
    TEmergencyData infoDat;
    int option, id;

    arch = fopen("./data/emergency.dat", "ab");
    if(arch) {

        // Read all records and keep the last ID found in the file.
        id = last_emergency_id();
        do {
            id++;

            infoDat = charge_emergency_data();
            infoDat.idEm = id;

            // Write the new emergency record at the end of the file.
            fwrite(&infoDat, sizeof(TEmergencyData), 1, arch);

            do {
                printf("(1) Add another emergency\n(0) Exit to main menu\n");
                option = read_int();

                if(option != 1 && option != 0)
                    printf("Invalid option\n");

            } while(option != 1 && option != 0);
        } while(option != 0);

        if(fclose(arch) != 0)
            printf("The file 'emergency.dat' couldn't be closed\n");
    } else {
        printf("The file 'emergency.dat' couldn't be opened to add a new emergency\n");
    }

}

/*
* Deletes an emergency record from the file by ID.
*
* This function reads all records from "emergency.dat" and rebuilds the queue
* in memory, skipping the emergency ID selected by the user.
*
* The queue is later used to overwrite the file without the deleted record.
*/
void delete_emergency(TQueueHeader *Q) {
    FILE *arch;
    TEmergencyData infoDat;
    int searchId, found;

    found = 0;

    arch = fopen("./data/emergency.dat", "rb");
    if(arch) {
        printf("Enter emergency ID to delete from the file\n");
        searchId = read_int();

        // Rebuild the queue with all records except the one selected for deletion.
        while(fread(&infoDat, sizeof(TEmergencyData), 1, arch) == 1) {
            if(infoDat.idEm != searchId) {
                enqueue_emergency(Q, infoDat);
            } else {
                found = 1;
                printf("Emergency deleted successfully\n");
            }
        }

        if(found == 0)
            printf("The emergency ID was not found in the file\n");

        if(fclose(arch) != 0)
            printf("The file 'emergency.dat' couldn't be closed\n");
    } else {
        printf("The file 'emergency.dat' couldn't be opened\n");
    }
}

/*
* Rewrites the emergency binary file using the queue contents.
*
* This function overwrites "emergency.dat" with all emergency records
* currently stored in the queue.
*
* Each node is removed from the queue as it is written, so the queue
* is emptied by the end of the process.
*/
void overwrite_emergency_file(TQueueHeader *Q) {
    FILE *arch;
    TEmergencyData infoDat;

    arch = fopen("./data/emergency.dat", "wb");
    if(arch) {

        // Write all remaining emergency records back to the file.
        while(!is_emergency_queue_empty(*Q)) {
            infoDat = dequeue_emergency(Q);
            fwrite(&infoDat, sizeof(TEmergencyData), 1, arch);
        }

        if(fclose(arch) != 0)
            printf("The file 'emergency.dat' couldn't be closed\n");
    } else {
        printf("The file 'emergency.dat' couldn't be opened\n");
    }

}
