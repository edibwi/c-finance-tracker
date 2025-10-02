#include "../include/finance_tracker.h"

void display_charts_menu(void) {
    int choice;
    do {
        printf("\n=== ENHANCED CHARTS MENU ===\n");
        printf("1. Category Spending Chart (Enhanced)\n");
        printf("2. Income vs Expenses Trend\n");
        printf("3. Monthly Savings Chart\n");
        printf("4. Interactive Pie Chart\n");
        printf("5. Stacked Bar Chart\n");
        printf("6. Chart Export Options\n");
        printf("0. Back to Main Menu\n");
        printf("================================\n");
        
        if (is_color_supported()) {
            print_colored_text("✓ Color support detected\n", COLOR_GREEN);
        } else {
            print_colored_text("⚠ No color support detected\n", COLOR_YELLOW);
        }
        
        choice = get_user_input_int("Enter your choice: ", 0, 6);
        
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
            case 4:
                show_interactive_pie_chart();
                break;
            case 5:
                show_stacked_bar_chart();
                break;
            case 6: {
                ChartConfig* sample_config = create_chart_config("Sample Export Chart", CHART_BAR);
                if (sample_config) {
                    add_chart_data_point(sample_config, "Sample A", 100.0, COLOR_RED);
                    add_chart_data_point(sample_config, "Sample B", 200.0, COLOR_GREEN);
                    add_chart_data_point(sample_config, "Sample C", 150.0, COLOR_BLUE);
                    display_export_options(sample_config);
                    free_chart_config(sample_config);
                }
                break;
            }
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
    
    // Create enhanced chart configuration
    char chart_title[100];
    snprintf(chart_title, sizeof(chart_title), "Expense Categories - %s %d", 
             month_names[month], year);
    
    ChartConfig* config = create_chart_config(chart_title, CHART_BAR);
    if (config) {
        // Add data points to enhanced chart
        for (int i = 0; i < expense_count; i++) {
            add_chart_data_point(config, expense_categories[i], expense_amounts[i], COLOR_DEFAULT);
        }
        
        auto_assign_colors(config);
        
        // Display enhanced chart
        draw_enhanced_bar_chart(config);
        display_chart_statistics(config);
        
        // Ask for chart type preference
        printf("\nChart Options:\n");
        printf("1. Bar Chart (current)\n");
        printf("2. Horizontal Bar Chart\n");
        printf("3. Pie Chart\n");
        printf("4. Interactive Mode\n");
        printf("5. Export Chart\n");
        printf("0. Continue\n");
        
        int chart_choice = get_user_input_int("Select option (0 to continue): ", 0, 5);
        
        switch (chart_choice) {
            case 2:
                config->type = CHART_HORIZONTAL_BAR;
                draw_horizontal_bar_chart(config);
                break;
            case 3:
                config->type = CHART_PIE;
                draw_pie_chart(config);
                break;
            case 4:
                enter_interactive_mode(config);
                break;
            case 5:
                display_export_options(config);
                break;
            default:
                break;
        }
        
        free_chart_config(config);
    } else {
        // Fallback to original chart if enhanced config fails
        const char* labels[MAX_CATEGORIES];
        for (int i = 0; i < expense_count; i++) {
            labels[i] = expense_categories[i];
        }
        draw_bar_chart("Monthly Expense Breakdown", labels, expense_amounts, expense_count, max_amount);
    }
    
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

// =============================================================================
// ENHANCED CHART FUNCTIONS WITH COLOR AND INTERACTIVITY
// =============================================================================

// Color and Formatting Functions
void set_terminal_color(ChartColor color) {
    if (!is_color_supported()) return;
    
    switch (color) {
        case COLOR_DEFAULT: printf("\033[0m"); break;
        case COLOR_RED:     printf("\033[31m"); break;
        case COLOR_GREEN:   printf("\033[32m"); break;
        case COLOR_YELLOW:  printf("\033[33m"); break;
        case COLOR_BLUE:    printf("\033[34m"); break;
        case COLOR_MAGENTA: printf("\033[35m"); break;
        case COLOR_CYAN:    printf("\033[36m"); break;
        case COLOR_WHITE:   printf("\033[37m"); break;
        case COLOR_BRIGHT_RED:     printf("\033[91m"); break;
        case COLOR_BRIGHT_GREEN:   printf("\033[92m"); break;
        case COLOR_BRIGHT_YELLOW:  printf("\033[93m"); break;
        case COLOR_BRIGHT_BLUE:    printf("\033[94m"); break;
        case COLOR_BRIGHT_MAGENTA: printf("\033[95m"); break;
        case COLOR_BRIGHT_CYAN:    printf("\033[96m"); break;
    }
}

void reset_terminal_color(void) {
    printf("\033[0m");
}

void print_colored_text(const char* text, ChartColor color) {
    set_terminal_color(color);
    printf("%s", text);
    reset_terminal_color();
}

void print_colored_bar(char character, int length, ChartColor color) {
    set_terminal_color(color);
    for (int i = 0; i < length; i++) {
        printf("%c", character);
    }
    reset_terminal_color();
}

int is_color_supported(void) {
    const char* term = getenv("TERM");
    return (term != NULL && (strstr(term, "color") != NULL || 
                            strstr(term, "xterm") != NULL || 
                            strstr(term, "screen") != NULL));
}

// Chart Configuration Functions
ChartConfig* create_chart_config(const char* title, ChartType type) {
    ChartConfig* config = SAFE_MALLOC(sizeof(ChartConfig));
    if (!config) return NULL;
    
    strncpy(config->title, title, sizeof(config->title) - 1);
    config->title[sizeof(config->title) - 1] = '\0';
    
    config->type = type;
    config->data_count = 0;
    config->width = MAX_CHART_WIDTH;
    config->height = MAX_CHART_HEIGHT;
    config->show_legend = 1;
    config->show_values = 1;
    config->use_colors = is_color_supported();
    
    return config;
}

void free_chart_config(ChartConfig* config) {
    if (config) {
        SAFE_FREE(config);
    }
}

void add_chart_data_point(ChartConfig* config, const char* label, double value, ChartColor color) {
    if (!config || config->data_count >= MAX_DATA_POINTS) return;
    
    ChartDataPoint* point = &config->data[config->data_count];
    strncpy(point->label, label, sizeof(point->label) - 1);
    point->label[sizeof(point->label) - 1] = '\0';
    point->value = value;
    point->color = color;
    
    config->data_count++;
}

void auto_assign_colors(ChartConfig* config) {
    ChartColor colors[] = {
        COLOR_RED, COLOR_GREEN, COLOR_YELLOW, COLOR_BLUE, COLOR_MAGENTA,
        COLOR_CYAN, COLOR_BRIGHT_RED, COLOR_BRIGHT_GREEN, COLOR_BRIGHT_YELLOW,
        COLOR_BRIGHT_BLUE, COLOR_BRIGHT_MAGENTA, COLOR_BRIGHT_CYAN
    };
    int color_count = sizeof(colors) / sizeof(colors[0]);
    
    for (int i = 0; i < config->data_count; i++) {
        config->data[i].color = colors[i % color_count];
    }
}

double calculate_chart_scale(double* values, int count) {
    if (count == 0) return 1.0;
    
    double max_val = values[0];
    for (int i = 1; i < count; i++) {
        if (values[i] > max_val) max_val = values[i];
    }
    
    return (max_val == 0.0) ? 1.0 : max_val;
}

void format_chart_value(double value, char* buffer, int show_currency) {
    if (show_currency) {
        if (value >= 1000000) {
            sprintf(buffer, "$%.1fM", value / 1000000);
        } else if (value >= 1000) {
            sprintf(buffer, "$%.1fK", value / 1000);
        } else {
            sprintf(buffer, "$%.0f", value);
        }
    } else {
        if (value >= 1000000) {
            sprintf(buffer, "%.1fM", value / 1000000);
        } else if (value >= 1000) {
            sprintf(buffer, "%.1fK", value / 1000);
        } else {
            sprintf(buffer, "%.0f", value);
        }
    }
}

// Enhanced Chart Drawing Functions
void draw_enhanced_bar_chart(ChartConfig* config) {
    if (!config || config->data_count == 0) {
        printf("No data to display.\n");
        return;
    }
    
    // Calculate max value for scaling
    double max_value = 0.0;
    for (int i = 0; i < config->data_count; i++) {
        if (config->data[i].value > max_value) {
            max_value = config->data[i].value;
        }
    }
    
    if (max_value == 0.0) {
        printf("All values are zero.\n");
        return;
    }
    
    // Display title
    print_colored_text("\n", COLOR_DEFAULT);
    print_colored_text(config->title, COLOR_BRIGHT_CYAN);
    print_colored_text("\n", COLOR_DEFAULT);
    
    char scale_text[64];
    format_chart_value(max_value / 50, scale_text, 1);
    printf("Scale: Each █ represents %s\n\n", scale_text);
    
    // Draw bars
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        
        // Calculate bar length (max 50 characters)
        int bar_length = (int)((point->value / max_value) * 50);
        
        // Print label
        printf("%-15s |", point->label);
        
        // Print colored bar
        if (config->use_colors) {
            print_colored_bar('█', bar_length, point->color);
        } else {
            for (int j = 0; j < bar_length; j++) {
                printf("█");
            }
        }
        
        // Print value
        if (config->show_values) {
            char value_text[32];
            format_chart_value(point->value, value_text, 1);
            printf(" %s", value_text);
        }
        
        printf("\n");
    }
    
    if (config->show_legend) {
        display_chart_legend(config);
    }
}

void draw_pie_chart(ChartConfig* config) {
    if (!config || config->data_count == 0) {
        printf("No data to display.\n");
        return;
    }
    
    // Calculate total
    double total = 0.0;
    for (int i = 0; i < config->data_count; i++) {
        total += config->data[i].value;
    }
    
    if (total == 0.0) {
        printf("All values are zero.\n");
        return;
    }
    
    // Display title
    print_colored_text("\n", COLOR_DEFAULT);
    print_colored_text(config->title, COLOR_BRIGHT_CYAN);
    print_colored_text(" (Pie Chart)\n\n", COLOR_DEFAULT);
    
    // Simple ASCII pie chart representation
    const char* pie_chars[] = {"█", "▓", "▒", "░", "■", "▪", "●", "◆", "▲", "◄"};
    int pie_char_count = sizeof(pie_chars) / sizeof(pie_chars[0]);
    
    printf("Pie Chart Representation:\n");
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        double percentage = (point->value / total) * 100.0;
        int segments = (int)(percentage / 2.5); // Each segment represents 2.5%
        
        printf("%-15s [", point->label);
        
        if (config->use_colors) {
            print_colored_text(pie_chars[i % pie_char_count], point->color);
        } else {
            printf("%s", pie_chars[i % pie_char_count]);
        }
        
        printf("] %5.1f%% ", percentage);
        
        // Draw percentage bar
        for (int j = 0; j < segments; j++) {
            if (config->use_colors) {
                set_terminal_color(point->color);
                printf("█");
                reset_terminal_color();
            } else {
                printf("█");
            }
        }
        
        char value_text[32];
        format_chart_value(point->value, value_text, 1);
        printf(" (%s)\n", value_text);
    }
    
    char total_text[32];
    format_chart_value(total, total_text, 1);
    printf("\nTotal: %s\n", total_text);
    
    if (config->show_legend) {
        display_chart_legend(config);
    }
}

