#include "../include/finance_tracker.h"

int main(void) {
    printf("===========================================\n");
    printf("    Personal Finance Tracker v1.0\n");
    printf("===========================================\n\n");
    
    // Initialize the application
    ensure_data_directories_exist();
    initialize_default_categories();
    
    int choice;
    do {
        display_main_menu();
        choice = get_user_input_int("Enter your choice: ", 0, 8);
        
        clear_screen();
        process_menu_choice(choice);
        
        if (choice != 0) {
            pause_for_user();
        }
    } while (choice != 0);
    
    printf("Thank you for using Personal Finance Tracker!\n");
    printf("Your financial data has been saved.\n");
    
    return 0;
}

void display_main_menu(void) {
    printf("\n=== MAIN MENU ===\n");
    printf("1. Add Transaction\n");
    printf("2. View Transactions\n");
    printf("3. Edit Transaction\n");
    printf("4. Delete Transaction\n");
    printf("5. Generate Reports\n");
    printf("6. View Charts\n");
    printf("7. Manage Categories\n");
    printf("8. Backup/Restore Data\n");
    printf("0. Exit\n");
    printf("==================\n");
}

void process_menu_choice(int choice) {
    ErrorCode result = SUCCESS;
    
    switch (choice) {
        case 1:
            result = add_transaction();
            break;
        case 2:
            result = view_transactions();
            break;
        case 3:
            result = edit_transaction();
            break;
        case 4:
            result = delete_transaction();
            break;
        case 5:
            generate_reports_menu();
            break;
        case 6:
            display_charts_menu();
            break;
        case 7:
            result = manage_categories();
            break;
        case 8:
            printf("=== BACKUP/RESTORE ===\n");
            printf("1. Backup Data\n");
            printf("2. Restore Data\n");
            int backup_choice = get_user_input_int("Choose option: ", 1, 2);
            if (backup_choice == 1) {
                backup_data();
            } else {
                restore_data();
            }
            break;
        case 0:
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }
    
    // Handle errors from menu operations
    if (result != SUCCESS) {
        print_error(result, "menu operation");
        printf("Operation failed. Please try again.\n");
    }
}
