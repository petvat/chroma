#include "utils/logger/logger.h"
#include <stdarg.h>
#include <stdio.h>

static LogLevel current_level = LOG_DEBUG;

static const char *level_name(LogLevel lvl) {
    switch (lvl) {
    case LOG_DEBUG:
        return "DEBUG: ";
    case LOG_ERROR:
        return "ERROR: ";
    case LOG_INFO:
        return "INFO: ";
    default:
        return "NO LEVEL: ";
    }
}

void set_log_level(LogLevel lvl) { current_level = lvl; }

void log_msg(LogLevel lvl, const char *fmt, ...) {
    if (current_level > lvl)
        return;

    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}