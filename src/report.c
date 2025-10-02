#include "../include/finance_tracker.h"

void generate_reports_menu(void) {
    int choice;
    do {
        printf("\n=== REPORTS MENU ===\n");
        printf("1. Monthly Summary\n");
        printf("2. Category Breakdown\n");
        printf("3. Savings Rate Report\n");
        printf("4. Compare Periods\n");
        printf("0. Back to Main Menu\n");
        printf("=====================\n");
        
        choice = get_user_input_int("Enter your choice: ", 0, 4);
        
        switch (choice) {
            case 1:
                monthly_summary_report();
                break;
            case 2:
                category_breakdown_report();
                break;
            case 3:
                savings_rate_report();
                break;
            case 4:
                compare_periods_report();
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

void monthly_summary_report(void) {
    printf("\n=== MONTHLY SUMMARY REPORT ===\n");
    
    int year = get_user_input_int("Enter year: ", 1900, 2100);
    int month = get_user_input_int("Enter month (1-12): ", 1, 12);
    
    MonthlySummary summary = calculate_monthly_summary(year, month);
    
    const char* month_names[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    
    printf("\n--- %s %d Financial Summary ---\n", month_names[month], year);
    printf("Total Income:      $%10.2f\n", summary.total_income);
    printf("Total Expenses:    $%10.2f\n", summary.total_expenses);
    printf("Net Savings:       $%10.2f\n", summary.savings);
    printf("Savings Rate:      %9.1f%%\n", summary.savings_rate);
    
    if (summary.savings_rate >= 20.0) {
        printf("\n✓ Excellent savings rate! You're on track for financial success.\n");
    } else if (summary.savings_rate >= 10.0) {
        printf("\n○ Good savings rate. Consider increasing savings if possible.\n");
    } else if (summary.savings_rate >= 0.0) {
        printf("\n△ Low savings rate. Review expenses to increase savings.\n");
    } else {
        printf("\n✗ Spending exceeds income. Urgent budget review needed.\n");
    }
}

void category_breakdown_report(void) {
    printf("\n=== CATEGORY BREAKDOWN REPORT ===\n");
    
    int year = get_user_input_int("Enter year: ", 1900, 2100);
    int month = get_user_input_int("Enter month (1-12): ", 1, 12);
    
    int transaction_count = 0;
    Transaction* transactions = NULL;
    ErrorCode result = load_transactions(&transactions, &transaction_count);
    
    if (result != SUCCESS) {
        print_error(result, "load_transactions");
        SAFE_FREE(transactions);
        return;
    }
    
    if (transaction_count == 0) {
        printf("No transactions found.\n");
        SAFE_FREE(transactions);
        return;
    }
    
    // Arrays to store category totals
    char income_categories[MAX_CATEGORIES][MAX_CATEGORY_NAME];
    double income_amounts[MAX_CATEGORIES];
    int income_count = 0;
    
    char expense_categories[MAX_CATEGORIES][MAX_CATEGORY_NAME];
    double expense_amounts[MAX_CATEGORIES];
    int expense_count = 0;
    
    double total_income = 0.0, total_expenses = 0.0;
    
    // Process transactions for the specified month/year
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].date.year == year && transactions[i].date.month == month) {
            if (transactions[i].type == INCOME) {
                // Find or add income category
                int found = -1;
                for (int j = 0; j < income_count; j++) {
                    if (strcmp(income_categories[j], transactions[i].category) == 0) {
                        found = j;
                        break;
                    }
                }
                
                if (found >= 0) {
                    income_amounts[found] += transactions[i].amount;
                } else if (income_count < MAX_CATEGORIES) {
                    strcpy(income_categories[income_count], transactions[i].category);
                    income_amounts[income_count] = transactions[i].amount;
                    income_count++;
                }
                total_income += transactions[i].amount;
            } else {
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
                total_expenses += transactions[i].amount;
            }
        }
    }
    
    const char* month_names[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    
    printf("\n--- %s %d Category Breakdown ---\n", month_names[month], year);
    
    // Display income breakdown
    printf("\nINCOME CATEGORIES:\n");
    printf("%-20s %12s %8s\n", "Category", "Amount", "% of Total");
    printf("------------------------------------------\n");
    for (int i = 0; i < income_count; i++) {
        double percentage = (total_income > 0) ? (income_amounts[i] / total_income * 100) : 0;
        printf("%-20s $%10.2f %7.1f%%\n", income_categories[i], income_amounts[i], percentage);
    }
    printf("------------------------------------------\n");
    printf("%-20s $%10.2f %7s\n", "TOTAL INCOME", total_income, "100.0%");
    
    // Display expense breakdown
    printf("\nEXPENSE CATEGORIES:\n");
    printf("%-20s %12s %8s\n", "Category", "Amount", "% of Total");
    printf("------------------------------------------\n");
    for (int i = 0; i < expense_count; i++) {
        double percentage = (total_expenses > 0) ? (expense_amounts[i] / total_expenses * 100) : 0;
        printf("%-20s $%10.2f %7.1f%%\n", expense_categories[i], expense_amounts[i], percentage);
    }
    printf("------------------------------------------\n");
    printf("%-20s $%10.2f %7s\n", "TOTAL EXPENSES", total_expenses, "100.0%");
    
    printf("\nNET SAVINGS: $%.2f\n", total_income - total_expenses);
    
    SAFE_FREE(transactions);
}

void savings_rate_report(void) {
    printf("\n=== SAVINGS RATE REPORT ===\n");
    
    int start_year = get_user_input_int("Enter start year: ", 1900, 2100);
    int start_month = get_user_input_int("Enter start month (1-12): ", 1, 12);
    int end_year = get_user_input_int("Enter end year: ", start_year, 2100);
    int end_month = get_user_input_int("Enter end month (1-12): ", 1, 12);
    
    printf("\n%-12s %12s %12s %12s %10s\n", 
           "Month", "Income", "Expenses", "Savings", "Rate");
    printf("------------------------------------------------------------\n");
    
    double total_income_period = 0.0, total_expenses_period = 0.0;
    int months_count = 0;
    
    int current_year = start_year;
    int current_month = start_month;
    
    while (current_year < end_year || 
           (current_year == end_year && current_month <= end_month)) {
        
        MonthlySummary summary = calculate_monthly_summary(current_year, current_month);
        
        const char* month_names[] = {
            "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
        };
        
        printf("%s %4d   $%10.2f $%10.2f $%10.2f %8.1f%%\n",
               month_names[current_month], current_year,
               summary.total_income, summary.total_expenses,
               summary.savings, summary.savings_rate);
        
        total_income_period += summary.total_income;
        total_expenses_period += summary.total_expenses;
        months_count++;
        
        // Move to next month
        current_month++;
        if (current_month > 12) {
            current_month = 1;
            current_year++;
        }
    }
    
    printf("------------------------------------------------------------\n");
    double total_savings = total_income_period - total_expenses_period;
    double average_savings_rate = (total_income_period > 0) ? 
                                 (total_savings / total_income_period * 100) : 0;
    
    printf("%-12s $%10.2f $%10.2f $%10.2f %8.1f%%\n",
           "PERIOD TOTAL", total_income_period, total_expenses_period,
           total_savings, average_savings_rate);
    
    printf("\nAverage monthly income:  $%.2f\n", total_income_period / months_count);
    printf("Average monthly expenses: $%.2f\n", total_expenses_period / months_count);
    printf("Average monthly savings:  $%.2f\n", total_savings / months_count);
}

void compare_periods_report(void) {
    printf("\n=== COMPARE PERIODS REPORT ===\n");
    
    printf("Period 1:\n");
    int year1 = get_user_input_int("Enter year: ", 1900, 2100);
    int month1 = get_user_input_int("Enter month (1-12): ", 1, 12);
    
    printf("\nPeriod 2:\n");
    int year2 = get_user_input_int("Enter year: ", 1900, 2100);
    int month2 = get_user_input_int("Enter month (1-12): ", 1, 12);
    
    MonthlySummary summary1 = calculate_monthly_summary(year1, month1);
    MonthlySummary summary2 = calculate_monthly_summary(year2, month2);
    
    const char* month_names[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    
    printf("\n%-20s %15s %15s %15s\n", "", "Period 1", "Period 2", "Change");
    printf("%-20s %15s %15s %15s\n", "", 
           "----------", "----------", "----------");
    printf("%-20s (%s %d)", "Month", month_names[month1], year1);
    printf(" (%s %d)", month_names[month2], year2);
    printf("\n");
    printf("--------------------------------------------------------------------\n");
    
    printf("%-20s $%13.2f $%13.2f $%13.2f\n", 
           "Income", summary1.total_income, summary2.total_income,
           summary2.total_income - summary1.total_income);
    
    printf("%-20s $%13.2f $%13.2f $%13.2f\n", 
           "Expenses", summary1.total_expenses, summary2.total_expenses,
           summary2.total_expenses - summary1.total_expenses);
    
    printf("%-20s $%13.2f $%13.2f $%13.2f\n", 
           "Savings", summary1.savings, summary2.savings,
           summary2.savings - summary1.savings);
    
    printf("%-20s %12.1f%% %12.1f%% %12.1f%%\n", 
           "Savings Rate", summary1.savings_rate, summary2.savings_rate,
           summary2.savings_rate - summary1.savings_rate);
    
    // Analysis
    printf("\nANALYSIS:\n");
    double income_change = summary2.total_income - summary1.total_income;
    double expense_change = summary2.total_expenses - summary1.total_expenses;
    double savings_change = summary2.savings - summary1.savings;
    
    if (income_change > 0) {
        printf("• Income increased by $%.2f\n", income_change);
    } else if (income_change < 0) {
        printf("• Income decreased by $%.2f\n", -income_change);
    } else {
        printf("• Income remained the same\n");
    }
    
    if (expense_change > 0) {
        printf("• Expenses increased by $%.2f\n", expense_change);
    } else if (expense_change < 0) {
        printf("• Expenses decreased by $%.2f\n", -expense_change);
    } else {
        printf("• Expenses remained the same\n");
    }
    
    if (savings_change > 0) {
        printf("• Savings improved by $%.2f\n", savings_change);
    } else if (savings_change < 0) {
        printf("• Savings decreased by $%.2f\n", -savings_change);
    } else {
        printf("• Savings remained the same\n");
    }
}

MonthlySummary calculate_monthly_summary(int year, int month) {
    MonthlySummary summary = {year, month, 0.0, 0.0, 0.0, 0.0};
    
    int transaction_count = 0;
    Transaction* transactions = NULL;
    ErrorCode result = load_transactions(&transactions, &transaction_count);
    
    if (result != SUCCESS) {
        print_error(result, "calculate_monthly_summary");
        SAFE_FREE(transactions);
        return summary; // Return empty summary on error
    }
    
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].date.year == year && transactions[i].date.month == month) {
            if (transactions[i].type == INCOME) {
                summary.total_income += transactions[i].amount;
            } else {
                summary.total_expenses += transactions[i].amount;
            }
        }
    }
    
    summary.savings = summary.total_income - summary.total_expenses;
    summary.savings_rate = (summary.total_income > 0) ? 
                          (summary.savings / summary.total_income * 100) : 0;
    
    SAFE_FREE(transactions);
    return summary;
}
