#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stddef.h>

#define SAFE_FREE(ptr) do { if (ptr) { free(ptr); ptr = NULL; } } while(0)

char* utils_strdup(const char* str);
int utils_strcmp(const char* a, const char* b);
bool utils_stricmp(const char* a, const char* b);

void* utils_malloc(size_t size);
void* utils_calloc(size_t count, size_t size);
void utils_free(void* ptr);

bool utils_trim(char* str);
void utils_to_lower(char* str);
void utils_to_upper(char* str);

bool utils_validate_name(const char* name, size_t max_len);
bool utils_validate_salary(double salary);

int utils_get_current_year(void);

#endif
