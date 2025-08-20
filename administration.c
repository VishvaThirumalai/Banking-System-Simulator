#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 100
#define MAX_BRANCH_NAME_LENGTH 50
#define MAX_LOCATION_LENGTH 50

// Define a structure for an employee
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char designation[MAX_NAME_LENGTH];
    double salary;
    char branchName[MAX_BRANCH_NAME_LENGTH];
} Employee;

// Define a structure for an ATM
typedef struct {
    char location[MAX_LOCATION_LENGTH];
    int cash;
} ATM;

// Define a structure for a branch
typedef struct {
    char name[MAX_BRANCH_NAME_LENGTH];
    char location[MAX_LOCATION_LENGTH];
    int numOfEmployees;
    int numOfATMs;
} Branch;

// Define a structure for a hardware component
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    double price;
    char branch_name[MAX_BRANCH_NAME_LENGTH];
    char branch_location[MAX_LOCATION_LENGTH];
} HardwareComponent;

// Function prototypes
int generateEmpID(Employee *employees, int empCount);
int generateComponentID(HardwareComponent *components, int compCount);
int loadEmployees(Employee *employees, const char *filename);
void saveEmployees(Employee *employees, int empCount, const char *filename);
int loadATMs(ATM *atms, const char *filename);
void saveATMs(ATM *atms, int atmCount, const char *filename);
int loadBranches(Branch *branches, const char *filename);
void saveBranches(Branch *branches, int branchCount, const char *filename);
int loadHardwareComponents(HardwareComponent *components, const char *filename);
void saveHardwareComponents(HardwareComponent *components, int compCount, const char *filename);
void addEmployee(Employee *employees, int *empCount, Branch *branches, int branchCount);
void viewEmployees(Employee *employees, int empCount);
void updateSalary(Employee *employees, int empCount);
void deleteEmployee(Employee *employees, int *empCount);
void updateATM(ATM *atms, int atmCount);
void updateBranch(Branch *branches, int branchCount);
void updateHardwareComponent(HardwareComponent *components, int compCount);

// Main function
int main() {
    Employee employees[100];
    ATM atms[50];
    Branch branches[50];
    HardwareComponent hardwareComponents[50];
    
    int empCount = loadEmployees(employees, "employees.txt");
    int atmCount = loadATMs(atms, "atms.txt");
    int branchCount = loadBranches(branches, "branches.txt");
    int compCount = loadHardwareComponents(hardwareComponents, "hardware_components.txt");

    int choice;
    do {
        printf("\nBank Management System\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Update Employee Salary\n");
        printf("4. Delete Employee\n");
        printf("5. Update ATM\n");
        printf("6. Update Branch\n");
        printf("7. Update Hardware Component\n");
        printf("8. Save All Data\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEmployee(employees, &empCount, branches, branchCount);
                break;
            case 2:
                viewEmployees(employees, empCount);
                break;
            case 3:
                updateSalary(employees, empCount);
                break;
            case 4:
                deleteEmployee(employees, &empCount);
                break;
            case 5:
                updateATM(atms, atmCount);
                break;
            case 6:
                updateBranch(branches, branchCount);
                break;
            case 7:
                updateHardwareComponent(hardwareComponents, compCount);
                break;
            case 8:
                saveEmployees(employees, empCount, "employees.txt");
                saveATMs(atms, atmCount, "atms.txt");
                saveBranches(branches, branchCount, "branches.txt");
                saveHardwareComponents(hardwareComponents, compCount, "hardware_components.txt");
                break;
            case 9:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 9);

    return 0;
}

// Function to generate a unique employee ID
int generateEmpID(Employee *employees, int empCount) {
    return empCount + 1;
}

// Function to generate a unique ID for hardware components
int generateComponentID(HardwareComponent *components, int compCount) {
    srand(time(NULL));
    return rand() % 10000 + 1;
}

// Function to load employees from file
int loadEmployees(Employee *employees, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file for reading employees");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%d %s %s %lf %s", &employees[count].id, employees[count].name,
                  employees[count].designation, &employees[count].salary, employees[count].branchName) != EOF) {
        count++;
    }

    fclose(file);
    return count;
}

// Function to save employees to file
void saveEmployees(Employee *employees, int empCount, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file for saving employees");
        return;
    }

    for (int i = 0; i < empCount; i++) {
        fprintf(file, "%d %s %s %.2lf %s\n", employees[i].id, employees[i].name,
                employees[i].designation, employees[i].salary, employees[i].branchName);
    }

    fclose(file);
    printf("Employee details saved successfully.\n");
}

// Function to load ATMs from file
int loadATMs(ATM *atms, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file for reading ATMs");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%s %d", atms[count].location, &atms[count].cash) != EOF) {
        count++;
    }

    fclose(file);
    return count;
}

// Function to save ATMs to file
void saveATMs(ATM *atms, int atmCount, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file for saving ATMs");
        return;
    }

    for (int i = 0; i < atmCount; i++) {
        fprintf(file, "%s %d\n", atms[i].location, atms[i].cash);
    }

    fclose(file);
    printf("ATM details saved successfully.\n");
}

