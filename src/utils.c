#include "../include/finance_tracker.h"

void clear_screen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause_for_user(void) {
    printf("\nPress Enter to continue...");
    while (getchar() != '\n');
}

int get_user_input_int(const char* prompt, int min, int max) {
    int value;
    char buffer[MAX_STRING_LENGTH];
    
    do {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            if (sscanf(buffer, "%d", &value) == 1) {
                if (value >= min && value <= max) {
                    return value;
                }
            }
        }
        printf("Invalid input. Please enter a number between %d and %d.\n", min, max);
    } while (1);
}

double get_user_input_double(const char* prompt, double min, double max) {
    double value;
    char buffer[MAX_STRING_LENGTH];
    
    do {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            if (sscanf(buffer, "%lf", &value) == 1) {
                if (value >= min && value <= max) {
                    return value;
                }
            }
        }
        printf("Invalid input. Please enter a number between %.2f and %.2f.\n", min, max);
    } while (1);
}

void get_user_input_string(const char* prompt, char* buffer, int max_length) {
    if (buffer == NULL || max_length <= 0) {
        return;
    }
    
    do {
        printf("%s", prompt ? prompt : "Enter input: ");
        if (fgets(buffer, max_length, stdin) != NULL) {
            // Remove newline character if present
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
            }
            trim_whitespace(buffer);
            if (strlen(buffer) > 0) {
                return;
            }
        }
        printf("Invalid input. Please enter a non-empty string.\n");
        
        // Clear any remaining input in the buffer
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    } while (1);
}

Date get_user_input_date(const char* prompt) {
    char buffer[MAX_STRING_LENGTH];
    Date date;
    
    do {
        printf("%s (YYYY-MM-DD): ", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            // Remove newline character
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
            }
            
            if (validate_date_string(buffer)) {
                date = string_to_date(buffer);
                if (is_valid_date(date)) {
                    return date;
                }
            }
        }
        printf("Invalid date format. Please use YYYY-MM-DD format.\n");
    } while (1);
}

int is_valid_date(Date date) {
    if (date.year < 1900 || date.year > 2100) return 0;
    if (date.month < 1 || date.month > 12) return 0;
    if (date.day < 1 || date.day > 31) return 0;
    
    // Check for specific month day limits
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Check for leap year
    if (date.month == 2 && ((date.year % 4 == 0 && date.year % 100 != 0) || (date.year % 400 == 0))) {
        days_in_month[1] = 29;
    }
    
    return date.day <= days_in_month[date.month - 1];
}

void date_to_string(Date date, char* buffer) {
    sprintf(buffer, "%04d-%02d-%02d", date.year, date.month, date.day);
}

Date string_to_date(const char* date_string) {
    Date date = {0, 0, 0};
    sscanf(date_string, "%d-%d-%d", &date.year, &date.month, &date.day);
    return date;
}

void trim_whitespace(char* str) {
    if (str == NULL) return;
    
    // Trim leading whitespace
    char* start = str;
    while (isspace((unsigned char)*start)) start++;
    
    // Trim trailing whitespace
    char* end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) end--;
    
    // Move trimmed string to beginning
    size_t len = end - start + 1;
    memmove(str, start, len);
    str[len] = '\0';
}

int compare_dates(Date date1, Date date2) {
    if (date1.year != date2.year) return date1.year - date2.year;
    if (date1.month != date2.month) return date1.month - date2.month;
    return date1.day - date2.day;
}

void format_currency(double amount, char* buffer) {
    sprintf(buffer, "$%.2f", amount);
}

// Validation functions
int validate_amount(double amount) {
    return amount > 0.0 && amount < 1000000.0;  // Reasonable limits
}

int validate_date_string(const char* date_string) {
    if (strlen(date_string) != 10) return 0;
    if (date_string[4] != '-' || date_string[7] != '-') return 0;
    
    // Check if year, month, day are numeric
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;  // Skip dashes
        if (!isdigit(date_string[i])) return 0;
    }
    
    return 1;
}

int validate_category_name(const char* category_name) {
    if (category_name == NULL || strlen(category_name) == 0 || strlen(category_name) >= MAX_CATEGORY_NAME) {
        return 0;
    }
    
    // Check for valid characters (letters, numbers, spaces, hyphens)
    for (size_t i = 0; i < strlen(category_name); i++) {
        char c = category_name[i];
        if (!isalnum(c) && c != ' ' && c != '-' && c != '_') {
            return 0;
        }
    }
    
    return 1;
}

// Error handling functions
void print_error(ErrorCode error, const char* function_name) {
    fprintf(stderr, "Error in %s: %s\n", 
            function_name ? function_name : "unknown", 
            error_to_string(error));
}

const char* error_to_string(ErrorCode error) {
    switch (error) {
        case SUCCESS:
            return "Success";
        case ERROR_MEMORY_ALLOCATION:
            return "Memory allocation failed";
        case ERROR_FILE_ACCESS:
            return "File access error";
        case ERROR_INVALID_INPUT:
            return "Invalid input provided";
        case ERROR_DATA_CORRUPTION:
            return "Data corruption detected";
        case ERROR_BUFFER_OVERFLOW:
            return "Buffer overflow prevented";
        case ERROR_NULL_POINTER:
            return "Null pointer error";
        default:
            return "Unknown error";
    }
}

ErrorCode handle_file_error(FILE* file, const char* filename, const char* operation) {
    if (file == NULL) {
        fprintf(stderr, "Failed to %s file: %s\n", 
                operation ? operation : "access", 
                filename ? filename : "unknown");
        return ERROR_FILE_ACCESS;
    }
    return SUCCESS;
}
