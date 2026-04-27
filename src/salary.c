#include "salary.h"
#include "employee.h"
#include <stddef.h>
#include <math.h>

static const double g_base_salary_table[POSITION_COUNT] = {
    3000.0,
    6000.0,
    12000.0,
    20000.0,
    35000.0
};

double salary_calculate_gross(const SalaryComponents* comp)
{
    if (!comp) {
        return 0.0;
    }
    return comp->base_salary + comp->performance_bonus + comp->overtime_pay;
}

double salary_calculate_net(const SalaryComponents* comp)
{
    if (!comp) {
        return 0.0;
    }
    double gross = salary_calculate_gross(comp);
    return gross - comp->deductions - comp->social_security -
           comp->housing_fund - comp->tax;
}

double salary_get_base_by_level(int level)
{
    if (level < 0 || level >= POSITION_COUNT) {
        return 0.0;
    }
    return g_base_salary_table[level];
}

double salary_calculate_performance_bonus(double base, PerformanceRating rating)
{
    switch (rating) {
        case PERF_EXCELLENT:
            return base * 0.3;
        case PERF_GOOD:
            return base * 0.2;
        case PERF_AVERAGE:
            return base * 0.1;
        case PERF_BELOW_EXPECTATION:
            return base * 0.05;
        case PERF_POOR:
        default:
            return 0.0;
    }
}

double salary_calculate_overtime_pay(double base, int overtime_hours)
{
    if (overtime_hours <= 0) {
        return 0.0;
    }

    double hourly_rate = base / 21.75 / 8;
    return hourly_rate * overtime_hours * 1.5;
}

bool salary_calculate_components(
    int employee_id,
    PerformanceRating rating,
    int overtime_hours,
    SalaryComponents* out_components)
{
    if (!out_components) {
        return false;
    }

    Employee* emp = employee_find_by_id(employee_id);
    if (!emp) {
        return false;
    }

    out_components->base_salary = emp->base_salary;
    out_components->performance_bonus = salary_calculate_performance_bonus(
        emp->base_salary, rating);
    out_components->overtime_pay = salary_calculate_overtime_pay(
        emp->base_salary, overtime_hours);

    double gross = salary_calculate_gross(out_components);
    out_components->social_security = salary_calculate_social_security(gross);
    out_components->housing_fund = salary_calculate_housing_fund(gross);
    out_components->tax = salary_calculate_tax(gross);
    out_components->deductions = 0.0;

    return true;
}

double salary_calculate_tax(double gross_salary)
{
    const double threshold = 5000.0;
    double taxable = gross_salary - threshold;

    if (taxable <= 0) {
        return 0.0;
    }

    double tax = 0.0;

    if (taxable <= 3000) {
        tax = taxable * 0.03;
    } else if (taxable <= 12000) {
        tax = 3000 * 0.03 + (taxable - 3000) * 0.10;
    } else if (taxable <= 25000) {
        tax = 3000 * 0.03 + 9000 * 0.10 + (taxable - 12000) * 0.20;
    } else if (taxable <= 35000) {
        tax = 3000 * 0.03 + 9000 * 0.10 + 13000 * 0.20 +
              (taxable - 25000) * 0.25;
    } else if (taxable <= 55000) {
        tax = 3000 * 0.03 + 9000 * 0.10 + 13000 * 0.20 + 10000 * 0.25 +
              (taxable - 35000) * 0.30;
    } else if (taxable <= 80000) {
        tax = 3000 * 0.03 + 9000 * 0.10 + 13000 * 0.20 + 10000 * 0.25 +
              20000 * 0.30 + (taxable - 55000) * 0.35;
    } else {
        tax = 3000 * 0.03 + 9000 * 0.10 + 13000 * 0.20 + 10000 * 0.25 +
              20000 * 0.30 + 25000 * 0.35 + (taxable - 80000) * 0.45;
    }

    return tax;
}

double salary_calculate_social_security(double base_salary)
{
    return base_salary * 0.08;
}

double salary_calculate_housing_fund(double base_salary)
{
    return base_salary * 0.12;
}
