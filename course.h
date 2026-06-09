#ifndef COURSE_H
#define COURSE_H

#include "common.h"

int find_course_index(const char *id);
int pick_course_by_search(const char *scene_title);
void print_course_brief(int index, int serial);

void add_course(void);
void query_course(void);
void modify_course(void);
void delete_course(void);
void list_courses(void);
void course_menu(void);

#endif
