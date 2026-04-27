#include "report.h"
#include "employee.h"
#include "department.h"
#include "salary.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool report_generate_employee_list(const char* filename, ReportFormat format)
{
    if (!filename) {
        return false;
    }

    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    Employee* emps[MAX_EMPLOYEES];
    int count = employee_get_all(emps, MAX_EMPLOYEES);

    switch (format) {
        case REPORT_FORMAT_TEXT:
            fprintf(fp, "=== Employee List Report ===\n\n");
            fprintf(fp, "ID\tName\t\tDept\tLevel\tSalary\n");
            fprintf(fp, "----------------------------------------\n");
            for (int i = 0; i < count; i++) {
                Department* dept = department_find_by_id(emps[i]->department_id);
                const char* dept_name = dept ? dept->name : "N/A";
                fprintf(fp, "%d\t%s\t\t%s\t%d\t%.2f\n",
                        emps[i]->id, emps[i]->name, dept_name,
                        emps[i]->level, emps[i]->base_salary);
            }
            break;

        case REPORT_FORMAT_CSV:
            fprintf(fp, "ID,Name,Department,Level,Salary\n");
            for (int i = 0; i < count; i++) {
                Department* dept = department_find_by_id(emps[i]->department_id);
                const char* dept_name = dept ? dept->name : "N/A";
                fprintf(fp, "%d,%s,%s,%d,%.2f\n",
                        emps[i]->id, emps[i]->name, dept_name,
                        emps[i]->level, emps[i]->base_salary);
            }
            break;

        case REPORT_FORMAT_JSON:
            fprintf(fp, "{\n  \"employees\": [\n");
            for (int i = 0; i < count; i++) {
                Department* dept = department_find_by_id(emps[i]->department_id);
                const char* dept_name = dept ? dept->name : "N/A";
                fprintf(fp, "    {\"id\": %d, \"name\": \"%s\", \"department\": \"%s\", "
                        "\"level\": %d, \"salary\": %.2f}%s\n",
                        emps[i]->id, emps[i]->name, dept_name,
                        emps[i]->level, emps[i]->base_salary,
                        i < count - 1 ? "," : "");
            }
            fprintf(fp, "  ]\n}\n");
            break;
    }

    fclose(fp);
    return true;
}

bool report_generate_department_summary(const char* filename, ReportFormat format)
{
    if (!filename) {
        return false;
    }

    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    Department* depts[MAX_DEPARTMENTS];
    int count = department_get_all(depts, MAX_DEPARTMENTS);

    fprintf(fp, "=== Department Summary Report ===\n\n");
    for (int i = 0; i < count; i++) {
        department_recalculate_headcount(depts[i]);
        double total_salary = department_get_total_salary(depts[i]);
        fprintf(fp, "Department: %s [%s]\n", depts[i]->name, depts[i]->code);
        fprintf(fp, "  Headcount: %d\n", depts[i]->employee_count);
        fprintf(fp, "  Budget: %.2f\n", depts[i]->budget);
        fprintf(fp, "  Total Salary: %.2f\n", total_salary);
        fprintf(fp, "----------------------------------------\n");
    }

    fclose(fp);
    return true;
}

bool report_generate_salary_report(const char* filename, ReportFormat format)
{
    if (!filename) {
        return false;
    }

    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    Employee* emps[MAX_EMPLOYEES];
    int count = employee_get_all(emps, MAX_EMPLOYEES);

    fprintf(fp, "=== Salary Report ===\n\n");
    fprintf(fp, "ID\tName\t\tGross\tNet\tTax\n");
    fprintf(fp, "----------------------------------------\n");

    for (int i = 0; i < count; i++) {
        SalaryComponents comp;
        if (salary_calculate_components(emps[i]->id, PERF_AVERAGE, 0, &comp)) {
            double gross = salary_calculate_gross(&comp);
            double net = salary_calculate_net(&comp);
            fprintf(fp, "%d\t%s\t\t%.2f\t%.2f\t%.2f\n",
                    emps[i]->id, emps[i]->name, gross, net, comp.tax);
        }
    }

    fclose(fp);
    return true;
}

bool report_get_summary(ReportSummary* summary)
{
    if (!summary) {
        return false;
    }

    memset(summary, 0, sizeof(ReportSummary));

    Employee* emps[MAX_EMPLOYEES];
    int count = employee_get_all(emps, MAX_EMPLOYEES);

    summary->headcount = count;
    summary->record_count = count;

    double total = 0.0;
    for (int i = 0; i < count; i++) {
        total += emps[i]->base_salary;
    }

    summary->total_salary = total;
    summary->average_salary = count > 0 ? total / count : 0.0;

    time_t now = time(NULL);
    memcpy(&summary->generated_at, localtime(&now), sizeof(struct tm));

    strncpy(summary->title, "Employee Management Summary", 127);

    return true;
}

void report_print_summary(const ReportSummary* summary)
{
    if (!summary) {
        return;
    }

    printf("=== %s ===\n", summary->title);
    printf("Generated: %04d-%02d-%02d %02d:%02d\n",
           summary->generated_at.tm_year + 1900,
           summary->generated_at.tm_mon + 1,
           summary->generated_at.tm_mday,
           summary->generated_at.tm_hour,
           summary->generated_at.tm_min);
    printf("Headcount: %d\n", summary->headcount);
    printf("Total Salary: %.2f\n", summary->total_salary);
    printf("Average Salary: %.2f\n", summary->average_salary);
}

bool report_export_to_file(const char* filename, const char* content, size_t len)
{
    if (!filename || !content) {
        return false;
    }

    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    fwrite(content, 1, len, fp);
    fclose(fp);
    return true;
}
