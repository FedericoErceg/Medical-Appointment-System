#ifndef EMERGENCY_H_INCLUDED
#define EMERGENCY_H_INCLUDED

// Emergency data structure.
typedef struct emergency_data{
    int idEm;
    char name[MAX_CHAR_NAME];
    char phone[MAX_CHAR_PHONE];
    char motive[MAX_CHAR_REASON];
    int age;
    int priority; // 1 = High, 2 = Medium, 3 = Low
} TEmergencyData;

// Emergency queue node.
typedef struct emergency_queue{
    TEmergencyData data;
    struct emergency_queue *next;
} TEmergencyNode;

// Queue header.
typedef struct emergency_header{
    TEmergencyNode *first;
    TEmergencyNode *last;
} TQueueHeader;

// Basic queue operations.
void init_emergency_queue(TQueueHeader *Q);
int is_emergency_queue_empty(TQueueHeader Q);
void enqueue_emergency(TQueueHeader *Q, TEmergencyData infoE);
TEmergencyNode *create_emergency_node(TEmergencyData info);
TEmergencyData dequeue_emergency(TQueueHeader *Q);

// Emergency data input.
void add_emergency(TQueueHeader *Q);
TEmergencyData charge_emergency_data(void);

// Emergency file display.
void show_emergency(void);

// Emergency file creation.
void create_emergency_file(TQueueHeader *Q);

// Append new emergency records to the file.
int last_emergency_id(void);
void append_emergency_file(void);

// Delete an emergency record by ID and rewrite the file.
void delete_emergency(TQueueHeader *Q);
void overwrite_emergency_file(TQueueHeader *Q);

#endif // EMERGENCY_H_INCLUDED
