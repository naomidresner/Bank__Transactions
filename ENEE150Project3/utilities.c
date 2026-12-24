#include "bank.h"
//Header function with stdio.h, stdlib.h, string.h, math.h included

//Function that adds a bank to a linked list
void add_bank(char *bank_name, char *address, Bank **head) {
    //Create node
    //Allocate memory for bank struct, name, and address
    Bank *new_bank = malloc(sizeof(Bank));
    new_bank->bank_name = malloc(strlen(bank_name) + 1);
    new_bank->address = malloc(strlen(address) + 1);
    //Initialize holdings to 0
    new_bank->holdings = 0.0;
    //Copy bank name and address into struct
    strcpy(new_bank->bank_name, bank_name);
    strcpy(new_bank->address, address);
    //Adding the arrow from the new node to current head
    new_bank->next = *head;
    //Moving the head to new node
    *head = new_bank;
}

//Function that prints bank data
void print_bank (char *name, Bank *head) {
    //Iterate through linked list to find matching bank name
    while (head != NULL && strcmp(head->bank_name, name) != 0) {
        head = head->next;
    }
    //If no matching bank name is found
    if (head == NULL) {
        printf("No bank found\n");
    } else {
        //Print bank data
        printf("***\n");
        printf("Bank:  %s\n", head->bank_name);
        printf("Address:  %s\n", head->address);
        printf("Holdings:  $%.2f\n", head->holdings);
    }
}

//Function that adds an account to a linked list
void add_account(char *name, char *bank_name, long account_number, char *address, Account **head) {
    //Creating new node
    //Allocate memory for account struct, name, bank name, and address
    Account *new_account = malloc(sizeof(Account));
    new_account->name = malloc(strlen(name) + 1);
    new_account->bank = malloc(strlen(bank_name) + 1);
    new_account->address = malloc(strlen(address) + 1);
    //Copy name and bank name into struct
    strcpy(new_account->name, name);
    strcpy(new_account->bank, bank_name);
    //Store account number
    new_account->account_number = account_number;
    //Copy address into struct
    strcpy(new_account->address, address);
    //Initialize balance to 0
    new_account->balance = 0.0;
    //Adding the arrow from the new node to current head
    new_account->next = *head;
    //Moving the head to new node
    *head = new_account;
}

//Function that prints account data
void print_account (long account_number, Account *head) {
    //Iterate through the linked list to find matching account number
    while (head != NULL && account_number != head->account_number) {
        head = head->next;
    }
    //If no matching account number is found
    if (head == NULL) {
        printf("No account found\n");
    } else {
        //Print account data
        printf("***\n");
        printf("Name:  %s\n", head->name);
        printf("Bank:  %s\n", head->bank);
        printf("Account Number:  %ld\n", head->account_number);
        printf("Address:  %s\n", head->address);
        printf("Balance:  $%.2f\n", head->balance);
    }
}

//Function to make a deposit
void make_deposit (long account_number, Account *a_head, double deposit, Bank *b_head) {
    //Iterate through the linked list to find matching account number
    while (a_head != NULL && account_number != a_head->account_number) {
        a_head = a_head->next;
    }
    //If no matching account number is found
    if (a_head == NULL) {
        printf("No account found\n");
    } else {
        //Add deposit to account balance
        a_head->balance += deposit;
        a_head->balance = round(a_head->balance * 100) / 100;
        //Find matching bank
        while (strcmp(b_head->bank_name, a_head->bank) != 0) {
            b_head = b_head->next;
        }
        //Add deposit to bank holdings
        b_head->holdings += deposit;
        b_head->holdings = round(b_head->holdings * 100) / 100;
    }
}

//Function to make a withdrawal
void make_withdrawal (long account_number, Account *a_head, double withdraw, Bank *b_head) {
    //Iterate through the linked list to fine matching account number
    while (a_head != NULL && account_number != a_head->account_number) {
        a_head = a_head->next;
    }
    //If no matching account number is found
    if (a_head == NULL) {
        printf("No account found\n");
    } else {
        //Subtract withdrawal amount from account
        a_head->balance -= withdraw;
        a_head->balance = round(a_head->balance * 100) / 100;
        //Find matching bank
        while (strcmp(b_head->bank_name, a_head->bank) != 0) {
            b_head = b_head->next;
        }
        //Subtract withdrawal amount from bank holdings
        b_head->holdings -= withdraw;
        b_head->holdings = round(b_head->holdings * 100) / 100;
    }
}

//Function to close account
void close_account(long account_number, Account **a_head, Bank *b_head) {
    //Initialize prev, cur, and forward pointers
    Account *prev = NULL;
    Account *cur = *a_head;
    Account *forward = cur->next;
    //Case if account is at the head of the list
    if (cur->account_number == account_number) {
        //Move head to next node
        *a_head = forward;
        //Remove old head node
        cur->next = NULL;
    } else {
        //Case if account is in the middle of the list or end
        while (cur->account_number != account_number) {
            //Move pointers together until account is found
            prev = cur;
            cur = forward;
            forward = forward -> next;
        }
        //Remove cur node from list
        prev->next = forward;
        cur->next = NULL;
    }
    //Find matching bank
    while (strcmp(b_head->bank_name, cur->bank) != 0) {
        b_head = b_head->next;
    }
    //Update bank holdings
    b_head->holdings -= cur->balance;
    b_head->holdings = round(b_head->holdings * 100) / 100;
    //Free allocated memory
    free(cur->name);
    free(cur->bank);
    free(cur->address);
    free(cur);
}

//Function to help read bank or account data
void read_helper(char *buffer, int size) {
    //Read line
    if (fgets(buffer, size, stdin) != NULL) {
        //Remove \n character
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}


