#include "../include/finance_tracker.h"

static int next_transaction_id = 1;

void add_transaction(void) {
    printf("\n=== ADD TRANSACTION ===\n");
    
    Transaction transaction;
    transaction.id = next_transaction_id++;
    
    // Get transaction details from user
    transaction.date = get_user_input_date("Enter date");
    
    printf("Transaction type:\n");
    printf("1. Income\n");
    printf("2. Expense\n");
    int type_choice = get_user_input_int("Choose type: ", 1, 2);
    transaction.type = (type_choice == 1) ? INCOME : EXPENSE;
    
    transaction.amount = get_user_input_double("Enter amount: $", 0.01, 999999.99);
    
    // Show available categories
    printf("\nAvailable categories:\n");
    int category_count;
    Category* categories = load_categories(&category_count);
    
    int category_display_count = 0;
    for (int i = 0; i < category_count; i++) {
        if (categories[i].type == transaction.type) {
            printf("%d. %s\n", ++category_display_count, categories[i].name);
        }
    }
    
    if (category_display_count == 0) {
        printf("No categories available for this transaction type.\n");
        free(categories);
        return;
    }
    
    int category_choice = get_user_input_int("Choose category: ", 1, category_display_count);
    
    // Find the selected category
    int current_category = 0;
    for (int i = 0; i < category_count; i++) {
        if (categories[i].type == transaction.type) {
            current_category++;
            if (current_category == category_choice) {
                strcpy(transaction.category, categories[i].name);
                break;
            }
        }
    }
    
    free(categories);
    
    get_user_input_string("Enter description: ", transaction.description, sizeof(transaction.description));
    
    // Validate and save transaction
    if (validate_transaction(&transaction)) {
        save_transaction(&transaction);
        printf("Transaction added successfully!\n");
        printf("ID: %d\n", transaction.id);
        char date_str[DATE_FORMAT_LENGTH];
        date_to_string(transaction.date, date_str);
        printf("Date: %s\n", date_str);
        printf("Type: %s\n", (transaction.type == INCOME) ? "Income" : "Expense");
        printf("Amount: $%.2f\n", transaction.amount);
        printf("Category: %s\n", transaction.category);
        printf("Description: %s\n", transaction.description);
    } else {
        printf("Invalid transaction data. Transaction not saved.\n");
    }
}

