#include <stdio.h>
#include "hostel.h"

/* Member 3: Room Vacating and Hostel Fee */
void vacateRoom(void)
{
    int id, index;

    printf("Enter student ID: ");
    scanf("%d", &id);

    index = findStudent(id);
    if (index == -1) {
        printf("Active student not found.\n");
        return;
    }

    if (students[index].roomNumber == 0) {
        printf("No room is currently allocated to this student.\n");
        return;
    }

    printf("Room %d vacated by %s.\n",
           students[index].roomNumber, students[index].name);

    students[index].roomNumber = 0;
    students[index].active = 0;
    saveData();
}

void calculateHostelFee(void)
{
    int id, index, months;
    double amount;

    printf("Enter student ID: ");
    scanf("%d", &id);

    index = findStudent(id);
    if (index == -1) {
        printf("Active student not found.\n");
        return;
    }

    if (students[index].roomNumber == 0) {
        printf("Allocate a room before calculating hostel fee.\n");
        return;
    }

    printf("Monthly hostel fee: Rs. %.2f\n", monthlyHostelFee);
    printf("Enter number of months: ");
    scanf("%d", &months);

    if (months <= 0) {
        printf("Enter a valid number of months.\n");
        return;
    }

    /* auto is the default storage class for this local calculation. */
    auto double fee = monthlyHostelFee * months;
    amount = fee;

    students[index].feePaid += amount;
    saveData();

    printf("Fee amount: Rs. %.2f\n", amount);
    printf("Total fee recorded as paid: Rs. %.2f\n",
           students[index].feePaid);
}