void draw_horizontal_bar_chart(ChartConfig* config) {
    if (!config || config->data_count == 0) {
        printf("No data to display.\n");
        return;
    }
    
    // Calculate max value for scaling
    double max_value = 0.0;
    for (int i = 0; i < config->data_count; i++) {
        if (config->data[i].value > max_value) {
            max_value = config->data[i].value;
        }
    }
    
    if (max_value == 0.0) {
        printf("All values are zero.\n");
        return;
    }
    
    // Display title
    print_colored_text("\n", COLOR_DEFAULT);
    print_colored_text(config->title, COLOR_BRIGHT_CYAN);
    print_colored_text(" (Horizontal Bar Chart)\n\n", COLOR_DEFAULT);
    
    // Draw horizontal bars (similar to enhanced bar chart but with different styling)
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        int bar_length = (int)((point->value / max_value) * 40);
        
        printf("%2d. %-12s ┤", i + 1, point->label);
        
        if (config->use_colors) {
            print_colored_bar('━', bar_length, point->color);
        } else {
            for (int j = 0; j < bar_length; j++) {
                printf("━");
            }
        }
        
        if (config->show_values) {
            char value_text[32];
            format_chart_value(point->value, value_text, 1);
            printf("┤ %s", value_text);
        }
        
        printf("\n");
    }
    
    if (config->show_legend) {
        display_chart_legend(config);
    }
}

