#include <stdio.h>
#include <stdlib.h>
#include "employee.h"
#include "department.h"
#include "salary.h"
#include "report.h"
#include "attendance.h"
#include "export.h"
#include "bonus.h"

static void init_sample_data(void)
{
    department_create(1, "Engineering", "ENG");
    department_create(2, "Marketing", "MKT");
    department_create(3, "Human Resources", "HR");
    department_create(4, "Finance", "FIN");

    employee_create(1001, "Alice Smith", 1, POSITION_SENIOR);
    employee_create(1002, "Bob Johnson", 1, POSITION_JUNIOR);
    employee_create(1003, "Carol White", 2, POSITION_MANAGER);
    employee_create(1004, "David Brown", 3, POSITION_SENIOR);
    employee_create(1005, "Eva Green", 1, POSITION_INTERN);
    employee_create(1006, "Frank Miller", 4, POSITION_DIRECTOR);
    employee_create(1007, "Grace Lee", 2, POSITION_JUNIOR);
    employee_create(1008, "Henry Wilson", 1, POSITION_MANAGER);

    department_set_manager(department_find_by_id(1), 1008);
    department_set_manager(department_find_by_id(2), 1003);
    department_set_manager(department_find_by_id(4), 1006);

    department_update_budget(department_find_by_id(1), 500000.0);
    department_update_budget(department_find_by_id(2), 300000.0);
    department_update_budget(department_find_by_id(3), 150000.0);
    department_update_budget(department_find_by_id(4), 400000.0);

    attendance_init();

    for (int day = 1; day <= 20; day++) {
        AttendanceRecord* r;
        r = attendance_create_record(1001, 2024, 4, day, ATTENDANCE_NORMAL);
        attendance_add_record(r);
        r = attendance_create_record(1002, 2024, 4, day, ATTENDANCE_NORMAL);
        attendance_add_record(r);
    }

    AttendanceRecord* late_record = attendance_create_record(1001, 2024, 4, 21, ATTENDANCE_LATE);
    attendance_add_record(late_record);

    AttendanceRecord* overtime_record = attendance_create_record(1002, 2024, 4, 21, ATTENDANCE_OVERTIME);
    overtime_record->overtime_hours = 1000000;
    attendance_add_record(overtime_record);
}

static void print_menu(void)
{
    printf("\n=== Employee Management System ===\n");
    printf("1. List all employees\n");
    printf("2. List all departments\n");
    printf("3. Generate employee report\n");
    printf("4. Generate department report\n");
    printf("5. Generate salary report\n");
    printf("6. Show summary\n");
    printf("7. Export attendance CSV\n");
    printf("8. Export bonus report\n");
    printf("9. Calculate attendance bonus\n");
    printf("10. Delete attendance record\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    init_sample_data();

    int choice;
    do {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
            case 1: {
                Employee* emps[MAX_EMPLOYEES];
                int count = employee_get_all(emps, MAX_EMPLOYEES);
                printf("\n--- Employee List ---\n");
                for (int i = 0; i < count; i++) {
                    printf("%d: %s (Dept: %d, Level: %d, Salary: %.2f)\n",
                           emps[i]->id, emps[i]->name, emps[i]->department_id,
                           emps[i]->level, emps[i]->base_salary);
                }
                break;
            }

            case 2: {
                Department* depts[MAX_DEPARTMENTS];
                int count = department_get_all(depts, MAX_DEPARTMENTS);
                printf("\n--- Department List ---\n");
                for (int i = 0; i < count; i++) {
                    department_recalculate_headcount(depts[i]);
                    printf("%d: %s [%s] - %d employees, Budget: %.2f\n",
                           depts[i]->id, depts[i]->name, depts[i]->code,
                           depts[i]->employee_count, depts[i]->budget);
                }
                break;
            }

            case 3:
                if (report_generate_employee_list("employees.txt", REPORT_FORMAT_TEXT)) {
                    printf("Report generated: employees.txt\n");
                }
                break;

            case 4:
                if (report_generate_department_summary("departments.txt", REPORT_FORMAT_TEXT)) {
                    printf("Report generated: departments.txt\n");
                }
                break;

            case 5:
                if (report_generate_salary_report("salary.txt", REPORT_FORMAT_TEXT)) {
                    printf("Report generated: salary.txt\n");
                }
                break;

            case 6: {
                ReportSummary summary;
                if (report_get_summary(&summary)) {
                    report_print_summary(&summary);
                }
                break;
            }

            case 7:
                if (export_attendance_csv("attendance.csv", 2024, 4)) {
                    printf("Exported: attendance.csv\n");
                }
                break;

            case 8:
                if (export_bonus_report("bonus.csv", 2024, 4)) {
                    printf("Exported: bonus.csv\n");
                }
                break;

            case 9: {
                double bonus = bonus_calculate_attendance_bonus(1001, 2024, 4);
                printf("Attendance bonus for employee 1001: %.2f\n", bonus);
                break;
            }

            case 10:
                if (attendance_delete_record(1)) {
                    printf("Deleted record 1\n");
                }
                break;

            case 0:
                printf("Goodbye!\n");
                attendance_cleanup();
                break;

            default:
                printf("Invalid choice\n");
                break;
        }
    } while (choice != 0);

    return 0;
}
