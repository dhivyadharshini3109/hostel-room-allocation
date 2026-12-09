#ifndef HOSTEL_H
#define HOSTEL_H

#include <stdio.h>

#define MAX_STUDENTS 100
#define TOTAL_ROOMS 10
#define ROOM_CAPACITY 2

/* Union stores one type of guardian contact detail at a time. */
union GuardianContact {
    char mobile[20];
    char landline[20];
};

struct Student {
    int studentID;
    char name[50];
    int age;
    char department[30];
    int guardianContactType; /* 1 = mobile, 2 = landline */
    union GuardianContact guardian;
    int roomNumber;          /* 0 means room not allocated */
    double feePaid;
    int active;              /* 1 = active, 0 = vacated */
};

/* Shared data */
extern struct Student students[MAX_STUDENTS];
extern int studentCount;
extern double monthlyHostelFee;

/* Member 1: Student registration */
void registerStudent(void);
int findStudent(int studentID);

/* Member 2: Room allocation and vacancy */
void allocateRoom(void);
void displayRoomVacancy(void);

/* Member 3: Room vacating and hostel fee */
void vacateRoom(void);
void calculateHostelFee(void);

/* Member 4: Student records, reports and file handling */
void displayStudentRecords(void);
void displayOneStudent(const struct Student *student);
void generateHostelReport(void);
void loadData(void);
void saveData(void);

#endif