void draw_stacked_bar_chart(ChartConfig* config) {
    if (!config || config->data_count == 0) {
        printf("No data to display.\n");
        return;
    }
    
    // Calculate total
    double total = 0.0;
    for (int i = 0; i < config->data_count; i++) {
        total += config->data[i].value;
    }
    
    if (total == 0.0) {
        printf("All values are zero.\n");
        return;
    }
    
    // Display title
    print_colored_text("\n", COLOR_DEFAULT);
    print_colored_text(config->title, COLOR_BRIGHT_CYAN);
    print_colored_text(" (Stacked Bar Chart)\n\n", COLOR_DEFAULT);
    
    const int total_width = 60;
    
    // Draw single stacked bar
    printf("Total Distribution:\n");
    printf("┌");
    for (int i = 0; i < total_width; i++) {
        printf("─");
    }
    printf("┐\n│");
    
    int used_width = 0;
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        int segment_width = (int)((point->value / total) * total_width);
        
        // Ensure we don't exceed total width
        if (used_width + segment_width > total_width) {
            segment_width = total_width - used_width;
        }
        
        if (config->use_colors) {
            print_colored_bar('█', segment_width, point->color);
        } else {
            for (int j = 0; j < segment_width; j++) {
                printf("█");
            }
        }
        
        used_width += segment_width;
    }
    
    // Fill remaining space if any
    for (int i = used_width; i < total_width; i++) {
        printf(" ");
    }
    
    printf("│\n└");
    for (int i = 0; i < total_width; i++) {
        printf("─");
    }
    printf("┘\n");
    
    // Show breakdown
    printf("\nBreakdown:\n");
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        double percentage = (point->value / total) * 100.0;
        
        if (config->use_colors) {
            print_colored_text("■", point->color);
        } else {
            printf("■");
        }
        
        char value_text[32];
        format_chart_value(point->value, value_text, 1);
        printf(" %-15s %5.1f%% (%s)\n", point->label, percentage, value_text);
    }
    
    char total_text[32];
    format_chart_value(total, total_text, 1);
    printf("\nTotal: %s\n", total_text);
}

