/**
 * @file error_list.h
 * @brief Growable list of compiler diagnostics.
 *
 * Lets a compiler stage record errors and keep going instead of
 * aborting on the first one. Errors are kept in insertion order.
 *
 * Typical use:
 * @code
 * ErrorList errors;
 * ErrorList_init(&errors);
 * ErrorList_add(&errors, 7, 5, "undeclared identifier '%s'", "count");
 * if (ErrorList_has_errors(&errors)) {
 *     ErrorList_print(&errors, "source.c", stderr);
 * }
 * ErrorList_deinit(&errors);
 * @endcode
 *
 * @note Not thread-safe.
 */
#ifndef ERROR_LIST_H
#define ERROR_LIST_H

#include <stddef.h>
#include <stdio.h>

/** @brief One recorded error. */
typedef struct {
    char *msg; /**< Null-terminated message, owned by the list. */
    int line;  /**< Source line, stored as given. */
    int col;   /**< Source column, stored as given. */
} Error;

/**
 * @brief Dynamic array of errors.
 *
 * Initialize with ErrorList_init() before use and release with
 * ErrorList_deinit(). Treat the fields as read-only. Do not copy the
 * struct by value and use both copies, since they would share memory.
 */
typedef struct {
    Error *items;   /**< Array of @ref len errors, NULL while empty. */
    size_t len;     /**< Number of stored errors. */
    size_t cap;     /**< Allocated slots in @ref items. */
    size_t dropped; /**< Errors that could not be stored. */
} ErrorList;

/**
 * @def PRINTF_LIKE(fmt, args)
 * @brief Enables compile-time checking of printf-style arguments.
 *
 * On GCC and Clang (which define '__GNUC__') this expands to the
 * 'format' attribute, so with '-Wall' the compiler warns when the
 * arguments do not match the format string. On other compilers it
 * expands to nothing: the code still builds, without the check.
 *
 * @param fmt  Position (starting at 1) of the format string parameter.
 * @param args Position of the first argument to check, the '...'.
 */
#if defined(__GNUC__)
#define PRINTF_LIKE(fmt, args) __attribute__((format(printf, fmt, args)))
#else
#define PRINTF_LIKE(fmt, args)
#endif

/**
 * @brief Sets up an empty list. Does not allocate.
 *
 * @param[out] list List to initialize. Calling this on a list that
 *                  holds errors leaks them.
 */
void ErrorList_init(ErrorList *list);

/**
 * @brief Frees all messages and the array, leaving an empty list.
 *
 * The list can be reused afterwards. Pointers previously read from
 * it become invalid.
 *
 * @param[in,out] list Initialized list.
 */
void ErrorList_deinit(ErrorList *list);

/**
 * @brief Formats a message and appends it to the list.
 *
 * The formatted text is copied, so the arguments only need to be
 * valid during the call. If formatting or allocation fails, the
 * error is not stored and ErrorList::dropped is incremented.
 *
 * @param[in,out] list Initialized list.
 * @param line Source line of the error.
 * @param col  Source column of the error.
 * @param fmt  printf-style format string. Never pass source text here;
 *             use `"%s"` and pass it as an argument.
 * @param ...  Arguments for @p fmt.
 */
void ErrorList_add(ErrorList *list, int line, int col, const char *fmt, ...)
    PRINTF_LIKE(4, 5);

/**
 * @brief Checks whether any error was reported.
 *
 * @param[in] list Initialized list.
 * @return 1 if at least one error was stored or dropped, 0 otherwise.
 */
int ErrorList_has_errors(const ErrorList *list);

/**
 * @brief Writes every error as `filename:line:col: error: message`.
 *
 * The position is left out when line is 0 or less. Adds a final line
 * with the dropped count if it is not zero.
 *
 * @param[in] list     Initialized list.
 * @param[in] filename Name shown before each error.
 * @param[in] out      Open output stream, for example stderr.
 */
void ErrorList_print(const ErrorList *list, const char *filename, FILE *out);

#endif /* ERROR_LIST_H */