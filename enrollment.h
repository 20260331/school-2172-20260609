#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include "common.h"

extern Enrollment enrollments[];
extern int enrollment_count;

int find_enrollment_index(const char *student_id, const char *course_id);
void delete_enrollments_by_student(const char *student_id);
void delete_enrollments_by_course(const char *course_id);
void enroll_course(void);
void drop_course(void);
void list_student_courses(void);

#endif
