#ifndef COURSE_STORAGE_H
#define COURSE_STORAGE_H

#include "types.h"

extern Student students[MAX_STUDENTS];
extern Course courses[MAX_COURSES];
extern Enrollment enrollments[MAX_ENROLLMENTS];

extern int student_count;
extern int course_count;
extern int enrollment_count;

int find_student_index(const char *id);
int find_course_index(const char *id);
int find_enrollment_index(const char *student_id, const char *course_id);

void remove_student_at(int index);
void remove_course_at(int index);
void remove_enrollment_at(int index);
void delete_enrollments_by_student(const char *student_id);
void delete_enrollments_by_course(const char *course_id);

#endif
