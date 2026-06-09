#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include "common.h"

int find_enrollment_index(const char *student_id, const char *course_id);

void enroll_course(void);
void drop_course(void);
void list_student_courses(void);
void enrollment_menu(void);

void input_score(void);
void query_scores(void);
void score_menu(void);

void delete_enrollments_by_student(const char *student_id);
void delete_enrollments_by_course(const char *course_id);

#endif
