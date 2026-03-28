#ifndef APPOINTMENT_H_INCLUDED
#define APPOINTMENT_H_INCLUDED

#include "system.h"

/*
    Appointment-related structures.

    TDate stores the scheduled appointment date.

    TPatientData stores all information related to a patient appointment,
    including the requested specialization, assigned doctor, date, age,
    phone number, and current status.

    TPatientList represents the appointment sublist associated with each doctor.
*/

// Appointment date structure.
typedef struct turn_date{
    int day;
    int month;
    int year;
} TDate;

// Patient appointment data structure.
typedef struct patient_data{
    int appointmentId;
    char fullName[MAX_CHAR_NAME];
    char phone[MAX_CHAR_PHONE];
    char whatSpecialization[MAX_CHAR_ESP];
    char drName[MAX_CHAR_NAME];
    int age;
    TDate appointmentDate;
    char status[MAX_CHAR_STATUS];
} TPatientData;

// Appointment sublist node.
typedef struct patient_sub_list{
    TPatientData dataP;
    struct patient_sub_list *next;
} TPatientList;

// Forward declaration of the main doctors list.
typedef struct doctor_list TDoctorList;

// Appointment creation in memory.
void create_new_appointment(TDoctorList **L);
TPatientList *create_appointment_node(void);
TPatientData fill_patient_data(int specializationFlag);

// Appointment file creation.
void create_appointment_binary_file(TDoctorList *L);
TPatientData read_appointment_list(TPatientList *subAux);

// Appointment ID generation.
int get_next_appointment_id(TDoctorList *L);
int last_appointment_id(void);

// Appointment file display.
void show_appointment_file(void);

// Appointment editing menu.
void editing_appointment_menu_msg(void);
void editing_appointment_menu(TDoctorList **DL);

// Add appointment directly to the binary file.
void add_new_appointment_to_file(TDoctorList **L);

// Modify an appointment record in the binary file.
void message_editing_appointment(void);
void modify_appointment_file(TDoctorList *L);
void option_two(TPatientData *info, TDoctorList *L);

// Delete a specific appointment from the binary file.
void read_appointment_file(void);
void recreate_appointment_file(void);

// Sublist memory cleanup.
void delete_subList(TPatientList **subAux);

#endif // APPOINTMENT_H_INCLUDED
