#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 200
#define DATE_LEN 20
#define NAME_LEN 50
#define TYPE_LEN 20

typedef struct {
    char date[DATE_LEN];
    char type[TYPE_LEN];
    double amount;
    double balanceAfter;
} Transaction;

typedef struct {
    char name[NAME_LEN];
    int accountNumber;
    char accountType[TYPE_LEN];
    double balance;
    char creationDate[DATE_LEN];
    char lastTransactionDate[DATE_LEN];
    Transaction history[MAX_TRANSACTIONS];
    int transactionCount;
} BankAccount;

double minBalance(const char *type) {
    if (strcasecmp(type, "Savings") == 0) return 1000.0;
    if (strcasecmp(type, "Current") == 0) return 5000.0;
    if (strcasecmp(type, "Fixed") == 0) return 10000.0;
    return 0.0;
}

double interestRate(const char *type) {
    if (strcasecmp(type, "Savings") == 0) return 0.04;
    if (strcasecmp(type, "Fixed") == 0) return 0.07;
    return 0.0;
}

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
    }
}

void addTransaction(BankAccount *acct, const char *date, const char *type, double amount) {
    if (acct->transactionCount >= MAX_TRANSACTIONS) return;
    Transaction *t = &acct->history[acct->transactionCount++];
    strncpy(t->date, date, DATE_LEN-1);
    t->date[DATE_LEN-1] = '\0';
    strncpy(t->type, type, TYPE_LEN-1);
    t->type[TYPE_LEN-1] = '\0';
    t->amount = amount;
    t->balanceAfter = acct->balance;
    strncpy(acct->lastTransactionDate, date, DATE_LEN-1);
    acct->lastTransactionDate[DATE_LEN-1] = '\0';
}

void createAccount(BankAccount accounts[], int *count) {
    if (*count >= MAX_ACCOUNTS) {
        printf("Maximum accounts reached.\n");
        return;
    }
    BankAccount *a = &accounts[*count];
    char temp[TYPE_LEN];
    printf("Enter customer name: ");
    readLine(a->name, NAME_LEN);
    printf("Enter account number: ");
    while (scanf("%d", &a->accountNumber) != 1) {
        while (getchar() != '\n');
        printf("Invalid. Enter again: ");
    }
    while (getchar() != '\n');
    printf("Enter account type (Savings/Current/Fixed): ");
    readLine(temp, TYPE_LEN);
    if (strcasecmp(temp, "Fixed Deposit") == 0) strncpy(a->accountType, "Fixed", TYPE_LEN-1);
    else strncpy(a->accountType, temp, TYPE_LEN-1);
    a->accountType[TYPE_LEN-1] = '\0';
    if (!(strcasecmp(a->accountType,"Savings")==0 || strcasecmp(a->accountType,"Current")==0 || strcasecmp(a->accountType,"Fixed")==0))
        strncpy(a->accountType, "Savings", TYPE_LEN-1);
    double min = minBalance(a->accountType);
    printf("Minimum opening balance: $%.2f\n", min);
    printf("Enter opening balance: ");
    while (scanf("%lf", &a->balance) != 1 || a->balance < min) {
        while (getchar() != '\n');
        printf("Must be >= %.2f. Enter again: ", min);
    }
    while (getchar() != '\n');
    printf("Enter account creation date (dd/mm/yyyy): ");
    readLine(a->creationDate, DATE_LEN);
    if (strlen(a->creationDate) == 0) strcpy(a->creationDate, "01/01/1970");
    a->transactionCount = 0;
    strncpy(a->lastTransactionDate, a->creationDate, DATE_LEN-1);
    addTransaction(a, a->creationDate, "Deposit", a->balance);
    (*count)++;
    printf("Account created successfully.\n");
}

int findAccountByNumber(BankAccount accounts[], int count, int number) {
    for (int i=0; i<count; i++)
        if (accounts[i].accountNumber == number) return i;
    return -1;
}

int findAccountByName(BankAccount accounts[], int count, const char *name) {
    for (int i=0; i<count; i++)
        if (strcasecmp(accounts[i].name, name) == 0) return i;
    return -1;
}

void deposit(BankAccount accounts[], int count) {
    int accNo;
    char date[DATE_LEN];
    double amount;
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) return;
    while (getchar() != '\n');
    int idx = findAccountByNumber(accounts, count, accNo);
    if (idx == -1) { printf("Account not found.\n"); return; }
    BankAccount *a = &accounts[idx];
    printf("Enter deposit amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) return;
    while (getchar() != '\n');
    printf("Enter transaction date: ");
    readLine(date, DATE_LEN);
    if (strlen(date)==0) strcpy(date, a->lastTransactionDate);
    a->balance += amount;
    addTransaction(a, date, "Deposit", amount);
    printf("Deposit successful. New balance: %.2f\n", a->balance);
}

