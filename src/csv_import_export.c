#include "../include/finance_tracker.h"

void import_transactions_from_csv(void) {
    printf("\n=== IMPORT TRANSACTIONS FROM CSV ===\n");
    
    char filename[MAX_STRING_LENGTH];
    get_user_input_string("Enter CSV filename: ", filename, sizeof(filename));
    
    if (!file_exists(filename)) {
        printf("Error: File '%s' not found.\n", filename);
        return;
    }
    
    // Validate CSV format first
    validate_csv_format(filename);
    
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open file '%s'.\n", filename);
        return;
    }
    
    Transaction* import_transactions = NULL;
    SAFE_MALLOC(import_transactions, Transaction, MAX_TRANSACTIONS);
    
    char line[MAX_STRING_LENGTH * 2]; // Larger buffer for CSV lines
    int import_count = 0;
    int line_number = 1;
    int errors = 0;
    
    // Skip header line if present
    if (fgets(line, sizeof(line), file)) {
        trim_whitespace(line);
        if (strstr(line, "date") != NULL || strstr(line, "Date") != NULL) {
            line_number++;
        } else {
            rewind(file); // No header, go back to start
        }
    }
    
    printf("\nParsing CSV file...\n");
    
    while (fgets(line, sizeof(line), file) && import_count < MAX_TRANSACTIONS) {
        Transaction transaction;
        memset(&transaction, 0, sizeof(Transaction));
        
        if (parse_csv_line(line, &transaction)) {
            if (validate_transaction(&transaction)) {
                import_transactions[import_count] = transaction;
                import_count++;
            } else {
                printf("Warning: Invalid transaction data at line %d, skipping.\n", line_number);
                errors++;
            }
        } else {
            printf("Warning: Failed to parse line %d, skipping.\n", line_number);
            errors++;
        }
        
        line_number++;
    }
    
    fclose(file);
    
    printf("\nParsing complete:\n");
    printf("- Total lines processed: %d\n", line_number - 1);
    printf("- Valid transactions: %d\n", import_count);
    printf("- Errors/Warnings: %d\n", errors);
    
    if (import_count > 0) {
        printf("\nPreview of transactions to import:\n");
        display_import_preview(import_transactions, (import_count > 10) ? 10 : import_count);
        
        char confirm[10];
        get_user_input_string("Do you want to import these transactions? (y/n): ", confirm, sizeof(confirm));
        
        if (confirm[0] == 'y' || confirm[0] == 'Y') {
            int successful_imports = 0;
            int failed_imports = 0;
            
            // Begin database transaction
            ErrorCode result = begin_transaction();
            if (result != SUCCESS) {
                printf("Error: Failed to begin database transaction.\n");
                SAFE_FREE(import_transactions);
                return;
            }
            
            for (int i = 0; i < import_count; i++) {
                ErrorCode save_result = save_transaction(&import_transactions[i]);
                if (save_result == SUCCESS) {
                    successful_imports++;
                } else {
                    failed_imports++;
                    printf("Failed to import transaction %d: %s\n", i + 1, import_transactions[i].description);
                }
            }
            
            if (failed_imports == 0) {
                result = commit_transaction();
                if (result == SUCCESS) {
                    printf("\nImport successful!\n");
                    printf("- %d transactions imported\n", successful_imports);
                    
                    // Save to undo history
                    for (int i = 0; i < import_count; i++) {
                        save_undo_operation(OP_ADD_TRANSACTION, NULL, &import_transactions[i], NULL, NULL);
                    }
                } else {
                    rollback_transaction();
                    printf("Error: Failed to commit import. All changes rolled back.\n");
                }
            } else {
                rollback_transaction();
                printf("Error: Import failed due to %d errors. All changes rolled back.\n", failed_imports);
            }
        } else {
            printf("Import cancelled.\n");
        }
    } else {
        printf("No valid transactions found to import.\n");
    }
    
    SAFE_FREE(import_transactions);
}

