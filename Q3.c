#include <stdio.h>
#include <string.h>

#define MAX 100   // fixed size for Visual Studio C compiler

struct Employee {
    int id;
    char name[50];
    char designation[50];
    int salary;
};

void displayEmployees(struct Employee emp[], int n) {
    printf("\n--- Employee Records ---\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d\n", emp[i].id);
        printf("Name: %s\n", emp[i].name);
        printf("Designation: %s\n", emp[i].designation);
        printf("Salary: %d\n\n", emp[i].salary);
    }
}

void findHighestSalary(struct Employee emp[], int n) {
    int max = 0;

    for (int i = 1; i < n; i++) {
        if (emp[i].salary > emp[max].salary) {
            max = i;
        }
    }

    printf("\n--- Employee with Highest Salary ---\n");
    printf("ID: %d\n", emp[max].id);
    printf("Name: %s\n", emp[max].name);
    printf("Designation: %s\n", emp[max].designation);
    printf("Salary: %d\n", emp[max].salary);
}

void searchEmployee(struct Employee emp[], int n) {
    int choice;
    printf("\nSearch by:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int searchID;
        printf("Enter Employee ID: ");
        scanf("%d", &searchID);

        for (int i = 0; i < n; i++) {
            if (emp[i].id == searchID) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\n", emp[i].id);
                printf("Name: %s\n", emp[i].name);
                printf("Designation: %s\n", emp[i].designation);
                printf("Salary: %d\n", emp[i].salary);
                return;
            }
        }
        printf("Employee not found.\n");
    }

    else if (choice == 2) {
        char searchName[50];
        printf("Enter Employee Name: ");
        scanf("%s", searchName);

        for (int i = 0; i < n; i++) {
            if (strcmp(emp[i].name, searchName) == 0) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\n", emp[i].id);
                printf("Name: %s\n", emp[i].name);
                printf("Designation: %s\n", emp[i].designation);
                printf("Salary: %d\n", emp[i].salary);
                return;
            }
        }
        printf("Employee not found.\n");
    }
}

void updateSalaryBonus(struct Employee emp[], int n, int threshold) {
    for (int i = 0; i < n; i++) {
        if (emp[i].salary < threshold) {
            emp[i].salary = emp[i].salary + (emp[i].salary * 0.10);
        }
    }
}

int main() {
    int n;

    printf("Enter number of employees (max 100): ");
    scanf("%d", &n);

    if (n > MAX) {
        printf("Error: Maximum limit is 100.\n");
        return 0;
    }

    struct Employee emp[MAX];

    for (int i = 0; i < n; i++) {
        printf("\nEnter details of employee %d\n", i + 1);
        printf("ID: ");
        scanf("%d", &emp[i].id);

        printf("Name: ");
        scanf("%s", emp[i].name);

        printf("Designation: ");
        scanf("%s", emp[i].designation);

        printf("Salary: ");
        scanf("%d", &emp[i].salary);
    }

    displayEmployees(emp, n);
    findHighestSalary(emp, n);
    searchEmployee(emp, n);

    updateSalaryBonus(emp, n, 50000);

    printf("\nAfter Bonus Update:\n");
    displayEmployees(emp, n);

    return 0;
}
