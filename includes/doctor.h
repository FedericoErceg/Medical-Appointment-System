#ifndef DOCTOR_H_INCLUDED
#define DOCTOR_H_INCLUDED

#include "system.h"
#include "appointment.h"

/*
    Main doctor structures.

    TDoctorData stores the information of a single doctor.

    TDoctorList represents the main linked list of doctors used in memory.
    Each doctor node can also contain a sublist of patient appointments
    associated with that doctor.
*/

// Doctor data structure.
typedef struct doctor_data{
    int doctorId;
    char name[MAX_CHAR_NAME];
    char specialization[MAX_CHAR_ESP];
    char licenseNumber[MAX_CHAR_LICENCE];
    char phoneNumber[MAX_CHAR_PHONE];
    char email[MAX_CHAR_EMAIL];
} TDoctorData;

// Doctor linked list node.
typedef struct doctor_list{
    TDoctorData data;
    struct doctor_list *next;
    TPatientList *sub;
} TDoctorList;

// Doctor file creation and display.
void create_doctor_file(void);
TDoctorData enter_doctor_data(void);
void show_doctors_file(void);

// Temporary list creation for file modifications.
void read_doctors_file_create_temp_list(TDoctorList **L);
void locate_the_nodes(TDoctorList **L, TDoctorData drData);
TDoctorList *create_doctor_node(TDoctorData info);

// Editing menu.
void message_editing_menu(void);
void case_editing_menu(TDoctorList **L);

// Editing operations.
void modify_the_temporary_list(TDoctorList **L);
void message_temporary_list(void);

// Add doctor to the temporary list.
void add_doctor(TDoctorList **L);
int add_new_id(TDoctorList *L);

// Delete a doctor from the temporary list.
void delete_doctor(TDoctorList **L);

// Rewrite the doctors file from the temporary list.
void replace_doctors_file(TDoctorList *L);

// Delete the entire temporary list from memory.
void delete_principal_list(TDoctorList **L);

#endif // DOCTOR_H_INCLUDED
