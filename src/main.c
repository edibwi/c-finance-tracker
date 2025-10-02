#include "../include/finance_tracker.h"

int main(void) {
    printf("===========================================\n");
    printf("    Personal Finance Tracker v2.0\n");
    printf("         Enhanced Edition\n");
    printf("===========================================\n\n");
    
    // Initialize the application
    ensure_data_directories_exist();
    
    // Initialize database
    ErrorCode db_result = init_database();
    if (db_result != SUCCESS) {
        print_error(db_result, "init_database");
        printf("Failed to initialize database. Exiting.\n");
        return 1;
    }
    
    // Initialize enhanced features
    init_input_history();
    init_undo_manager();
    
    // Initialize default categories
    ErrorCode cat_result = initialize_default_categories();
    if (cat_result != SUCCESS) {
        print_error(cat_result, "initialize_default_categories");
        printf("Warning: Failed to initialize default categories.\n");
    }
    
    printf("Enhanced features loaded:\n");
    printf("✓ Input history and auto-complete\n");
    printf("✓ Advanced search and filtering\n");
    printf("✓ Undo/Redo functionality\n");
    printf("✓ CSV import/export\n");
    printf("✓ Transaction pagination\n\n");
    
    int choice;
    do {
        display_main_menu();
        choice = get_user_input_int("Enter your choice: ", 0, 12);
        
        clear_screen();
        process_menu_choice(choice);
        
        if (choice != 0) {
            pause_for_user();
        }
    } while (choice != 0);
    
    // Cleanup
    close_database();
    
    printf("Thank you for using Personal Finance Tracker Enhanced!\n");
    printf("Your financial data has been saved securely.\n");
    
    return 0;
}

void display_main_menu(void) {
    printf("\n=== ENHANCED MAIN MENU ===\n");
    printf("📊 TRANSACTIONS\n");
    printf("  1. Add Transaction\n");
    printf("  2. View All Transactions\n");
    printf("  3. Edit Transaction\n");
    printf("  4. Delete Transaction\n");
    printf("\n🔍 SEARCH & NAVIGATION\n");
    printf("  5. Search & Filter Transactions\n");
    printf("  6. Advanced Transaction Browser\n");
    printf("\n📈 REPORTS & ANALYSIS\n");
    printf("  7. Generate Reports\n");
    printf("  8. View Charts\n");
    printf("\n⚙️  MANAGEMENT\n");
    printf("  9. Manage Categories\n");
    printf(" 10. Import/Export CSV\n");
    printf(" 11. Undo/Redo Operations\n");
    printf(" 12. Backup/Restore Data\n");
    printf("\n  0. Exit\n");
    printf("==========================\n");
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
            search_transactions_menu();
            break;
        case 6: {
            // Advanced Transaction Browser
            printf("=== ADVANCED TRANSACTION BROWSER ===\n");
            int transaction_count;
            Transaction* transactions = NULL;
            result = load_transactions(&transactions, &transaction_count);
            
            if (result == SUCCESS && transactions != NULL) {
                printf("Sorting options:\n");
                SortOption sort_by = get_sort_preference();
                sort_transactions(transactions, transaction_count, sort_by);
                navigate_transaction_pages(transactions, transaction_count);
                SAFE_FREE(transactions);
            } else {
                printf("No transactions found or error loading data.\n");
            }
            break;
        }
        case 7:
            generate_reports_menu();
            break;
        case 8:
            display_charts_menu();
            break;
        case 9:
            result = manage_categories();
            break;
        case 10: {
            printf("=== IMPORT/EXPORT CSV ===\n");
            printf("1. Import from CSV\n");
            printf("2. Export to CSV\n");
            int csv_choice = get_user_input_int("Choose option: ", 1, 2);
            if (csv_choice == 1) {
                import_transactions_from_csv();
            } else {
                export_transactions_to_csv();
            }
            break;
        }
        case 11: {
            printf("=== UNDO/REDO OPERATIONS ===\n");
            printf("1. Undo last operation\n");
            printf("2. Redo last operation\n");
            printf("3. View operation history\n");
            printf("4. Clear history\n");
            int undo_choice = get_user_input_int("Choose option: ", 1, 4);
            
            switch (undo_choice) {
                case 1:
                    undo_last_operation();
                    break;
                case 2:
                    redo_last_operation();
                    break;
                case 3:
                    display_undo_history();
                    break;
                case 4:
                    clear_undo_history();
                    break;
            }
            break;
        }
        case 12: {
            printf("=== BACKUP/RESTORE DATABASE ===\n");
            printf("1. Backup Database\n");
            printf("2. Restore Database\n");
            printf("3. Legacy CSV Backup\n");
            printf("4. Legacy CSV Restore\n");
            int backup_choice = get_user_input_int("Choose option: ", 1, 4);
            
            switch (backup_choice) {
                case 1: {
                    char backup_file[MAX_STRING_LENGTH];
                    time_t now = time(NULL);
                    struct tm* tm_now = localtime(&now);
                    snprintf(backup_file, sizeof(backup_file), "finance_backup_%04d%02d%02d_%02d%02d%02d.db",
                            tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday,
                            tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec);
                    
                    result = backup_database(backup_file);
                    if (result == SUCCESS) {
                        printf("Database backed up to: %s\n", backup_file);
                    } else {
                        print_error(result, "backup_database");
                    }
                    break;
                }
                case 2: {
                    char backup_file[MAX_STRING_LENGTH];
                    get_user_input_string("Enter backup filename: ", backup_file, sizeof(backup_file));
                    result = restore_database(backup_file);
                    if (result == SUCCESS) {
                        printf("Database restored from: %s\n", backup_file);
                    } else {
                        print_error(result, "restore_database");
                    }
                    break;
                }
                case 3:
                    backup_data();
                    break;
                case 4:
                    restore_data();
                    break;
            }
            break;
        }
        case 0:
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }
    
    // Handle errors from menu operations
    if (result != SUCCESS && choice != 0) {
        print_error(result, "menu operation");
        printf("Operation failed. Please try again.\n");
    }
}
