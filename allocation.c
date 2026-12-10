#include <stdio.h>
#include "hostel.h"

/* Member 2: Room Allocation and Vacancy */
static int allocationCount = 0;

/* Pointer parameter: receives the address of a room number. */
static int countOccupiedBeds(const int *roomNumber)
{
    int i, occupied = 0;
    for (i = 0; i < studentCount; i++) {
        if (students[i].active == 1 &&
            students[i].roomNumber == *roomNumber)
            occupied++;
    }
    return occupied;
}

void displayRoomVacancy(void)
{
    int room, occupied;

    printf("\n------ ROOM VACANCY DETAILS ------\n");
    for (room = 101; room < 101 + TOTAL_ROOMS; room++) {
        occupied = countOccupiedBeds(&room);
        printf("Room %d : %d bed(s) available\n",
               room, ROOM_CAPACITY - occupied);
    }
}

void allocateRoom(void)
{
    int id, index, room, occupied = 0, i;

    printf("Enter student ID: ");
    scanf("%d", &id);

    index = findStudent(id);
    if (index == -1) {
        printf("Active student not found. Register the student first.\n");
        return;
    }

    if (students[index].roomNumber != 0) {
        printf("A room is already allocated to this student.\n");
        return;
    }

    displayRoomVacancy();
    printf("Enter room number (101-%d): ", 100 + TOTAL_ROOMS);
    scanf("%d", &room);

    if (room < 101 || room >= 101 + TOTAL_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    /* register is used for the temporary room-search counter. */
    {
        register int j;
        occupied = 0;
        for (j = 0; j < studentCount; j++) {
            if (students[j].active == 1 && students[j].roomNumber == room)
                occupied++;
        }
    }

    if (occupied >= ROOM_CAPACITY) {
        printf("Room is full. Choose another room.\n");
        return;
    }

    students[index].roomNumber = room;
    allocationCount++;
    saveData();

    printf("Room %d allocated successfully to %s.\n",
           room, students[index].name);
    printf("Total allocations in this program session: %d\n", allocationCount);
}
