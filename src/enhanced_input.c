#include "../include/finance_tracker.h"

static InputHistory input_history = {0};
static UndoManager undo_manager = {0};

void init_input_history(void) {
    memset(&input_history, 0, sizeof(InputHistory));
    input_history.description_count = 0;
    input_history.amount_count = 0;
}

void add_to_description_history(const char* description) {
    if (description == NULL || strlen(description) == 0) {
        return;
    }
    
    // Check if description already exists
    for (int i = 0; i < input_history.description_count; i++) {
        if (strcmp(input_history.descriptions[i].text, description) == 0) {
            input_history.descriptions[i].usage_count++;
            input_history.descriptions[i].timestamp = time(NULL);
            return;
        }
    }
    
    // Add new description
    if (input_history.description_count < MAX_HISTORY_ITEMS) {
        SAFE_STRNCPY(input_history.descriptions[input_history.description_count].text, 
                    description, sizeof(input_history.descriptions[0].text));
        input_history.descriptions[input_history.description_count].timestamp = time(NULL);
        input_history.descriptions[input_history.description_count].usage_count = 1;
        input_history.description_count++;
    } else {
        // Replace oldest item
        int oldest_index = 0;
        time_t oldest_time = input_history.descriptions[0].timestamp;
        
        for (int i = 1; i < MAX_HISTORY_ITEMS; i++) {
            if (input_history.descriptions[i].timestamp < oldest_time) {
                oldest_time = input_history.descriptions[i].timestamp;
                oldest_index = i;
            }
        }
        
        SAFE_STRNCPY(input_history.descriptions[oldest_index].text, 
                    description, sizeof(input_history.descriptions[0].text));
        input_history.descriptions[oldest_index].timestamp = time(NULL);
        input_history.descriptions[oldest_index].usage_count = 1;
    }
}

void add_to_amount_history(double amount) {
    if (amount <= 0) {
        return;
    }
    
    // Check if amount already exists
    for (int i = 0; i < input_history.amount_count; i++) {
        if (fabs(input_history.amounts[i] - amount) < 0.01) {
            return; // Already exists
        }
    }
    
    // Add new amount
    if (input_history.amount_count < MAX_HISTORY_ITEMS) {
        input_history.amounts[input_history.amount_count] = amount;
        input_history.amount_count++;
    } else {
        // Replace oldest (shift array)
        for (int i = 0; i < MAX_HISTORY_ITEMS - 1; i++) {
            input_history.amounts[i] = input_history.amounts[i + 1];
        }
        input_history.amounts[MAX_HISTORY_ITEMS - 1] = amount;
    }
}

char* get_user_input_with_autocomplete(const char* prompt, char* buffer, int max_length, 
                                      const char** suggestions, int suggestion_count) {
    if (buffer == NULL || max_length <= 0) {
        return NULL;
    }
    
    printf("%s", prompt ? prompt : "Enter input: ");
    printf("\nSuggestions: ");
    for (int i = 0; i < suggestion_count && i < 5; i++) {
        printf("[%d] %s  ", i + 1, suggestions[i]);
    }
    printf("\nEnter text or number for suggestion: ");
    
    char input[MAX_STRING_LENGTH];
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        trim_whitespace(input);
        
        // Check if it's a number (suggestion selection)
        if (strlen(input) == 1 && isdigit(input[0])) {
            int choice = input[0] - '0';
            if (choice >= 1 && choice <= suggestion_count && choice <= 5) {
                SAFE_STRNCPY(buffer, suggestions[choice - 1], max_length);
                return buffer;
            }
        }
        
        // Use as direct input
        SAFE_STRNCPY(buffer, input, max_length);
        return buffer;
    }
    
    buffer[0] = '\0';
    return buffer;
}

