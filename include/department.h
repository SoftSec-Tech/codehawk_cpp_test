#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <stdbool.h>
#include "employee.h"

#define MAX_DEPARTMENTS 50
#define MAX_DEPT_CODE_LEN 16

typedef struct {
    int id;
    char name[MAX_DEPT_NAME_LEN];
    char code[MAX_DEPT_CODE_LEN];
    int manager_id;
    int employee_count;
    double budget;
} Department;

Department* department_create(int id, const char* name, const char* code);
void department_destroy(Department* dept);

bool department_set_manager(Department* dept, int manager_id);
bool department_update_budget(Department* dept, double new_budget);
void department_recalculate_headcount(Department* dept);

Department* department_find_by_id(int id);
Department* department_find_by_code(const char* code);
int department_get_all(Department** dest, int max_count);

int department_get_employee_ids(const Department* dept, int* emp_ids, int max_count);
double department_get_total_salary(const Department* dept);

#endif
