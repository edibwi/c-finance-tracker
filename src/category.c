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

void add_category(void) {
    printf("\n=== ADD CATEGORY ===\n");
    
    Category new_category;
    get_user_input_string("Enter category name: ", new_category.name, sizeof(new_category.name));
    
    if (!validate_category_name(new_category.name)) {
        printf("Invalid category name. Use only letters, numbers, spaces, hyphens, and underscores.\n");
        return;
    }
    
    printf("Category type:\n");
    printf("1. Income\n");
    printf("2. Expense\n");
    int type_choice = get_user_input_int("Choose type: ", 1, 2);
    new_category.type = (type_choice == 1) ? INCOME : EXPENSE;
    new_category.is_default = 0;
    
    // Load existing categories
    int category_count;
    Category* categories = load_categories(&category_count);
    
    // Check if category already exists
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, new_category.name) == 0 && 
            categories[i].type == new_category.type) {
            printf("Category already exists!\n");
            free(categories);
            return;
        }
    }
    
    // Add new category
    if (category_count < MAX_CATEGORIES) {
        categories = realloc(categories, (category_count + 1) * sizeof(Category));
        categories[category_count] = new_category;
        category_count++;
        
        save_categories(categories, category_count);
        printf("Category '%s' added successfully!\n", new_category.name);
    } else {
        printf("Maximum number of categories reached!\n");
    }
    
    free(categories);
}

void view_categories(void) {
    printf("\n=== CATEGORIES ===\n");
    
    int category_count;
    Category* categories = load_categories(&category_count);
    
    if (category_count == 0) {
        printf("No categories found. Initializing defaults...\n");
        initialize_default_categories();
        free(categories);
        categories = load_categories(&category_count);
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
    
    free(categories);
}

void delete_category(void) {
    printf("\n=== DELETE CATEGORY ===\n");
    
    view_categories();
    
    char category_name[MAX_CATEGORY_NAME];
    get_user_input_string("Enter category name to delete: ", category_name, sizeof(category_name));
    
    int category_count;
    Category* categories = load_categories(&category_count);
    
    int found_index = -1;
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            if (categories[i].is_default) {
                printf("Cannot delete default category '%s'\n", category_name);
                free(categories);
                return;
            }
            found_index = i;
            break;
        }
    }
    
    if (found_index == -1) {
        printf("Category '%s' not found.\n", category_name);
        free(categories);
        return;
    }
    
    // Remove category by shifting array
    for (int i = found_index; i < category_count - 1; i++) {
        categories[i] = categories[i + 1];
    }
    category_count--;
    
    save_categories(categories, category_count);
    printf("Category '%s' deleted successfully!\n", category_name);
    
    free(categories);
}

Category* load_categories(int* count) {
    *count = 0;
    Category* categories = NULL;
    
    FILE* file = fopen("data/categories.csv", "r");
    if (!file) {
        return categories;
    }
    
    char line[MAX_STRING_LENGTH];
    // Skip header line if it exists
    if (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "name,type,is_default", 20) != 0) {
            rewind(file);  // No header, go back to start
        }
    }
    
    categories = malloc(MAX_CATEGORIES * sizeof(Category));
    
    while (fgets(line, sizeof(line), file) && *count < MAX_CATEGORIES) {
        Category category;
        char type_str[10];
        int is_default_int;
        
        if (sscanf(line, "%49[^,],%9[^,],%d", 
                   category.name, type_str, &is_default_int) == 3) {
            category.type = (strcmp(type_str, "income") == 0) ? INCOME : EXPENSE;
            category.is_default = is_default_int;
            categories[*count] = category;
            (*count)++;
        }
    }
    
    fclose(file);
    return categories;
}

void save_categories(Category* categories, int count) {
    FILE* file = fopen("data/categories.csv", "w");
    if (!file) {
        printf("Error: Could not save categories.\n");
        return;
    }
    
    fprintf(file, "name,type,is_default\n");
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d\n",
                categories[i].name,
                (categories[i].type == INCOME) ? "income" : "expense",
                categories[i].is_default);
    }
    
    fclose(file);
}

void initialize_default_categories(void) {
    if (file_exists("data/categories.csv")) {
        return;  // Categories already initialized
    }
    
    FILE* file = fopen("data/categories.csv", "w");
    if (!file) {
        printf("Error: Could not create categories file.\n");
        return;
    }
    
    fprintf(file, "name,type,is_default\n");
    
    // Add default income categories
    int num_income = sizeof(default_income_categories) / sizeof(default_income_categories[0]);
    for (int i = 0; i < num_income; i++) {
        fprintf(file, "%s,income,1\n", default_income_categories[i]);
    }
    
    // Add default expense categories
    int num_expense = sizeof(default_expense_categories) / sizeof(default_expense_categories[0]);
    for (int i = 0; i < num_expense; i++) {
        fprintf(file, "%s,expense,1\n", default_expense_categories[i]);
    }
    
    fclose(file);
}

int is_valid_category(const char* category_name, TransactionType type) {
    int category_count;
    Category* categories = load_categories(&category_count);
    
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, category_name) == 0 && 
            categories[i].type == type) {
            free(categories);
            return 1;
        }
    }
    
    free(categories);
    return 0;
}
