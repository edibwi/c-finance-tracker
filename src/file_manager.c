#include "../include/finance_tracker.h"
#include <sys/stat.h>

char* get_transaction_filename(int year, int month) {
    static char filename[MAX_STRING_LENGTH];
    sprintf(filename, "data/transactions/%04d-%02d.csv", year, month);
    return filename;
}

void ensure_data_directories_exist(void) {
    // Create data directory if it doesn't exist
    #ifdef _WIN32
        _mkdir("data");
        _mkdir("data\\transactions");
    #else
        mkdir("data", 0755);
        mkdir("data/transactions", 0755);
    #endif
}

int file_exists(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

void backup_data(void) {
    printf("=== BACKUP DATA ===\n");
    
    char backup_filename[MAX_STRING_LENGTH];
    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    
    sprintf(backup_filename, "finance_backup_%04d%02d%02d_%02d%02d%02d.tar",
            tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday,
            tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec);
    
    char command[MAX_STRING_LENGTH * 2];
    #ifdef _WIN32
        // For Windows, we'll just copy files to a backup folder
        sprintf(command, "xcopy data backup_%04d%02d%02d /E /I /Y > nul 2>&1",
                tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday);
    #else
        // For Unix-like systems, use tar
        sprintf(command, "tar -cf %s data/ 2>/dev/null", backup_filename);
    #endif
    
    int result = system(command);
    if (result == 0) {
        printf("Data backed up successfully to %s\n", backup_filename);
    } else {
        printf("Backup failed. Please check file permissions.\n");
    }
}

void restore_data(void) {
    printf("=== RESTORE DATA ===\n");
    printf("WARNING: This will overwrite your current data!\n");
    
    char confirm[10];
    get_user_input_string("Type 'YES' to confirm: ", confirm, sizeof(confirm));
    
    if (strcmp(confirm, "YES") != 0) {
        printf("Restore cancelled.\n");
        return;
    }
    
    char backup_filename[MAX_STRING_LENGTH];
    get_user_input_string("Enter backup filename: ", backup_filename, sizeof(backup_filename));
    
    if (!file_exists(backup_filename)) {
        printf("Backup file not found: %s\n", backup_filename);
        return;
    }
    
    char command[MAX_STRING_LENGTH * 2];
    #ifdef _WIN32
        // For Windows
        sprintf(command, "rmdir /S /Q data & mkdir data & mkdir data\\transactions");
        system(command);
        // Note: Windows restore would need more complex implementation
        printf("Please manually extract the backup files to the data directory.\n");
    #else
        // For Unix-like systems
        sprintf(command, "rm -rf data/ && tar -xf %s 2>/dev/null", backup_filename);
    #endif
    
    int result = system(command);
    if (result == 0) {
        printf("Data restored successfully from %s\n", backup_filename);
    } else {
        printf("Restore failed. Please check the backup file.\n");
    }
}
