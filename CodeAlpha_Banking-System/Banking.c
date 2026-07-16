#include <stdio.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void deposit();
void withdraw();
void balanceEnquiry();

int main() {
    int choice;

    while (1) {
        printf("\n----- BANK ACCOUNT MANAGEMENT SYSTEM -----\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: deposit(); break;
            case 2: withdraw(); break;
            case 3: balanceEnquiry(); break;
            case 4: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}

void deposit() {
    struct Account acc;
    int accNo, found = 0;
    float amount;

    printf("Enter Account No: ");
    scanf("%d", &accNo);
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    FILE *fp = fopen("accounts.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp != NULL) {
        while (fscanf(fp, "%d %s %f", &acc.accNo, acc.name, &acc.balance) != EOF) {
            if (acc.accNo == accNo) {
                acc.balance += amount;
                found = 1;
            }
            fprintf(temp, "%d %s %.2f\n", acc.accNo, acc.name, acc.balance);
        }
        fclose(fp);
    }
    fclose(temp);

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    if (found) {
        printf("Amount deposited successfully!\n");
    } else {
        /* New account, ask for name and create it */
        fp = fopen("accounts.txt", "a");
        printf("Account not found. Enter Name to create new account: ");
        scanf("%s", acc.name);
        fprintf(fp, "%d %s %.2f\n", accNo, acc.name, amount);
        fclose(fp);
        printf("New account created and amount deposited!\n");
    }
}

void withdraw() {
    struct Account acc;
    int accNo, found = 0;
    float amount;

    printf("Enter Account No: ");
    scanf("%d", &accNo);
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    FILE *fp = fopen("accounts.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL) {
        printf("No accounts found!\n");
        fclose(temp);
        remove("temp.txt");
        return;
    }

    while (fscanf(fp, "%d %s %f", &acc.accNo, acc.name, &acc.balance) != EOF) {
        if (acc.accNo == accNo) {
            found = 1;
            if (acc.balance >= amount) {
                acc.balance -= amount;
                printf("Amount withdrawn successfully!\n");
            } else {
                printf("Insufficient balance!\n");
            }
        }
        fprintf(temp, "%d %s %.2f\n", acc.accNo, acc.name, acc.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    if (!found)
        printf("Account not found!\n");
}

void balanceEnquiry() {
    struct Account acc;
    int accNo, found = 0;

    printf("Enter Account No: ");
    scanf("%d", &accNo);

    FILE *fp = fopen("accounts.txt", "r");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &acc.accNo, acc.name, &acc.balance) != EOF) {
        if (acc.accNo == accNo) {
            printf("Account No: %d\n", acc.accNo);
            printf("Name: %s\n", acc.name);
            printf("Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found!\n");
}