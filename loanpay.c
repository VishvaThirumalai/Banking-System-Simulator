#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024

// Structure to hold payment information
struct payment {
    int loanID;
    double interestAmount;
};

// Function to load interest data from file
void loadPaymentsFromFile(struct payment payments[], int *paymentCount) {
    FILE *file = fopen("interest_calculations.csv", "r");
    if (file == NULL) {
        printf("Failed to open file: interest_calculations.csv\n");
        return;
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), file); // Skip header line

    while (fgets(line, sizeof(line), file)) {
        int loanID;
        double interestAmount;
        if (sscanf(line, "%d,%lf", &loanID, &interestAmount) == 2) {
            payments[*paymentCount].loanID = loanID;
            payments[*paymentCount].interestAmount = interestAmount;
            (*paymentCount)++;
        } else {
            printf("Invalid data in file: %s", line);
        }
    }

    fclose(file);
}

// Function to make a payment
void makePayment(struct payment payments[], int paymentCount) {
    int loanID;
    double paymentAmount;

    printf("Enter Loan ID for payment: ");
    scanf("%d", &loanID);

    // Find the loan by ID
    struct payment *loanPayment = NULL;
    for (int i = 0; i < paymentCount; i++) {
        if (payments[i].loanID == loanID) {
            loanPayment = &payments[i];
            break;
        }
    }

    if (loanPayment == NULL) {
        printf("No payment due for Loan ID: %d\n", loanID);
        return;
    }

    printf("Interest Amount due: %.2lf\n", loanPayment->interestAmount);

    printf("Enter payment amount: ");
    scanf("%lf", &paymentAmount);

    char loanFilename[50];
    snprintf(loanFilename, sizeof(loanFilename), "loan_%d.txt", loanID);

    FILE *loanFile = fopen(loanFilename, "r+");
    if (loanFile == NULL) {
        printf("Failed to open loan file: %s\n", loanFilename);
        return;
    }

    // Read all lines from the loan file
    char lines[100][MAX_LINE_LENGTH];
    int lineCount = 0;

    while (fgets(lines[lineCount], sizeof(lines[lineCount]), loanFile)) {
        lineCount++;
    }

    fclose(loanFile);

    if (lineCount == 0) {
        printf("Loan file is empty.\n");
        return;
    }

    int nl = atoi(lines[0]);
    double currentAmount = 0.0;
    int validLineFound = 0;

    // Loop through the loan file to find the current loan amount
    for (int i = 9; i < lineCount; i++) {
        double amount;
        if (sscanf(lines[i], "%*lf,%lf", &amount) == 1) {
            currentAmount = amount;
            validLineFound = 1;
            break;
        }
    }

    if (!validLineFound) {
        printf("No valid lines found to process current amount.\n");
        return;
    }

    if (paymentAmount > currentAmount) {
        printf("Payment amount exceeds loan amount!\n");
        return;
    }

    currentAmount -= paymentAmount;

    // Update the loan file with new payment
    lines[0][0] = '0' + (nl + 1); // Increment payment count

    // Get current date
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    char date[20];
    strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", tm_now);

    // Prepare new record
    char newRecord[MAX_LINE_LENGTH];
    snprintf(newRecord, sizeof(newRecord), "%.2lf,%.2lf,%s\n", paymentAmount, currentAmount, date);

    // Open the loan file to write updated information
    loanFile = fopen(loanFilename, "w");
    if (loanFile == NULL) {
        printf("Failed to open loan file for writing: %s\n", loanFilename);
        return;
    }

    // Write all lines back, including the new payment record
    for (int i = 0; i < lineCount; i++) {
        fputs(lines[i], loanFile);
    }
    fputs(newRecord, loanFile);

    fclose(loanFile);

    printf("Payment of %.2lf made for Loan ID: %d\n", paymentAmount, loanID);
    printf("Updated Loan Amount: %.2lf\n", currentAmount);
}

// Function to view loan statement
void getLoanStatement() {
    int loanID;
    printf("Enter the Loan ID: ");
    scanf("%d", &loanID);

    char loanFilename[50];
    snprintf(loanFilename, sizeof(loanFilename), "loan_%d.txt", loanID);

    FILE *loanFile = fopen(loanFilename, "r");
    if (loanFile == NULL) {
        printf("Loan statement not found for Loan ID: %d\n", loanID);
        return;
    }

    printf("Loan Statement for Loan ID: %d\n", loanID);
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), loanFile)) {
        printf("%s", line);
    }

    fclose(loanFile);
}

int main() {
    struct payment payments[100];
    int paymentCount = 0;

    loadPaymentsFromFile(payments, &paymentCount);

    int choice;
    while (1) {
        printf("1. Make Payment\n2. View Loan Statement\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                makePayment(payments, paymentCount);
                break;
            case 2:
                getLoanStatement();
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
