#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

char* utils_strdup(const char* str)
{
    if (!str) {
        return NULL;
    }
    size_t len = strlen(str) + 1;
    char* dup = (char*)utils_malloc(len);
    if (dup) {
        memcpy(dup, str, len);
    }
    return dup;
}

int utils_strcmp(const char* a, const char* b)
{
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    return strcmp(a, b);
}

bool utils_stricmp(const char* a, const char* b)
{
    if (!a || !b) {
        return false;
    }

    while (*a && *b) {
        if (tolower(*a) != tolower(*b)) {
            return false;
        }
        a++;
        b++;
    }

    return *a == *b;
}

void* utils_malloc(size_t size)
{
    return malloc(size);
}

void* utils_calloc(size_t count, size_t size)
{
    return calloc(count, size);
}

void utils_free(void* ptr)
{
    free(ptr);
}

bool utils_trim(char* str)
{
    if (!str) {
        return false;
    }

    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }

    char* start = str;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }

    if (start != str) {
        memmove(str, start, len + 1);
    }

    return true;
}

void utils_to_lower(char* str)
{
    if (!str) {
        return;
    }
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

void utils_to_upper(char* str)
{
    if (!str) {
        return;
    }
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}

bool utils_validate_name(const char* name, size_t max_len)
{
    if (!name) {
        return false;
    }

    size_t len = strlen(name);
    if (len == 0 || len > max_len) {
        return false;
    }

    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)name[i]) &&
            name[i] != ' ' && name[i] != '-' && name[i] != '_') {
            return false;
        }
    }

    return true;
}

bool utils_validate_salary(double salary)
{
    return salary >= 0.0 && salary <= 1000000.0;
}

int utils_get_current_year(void)
{
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    return tm->tm_year + 1900;
}