void withdraw(BankAccount accounts[], int count) {
    int accNo;
    char date[DATE_LEN];
    double amount;
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) return;
    while (getchar() != '\n');
    int idx = findAccountByNumber(accounts, count, accNo);
    if (idx == -1) { printf("Account not found.\n"); return; }
    BankAccount *a = &accounts[idx];
    printf("Enter withdrawal amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) return;
    while (getchar() != '\n');
    double min = minBalance(a->accountType);
    if (a->balance - amount < min) {
        printf("Withdrawal denied. Balance cannot go below %.2f\n", min);
        return;
    }
    printf("Enter transaction date: ");
    readLine(date, DATE_LEN);
    if (strlen(date)==0) strcpy(date, a->lastTransactionDate);
    a->balance -= amount;
    addTransaction(a, date, "Withdrawal", amount);
    printf("Withdrawal successful. New balance: %.2f\n", a->balance);
}

void showAccountDetails(BankAccount accounts[], int count) {
    int accNo;
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) return;
    while (getchar() != '\n');
    int idx = findAccountByNumber(accounts, count, accNo);
    if (idx == -1) { printf("Account not found.\n"); return; }
    BankAccount *a = &accounts[idx];
    printf("\n--- Account Details ---\n");
    printf("Name: %s\nAccount Number: %d\nType: %s\nBalance: %.2f\nCreated: %s\nLast Transaction: %s\nTransactions: %d\n",
        a->name, a->accountNumber, a->accountType, a->balance, a->creationDate, a->lastTransactionDate, a->transactionCount);
}

void showTransactionHistory(BankAccount accounts[], int count) {
    int accNo;
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) return;
    while (getchar() != '\n');
    int idx = findAccountByNumber(accounts, count, accNo);
    if (idx == -1) { printf("Account not found.\n"); return; }
    BankAccount *a = &accounts[idx];
    printf("\n--- Transaction History ---\n");
    printf("%-12s %-12s %-10s %-12s\n", "Date", "Type", "Amount", "Balance");
    for (int i=0; i<a->transactionCount; i++) {
        Transaction *t = &a->history[i];
        double displayAmount = t->amount;
        if (strcasecmp(t->type, "Withdrawal") == 0) displayAmount = -t->amount;
        printf("%-12s %-12s %-10.2f %-12.2f\n", t->date, t->type, displayAmount, t->balanceAfter);
    }
}

void searchByName(BankAccount accounts[], int count) {
    char name[NAME_LEN];
    printf("Enter full name to search: ");
    readLine(name, NAME_LEN);
    int found = 0;
    for (int i=0; i<count; i++) {
        if (strcasecmp(accounts[i].name, name) == 0) {
            BankAccount *a = &accounts[i];
            printf("\n--- Account Found ---\nName: %s\nAccount Number: %d\nType: %s\nBalance: %.2f\nCreated: %s\nLast Transaction: %s\n",
                a->name, a->accountNumber, a->accountType, a->balance, a->creationDate, a->lastTransactionDate);
            found = 1;
        }
    }
    if (!found) printf("No account found with name '%s'.\n", name);
}

void calculateInterest(BankAccount accounts[], int count) {
    int accNo;
    double years;
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) return;
    while (getchar() != '\n');
    int idx = findAccountByNumber(accounts, count, accNo);
    if (idx == -1) { printf("Account not found.\n"); return; }
    BankAccount *a = &accounts[idx];
    printf("Enter number of years: ");
    if (scanf("%lf", &years) != 1 || years <= 0) return;
    while (getchar() != '\n');
    double rate = interestRate(a->accountType);
    if (rate <= 0.0) { printf("This account type has no interest.\n"); return; }
    double interest = a->balance * rate * years;
    printf("Interest for %.2f years: %.2f\nBalance after interest: %.2f\n", years, interest, a->balance + interest);
}

int main() {
    BankAccount accounts[MAX_ACCOUNTS];
    int count = 0;
    int choice;
    printf("=== Bank Account Management System ===\n");
    do {
        printf("\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Show Account Details\n5. Show Transaction History\n6. Search by Name\n7. Calculate Interest\n0. Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) break;
        while (getchar() != '\n');
        switch(choice) {
            case 1: createAccount(accounts, &count); break;
            case 2: deposit(accounts, count); break;
            case 3: withdraw(accounts, count); break;
            case 4: showAccountDetails(accounts, count); break;
            case 5: showTransactionHistory(accounts, count); break;
            case 6: searchByName(accounts, count); break;
            case 7: calculateInterest(accounts, count); break;
            case 0: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
