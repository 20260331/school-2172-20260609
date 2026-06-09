#ifndef UTILS_H
#define UTILS_H

#include "common.h"

void trim_newline(char *s);
InputStatus read_line_ex(const char *prompt, char *buf, int size, int allow_cancel);
InputStatus read_int_ex(const char *prompt, int *out, int allow_cancel);
InputStatus read_double_ex(const char *prompt, double *out, int allow_cancel);
int is_valid_score(double score);
int is_valid_id(const char *s);
int is_non_blank_text(const char *s);
int is_valid_gender(const char *s);
int is_valid_plain_text(const char *s);
int contains_substr(const char *text, const char *kw);
void handle_input_eof(void);
void print_operation_cancelled(void);

#endif
