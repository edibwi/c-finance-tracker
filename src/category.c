#include "../include/finance_tracker.h"

// Default categories
static const char* default_income_categories[] = {
    "Salary", "Freelance", "Investment", "Gift", "Bonus", "Other Income"
};

static const char* default_expense_categories[] = {
    "Food", "Housing", "Transportation", "Entertainment", "Healthcare", 
    "Shopping", "Utilities", "Insurance", "Education", "Travel", "Other Expense"
};

void manage_categories(void) {
    int choice;
    do {
        printf("\n=== CATEGORY MANAGEMENT ===\n");
        printf("1. View Categories\n");
        printf("2. Add Category\n");
        printf("3. Delete Category\n");
        printf("0. Back to Main Menu\n");
        printf("============================\n");
        
        choice = get_user_input_int("Enter your choice: ", 0, 3);
        
        switch (choice) {
            case 1:
                view_categories();
                break;
            case 2:
                add_category();
                break;
            case 3:
                delete_category();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
        
        if (choice != 0) {
            pause_for_user();
        }
    } while (choice != 0);
}

ErrorCode add_category(void) {
    printf("\n=== ADD CATEGORY ===\n");
    
    Category new_category;
    memset(&new_category, 0, sizeof(Category));
    
    get_user_input_string("Enter category name: ", new_category.name, sizeof(new_category.name));
    
    if (!validate_category_name(new_category.name)) {
        printf("Invalid category name. Use only letters, numbers, spaces, hyphens, and underscores.\n");
        return ERROR_INVALID_INPUT;
    }
    
    printf("Category type:\n");
    printf("1. Income\n");
    printf("2. Expense\n");
    int type_choice = get_user_input_int("Choose type: ", 1, 2);
    new_category.type = (type_choice == 1) ? INCOME : EXPENSE;
    new_category.is_default = 0;
    
    // Load existing categories
    int category_count = 0;
    Category* categories = NULL;
    ErrorCode result = load_categories(&categories, &category_count);
    
    if (result != SUCCESS) {
        print_error(result, "load_categories");
        SAFE_FREE(categories);
        return result;
    }
    
    // Check if category already exists
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, new_category.name) == 0 && 
            categories[i].type == new_category.type) {
            printf("Category already exists!\n");
            SAFE_FREE(categories);
            return ERROR_DATA_CORRUPTION;
        }
    }
    
    // Add new category
    if (category_count < MAX_CATEGORIES) {
        SAFE_REALLOC(categories, Category, category_count + 1);
        categories[category_count] = new_category;
        category_count++;
        
        result = save_categories(categories, category_count);
        if (result != SUCCESS) {
            print_error(result, "save_categories");
            SAFE_FREE(categories);
            return result;
        }
        
        printf("Category '%s' added successfully!\n", new_category.name);
    } else {
        printf("Maximum number of categories reached!\n");
        SAFE_FREE(categories);
        return ERROR_BUFFER_OVERFLOW;
    }
    
    SAFE_FREE(categories);
    return SUCCESS;
}

ErrorCode view_categories(void) {
    printf("\n=== CATEGORIES ===\n");

    int category_count = 0;
    Category* categories = NULL;
    ErrorCode result = load_categories(&categories, &category_count);

    if (result != SUCCESS) {
        print_error(result, "load_categories");
        SAFE_FREE(categories);
        return result;
    }

    if (category_count == 0) {
        printf("No categories found. Initializing defaults...\n");
        SAFE_FREE(categories);
        result = initialize_default_categories();
        if (result != SUCCESS) {
            print_error(result, "initialize_default_categories");
            return result;
        }
        result = load_categories(&categories, &category_count);
        if (result != SUCCESS) {
            print_error(result, "load_categories");
            SAFE_FREE(categories);
            return result;
        }
    }

    printf("\nINCOME CATEGORIES:\n");
    printf("%-20s %s\n", "Category", "Default");
    printf("----------------------------------------\n");
    for (int i = 0; i < category_count; i++) {
        if (categories[i].type == INCOME) {
            printf("%-20s %s\n", categories[i].name, 
                   categories[i].is_default ? "Yes" : "No");
        }
    }

    printf("\nEXPENSE CATEGORIES:\n");
    printf("%-20s %s\n", "Category", "Default");
    printf("----------------------------------------\n");
    for (int i = 0; i < category_count; i++) {
        if (categories[i].type == EXPENSE) {
            printf("%-20s %s\n", categories[i].name, 
                   categories[i].is_default ? "Yes" : "No");
        }
    }

    SAFE_FREE(categories);
    return SUCCESS;
}

