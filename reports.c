#include <stdio.h>
#include "hostel.h"

/* Member 4: Student Records, Reports and File Handling */
void saveData(void)
{
    FILE *fp = fopen("hostel.dat", "wb");

    if (fp == NULL) {
        printf("Unable to save hostel records.\n");
        return;
    }

    fwrite(&studentCount, sizeof(int), 1, fp);
    fwrite(students, sizeof(struct Student), studentCount, fp);
    fclose(fp);
}

void loadData(void)
{
    FILE *fp = fopen("hostel.dat", "rb");

    if (fp == NULL)
        return;

    if (fread(&studentCount, sizeof(int), 1, fp) != 1) {
        studentCount = 0;
        fclose(fp);
        return;
    }

    if (studentCount < 0 || studentCount > MAX_STUDENTS) {
        studentCount = 0;
        fclose(fp);
        return;
    }

    fread(students, sizeof(struct Student), studentCount, fp);
    fclose(fp);
}

/* Pointer parameter: receives the address of one student structure. */
void displayOneStudent(const struct Student *student)
{
    printf("\nStudent ID : %d\n", student->studentID);
    printf("Name       : %s\n", student->name);
    printf("Age        : %d\n", student->age);
    printf("Department : %s\n", student->department);
    if (student->roomNumber == 0)
        printf("Room       : Not allocated\n");
    else
        printf("Room       : %d\n", student->roomNumber);
    printf("Fee paid   : Rs. %.2f\n", student->feePaid);
}

void displayStudentRecords(void)
{
    int i, found = 0;

    printf("\n---------- STUDENT RECORDS ----------\n");
    for (i = 0; i < studentCount; i++) {
        if (students[i].active == 1) {
            found = 1;
            displayOneStudent(&students[i]);
        }
    }

    if (!found)
        printf("No active student records found.\n");
}

void generateHostelReport(void)
{
    int i, activeStudents = 0, allocatedStudents = 0;
    int totalVacantBeds = TOTAL_ROOMS * ROOM_CAPACITY;
    double totalFees = 0.0;

    for (i = 0; i < studentCount; i++) {
        if (students[i].active == 1) {
            activeStudents++;
            totalFees += students[i].feePaid;
            if (students[i].roomNumber != 0) {
                allocatedStudents++;
                totalVacantBeds--;
            }
        }
    }

    printf("\n========== HOSTEL REPORT ==========\n");
    printf("Total rooms              : %d\n", TOTAL_ROOMS);
    printf("Total bed capacity       : %d\n", TOTAL_ROOMS * ROOM_CAPACITY);
    printf("Active students          : %d\n", activeStudents);
    printf("Students with rooms      : %d\n", allocatedStudents);
    printf("Vacant beds              : %d\n", totalVacantBeds);
    printf("Total fees recorded paid : Rs. %.2f\n", totalFees);
    printf("===================================\n");
}