double get_user_input_double_with_history(const char* prompt, double min, double max) {
    printf("\n%s", prompt ? prompt : "Enter amount: ");
    
    // Display recent amounts
    if (input_history.amount_count > 0) {
        printf("\nRecent amounts: ");
        int display_count = (input_history.amount_count > 5) ? 5 : input_history.amount_count;
        for (int i = input_history.amount_count - display_count; i < input_history.amount_count; i++) {
            printf("[%d] $%.2f  ", i - (input_history.amount_count - display_count) + 1, 
                   input_history.amounts[i]);
        }
        printf("\nEnter amount or number for recent: ");
    }
    
    double value;
    char buffer[MAX_STRING_LENGTH];
    
    do {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            trim_whitespace(buffer);
            
            // Check if it's a history selection
            if (strlen(buffer) == 1 && isdigit(buffer[0]) && input_history.amount_count > 0) {
                int choice = buffer[0] - '0';
                int display_count = (input_history.amount_count > 5) ? 5 : input_history.amount_count;
                if (choice >= 1 && choice <= display_count) {
                    value = input_history.amounts[input_history.amount_count - display_count + choice - 1];
                    if (value >= min && value <= max) {
                        return value;
                    }
                }
            }
            
            // Parse as regular double
            if (sscanf(buffer, "%lf", &value) == 1) {
                if (value >= min && value <= max) {
                    return value;
                }
            }
        }
        printf("Invalid input. Please enter a number between %.2f and %.2f: ", min, max);
    } while (1);
}

void display_description_suggestions(const char* partial_input) {
    if (partial_input == NULL || input_history.description_count == 0) {
        return;
    }
    
    printf("\nMatching descriptions:\n");
    int match_count = 0;
    
    for (int i = 0; i < input_history.description_count && match_count < 10; i++) {
        if (strstr(input_history.descriptions[i].text, partial_input) != NULL) {
            printf("[%d] %s (used %d times)\n", 
                   match_count + 1, 
                   input_history.descriptions[i].text,
                   input_history.descriptions[i].usage_count);
            match_count++;
        }
    }
    
    if (match_count == 0) {
        printf("No matching descriptions found.\n");
    }
}