void export_transactions_to_csv(void) {
    printf("\n=== EXPORT TRANSACTIONS TO CSV ===\n");
    
    // Get export options
    printf("Export options:\n");
    printf("1. All transactions\n");
    printf("2. Current month\n");
    printf("3. Date range\n");
    printf("4. Search results\n");
    
    int export_option = get_user_input_int("Choose export option: ", 1, 4);
    
    Transaction* transactions = NULL;
    int transaction_count = 0;
    ErrorCode result;
    
    switch (export_option) {
        case 1:
            result = load_transactions(&transactions, &transaction_count);
            break;
            
        case 2: {
            time_t now = time(NULL);
            struct tm* tm_now = localtime(&now);
            Date start_date = {tm_now->tm_year + 1900, tm_now->tm_mon + 1, 1};
            Date end_date = {tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday};
            result = load_transactions_by_date_range(&transactions, &transaction_count, start_date, end_date);
            break;
        }
        
        case 3: {
            Date start_date = get_user_input_date("Enter start date");
            Date end_date = get_user_input_date("Enter end date");
            result = load_transactions_by_date_range(&transactions, &transaction_count, start_date, end_date);
            break;
        }
        
        case 4: {
            printf("Perform a search first:\n");
            SearchCriteria criteria = {0};
            build_search_criteria(&criteria);
            transactions = search_transactions(&criteria, &transaction_count);
            result = (transactions != NULL) ? SUCCESS : ERROR_DATA_CORRUPTION;
            break;
        }
        
        default:
            result = ERROR_INVALID_INPUT;
            break;
    }
    
    if (result != SUCCESS || transactions == NULL || transaction_count == 0) {
        printf("No transactions to export.\n");
        SAFE_FREE(transactions);
        return;
    }
    
    // Get output filename
    char filename[MAX_STRING_LENGTH];
    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    snprintf(filename, sizeof(filename), "finance_export_%04d%02d%02d.csv",
             tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday);
    
    printf("Default filename: %s\n", filename);
    char custom_filename[MAX_STRING_LENGTH];
    get_user_input_string("Enter filename (or press Enter for default): ", custom_filename, sizeof(custom_filename));
    
    if (strlen(custom_filename) > 0) {
        SAFE_STRNCPY(filename, custom_filename, sizeof(filename));
        // Add .csv extension if not present
        if (strstr(filename, ".csv") == NULL) {
            SAFE_STRNCAT(filename, ".csv", sizeof(filename));
        }
    }
    
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Cannot create file '%s'.\n", filename);
        SAFE_FREE(transactions);
        return;
    }
    
    // Write CSV header
    fprintf(file, "ID,Date,Amount,Category,Type,Description\n");
    
    // Write transaction data
    for (int i = 0; i < transaction_count; i++) {
        char date_str[DATE_FORMAT_LENGTH];
        date_to_string(transactions[i].date, date_str);
        
        // Escape description field if it contains commas or quotes
        char escaped_description[MAX_DESCRIPTION_LENGTH * 2];
        escape_csv_field(transactions[i].description, escaped_description, sizeof(escaped_description));
        
        fprintf(file, "%d,%s,%.2f,\"%s\",%s,\"%s\"\n",
                transactions[i].id,
                date_str,
                transactions[i].amount,
                transactions[i].category,
                (transactions[i].type == INCOME) ? "income" : "expense",
                escaped_description);
    }
    
    fclose(file);
    
    printf("\nExport successful!\n");
    printf("- %d transactions exported\n", transaction_count);
    printf("- File saved as: %s\n", filename);
    
    SAFE_FREE(transactions);
}

