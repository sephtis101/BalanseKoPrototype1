#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <shlobj.h>
#include <windows.h>
#include "balanseko.h"

/* Function Prototypes (all of them take the system by pointer = pass by reference) */
void choose_start(BalanseKoSystem *sys);
int load_previous(BalanseKoSystem *sys);
int start_new(BalanseKoSystem *sys);
void print_main_menu(void);
void run_choice(BalanseKoSystem *sys, int choice);
void stay_in_option(BalanseKoSystem *sys, int choice);
void run_main_menu(BalanseKoSystem *sys);
void show_manual(void);
void show_credits(void);

void setup_data_directory(void) {
    char path[MAX_PATH];

    if (SHGetFolderPathA(NULL, CSIDL_PERSONAL, NULL,
                         SHGFP_TYPE_CURRENT, path) != S_OK) {
        printf("Error: Cannot locate Documents folder.\n");
        return;
    }

    strcat(path, "\\BalanseKo");
    CreateDirectoryA(path, NULL);

    if (!SetCurrentDirectoryA(path)) {
        printf("Error: Cannot access %s\n", path);
    }
}

int main() {
    BalanseKoSystem sys;

    setup_data_directory();  // Add this first
    init_system(&sys);
    choose_start(&sys);
    run_main_menu(&sys);

    return 0;
}

/* Option 1: shows the saved journals and loads the one the user picks.
   Returns 1 if a journal was loaded, 0 to go back to the start menu. */
int load_previous(BalanseKoSystem *sys) {
    int number;

    if (show_journals() == 0) {
        printf("No saved journals found.\n");
        return 0;
    }

    number = read_int("Journal number to load (0 to go back): ", 0, MAX_JOURNALS);
    while (number != 0 && load_data(sys, number) == 0) {
        printf("Journal %d was not found. Choose one from the list.\n", number);
        number = read_int("Journal number to load (0 to go back): ", 0, MAX_JOURNALS);
    }
    if (number == 0) return 0;

    printf("Journal %d loaded (%d entries).\n", number, sys->entry_count);
    return 1;
}

/* Option 2: starts an empty journal with the next free number.
   Returns 1 if it started, 0 if there is no free number left. */
int start_new(BalanseKoSystem *sys) {
    if (new_journal(sys) == 0) {
        printf("Journal limit reached (%d). Delete an old journal file first.\n", MAX_JOURNALS);
        return 0;
    }
    printf("Starting new journal %d (it will be saved as journal_%d.txt).\n",
           sys->journal_number, sys->journal_number);
    return 1;
}

/* Process: asks whether to load a previous journal or start a new one */
void choose_start(BalanseKoSystem *sys) {
    int started = 0;

    while (started == 0) {
        printf("\n--- START ---\n");
        printf(" 1. Load a previous journal\n");
        printf(" 2. Start a new journal\n");

        if (read_int("Choice: ", 1, 2) == 1) {
            started = load_previous(sys);
        } else {
            started = start_new(sys);
        }
    }
}

/* Output: shows the main menu */
void print_main_menu(void) {
    printf("\n==========================================================\n");
    printf("  ____          _                            _  __\n");
    printf(" | __ )   __ _ | |  __ _  _ __    ___   ___ | |/ /  ___\n");
    printf(" |  _ \\  / _` || | / _` || '_ \\  / __| / _ \\| ' /  / _ \\\n");
    printf(" | |_) || (_| || || (_| || | | | \\__ \\|  __/| . \\ | (_) |\n");
    printf(" |____/  \\__,_||_| \\__,_||_| |_| |___/ \\___||_|\\_\\ \\___/\n");
    printf("           Simple Journal & Bookkeeping System\n");
    printf("==========================================================\n");
    printf(" 1. View Chart of Accounts\n");
    printf(" 2. Add Journal Entry\n");
    printf(" 3. Edit / Delete Journal Entry\n");
    printf(" 4. View General Journal\n");
    printf(" 5. View Trial Balance\n");
    printf(" 6. View Income Statement\n");
    printf(" 7. View Balance Sheet\n");
    printf(" 8. User Manual\n");
    printf(" 9. Credits\n");
    printf(" 0. Save and Exit\n");
    printf("----------------------------------------------------------\n");
}

