#include "prompt.h"

#include <stdio.h>
#include <string.h>

#include "input.h"
#include "validate.h"

int prompt_validated_id(const char *label, char *out, int size) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（输入 /q 取消）: ", label);
    while (1) {
        status = read_line_ex(prompt, out, size, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入不能为空，请重试。\n");
            continue;
        }
        if (!is_valid_id(out)) {
            printf("编号格式无效，仅允许字母、数字、下划线、短横线。\n");
            continue;
        }
        return 1;
    }
}

int prompt_plain_text(const char *label, char *out, int size) {
    char prompt[160];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（仅中文/英文和空格，输入 /q 取消）: ", label);
    while (1) {
        status = read_line_ex(prompt, out, size, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入不能为空，请重试。\n");
            continue;
        }
        if (!is_valid_plain_text(out)) {
            printf("输入无效，不能包含数字或特殊符号，仅支持中文/英文和空格。\n");
            continue;
        }
        return 1;
    }
}

int prompt_gender(const char *label, char *out, int size) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（男/女/其他，输入 /q 取消）: ", label);
    while (1) {
        status = read_line_ex(prompt, out, size, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入不能为空，请重试。\n");
            continue;
        }
        if (!is_valid_gender(out)) {
            printf("性别输入无效，仅支持：男、女、其他。\n");
            continue;
        }
        return 1;
    }
}

int prompt_positive_int(const char *label, int *out) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（输入 /q 取消）: ", label);
    while (1) {
        status = read_int_ex(prompt, out, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入整数。\n");
            continue;
        }
        if (*out <= 0) {
            printf("输入无效，请输入大于0的整数。\n");
            continue;
        }
        if (*out > 100) {
            printf("输入无效，数值不能超过100。\n");
            continue;
        }
        return 1;
    }
}

int prompt_positive_double(const char *label, double *out) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（输入 /q 取消）: ", label);
    while (1) {
        status = read_double_ex(prompt, out, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入数字。\n");
            continue;
        }
        if (*out <= 0) {
            printf("输入无效，请输入大于0的数字。\n");
            continue;
        }
        if (*out > 100.0) {
            printf("输入无效，数值不能超过100。\n");
            continue;
        }
        return 1;
    }
}

int prompt_score(const char *label, double *out) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（0-100，输入 /q 取消）: ", label);
    while (1) {
        status = read_double_ex(prompt, out, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入数字。\n");
            continue;
        }
        if (!is_valid_score(*out)) {
            printf("成绩无效，请输入0到100之间的数字。\n");
            continue;
        }
        return 1;
    }
}

int confirm_yes_no(const char *label) {
    char input[16];
    InputStatus status;

    while (1) {
        status = read_line_ex(label, input, (int)sizeof(input), 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("请输入 y 或 n。\n");
            continue;
        }

        if (strcmp(input, "y") == 0 || strcmp(input, "Y") == 0 ||
            strcmp(input, "yes") == 0 || strcmp(input, "YES") == 0 ||
            strcmp(input, "是") == 0) {
            return 1;
        }

        if (strcmp(input, "n") == 0 || strcmp(input, "N") == 0 ||
            strcmp(input, "no") == 0 || strcmp(input, "NO") == 0 ||
            strcmp(input, "否") == 0) {
            return 0;
        }

        printf("输入无效，请输入 y 或 n。\n");
    }
}
