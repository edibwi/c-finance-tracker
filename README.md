# Personal Finance Tracker

A command-line personal finance tracker built in C that helps users manage their finances by recording transactions, categorizing spending, generating reports, and visualizing financial habits with ASCII charts.

## Features

- **Transaction Management**: Add, edit, and delete income/expense transactions
- **Data Storage**: Organized CSV file structure by month/year
- **Categorization**: Default and custom categories for income and expenses
- **Reporting**: Monthly summaries, savings rate calculation, spending breakdowns
- **ASCII Visualization**: Bar charts and trend lines
- **Cross-platform**: Works on Windows, Linux, and macOS

## Building and Running

```bash
gcc -o finance_tracker src/*.c
./finance_tracker
```

## Project Structure

```
├── src/
│   ├── main.c              # Main program entry point
│   ├── transaction.c       # Transaction management functions
│   ├── category.c          # Category management functions
│   ├── report.c            # Report generation functions
│   ├── visualization.c     # ASCII chart functions
│   ├── file_manager.c      # File I/O operations
│   └── utils.c             # Utility functions
├── include/
│   └── finance_tracker.h   # Header file with all declarations
├── data/
│   ├── transactions/       # Transaction CSV files by month/year
│   └── categories.csv      # Category definitions
└── docs/
    └── user_manual.md      # User documentation
```

## Usage

Run the program and follow the menu prompts to:
1. Add new transactions
2. View and edit existing transactions
3. Generate reports
4. View ASCII charts
5. Manage categories

## Data Format

Transaction data is stored in CSV format:
```
date,amount,category,type,description
2025-10-02,50.00,Food,expense,Grocery shopping
```
