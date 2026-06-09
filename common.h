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

extern Student students[MAX_STUDENTS];
extern Course courses[MAX_COURSES];
extern Enrollment enrollments[MAX_ENROLLMENTS];

extern int student_count;
extern int course_count;
extern int enrollment_count;

void trim_newline(char *s);
InputStatus read_line_ex(const char *prompt, char *buf, int size, int allow_cancel);
InputStatus read_int_ex(const char *prompt, int *out, int allow_cancel);
InputStatus read_double_ex(const char *prompt, double *out, int allow_cancel);
int is_valid_score(double score);
int is_valid_id(const char *s);
int is_non_blank_text(const char *s);
int is_valid_gender(const char *s);
int is_valid_plain_text(const char *s);

void handle_input_eof(void);
void print_operation_cancelled(void);
int contains_substr(const char *text, const char *kw);

int prompt_validated_id(const char *label, char *out, int size);
int prompt_plain_text(const char *label, char *out, int size);
int prompt_gender(const char *label, char *out, int size);
int prompt_positive_int(const char *label, int *out);
int prompt_positive_double(const char *label, double *out);
int prompt_score(const char *label, double *out);
int confirm_yes_no(const char *label);

#endif
