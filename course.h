#ifndef COURSE_H
#define COURSE_H

#include "common.h"

int find_course_index(const char *id);
Course *get_course(int index);
int get_course_count(void);

void add_course(void);
void query_course(void);
void modify_course(void);
void delete_course(void);
void list_courses(void);
int pick_course_by_search(const char *scene_title);
void print_course_brief(int index, int serial);
void course_menu(void);

#endif