/* Output: shows a short guide on how to use the program */
void show_manual(void) {
    printf("\n--- USER MANUAL ---\n");

    printf("\nSTARTING\n");
    printf(" Choose 1 to load a saved journal, or 2 to start a new one.\n");
    printf(" Journals are saved in Documents\\BalanseKo as journal_N.txt.\n");

    printf("\nMAIN MENU\n");
    printf(" 1. Chart of Accounts   - shows account codes and names\n");
    printf(" 2. Add Journal Entry   - records one debit and one credit\n");
    printf(" 3. Edit / Delete       - change or remove an entry\n");
    printf(" 4. General Journal     - lists all entries\n");
    printf(" 5. Trial Balance       - account balances, equal totals\n");
    printf(" 6. Income Statement    - revenue, expenses, net income\n");
    printf(" 7. Balance Sheet       - assets, liabilities, equity\n");
    printf(" 8. User Manual         - this screen\n");
    printf(" 9. Credits             - the people behind BalanseKo\n");
    printf(" 0. Save and Exit       - saves the journal and closes\n");

    printf("\nADDING AN ENTRY\n");
    printf(" 1. Type the date as MM/DD/YYYY (example: 11/10/2026).\n");
    printf(" 2. Type a short description (1 to 49 characters).\n");
    printf(" 3. Type the debit account code and the amount.\n");
    printf(" 4. Type the credit account code and the same amount.\n");
    printf(" Debit and credit accounts must be different, and the\n");
    printf(" amounts must be equal. Amounts are whole pesos.\n");

    printf("\nEDITING AND DELETING\n");
    printf(" Choose 3, then 1 to edit or 2 to delete, and type the\n");
    printf(" entry number shown in the General Journal.\n");
    printf(" Editing: type the number of the field to change, enter\n");
    printf(" the new value, repeat for other fields, then choose 6\n");
    printf(" to save or 0 to cancel.\n");
    printf(" Deleting: confirm with y.\n");

    printf("\nIMPORTANT\n");
    printf(" After each option you are asked 'Return to main menu?'.\n");
    printf(" Type n to use the same option again, or y to go back.\n");
    printf(" Always leave with option 0. Closing the window directly\n");
    printf(" does NOT save your changes.\n");
}

/* Output: shows the project credits */
void show_credits(void) {
    printf("\n--- CREDITS ---\n");
    printf("Project BalanseKo - Simple Journal & Bookkeeping System\n");
    printf("Developed by: Accounting Divas\n");

    printf("\nEzekiel Freidrich V. Villegas\n");
    printf("  Lead Programmer & Accounting Logic Developer\n");
    printf("William Francis G. Go\n");
    printf("  Code Reviewer & Logic Validator\n");
    printf("Brad Simon A. Tamayo\n");
    printf("  Systems Tester & Documentation Lead\n");

    printf("\nCMSC 11 - Fundamentals of Programming 1\n");
    printf("First Semester AY 2026-2027\n");
}

/* Process: runs the chosen menu ONE time */
void run_choice(BalanseKoSystem *sys, int choice) {
    switch (choice) {
        case 1: show_chart(sys); break;
        case 2: add_entry(sys); break;
        case 3: manage_entries(sys); break;
        case 4: view_journal(sys); break;
        case 5: view_trial_balance(sys); break;
        case 6: view_income_statement(sys); break;
        case 7: view_balance_sheet(sys); break;
        case 8: show_manual(); break;
        case 9: show_credits(); break;
    }
}

/* Process: stays inside the chosen menu until the user agrees to go back */
void stay_in_option(BalanseKoSystem *sys, int choice) {
    int go_back = 0;

    while(go_back == 0) {
        run_choice(sys, choice);
        go_back = read_yes_no("\nReturn to main menu? (y/n): ");
    }
}

void run_main_menu(BalanseKoSystem *sys) {
    int choice = -1;

    while (choice != 0) {
        print_main_menu();
        choice = read_int("Choice: ", 0, 9);

        if (choice == 0) {
            save_data(sys);
            printf("Thank you for using BalanseKo Services developed by Accounting Divas.\n");
        } else {
            stay_in_option(sys, choice);
        }
    }
}