#include<stdio.h>
int main() {
    int choice, i;
    for(i=0; i<TOTAL_ROOMS; i++) {
        rooms[i].roomNumber = i+1;
        strcpy(rooms[i].roomType, "4-Sharing");
        rooms[i].capacity = 4;
        rooms[i].occupied = 0;
    
    rooms[i].fee = 3000;
    }
    loadData();
    do {
        printf("\n--- HOSTEL ROOM ALLOCATION ---\n");
        printf("1.Register 2.Allocate Room 3.Vacate Room\n");
        printf("4.Check Vacancy 5.Calculate Fee 6.View Records 7.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: registerStudent(); break;
            case 2: allocateRoom(); break;
            case 3: vacateRoom(); break;
            case 4: checkVacancy(); break;
            case 5: calculateHostelFee(); break;
            case 6: viewRecords(); break;
            case 7: printf("Thank You!\n"); break;
            default: printf("Invalid!\n");
        }
    } while(choice != 7);
    return 0;
}
