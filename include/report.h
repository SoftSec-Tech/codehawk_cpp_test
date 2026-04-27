#ifndef REPORT_H
#define REPORT_H

#include <stdbool.h>
#include <time.h>
#include <stddef.h>

#define MAX_REPORT_LINE 256

typedef enum {
    REPORT_FORMAT_TEXT,
    REPORT_FORMAT_CSV,
    REPORT_FORMAT_JSON
} ReportFormat;

typedef struct {
    char title[128];
    struct tm generated_at;
    int record_count;
    double total_salary;
    double average_salary;
    int headcount;
} ReportSummary;

bool report_generate_employee_list(const char* filename, ReportFormat format);
bool report_generate_department_summary(const char* filename, ReportFormat format);
bool report_generate_salary_report(const char* filename, ReportFormat format);

bool report_get_summary(ReportSummary* summary);
void report_print_summary(const ReportSummary* summary);

bool report_export_to_file(const char* filename, const char* content, size_t len);

#endif
