#include "../include/finance_tracker.h"

static DatabaseConnection db_connection = {NULL, NULL, 0};

// SQL statements for table creation
static const char* CREATE_TRANSACTIONS_TABLE = 
    "CREATE TABLE IF NOT EXISTS transactions ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
    "date TEXT NOT NULL, "
    "amount REAL NOT NULL, "
    "category TEXT NOT NULL, "
    "type TEXT NOT NULL CHECK (type IN ('income', 'expense')), "
    "description TEXT NOT NULL, "
    "created_at DATETIME DEFAULT CURRENT_TIMESTAMP, "
    "updated_at DATETIME DEFAULT CURRENT_TIMESTAMP"
    ");";

static const char* CREATE_CATEGORIES_TABLE = 
    "CREATE TABLE IF NOT EXISTS categories ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
    "name TEXT NOT NULL UNIQUE, "
    "type TEXT NOT NULL CHECK (type IN ('income', 'expense')), "
    "is_default INTEGER DEFAULT 0, "
    "created_at DATETIME DEFAULT CURRENT_TIMESTAMP, "
    "UNIQUE(name, type)"
    ");";

static const char* CREATE_TRANSACTION_INDEX = 
    "CREATE INDEX IF NOT EXISTS idx_transactions_date ON transactions(date);";

static const char* CREATE_TRANSACTION_CATEGORY_INDEX = 
    "CREATE INDEX IF NOT EXISTS idx_transactions_category ON transactions(category);";

static const char* CREATE_TRANSACTION_TYPE_INDEX = 
    "CREATE INDEX IF NOT EXISTS idx_transactions_type ON transactions(type);";

static const char* CREATE_CATEGORIES_INDEX = 
    "CREATE INDEX IF NOT EXISTS idx_categories_type ON categories(type);";

// Trigger to update the updated_at timestamp
static const char* CREATE_UPDATE_TRIGGER = 
    "CREATE TRIGGER IF NOT EXISTS update_transactions_timestamp "
    "AFTER UPDATE ON transactions "
    "FOR EACH ROW "
    "BEGIN "
    "  UPDATE transactions SET updated_at = CURRENT_TIMESTAMP WHERE id = NEW.id; "
    "END;";

ErrorCode init_database(void) {
    if (db_connection.is_connected) {
        return SUCCESS; // Already connected
    }

    int rc = sqlite3_open(DATABASE_FILE, &db_connection.db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db_connection.db));
        sqlite3_close(db_connection.db);
        db_connection.db = NULL;
        return ERROR_DATABASE;
    }

    // Enable foreign keys
    char* enable_fk_sql = "PRAGMA foreign_keys = ON;";
    rc = sqlite3_exec(db_connection.db, enable_fk_sql, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to enable foreign keys: %s\n", db_connection.error_message);
        sqlite3_free(db_connection.error_message);
        sqlite3_close(db_connection.db);
        return ERROR_DATABASE;
    }

    // Enable WAL mode for better concurrency
    char* wal_mode_sql = "PRAGMA journal_mode=WAL;";
    rc = sqlite3_exec(db_connection.db, wal_mode_sql, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to enable WAL mode: %s\n", db_connection.error_message);
        sqlite3_free(db_connection.error_message);
        // Continue anyway, not critical
    }

    db_connection.is_connected = 1;
    
    // Create tables and indexes
    ErrorCode result = create_tables();
    if (result != SUCCESS) {
        close_database();
        return result;
    }

    return SUCCESS;
}

ErrorCode close_database(void) {
    if (!db_connection.is_connected || db_connection.db == NULL) {
        return SUCCESS;
    }

    if (db_connection.error_message) {
        sqlite3_free(db_connection.error_message);
        db_connection.error_message = NULL;
    }

    int rc = sqlite3_close(db_connection.db);
    if (rc != SQLITE_OK) {
        return ERROR_DATABASE;
    }

    db_connection.db = NULL;
    db_connection.is_connected = 0;
    return SUCCESS;
}

