#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_TRANS 100
#define MAX_ACCOUNTS 100

struct Transaction {
    char type[20];     
    float amount;
    char date[20];      
};
struct BankAccount {
    int accNumber;
    char name[50];
    char type[20];   
    float balance;

    float interestRate;
    float minBalance;
    char creationDate[20];
    char lastTransactionDate[20];
    struct Transaction history[MAX_TRANS];
    int transCount;
};
struct BankAccount accounts[MAX_ACCOUNTS];
int accCount = 0;
void getToday(char *dateStr) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(dateStr, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}
void createAccount() {
    struct BankAccount acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNumber);
    printf("Enter Name: ");
    getchar();
    fgets(acc.name, 50, stdin);
    acc.name[strcspn(acc.name, "\n")] = 0;
    printf("Choose Account Type:\n1. Savings\n2. Current\n3. Fixed Deposit\n");
    int option;
    scanf("%d", &option);
    if (option == 1) {
        strcpy(acc.type, "Savings");
        acc.minBalance = 1000;
        acc.interestRate = 4;
    }
    else if (option == 2) {
        strcpy(acc.type, "Current");
        acc.minBalance = 5000;
        acc.interestRate = 0;
    }
    else if (option == 3) {
        strcpy(acc.type, "Fixed Deposit");
        acc.minBalance = 10000;
        acc.interestRate = 7;
    }

    printf("Enter Initial Deposit: ");
    scanf("%f", &acc.balance);

    if (acc.balance < acc.minBalance) {
        printf("\nERROR: Minimum balance for %s is %.2f\n", acc.type, acc.minBalance);
        return;
    }
    getToday(acc.creationDate);
    strcpy(acc.lastTransactionDate, acc.creationDate);
    acc.transCount = 0;
    accounts[accCount++] = acc;
    printf("\nAccount Created Successfully!\n");
}
void deposit() {
    int num;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &num);

    for (int i = 0; i < accCount; i++) {
        if (accounts[i].accNumber == num) {
            printf("Enter Amount to Deposit: ");
            scanf("%f", &amount);
            accounts[i].balance += amount;
            struct Transaction t;
            strcpy(t.type, "Deposit");
            t.amount = amount;
            getToday(t.date);
            accounts[i].history[accounts[i].transCount++] = t;
            strcpy(accounts[i].lastTransactionDate, t.date);
            printf("Deposit Successful!\n");
            return;
        }
    }

    printf("Account Not Found!\n");
}
void withdraw() {
    int num;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &num);

    for (int i = 0; i < accCount; i++) {
        if (accounts[i].accNumber == num) {
            printf("Enter Amount to Withdraw: ");
            scanf("%f", &amount);

            if (accounts[i].balance - amount < accounts[i].minBalance) {
                printf("\nERROR: Cannot go below minimum balance %.2f\n", accounts[i].minBalance);
                return;
            }

            accounts[i].balance -= amount;
            struct Transaction t;
            strcpy(t.type, "Withdrawal");
            t.amount = amount;
            getToday(t.date);
            accounts[i].history[accounts[i].transCount++] = t;
            strcpy(accounts[i].lastTransactionDate, t.date);
            printf("Withdrawal Successful!\n");
            return;
        }
    }
    printf("Account Not Found!\n");
}
void showAccount() {
    int num;
    printf("\nEnter Account Number: ");
    scanf("%d", &num);

    for (int i = 0; i < accCount; i++) {
        if (accounts[i].accNumber == num) {

            printf("\n-------- ACCOUNT DETAILS --------\n");
            printf("Account Number: %d\n", accounts[i].accNumber);
            printf("Name: %s\n", accounts[i].name);
            printf("Type: %s\n", accounts[i].type);
            printf("Balance: %.2f\n", accounts[i].balance);
            printf("Interest Rate: %.1f%%\n", accounts[i].interestRate);
            printf("Minimum Balance: %.2f\n", accounts[i].minBalance);
            printf("Created On: %s\n", accounts[i].creationDate);
            printf("Last Transaction: %s\n", accounts[i].lastTransactionDate);

            printf("\n--- Transaction History ---\n");
            for (int j = 0; j < accounts[i].transCount; j++) {
                printf("%d. %s - %.2f on %s\n",
                       j + 1,
                       accounts[i].history[j].type,
                       accounts[i].history[j].amount,
                       accounts[i].history[j].date);
            }
            return;
        }
    }

    printf("Account Not Found!\n");
}
int main() {
    int choice;
    while (1) {
        printf("\n====== BANK ACCOUNT MANAGEMENT ======\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Show Account Details\n");
        printf("5. Exit\n");

        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: showAccount(); break;
            case 5: return 0;
            default: printf("Invalid Choice!\n");
        }
    }
    return 0;
}

