#ifndef FINANCE_TRACKER_H
#define FINANCE_TRACKER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Constants
#define MAX_STRING_LENGTH 256
#define MAX_CATEGORIES 50
#define MAX_TRANSACTIONS 1000
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_CATEGORY_NAME 50
#define DATE_FORMAT_LENGTH 11  // "YYYY-MM-DD\0"

// Error codes
typedef enum {
    SUCCESS = 0,
    ERROR_MEMORY_ALLOCATION = -1,
    ERROR_FILE_ACCESS = -2,
    ERROR_INVALID_INPUT = -3,
    ERROR_DATA_CORRUPTION = -4,
    ERROR_BUFFER_OVERFLOW = -5,
    ERROR_NULL_POINTER = -6
} ErrorCode;

// Safe memory allocation macros
#define SAFE_MALLOC(ptr, type, count) do { \
    ptr = malloc(sizeof(type) * (count)); \
    if (ptr == NULL) { \
        fprintf(stderr, "Memory allocation failed at %s:%d\n", __FILE__, __LINE__); \
        return ERROR_MEMORY_ALLOCATION; \
    } \
} while(0)

#define SAFE_REALLOC(ptr, type, count) do { \
    type* temp = realloc(ptr, sizeof(type) * (count)); \
    if (temp == NULL) { \
        fprintf(stderr, "Memory reallocation failed at %s:%d\n", __FILE__, __LINE__); \
        free(ptr); \
        return ERROR_MEMORY_ALLOCATION; \
    } \
    ptr = temp; \
} while(0)

#define SAFE_FREE(ptr) do { \
    if (ptr != NULL) { \
        free(ptr); \
        ptr = NULL; \
    } \
} while(0)

// Safe string operations
#define SAFE_STRNCPY(dest, src, size) do { \
    strncpy(dest, src, (size) - 1); \
    dest[(size) - 1] = '\0'; \
} while(0)

#define SAFE_STRNCAT(dest, src, size) do { \
    size_t current_len = strlen(dest); \
    if (current_len < (size) - 1) { \
        strncat(dest, src, (size) - current_len - 1); \
    } \
} while(0)

// Transaction types
typedef enum {
    INCOME,
    EXPENSE
} TransactionType;

// Date structure
typedef struct {
    int year;
    int month;
    int day;
} Date;

// Transaction structure
typedef struct {
    int id;
    Date date;
    double amount;
    char category[MAX_CATEGORY_NAME];
    TransactionType type;
    char description[MAX_DESCRIPTION_LENGTH];
} Transaction;

// Category structure
typedef struct {
    char name[MAX_CATEGORY_NAME];
    TransactionType type;
    int is_default;
} Category;

// Monthly summary structure
typedef struct {
    int year;
    int month;
    double total_income;
    double total_expenses;
    double savings;
    double savings_rate;
} MonthlySummary;

// Function declarations

// Main menu functions
void display_main_menu(void);
void process_menu_choice(int choice);

// Transaction management functions
ErrorCode add_transaction(void);
ErrorCode view_transactions(void);
ErrorCode edit_transaction(void);
ErrorCode delete_transaction(void);
ErrorCode load_transactions(Transaction** transactions, int* count);
ErrorCode save_transaction(const Transaction* transaction);
ErrorCode save_all_transactions(const Transaction* transactions, int count);
int validate_transaction(const Transaction* transaction);

// Category management functions
ErrorCode manage_categories(void);
ErrorCode add_category(void);
ErrorCode view_categories(void);
ErrorCode delete_category(void);
ErrorCode load_categories(Category** categories, int* count);
ErrorCode save_categories(const Category* categories, int count);
ErrorCode initialize_default_categories(void);
int is_valid_category(const char* category_name, TransactionType type);

// Report functions
void generate_reports_menu(void);
void monthly_summary_report(void);
void category_breakdown_report(void);
void savings_rate_report(void);
void compare_periods_report(void);
MonthlySummary calculate_monthly_summary(int year, int month);

// Visualization functions
void display_charts_menu(void);
void show_category_chart(void);
void show_trend_chart(void);
void show_budget_comparison(void);
void draw_bar_chart(const char* title, const char** labels, double* values, int count, double max_value);
void draw_line_chart(const char* title, double* values, int count, const char** labels);

// File management functions
char* get_transaction_filename(int year, int month);
void ensure_data_directories_exist(void);
int file_exists(const char* filename);
void backup_data(void);
void restore_data(void);

// Utility functions
void clear_screen(void);
void pause_for_user(void);
int get_user_input_int(const char* prompt, int min, int max);
double get_user_input_double(const char* prompt, double min, double max);
void get_user_input_string(const char* prompt, char* buffer, int max_length);
Date get_user_input_date(const char* prompt);
int is_valid_date(Date date);
void date_to_string(Date date, char* buffer);
Date string_to_date(const char* date_string);
void trim_whitespace(char* str);
int compare_dates(Date date1, Date date2);
void format_currency(double amount, char* buffer);

// Input validation functions
int validate_amount(double amount);
int validate_date_string(const char* date_string);
int validate_category_name(const char* category_name);

// Error handling functions
void print_error(ErrorCode error, const char* function_name);
const char* error_to_string(ErrorCode error);
ErrorCode handle_file_error(FILE* file, const char* filename, const char* operation);

#endif // FINANCE_TRACKER_H