void draw_trend_line_chart(ChartConfig* config) {
    if (!config || config->data_count == 0) {
        printf("No data to display.\n");
        return;
    }
    
    // Find min and max values
    double min_value = config->data[0].value;
    double max_value = config->data[0].value;
    
    for (int i = 1; i < config->data_count; i++) {
        if (config->data[i].value < min_value) min_value = config->data[i].value;
        if (config->data[i].value > max_value) max_value = config->data[i].value;
    }
    
    // Adjust range if all values are the same
    if (max_value == min_value) {
        max_value += 1.0;
        min_value -= 1.0;
    }
    
    // Display title
    print_colored_text("\n", COLOR_DEFAULT);
    print_colored_text(config->title, COLOR_BRIGHT_CYAN);
    print_colored_text(" (Trend Line Chart)\n\n", COLOR_DEFAULT);
    
    const int chart_height = 15;
    const int chart_width = config->data_count * 3;
    
    char max_text[32], min_text[32];
    format_chart_value(max_value, max_text, 1);
    format_chart_value(min_value, min_text, 1);
    
    printf("Max: %s\n", max_text);
    printf("Min: %s\n", min_text);
    printf("\n");
    
    // Draw chart from top to bottom
    for (int row = chart_height; row >= 0; row--) {
        double threshold = min_value + (max_value - min_value) * row / chart_height;
        
        char threshold_text[16];
        format_chart_value(threshold, threshold_text, 0);
        printf("%8s │", threshold_text);
        
        for (int col = 0; col < config->data_count; col++) {
            ChartDataPoint* point = &config->data[col];
            
            if (point->value >= threshold) {
                if (config->use_colors) {
                    print_colored_text(" ● ", point->color);
                } else {
                    printf(" ● ");
                }
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
    
    // Draw x-axis
    printf("         └");
    for (int i = 0; i < chart_width; i++) {
        printf("─");
    }
    printf("\n          ");
    
    // Draw data point numbers
    for (int i = 0; i < config->data_count; i++) {
        printf("%2d ", i + 1);
    }
    printf("\n");
    
    // Show trend analysis
    if (config->data_count > 1) {
        double trend = (config->data[config->data_count - 1].value - config->data[0].value) / 
                      config->data_count;
        
        printf("\nTrend Analysis:\n");
        if (trend > 0) {
            print_colored_text("↗ Upward trend", COLOR_GREEN);
            char trend_text[32];
            format_chart_value(trend, trend_text, 1);
            printf(" (+%s per period)\n", trend_text);
        } else if (trend < 0) {
            print_colored_text("↘ Downward trend", COLOR_RED);
            char trend_text[32];
            format_chart_value(-trend, trend_text, 1);
            printf(" (-%s per period)\n", trend_text);
        } else {
            print_colored_text("→ Stable trend", COLOR_YELLOW);
            printf(" (no significant change)\n");
        }
    }
    
    if (config->show_legend) {
        display_chart_legend(config);
    }
}

// Interactive Chart Functions
void enter_interactive_mode(ChartConfig* config) {
    if (!config) return;
    
    InteractiveState state;
    state.current_selection = 0;
    state.zoom_level = 1.0;
    state.offset_x = 0;
    state.offset_y = 0;
    state.show_help = 0;
    
    interactive_mode = 1;
    
    // Clear screen
    printf("\033[2J\033[H");
    
    printf("Entering Interactive Chart Mode\n");
    printf("Use arrow keys to navigate, 'h' for help, 'q' to quit\n\n");
    
    handle_chart_navigation(config, &state);
}

void handle_chart_navigation(ChartConfig* config, InteractiveState* state) {
    struct termios old_termios, new_termios;
    
    // Set terminal to raw mode
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
    
    char input;
    while (interactive_mode && read(STDIN_FILENO, &input, 1) == 1) {
        // Clear screen
        printf("\033[2J\033[H");
        
        switch (input) {
            case 'q':
            case 'Q':
                interactive_mode = 0;
                break;
                
            case 'h':
            case 'H':
                state->show_help = !state->show_help;
                break;
                
            case '\033': // Arrow key sequence
                if (read(STDIN_FILENO, &input, 1) == 1 && input == '[') {
                    if (read(STDIN_FILENO, &input, 1) == 1) {
                        switch (input) {
                            case 'A': // Up arrow
                                if (state->current_selection > 0) {
                                    state->current_selection--;
                                }
                                break;
                            case 'B': // Down arrow
                                if (state->current_selection < config->data_count - 1) {
                                    state->current_selection++;
                                }
                                break;
                            case 'C': // Right arrow
                                state->zoom_level *= 1.1;
                                break;
                            case 'D': // Left arrow
                                state->zoom_level /= 1.1;
                                if (state->zoom_level < 0.1) state->zoom_level = 0.1;
                                break;
                        }
                    }
                }
                break;
                
            case '+':
            case '=':
                state->zoom_level *= 1.2;
                break;
                
            case '-':
            case '_':
                state->zoom_level /= 1.2;
                if (state->zoom_level < 0.1) state->zoom_level = 0.1;
                break;
                
            case 's':
            case 'S':
                display_chart_statistics(config);
                printf("\nPress any key to continue...");
                read(STDIN_FILENO, &input, 1);
                break;
        }
        
        // Redraw chart
        switch (config->type) {
            case CHART_BAR:
                draw_enhanced_bar_chart(config);
                break;
            case CHART_PIE:
                draw_pie_chart(config);
                break;
            case CHART_STACKED_BAR:
                draw_stacked_bar_chart(config);
                break;
            case CHART_HORIZONTAL_BAR:
                draw_horizontal_bar_chart(config);
                break;
            case CHART_LINE:
                draw_trend_line_chart(config);
                break;
        }
        
        // Show current selection
        if (state->current_selection < config->data_count) {
            ChartDataPoint* selected = &config->data[state->current_selection];
            print_colored_text("\nSelected: ", COLOR_BRIGHT_YELLOW);
            printf("%s ", selected->label);
            
            char value_text[32];
            format_chart_value(selected->value, value_text, 1);
            print_colored_text(value_text, COLOR_BRIGHT_WHITE);
            printf("\n");
        }
        
        printf("\nZoom: %.1fx | ", state->zoom_level);
        
        if (state->show_help) {
            printf("\nInteractive Controls:\n");
            printf("↑↓    - Select data point\n");
            printf("←→    - Zoom in/out\n");
            printf("+/-   - Fine zoom\n");
            printf("s     - Show statistics\n");
            printf("h     - Toggle this help\n");
            printf("q     - Quit interactive mode\n");
        } else {
            printf("Press 'h' for help, 'q' to quit");
        }
        
        printf("\n");
    }
    
    // Restore terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
}

void display_chart_legend(ChartConfig* config) {
    if (!config || config->data_count == 0) return;
    
    printf("\nLegend:\n");
    printf("────────────────────────────────────────\n");
    
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        
        if (config->use_colors) {
            print_colored_text("■", point->color);
        } else {
            printf("■");
        }
        
        char value_text[32];
        format_chart_value(point->value, value_text, 1);
        printf(" %-15s %s\n", point->label, value_text);
    }
}

void display_chart_statistics(ChartConfig* config) {
    if (!config || config->data_count == 0) return;
    
    // Calculate statistics
    double total = 0.0;
    double min_val = config->data[0].value;
    double max_val = config->data[0].value;
    int min_idx = 0, max_idx = 0;
    
    for (int i = 0; i < config->data_count; i++) {
        total += config->data[i].value;
        
        if (config->data[i].value < min_val) {
            min_val = config->data[i].value;
            min_idx = i;
        }
        
        if (config->data[i].value > max_val) {
            max_val = config->data[i].value;
            max_idx = i;
        }
    }
    
    double average = total / config->data_count;
    
    // Calculate standard deviation
    double variance_sum = 0.0;
    for (int i = 0; i < config->data_count; i++) {
        double diff = config->data[i].value - average;
        variance_sum += diff * diff;
    }
    double std_dev = sqrt(variance_sum / config->data_count);
    
    printf("\nChart Statistics:\n");
    printf("══════════════════════════════════════════\n");
    
    char total_text[32], avg_text[32], min_text[32], max_text[32], std_text[32];
    format_chart_value(total, total_text, 1);
    format_chart_value(average, avg_text, 1);
    format_chart_value(min_val, min_text, 1);
    format_chart_value(max_val, max_text, 1);
    format_chart_value(std_dev, std_text, 1);
    
    printf("Total:           %s\n", total_text);
    printf("Average:         %s\n", avg_text);
    printf("Standard Dev:    %s\n", std_text);
    printf("Minimum:         %s (%s)\n", min_text, config->data[min_idx].label);
    printf("Maximum:         %s (%s)\n", max_text, config->data[max_idx].label);
    printf("Data Points:     %d\n", config->data_count);
    
    if (config->data_count > 1) {
        double range = max_val - min_val;
        char range_text[32];
        format_chart_value(range, range_text, 1);
        printf("Range:           %s\n", range_text);
    }
}

// Chart Export Functions
ErrorCode export_chart_to_file(ChartConfig* config, const char* filename) {
    if (!config || !filename) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE* file = fopen(filename, "w");
    if (!file) {
        return ERROR_FILE_WRITE;
    }
    
    save_chart_as_text(config, file);
    fclose(file);
    
    printf("Chart exported to: %s\n", filename);
    return SUCCESS;
}

void save_chart_as_text(ChartConfig* config, FILE* file) {
    if (!config || !file) return;
    
    // Save chart title and metadata
    fprintf(file, "Finance Tracker Chart Export\n");
    fprintf(file, "=============================\n");
    fprintf(file, "Chart Title: %s\n", config->title);
    fprintf(file, "Chart Type: ");
    
    switch (config->type) {
        case CHART_BAR: fprintf(file, "Bar Chart\n"); break;
        case CHART_PIE: fprintf(file, "Pie Chart\n"); break;
        case CHART_LINE: fprintf(file, "Line Chart\n"); break;
        case CHART_STACKED_BAR: fprintf(file, "Stacked Bar Chart\n"); break;
        case CHART_HORIZONTAL_BAR: fprintf(file, "Horizontal Bar Chart\n"); break;
    }
    
    time_t now = time(NULL);
    fprintf(file, "Export Date: %s", ctime(&now));
    fprintf(file, "Data Points: %d\n\n", config->data_count);
    
    // Save data
    fprintf(file, "Data:\n");
    fprintf(file, "-----\n");
    
    double total = 0.0;
    for (int i = 0; i < config->data_count; i++) {
        total += config->data[i].value;
    }
    
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        double percentage = (total > 0) ? (point->value / total) * 100.0 : 0.0;
        
        fprintf(file, "%-20s $%12.2f (%5.1f%%)\n", 
                point->label, point->value, percentage);
    }
    
    fprintf(file, "\nTotal:               $%12.2f (100.0%%)\n", total);
    
    // Save visual representation
    fprintf(file, "\nVisual Representation:\n");
    fprintf(file, "----------------------\n");
    
    // Create a simple ASCII version without colors
    ChartConfig temp_config = *config;
    temp_config.use_colors = 0; // Disable colors for file output
    
    // Redirect stdout to file temporarily (simplified approach)
    fflush(stdout);
    int stdout_fd = dup(STDOUT_FILENO);
    int file_fd = fileno(file);
    dup2(file_fd, STDOUT_FILENO);
    
    switch (config->type) {
        case CHART_BAR:
            draw_enhanced_bar_chart(&temp_config);
            break;
        case CHART_PIE:
            draw_pie_chart(&temp_config);
            break;
        case CHART_STACKED_BAR:
            draw_stacked_bar_chart(&temp_config);
            break;
        case CHART_HORIZONTAL_BAR:
            draw_horizontal_bar_chart(&temp_config);
            break;
        case CHART_LINE:
            draw_trend_line_chart(&temp_config);
            break;
    }
    
    // Restore stdout
    fflush(stdout);
    dup2(stdout_fd, STDOUT_FILENO);
    close(stdout_fd);
}

void save_chart_as_csv(ChartConfig* config, const char* filename) {
    if (!config || !filename) return;
    
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not create CSV file %s\n", filename);
        return;
    }
    
    // Write CSV header
    fprintf(file, "Label,Value,Percentage\n");
    
    // Calculate total for percentages
    double total = 0.0;
    for (int i = 0; i < config->data_count; i++) {
        total += config->data[i].value;
    }
    
    // Write data rows
    for (int i = 0; i < config->data_count; i++) {
        ChartDataPoint* point = &config->data[i];
        double percentage = (total > 0) ? (point->value / total) * 100.0 : 0.0;
        
        fprintf(file, "\"%s\",%.2f,%.2f\n", 
                point->label, point->value, percentage);
    }
    
    fclose(file);
    printf("Chart data exported to CSV: %s\n", filename);
}

