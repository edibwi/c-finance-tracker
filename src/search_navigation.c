#include "../include/finance_tracker.h"

void search_transactions_menu(void) {
    int choice;
    do {
        printf("\n=== SEARCH & FILTER TRANSACTIONS ===\n");
        printf("1. Quick Filters\n");
        printf("2. Advanced Search\n");
        printf("3. Search by Description\n");
        printf("4. Search by Amount Range\n");
        printf("5. Search by Date Range\n");
        printf("6. Search by Category\n");
        printf("0. Back to Main Menu\n");
        printf("=====================================\n");
        
        choice = get_user_input_int("Enter your choice: ", 0, 6);
        
        switch (choice) {
            case 1: {
                printf("\n=== QUICK FILTERS ===\n");
                printf("1. Today's transactions\n");
                printf("2. This week\n");
                printf("3. This month\n");
                printf("4. Last month\n");
                printf("5. This year\n");
                printf("6. Income only\n");
                printf("7. Expenses only\n");
                int filter_choice = get_user_input_int("Choose filter: ", 1, 7);
                apply_quick_filter((FilterOption)filter_choice);
                break;
            }
            case 2:
                advanced_search_transactions();
                break;
            case 3: {
                char search_term[MAX_DESCRIPTION_LENGTH];
                get_user_input_string("Enter description to search: ", search_term, sizeof(search_term));
                
                SearchCriteria criteria = {0};
                SAFE_STRNCPY(criteria.description_search, search_term, sizeof(criteria.description_search));
                criteria.use_description = 1;
                
                int result_count;
                Transaction* results = search_transactions(&criteria, &result_count);
                if (results) {
                    display_search_results(results, result_count, "Description Search");
                    SAFE_FREE(results);
                }
                break;
            }
            case 4: {
                double min_amount = get_user_input_double("Enter minimum amount: $", 0.0, 999999.99);
                double max_amount = get_user_input_double("Enter maximum amount: $", min_amount, 999999.99);
                
                SearchCriteria criteria = {0};
                criteria.min_amount = min_amount;
                criteria.max_amount = max_amount;
                criteria.use_amount_range = 1;
                
                int result_count;
                Transaction* results = search_transactions(&criteria, &result_count);
                if (results) {
                    display_search_results(results, result_count, "Amount Range Search");
                    SAFE_FREE(results);
                }
                break;
            }
            case 5: {
                Date start_date = get_user_input_date("Enter start date");
                Date end_date = get_user_input_date("Enter end date");
                
                SearchCriteria criteria = {0};
                criteria.start_date = start_date;
                criteria.end_date = end_date;
                criteria.use_date_range = 1;
                
                int result_count;
                Transaction* results = search_transactions(&criteria, &result_count);
                if (results) {
                    display_search_results(results, result_count, "Date Range Search");
                    SAFE_FREE(results);
                }
                break;
            }
            case 6: {
                char category[MAX_CATEGORY_NAME];
                get_user_input_string("Enter category to search: ", category, sizeof(category));
                
                SearchCriteria criteria = {0};
                SAFE_STRNCPY(criteria.category_search, category, sizeof(criteria.category_search));
                criteria.use_category = 1;
                
                int result_count;
                Transaction* results = search_transactions(&criteria, &result_count);
                if (results) {
                    display_search_results(results, result_count, "Category Search");
                    SAFE_FREE(results);
                }
                break;
            }
            case 0:
                break;
        }
        
        if (choice != 0) {
            pause_for_user();
        }
    } while (choice != 0);
}

void advanced_search_transactions(void) {
    printf("\n=== ADVANCED SEARCH ===\n");
    
    SearchCriteria criteria = {0};
    build_search_criteria(&criteria);
    
    int result_count;
    Transaction* results = search_transactions(&criteria, &result_count);
    
    if (results && result_count > 0) {
        display_search_results(results, result_count, "Advanced Search");
        
        // Offer sorting options
        printf("\nSort results by:\n");
        printf("1. Date (newest first)\n");
        printf("2. Date (oldest first)\n");
        printf("3. Amount (highest first)\n");
        printf("4. Amount (lowest first)\n");
        printf("5. Category\n");
        printf("6. Keep current order\n");
        
        int sort_choice = get_user_input_int("Choose sorting: ", 1, 6);
        if (sort_choice != 6) {
            sort_transactions(results, result_count, (SortOption)(sort_choice - 1));
            printf("\nSorted results:\n");
            display_search_results(results, result_count, "Advanced Search (Sorted)");
        }
        
        SAFE_FREE(results);
    } else {
        printf("No transactions found matching the criteria.\n");
    }
}

