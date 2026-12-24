#ifndef BANK_H
#define BANK_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


typedef struct bank {
    //Struct for banks
    char *bank_name;
    char *address;
    double holdings;
    struct bank* next;
} Bank;

typedef struct account {
    //Struct for accounts
    char *name;
    char *bank;
    long account_number;
    char *address;
    double balance;
    struct account* next;
} Account;


//Helper functions for transactions
void add_bank(char *bank_name, char *address, Bank **head);
void print_bank (char *name, Bank *head);
void add_account(char *name, char *bank_name, long account_number, char *address, Account **head);
void print_account (long account_number, Account *head);
void make_deposit (long account_number, Account *a_head, double deposit, Bank *b_head);
void make_withdrawal (long account_number, Account *a_head, double withdraw, Bank *b_head);
void close_account(long account_number, Account **a_head, Bank *b_head);
void read_helper(char *buffer, int size);

#endif //BANK_H

