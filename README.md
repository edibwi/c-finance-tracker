# Personal Finance Tracker Enhanced

A powerful command-line personal finance tracker built in C with advanced features for managing personal finances, including intelligent input handling, comprehensive search capabilities, and robust data management with SQLite database backend.

## ✨ Enhanced Features

### 🔍 **Advanced Search & Navigation**
- **Smart Search**: Find transactions by description, amount, category, or date range
- **Quick Filters**: Today, this week, this month, last month, income/expenses only
- **Advanced Filtering**: Multi-criteria search with flexible options
- **Pagination**: Navigate through large transaction lists with ease
- **Sorting**: Sort by date, amount, category, type, or ID (ascending/descending)

### 💡 **Intelligent Input Handling**
- **Auto-complete**: Category and description suggestions based on history
- **Input History**: Remember and reuse previous descriptions and amounts
- **Smart Validation**: Enhanced input validation with helpful error messages
- **Bulk Import**: CSV import with format validation and preview

### 🔄 **Undo/Redo System**
- **Operation Tracking**: Full undo/redo support for all operations
- **History Browser**: View complete operation history with timestamps
- **Safe Operations**: Rollback failed operations automatically

### 💾 **Robust Data Management**
- **SQLite Database**: Fast, reliable database with ACID compliance
- **Data Integrity**: Transaction-safe operations with rollback support
- **Backup/Restore**: Multiple backup formats (database + CSV export)
- **Performance**: Indexed searches and optimized queries

### 📊 **Core Features**
- **Transaction Management**: Add, edit, delete with enhanced validation
- **Category System**: Default and custom categories with type validation
- **Comprehensive Reporting**: Monthly summaries, trends, comparisons
- **ASCII Visualization**: Enhanced charts with better formatting
- **Cross-platform**: Works on Windows, Linux, and macOS

## 🚀 Building and Running

### Prerequisites
- GCC compiler with C99 support
- SQLite3 development library

#### Installation on Ubuntu/Debian:
```bash
sudo apt-get install gcc libsqlite3-dev
```

#### Installation on macOS:
```bash
brew install sqlite3
```

### Build Instructions
```bash
# Using Make (recommended)
make

# Or compile manually
gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o finance_tracker -lsqlite3

# Run the application
./finance_tracker
```

## 📁 Project Structure

```
├── src/
│   ├── main.c                  # Enhanced main program with new menu system
│   ├── transaction.c           # SQLite-based transaction management
│   ├── category.c              # Enhanced category management
│   ├── report.c                # Advanced reporting functions
│   ├── visualization.c         # ASCII chart functions
│   ├── file_manager.c          # File I/O operations
│   ├── utils.c                 # Enhanced utility functions with error handling
│   ├── database.c              # SQLite database management (NEW)
│   ├── enhanced_input.c        # Input history, auto-complete, undo/redo (NEW)
│   ├── search_navigation.c     # Advanced search and navigation (NEW)
│   └── csv_import_export.c     # CSV import/export functionality (NEW)
├── include/
│   └── finance_tracker.h       # Comprehensive header with all declarations
├── data/
│   ├── finance_tracker.db      # SQLite database file (replaces CSV files)
│   └── categories.csv          # Legacy category definitions (backup)
├── docs/
│   └── user_manual.md          # Updated user documentation
└── Makefile                    # Enhanced build system with SQLite support
```

## 🎯 Quick Start Guide

### First Time Setup
1. **Build the application**: `make`
2. **Run the tracker**: `./finance_tracker`
3. **Initialize data**: The app will create the database and default categories automatically

### Key Navigation
- **Main Menu**: Choose from 12 enhanced options
- **Search Menu**: Access via option 5 for advanced filtering
- **Browser Mode**: Option 6 for paginated transaction viewing
- **Import/Export**: Option 10 for CSV operations
- **Undo/Redo**: Option 11 for operation management

### Enhanced Workflows

#### Smart Transaction Entry
1. Select "Add Transaction" (option 1)
2. Use auto-complete for categories (type number or text)
3. Get amount suggestions from history
4. Descriptions auto-complete as you type

#### Advanced Search
1. Select "Search & Filter" (option 5)
2. Choose from quick filters or build custom criteria
3. Results display with pagination and sorting options
4. Navigate large result sets efficiently

#### Bulk Data Management
1. **Import**: Use option 10 → Import CSV with validation preview
2. **Export**: Use option 10 → Export with custom date ranges
3. **Backup**: Use option 12 → Database backup with compression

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
