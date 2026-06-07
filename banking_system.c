/*
 * ============================================
 * PROJECT: BANKING SYSTEM CONSOLE
 * INTERN ID: CITS3437
 * NAME: Aditya Singla
 * WEEKS: 4 Weeks (3rd June - 1st July)
 * COMPANY: CodTech IT Solutions
 * ============================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define maximum number of accounts */
#define MAX_ACCOUNTS 100

/* Define file name to save account data */
#define FILE_NAME "accounts.dat"

/* Structure to store account details */
struct Account {
    int account_number;
    char name[50];
    float balance;
    char account_type[20]; /* Savings or Current */
};

/* Global array to store all accounts */
struct Account accounts[MAX_ACCOUNTS];

/* Global variable to track total number of accounts */
int total_accounts = 0;

/* Global variable for next account number */
int next_account_number = 1001;

/* ---- FUNCTION DECLARATIONS ---- */
void load_data();
void save_data();
void create_account();
void deposit_money();
void withdraw_money();
void check_balance();
void view_account();
void view_all_accounts();
void delete_account();
void display_menu();

/* ---- MAIN FUNCTION ---- */
int main() {
    int choice;

    /* Load existing accounts from file when program starts */
    load_data();

    printf("\n========================================\n");
    printf("   WELCOME TO ADITYA'S BANKING SYSTEM   \n");
    printf("========================================\n");

    /* Keep showing menu until user chooses to exit */
    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: create_account();   break;
            case 2: deposit_money();    break;
            case 3: withdraw_money();   break;
            case 4: check_balance();    break;
            case 5: view_account();     break;
            case 6: view_all_accounts(); break;
            case 7: delete_account();   break;
            case 8:
                /* Save data before exiting */
                save_data();
                printf("\nThank you for using Banking System!\n");
                printf("Goodbye, %s!\n\n", "Aditya");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}

/* ---- DISPLAY MENU ---- */
void display_menu() {
    printf("\n========== MAIN MENU ==========\n");
    printf("1. Create New Account\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Check Balance\n");
    printf("5. View Account Details\n");
    printf("6. View All Accounts\n");
    printf("7. Delete Account\n");
    printf("8. Exit\n");
    printf("================================\n");
}

/* ---- CREATE NEW ACCOUNT ---- */
void create_account() {
    /* Check if maximum account limit reached */
    if (total_accounts >= MAX_ACCOUNTS) {
        printf("\nSorry! Maximum account limit reached.\n");
        return;
    }

    struct Account new_acc;

    /* Assign unique account number */
    new_acc.account_number = next_account_number++;

    printf("\n--- CREATE NEW ACCOUNT ---\n");

    /* Get account holder name */
    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", new_acc.name);

    /* Get account type */
    printf("Enter Account Type (Savings/Current): ");
    scanf(" %[^\n]", new_acc.account_type);

    /* Get initial deposit amount */
    printf("Enter Initial Deposit Amount: Rs. ");
    scanf("%f", &new_acc.balance);

    /* Check minimum deposit */
    if (new_acc.balance < 500) {
        printf("\nMinimum deposit is Rs. 500! Account not created.\n");
        return;
    }

    /* Add new account to array */
    accounts[total_accounts] = new_acc;
    total_accounts++;

    /* Save updated data to file */
    save_data();

    printf("\n Account Created Successfully!\n");
    printf("Your Account Number is: %d\n", new_acc.account_number);
    printf("Account Holder: %s\n", new_acc.name);
    printf("Account Type: %s\n", new_acc.account_type);
    printf("Opening Balance: Rs. %.2f\n", new_acc.balance);
}

