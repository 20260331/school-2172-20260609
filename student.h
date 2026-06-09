#ifndef STUDENT_H
#define STUDENT_H

#include "common.h"

extern Student students[];
extern int student_count;

int find_student_index(const char *id);
void add_student(void);
void query_student(void);
void modify_student(void);
void delete_student(void);
void list_students(void);
int pick_student_by_search(const char *scene_title);

#endif
