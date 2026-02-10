#include "winkey.h"
#include <stdio.h>

FILE *logFile = NULL;

int create_log_file(void) {
    fopen_s(&logFile, LOG_FILE, "a");
    if (logFile == NULL) {
        return -1;
    }

    fclose(logFile);
    return 0;
}

void log_file(const char *data) {
    if (logFile == NULL) {
        if (create_log_file() != 0) {
            fprintf(stderr, "Failed to create log file\n");
            return;
        }
    }

    fopen_s(&logFile, LOG_FILE, "a");
    if (logFile == NULL) {
        fprintf(stderr, "Failed to open log file\n");
        return;
    }

    fprintf(logFile, "%s", data);
    fclose(logFile);
}