int parse_csv_line(const char* line, Transaction* transaction) {
    if (line == NULL || transaction == NULL) {
        return 0;
    }
    
    // Make a copy of the line to work with
    char line_copy[MAX_STRING_LENGTH * 2];
    SAFE_STRNCPY(line_copy, line, sizeof(line_copy));
    trim_whitespace(line_copy);
    
    if (strlen(line_copy) == 0) {
        return 0;
    }
    
    // Parse CSV fields
    char* fields[6]; // ID, Date, Amount, Category, Type, Description
    int field_count = 0;
    
    char* token = strtok(line_copy, ",");
    while (token != NULL && field_count < 6) {
        // Remove quotes if present
        if (token[0] == '"' && token[strlen(token) - 1] == '"') {
            token[strlen(token) - 1] = '\0';
            token++;
        }
        fields[field_count] = token;
        field_count++;
        token = strtok(NULL, ",");
    }
    
    if (field_count < 5) { // At minimum we need ID, Date, Amount, Category, Type
        return 0;
    }
    
    // Parse ID (optional - will be auto-generated if not provided or if 0)
    transaction->id = (field_count > 0) ? atoi(fields[0]) : 0;
    
    // Parse Date
    if (field_count > 1 && validate_date_string(fields[1])) {
        transaction->date = string_to_date(fields[1]);
    } else {
        return 0;
    }
    
    // Parse Amount
    if (field_count > 2) {
        transaction->amount = atof(fields[2]);
        if (!validate_amount(transaction->amount)) {
            return 0;
        }
    } else {
        return 0;
    }
    
    // Parse Category
    if (field_count > 3) {
        SAFE_STRNCPY(transaction->category, fields[3], sizeof(transaction->category));
        if (!validate_category_name(transaction->category)) {
            return 0;
        }
    } else {
        return 0;
    }
    
    // Parse Type
    if (field_count > 4) {
        char type_lower[10];
        SAFE_STRNCPY(type_lower, fields[4], sizeof(type_lower));
        
        // Convert to lowercase
        for (int i = 0; type_lower[i]; i++) {
            type_lower[i] = tolower(type_lower[i]);
        }
        
        if (strcmp(type_lower, "income") == 0) {
            transaction->type = INCOME;
        } else if (strcmp(type_lower, "expense") == 0) {
            transaction->type = EXPENSE;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    
    // Parse Description (optional)
    if (field_count > 5) {
        SAFE_STRNCPY(transaction->description, fields[5], sizeof(transaction->description));
    } else {
        strcpy(transaction->description, "Imported transaction");
    }
    
    return 1;
}

void validate_csv_format(const char* filename) {
    if (!filename || !file_exists(filename)) {
        return;
    }
    
    FILE* file = fopen(filename, "r");
    if (!file) {
        return;
    }
    
    char line[MAX_STRING_LENGTH * 2];
    int line_count = 0;
    int valid_lines = 0;
    
    printf("Validating CSV format...\n");
    
    while (fgets(line, sizeof(line), file) && line_count < 10) { // Check first 10 lines
        line_count++;
        trim_whitespace(line);
        
        if (strlen(line) == 0) continue;
        
        // Skip header line detection
        if (line_count == 1 && (strstr(line, "date") != NULL || strstr(line, "Date") != NULL)) {
            continue;
        }
        
        Transaction test_transaction;
        if (parse_csv_line(line, &test_transaction)) {
            valid_lines++;
        } else {
            printf("Warning: Line %d appears to have invalid format.\n", line_count);
        }
    }
    
    fclose(file);
    
    if (valid_lines > 0) {
        printf("CSV format validation: %d/%d lines appear valid.\n", valid_lines, line_count);
    } else {
        printf("Warning: No valid transaction lines found in CSV file.\n");
    }
}

void display_import_preview(Transaction* transactions, int count) {
    if (transactions == NULL || count == 0) {
        return;
    }
    
    printf("\n%-12s %-8s %-10s %-15s %s\n", 
           "Date", "Type", "Amount", "Category", "Description");
    printf("--------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        char date_str[DATE_FORMAT_LENGTH];
        date_to_string(transactions[i].date, date_str);
        
        printf("%-12s %-8s $%-9.2f %-15s %.30s\n",
               date_str,
               (transactions[i].type == INCOME) ? "Income" : "Expense",
               transactions[i].amount,
               transactions[i].category,
               transactions[i].description);
    }
    
    if (count == 10) {
        printf("... (showing first 10 transactions)\n");
    }
}

void escape_csv_field(const char* input, char* output, int output_size) {
    if (input == NULL || output == NULL || output_size <= 0) {
        return;
    }
    
    int input_len = strlen(input);
    int output_pos = 0;
    
    for (int i = 0; i < input_len && output_pos < output_size - 1; i++) {
        if (input[i] == '"') {
            // Escape quotes by doubling them
            if (output_pos < output_size - 2) {
                output[output_pos++] = '"';
                output[output_pos++] = '"';
            }
        } else {
            output[output_pos++] = input[i];
        }
    }
    
    output[output_pos] = '\0';
}
