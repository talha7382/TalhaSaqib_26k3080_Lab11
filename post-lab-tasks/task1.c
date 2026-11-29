#include <stdio.h>
#include <stdlib.h>

int *regNumbers, *n_days;

void enterInfo(int i);

void display(int size);

int main(void) {

    int n1, n2;

    int choice;
    int i;


    printf("Hospital Patient Registration System\n\n");
    printf("Enter Number of Patients.\n");
    scanf("%d", &n1);

    int current = n1;

    regNumbers = (int *)malloc(n1 * sizeof(int));
    n_days = (int *)malloc(n1 * sizeof(int));

    if (regNumbers == NULL || n_days == NULL) {
        printf("\nFailed to allocate memory.\n");
        return -1;
    }

    for (i = 0; i < n1; i++) {
        enterInfo(i);
    }

    while (1) {
        printf("\nWant to continue adding patients? [1 = Yes] [0 = No]\n");
        scanf("%d", &choice);

        if (!choice)
            break;

        int old = current;

        printf("\nFor new patients: \n");
        printf("Enter number of new patients: ");
        scanf("%d", &n2);

        current += n2;

        int *temp1 = (int *)realloc(regNumbers, current * sizeof(int));
        int *temp2 = (int *)realloc(n_days, current * sizeof(int));

        if (temp1 == NULL || temp2 == NULL) {
            printf("\nReallocation failed.");
            return -1;
        }
        
        regNumbers = temp1;
        n_days = temp2;

        for (i = old; i < current; i++) {
            enterInfo(i);
        }
    }

    display(current);

    free(regNumbers);
    free(n_days);

    return 0;
}

void enterInfo(int i) {
    printf("\n\nFor patient [%d]: ", i + 1);
    printf("Enter Registration Number and number of days they want to stay:\n");
    scanf("%d %d", &regNumbers[i], &n_days[i]);
}

void display(int size) {
    int total = 0;
    for (int i = 0; i < size; i++) {
        total += n_days[i];

        printf("\nFor Patient [%d]: Registration No: [%d]", i + 1, regNumbers[i]);
    }

    printf("\n\nTotal admitted days: [%d]", total);
}
