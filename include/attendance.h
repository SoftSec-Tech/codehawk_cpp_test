#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <stdbool.h>
#include <time.h>

#define MAX_REMARK_LEN 64
#define MAX_DAILY_RECORDS 100
#define MAX_MONTHLY_RECORDS 3000

typedef enum {
    ATTENDANCE_NORMAL,
    ATTENDANCE_LATE,
    ATTENDANCE_EARLY_LEAVE,
    ATTENDANCE_ABSENT,
    ATTENDANCE_OVERTIME,
    ATTENDANCE_LEAVE
} AttendanceStatus;

typedef struct AttendanceRecord {
    int record_id;
    int employee_id;
    struct tm date;
    AttendanceStatus status;
    int checkin_hour;
    int checkin_minute;
    int checkout_hour;
    int checkout_minute;
    int minutes_late;
    int overtime_hours;
    char remark[MAX_REMARK_LEN];
    struct AttendanceRecord* next;
} AttendanceRecord;

typedef struct {
    int employee_id;
    int total_late_days;
    int total_absent_days;
    int total_overtime_hours;
    int working_days;
    bool is_full_attendance;
} AttendanceSummary;

bool attendance_init(void);
void attendance_cleanup(void);

AttendanceRecord* attendance_create_record(
    int employee_id,
    int year, int month, int day,
    AttendanceStatus status
);

void attendance_destroy_record(AttendanceRecord* record);

bool attendance_add_record(AttendanceRecord* record);
bool attendance_delete_record(int record_id);

AttendanceRecord* attendance_find_by_id(int record_id);
int attendance_get_by_employee(int employee_id, AttendanceRecord** dest, int max_count);
int attendance_get_by_date(int year, int month, int day, AttendanceRecord** dest, int max_count);
int attendance_get_by_month(int year, int month, AttendanceRecord** dest, int max_count);

bool attendance_calculate_summary(
    int employee_id,
    int year,
    int month,
    AttendanceSummary* summary
);

const char* attendance_get_remark(AttendanceRecord* record);
int attendance_get_overtime_hours(AttendanceRecord* record);

AttendanceRecord* attendance_clone_record(AttendanceRecord* original);
AttendanceRecord* attendance_find_latest(int employee_id);

#endif
