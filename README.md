# Medical Appointment Management System (C)

A console-based application developed in C to manage doctors, patient appointments, and an emergency queue.

This project focuses on data structures, dynamic memory management, and file handling using both CSV and binary files.

---

## Overview

The system allows managing a list of doctors and their associated patient appointments. It also includes an emergency queue implemented using a FIFO structure.

The goal of this project is to simulate a real-world medical scheduling system while applying core programming concepts in C.

---

## Features

Doctors management (CSV file):

* Create doctor file
* Add new doctors
* Edit existing doctors
* Delete doctors

Appointments system (binary file):

* Create appointments
* Assign doctors based on specialization
* Generate unique appointment IDs
* Modify appointment records
* Delete appointments

Emergency queue:

* FIFO queue implementation
* Dynamic memory allocation
* Enqueue and dequeue operations
* Persistent storage using binary file

---

## Data Structures

* Singly linked list for doctors
* Sublist (linked list) for patient appointments per doctor
* Queue for emergency patients
* Structures for modular data representation

---

## File Management

* doctors.csv: stores doctor data
* appointments.dat: binary file for appointments
* emergency.dat: binary file for emergency queue records
* Temporary lists used for safe file updates

---

## Technologies

* Language: C
* Code::Blocks
* Concepts:

  * Dynamic memory allocation (malloc, free)
  * File handling (fopen, fscanf, fwrite)
  * Modular programming using header files
  * Pointer management

---

## Project Structure

/include
doctor.h
appointment.h
emergency.h
system.h

/src
doctor.c
appointment.c
emergency.c
main_menu.c
system.c
main.c

/data
doctors.csv
appointments.dat
emergency.dat

---

## How to Run

1. Open the project in Code::Blocks
2. Make sure GCC compiler is installed
3. Build and run the project
4. Use the console menu to interact with the system

---

## Learning Objectives

* Work with persistent storage using CSV and binary files
* Organize code using modular design
* Simulate a real-world system with multiple components

---

## Author

Federico Erceg
Computer Science Student (3rd year)
