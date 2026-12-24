#include "bank.h"
//Header function with stdio.h, stdlib.h, string.h, math.h included

int main() {
    //Pointers to banks and accounts linked lists
    Bank *banks = NULL;
    Account *accounts = NULL;
    //Loop to continuously read in stdin
    while (1) {
        int ID;
        //Read transaction ID from stdin
        scanf("%d", &ID);
        //Get \n character
        getchar();
        switch (ID) {
            case 1: {
                //Transaction ID 1 exits program
                exit(0);
            }
            //Transaction ID 2 adds a bank
            case 2: {
                //Buffers for bank data
                char b_name[100], b_street[100], b_city[100], b_state[100], b_zip[100], b_full_address[400];
                //Read in the bank data: name, street, city, state, zip
                read_helper(b_name, sizeof(b_name));
                read_helper(b_street, sizeof(b_street));
                read_helper(b_city, sizeof(b_city));
                read_helper(b_state, sizeof(b_state));
                read_helper(b_zip, sizeof(b_zip));
                //Concatenate full address into buffer
                snprintf(b_full_address, sizeof(b_full_address), "%s, %s, %s  %s", b_street, b_city, b_state, b_zip);
                //Call add_bank function to add a bank to bank linked list
                add_bank(b_name, b_full_address, &banks);
                break;
            }
            //Transaction ID 3 prints bank
            case 3: {
                //Buffer for bank name
                char bank_name[100];
                //Read in given bank name
                read_helper(bank_name, sizeof(bank_name));
                //Call print_bank function to print bank data
                print_bank(bank_name, banks);
                break;
            }
            //Transaction ID 4 adds an account
            case 4: {
                //Buffers for account data
                char last_name[100], first_name[100], a_street[100], a_city[100], a_state[100], a_zip[100],
                a_bank_name[100], full_name[200], a_full_address[400];
                //Read in account date: name, address, bank, account number
                long account_number;
                read_helper(last_name, sizeof(last_name));
                read_helper(first_name, sizeof(first_name));
                read_helper(a_street, sizeof(a_street));
                read_helper(a_city, sizeof(a_city));
                read_helper(a_state, sizeof(a_state));
                read_helper(a_zip, sizeof(a_zip));
                read_helper(a_bank_name, sizeof(a_bank_name));
                scanf("%ld", &account_number);
                //Get \n character
                getchar();
                //Concatenate full address
                snprintf(a_full_address, sizeof(a_full_address), "%s, %s, %s  %s", a_street, a_city, a_state, a_zip);
                //Concatenate full name
                snprintf(full_name, sizeof(full_name), "%s, %s", last_name, first_name);
                //Call add_account function to add an account to account linked list
                add_account(full_name, a_bank_name, account_number, a_full_address, &accounts);
                break;
            }
            //Transaction ID 5 print account
            case 5: {
                long print_account_number;
                //Scan account number
                scanf("%ld", &print_account_number);
                getchar();
                //Call print_account function to print account data
                print_account(print_account_number, accounts);
                break;
            }
            //Transaction ID 6 deposit
            case 6: {
                long dep_account_number;
                double deposit_amount;
                //Scan account number and deposit amount
                scanf("%ld", &dep_account_number);
                scanf("%lf", &deposit_amount);
                getchar();
                //Call make_deposit function to make deposit
                make_deposit(dep_account_number,accounts, deposit_amount, banks);
                break;
            }
            //Transaction ID 7 withdrawal
            case 7: {
                long with_account_number;
                double withdrawal_amount;
                //Scan account number and withdrawal amount
                scanf("%ld", &with_account_number);
                scanf("%lf", &withdrawal_amount);
                getchar();
                //Call make_withdrawal function to make withdrawal
                make_withdrawal(with_account_number, accounts, withdrawal_amount, banks);
                break;
            }
            //Transaction ID 8 close account
            case 8: {
                long close_account_number;
                //Scan account number
                scanf("%ld", &close_account_number);
                getchar();
                //Call close_account function to remove account from account linked list
                close_account(close_account_number, &accounts, banks);
                break;
            }
            //If there is no valid transaction ID
            default: {
                printf("Invalid transaction ID");
                break;
            }
        }
    }
}