void view_transactions(void) {
    printf("\n=== VIEW TRANSACTIONS ===\n");
    
    printf("View options:\n");
    printf("1. Current month\n");
    printf("2. Specific month\n");
    printf("3. All transactions\n");
    
    int choice = get_user_input_int("Choose option: ", 1, 3);
    
    int transaction_count;
    Transaction* transactions = load_transactions(&transaction_count);
    
    if (transaction_count == 0) {
        printf("No transactions found.\n");
        free(transactions);
        return;
    }
    
    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    int filter_year = tm_now->tm_year + 1900;
    int filter_month = tm_now->tm_mon + 1;
    
    if (choice == 2) {
        filter_year = get_user_input_int("Enter year: ", 1900, 2100);
        filter_month = get_user_input_int("Enter month (1-12): ", 1, 12);
    }
    
    printf("\n%-5s %-12s %-8s %-10s %-15s %s\n", 
           "ID", "Date", "Type", "Amount", "Category", "Description");
    printf("------------------------------------------------------------------------\n");
    
    double total_income = 0.0, total_expenses = 0.0;
    int displayed_count = 0;
    
    for (int i = 0; i < transaction_count; i++) {
        int show_transaction = 0;
        
        if (choice == 1 || choice == 2) {
            // Filter by month/year
            if (transactions[i].date.year == filter_year && 
                transactions[i].date.month == filter_month) {
                show_transaction = 1;
            }
        } else {
            // Show all transactions
            show_transaction = 1;
        }
        
        if (show_transaction) {
            char date_str[DATE_FORMAT_LENGTH];
            date_to_string(transactions[i].date, date_str);
            
            printf("%-5d %-12s %-8s $%-9.2f %-15s %s\n",
                   transactions[i].id,
                   date_str,
                   (transactions[i].type == INCOME) ? "Income" : "Expense",
                   transactions[i].amount,
                   transactions[i].category,
                   transactions[i].description);
            
            if (transactions[i].type == INCOME) {
                total_income += transactions[i].amount;
            } else {
                total_expenses += transactions[i].amount;
            }
            displayed_count++;
        }
    }
    
    printf("------------------------------------------------------------------------\n");
    printf("Total transactions: %d\n", displayed_count);
    printf("Total Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);
    printf("Net Income: $%.2f\n", total_income - total_expenses);
    
    free(transactions);
}

void edit_transaction(void) {
    printf("\n=== EDIT TRANSACTION ===\n");
    
    int transaction_count;
    Transaction* transactions = load_transactions(&transaction_count);
    
    if (transaction_count == 0) {
        printf("No transactions found.\n");
        free(transactions);
        return;
    }
    
    int transaction_id = get_user_input_int("Enter transaction ID to edit: ", 1, 999999);
    
    int found_index = -1;
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].id == transaction_id) {
            found_index = i;
            break;
        }
    }
    
    if (found_index == -1) {
        printf("Transaction ID %d not found.\n", transaction_id);
        free(transactions);
        return;
    }
    
    Transaction* transaction = &transactions[found_index];
    
    printf("Current transaction details:\n");
    char date_str[DATE_FORMAT_LENGTH];
    date_to_string(transaction->date, date_str);
    printf("Date: %s\n", date_str);
    printf("Type: %s\n", (transaction->type == INCOME) ? "Income" : "Expense");
    printf("Amount: $%.2f\n", transaction->amount);
    printf("Category: %s\n", transaction->category);
    printf("Description: %s\n", transaction->description);
    
    printf("\nWhat would you like to edit?\n");
    printf("1. Date\n");
    printf("2. Amount\n");
    printf("3. Category\n");
    printf("4. Description\n");
    printf("0. Cancel\n");
    
    int choice = get_user_input_int("Choose option: ", 0, 4);
    
    switch (choice) {
        case 1:
            transaction->date = get_user_input_date("Enter new date");
            break;
        case 2:
            transaction->amount = get_user_input_double("Enter new amount: $", 0.01, 999999.99);
            break;
        case 3: {
            // Show available categories for this transaction type
            int category_count;
            Category* categories = load_categories(&category_count);
            
            printf("Available categories:\n");
            int category_display_count = 0;
            for (int i = 0; i < category_count; i++) {
                if (categories[i].type == transaction->type) {
                    printf("%d. %s\n", ++category_display_count, categories[i].name);
                }
            }
            
            int category_choice = get_user_input_int("Choose category: ", 1, category_display_count);
            
            int current_category = 0;
            for (int i = 0; i < category_count; i++) {
                if (categories[i].type == transaction->type) {
                    current_category++;
                    if (current_category == category_choice) {
                        strcpy(transaction->category, categories[i].name);
                        break;
                    }
                }
            }
            free(categories);
            break;
        }
        case 4:
            get_user_input_string("Enter new description: ", transaction->description, sizeof(transaction->description));
            break;
        case 0:
            printf("Edit cancelled.\n");
            free(transactions);
            return;
    }
    
    if (validate_transaction(transaction)) {
        // Save all transactions back (in a real implementation, you'd want more efficient file updating)
        save_all_transactions(transactions, transaction_count);
        printf("Transaction updated successfully!\n");
    } else {
        printf("Invalid transaction data. Changes not saved.\n");
    }
    
    free(transactions);
}

void delete_transaction(void) {
    printf("\n=== DELETE TRANSACTION ===\n");
    
    int transaction_count;
    Transaction* transactions = load_transactions(&transaction_count);
    
    if (transaction_count == 0) {
        printf("No transactions found.\n");
        free(transactions);
        return;
    }
    
    int transaction_id = get_user_input_int("Enter transaction ID to delete: ", 1, 999999);
    
    int found_index = -1;
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].id == transaction_id) {
            found_index = i;
            break;
        }
    }
    
    if (found_index == -1) {
        printf("Transaction ID %d not found.\n", transaction_id);
        free(transactions);
        return;
    }
    
    // Show transaction details
    Transaction* transaction = &transactions[found_index];
    printf("Transaction to delete:\n");
    char date_str[DATE_FORMAT_LENGTH];
    date_to_string(transaction->date, date_str);
    printf("ID: %d\n", transaction->id);
    printf("Date: %s\n", date_str);
    printf("Type: %s\n", (transaction->type == INCOME) ? "Income" : "Expense");
    printf("Amount: $%.2f\n", transaction->amount);
    printf("Category: %s\n", transaction->category);
    printf("Description: %s\n", transaction->description);
    
    char confirm[10];
    get_user_input_string("Type 'YES' to confirm deletion: ", confirm, sizeof(confirm));
    
    if (strcmp(confirm, "YES") != 0) {
        printf("Deletion cancelled.\n");
        free(transactions);
        return;
    }
    
    // Remove transaction by shifting array
    for (int i = found_index; i < transaction_count - 1; i++) {
        transactions[i] = transactions[i + 1];
    }
    transaction_count--;
    
    save_all_transactions(transactions, transaction_count);
    printf("Transaction deleted successfully!\n");
    
    free(transactions);
}

