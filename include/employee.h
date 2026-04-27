#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <stdbool.h>
#include <time.h>

#define MAX_NAME_LEN 64
#define MAX_DEPT_NAME_LEN 64
#define MAX_EMPLOYEES 1000

typedef enum {
    POSITION_INTERN,
    POSITION_JUNIOR,
    POSITION_SENIOR,
    POSITION_MANAGER,
    POSITION_DIRECTOR,
    POSITION_COUNT
} PositionLevel;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int department_id;
    PositionLevel level;
    double base_salary;
    struct tm hire_date;
    bool is_active;
} Employee;

Employee* employee_create(int id, const char* name, int dept_id, PositionLevel level);
void employee_destroy(Employee* emp);

bool employee_update_salary(Employee* emp, double new_salary);
bool employee_transfer_department(Employee* emp, int new_dept_id);
int employee_get_years_of_service(const Employee* emp);

Employee* employee_find_by_id(int id);
int employee_get_all(Employee** dest, int max_count);

bool employee_activate(Employee* emp);
bool employee_deactivate(Employee* emp);

#endif
