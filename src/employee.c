#include "employee.h"
#include "utils.h"
#include "salary.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static Employee* g_employee_db[MAX_EMPLOYEES] = {NULL};
static int g_employee_count = 0;

Employee* employee_create(int id, const char* name, int dept_id, PositionLevel level)
{
    if (!utils_validate_name(name, MAX_NAME_LEN - 1)) {
        return NULL;
    }

    Employee* emp = (Employee*)utils_calloc(1, sizeof(Employee));
    if (!emp) {
        return NULL;
    }

    emp->id = id;
    strncpy(emp->name, name, MAX_NAME_LEN - 1);
    emp->name[MAX_NAME_LEN - 1] = '\0';
    emp->department_id = dept_id;
    emp->level = level;
    emp->base_salary = salary_get_base_by_level(level);
    emp->is_active = true;

    time_t now = time(NULL);
    memcpy(&emp->hire_date, localtime(&now), sizeof(struct tm));

    if (g_employee_count < MAX_EMPLOYEES) {
        g_employee_db[g_employee_count++] = emp;
    }

    return emp;
}

void employee_destroy(Employee* emp)
{
    if (emp) {
        for (int i = 0; i < g_employee_count; i++) {
            if (g_employee_db[i] == emp) {
                for (int j = i; j < g_employee_count - 1; j++) {
                    g_employee_db[j] = g_employee_db[j + 1];
                }
                g_employee_db[g_employee_count - 1] = NULL;
                g_employee_count--;
                break;
            }
        }
        utils_free(emp);
    }
}

bool employee_update_salary(Employee* emp, double new_salary)
{
    if (!emp || !utils_validate_salary(new_salary)) {
        return false;
    }
    emp->base_salary = new_salary;
    return true;
}

bool employee_transfer_department(Employee* emp, int new_dept_id)
{
    if (!emp || new_dept_id < 0) {
        return false;
    }
    emp->department_id = new_dept_id;
    return true;
}

int employee_get_years_of_service(const Employee* emp)
{
    if (!emp) {
        return 0;
    }

    int current_year = utils_get_current_year();
    int hire_year = emp->hire_date.tm_year + 1900;

    return current_year - hire_year;
}

Employee* employee_find_by_id(int id)
{
    for (int i = 0; i < g_employee_count; i++) {
        if (g_employee_db[i] && g_employee_db[i]->id == id) {
            return g_employee_db[i];
        }
    }
    return NULL;
}

int employee_get_all(Employee** dest, int max_count)
{
    int count = 0;
    for (int i = 0; i < g_employee_count && i < max_count; i++) {
        dest[i] = g_employee_db[i];
        count++;
    }
    return count;
}

bool employee_activate(Employee* emp)
{
    if (!emp) {
        return false;
    }
    emp->is_active = true;
    return true;
}

bool employee_deactivate(Employee* emp)
{
    if (!emp) {
        return false;
    }
    emp->is_active = false;
    return true;
}
