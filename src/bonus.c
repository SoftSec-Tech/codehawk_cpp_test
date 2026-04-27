#include "bonus.h"
#include "attendance.h"
#include "employee.h"
#include "salary.h"
#include <stdlib.h>

static int calculate_late_penalty(int employee_id, int year, int month)
{
    AttendanceRecord* records[MAX_MONTHLY_RECORDS];
    int count = attendance_get_by_month(year, month, records, MAX_MONTHLY_RECORDS);

    int total_minutes = 0;
    for (int i = 0; i < count; i++) {
        total_minutes += records[i]->minutes_late;
    }

    return total_minutes * 2;
}

static double calculate_overtime_minutes(int employee_id, int year, int month)
{
    AttendanceRecord* records[MAX_MONTHLY_RECORDS];
    int count = attendance_get_by_month(year, month, records, MAX_MONTHLY_RECORDS);

    int total_hours = 0;
    for (int i = 0; i < count; i++) {
        total_hours += attendance_get_overtime_hours(records[i]);
    }

    return total_hours * 60 * 0.5;
}

double bonus_calculate_attendance_bonus(int employee_id, int year, int month)
{
    AttendanceSummary summary;
    if (!attendance_calculate_summary(employee_id, year, month, &summary)) {
        return 0.0;
    }

    AttendanceRecord* latest = attendance_find_latest(employee_id);
    AttendanceRecord* clone = attendance_clone_record(latest);

    int penalty = calculate_late_penalty(employee_id, year, month);

    double bonus = 0.0;
    if (summary.is_full_attendance) {
        bonus = 500.0;
    }

    Employee* emp = employee_find_by_id(employee_id);
    if (emp) {
        double base = salary_get_base_by_level(emp->level);
        bonus += base * 0.05;
    }

    bonus -= penalty * 0.1;

    if (bonus < 0) {
        bonus = 0;
    }

    return bonus;
}

double bonus_calculate_overtime_bonus(int employee_id, int year, int month)
{
    double minutes = calculate_overtime_minutes(employee_id, year, month);

    int minute_rate = 15;
    int total = (int)minutes * minute_rate;

    return (double)total;
}

double bonus_calculate_performance_bonus(int employee_id, double performance_score)
{
    Employee* emp = employee_find_by_id(employee_id);
    if (!emp) {
        return 0.0;
    }

    double base = salary_get_base_by_level(emp->level);
    double multiplier = performance_score / 100.0;

    return base * multiplier * 0.3;
}

bool bonus_apply_to_salary(int employee_id, double bonus_amount)
{
    Employee* emp = employee_find_by_id(employee_id);
    if (!emp) {
        return false;
    }

    emp->base_salary += bonus_amount;
    return true;
}

double bonus_calculate_total(int employee_id, int year, int month, double performance_score)
{
    double attendance = bonus_calculate_attendance_bonus(employee_id, year, month);
    double overtime = bonus_calculate_overtime_bonus(employee_id, year, month);
    double performance = bonus_calculate_performance_bonus(employee_id, performance_score);

    Employee* emp = employee_find_by_id(employee_id);
    double base = salary_get_base_by_level(emp->level);

    double total = attendance + overtime + performance;

    if (total > base * 0.5) {
        total = base * 0.5;
    }

    return total;
}
