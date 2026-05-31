/**
 ******************************************************************************
 * @file        : terminal.h
 * @author      : embedom
 * @date        : 2026-05-01
 * @brief       : Terminal header file for segger rtt color logs.
 ******************************************************************************
 */

#ifndef CUSTOM_TERMINAL_H
#define CUSTOM_TERMINAL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

// clang-format off
/********************************** CONFIG ***********************************/

#define LOG_LEVEL_NONE   0
#define LOG_LEVEL_ERROR  1
#define LOG_LEVEL_WARN   2
#define LOG_LEVEL_INFO   3
#define LOG_LEVEL_DEBUG  4

#ifndef LOG_LEVEL
#ifdef NDEBUG
#define LOG_LEVEL LOG_LEVEL_NONE
#else
#define LOG_LEVEL LOG_LEVEL_DEBUG
#endif
#endif

/********************************** DEFINES **********************************/

/**
 * @brief Function type used to provide the current system time in milliseconds.
 * @return Current system time in milliseconds.
 */
typedef uint32_t (*terminal_time_ms_fn_t)(void);

/**
 * @brief Terminal log severity level.
 */
typedef enum
{
    LOG_TERMINAL_DEBUG, /**< Debug-level diagnostic message. */
    LOG_TERMINAL_INFO,  /**< Informational message. */
    LOG_TERMINAL_WARN,  /**< Warning message for recoverable or unexpected conditions. */
    LOG_TERMINAL_ERROR  /**< Error message for failed operations or critical conditions. */
} log_terminal_level_t;

/**
 * @brief Initialize the RTT terminal logger.
 * @param GetTimeMs Optional function returning system time in milliseconds.
 * @return void
 */
void terminal_init(terminal_time_ms_fn_t GetTimeMs);

/**
 * @brief Print a formatted log message through SEGGER RTT.
 * @param Color Log severity/color level.
 * @param Tag Short module or subsystem tag printed with the message.
 * @param FormatString printf-style format string.
 * @param ... Arguments used by FormatString.
 * @return void
 */
void terminal_print(log_terminal_level_t Color, const char *Tag, const char *FormatString, ...);

// clang-format on

#if LOG_LEVEL >= LOG_LEVEL_ERROR
#define TERMINAL_LOG_ERROR(Tag, FormatString, ...) \
    terminal_print(LOG_TERMINAL_ERROR, Tag, FormatString, ##__VA_ARGS__)
#else
#define TERMINAL_LOG_ERROR(tag, fmt, ...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARN
#define TERMINAL_LOG_WARN(Tag, FormatString, ...) \
    terminal_print(LOG_TERMINAL_WARN, Tag, FormatString, ##__VA_ARGS__)
#else
#define TERMINAL_LOG_WARN(tag, fmt, ...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
#define TERMINAL_LOG_INFO(Tag, FormatString, ...) \
    terminal_print(LOG_TERMINAL_INFO, Tag, FormatString, ##__VA_ARGS__)
#else
#define TERMINAL_LOG_INFO(tag, fmt, ...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
#define TERMINAL_LOG_DEBUG(Tag, FormatString, ...) \
    terminal_print(LOG_TERMINAL_DEBUG, Tag, FormatString, ##__VA_ARGS__)
#else
#define TERMINAL_LOG_DEBUG(tag, fmt, ...)
#endif

#ifdef __cplusplus
}
#endif

#endif /* CUSTOM_TERMINAL_H */
