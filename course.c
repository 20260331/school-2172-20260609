#include <stdio.h>
#include <string.h>
#include "course.h"
#include "ui.h"
#include "utils.h"
#include "enrollment.h"

static Course courses[MAX_COURSES];
static int course_count = 0;

static void remove_course_at(int index);
static int course_field_match(const Course *c, int field, MatchMode mode,
                              const char *keyword);

int find_course_index(const char *id) {
    int i;
    for (i = 0; i < course_count; i++) {
        if (strcmp(courses[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Course *get_course(int index) {
    if (index < 0 || index >= course_count) {
        return NULL;
    }
    return &courses[index];
}

int get_course_count(void) {
    return course_count;
}

static void remove_course_at(int index) {
    int i;
    for (i = index; i < course_count - 1; i++) {
        courses[i] = courses[i + 1];
    }
    if (course_count > 0) {
        course_count--;
    }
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

void print_course_brief(int index, int serial) {
    printf("%d. 课程号:%s 课程名:%s 学分:%.2f 容量:%d 已选:%d\n", serial,
           courses[index].id, courses[index].name, courses[index].credit,
           courses[index].capacity, courses[index].selected_count);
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

void add_course(void) {
    Course c;

    if (course_count >= MAX_COURSES) {
        printf("课程数量已达上限，无法继续添加。\n");
        return;
    }

    if (!prompt_validated_id("请输入课程号", c.id, ID_LEN)) {
        return;
    }
    if (find_course_index(c.id) >= 0) {
        printf("课程号已存在，添加失败。\n");
        return;
    }

    if (!prompt_plain_text("请输入课程名", c.name, NAME_LEN)) {
        return;
    }
    if (!prompt_positive_double("请输入学分(大于0)", &c.credit)) {
        return;
    }
    if (!prompt_positive_int("请输入容量(大于0)", &c.capacity)) {
        return;
    }

    c.selected_count = 0;
    courses[course_count++] = c;
    printf("添加课程成功。\n");
}

void query_course(void) {
    int idx = pick_course_by_search("查询课程");

    if (idx < 0) {
        return;
    }

    printf("课程号: %s\n", courses[idx].id);
    printf("课程名: %s\n", courses[idx].name);
    printf("学分: %.2f\n", courses[idx].credit);
    printf("容量: %d\n", courses[idx].capacity);
    printf("已选人数: %d\n", courses[idx].selected_count);
}

void modify_course(void) {
    int idx = pick_course_by_search("修改课程");
    Course temp;

    if (idx < 0) {
        return;
    }

    temp = courses[idx];

    if (!prompt_plain_text("请输入新课程名", temp.name, NAME_LEN)) {
        return;
    }
    if (!prompt_positive_double("请输入新学分(大于0)", &temp.credit)) {
        return;
    }

    while (1) {
        int new_capacity;
        if (!prompt_positive_int("请输入新容量", &new_capacity)) {
            return;
        }
        if (new_capacity < temp.selected_count) {
            printf("容量不得小于已选人数(%d)。\n", temp.selected_count);
            continue;
        }
        temp.capacity = new_capacity;
        break;
    }

    courses[idx] = temp;
    printf("修改课程信息成功。\n");
}

void delete_course(void) {
    int idx = pick_course_by_search("删除课程");
    char target_id[ID_LEN];

    if (idx < 0) {
        return;
    }

    snprintf(target_id, sizeof(target_id), "%s", courses[idx].id);
    print_course_brief(idx, 1);

    if (!confirm_yes_no("确认删除该课程及关联选课记录吗？(y/n，/q 取消): ")) {
        printf("已取消删除操作。\n");
        return;
    }

    delete_enrollments_by_course(target_id);
    remove_course_at(idx);
    printf("删除课程成功（已级联删除相关选课记录）。\n");
}

void list_courses(void) {
    int i;

    if (course_count == 0) {
        printf("当前没有课程信息。\n");
        return;
    }

    printf("\n==== 课程列表 ====\n");
    for (i = 0; i < course_count; i++) {
        print_course_brief(i, i + 1);
    }
}

void course_menu(void) {
    int choice;
    InputStatus status;

    while (1) {
        printf("\n===== 课程信息管理 =====\n");
        printf("1. 添加课程\n");
        printf("2. 查询课程\n");
        printf("3. 修改课程\n");
        printf("4. 删除课程\n");
        printf("5. 查看所有课程\n");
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
            add_course();
            break;
        case 2:
            query_course();
            break;
        case 3:
            modify_course();
            break;
        case 4:
            delete_course();
            break;
        case 5:
            list_courses();
            break;
        case 0:
            return;
        default:
            printf("无效选项，请重新输入。\n");
            break;
        }
    }
}
