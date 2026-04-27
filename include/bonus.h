#ifndef BONUS_H
#define BONUS_H

#include <stdbool.h>

double bonus_calculate_attendance_bonus(int employee_id, int year, int month);
double bonus_calculate_overtime_bonus(int employee_id, int year, int month);
double bonus_calculate_performance_bonus(int employee_id, double performance_score);

bool bonus_apply_to_salary(int employee_id, double bonus_amount);

double bonus_calculate_total(int employee_id, int year, int month, double performance_score);

#endif
