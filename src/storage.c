#include "storage.h"

#include <string.h>

Student students[MAX_STUDENTS];
Course courses[MAX_COURSES];
Enrollment enrollments[MAX_ENROLLMENTS];

int student_count = 0;
int course_count = 0;
int enrollment_count = 0;

int find_student_index(const char *id) {
    int i;
    for (i = 0; i < student_count; i++) {
        if (strcmp(students[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int find_course_index(const char *id) {
    int i;
    for (i = 0; i < course_count; i++) {
        if (strcmp(courses[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int find_enrollment_index(const char *student_id, const char *course_id) {
    int i;
    for (i = 0; i < enrollment_count; i++) {
        if (strcmp(enrollments[i].student_id, student_id) == 0 &&
            strcmp(enrollments[i].course_id, course_id) == 0) {
            return i;
        }
    }
    return -1;
}

void remove_student_at(int index) {
    int i;
    for (i = index; i < student_count - 1; i++) {
        students[i] = students[i + 1];
    }
    if (student_count > 0) {
        student_count--;
    }
}

void remove_course_at(int index) {
    int i;
    for (i = index; i < course_count - 1; i++) {
        courses[i] = courses[i + 1];
    }
    if (course_count > 0) {
        course_count--;
    }
}

void remove_enrollment_at(int index) {
    int i;
    for (i = index; i < enrollment_count - 1; i++) {
        enrollments[i] = enrollments[i + 1];
    }
    if (enrollment_count > 0) {
        enrollment_count--;
    }
}

void delete_enrollments_by_student(const char *student_id) {
    int i = 0;
    while (i < enrollment_count) {
        if (strcmp(enrollments[i].student_id, student_id) == 0) {
            int cidx = find_course_index(enrollments[i].course_id);
            if (cidx >= 0 && courses[cidx].selected_count > 0) {
                courses[cidx].selected_count--;
            }
            remove_enrollment_at(i);
        } else {
            i++;
        }
    }
}

void delete_enrollments_by_course(const char *course_id) {
    int i = 0;
    while (i < enrollment_count) {
        if (strcmp(enrollments[i].course_id, course_id) == 0) {
            remove_enrollment_at(i);
        } else {
            i++;
        }
    }
}