void display_amount_history(void) {
    if (input_history.amount_count == 0) {
        printf("No amount history available.\n");
        return;
    }
    
    printf("\nRecent amounts:\n");
    for (int i = 0; i < input_history.amount_count; i++) {
        printf("$%.2f  ", input_history.amounts[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    if (input_history.amount_count % 10 != 0) printf("\n");
}

// Undo/Redo Functions
void init_undo_manager(void) {
    memset(&undo_manager, 0, sizeof(UndoManager));
    undo_manager.current_index = -1;
    undo_manager.operation_count = 0;
}

void save_undo_operation(OperationType type, const Transaction* old_trans, 
                        const Transaction* new_trans, const Category* old_cat, const Category* new_cat) {
    // Move to next position
    undo_manager.current_index++;
    
    // If we're at max capacity, shift operations
    if (undo_manager.current_index >= MAX_UNDO_OPERATIONS) {
        for (int i = 0; i < MAX_UNDO_OPERATIONS - 1; i++) {
            undo_manager.operations[i] = undo_manager.operations[i + 1];
        }
        undo_manager.current_index = MAX_UNDO_OPERATIONS - 1;
    }
    
    // Clear any redo operations (we're creating a new branch)
    if (undo_manager.current_index < undo_manager.operation_count - 1) {
        undo_manager.operation_count = undo_manager.current_index + 1;
    } else {
        undo_manager.operation_count++;
        if (undo_manager.operation_count > MAX_UNDO_OPERATIONS) {
            undo_manager.operation_count = MAX_UNDO_OPERATIONS;
        }
    }
    
    // Save the operation
    UndoOperation* op = &undo_manager.operations[undo_manager.current_index];
    op->type = type;
    op->timestamp = time(NULL);
    
    if (old_trans) op->old_transaction = *old_trans;
    if (new_trans) op->new_transaction = *new_trans;
    if (old_cat) op->old_category = *old_cat;
    if (new_cat) op->new_category = *new_cat;
}

int undo_last_operation(void) {
    if (undo_manager.current_index < 0) {
        printf("Nothing to undo.\n");
        return 0;
    }
    
    UndoOperation* op = &undo_manager.operations[undo_manager.current_index];
    
    switch (op->type) {
        case OP_ADD_TRANSACTION:
            // Delete the added transaction
            delete_transaction_by_id(op->new_transaction.id);
            printf("Undid: Add transaction (ID: %d)\n", op->new_transaction.id);
            break;
            
        case OP_EDIT_TRANSACTION:
            // Restore the old transaction
            update_transaction(&op->old_transaction);
            printf("Undid: Edit transaction (ID: %d)\n", op->old_transaction.id);
            break;
            
        case OP_DELETE_TRANSACTION:
            // Restore the deleted transaction
            save_transaction(&op->old_transaction);
            printf("Undid: Delete transaction (ID: %d)\n", op->old_transaction.id);
            break;
            
        case OP_ADD_CATEGORY:
            // Delete the added category
            delete_category_by_name(op->new_category.name, op->new_category.type);
            printf("Undid: Add category '%s'\n", op->new_category.name);
            break;
            
        case OP_DELETE_CATEGORY:
            // Restore the deleted category
            save_category(&op->old_category);
            printf("Undid: Delete category '%s'\n", op->old_category.name);
            break;
    }
    
    undo_manager.current_index--;
    return 1;
}

int redo_last_operation(void) {
    if (undo_manager.current_index >= undo_manager.operation_count - 1) {
        printf("Nothing to redo.\n");
        return 0;
    }
    
    undo_manager.current_index++;
    UndoOperation* op = &undo_manager.operations[undo_manager.current_index];
    
    switch (op->type) {
        case OP_ADD_TRANSACTION:
            // Re-add the transaction
            save_transaction(&op->new_transaction);
            printf("Redid: Add transaction (ID: %d)\n", op->new_transaction.id);
            break;
            
        case OP_EDIT_TRANSACTION:
            // Apply the edit again
            update_transaction(&op->new_transaction);
            printf("Redid: Edit transaction (ID: %d)\n", op->new_transaction.id);
            break;
            
        case OP_DELETE_TRANSACTION:
            // Delete the transaction again
            delete_transaction_by_id(op->old_transaction.id);
            printf("Redid: Delete transaction (ID: %d)\n", op->old_transaction.id);
            break;
            
        case OP_ADD_CATEGORY:
            // Re-add the category
            save_category(&op->new_category);
            printf("Redid: Add category '%s'\n", op->new_category.name);
            break;
            
        case OP_DELETE_CATEGORY:
            // Delete the category again
            delete_category_by_name(op->old_category.name, op->old_category.type);
            printf("Redid: Delete category '%s'\n", op->old_category.name);
            break;
    }
    
    return 1;
}

void display_undo_history(void) {
    if (undo_manager.operation_count == 0) {
        printf("No operation history.\n");
        return;
    }
    
    printf("\nOperation History:\n");
    printf("%-5s %-15s %-20s %s\n", "Index", "Operation", "Details", "Timestamp");
    printf("-----------------------------------------------------------\n");
    
    for (int i = 0; i < undo_manager.operation_count; i++) {
        UndoOperation* op = &undo_manager.operations[i];
        char details[50];
        char timestamp[20];
        char status = (i <= undo_manager.current_index) ? '*' : ' ';
        
        strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&op->timestamp));
        
        switch (op->type) {
            case OP_ADD_TRANSACTION:
                snprintf(details, sizeof(details), "Transaction ID: %d", op->new_transaction.id);
                printf("%-4d%c %-15s %-20s %s\n", i, status, "Add Transaction", details, timestamp);
                break;
            case OP_EDIT_TRANSACTION:
                snprintf(details, sizeof(details), "Transaction ID: %d", op->old_transaction.id);
                printf("%-4d%c %-15s %-20s %s\n", i, status, "Edit Transaction", details, timestamp);
                break;
            case OP_DELETE_TRANSACTION:
                snprintf(details, sizeof(details), "Transaction ID: %d", op->old_transaction.id);
                printf("%-4d%c %-15s %-20s %s\n", i, status, "Delete Transaction", details, timestamp);
                break;
            case OP_ADD_CATEGORY:
                snprintf(details, sizeof(details), "Category: %s", op->new_category.name);
                printf("%-4d%c %-15s %-20s %s\n", i, status, "Add Category", details, timestamp);
                break;
            case OP_DELETE_CATEGORY:
                snprintf(details, sizeof(details), "Category: %s", op->old_category.name);
                printf("%-4d%c %-15s %-20s %s\n", i, status, "Delete Category", details, timestamp);
                break;
        }
    }
    printf("\n* = Current position\n");
}

void clear_undo_history(void) {
    init_undo_manager();
    printf("Undo history cleared.\n");
}
