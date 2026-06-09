#ifndef COMMON_H
#define COMMON_H

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 500
#define MAX_COURSES 500
#define MAX_ENROLLMENTS 5000
#define ID_LEN 20
#define NAME_LEN 64
#define GENDER_LEN 16
#define MAJOR_LEN 64

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    char gender[GENDER_LEN];
    char major[MAJOR_LEN];
} Student;

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    double credit;
    int capacity;
    int selected_count;
} Course;

typedef struct {
    char student_id[ID_LEN];
    char course_id[ID_LEN];
    int has_score;
    double score;
} Enrollment;

typedef enum { INPUT_OK, INPUT_CANCEL, INPUT_EOF, INPUT_INVALID } InputStatus;
typedef enum { MATCH_EXACT = 1, MATCH_CONTAINS = 2 } MatchMode;

static inline int contains_substr(const char *text, const char *kw) {
    return strstr(text, kw) != NULL;
}

#endif
