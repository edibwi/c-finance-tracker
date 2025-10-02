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
