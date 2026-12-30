#include "utils/error_list.h"

#include <stdarg.h>
#include <stdlib.h>

void ErrorList_init(ErrorList *list)
{
    *list = (ErrorList){ 0 };
}

void ErrorList_deinit(ErrorList *list)
{
    if (!list) {
        return;
    }

    for (size_t i = 0; i < list->len; i++) {
        free(list->items[i].msg);
    }

    free(list->items);
    ErrorList_init(list);
}

/* printf into a freshly allocated string, NULL on failure */
static char *format_msg(const char *fmt, va_list args)
{
    va_list copy;
    va_copy(copy, args);
    int n = vsnprintf(NULL, 0, fmt, copy);
    va_end(copy);
    if (n < 0) {
        return NULL;
    }

    char *msg = malloc((size_t)n + 1);
    if (msg != NULL) {
        vsnprintf(msg, (size_t)n + 1, fmt, args);
    }
    return msg;
}

/* make room for one more item, returns 0 on failure */
static int reserve_one(ErrorList *list)
{
    if (list->len < list->cap) {
        return 1;
    }

    size_t new_cap = list->cap ? list->cap * 2 : 8;
    Error *items = realloc(list->items, new_cap * sizeof *items);
    if (items == NULL) {
        return 0;
    }
    list->items = items;
    list->cap = new_cap;
    return 1;
}

void ErrorList_add(ErrorList *list, int line, int col, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    char *msg = format_msg(fmt, args);
    va_end(args);

    if (msg == NULL || !reserve_one(list)) {
        free(msg);
        list->dropped++;
        return;
    }
    list->items[list->len++] = (Error){ .msg = msg, .line = line, .col = col };
}

int ErrorList_has_errors(const ErrorList *list)
{
    return list->len > 0 || list->dropped > 0;
}

void ErrorList_print(const ErrorList *list, const char *filename, FILE *out)
{
    for (size_t i = 0; i < list->len; i++) {
        const Error *e = &list->items[i];
        if (e->line > 0) {
            fprintf(out, "%s:%d:%d: error: %s\n", filename, e->line, e->col,
                    e->msg);
        } else { /* no source position */
            fprintf(out, "%s: error: %s\n", filename, e->msg);
        }
    }
    if (list->dropped > 0) {
        fprintf(out, "%s: %zu error(s) not stored (out of memory)\n", filename,
                list->dropped);
    }
}
