#include <stdio.h>
#include <stdlib.h>

struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
};

/* Function prototypes */
unsigned int menu(void);
void textFile(FILE *);
void updateRecord(FILE *);
void newRecord(FILE *);
void deleteRecord(FILE *);
void displayAccount(FILE *);
void displayAll(FILE *);
void applyInterest(FILE *);

int main()
{
    FILE *cfPtr;

    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        printf("File could not be opened.\n");
        exit(1);
    }

    unsigned int choice;
    while ((choice = menu()) != 8)
    {
        switch (choice)
        {
        case 1: textFile(cfPtr); break;
        case 2: updateRecord(cfPtr); break;
        case 3: newRecord(cfPtr); break;
        case 4: deleteRecord(cfPtr); break;
        case 5: displayAccount(cfPtr); break;
        case 6: displayAll(cfPtr); break;
        case 7: applyInterest(cfPtr); break;
        default: puts("Invalid choice");
        }
    }

    fclose(cfPtr);
    return 0;
}

/* Menu */
unsigned int menu(void)
{
    unsigned int choice;
    printf("\n--- BANK MENU ---\n"
           "1. Create text file\n"
           "2. Update account\n"
           "3. Add new account\n"
           "4. Delete account\n"
           "5. View one account\n"
           "6. View all accounts\n"
           "7. Apply interest\n"
           "8. Exit\n"
           "Choice: ");
    scanf("%u", &choice);
    return choice;
}

/* Create formatted text file */
void textFile(FILE *readPtr)
{
    FILE *writePtr = fopen("accounts.txt", "w");
    struct clientData client = {0};

    rewind(readPtr);
    fprintf(writePtr, "%-6s %-15s %-10s %10s\n",
            "Acct", "Last Name", "First Name", "Balance");

    while (fread(&client, sizeof(client), 1, readPtr))
    {
        if (client.acctNum != 0)
        {
            fprintf(writePtr, "%-6d %-15s %-10s %10.2f\n",
                    client.acctNum, client.lastName,
                    client.firstName, client.balance);
        }
    }

    fclose(writePtr);
    puts("Text file created successfully.");
}

/* Update record */
void updateRecord(FILE *fPtr)
{
    unsigned int acc;
    double amount;
    struct clientData client = {0};

    printf("Enter account number: ");
    scanf("%u", &acc);

    fseek(fPtr, (acc - 1) * sizeof(client), SEEK_SET);
    fread(&client, sizeof(client), 1, fPtr);

    if (client.acctNum == 0)
    {
        puts("Account not found.");
        return;
    }

    printf("Current balance: %.2f\n", client.balance);
    printf("Enter amount (+ deposit / - withdraw): ");
    scanf("%lf", &amount);

    client.balance += amount;

    fseek(fPtr, -sizeof(client), SEEK_CUR);
    fwrite(&client, sizeof(client), 1, fPtr);

    puts("Account updated.");
}

/* Add new record */
void newRecord(FILE *fPtr)
{
    struct clientData client = {0};
    unsigned int acc;

    printf("Enter new account number: ");
    scanf("%u", &acc);

    fseek(fPtr, (acc - 1) * sizeof(client), SEEK_SET);
    fread(&client, sizeof(client), 1, fPtr);

    if (client.acctNum != 0)
    {
        puts("Account already exists.");
        return;
    }

    printf("Enter Last Name First Name Balance: ");
    scanf("%14s %9s %lf",
          client.lastName, client.firstName, &client.balance);

    client.acctNum = acc;

    fseek(fPtr, (acc - 1) * sizeof(client), SEEK_SET);
    fwrite(&client, sizeof(client), 1, fPtr);

    puts("New account added.");
}

/* Delete record */
void deleteRecord(FILE *fPtr)
{
    struct clientData client = {0};
    struct clientData blank = {0};
    unsigned int acc;

    printf("Enter account number to delete: ");
    scanf("%u", &acc);

    fseek(fPtr, (acc - 1) * sizeof(client), SEEK_SET);
    fread(&client, sizeof(client), 1, fPtr);

    if (client.acctNum == 0)
    {
        puts("Account does not exist.");
        return;
    }

    fseek(fPtr, (acc - 1) * sizeof(client), SEEK_SET);
    fwrite(&blank, sizeof(client), 1, fPtr);

    puts("Account deleted.");
}

/* View one account */
void displayAccount(FILE *fPtr)
{
    struct clientData client = {0};
    unsigned int acc;

    printf("Enter account number: ");
    scanf("%u", &acc);

    fseek(fPtr, (acc - 1) * sizeof(client), SEEK_SET);
    fread(&client, sizeof(client), 1, fPtr);

    if (client.acctNum == 0)
    {
        puts("Account not found.");
        return;
    }

    printf("\nAccount: %d\nName: %s %s\nBalance: %.2f\n",
           client.acctNum, client.firstName,
           client.lastName, client.balance);
}

/* View all accounts */
void displayAll(FILE *fPtr)
{
    struct clientData client = {0};
    rewind(fPtr);

    puts("\n--- ALL ACCOUNTS ---");
    while (fread(&client, sizeof(client), 1, fPtr))
    {
        if (client.acctNum != 0)
        {
            printf("%d | %s %s | %.2f\n",
                   client.acctNum,
                   client.firstName,
                   client.lastName,
                   client.balance);
        }
    }
}

/* Apply interest */
void applyInterest(FILE *fPtr)
{
    struct clientData client = {0};
    unsigned int acc;
    double rate;

    printf("Enter account number: ");
    scanf("%u", &acc);

    printf("Enter interest rate (%%): ");
    scanf("%lf", &rate);

    fseek(fPtr, (acc - 1) * sizeof(client), SEEK_SET);
    fread(&client, sizeof(client), 1, fPtr);

    if (client.acctNum == 0)
    {
        puts("Account not found.");
        return;
    }

    client.balance += client.balance * rate / 100;

    fseek(fPtr, -sizeof(client), SEEK_CUR);
    fwrite(&client, sizeof(client), 1, fPtr);

    puts("Interest applied successfully.");
}