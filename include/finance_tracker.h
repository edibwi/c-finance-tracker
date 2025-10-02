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
#define MAX_HISTORY_ITEMS 100
#define MAX_UNDO_OPERATIONS 50
#define ITEMS_PER_PAGE 10
#define MAX_SEARCH_RESULTS 1000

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

// Sort options for transactions
typedef enum {
    SORT_BY_DATE_DESC = 0,
    SORT_BY_DATE_ASC = 1,
    SORT_BY_AMOUNT_DESC = 2,
    SORT_BY_AMOUNT_ASC = 3,
    SORT_BY_CATEGORY = 4,
    SORT_BY_TYPE = 5,
    SORT_BY_ID_DESC = 6,
    SORT_BY_ID_ASC = 7
} SortOption;

// Filter options
typedef enum {
    FILTER_ALL = 0,
    FILTER_TODAY = 1,
    FILTER_THIS_WEEK = 2,
    FILTER_THIS_MONTH = 3,
    FILTER_LAST_MONTH = 4,
    FILTER_THIS_YEAR = 5,
    FILTER_INCOME_ONLY = 6,
    FILTER_EXPENSE_ONLY = 7,
    FILTER_CATEGORY = 8,
    FILTER_DATE_RANGE = 9,
    FILTER_AMOUNT_RANGE = 10
} FilterOption;

// Operation types for undo/redo
typedef enum {
    OP_ADD_TRANSACTION = 0,
    OP_EDIT_TRANSACTION = 1,
    OP_DELETE_TRANSACTION = 2,
    OP_ADD_CATEGORY = 3,
    OP_DELETE_CATEGORY = 4
} OperationType;

// Input history item
typedef struct {
    char text[MAX_STRING_LENGTH];
    time_t timestamp;
    int usage_count;
} HistoryItem;

// Input history structure
typedef struct {
    HistoryItem descriptions[MAX_HISTORY_ITEMS];
    double amounts[MAX_HISTORY_ITEMS];
    int description_count;
    int amount_count;
} InputHistory;

// Undo/Redo operation
typedef struct {
    OperationType type;
    Transaction old_transaction;
    Transaction new_transaction;
    Category old_category;
    Category new_category;
    time_t timestamp;
} UndoOperation;

// Undo/Redo manager
typedef struct {
    UndoOperation operations[MAX_UNDO_OPERATIONS];
    int current_index;
    int operation_count;
} UndoManager;

// Search criteria
typedef struct {
    char description_search[MAX_DESCRIPTION_LENGTH];
    char category_search[MAX_CATEGORY_NAME];
    double min_amount;
    double max_amount;
    Date start_date;
    Date end_date;
    TransactionType type;
    int use_description;
    int use_category;
    int use_amount_range;
    int use_date_range;
    int use_type;
} SearchCriteria;

// Pagination structure
typedef struct {
    int current_page;
    int items_per_page;
    int total_items;
    int total_pages;
} Pagination;

// Function declarations

// Main menu functions
void display_main_menu(void);
void process_menu_choice(int choice);

// Enhanced Input Handling Functions
void init_input_history(void);
void add_to_description_history(const char* description);
void add_to_amount_history(double amount);
char* get_user_input_with_autocomplete(const char* prompt, char* buffer, int max_length, 
                                      const char** suggestions, int suggestion_count);
double get_user_input_double_with_history(const char* prompt, double min, double max);
void display_description_suggestions(const char* partial_input);
void display_amount_history(void);

// Search and Filter Functions
void search_transactions_menu(void);
void advanced_search_transactions(void);
Transaction* search_transactions(const SearchCriteria* criteria, int* result_count);
void build_search_criteria(SearchCriteria* criteria);
void apply_quick_filter(FilterOption filter);
void display_search_results(Transaction* transactions, int count, const char* search_info);

// Sorting and Pagination Functions
void sort_transactions(Transaction* transactions, int count, SortOption sort_by);
void display_transactions_paginated(Transaction* transactions, int count, Pagination* pagination);
void navigate_transaction_pages(Transaction* transactions, int count);
SortOption get_sort_preference(void);

// Undo/Redo Functions
void init_undo_manager(void);
void save_undo_operation(OperationType type, const Transaction* old_trans, 
                        const Transaction* new_trans, const Category* old_cat, const Category* new_cat);
int undo_last_operation(void);
int redo_last_operation(void);
void display_undo_history(void);
void clear_undo_history(void);

// CSV Import/Export Functions
void import_transactions_from_csv(void);
void export_transactions_to_csv(void);
int parse_csv_line(const char* line, Transaction* transaction);
void validate_csv_format(const char* filename);
void display_import_preview(Transaction* transactions, int count);
void escape_csv_field(const char* input, char* output, int output_size);

// Database-specific transaction functions (these need to be implemented)
ErrorCode delete_transaction_by_id(int transaction_id);
ErrorCode update_transaction(const Transaction* transaction);
ErrorCode save_category(const Category* category);
ErrorCode delete_category_by_name(const char* category_name, TransactionType type);

// Transaction management functions
void add_transaction(void);
void view_transactions(void);
void edit_transaction(void);
void delete_transaction(void);
Transaction* load_transactions(int* count);
void save_transaction(Transaction* transaction);
void save_all_transactions(Transaction* transactions, int count);
int validate_transaction(Transaction* transaction);

// Category management functions
void manage_categories(void);
void add_category(void);
void view_categories(void);
void delete_category(void);
Category* load_categories(int* count);
void save_categories(Category* categories, int count);
void initialize_default_categories(void);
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

#endif // FINANCE_TRACKER_H
