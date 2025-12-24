#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 10
#define RATE_2 10
#define RATE_4 20
#define RATE_6 30

struct Vehicle {
    char number[20];
    int type;             
    time_t entryTime;
    int occupied;    
    int twoCount;          
};

int main() {
    struct Vehicle parking[MAX];
    int choice, i;

    for (i = 0; i < MAX; i++) {
        parking[i].occupied = 0;
        parking[i].twoCount = 0;
    }

    while (1) {
        printf("\n--- Car Parking Building System ---\n");
        printf("1. Park Vehicle\n");
        printf("2. Exit Vehicle (Show Charges)\n");
        printf("3. View Parking Status\n");
        printf("4. Exit Program\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

        // ENTRY
        case 1: {
            int type;
            int found = 0;

            printf("Enter Vehicle Number: ");
            scanf("%s", parking[0].number);

            printf("Enter Vehicle Type (2/4/6): ");
            scanf("%d", &type);

            /* ---------------- TWO WHEELER ---------------- */
            if (type == 2) {

                /* Try 2-wheeler slots (0–2) */
                for (i = 0; i <= 2; i++) {
                    if (!parking[i].occupied) {
                        strcpy(parking[i].number, parking[0].number);
                        parking[i].type = 2;
                        parking[i].entryTime = time(NULL);
                        parking[i].occupied = 1;
                        parking[i].twoCount = 1;

                        printf("2-Wheeler parked at slot %d\n", i + 1);
                        printf("Entry Time: %s", ctime(&parking[i].entryTime));
                        found = 1;
                        break;
                    }
                }

                /* Use 4-wheeler slots if 2-wheeler slots full */
                if (!found) {
                    for (i = 3; i <= 6; i++) {

                        /* One car slot can hold 2 two-wheelers */
                        if (parking[i].occupied && parking[i].twoCount < 2) {
                            parking[i].twoCount++;
                            printf("2-Wheeler parked in 4-Wheeler slot %d\n", i + 1);
                            found = 1;
                            break;
                        }

                        if (!parking[i].occupied) {
                            strcpy(parking[i].number, parking[0].number);
                            parking[i].type = 2;
                            parking[i].entryTime = time(NULL);
                            parking[i].occupied = 1;
                            parking[i].twoCount = 1;

                            printf("2-Wheeler parked in 4-Wheeler slot %d\n", i + 1);
                            printf("Entry Time: %s", ctime(&parking[i].entryTime));
                            found = 1;
                            break;
                        }
                    }
                }

                if (!found) {
                    printf("Parking not available for 2-Wheeler!\n");
                }
            }

            /* ---------------- FOUR WHEELER ---------------- */
            else if (type == 4) {
                for (i = 3; i <= 6; i++) {
                    if (!parking[i].occupied) {
                        strcpy(parking[i].number, parking[0].number);
                        parking[i].type = 4;
                        parking[i].entryTime = time(NULL);
                        parking[i].occupied = 1;
                        parking[i].twoCount = 0;

                        printf("4-Wheeler parked at slot %d\n", i + 1);
                        printf("Entry Time: %s", ctime(&parking[i].entryTime));
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf("Parking not available for 4-Wheeler!\n");
                }
            }

            /* ---------------- SIX WHEELER (UNCHANGED) ---------------- */
            else if (type == 6) {
                for (i = 7; i <= 9; i++) {
                    if (!parking[i].occupied) {
                        strcpy(parking[i].number, parking[0].number);
                        parking[i].type = 6;
                        parking[i].entryTime = time(NULL);
                        parking[i].occupied = 1;

                        printf("6-Wheeler parked at slot %d\n", i + 1);
                        printf("Entry Time: %s", ctime(&parking[i].entryTime));
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf("Parking not available for 6-Wheeler!\n");
                }
            }
            else {
                printf("Invalid vehicle type!\n");
            }
            break;
        }

        // EXIT + CHARGES
        case 2: {
            char num[20];
            time_t exitTime;
            double hours;
            int fee;
            int found = 0;

            printf("Enter Vehicle Number: ");
            scanf("%s", num);

            for (i = 0; i < MAX; i++) {
                if (parking[i].occupied &&
                    strcmp(parking[i].number, num) == 0) {

                    exitTime = time(NULL);
                    hours = difftime(exitTime, parking[i].entryTime) / 3600;
                    if (hours < 1) hours = 1;

                    if (parking[i].type == 2)
                        fee = hours * RATE_2;
                    else if (parking[i].type == 4)
                        fee = hours * RATE_4;
                    else
                        fee = hours * RATE_6;

                    printf("\n--- Parking Bill ---\n");
                    printf("Vehicle Number: %s\n", parking[i].number);
                    printf("Entry Time: %s", ctime(&parking[i].entryTime));
                    printf("Exit Time: %s", ctime(&exitTime));
                    printf("Total Hours: %.0f\n", hours);
                    printf("Total Charges: ₹%d\n", fee);

                    parking[i].occupied = 0;
                    parking[i].twoCount = 0;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Vehicle not found in parking!\n");
            }
            break;
        }

        //  STATUS
        case 3:
            printf("\nSlot\tVehicle\tType\tEntry Time\n");
            for (i = 0; i < MAX; i++) {
                if (parking[i].occupied) {
                    printf("%d\t%s\t%d\t%s",
                           i + 1,
                           parking[i].number,
                           parking[i].type,
                           ctime(&parking[i].entryTime));
                }
            }
            break;

        case 4:
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }
}