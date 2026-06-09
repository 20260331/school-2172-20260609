#ifndef COURSE_INPUT_H
#define COURSE_INPUT_H

#include "types.h"

void trim_newline(char *s);
void consume_remaining_line(void);
void handle_input_eof(void);
void print_operation_cancelled(void);

InputStatus read_line_ex(const char *prompt, char *buf, int size, int allow_cancel);
InputStatus read_int_ex(const char *prompt, int *out, int allow_cancel);
InputStatus read_double_ex(const char *prompt, double *out, int allow_cancel);

#endif
