#include <stdio.h>
#include <stdlib.h>

int *registered[3];   /* one dynamic array of student IDs per course */
int active[3];        /* active registration count per course */
int allocated[3];     /* allocated slots per course */

char *courseNames[3] = {
    "Data Structures",
    "Operating Systems",
    "Computer Networks"
};

int findStudent(int c, int id);
void registerStudent(void);
void cancelRegistration(void);
void displayAll(void);

int main(void) {
    int i;
    int choice;

    printf("Online Course Registration System.\n\n");

    for (i = 0; i < 3; i++) {
        registered[i] = (int *)malloc(2 * sizeof(int));
        if (registered[i] == NULL) {
            printf("\nmalloc Failed.");
            return -1;
        }
        allocated[i] = 2;
        active[i] = 0;
    }

    while (1) {
        printf("\n1. Register a student\n");
        printf("2. Cancel a registration\n");
        printf("3. Display all registrations\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1)
            registerStudent();
        else if (choice == 2)
            cancelRegistration();
        else if (choice == 3)
            displayAll();
        else if (choice == 4)
            break;
        else
            printf("Invalid option.\n");
    }

    for (i = 0; i < 3; i++)
        free(registered[i]);

    return 0;
}

int findStudent(int c, int id) {
    int i;
    for (i = 0; i < active[c]; i++) {
        if (registered[c][i] == id)
            return i;
    }
    return -1;
}

void registerStudent(void) {
    int c, id, newCap;
    int *temp;

    printf("\nSelect a course:\n");
    for (c = 0; c < 3; c++)
        printf("  %d. %s (%d registered)\n", c + 1, courseNames[c], active[c]);
    printf("Course number: ");
    scanf("%d", &c);
    c--;

    printf("Enter student ID: ");
    scanf("%d", &id);

    if (active[c] == allocated[c]) {
        newCap = allocated[c] * 2;
        temp = (int *)realloc(registered[c], newCap * sizeof(int));
        if (temp == NULL) {
            printf("\nrealloc failed. Registration not saved.\n");
            return;
        }
        registered[c] = temp;
        allocated[c] = newCap;
    }

    registered[c][active[c]] = id;
    active[c]++;
}

void cancelRegistration(void) {
    int c, id, idx, i;

    printf("\nSelect a course:\n");
    for (c = 0; c < 3; c++)
        printf("  %d. %s (%d registered)\n", c + 1, courseNames[c], active[c]);
    printf("Course number: ");
    scanf("%d", &c);
    c--;

    printf("Enter student ID to cancel: ");
    scanf("%d", &id);

    idx = findStudent(c, id);

    for (i = idx; i < active[c] - 1; i++)
        registered[c][i] = registered[c][i + 1];

    active[c]--;

}

void displayAll(void) {
    int c, i;

    printf("\nCurrent Registrations \n");
    for (c = 0; c < 3; c++) {
        printf("\n%s (%d active, %d slots allocated):\n",
               courseNames[c], active[c], allocated[c]);
        if (active[c] == 0)
            printf("  No active registrations.\n");
        for (i = 0; i < active[c]; i++)
            printf("  - Student ID: %d\n", registered[c][i]);
    }
}
