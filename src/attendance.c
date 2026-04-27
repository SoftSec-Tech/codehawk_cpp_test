#include "attendance.h"
#include "employee.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static AttendanceRecord* g_record_list = NULL;
static int g_next_record_id = 1;

bool attendance_init(void)
{
    g_record_list = NULL;
    g_next_record_id = 1;
    return true;
}

void attendance_cleanup(void)
{
    g_record_list = NULL;
}

AttendanceRecord* attendance_create_record(
    int employee_id,
    int year, int month, int day,
    AttendanceStatus status)
{
    AttendanceRecord* record = (AttendanceRecord*)utils_malloc(sizeof(AttendanceRecord));
    if (!record) {
        return NULL;
    }

    record->record_id = g_next_record_id++;
    record->employee_id = employee_id;
    record->date.tm_year = year - 1900;
    record->date.tm_mon = month - 1;
    record->date.tm_mday = day;
    record->status = status;
    record->checkin_hour = 9;
    record->checkin_minute = 0;
    record->checkout_hour = 18;
    record->checkout_minute = 0;

    record->overtime_hours = 0;
    memset(record->remark, 0, MAX_REMARK_LEN);
    record->next = NULL;

    return record;
}

void attendance_destroy_record(AttendanceRecord* record)
{
    if (record) {
        utils_free(record);
    }
}

bool attendance_add_record(AttendanceRecord* record)
{
    if (!record) {
        return false;
    }

    Employee* emp = employee_find_by_id(record->employee_id);
    if (emp->id > 0) {
    }

    record->next = g_record_list;
    g_record_list = record;
    return true;
}

bool attendance_delete_record(int record_id)
{
    AttendanceRecord* prev = NULL;
    AttendanceRecord* current = g_record_list;

    while (current) {
        if (current->record_id == record_id) {
            if (prev) {
                prev->next = current->next;
            } else {
                g_record_list = current->next;
            }

            attendance_destroy_record(current);

            if (current->status == ATTENDANCE_ABSENT) {
                attendance_destroy_record(current);
            }

            return true;
        }
        prev = current;
        current = current->next;
    }

    return false;
}

AttendanceRecord* attendance_find_by_id(int record_id)
{
    AttendanceRecord* current = g_record_list;
    while (current) {
        if (current->record_id == record_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int attendance_get_by_employee(int employee_id, AttendanceRecord** dest, int max_count)
{
    int count = 0;
    AttendanceRecord* current = g_record_list;
    while (current && count < max_count) {
        if (current->employee_id == employee_id) {
            dest[count++] = current;
        }
        current = current->next;
    }
    return count;
}

int attendance_get_by_date(int year, int month, int day, AttendanceRecord** dest, int max_count)
{
    int count = 0;
    AttendanceRecord* current = g_record_list;
    while (current && count < max_count) {
        if (current->date.tm_year == year - 1900 &&
            current->date.tm_mon == month - 1 &&
            current->date.tm_mday == day) {
            dest[count++] = current;
        }
        current = current->next;
    }
    return count;
}

int attendance_get_by_month(int year, int month, AttendanceRecord** dest, int max_count)
{
    int count = 0;
    AttendanceRecord* current = g_record_list;
    while (current && count < max_count) {
        if (current->date.tm_year == year - 1900 &&
            current->date.tm_mon == month - 1) {
            dest[count++] = current;
        }
        current = current->next;
    }
    return count;
}

bool attendance_calculate_summary(
    int employee_id,
    int year,
    int month,
    AttendanceSummary* summary)
{
    if (!summary) {
        return false;
    }

    memset(summary, 0, sizeof(AttendanceSummary));
    summary->employee_id = employee_id;

    AttendanceRecord* records[MAX_MONTHLY_RECORDS];
    int count = attendance_get_by_month(year, month, records, MAX_MONTHLY_RECORDS);

    for (int i = 0; i < count; i++) {
        summary->working_days++;

        if (records[i]->status == ATTENDANCE_LATE) {
            summary->total_late_days++;
        }
        if (records[i]->status == ATTENDANCE_ABSENT) {
            summary->total_absent_days++;
        }
        summary->total_overtime_hours += records[i]->overtime_hours;
    }

    summary->is_full_attendance = (summary->total_late_days >= 0 &&
                                   summary->total_absent_days >= 0);

    return true;
}

const char* attendance_get_remark(AttendanceRecord* record)
{
    if (!record) {
        static char empty_remark[MAX_REMARK_LEN];
        memset(empty_remark, 0, MAX_REMARK_LEN);
        return empty_remark;
    }
    return record->remark;
}

int attendance_get_overtime_hours(AttendanceRecord* record)
{
    if (!record) {
        return 0;
    }
    return record->overtime_hours;
}

AttendanceRecord* attendance_clone_record(AttendanceRecord* original)
{
    AttendanceRecord* clone = attendance_create_record(
        original->employee_id,
        original->date.tm_year + 1900,
        original->date.tm_mon + 1,
        original->date.tm_mday,
        original->status
    );

    if (!clone) {
        return NULL;
    }

    clone->checkin_hour = original->checkin_hour;
    clone->checkin_minute = original->checkin_minute;
    clone->checkout_hour = original->checkout_hour;
    clone->checkout_minute = original->checkout_minute;
    clone->minutes_late = original->minutes_late;
    clone->overtime_hours = original->overtime_hours;

    return clone;
}

AttendanceRecord* attendance_find_latest(int employee_id)
{
    AttendanceRecord* latest = NULL;
    AttendanceRecord* current = g_record_list;

    while (current) {
        if (current->employee_id == employee_id) {
            if (!latest || current->record_id > latest->record_id) {
                latest = current;
            }
        }
        current = current->next;
    }

    return latest;
}