void display_export_options(ChartConfig* config) {
    if (!config) return;
    
    printf("\n=== Chart Export Options ===\n");
    printf("1. Export as Text File\n");
    printf("2. Export as CSV File\n");
    printf("3. Back to Charts Menu\n");
    
    int choice = get_user_input_int("Enter your choice: ", 1, 3);
    
    switch (choice) {
        case 1: {
            char filename[256];
            printf("Enter filename (without extension): ");
            if (fgets(filename, sizeof(filename), stdin)) {
                // Remove newline
                filename[strcspn(filename, "\n")] = '\0';
                
                char full_filename[300];
                snprintf(full_filename, sizeof(full_filename), "%s.txt", filename);
                
                ErrorCode result = export_chart_to_file(config, full_filename);
                if (result != SUCCESS) {
                    printf("Export failed: %s\n", get_error_message(result));
                }
            }
            break;
        }
        case 2: {
            char filename[256];
            printf("Enter filename (without extension): ");
            if (fgets(filename, sizeof(filename), stdin)) {
                // Remove newline
                filename[strcspn(filename, "\n")] = '\0';
                
                char full_filename[300];
                snprintf(full_filename, sizeof(full_filename), "%s.csv", filename);
                
                save_chart_as_csv(config, full_filename);
            }
            break;
        }
        case 3:
            return;
    }
}

