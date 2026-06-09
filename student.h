#ifndef STUDENT_H
#define STUDENT_H

#include "common.h"

int find_student_index(const char *id);
const Student *get_student(int index);
int get_student_count(void);

void add_student(void);
void query_student(void);
void modify_student(void);
void delete_student(void);
void list_students(void);
int pick_student_by_search(const char *scene_title);
void print_student_brief(int index, int serial);
void student_menu(void);

#endif
