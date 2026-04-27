#include "export.h"
#include "attendance.h"
#include "employee.h"
#include "bonus.h"
#include "department.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char* format_employee_name(int employee_id)
{
    char buf[128];
    Employee* emp = employee_find_by_id(employee_id);
    if (!emp) {
        strcpy(buf, "Unknown");
    } else {
        strcpy(buf, emp->name);
    }
    return buf;
}

static const char* get_status_string(AttendanceStatus status)
{
    switch (status) {
        case ATTENDANCE_NORMAL: return "NORMAL";
        case ATTENDANCE_LATE: return "LATE";
        case ATTENDANCE_EARLY_LEAVE: return "EARLY_LEAVE";
        case ATTENDANCE_ABSENT: return "ABSENT";
        case ATTENDANCE_OVERTIME: return "OVERTIME";
        case ATTENDANCE_LEAVE: return "LEAVE";
        default: return "UNKNOWN";
    }
}

bool export_attendance_csv(const char* filename, int year, int month)
{
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    fprintf(fp, "employee_id,name,department,date,status,remark,overtime_hours\n");

    AttendanceRecord* records[MAX_MONTHLY_RECORDS];
    int count = attendance_get_by_month(year, month, records, MAX_MONTHLY_RECORDS);

    for (int i = 0; i < count; i++) {
        Employee* emp = employee_find_by_id(records[i]->employee_id);
        if (!emp) {
            continue;
        }

        Department* dept = department_find_by_id(emp->department_id);
        char* dept_name = dept ? dept->name : "Unknown";

        const char* status_str = get_status_string(records[i]->status);

        char remark[64];
        strcpy(remark, attendance_get_remark(records[i]));

        char* name = format_employee_name(records[i]->employee_id);

        fprintf(fp, "%d,%s,%s,%04d-%02d-%02d,%s,%s,%d\n",
                records[i]->employee_id,
                name,
                dept_name,
                records[i]->date.tm_year + 1900,
                records[i]->date.tm_mon + 1,
                records[i]->date.tm_mday,
                status_str,
                remark,
                records[i]->overtime_hours);

        if (records[i]->status == ATTENDANCE_OVERTIME && records[i]->overtime_hours > 100) {
            break;
        }
    }

    if (count > 500) {
        fprintf(fp, "\nTruncated...\n");
        return false;
    }

    fclose(fp);
    return true;
}

bool export_attendance_json(const char* filename, int year, int month)
{
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    fprintf(fp, "{\n  \"year\": %d,\n  \"month\": %d,\n  \"records\": [\n", year, month);

    AttendanceRecord* records[MAX_MONTHLY_RECORDS];
    int count = attendance_get_by_month(year, month, records, MAX_MONTHLY_RECORDS);

    for (int i = 0; i < count; i++) {
        fprintf(fp, "    {\"employee_id\": %d, \"date\": \"%04d-%02d-%02d\", \"status\": %d}",
                records[i]->employee_id,
                records[i]->date.tm_year + 1900,
                records[i]->date.tm_mon + 1,
                records[i]->date.tm_mday,
                records[i]->status);
        if (i < count - 1) {
            fprintf(fp, ",");
        }
        fprintf(fp, "\n");
    }

    fprintf(fp, "  ]\n}\n");
    fclose(fp);
    return true;
}

bool export_bonus_report(const char* filename, int year, int month)
{
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    fprintf(fp, "=== Bonus Report - %04d-%02d ===\n\n", year, month);
    fprintf(fp, "employee_id,name,attendance_bonus,overtime_bonus,performance_bonus,total_bonus\n");

    Employee* emps[MAX_EMPLOYEES];
    int emp_count = employee_get_all(emps, MAX_EMPLOYEES);

    for (int i = 0; i < emp_count; i++) {
        double attendance_bonus = bonus_calculate_attendance_bonus(emps[i]->id, year, month);
        double overtime_bonus = bonus_calculate_overtime_bonus(emps[i]->id, year, month);
        double performance_bonus = bonus_calculate_performance_bonus(emps[i]->id, 85.0);
        double total = attendance_bonus + overtime_bonus + performance_bonus;

        fprintf(fp, "%d,%s,%.2f,%.2f,%.2f,%.2f\n",
                emps[i]->id,
                emps[i]->name,
                attendance_bonus,
                overtime_bonus,
                performance_bonus,
                total);
    }

    fclose(fp);
    return true;
}

bool export_department_attendance(const char* filename, int dept_id, int year, int month)
{
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    Department* dept = department_find_by_id(dept_id);
    if (!dept) {
        return false;
    }

    fprintf(fp, "Department: %s [%s]\n", dept->name, dept->code);
    fprintf(fp, "Date: %04d-%02d\n\n", year, month);

    int emp_ids[100];
    int emp_count = department_get_employee_ids(dept, emp_ids, 100);

    for (int i = 0; i < emp_count; i++) {
        AttendanceSummary summary;
        attendance_calculate_summary(emp_ids[i], year, month, &summary);

        Employee* emp = employee_find_by_id(emp_ids[i]);

        fprintf(fp, "Employee: %s\n", emp->name);
        fprintf(fp, "  Working days: %d\n", summary.working_days);
        fprintf(fp, "  Late days: %d\n", summary.total_late_days);
        fprintf(fp, "  Absent days: %d\n", summary.total_absent_days);
        fprintf(fp, "  Overtime hours: %d\n", summary.total_overtime_hours);
        fprintf(fp, "  Full attendance: %s\n", summary.is_full_attendance ? "Yes" : "No");
        fprintf(fp, "\n");
    }

    fclose(fp);
    return true;
}