/* ---- DEPOSIT MONEY ---- */
void deposit_money() {
    int acc_no, i;
    float amount;
    int found = 0;

    printf("\n--- DEPOSIT MONEY ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc_no);

    /* Search for the account in array */
    for (i = 0; i < total_accounts; i++) {
        if (accounts[i].account_number == acc_no) {
            found = 1;

            printf("Enter Deposit Amount: Rs. ");
            scanf("%f", &amount);

            /* Check valid deposit amount */
            if (amount <= 0) {
                printf("\nInvalid amount! Please enter positive value.\n");
                return;
            }

            /* Add amount to balance */
            accounts[i].balance += amount;

            /* Save updated data */
            save_data();

            printf("\n Amount Deposited Successfully!\n");
            printf("Account Holder: %s\n", accounts[i].name);
            printf("Deposited Amount: Rs. %.2f\n", amount);
            printf("New Balance: Rs. %.2f\n", accounts[i].balance);
            break;
        }
    }

    /* If account not found */
    if (!found) {
        printf("\nAccount Number %d not found!\n", acc_no);
    }
}

/* ---- WITHDRAW MONEY ---- */
void withdraw_money() {
    int acc_no, i;
    float amount;
    int found = 0;

    printf("\n--- WITHDRAW MONEY ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc_no);

    /* Search for account */
    for (i = 0; i < total_accounts; i++) {
        if (accounts[i].account_number == acc_no) {
            found = 1;

            printf("Current Balance: Rs. %.2f\n", accounts[i].balance);
            printf("Enter Withdrawal Amount: Rs. ");
            scanf("%f", &amount);

            /* Check valid amount */
            if (amount <= 0) {
                printf("\nInvalid amount!\n");
                return;
            }

            /* Check sufficient balance (keep minimum Rs. 500) */
            if (accounts[i].balance - amount < 500) {
                printf("\nInsufficient Balance!\n");
                printf("Minimum balance of Rs. 500 must be maintained.\n");
                return;
            }

            /* Deduct amount from balance */
            accounts[i].balance -= amount;

            /* Save updated data */
            save_data();

            printf("\n Amount Withdrawn Successfully!\n");
            printf("Account Holder: %s\n", accounts[i].name);
            printf("Withdrawn Amount: Rs. %.2f\n", amount);
            printf("Remaining Balance: Rs. %.2f\n", accounts[i].balance);
            break;
        }
    }

    if (!found) {
        printf("\nAccount Number %d not found!\n", acc_no);
    }
}

/* ---- CHECK BALANCE ---- */
void check_balance() {
    int acc_no, i;
    int found = 0;

    printf("\n--- CHECK BALANCE ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc_no);

    /* Search for account and display balance */
    for (i = 0; i < total_accounts; i++) {
        if (accounts[i].account_number == acc_no) {
            found = 1;
            printf("\nAccount Number: %d\n", accounts[i].account_number);
            printf("Account Holder: %s\n", accounts[i].name);
            printf("Account Type: %s\n", accounts[i].account_type);
            printf("Current Balance: Rs. %.2f\n", accounts[i].balance);
            break;
        }
    }

    if (!found) {
        printf("\nAccount Number %d not found!\n", acc_no);
    }
}

/* ---- VIEW ACCOUNT DETAILS ---- */
void view_account() {
    int acc_no, i;
    int found = 0;

    printf("\n--- VIEW ACCOUNT DETAILS ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc_no);

    for (i = 0; i < total_accounts; i++) {
        if (accounts[i].account_number == acc_no) {
            found = 1;
            printf("\n====== ACCOUNT DETAILS ======\n");
            printf("Account Number : %d\n", accounts[i].account_number);
            printf("Account Holder : %s\n", accounts[i].name);
            printf("Account Type   : %s\n", accounts[i].account_type);
            printf("Balance        : Rs. %.2f\n", accounts[i].balance);
            printf("=============================\n");
            break;
        }
    }

    if (!found) {
        printf("\nAccount Number %d not found!\n", acc_no);
    }
}

/* ---- VIEW ALL ACCOUNTS ---- */
void view_all_accounts() {
    int i;

    printf("\n--- ALL ACCOUNTS ---\n");

    /* Check if any accounts exist */
    if (total_accounts == 0) {
        printf("No accounts found!\n");
        return;
    }

    printf("\n%-15s %-25s %-15s %-15s\n",
           "Acc. Number", "Name", "Type", "Balance");
    printf("--------------------------------------------------------------\n");

    /* Print all accounts in formatted table */
    for (i = 0; i < total_accounts; i++) {
        printf("%-15d %-25s %-15s Rs. %-10.2f\n",
               accounts[i].account_number,
               accounts[i].name,
               accounts[i].account_type,
               accounts[i].balance);
    }

    printf("--------------------------------------------------------------\n");
    printf("Total Accounts: %d\n", total_accounts);
}

/* ---- DELETE ACCOUNT ---- */
void delete_account() {
    int acc_no, i, j;
    int found = 0;
    char confirm;

    printf("\n--- DELETE ACCOUNT ---\n");
    printf("Enter Account Number to Delete: ");
    scanf("%d", &acc_no);

    for (i = 0; i < total_accounts; i++) {
        if (accounts[i].account_number == acc_no) {
            found = 1;

            printf("\nAccount Found:\n");
            printf("Name: %s\n", accounts[i].name);
            printf("Balance: Rs. %.2f\n", accounts[i].balance);

            /* Ask for confirmation before deleting */
            printf("\nAre you sure you want to delete? (y/n): ");
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y') {
                /* Shift all accounts after deleted one to left */
                for (j = i; j < total_accounts - 1; j++) {
                    accounts[j] = accounts[j + 1];
                }
                total_accounts--;

                /* Save updated data */
                save_data();

                printf("\nAccount Deleted Successfully!\n");
            } else {
                printf("\nDeletion Cancelled.\n");
            }
            break;
        }
    }

    if (!found) {
        printf("\nAccount Number %d not found!\n", acc_no);
    }
}

/* ---- SAVE DATA TO FILE ---- */
void save_data() {
    FILE *fp;

    /* Open file in write binary mode */
    fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("\nError! Could not save data.\n");
        return;
    }

    /* Write total accounts and next account number first */
    fwrite(&total_accounts, sizeof(int), 1, fp);
    fwrite(&next_account_number, sizeof(int), 1, fp);

    /* Write all account data */
    fwrite(accounts, sizeof(struct Account), total_accounts, fp);

    fclose(fp);
}

/* ---- LOAD DATA FROM FILE ---- */
void load_data() {
    FILE *fp;

    /* Open file in read binary mode */
    fp = fopen(FILE_NAME, "rb");

    /* If file doesn't exist, start fresh */
    if (fp == NULL) {
        total_accounts = 0;
        next_account_number = 1001;
        return;
    }

    /* Read total accounts and next account number */
    fread(&total_accounts, sizeof(int), 1, fp);
    fread(&next_account_number, sizeof(int), 1, fp);

    /* Read all account data */
    fread(accounts, sizeof(struct Account), total_accounts, fp);

    fclose(fp);
}