ErrorCode create_tables(void) {
    if (!db_connection.is_connected) {
        return ERROR_DATABASE;
    }

    // Create transactions table
    int rc = sqlite3_exec(db_connection.db, CREATE_TRANSACTIONS_TABLE, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "create transactions table");
    }

    // Create categories table
    rc = sqlite3_exec(db_connection.db, CREATE_CATEGORIES_TABLE, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "create categories table");
    }

    // Create indexes
    rc = sqlite3_exec(db_connection.db, CREATE_TRANSACTION_INDEX, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "create transaction date index");
    }

    rc = sqlite3_exec(db_connection.db, CREATE_TRANSACTION_CATEGORY_INDEX, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "create transaction category index");
    }

    rc = sqlite3_exec(db_connection.db, CREATE_TRANSACTION_TYPE_INDEX, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "create transaction type index");
    }

    rc = sqlite3_exec(db_connection.db, CREATE_CATEGORIES_INDEX, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "create categories type index");
    }

    // Create update trigger
    rc = sqlite3_exec(db_connection.db, CREATE_UPDATE_TRIGGER, NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "create update trigger");
    }

    return SUCCESS;
}

DatabaseConnection* get_database_connection(void) {
    return &db_connection;
}

ErrorCode begin_transaction(void) {
    if (!db_connection.is_connected) {
        return ERROR_DATABASE;
    }

    int rc = sqlite3_exec(db_connection.db, "BEGIN TRANSACTION;", NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "begin transaction");
    }

    return SUCCESS;
}

ErrorCode commit_transaction(void) {
    if (!db_connection.is_connected) {
        return ERROR_DATABASE;
    }

    int rc = sqlite3_exec(db_connection.db, "COMMIT;", NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "commit transaction");
    }

    return SUCCESS;
}

ErrorCode rollback_transaction(void) {
    if (!db_connection.is_connected) {
        return ERROR_DATABASE;
    }

    int rc = sqlite3_exec(db_connection.db, "ROLLBACK;", NULL, NULL, &db_connection.error_message);
    if (rc != SQLITE_OK) {
        return handle_database_error(db_connection.db, "rollback transaction");
    }

    return SUCCESS;
}

// Backup database with compression
ErrorCode backup_database(const char* backup_filename) {
    if (!db_connection.is_connected || backup_filename == NULL) {
        return ERROR_NULL_POINTER;
    }

    sqlite3* backup_db;
    int rc = sqlite3_open(backup_filename, &backup_db);
    if (rc != SQLITE_OK) {
        return ERROR_FILE_ACCESS;
    }

    sqlite3_backup* backup = sqlite3_backup_init(backup_db, "main", db_connection.db, "main");
    if (backup == NULL) {
        sqlite3_close(backup_db);
        return ERROR_DATABASE;
    }

    rc = sqlite3_backup_step(backup, -1);
    if (rc != SQLITE_DONE) {
        sqlite3_backup_finish(backup);
        sqlite3_close(backup_db);
        return ERROR_DATABASE;
    }

    rc = sqlite3_backup_finish(backup);
    sqlite3_close(backup_db);

    if (rc != SQLITE_OK) {
        return ERROR_DATABASE;
    }

    return SUCCESS;
}

ErrorCode restore_database(const char* backup_filename) {
    if (!db_connection.is_connected || backup_filename == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (!file_exists(backup_filename)) {
        return ERROR_FILE_ACCESS;
    }

    sqlite3* backup_db;
    int rc = sqlite3_open(backup_filename, &backup_db);
    if (rc != SQLITE_OK) {
        return ERROR_FILE_ACCESS;
    }

    sqlite3_backup* backup = sqlite3_backup_init(db_connection.db, "main", backup_db, "main");
    if (backup == NULL) {
        sqlite3_close(backup_db);
        return ERROR_DATABASE;
    }

    rc = sqlite3_backup_step(backup, -1);
    if (rc != SQLITE_DONE) {
        sqlite3_backup_finish(backup);
        sqlite3_close(backup_db);
        return ERROR_DATABASE;
    }

    rc = sqlite3_backup_finish(backup);
    sqlite3_close(backup_db);

    if (rc != SQLITE_OK) {
        return ERROR_DATABASE;
    }

    return SUCCESS;
}
