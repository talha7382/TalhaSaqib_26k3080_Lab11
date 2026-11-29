#include <stdio.h>
#include <stdlib.h>

int *ids, *salaries;

int main(void) {

    printf("Employee Payroll Management System:\n");

    int n;

    printf("\nEnter the number of employees: ");
    scanf("%d", &n);

    ids = (int *)calloc(n, sizeof(int));
    salaries = (int *)calloc(n, sizeof(int));

    if (ids == NULL || salaries == NULL) {
        printf("\nMemory allocation failed.");
        return -1;
    }

    for(int i = 0; i < n; i++) {
        printf("\nFor employee [%d]:\n", i + 1);
        printf("\nEnter ID and salary: ");
        scanf("%d %d", &ids[i], &salaries[i]);
    }


    int total = 0;

    for (int i = 0; i < n; i++)
        total += salaries[i];

    float average = (float)total / (float)n;

    printf("\nTotal Salary Expenditure: [%d]\nAverage Salary: [%.2f]\n", total, average);

    for(int i = 0; i < n; i++)
        printf("\nFor Employee [%d]: ID [%d] and Salary: [%d]\n", i + 1, ids[i], salaries[i]);

    return 0;
}