// Function to load branches from file
int loadBranches(Branch *branches, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file for reading branches");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%s %s %d %d", branches[count].name, branches[count].location,
                  &branches[count].numOfEmployees, &branches[count].numOfATMs) != EOF) {
        count++;
    }

    fclose(file);
    return count;
}

// Function to save branches to file
void saveBranches(Branch *branches, int branchCount, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file for saving branches");
        return;
    }

    for (int i = 0; i < branchCount; i++) {
        fprintf(file, "%s %s %d %d\n", branches[i].name, branches[i].location,
                branches[i].numOfEmployees, branches[i].numOfATMs);
    }

    fclose(file);
    printf("Branch details saved successfully.\n");
}

// Function to load hardware components from file
int loadHardwareComponents(HardwareComponent *components, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file for reading hardware components");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%d %s %lf %s %s", &components[count].id, components[count].name,
                  &components[count].price, components[count].branch_name, components[count].branch_location) != EOF) {
        count++;
    }

    fclose(file);
    return count;
}

// Function to save hardware components to file
void saveHardwareComponents(HardwareComponent *components, int compCount, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file for saving hardware components");
        return;
    }

    for (int i = 0; i < compCount; i++) {
        fprintf(file, "%d %s %.2lf %s %s\n", components[i].id, components[i].name,
                components[i].price, components[i].branch_name, components[i].branch_location);
    }

    fclose(file);
    printf("Hardware component details saved successfully.\n");
}

// Function to add an employee
void addEmployee(Employee *employees, int *empCount, Branch *branches, int branchCount) {
    printf("Enter employee details\n");
    employees[*empCount].id = generateEmpID(employees, *empCount);
    printf("Enter name: ");
    scanf("%s", employees[*empCount].name);
    printf("Enter designation: ");
    scanf("%s", employees[*empCount].designation);
    printf("Enter salary: ");
    scanf("%lf", &employees[*empCount].salary);
    printf("Enter branch name: ");
    scanf("%s", employees[*empCount].branchName);

    (*empCount)++;
}

// Function to view all employees
void viewEmployees(Employee *employees, int empCount) {
    printf("\nEmployee Details:\n");
    for (int i = 0; i < empCount; i++) {
        printf("ID: %d, Name: %s, Designation: %s, Salary: %.2lf, Branch: %s\n",
               employees[i].id, employees[i].name, employees[i].designation, employees[i].salary, employees[i].branchName);
    }
}

// Function to update employee salary
void updateSalary(Employee *employees, int empCount) {
    int id;
    printf("Enter employee ID to update salary: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < empCount; i++) {
        if (employees[i].id == id) {
            printf("Enter new salary for %s: ", employees[i].name);
            scanf("%lf", &employees[i].salary);
            printf("Salary updated successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Employee with ID %d not found.\n", id);
    }
}

// Function to delete an employee
void deleteEmployee(Employee *employees, int *empCount) {
    int id;
    printf("Enter employee ID to delete: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < *empCount; i++) {
        if (employees[i].id == id) {
            for (int j = i; j < *empCount - 1; j++) {
                employees[j] = employees[j + 1];
            }
            (*empCount)--;
            printf("Employee with ID %d deleted successfully.\n", id);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Employee with ID %d not found.\n", id);
    }
}

// Function to update ATM details
void updateATM(ATM *atms, int atmCount) {
    char location[MAX_LOCATION_LENGTH];
    printf("Enter the location of the ATM you want to update: ");
    scanf("%s", location);

    int found = 0;
    for (int i = 0; i < atmCount; i++) {
        if (strcmp(atms[i].location, location) == 0) {
            printf("Enter new cash balance: ");
            scanf("%d", &atms[i].cash);
            printf("ATM updated successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("ATM at location %s not found.\n", location);
    }
}

// Function to update branch details
void updateBranch(Branch *branches, int branchCount) {
    char branchName[MAX_BRANCH_NAME_LENGTH];
    printf("Enter the branch name you want to update: ");
    scanf("%s", branchName);

    int found = 0;
    for (int i = 0; i < branchCount; i++) {
        if (strcmp(branches[i].name, branchName) == 0) {
            printf("Enter new number of employees: ");
            scanf("%d", &branches[i].numOfEmployees);
            printf("Enter new number of ATMs: ");
            scanf("%d", &branches[i].numOfATMs);
            printf("Branch updated successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Branch %s not found.\n", branchName);
    }
}

// Function to update hardware component details
void updateHardwareComponent(HardwareComponent *components, int compCount) {
    int id;
    printf("Enter the ID of the hardware component you want to update: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < compCount; i++) {
        if (components[i].id == id) {
            printf("Enter new price for %s: ", components[i].name);
            scanf("%lf", &components[i].price);
            printf("Enter new branch name: ");
            scanf("%s", components[i].branch_name);
            printf("Enter new branch location: ");
            scanf("%s", components[i].branch_location);
            printf("Hardware component updated successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Hardware component with ID %d not found.\n", id);
    }
}
