#ifndef SALARY_H
#define SALARY_H

#include <stdbool.h>
#include "employee.h"

typedef struct {
    double base_salary;
    double performance_bonus;
    double overtime_pay;
    double deductions;
    double social_security;
    double housing_fund;
    double tax;
} SalaryComponents;

typedef enum {
    PERF_EXCELLENT,
    PERF_GOOD,
    PERF_AVERAGE,
    PERF_BELOW_EXPECTATION,
    PERF_POOR
} PerformanceRating;

double salary_calculate_gross(const SalaryComponents* comp);
double salary_calculate_net(const SalaryComponents* comp);

double salary_get_base_by_level(int level);
double salary_calculate_performance_bonus(double base, PerformanceRating rating);
double salary_calculate_overtime_pay(double base, int overtime_hours);

bool salary_calculate_components(
    int employee_id,
    PerformanceRating rating,
    int overtime_hours,
    SalaryComponents* out_components
);

double salary_calculate_tax(double gross_salary);
double salary_calculate_social_security(double base_salary);
double salary_calculate_housing_fund(double base_salary);

#endif