Transaction* load_transactions(int* count) {
    *count = 0;
    Transaction* transactions = malloc(MAX_TRANSACTIONS * sizeof(Transaction));
    
    // Load transactions from all monthly files
    // For simplicity, we'll load from all files in the transactions directory
    // In a more sophisticated implementation, you might want to specify date ranges
    
    char filename_pattern[] = "data/transactions/";
    // This is a simplified version - in a real implementation, you'd scan the directory
    
    // For now, let's load from current year's files
    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    int current_year = tm_now->tm_year + 1900;
    
    for (int month = 1; month <= 12; month++) {
        char* filename = get_transaction_filename(current_year, month);
        FILE* file = fopen(filename, "r");
        
        if (file) {
            char line[MAX_STRING_LENGTH];
            // Skip header line
            if (fgets(line, sizeof(line), file)) {
                if (strncmp(line, "id,date,amount", 13) != 0) {
                    rewind(file);  // No header, go back to start
                }
            }
            
            while (fgets(line, sizeof(line), file) && *count < MAX_TRANSACTIONS) {
                Transaction transaction;
                char date_str[DATE_FORMAT_LENGTH];
                char type_str[10];
                
                if (sscanf(line, "%d,%10[^,],%lf,%49[^,],%9[^,],%99[^\n]",
                          &transaction.id, date_str, &transaction.amount,
                          transaction.category, type_str, transaction.description) == 6) {
                    
                    transaction.date = string_to_date(date_str);
                    transaction.type = (strcmp(type_str, "income") == 0) ? INCOME : EXPENSE;
                    
                    transactions[*count] = transaction;
                    (*count)++;
                    
                    // Update next_transaction_id to avoid duplicates
                    if (transaction.id >= next_transaction_id) {
                        next_transaction_id = transaction.id + 1;
                    }
                }
            }
            fclose(file);
        }
    }
    
    return transactions;
}

void save_transaction(Transaction* transaction) {
    char* filename = get_transaction_filename(transaction->date.year, transaction->date.month);
    
    // Check if file exists to determine if we need to write header
    int write_header = !file_exists(filename);
    
    FILE* file = fopen(filename, "a");
    if (!file) {
        printf("Error: Could not save transaction.\n");
        return;
    }
    
    if (write_header) {
        fprintf(file, "id,date,amount,category,type,description\n");
    }
    
    char date_str[DATE_FORMAT_LENGTH];
    date_to_string(transaction->date, date_str);
    
    fprintf(file, "%d,%s,%.2f,%s,%s,%s\n",
            transaction->id,
            date_str,
            transaction->amount,
            transaction->category,
            (transaction->type == INCOME) ? "income" : "expense",
            transaction->description);
    
    fclose(file);
}

void save_all_transactions(Transaction* transactions, int count) {
    // This is a simplified approach - delete all transaction files and recreate them
    // In a production system, you'd want more sophisticated file management
    
    // Group transactions by month/year and save to appropriate files
    for (int i = 0; i < count; i++) {
        char* filename = get_transaction_filename(transactions[i].date.year, transactions[i].date.month);
        
        // Check if this is the first transaction for this month
        int is_first_for_month = 1;
        for (int j = 0; j < i; j++) {
            if (transactions[j].date.year == transactions[i].date.year &&
                transactions[j].date.month == transactions[i].date.month) {
                is_first_for_month = 0;
                break;
            }
        }
        
        FILE* file = fopen(filename, is_first_for_month ? "w" : "a");
        if (file) {
            if (is_first_for_month) {
                fprintf(file, "id,date,amount,category,type,description\n");
            }
            
            char date_str[DATE_FORMAT_LENGTH];
            date_to_string(transactions[i].date, date_str);
            
            fprintf(file, "%d,%s,%.2f,%s,%s,%s\n",
                    transactions[i].id,
                    date_str,
                    transactions[i].amount,
                    transactions[i].category,
                    (transactions[i].type == INCOME) ? "income" : "expense",
                    transactions[i].description);
            
            fclose(file);
        }
    }
}

int validate_transaction(Transaction* transaction) {
    if (!validate_amount(transaction->amount)) return 0;
    if (!is_valid_date(transaction->date)) return 0;
    if (!validate_category_name(transaction->category)) return 0;
    if (strlen(transaction->description) == 0) return 0;
    if (!is_valid_category(transaction->category, transaction->type)) return 0;
    
    return 1;
}
