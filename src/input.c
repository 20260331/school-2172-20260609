#include "input.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void trim_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

void consume_remaining_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void handle_input_eof(void) {
    printf("\n输入结束，系统退出。\n");
    exit(0);
}

void print_operation_cancelled(void) {
    printf("已取消当前操作，返回上一级菜单。\n");
}

InputStatus read_line_ex(const char *prompt, char *buf, int size, int allow_cancel) {
    size_t len;

    if (size <= 1) {
        return INPUT_INVALID;
    }

    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        return INPUT_EOF;
    }

    len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        consume_remaining_line();
    }

    trim_newline(buf);

    if (allow_cancel && strcmp(buf, "/q") == 0) {
        return INPUT_CANCEL;
    }

    if (buf[0] == '\0') {
        return INPUT_INVALID;
    }

    return INPUT_OK;
}

InputStatus read_int_ex(const char *prompt, int *out, int allow_cancel) {
    char buf[128];
    char *end = NULL;
    long value;
    InputStatus status;

    status = read_line_ex(prompt, buf, (int)sizeof(buf), allow_cancel);
    if (status != INPUT_OK) {
        return status;
    }

    errno = 0;
    value = strtol(buf, &end, 10);
    if (errno != 0 || end == buf || *end != '\0') {
        return INPUT_INVALID;
    }

    *out = (int)value;
    return INPUT_OK;
}

InputStatus read_double_ex(const char *prompt, double *out, int allow_cancel) {
    char buf[128];
    char *end = NULL;
    double value;
    InputStatus status;

    status = read_line_ex(prompt, buf, (int)sizeof(buf), allow_cancel);
    if (status != INPUT_OK) {
        return status;
    }

    errno = 0;
    value = strtod(buf, &end);
    if (errno != 0 || end == buf || *end != '\0') {
        return INPUT_INVALID;
    }

    *out = value;
    return INPUT_OK;
}