// New Chart Menu Functions
void show_interactive_pie_chart(void) {
    printf("\n=== Interactive Pie Chart ===\n");
    
    int year = get_user_input_int("Enter year: ", 1900, 2100);
    int month = get_user_input_int("Enter month (1-12): ", 1, 12);
    
    ChartConfig* config = create_chart_config("Monthly Category Distribution", CHART_PIE);
    if (!config) {
        printf("Error creating chart configuration.\n");
        return;
    }
    
    // Load transaction data and populate chart
    int transaction_count;
    Transaction* transactions = load_transactions(&transaction_count);
    
    if (transaction_count == 0) {
        printf("No transactions found.\n");
        free_chart_config(config);
        free(transactions);
        return;
    }
    
    // Aggregate data by category
    char categories[MAX_CATEGORIES][MAX_CATEGORY_NAME];
    double amounts[MAX_CATEGORIES];
    int category_count = 0;
    
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].date.year == year && 
            transactions[i].date.month == month && 
            transactions[i].type == EXPENSE) {
            
            int found = -1;
            for (int j = 0; j < category_count; j++) {
                if (strcmp(categories[j], transactions[i].category) == 0) {
                    found = j;
                    break;
                }
            }
            
            if (found >= 0) {
                amounts[found] += transactions[i].amount;
            } else if (category_count < MAX_CATEGORIES) {
                strcpy(categories[category_count], transactions[i].category);
                amounts[category_count] = transactions[i].amount;
                category_count++;
            }
        }
    }
    
    // Add data to chart config
    for (int i = 0; i < category_count; i++) {
        add_chart_data_point(config, categories[i], amounts[i], COLOR_DEFAULT);
    }
    
    auto_assign_colors(config);
    
    // Display chart and enter interactive mode
    draw_pie_chart(config);
    
    printf("\nPress 'i' for interactive mode, any other key to continue: ");
    char input = getchar();
    clear_input_buffer();
    
    if (input == 'i' || input == 'I') {
        enter_interactive_mode(config);
    }
    
    free_chart_config(config);
    free(transactions);
}

