#ifndef EXPORT_H
#define EXPORT_H

#include <stdbool.h>
#include <stddef.h>

bool export_attendance_csv(const char* filename, int year, int month);
bool export_attendance_json(const char* filename, int year, int month);
bool export_bonus_report(const char* filename, int year, int month);

bool export_department_attendance(const char* filename, int dept_id, int year, int month);

#endif