Transaction* search_transactions(const SearchCriteria* criteria, int* result_count) {
    if (criteria == NULL || result_count == NULL) {
        *result_count = 0;
        return NULL;
    }
    
    *result_count = 0;
    
    // Load all transactions first
    int total_count;
    Transaction* all_transactions = NULL;
    ErrorCode result = load_transactions(&all_transactions, &total_count);
    
    if (result != SUCCESS || all_transactions == NULL) {
        return NULL;
    }
    
    // Allocate memory for search results
    Transaction* search_results = NULL;
    SAFE_MALLOC(search_results, Transaction, MAX_SEARCH_RESULTS);
    
    int matches = 0;
    
    for (int i = 0; i < total_count && matches < MAX_SEARCH_RESULTS; i++) {
        Transaction* trans = &all_transactions[i];
        int match = 1;
        
        // Check description filter
        if (criteria->use_description && match) {
            if (strstr(trans->description, criteria->description_search) == NULL) {
                match = 0;
            }
        }
        
        // Check category filter
        if (criteria->use_category && match) {
            if (strstr(trans->category, criteria->category_search) == NULL) {
                match = 0;
            }
        }
        
        // Check amount range filter
        if (criteria->use_amount_range && match) {
            if (trans->amount < criteria->min_amount || trans->amount > criteria->max_amount) {
                match = 0;
            }
        }
        
        // Check date range filter
        if (criteria->use_date_range && match) {
            if (compare_dates(trans->date, criteria->start_date) < 0 ||
                compare_dates(trans->date, criteria->end_date) > 0) {
                match = 0;
            }
        }
        
        // Check transaction type filter
        if (criteria->use_type && match) {
            if (trans->type != criteria->type) {
                match = 0;
            }
        }
        
        if (match) {
            search_results[matches] = *trans;
            matches++;
        }
    }
    
    *result_count = matches;
    SAFE_FREE(all_transactions);
    
    if (matches == 0) {
        SAFE_FREE(search_results);
        return NULL;
    }
    
    return search_results;
}

void build_search_criteria(SearchCriteria* criteria) {
    if (criteria == NULL) return;
    
    memset(criteria, 0, sizeof(SearchCriteria));
    
    printf("Build search criteria (press Enter to skip any field):\n\n");
    
    // Description search
    printf("Description contains: ");
    char temp_input[MAX_STRING_LENGTH];
    if (fgets(temp_input, sizeof(temp_input), stdin)) {
        trim_whitespace(temp_input);
        if (strlen(temp_input) > 0) {
            SAFE_STRNCPY(criteria->description_search, temp_input, sizeof(criteria->description_search));
            criteria->use_description = 1;
        }
    }
    
    // Category search
    printf("Category contains: ");
    if (fgets(temp_input, sizeof(temp_input), stdin)) {
        trim_whitespace(temp_input);
        if (strlen(temp_input) > 0) {
            SAFE_STRNCPY(criteria->category_search, temp_input, sizeof(criteria->category_search));
            criteria->use_category = 1;
        }
    }
    
    // Amount range
    printf("Filter by amount range? (y/n): ");
    if (fgets(temp_input, sizeof(temp_input), stdin)) {
        trim_whitespace(temp_input);
        if (temp_input[0] == 'y' || temp_input[0] == 'Y') {
            criteria->min_amount = get_user_input_double("Minimum amount: $", 0.0, 999999.99);
            criteria->max_amount = get_user_input_double("Maximum amount: $", criteria->min_amount, 999999.99);
            criteria->use_amount_range = 1;
        }
    }
    
    // Date range
    printf("Filter by date range? (y/n): ");
    if (fgets(temp_input, sizeof(temp_input), stdin)) {
        trim_whitespace(temp_input);
        if (temp_input[0] == 'y' || temp_input[0] == 'Y') {
            criteria->start_date = get_user_input_date("Start date");
            criteria->end_date = get_user_input_date("End date");
            criteria->use_date_range = 1;
        }
    }
    
    // Transaction type
    printf("Filter by transaction type? (1=Income, 2=Expense, Enter=All): ");
    if (fgets(temp_input, sizeof(temp_input), stdin)) {
        trim_whitespace(temp_input);
        if (strlen(temp_input) > 0) {
            int type_choice = atoi(temp_input);
            if (type_choice == 1 || type_choice == 2) {
                criteria->type = (type_choice == 1) ? INCOME : EXPENSE;
                criteria->use_type = 1;
            }
        }
    }
}

