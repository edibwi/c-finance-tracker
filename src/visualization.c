#include "../include/finance_tracker.h"

void display_charts_menu(void) {
    int choice;
    do {
        printf("\n=== CHARTS MENU ===\n");
        printf("1. Category Spending Chart\n");
        printf("2. Income vs Expenses Trend\n");
        printf("3. Monthly Savings Chart\n");
        printf("0. Back to Main Menu\n");
        printf("===================\n");
        
        choice = get_user_input_int("Enter your choice: ", 0, 3);
        
        switch (choice) {
            case 1:
                show_category_chart();
                break;
            case 2:
                show_trend_chart();
                break;
            case 3:
                show_budget_comparison();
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

void show_category_chart(void) {
    printf("\n=== CATEGORY SPENDING CHART ===\n");
    
    int year = get_user_input_int("Enter year: ", 1900, 2100);
    int month = get_user_input_int("Enter month (1-12): ", 1, 12);
    
    int transaction_count;
    Transaction* transactions = load_transactions(&transaction_count);
    
    if (transaction_count == 0) {
        printf("No transactions found.\n");
        free(transactions);
        return;
    }
    
    // Arrays to store category totals
    char expense_categories[MAX_CATEGORIES][MAX_CATEGORY_NAME];
    double expense_amounts[MAX_CATEGORIES];
    int expense_count = 0;
    
    // Process expense transactions for the specified month/year
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].date.year == year && 
            transactions[i].date.month == month && 
            transactions[i].type == EXPENSE) {
            
            // Find or add expense category
            int found = -1;
            for (int j = 0; j < expense_count; j++) {
                if (strcmp(expense_categories[j], transactions[i].category) == 0) {
                    found = j;
                    break;
                }
            }
            
            if (found >= 0) {
                expense_amounts[found] += transactions[i].amount;
            } else if (expense_count < MAX_CATEGORIES) {
                strcpy(expense_categories[expense_count], transactions[i].category);
                expense_amounts[expense_count] = transactions[i].amount;
                expense_count++;
            }
        }
    }
    
    if (expense_count == 0) {
        printf("No expense transactions found for the specified period.\n");
        free(transactions);
        return;
    }
    
    // Find maximum amount for scaling
    double max_amount = 0.0;
    for (int i = 0; i < expense_count; i++) {
        if (expense_amounts[i] > max_amount) {
            max_amount = expense_amounts[i];
        }
    }
    
    const char* month_names[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    
    printf("\nExpense Categories - %s %d\n", month_names[month], year);
    
    // Convert to format needed by draw_bar_chart
    const char* labels[MAX_CATEGORIES];
    for (int i = 0; i < expense_count; i++) {
        labels[i] = expense_categories[i];
    }
    
    draw_bar_chart("Monthly Expense Breakdown", labels, expense_amounts, expense_count, max_amount);
    
    free(transactions);
}

void show_trend_chart(void) {
    printf("\n=== INCOME VS EXPENSES TREND ===\n");
    
    int start_year = get_user_input_int("Enter start year: ", 1900, 2100);
    int num_months = get_user_input_int("Enter number of months to display (1-12): ", 1, 12);
    
    double income_values[12];
    double expense_values[12];
    char month_labels[12][10];
    
    int current_year = start_year;
    int current_month = 1;
    
    for (int i = 0; i < num_months; i++) {
        MonthlySummary summary = calculate_monthly_summary(current_year, current_month);
        income_values[i] = summary.total_income;
        expense_values[i] = summary.total_expenses;
        
        const char* month_names[] = {
            "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
        };
        sprintf(month_labels[i], "%s %d", month_names[current_month], current_year);
        
        current_month++;
        if (current_month > 12) {
            current_month = 1;
            current_year++;
        }
    }
    
    // Create labels array
    const char* labels[12];
    for (int i = 0; i < num_months; i++) {
        labels[i] = month_labels[i];
    }
    
    printf("\nIncome Trend:\n");
    draw_line_chart("Monthly Income", income_values, num_months, labels);
    
    printf("\nExpense Trend:\n");
    draw_line_chart("Monthly Expenses", expense_values, num_months, labels);
    
    // Show combined comparison
    printf("\nIncome vs Expenses Comparison:\n");
    printf("%-12s %12s %12s %12s\n", "Month", "Income", "Expenses", "Difference");
    printf("---------------------------------------------------\n");
    
    for (int i = 0; i < num_months; i++) {
        double difference = income_values[i] - expense_values[i];
        printf("%-12s $%10.2f $%10.2f $%10.2f %s\n", 
               labels[i], income_values[i], expense_values[i], difference,
               (difference >= 0) ? "+" : "-");
    }
}

void show_budget_comparison(void) {
    printf("\n=== MONTHLY SAVINGS CHART ===\n");
    
    int start_year = get_user_input_int("Enter start year: ", 1900, 2100);
    int num_months = get_user_input_int("Enter number of months to display (1-12): ", 1, 12);
    
    double savings_values[12];
    char month_labels[12][10];
    
    int current_year = start_year;
    int current_month = 1;
    
    for (int i = 0; i < num_months; i++) {
        MonthlySummary summary = calculate_monthly_summary(current_year, current_month);
        savings_values[i] = summary.savings;
        
        const char* month_names[] = {
            "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
        };
        sprintf(month_labels[i], "%s %d", month_names[current_month], current_year);
        
        current_month++;
        if (current_month > 12) {
            current_month = 1;
            current_year++;
        }
    }
    
    // Create labels array
    const char* labels[12];
    for (int i = 0; i < num_months; i++) {
        labels[i] = month_labels[i];
    }
    
    // Find max absolute value for scaling
    double max_value = 0.0;
    for (int i = 0; i < num_months; i++) {
        double abs_value = (savings_values[i] >= 0) ? savings_values[i] : -savings_values[i];
        if (abs_value > max_value) {
            max_value = abs_value;
        }
    }
    
    printf("\nMonthly Savings Trend:\n");
    draw_bar_chart("Monthly Savings", labels, savings_values, num_months, max_value);
    
    // Calculate statistics
    double total_savings = 0.0;
    int positive_months = 0;
    for (int i = 0; i < num_months; i++) {
        total_savings += savings_values[i];
        if (savings_values[i] > 0) {
            positive_months++;
        }
    }
    
    printf("\nSavings Summary:\n");
    printf("Total Savings: $%.2f\n", total_savings);
    printf("Average Monthly Savings: $%.2f\n", total_savings / num_months);
    printf("Positive Savings Months: %d out of %d\n", positive_months, num_months);
}

void draw_bar_chart(const char* title, const char** labels, double* values, int count, double max_value) {
    if (count == 0 || max_value == 0) {
        printf("No data to display.\n");
        return;
    }
    
    const int max_bar_length = 50;
    const char bar_char = '#';
    const char negative_char = '-';
    
    printf("\n%s\n", title);
    printf("Scale: Each %c represents $%.0f\n", bar_char, max_value / max_bar_length);
    printf("\n");
    
    for (int i = 0; i < count; i++) {
        // Calculate bar length
        int bar_length = (int)((values[i] / max_value) * max_bar_length);
        if (bar_length < 0) bar_length = -bar_length;
        
        // Truncate label if too long
        char truncated_label[16];
        strncpy(truncated_label, labels[i], 15);
        truncated_label[15] = '\0';
        
        printf("%-15s |", truncated_label);
        
        if (values[i] >= 0) {
            // Positive value - draw normal bar
            for (int j = 0; j < bar_length; j++) {
                printf("%c", bar_char);
            }
        } else {
            // Negative value - draw with negative character
            for (int j = 0; j < bar_length; j++) {
                printf("%c", negative_char);
            }
        }
        
        printf(" $%.2f\n", values[i]);
    }
    printf("\n");
}

void draw_line_chart(const char* title, double* values, int count, const char** labels) {
    if (count == 0) {
        printf("No data to display.\n");
        return;
    }
    
    // Find min and max values
    double min_value = values[0];
    double max_value = values[0];
    
    for (int i = 1; i < count; i++) {
        if (values[i] < min_value) min_value = values[i];
        if (values[i] > max_value) max_value = values[i];
    }
    
    // If all values are the same, adjust range slightly
    if (max_value == min_value) {
        max_value += 1.0;
        min_value -= 1.0;
    }
    
    const int chart_height = 10;
    const int chart_width = count * 4;  // 4 characters per data point
    
    printf("\n%s\n", title);
    printf("Max: $%.2f\n", max_value);
    printf("Min: $%.2f\n", min_value);
    printf("\n");
    
    // Draw chart from top to bottom
    for (int row = chart_height; row >= 0; row--) {
        double threshold = min_value + (max_value - min_value) * row / chart_height;
        
        printf("%8.0f |", threshold);
        
        for (int col = 0; col < count; col++) {
            if (values[col] >= threshold) {
                printf(" *  ");
            } else {
                printf("    ");
            }
        }
        printf("\n");
    }
    
    // Draw x-axis
    printf("         +");
    for (int i = 0; i < count * 4; i++) {
        printf("-");
    }
    printf("\n         ");
    
    // Draw labels
    for (int i = 0; i < count; i++) {
        printf(" %-3d", i + 1);
    }
    printf("\n");
    
    // Print label legend
    printf("\nLabels:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s ($%.2f)\n", i + 1, labels[i], values[i]);
    }
}
