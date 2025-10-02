# Personal Finance Tracker - User Manual

## Table of Contents
1. [Getting Started](#getting-started)
2. [Adding Transactions](#adding-transactions)
3. [Viewing Transactions](#viewing-transactions)
4. [Managing Categories](#managing-categories)
5. [Generating Reports](#generating-reports)
6. [Viewing Charts](#viewing-charts)
7. [Data Backup](#data-backup)
8. [Tips and Best Practices](#tips-and-best-practices)

## Getting Started

### Building the Application
```bash
# Compile the program
make

# Run the program
./finance_tracker

# Or build and run in one step
make run
```

### First Time Setup
When you first run the program, it will automatically:
- Create the necessary data directories
- Initialize default income and expense categories
- Set up the file structure for storing your financial data

## Adding Transactions

### Income Transactions
1. Select "Add Transaction" from the main menu
2. Enter the date in YYYY-MM-DD format
3. Choose "Income" as the transaction type
4. Enter the amount (without the $ symbol)
5. Select from available income categories:
   - Salary
   - Freelance
   - Investment
   - Gift
   - Bonus
   - Other Income
6. Add a description (e.g., "Monthly salary from ABC Corp")

### Expense Transactions
1. Follow the same steps as income transactions
2. Choose "Expense" as the transaction type
3. Select from available expense categories:
   - Food
   - Housing
   - Transportation
   - Entertainment
   - Healthcare
   - Shopping
   - Utilities
   - Insurance
   - Education
   - Travel
   - Other Expense

### Input Validation
The system validates:
- Date format (YYYY-MM-DD)
- Valid date ranges
- Positive amounts
- Category existence
- Non-empty descriptions

## Viewing Transactions

### View Options
1. **Current Month**: Shows all transactions for the current month
2. **Specific Month**: Choose any month/year to view
3. **All Transactions**: Display all recorded transactions

### Transaction Display
Each transaction shows:
- Unique ID number
- Date
- Transaction type (Income/Expense)
- Amount
- Category
- Description

### Summary Information
At the bottom of transaction lists, you'll see:
- Total number of transactions
- Total income for the period
- Total expenses for the period
- Net income (income - expenses)

## Managing Categories

### Default Categories
The system comes with pre-defined categories that cannot be deleted:

**Income Categories:**
- Salary, Freelance, Investment, Gift, Bonus, Other Income

**Expense Categories:**
- Food, Housing, Transportation, Entertainment, Healthcare, Shopping, Utilities, Insurance, Education, Travel, Other Expense

### Adding Custom Categories
1. Go to "Manage Categories" from the main menu
2. Select "Add Category"
3. Enter a category name (letters, numbers, spaces, hyphens, underscores only)
4. Choose whether it's an income or expense category

### Deleting Categories
1. View current categories to see available options
2. Select "Delete Category"
3. Enter the exact category name
4. Note: Default categories cannot be deleted

## Generating Reports

### Monthly Summary Report
Shows for a specific month:
- Total income
- Total expenses
- Net savings
- Savings rate percentage
- Financial health assessment

### Category Breakdown Report
Displays detailed spending by category:
- Amount spent in each category
- Percentage of total spending
- Separate breakdowns for income and expenses

### Savings Rate Report
Track savings over multiple months:
- Month-by-month breakdown
- Period totals and averages
- Trend analysis

### Compare Periods Report
Compare two different months:
- Side-by-side comparison
- Change calculations
- Analysis of improvements or declines

## Viewing Charts

### Category Spending Chart
ASCII bar chart showing:
- Expense breakdown by category for a specific month
- Visual representation of spending patterns
- Scaled bars based on amounts

### Income vs Expenses Trend
Line charts displaying:
- Monthly income trend
- Monthly expense trend
- Side-by-side comparison table

### Monthly Savings Chart
Visual representation of:
- Savings trends over time
- Positive vs negative months
- Statistical summary

## Data Backup

### Creating Backups
1. Select "Backup/Restore Data" from the main menu
2. Choose "Backup Data"
3. System creates a timestamped backup file
4. On Unix/Linux/macOS: Creates a .tar archive
5. On Windows: Copies to a backup folder

### Restoring Data
1. Select "Backup/Restore Data" from the main menu
2. Choose "Restore Data"
3. **WARNING**: This will overwrite your current data
4. Type "YES" to confirm
5. Enter the backup filename

### Manual Data Management
Your data is stored in:
- `data/transactions/YYYY-MM.csv` - Monthly transaction files
- `data/categories.csv` - Category definitions

These are standard CSV files that can be:
- Opened in spreadsheet applications
- Backed up manually
- Edited with text editors (advanced users)

## Tips and Best Practices

### Data Entry
- **Be Consistent**: Use consistent descriptions for similar transactions
- **Daily Entry**: Record transactions daily for accuracy
- **Categorize Properly**: Choose the most appropriate category for each transaction
- **Include Details**: Add meaningful descriptions to help with future analysis

### Financial Health
- **Aim for 20%+ Savings Rate**: This indicates excellent financial health
- **Track Trends**: Use reports to identify spending patterns
- **Monthly Reviews**: Generate monthly summaries to stay on track
- **Category Analysis**: Use category breakdowns to identify areas for improvement

### Data Management
- **Regular Backups**: Create backups before making major changes
- **Verify Entries**: Review transaction lists periodically for accuracy
- **Use Reports**: Leverage reporting features for financial planning
- **Archive Old Data**: Consider backing up and archiving very old transaction files

### Troubleshooting

#### Common Issues
- **Invalid Date Format**: Always use YYYY-MM-DD format
- **Category Not Found**: Ensure the category exists for the transaction type
- **File Permissions**: Check that the program can write to the data directory
- **Compilation Errors**: Ensure you have a C compiler (gcc) installed

#### Data Recovery
If you accidentally delete data:
1. Check for backup files
2. Look for .csv files in the data/transactions directory
3. Restore from the most recent backup
4. Re-enter critical transactions if necessary

### Advanced Usage

#### Direct File Editing
Advanced users can edit CSV files directly:
- Use a text editor or spreadsheet application
- Maintain the CSV format exactly
- Be careful with the transaction ID numbering
- Backup before making changes

#### Integration with Other Tools
- Export CSV data to Excel or Google Sheets
- Use data for tax preparation software
- Import bank statements (with format conversion)
- Create custom analysis scripts

For additional help or to report issues, refer to the project's README file or documentation.