void apply_quick_filter(FilterOption filter) {
    SearchCriteria criteria = {0};
    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    
    switch (filter) {
        case FILTER_TODAY: {
            Date today = {tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday};
            criteria.start_date = today;
            criteria.end_date = today;
            criteria.use_date_range = 1;
            break;
        }
        case FILTER_THIS_WEEK: {
            // Calculate start of week (assuming week starts on Monday)
            int days_from_monday = (tm_now->tm_wday == 0) ? 6 : tm_now->tm_wday - 1;
            time_t week_start = now - (days_from_monday * 24 * 60 * 60);
            struct tm* tm_week_start = localtime(&week_start);
            
            criteria.start_date.year = tm_week_start->tm_year + 1900;
            criteria.start_date.month = tm_week_start->tm_mon + 1;
            criteria.start_date.day = tm_week_start->tm_mday;
            
            criteria.end_date.year = tm_now->tm_year + 1900;
            criteria.end_date.month = tm_now->tm_mon + 1;
            criteria.end_date.day = tm_now->tm_mday;
            
            criteria.use_date_range = 1;
            break;
        }
        case FILTER_THIS_MONTH: {
            criteria.start_date.year = tm_now->tm_year + 1900;
            criteria.start_date.month = tm_now->tm_mon + 1;
            criteria.start_date.day = 1;
            
            criteria.end_date.year = tm_now->tm_year + 1900;
            criteria.end_date.month = tm_now->tm_mon + 1;
            criteria.end_date.day = tm_now->tm_mday;
            
            criteria.use_date_range = 1;
            break;
        }
        case FILTER_LAST_MONTH: {
            int last_month = tm_now->tm_mon;
            int year = tm_now->tm_year + 1900;
            if (last_month == 0) {
                last_month = 12;
                year--;
            }
            
            criteria.start_date.year = year;
            criteria.start_date.month = last_month;
            criteria.start_date.day = 1;
            
            // Last day of last month
            int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
            if (last_month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
                days_in_month[1] = 29;
            }
            
            criteria.end_date.year = year;
            criteria.end_date.month = last_month;
            criteria.end_date.day = days_in_month[last_month - 1];
            
            criteria.use_date_range = 1;
            break;
        }
        case FILTER_THIS_YEAR: {
            criteria.start_date.year = tm_now->tm_year + 1900;
            criteria.start_date.month = 1;
            criteria.start_date.day = 1;
            
            criteria.end_date.year = tm_now->tm_year + 1900;
            criteria.end_date.month = tm_now->tm_mon + 1;
            criteria.end_date.day = tm_now->tm_mday;
            
            criteria.use_date_range = 1;
            break;
        }
        case FILTER_INCOME_ONLY:
            criteria.type = INCOME;
            criteria.use_type = 1;
            break;
        case FILTER_EXPENSE_ONLY:
            criteria.type = EXPENSE;
            criteria.use_type = 1;
            break;
        default:
            printf("Invalid filter option.\n");
            return;
    }
    
    int result_count;
    Transaction* results = search_transactions(&criteria, &result_count);
    
    const char* filter_names[] = {
        "All", "Today", "This Week", "This Month", "Last Month", "This Year",
        "Income Only", "Expense Only"
    };
    
    if (results && result_count > 0) {
        display_search_results(results, result_count, filter_names[filter]);
        SAFE_FREE(results);
    } else {
        printf("No transactions found for %s.\n", filter_names[filter]);
    }
}

void display_search_results(Transaction* transactions, int count, const char* search_info) {
    if (transactions == NULL || count == 0) {
        printf("No results to display.\n");
        return;
    }
    
    printf("\n=== %s Results (%d found) ===\n", search_info, count);
    
    if (count > ITEMS_PER_PAGE) {
        Pagination pagination = {0};
        pagination.current_page = 0;
        pagination.items_per_page = ITEMS_PER_PAGE;
        pagination.total_items = count;
        pagination.total_pages = (count + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;
        
        display_transactions_paginated(transactions, count, &pagination);
        navigate_transaction_pages(transactions, count);
    } else {
        // Display all results
        printf("%-5s %-12s %-8s %-10s %-15s %s\n", 
               "ID", "Date", "Type", "Amount", "Category", "Description");
        printf("------------------------------------------------------------------------\n");
        
        double total_income = 0.0, total_expenses = 0.0;
        
        for (int i = 0; i < count; i++) {
            char date_str[DATE_FORMAT_LENGTH];
            date_to_string(transactions[i].date, date_str);
            
            printf("%-5d %-12s %-8s $%-9.2f %-15s %s\n",
                   transactions[i].id,
                   date_str,
                   (transactions[i].type == INCOME) ? "Income" : "Expense",
                   transactions[i].amount,
                   transactions[i].category,
                   transactions[i].description);
            
            if (transactions[i].type == INCOME) {
                total_income += transactions[i].amount;
            } else {
                total_expenses += transactions[i].amount;
            }
        }
        
        printf("------------------------------------------------------------------------\n");
        printf("Total Income: $%.2f | Total Expenses: $%.2f | Net: $%.2f\n", 
               total_income, total_expenses, total_income - total_expenses);
    }
}

void sort_transactions(Transaction* transactions, int count, SortOption sort_by) {
    if (transactions == NULL || count <= 1) {
        return;
    }
    
    // Simple bubble sort (can be optimized with quicksort for larger datasets)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int should_swap = 0;
            
            switch (sort_by) {
                case SORT_BY_DATE_DESC:
                    should_swap = compare_dates(transactions[j].date, transactions[j + 1].date) < 0;
                    break;
                case SORT_BY_DATE_ASC:
                    should_swap = compare_dates(transactions[j].date, transactions[j + 1].date) > 0;
                    break;
                case SORT_BY_AMOUNT_DESC:
                    should_swap = transactions[j].amount < transactions[j + 1].amount;
                    break;
                case SORT_BY_AMOUNT_ASC:
                    should_swap = transactions[j].amount > transactions[j + 1].amount;
                    break;
                case SORT_BY_CATEGORY:
                    should_swap = strcmp(transactions[j].category, transactions[j + 1].category) > 0;
                    break;
                case SORT_BY_TYPE:
                    should_swap = transactions[j].type > transactions[j + 1].type;
                    break;
                case SORT_BY_ID_DESC:
                    should_swap = transactions[j].id < transactions[j + 1].id;
                    break;
                case SORT_BY_ID_ASC:
                    should_swap = transactions[j].id > transactions[j + 1].id;
                    break;
            }
            
            if (should_swap) {
                Transaction temp = transactions[j];
                transactions[j] = transactions[j + 1];
                transactions[j + 1] = temp;
            }
        }
    }
}

