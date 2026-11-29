#include <stdio.h>
#include <stdlib.h>

int *ids, *noTickets;

void enterInfo(int i);

int main(void) {
    printf("Cinema Ticket Booking System.\n\n");

    int n1, n2;
    int choice;
    int i;

    printf("Enter Number of customers: ");
    scanf("%d", &n1);

    int current = n1;

    ids = (int *)malloc(n1 * sizeof(int));
    noTickets = (int *)malloc(n1 * sizeof(int));

    if (ids == NULL || noTickets == NULL) {
        printf("\nmalloc Failed.");
        return -1;
    }

    for (i = 0; i < current; i++)
        enterInfo(i);

    while (1) {
        printf("\nAnymore customers? [1 for Yes] [0 for No]:\n");
        scanf("%d", &choice);
        if (!choice)
            break;
        
        printf("\nEnter number of new customers:\n");
        scanf("%d", &n2);

        int old = current;
        current += n2;

        int *temp1 = (int *)realloc(ids, current * sizeof(int));
        int *temp2 = (int *)realloc(noTickets, current * sizeof(int));

        if (temp1 == NULL || temp2 == NULL) {
            printf("\n\nrealloc failed");
            return -1;
        }

        ids = temp1;
        noTickets = temp2;

        for (i = old; i < current; i++)
            enterInfo(i);
    }

    int total = 0;
    for (i = 0; i < current; i++) {
        printf("\nFor customer [%d]:", i + 1);
        printf("\nID [%d] and number of tickets [%d]\n", ids[i], noTickets[i]);
        total += noTickets[i];
    }

    printf("\nTotal tickets: [%d]", total);

    free(ids);
    free(noTickets);

    return 0;
}

void enterInfo(int i) {
    printf("\n\nFor Customer [%d]", i + 1);
    printf("\nEnter ID and number of tickets to book:\n");
    scanf("%d %d", &ids[i], &noTickets[i]);
}