ErrorCode delete_category(void) {
    printf("\n=== DELETE CATEGORY ===\n");

    view_categories();

    char category_name[MAX_CATEGORY_NAME];
    get_user_input_string("Enter category name to delete: ", category_name, sizeof(category_name));

    int category_count = 0;
    Category* categories = NULL;
    ErrorCode result = load_categories(&categories, &category_count);

    if (result != SUCCESS) {
        print_error(result, "load_categories");
        SAFE_FREE(categories);
        return result;
    }

    int found_index = -1;
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            if (categories[i].is_default) {
                printf("Cannot delete default category '%s'\n", category_name);
                SAFE_FREE(categories);
                return ERROR_INVALID_INPUT;
            }
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("Category '%s' not found.\n", category_name);
        SAFE_FREE(categories);
        return ERROR_INVALID_INPUT;
    }

    // Remove category by shifting array
    for (int i = found_index; i < category_count - 1; i++) {
        categories[i] = categories[i + 1];
    }
    category_count--;

    result = save_categories(categories, category_count);
    if (result != SUCCESS) {
        print_error(result, "save_categories");
        SAFE_FREE(categories);
        return result;
    }
    printf("Category '%s' deleted successfully!\n", category_name);

    SAFE_FREE(categories);
    return SUCCESS;
}

ErrorCode load_categories(Category** categories, int* count) {
    if (categories == NULL || count == NULL) {
        return ERROR_NULL_POINTER;
    }
    
    *count = 0;
    *categories = NULL;
    
    FILE* file = fopen("data/categories.csv", "r");
    if (file == NULL) {
        return handle_file_error(file, "data/categories.csv", "open for reading");
    }
    
    char line[MAX_STRING_LENGTH];
    // Skip header line if it exists
    if (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "name,type,is_default", 20) != 0) {
            rewind(file);  // No header, go back to start
        }
    }
    
    SAFE_MALLOC(*categories, Category, MAX_CATEGORIES);
    
    while (fgets(line, sizeof(line), file) && *count < MAX_CATEGORIES) {
        Category category;
        memset(&category, 0, sizeof(Category));
        char type_str[10];
        int is_default_int;
        
        if (sscanf(line, "%49[^,],%9[^,],%d", 
                   category.name, type_str, &is_default_int) == 3) {
            category.type = (strcmp(type_str, "income") == 0) ? INCOME : EXPENSE;
            category.is_default = is_default_int;
            (*categories)[*count] = category;
            (*count)++;
        }
    }
    
    fclose(file);
    return SUCCESS;
}

ErrorCode save_categories(const Category* categories, int count) {
    if (categories == NULL || count < 0) {
        return ERROR_NULL_POINTER;
    }
    
    FILE* file = fopen("data/categories.csv", "w");
    if (file == NULL) {
        return handle_file_error(file, "data/categories.csv", "open for writing");
    }
    
    if (fprintf(file, "name,type,is_default\n") < 0) {
        fclose(file);
        return ERROR_FILE_ACCESS;
    }
    
    for (int i = 0; i < count; i++) {
        int result = fprintf(file, "%s,%s,%d\n",
                           categories[i].name,
                           (categories[i].type == INCOME) ? "income" : "expense",
                           categories[i].is_default);
        if (result < 0) {
            fclose(file);
            return ERROR_FILE_ACCESS;
        }
    }
    
    if (fclose(file) != 0) {
        return ERROR_FILE_ACCESS;
    }
    
    return SUCCESS;
}

ErrorCode initialize_default_categories(void) {
    if (file_exists("data/categories.csv")) {
        return SUCCESS;  // Categories already initialized
    }
    
    FILE* file = fopen("data/categories.csv", "w");
    if (file == NULL) {
        return handle_file_error(file, "data/categories.csv", "create");
    }
    
    if (fprintf(file, "name,type,is_default\n") < 0) {
        fclose(file);
        return ERROR_FILE_ACCESS;
    }
    
    // Add default income categories
    int num_income = sizeof(default_income_categories) / sizeof(default_income_categories[0]);
    for (int i = 0; i < num_income; i++) {
        if (fprintf(file, "%s,income,1\n", default_income_categories[i]) < 0) {
            fclose(file);
            return ERROR_FILE_ACCESS;
        }
    }
    
    // Add default expense categories
    int num_expense = sizeof(default_expense_categories) / sizeof(default_expense_categories[0]);
    for (int i = 0; i < num_expense; i++) {
        if (fprintf(file, "%s,expense,1\n", default_expense_categories[i]) < 0) {
            fclose(file);
            return ERROR_FILE_ACCESS;
        }
    }
    
    if (fclose(file) != 0) {
        return ERROR_FILE_ACCESS;
    }
    
    return SUCCESS;
}

int is_valid_category(const char* category_name, TransactionType type) {
    if (category_name == NULL) {
        return 0;
    }
    
    int category_count = 0;
    Category* categories = NULL;
    ErrorCode result = load_categories(&categories, &category_count);
    
    if (result != SUCCESS) {
        SAFE_FREE(categories);
        return 0;
    }
    
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, category_name) == 0 && 
            categories[i].type == type) {
            SAFE_FREE(categories);
            return 1;
        }
    }
    
    SAFE_FREE(categories);
    return 0;
}