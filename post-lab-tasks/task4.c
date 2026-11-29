#include <stdio.h>
#include <stdlib.h>

int *vehicleNumbers, *hoursToStay;

void takeInputs(int i);

int main(void) {

    printf("Parking Lot Management System:\n\n");

    int i, choice;
    int n1, n2;
    printf("Enter number of vehicles:\n");
    scanf("%d", &n1);
    int current = n1;

    vehicleNumbers = (int *)calloc(current, sizeof(int));
    hoursToStay = (int *)calloc(current, sizeof(int));

    if (vehicleNumbers == NULL || hoursToStay == NULL) {
        printf("\ncalloc Failed.");
        return -1;
    }

    for (i = 0; i < current; i++)
        takeInputs(i);

    while (1) {
        printf("\nAny More vehicles need to enter? [1 = Yes] [0 = No]\n");
        scanf("%d", &choice);
        if (!choice)
            break;

        printf("\nEnter number of new vehicles:\n");
        scanf("%d", &n2);

        int old = current;
        current += n2;

        int *tmp1 = (int *)realloc(vehicleNumbers, current * sizeof(int));
        int *tmp2 = (int *)realloc(hoursToStay, current * sizeof(int));

        if (tmp1 == NULL || tmp2 == NULL) {
            printf("\nrealloc Failed.");
            return -1;
        }

        vehicleNumbers = tmp1;
        hoursToStay = tmp2;

        for (i = old; i < current; i++)
            takeInputs(i);
    }

    int total = 0;

    for (i = 0; i < current; i++) {
        total += hoursToStay[i];
        printf("\nvehice [%d]: vehicle number [%d], hours [%d]\n", i + 1, vehicleNumbers[i], hoursToStay[i]);
    }

    printf("\nTotal hours: [%d]", total);

    free(vehicleNumbers);
    free(hoursToStay);

    return 0;
}

void takeInputs(int i) {
    printf("\n\nFor vehicle [%d]:\n", i + 1);
    printf("Enter vehicle number and number of hours it needs to stay:\n");
    scanf("%d %d", &vehicleNumbers[i], &hoursToStay[i]);
}