void show_stacked_bar_chart(void) {
    printf("\n=== Stacked Bar Chart - Income vs Expenses ===\n");
    
    int start_year = get_user_input_int("Enter start year: ", 1900, 2100);
    int num_months = get_user_input_int("Enter number of months (1-12): ", 1, 12);
    
    ChartConfig* config = create_chart_config("Monthly Income vs Expenses", CHART_STACKED_BAR);
    if (!config) {
        printf("Error creating chart configuration.\n");
        return;
    }
    
    // Calculate totals for the period
    double total_income = 0.0;
    double total_expenses = 0.0;
    
    int current_year = start_year;
    int current_month = 1;
    
    for (int i = 0; i < num_months; i++) {
        MonthlySummary summary = calculate_monthly_summary(current_year, current_month);
        total_income += summary.total_income;
        total_expenses += summary.total_expenses;
        
        current_month++;
        if (current_month > 12) {
            current_month = 1;
            current_year++;
        }
    }
    
    // Add data points
    add_chart_data_point(config, "Income", total_income, COLOR_GREEN);
    add_chart_data_point(config, "Expenses", total_expenses, COLOR_RED);
    
    if (total_income > total_expenses) {
        add_chart_data_point(config, "Savings", total_income - total_expenses, COLOR_BLUE);
    }
    
    // Display chart
    draw_stacked_bar_chart(config);
    display_chart_statistics(config);
    
    printf("\nPress 'i' for interactive mode, any other key to continue: ");
    char input = getchar();
    clear_input_buffer();
    
    if (input == 'i' || input == 'I') {
        enter_interactive_mode(config);
    }
    
    free_chart_config(config);
}
