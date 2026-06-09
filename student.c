#include <stdio.h>
#include <string.h>
#include "student.h"
#include "ui.h"
#include "utils.h"
#include "enrollment.h"

static Student students[MAX_STUDENTS];
static int student_count = 0;

static void remove_student_at(int index);
static int student_field_match(const Student *s, int field, MatchMode mode,
                               const char *keyword);

int find_student_index(const char *id) {
    int i;
    for (i = 0; i < student_count; i++) {
        if (strcmp(students[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

const Student *get_student(int index) {
    if (index < 0 || index >= student_count) {
        return NULL;
    }
    return &students[index];
}

int get_student_count(void) {
    return student_count;
}

static void remove_student_at(int index) {
    int i;
    for (i = index; i < student_count - 1; i++) {
        students[i] = students[i + 1];
    }
    if (student_count > 0) {
        student_count--;
    }
}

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

void print_student_brief(int index, int serial) {
    printf("%d. 学号:%s 姓名:%s 性别:%s 专业:%s\n", serial, students[index].id,
           students[index].name, students[index].gender, students[index].major);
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

void add_student(void) {
    Student s;

    if (student_count >= MAX_STUDENTS) {
        printf("学生数量已达上限，无法继续添加。\n");
        return;
    }

    if (!prompt_validated_id("请输入学号", s.id, ID_LEN)) {
        return;
    }
    if (find_student_index(s.id) >= 0) {
        printf("学号已存在，添加失败。\n");
        return;
    }

    if (!prompt_plain_text("请输入姓名", s.name, NAME_LEN)) {
        return;
    }
    if (!prompt_gender("请输入性别", s.gender, GENDER_LEN)) {
        return;
    }
    if (!prompt_plain_text("请输入专业", s.major, MAJOR_LEN)) {
        return;
    }

    students[student_count++] = s;
    printf("添加学生成功。\n");
}

void query_student(void) {
    int idx = pick_student_by_search("查询学生");

    if (idx < 0) {
        return;
    }

    printf("学号: %s\n", students[idx].id);
    printf("姓名: %s\n", students[idx].name);
    printf("性别: %s\n", students[idx].gender);
    printf("专业: %s\n", students[idx].major);
}

void modify_student(void) {
    int idx = pick_student_by_search("修改学生");
    Student temp;

    if (idx < 0) {
        return;
    }

    temp = students[idx];

    if (!prompt_plain_text("请输入新姓名", temp.name, NAME_LEN)) {
        return;
    }
    if (!prompt_gender("请输入新性别", temp.gender, GENDER_LEN)) {
        return;
    }
    if (!prompt_plain_text("请输入新专业", temp.major, MAJOR_LEN)) {
        return;
    }

    students[idx] = temp;
    printf("修改学生信息成功。\n");
}

void delete_student(void) {
    int idx = pick_student_by_search("删除学生");
    char target_id[ID_LEN];

    if (idx < 0) {
        return;
    }

    snprintf(target_id, sizeof(target_id), "%s", students[idx].id);
    print_student_brief(idx, 1);

    if (!confirm_yes_no("确认删除该学生及其选课记录吗？(y/n，/q 取消): ")) {
        printf("已取消删除操作。\n");
        return;
    }

    delete_enrollments_by_student(target_id);
    remove_student_at(idx);
    printf("删除学生成功（已级联删除其选课记录）。\n");
}

void list_students(void) {
    int i;

    if (student_count == 0) {
        printf("当前没有学生信息。\n");
        return;
    }

    printf("\n==== 学生列表 ====\n");
    for (i = 0; i < student_count; i++) {
        print_student_brief(i, i + 1);
    }
}

void student_menu(void) {
    int choice;
    InputStatus status;

    while (1) {
        printf("\n===== 学生信息管理 =====\n");
        printf("1. 添加学生\n");
        printf("2. 查询学生\n");
        printf("3. 修改学生\n");
        printf("4. 删除学生\n");
        printf("5. 查看所有学生\n");
        printf("0. 返回上一级\n");

        status = read_int_ex("请选择操作（输入 /q 返回）: ", &choice, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            return;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入整数选项。\n");
            continue;
        }

        switch (choice) {
        case 1:
            add_student();
            break;
        case 2:
            query_student();
            break;
        case 3:
            modify_student();
            break;
        case 4:
            delete_student();
            break;
        case 5:
            list_students();
            break;
        case 0:
            return;
        default:
            printf("无效选项，请重新输入。\n");
            break;
        }
    }
}
