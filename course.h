#ifndef COURSE_H
#define COURSE_H

#include "common.h"

extern Course courses[];
extern int course_count;

int find_course_index(const char *id);
void add_course(void);
void query_course(void);
void modify_course(void);
void delete_course(void);
void list_courses(void);
int pick_course_by_search(const char *scene_title);

#endif
