#include <stdio.h>
#include <string.h>
#include "hostel.h"

struct Student students[MAX_STUDENTS];
int studentCount = 0;
double monthlyHostelFee = 5000.0;

/* Member 1: Student Registration */
int findStudent(int studentID)
{
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID && students[i].active == 1)
            return i;
    }
    return -1;
}

void registerStudent(void)
{
    int id, type;

    if (studentCount >= MAX_STUDENTS) {
        printf("Student limit reached.\n");
        return;
    }

    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid student ID.\n");
        return;
    }

    /* Do not allow an ID already present in the records. */
    {
        int i;
        for (i = 0; i < studentCount; i++) {
            if (students[i].studentID == id) {
                printf("This student ID already exists.\n");
                return;
            }
        }
    }

    students[studentCount].studentID = id;

    printf("Enter student name: ");
    scanf(" %49[^\n]", students[studentCount].name);

    printf("Enter age: ");
    scanf("%d", &students[studentCount].age);

    printf("Enter department: ");
    scanf(" %29[^\n]", students[studentCount].department);

    printf("Guardian contact type (1.Mobile 2.Landline): ");
    scanf("%d", &type);
    students[studentCount].guardianContactType = type;

    if (type == 1) {
        printf("Enter guardian mobile number: ");
        scanf("%19s", students[studentCount].guardian.mobile);
    } else {
        printf("Enter guardian landline number: ");
        scanf("%19s", students[studentCount].guardian.landline);
    }

    students[studentCount].roomNumber = 0;
    students[studentCount].feePaid = 0.0;
    students[studentCount].active = 1;

    studentCount++;
    saveData();
    printf("Student registered successfully!\n");
}
