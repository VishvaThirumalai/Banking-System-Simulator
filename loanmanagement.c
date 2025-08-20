#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    long long accountNumber;
    double loanAmount;
    char type[20];
    double interestRate;
    int term;
    char startDate[20];
    char status[10];
    int loanID;
} LoanDetails;

typedef struct {
    LoanDetails *loans;
    int size;
    int capacity;
} LoanList;

void initLoanList(LoanList *list) {
    list->size = 0;
    list->capacity = 10;
    list->loans = (LoanDetails *)malloc(sizeof(LoanDetails) * list->capacity);
    if (!list->loans) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
}

void loadLoansFromFile(LoanList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[256];
    fgets(line, sizeof(line), file); // Skip header line

    while (fgets(line, sizeof(line), file)) {
        LoanDetails loan;
        if (sscanf(line, "%d,%lld,%19[^,],%lf,%lf,%d,%9[^,],%19[^\n]",
                   &loan.loanID, &loan.accountNumber, loan.type, &loan.loanAmount,
                   &loan.interestRate, &loan.term, loan.status, loan.startDate) == 8) {
            if (list->size == list->capacity) {
                list->capacity *= 2;
                LoanDetails *newLoans = realloc(list->loans, sizeof(LoanDetails) * list->capacity);
                if (!newLoans) {
                    fprintf(stderr, "Error: Memory allocation failed during resizing.\n");
                    free(list->loans);
                    fclose(file);
                    exit(EXIT_FAILURE);
                }
                list->loans = newLoans;
            }
            list->loans[list->size++] = loan;
        } else {
            fprintf(stderr, "Invalid data in file: %s\n", line);
        }
    }
    fclose(file);
}

int generateUniqueLoanID(LoanList *list) {
    int id, unique;
    do {
        id = rand() % 10000 + 1;
        unique = 1;
        for (int i = 0; i < list->size; i++) {
            if (list->loans[i].loanID == id) {
                unique = 0;
                break;
            }
        }
    } while (!unique);
    return id;
}

int createLoan(LoanList *list, long long accountNumber, const char *type, int term, double amount, double interestRate) {
    LoanDetails loan;
    loan.loanID = generateUniqueLoanID(list);
    snprintf(loan.type, sizeof(loan.type), "%s", type);
    loan.accountNumber = accountNumber;
    loan.loanAmount = amount;
    loan.interestRate = interestRate;
    loan.term = term;
    snprintf(loan.status, sizeof(loan.status), "active");

    // Get current date
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(loan.startDate, sizeof(loan.startDate), "%Y-%m-%d", t);

    if (list->size == list->capacity) {
        list->capacity *= 2;
        LoanDetails *newLoans = realloc(list->loans, sizeof(LoanDetails) * list->capacity);
        if (!newLoans) {
            fprintf(stderr, "Error: Memory allocation failed during resizing.\n");
            free(list->loans);
            exit(EXIT_FAILURE);
        }
        list->loans = newLoans;
    }
    list->loans[list->size++] = loan;

    printf("Loan created successfully! Loan ID: %d\n", loan.loanID);
    return loan.loanID;
}

void saveLoansToFile(LoanList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file for writing");
        return;
    }

    fprintf(file, "LoanID,AccountNumber,Type,LoanAmount,InterestRate,Term,Status,StartDate\n");
    for (int i = 0; i < list->size; i++) {
        LoanDetails *loan = &list->loans[i];
        fprintf(file, "%d,%lld,%s,%.2f,%.2f,%d,%s,%s\n",
                loan->loanID, loan->accountNumber, loan->type, loan->loanAmount,
                loan->interestRate, loan->term, loan->status, loan->startDate);
    }
    fclose(file);
    printf("Data successfully saved to file.\n");
}

void viewLoanDetails(LoanList *list, int loanID) {
    if (list->size == 0) {
        printf("No loans available to display.\n");
        return;
    }

    for (int i = 0; i < list->size; i++) {
        if (list->loans[i].loanID == loanID) {
            LoanDetails *loan = &list->loans[i];
            printf("Loan ID: %d\nAccount Number: %lld\nType: %s\nLoan Amount: %.2f\n"
                   "Interest Rate: %.2f\nTerm: %d\nStart Date: %s\nStatus: %s\n",
                   loan->loanID, loan->accountNumber, loan->type, loan->loanAmount,
                   loan->interestRate, loan->term, loan->startDate, loan->status);
            return;
        }
    }
    printf("Loan with ID %d not found.\n", loanID);
}

int main() {
    LoanList list;
    initLoanList(&list);

    srand(time(NULL)); // Seed the random number generator

    loadLoansFromFile(&list, "loandetails.csv");

    long long accountNumber;
    char type[20];
    int term;
    double amount, interestRate;

    printf("Enter Account Number: ");
    scanf("%lld", &accountNumber);
    printf("Enter Loan Type: ");
    scanf("%19s", type);
    printf("Enter Term (in months): ");
    scanf("%d", &term);
    printf("Enter Loan Amount: ");
    scanf("%lf", &amount);
    printf("Enter Interest Rate: ");
    scanf("%lf", &interestRate);

    int loanID = createLoan(&list, accountNumber, type, term, amount, interestRate);

    saveLoansToFile(&list, "loandetails.csv");
    viewLoanDetails(&list, loanID);

    free(list.loans);
    return 0;
}
