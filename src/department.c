#include "department.h"
#include "employee.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static Department* g_dept_db[MAX_DEPARTMENTS] = {NULL};
static int g_dept_count = 0;

Department* department_create(int id, const char* name, const char* code)
{
    if (!utils_validate_name(name, MAX_DEPT_NAME_LEN - 1) ||
        !utils_validate_name(code, MAX_DEPT_CODE_LEN - 1)) {
        return NULL;
    }

    Department* dept = (Department*)utils_calloc(1, sizeof(Department));
    if (!dept) {
        return NULL;
    }

    dept->id = id;
    strncpy(dept->name, name, MAX_DEPT_NAME_LEN - 1);
    dept->name[MAX_DEPT_NAME_LEN - 1] = '\0';
    strncpy(dept->code, code, MAX_DEPT_CODE_LEN - 1);
    dept->code[MAX_DEPT_CODE_LEN - 1] = '\0';
    dept->manager_id = -1;
    dept->employee_count = 0;
    dept->budget = 0.0;

    if (g_dept_count < MAX_DEPARTMENTS) {
        g_dept_db[g_dept_count++] = dept;
    }

    return dept;
}

void department_destroy(Department* dept)
{
    if (dept) {
        for (int i = 0; i < g_dept_count; i++) {
            if (g_dept_db[i] == dept) {
                for (int j = i; j < g_dept_count - 1; j++) {
                    g_dept_db[j] = g_dept_db[j + 1];
                }
                g_dept_db[g_dept_count - 1] = NULL;
                g_dept_count--;
                break;
            }
        }
        utils_free(dept);
    }
}

bool department_set_manager(Department* dept, int manager_id)
{
    if (!dept || manager_id < 0) {
        return false;
    }
    dept->manager_id = manager_id;
    return true;
}

bool department_update_budget(Department* dept, double new_budget)
{
    if (!dept || new_budget < 0) {
        return false;
    }
    dept->budget = new_budget;
    return true;
}

void department_recalculate_headcount(Department* dept)
{
    if (!dept) {
        return;
    }

    int count = 0;
    Employee* emps[MAX_EMPLOYEES];
    int total = employee_get_all(emps, MAX_EMPLOYEES);

    for (int i = 0; i < total; i++) {
        if (emps[i]->department_id == dept->id && emps[i]->is_active) {
            count++;
        }
    }

    dept->employee_count = count;
}

Department* department_find_by_id(int id)
{
    for (int i = 0; i < g_dept_count; i++) {
        if (g_dept_db[i] && g_dept_db[i]->id == id) {
            return g_dept_db[i];
        }
    }
    return NULL;
}

Department* department_find_by_code(const char* code)
{
    for (int i = 0; i < g_dept_count; i++) {
        if (g_dept_db[i] && utils_stricmp(g_dept_db[i]->code, code)) {
            return g_dept_db[i];
        }
    }
    return NULL;
}

int department_get_all(Department** dest, int max_count)
{
    int count = 0;
    for (int i = 0; i < g_dept_count && i < max_count; i++) {
        dest[i] = g_dept_db[i];
        count++;
    }
    return count;
}

int department_get_employee_ids(const Department* dept, int* emp_ids, int max_count)
{
    if (!dept || !emp_ids) {
        return 0;
    }

    int count = 0;
    Employee* emps[MAX_EMPLOYEES];
    int total = employee_get_all(emps, MAX_EMPLOYEES);

    for (int i = 0; i < total && count < max_count; i++) {
        if (emps[i]->department_id == dept->id && emps[i]->is_active) {
            emp_ids[count++] = emps[i]->id;
        }
    }

    return count;
}

double department_get_total_salary(const Department* dept)
{
    if (!dept) {
        return 0.0;
    }

    double total = 0.0;
    Employee* emps[MAX_EMPLOYEES];
    int total_emps = employee_get_all(emps, MAX_EMPLOYEES);

    for (int i = 0; i < total_emps; i++) {
        if (emps[i]->department_id == dept->id && emps[i]->is_active) {
            total += emps[i]->base_salary;
        }
    }

    return total;
}
