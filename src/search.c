#include "search.h"

#include <stdio.h>
#include <string.h>

#include "input.h"
#include "storage.h"
#include "types.h"
#include "validate.h"

static int student_field_match(const Student *s, int field, MatchMode mode,
                               const char *keyword) {
    const char *target = "";

    if (field == 1) {
        target = s->id;
    } else if (field == 2) {
        target = s->name;
    } else if (field == 3) {
        target = s->gender;
    } else if (field == 4) {
        target = s->major;
    }

    if (mode == MATCH_EXACT) {
        return strcmp(target, keyword) == 0;
    }
    return contains_substr(target, keyword);
}

static int course_field_match(const Course *c, int field, MatchMode mode,
                              const char *keyword) {
    const char *target = "";

    if (field == 1) {
        target = c->id;
    } else if (field == 2) {
        target = c->name;
    }

    if (mode == MATCH_EXACT) {
        return strcmp(target, keyword) == 0;
    }
    return contains_substr(target, keyword);
}

void print_student_brief(int index, int serial) {
    printf("%d. 学号:%s 姓名:%s 性别:%s 专业:%s\n", serial, students[index].id,
           students[index].name, students[index].gender, students[index].major);
}

void print_course_brief(int index, int serial) {
    printf("%d. 课程号:%s 课程名:%s 学分:%.2f 容量:%d 已选:%d\n", serial,
           courses[index].id, courses[index].name, courses[index].credit,
           courses[index].capacity, courses[index].selected_count);
}

int pick_student_by_search(const char *scene_title) {
    int field;
    int mode;
    int i;
    int result_count;
    int results[MAX_STUDENTS];
    int pick;
    char keyword[NAME_LEN];
    InputStatus status;

    if (student_count == 0) {
        printf("当前没有学生信息。\n");
        return -1;
    }

    while (1) {
        printf("\n[%s] 请选择查询字段\n", scene_title);
        printf("1. 学号\n");
        printf("2. 姓名\n");
        printf("3. 性别\n");
        printf("4. 专业\n");
        printf("0. 取消\n");
        status = read_int_ex("请选择字段（输入 /q 取消）: ", &field, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL || field == 0) {
            print_operation_cancelled();
            return -1;
        }
        if (status == INPUT_INVALID || field < 1 || field > 4) {
            printf("选项无效，请重新输入。\n");
            continue;
        }

        printf("1. 精确匹配\n");
        printf("2. 包含匹配\n");
        printf("0. 取消\n");
        status = read_int_ex("请选择匹配方式（输入 /q 取消）: ", &mode, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL || mode == 0) {
            print_operation_cancelled();
            return -1;
        }
        if (status == INPUT_INVALID || (mode != MATCH_EXACT && mode != MATCH_CONTAINS)) {
            printf("选项无效，请重新输入。\n");
            continue;
        }

        status = read_line_ex("请输入关键字（输入 /q 取消）: ", keyword,
                              (int)sizeof(keyword), 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return -1;
        }
        if (status == INPUT_INVALID || !is_non_blank_text(keyword)) {
            printf("关键字不能为空白，请重试。\n");
            continue;
        }

        result_count = 0;
        for (i = 0; i < student_count; i++) {
            if (student_field_match(&students[i], field, (MatchMode)mode, keyword)) {
                results[result_count++] = i;
            }
        }

        if (result_count == 0) {
            printf("未找到匹配学生，请重试。\n");
            continue;
        }

        printf("\n匹配到 %d 条学生记录：\n", result_count);
        for (i = 0; i < result_count; i++) {
            print_student_brief(results[i], i + 1);
        }

        if (result_count == 1) {
            printf("已自动选择唯一匹配学生。\n");
            return results[0];
        }

        while (1) {
            status = read_int_ex("请选择序号（0 或 /q 取消）: ", &pick, 1);
            if (status == INPUT_EOF) {
                handle_input_eof();
            }
            if (status == INPUT_CANCEL || pick == 0) {
                print_operation_cancelled();
                return -1;
            }
            if (status == INPUT_INVALID || pick < 1 || pick > result_count) {
                printf("序号无效，请重新输入。\n");
                continue;
            }
            return results[pick - 1];
        }
    }
}

int pick_course_by_search(const char *scene_title) {
    int field;
    int mode;
    int i;
    int result_count;
    int results[MAX_COURSES];
    int pick;
    char keyword[NAME_LEN];
    InputStatus status;

    if (course_count == 0) {
        printf("当前没有课程信息。\n");
        return -1;
    }

    while (1) {
        printf("\n[%s] 请选择查询字段\n", scene_title);
        printf("1. 课程号\n");
        printf("2. 课程名\n");
        printf("0. 取消\n");
        status = read_int_ex("请选择字段（输入 /q 取消）: ", &field, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL || field == 0) {
            print_operation_cancelled();
            return -1;
        }
        if (status == INPUT_INVALID || field < 1 || field > 2) {
            printf("选项无效，请重新输入。\n");
            continue;
        }

        printf("1. 精确匹配\n");
        printf("2. 包含匹配\n");
        printf("0. 取消\n");
        status = read_int_ex("请选择匹配方式（输入 /q 取消）: ", &mode, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL || mode == 0) {
            print_operation_cancelled();
            return -1;
        }
        if (status == INPUT_INVALID || (mode != MATCH_EXACT && mode != MATCH_CONTAINS)) {
            printf("选项无效，请重新输入。\n");
            continue;
        }

        status = read_line_ex("请输入关键字（输入 /q 取消）: ", keyword,
                              (int)sizeof(keyword), 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return -1;
        }
        if (status == INPUT_INVALID || !is_non_blank_text(keyword)) {
            printf("关键字不能为空白，请重试。\n");
            continue;
        }

        result_count = 0;
        for (i = 0; i < course_count; i++) {
            if (course_field_match(&courses[i], field, (MatchMode)mode, keyword)) {
                results[result_count++] = i;
            }
        }

        if (result_count == 0) {
            printf("未找到匹配课程，请重试。\n");
            continue;
        }

        printf("\n匹配到 %d 条课程记录：\n", result_count);
        for (i = 0; i < result_count; i++) {
            print_course_brief(results[i], i + 1);
        }

        if (result_count == 1) {
            printf("已自动选择唯一匹配课程。\n");
            return results[0];
        }

        while (1) {
            status = read_int_ex("请选择序号（0 或 /q 取消）: ", &pick, 1);
            if (status == INPUT_EOF) {
                handle_input_eof();
            }
            if (status == INPUT_CANCEL || pick == 0) {
                print_operation_cancelled();
                return -1;
            }
            if (status == INPUT_INVALID || pick < 1 || pick > result_count) {
                printf("序号无效，请重新输入。\n");
                continue;
            }
            return results[pick - 1];
        }
    }
}