void display_transactions_paginated(Transaction* transactions, int count, Pagination* pagination) {
    if (transactions == NULL || pagination == NULL) {
        return;
    }
    
    int start_index = pagination->current_page * pagination->items_per_page;
    int end_index = start_index + pagination->items_per_page;
    if (end_index > count) end_index = count;
    
    printf("\nPage %d of %d (showing %d-%d of %d transactions)\n",
           pagination->current_page + 1, pagination->total_pages,
           start_index + 1, end_index, count);
    
    printf("%-5s %-12s %-8s %-10s %-15s %s\n", 
           "ID", "Date", "Type", "Amount", "Category", "Description");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = start_index; i < end_index; i++) {
        char date_str[DATE_FORMAT_LENGTH];
        date_to_string(transactions[i].date, date_str);
        
        printf("%-5d %-12s %-8s $%-9.2f %-15s %.30s\n",
               transactions[i].id,
               date_str,
               (transactions[i].type == INCOME) ? "Income" : "Expense",
               transactions[i].amount,
               transactions[i].category,
               transactions[i].description);
    }
    printf("------------------------------------------------------------------------\n");
}

void navigate_transaction_pages(Transaction* transactions, int count) {
    Pagination pagination = {0};
    pagination.current_page = 0;
    pagination.items_per_page = ITEMS_PER_PAGE;
    pagination.total_items = count;
    pagination.total_pages = (count + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;
    
    int choice;
    do {
        display_transactions_paginated(transactions, count, &pagination);
        
        printf("\nNavigation: [N]ext | [P]revious | [F]irst | [L]ast | [G]oto Page | [Q]uit\n");
        printf("Enter choice: ");
        
        char input[10];
        if (fgets(input, sizeof(input), stdin)) {
            trim_whitespace(input);
            if (strlen(input) > 0) {
                char command = tolower(input[0]);
                
                switch (command) {
                    case 'n':
                        if (pagination.current_page < pagination.total_pages - 1) {
                            pagination.current_page++;
                        } else {
                            printf("Already at last page.\n");
                            pause_for_user();
                        }
                        break;
                    case 'p':
                        if (pagination.current_page > 0) {
                            pagination.current_page--;
                        } else {
                            printf("Already at first page.\n");
                            pause_for_user();
                        }
                        break;
                    case 'f':
                        pagination.current_page = 0;
                        break;
                    case 'l':
                        pagination.current_page = pagination.total_pages - 1;
                        break;
                    case 'g':
                        choice = get_user_input_int("Enter page number: ", 1, pagination.total_pages);
                        pagination.current_page = choice - 1;
                        break;
                    case 'q':
                        return;
                    default:
                        printf("Invalid command.\n");
                        pause_for_user();
                        break;
                }
            }
        }
    } while (1);
}

SortOption get_sort_preference(void) {
    printf("\nSort transactions by:\n");
    printf("1. Date (newest first)\n");
    printf("2. Date (oldest first)\n");
    printf("3. Amount (highest first)\n");
    printf("4. Amount (lowest first)\n");
    printf("5. Category (A-Z)\n");
    printf("6. Type (Income/Expense)\n");
    printf("7. ID (newest first)\n");
    printf("8. ID (oldest first)\n");
    
    int choice = get_user_input_int("Choose sorting option: ", 1, 8);
    return (SortOption)(choice - 1);
}
