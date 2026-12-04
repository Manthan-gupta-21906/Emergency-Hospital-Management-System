# Emergency Hospital Management System (EHMS)

![Language](https://img.shields.io/badge/language-C-00599C?logo=c&logoColor=white)
![GUI](https://img.shields.io/badge/GUI-GTK4-4A86CF?logo=gtk&logoColor=white)
![Build](https://img.shields.io/badge/build-GNU%20Make-A42E2B?logo=gnu&logoColor=white)
![Tests](https://img.shields.io/badge/tests-16%20passing-brightgreen)
![Platform](https://img.shields.io/badge/platform-Linux-333333?logo=linux&logoColor=white)

A desktop-based hospital management application developed in **C using GTK4**,
designed to manage patients, emergency cases, doctors, hospital beds, and
treatment records through a graphical user interface.

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Why We Created This Project](#2-why-we-created-this-project)
3. [Project Objectives](#3-project-objectives)
4. [Features](#4-features)
5. [Data Structures and Algorithms Used](#5-data-structures-and-algorithms-used)
6. [System Architecture](#6-system-architecture)
7. [Project Directory Structure](#7-project-directory-structure)
8. [Technologies Used](#8-technologies-used)
9. [Installation and Execution](#9-installation-and-execution)
10. [Testing](#10-testing)
11. [Error Handling and Data Consistency](#11-error-handling-and-data-consistency)
12. [Limitations](#12-limitations)
13. [Future Scope](#13-future-scope)
14. [Learning Outcomes](#14-learning-outcomes)
15. [Conclusion](#15-conclusion)
16. [Repository](#16-repository)

---

## 1. Project Overview

The **Emergency Hospital Management System (EHMS)** is a desktop application
developed to simplify essential hospital operations, particularly the
management and prioritization of emergency patients.

In a hospital emergency department, patients may arrive with different medical
conditions and levels of urgency. Treating patients strictly in their order of
arrival may not always be appropriate, because patients with more severe
conditions often require immediate attention.

EHMS addresses this problem by using a **Priority Queue implemented with a
Binary Max-Heap** to prioritize emergency patients according to their severity.
It also maintains patient, doctor, and bed information using appropriate data
structures.

The application provides a graphical interface through which a hospital
operator can register patients, manage doctors, monitor available beds, process
emergency cases, and maintain treatment history.

The project demonstrates how fundamental Data Structures and Algorithms (DSA)
concepts can be applied to solve a practical, real-world management problem.

---

## 2. Why We Created This Project

Managing emergency patients and hospital resources involves several operations
that require efficient organization and retrieval of information.

Some common challenges include:

- Patients arriving with different levels of medical urgency.
- Ensuring that critical patients receive priority.
- Maintaining organized patient information.
- Tracking doctor availability.
- Monitoring occupied and available hospital beds.
- Maintaining treatment records for future reference.
- Preserving important information even after the application is closed.

A basic system that stores patients only in the order they arrive cannot
efficiently handle emergency prioritization.

We developed EHMS to address these challenges using suitable data structures
and file handling techniques.

The primary motivation was to build a functional desktop application that
connects theoretical DSA concepts with practical software development.

---

## 3. Project Objectives

The main objectives of this project are:

1. To develop a functional hospital management application using the C
   programming language.
2. To implement emergency patient prioritization using a Binary Max-Heap
   Priority Queue.
3. To manage patient, doctor, and bed information efficiently.
4. To demonstrate the practical application of linked lists and priority
   queues.
5. To maintain treatment history and application data using file handling.
6. To provide an interactive graphical interface using GTK4.
7. To maintain data consistency when operations fail.
8. To develop a modular application with separate layers for core logic,
   storage, and user interface.

---

## 4. Features

### 4.1 Dashboard

The dashboard provides an overview of important hospital information.

It displays statistics related to:

- Total registered patients.
- Total doctors.
- Bed availability and occupancy.

It provides a central starting point for accessing the application's main
modules.

### 4.2 Patient Management

The patient management module handles patient registration and patient
information.

Features include:

- Registering new patients.
- Maintaining patient IDs.
- Storing patient names, ages, and complaints.
- Recording emergency severity.
- Tracking patient arrival order.
- Maintaining patient treatment status.
- Managing patient records through the application.

### 4.3 Emergency Queue Management

Emergency Queue Management is one of the central features of EHMS.

Patients are prioritized according to their emergency severity rather than
being processed strictly by arrival time.

Features include:

- Adding newly registered patients to the emergency queue.
- Displaying patients according to priority.
- Selecting the highest-priority patient.
- Processing the next patient for treatment.
- Maintaining arrival order when patients have equal severity.
- Removing patients from the priority queue when required.

The system uses a Binary Max-Heap to implement this functionality.

### 4.4 Doctor Management

The doctor management module maintains information about hospital doctors.

Features include:

- Registering doctors.
- Displaying registered doctors.
- Maintaining doctor IDs.
- Recording doctor names and specializations.
- Updating doctor availability.
- Removing doctors.
- Saving changes to persistent storage.

### 4.5 Bed Management

The bed management module helps the operator monitor and manage hospital beds.

Features include:

- Registering hospital beds.
- Maintaining bed IDs and ward information.
- Viewing bed occupancy.
- Assigning patients to available beds.
- Releasing occupied beds.
- Removing beds when permitted.
- Saving bed information and assignments.

The system validates bed assignments to prevent invalid assignments, such as
assigning a patient who does not exist or assigning an already occupied bed.

New bed assignments are restricted to patients whose status is waiting.

### 4.6 Treatment Management

The treatment module handles the processing of emergency patients.

Features include:

- Selecting the next patient from the emergency priority queue.
- Updating the patient's treatment status.
- Recording treatment history.
- Persisting treatment information.
- Maintaining consistency between patient records and the emergency queue.

### 4.7 File Handling and Data Persistence

EHMS uses text files to preserve application data between executions.

The application stores:

| File | Purpose |
|---|---|
| `patients.txt` | Patient information and treatment status |
| `doctors.txt` | Doctor information and availability |
| `beds.txt` | Bed information and patient assignments |
| `history.txt` | Treatment history |

The application loads stored information when it starts and saves updates when
relevant operations are performed.

The storage implementation uses temporary files and file replacement to reduce
the risk of leaving partially written records when saving fails.

---

## 5. Data Structures and Algorithms Used

Data structures are central to the implementation of EHMS. Different structures
are used according to the operations required by each module.

### 5.1 Binary Max-Heap Priority Queue

**Used in:** Emergency patient management.

A Binary Max-Heap is used to prioritize patients according to emergency
severity.

Each patient has a severity value. Patients with higher severity receive higher
priority.

When two patients have the same severity, the patient who arrived earlier is
given priority.

**Priority comparison:**

1. Higher severity comes first.
2. For equal severity, lower arrival order comes first.

**Main operations and time complexities:**

| Operation | Time Complexity |
|---|---:|
| Enqueue | O(log n) |
| Dequeue | O(log n) |
| Peek | O(1) |
| Remove by patient ID | O(n) |

The priority queue uses a dynamically allocated array and maintains the heap
property through heap insertion and removal operations.

**Why a Priority Queue?**

A normal first-in, first-out queue processes patients strictly according to
arrival time. That is not sufficient for emergency management, where the
severity of a patient's condition must influence treatment order.

A Priority Queue allows the application to efficiently retrieve the most urgent
patient.

### 5.2 Singly Linked List

**Used in:**

- Patient management.
- Doctor management.
- Bed management.

A singly linked list is used to maintain collections of patients, doctors, and
beds.

Each node stores the relevant record and a pointer to the next node.

**Main operations and typical time complexities:**

| Operation | Time Complexity |
|---|---:|
| Insert at tail | O(1) |
| Search by ID | O(n) |
| Delete by ID | O(n) |
| Traverse all records | O(n) |

The patient list maintains both head and tail pointers, allowing efficient
insertion at the end.

**Why a Linked List?**

The number of patients, doctors, and beds may change during application
execution. Linked lists allow records to be added and removed dynamically
without requiring a fixed-size array.

### 5.3 Dynamic Array

**Used in:** Binary Max-Heap Priority Queue.

The priority queue uses a dynamically allocated array to store patient records.

Its capacity increases when additional space is required.

This avoids imposing a fixed maximum number of emergency queue entries.

### 5.4 File Handling

**Used in:** Data persistence.

File handling is used to save and retrieve patient, doctor, bed, and treatment
history information.

This ensures that important application data is not lost when the application
closes.

File handling also demonstrates practical input/output operations in C.

---

## 6. System Architecture

EHMS follows a modular architecture in which application responsibilities are
divided into separate layers.

### 6.1 Core Layer

Location: `src/core/`

This layer contains the main data structures, algorithms, and hospital
management logic.

It includes:

- Patient management.
- Doctor management.
- Bed management.
- Hospital operations.
- Priority queue implementation.
- Treatment history operations.

### 6.2 Storage Layer

Location: `src/storage/`

This layer handles reading and writing application records.

The storage implementation is contained in:

- `records.c`

It provides functions for loading and saving patient, doctor, bed, and
treatment history information.

### 6.3 User Interface Layer

Location: `src/ui/`

This layer contains the GTK4 graphical interface.

It includes separate screens for:

- Dashboard.
- Patient management.
- Emergency queue.
- Doctor management.
- Bed management.

### 6.4 Application Layer

Files:

- `src/app.c`
- `src/main.c`

This layer initializes the application, manages navigation, connects the
interface to application operations, and handles application startup.

### Architecture Overview

```text
              EHMS APPLICATION
                     |
          +----------+----------+
          |                     |
      Application           GTK4 UI
       (app.c)                 |
          |          +---------+---------+
          |          |         |         |
          |      Patients  Emergency  Doctors
          |          |       Queue       |
          |          |         |         |
          |          +---------+---------+
          |                    |
          |               Bed Management
          |                    |
          +--------------------+
                     |
                 Core Layer
                     |
          +----------+----------+
          |          |          |
       Linked     Priority   Hospital
       Lists       Queue      Logic
          |          |
          +----------+
                     |
                Storage Layer
                     |
                records.c
                     |
              Text Data Files
```

---

## 7. Project Directory Structure

```text
Emergency Hospital Management System/
│
├── .vscode/
│   └── c_cpp_properties.json
│
├── build/
│   └── ehms
│
├── data/
│   ├── beds.txt
│   ├── doctors.txt
│   ├── history.txt
│   └── patients.txt
│
├── include/
│   ├── app.h
│   ├── bed.h
│   ├── bed_ui.h
│   ├── doctor.h
│   ├── doctor_ui.h
│   ├── emergency_ui.h
│   ├── history.h
│   ├── hospital.h
│   ├── patient.h
│   ├── patient_ui.h
│   ├── queue.h
│   └── records.h
│
├── src/
│   ├── app.c
│   ├── main.c
│   │
│   ├── core/
│   │   ├── bed.c
│   │   ├── doctor.c
│   │   ├── history.c
│   │   ├── hospital.c
│   │   ├── patient.c
│   │   └── queue.c
│   │
│   ├── storage/
│   │   └── records.c
│   │
│   └── ui/
│       ├── bed_ui.c
│       ├── doctor_ui.c
│       ├── emergency_ui.c
│       └── patient_ui.c
│
├── tests/
│   ├── test_bed.c
│   ├── test_bed_assignment.c
│   ├── test_bed_storage.c
│   ├── test_bed_storage_invalid.c
│   ├── test_doctor.c
│   ├── test_duplicate_load.c
│   ├── test_hospital.c
│   ├── test_hospital_failure.c
│   ├── test_patient.c
│   ├── test_queue.c
│   ├── test_records_load.c
│   ├── test_records_save.c
│   ├── test_treated_patient_bed.c
│   ├── test_treatment.c
│   ├── test_treatment_failure.c
│   └── test_treatment_persistence.c
│
├── .gitignore
├── Makefile
└── README.md
```

The `build/` directory contains generated build output. The `data/` directory
contains runtime application records. The `tests/` directory contains the
project's automated test programs.

---

## 8. Technologies Used

| Technology | Purpose |
|---|---|
| C | Core application development |
| GTK4 | Graphical user interface |
| GCC | C compiler |
| Make | Build automation |
| Linux | Development and execution environment |
| Git | Version control |
| GitHub | Source code hosting and collaboration |

### Development Requirements

To build the application, you need:

- GCC compiler.
- GTK4 development libraries.
- `pkg-config`.
- GNU Make.

On Ubuntu or Debian-based Linux distributions, the required packages can be
installed using:

```bash
sudo apt update
sudo apt install build-essential gcc make pkg-config libgtk-4-dev
```

---

## 9. Installation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/Manthan-gupta-21906/Emergency-Hospital-Management-System.git
```

### Step 2: Enter the Project Directory

```bash
cd Emergency-Hospital-Management-System
```

### Step 3: Build the Application

```bash
make
```

The executable will be generated at:

```text
build/ehms
```

### Step 4: Run the Application

```bash
./build/ehms
```

### Step 5: Clean Build Files

To remove generated build output:

```bash
make clean
```

---

## 10. Testing

The project includes 16 assert-based C test programs covering core data
structures, hospital operations, file handling, and treatment workflows.

### Test Coverage

| Test | Purpose |
|---|---|
| `test_patient.c` | Patient operations |
| `test_queue.c` | Priority queue operations |
| `test_doctor.c` | Doctor management |
| `test_bed.c` | Bed operations |
| `test_bed_assignment.c` | Bed assignment validation |
| `test_bed_storage.c` | Bed persistence |
| `test_bed_storage_invalid.c` | Invalid bed data handling |
| `test_duplicate_load.c` | Duplicate record loading |
| `test_hospital.c` | Hospital operations |
| `test_hospital_failure.c` | Hospital failure handling |
| `test_records_load.c` | Record loading |
| `test_records_save.c` | Record saving |
| `test_treated_patient_bed.c` | Treated patient bed persistence |
| `test_treatment.c` | Treatment processing |
| `test_treatment_failure.c` | Treatment failure handling |
| `test_treatment_persistence.c` | Treatment history persistence |

### Running Tests

The test programs can be compiled individually using GCC.

Example:

```bash
gcc -Wall -Wextra -Iinclude tests/test_patient.c \
    src/core/*.c src/storage/records.c \
    -o /tmp/test_patient
```

Run the compiled test:

```bash
/tmp/test_patient
```

Failure-handling tests use the `TESTING` compile-time flag to activate
test-specific allocation failure hooks.

Example:

```bash
gcc -Wall -Wextra -Iinclude -DTESTING \
    tests/test_hospital_failure.c \
    src/core/*.c src/storage/records.c \
    -o /tmp/test_hospital_failure
```

**Verification status:** The project's 16 test programs have passed in the
development test environment. The application also compiled successfully with
`-Wall -Wextra` without reported warnings or errors. A GUI smoke test confirmed
that the application remained running without a crash during the test period.

---

## 11. Error Handling and Data Consistency

EHMS includes checks intended to protect application data during important
operations.

Examples include:

- Validating patient information before registration.
- Preventing invalid bed assignments.
- Preventing assignment of occupied beds.
- Checking whether referenced patients exist.
- Handling memory allocation failures.
- Rolling back certain operations when saving data fails.
- Using temporary files before replacing persistent records.

These mechanisms help prevent inconsistent application state and reduce the
risk of losing records during failed operations.

---

## 12. Limitations

The current version focuses on essential hospital and emergency management
functionality.

Some limitations include:

- The application is designed for a single desktop operator.
- Data is stored in local text files rather than a database server.
- There is no multi-user synchronization.
- There is no online appointment or remote patient management system.
- The application does not provide automated medical diagnosis.
- Emergency priority is based on the severity value entered into the system;
  it is not a substitute for professional medical triage.

---

## 13. Future Scope

The project can be extended with additional features in future versions.

Possible improvements include:

1. **Database Integration:** Replace text-file storage with SQLite or another
   database.
2. **User Authentication:** Introduce administrator, doctor, and receptionist
   roles.
3. **Medical Records:** Add a dedicated module for maintaining detailed patient
   medical histories.
4. **Appointment Management:** Allow scheduling and tracking appointments.
5. **Advanced Search:** Add patient and doctor searching by ID, name, or other
   attributes.
6. **Reports and Analytics:** Generate reports about patient admissions,
   treatment activity, and resource utilization.
7. **Improved Triage:** Support more detailed triage criteria and configurable
   emergency priority rules.
8. **Notifications:** Notify operators about critical patients and resource
   availability.
9. **Backup and Recovery:** Provide automatic backup and restoration of
   hospital data.

These features are possible extensions and are not claimed as part of the
current implementation.

---

## 14. Learning Outcomes

Developing EHMS provided practical experience with:

- Implementing a Binary Max-Heap Priority Queue.
- Working with singly linked lists.
- Managing dynamically allocated memory in C.
- Applying data structures to real-world problems.
- Designing modular C applications.
- Building graphical interfaces using GTK4.
- Performing file input/output operations.
- Handling errors and failed operations.
- Writing and executing automated C tests.
- Using Git and GitHub for version control.

The project demonstrates how data structures are not merely theoretical
concepts but practical tools for designing efficient software systems.

---

## 15. Conclusion

The Emergency Hospital Management System demonstrates the application of Data
Structures and Algorithms in a practical hospital management scenario.

By combining a Binary Max-Heap Priority Queue, linked lists, dynamic memory
allocation, and file handling, the application provides an organized approach
to emergency patient prioritization and hospital resource management.

The GTK4 graphical interface makes the system accessible through a desktop
application, while its modular architecture separates core logic, storage, and
user interface responsibilities.

The project helped bridge the gap between theoretical DSA concepts and practical
software development, while providing a foundation for future improvements in
hospital management systems.

---

## 16. Repository

**GitHub:** https://github.com/Manthan-gupta-21906/Emergency-Hospital-Management-System

---

## License

No license has currently been specified for this project. All rights are
reserved by the repository owner unless a license is added.

---
