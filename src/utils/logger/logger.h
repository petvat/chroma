#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} LogLevel;

/// @brief 
/// @param lvl 
void set_log_level(LogLevel lvl);

/// @brief Prints a message to the standard output.
/// @param lvl Log level
/// @param fmt String format
/// @param ... Arguments (`%`)
void log_msg(LogLevel lvl, const char *fmt, ...);

#endif