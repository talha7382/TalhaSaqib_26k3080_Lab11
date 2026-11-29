#include <stdio.h>
#include <stdlib.h>

void display(int *registration_numbers, int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("\nfor student [%d]: [%d]\n", i + 1, registration_numbers[i]);
    }

}

int main(void) {

    int n1, n2;
    char choice = 'y';

    printf("Enter the number of students who want to register: ");
    scanf("%d", &n1);

    int current = n1;

    int *registration_numbers = (int *)calloc(n1, sizeof(int));

    if (registration_numbers == NULL)
        return -1;

    for (int i = 0; i < n1; i++) {
    printf("Enter registration number for student %d: ", i + 1);
    scanf("%d", &registration_numbers[i]);
    }

    display(registration_numbers, current);

    while (1) {
        printf("\n\nDo more students want to register? Enter 'y' or 'n'\n");
        scanf(" %c", &choice);
        if (choice == 'n')
            break;

        printf("\nEnter new number of students: ");
        scanf("%d", &n2);

        int old = current;
        current += n2;

        int *temp = (int *)realloc(registration_numbers, current * sizeof(int));

        if (temp == NULL) {
            printf("Failed");
            free(registration_numbers);
            return -1;
        }
        registration_numbers = temp;

        for (int i = old; i < current; i++) {
        printf("Enter registration number for student %d: ", i + 1);
        scanf("%d", &registration_numbers[i]);
        }

        display(registration_numbers, current);
    }

    free(registration_numbers);
}
