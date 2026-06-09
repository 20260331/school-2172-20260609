#include <stdio.h>
#include <string.h>
#include "enrollment.h"
#include "student.h"
#include "course.h"
#include "ui.h"
#include "utils.h"

static Enrollment enrollments[MAX_ENROLLMENTS];
static int enrollment_count = 0;

static void remove_enrollment_at(int index);

int find_enrollment_index(const char *student_id, const char *course_id) {
    int i;
    for (i = 0; i < enrollment_count; i++) {
        if (strcmp(enrollments[i].student_id, student_id) == 0 &&
            strcmp(enrollments[i].course_id, course_id) == 0) {
            return i;
        }
    }
    return -1;
}

static void remove_enrollment_at(int index) {
    int i;
    for (i = index; i < enrollment_count - 1; i++) {
        enrollments[i] = enrollments[i + 1];
    }
    if (enrollment_count > 0) {
        enrollment_count--;
    }
}

void delete_enrollments_by_student(const char *student_id) {
    int i = 0;
    while (i < enrollment_count) {
        if (strcmp(enrollments[i].student_id, student_id) == 0) {
            int cidx = find_course_index(enrollments[i].course_id);
            if (cidx >= 0) {
                Course *c = get_course(cidx);
                if (c->selected_count > 0) {
                    c->selected_count--;
                }
            }
            remove_enrollment_at(i);
        } else {
            i++;
        }
    }
}

void delete_enrollments_by_course(const char *course_id) {
    int i = 0;
    while (i < enrollment_count) {
        if (strcmp(enrollments[i].course_id, course_id) == 0) {
            remove_enrollment_at(i);
        } else {
            i++;
        }
    }
}

void enroll_course(void) {
    char student_id[ID_LEN];
    char course_id[ID_LEN];
    int sidx;
    int cidx;

    if (enrollment_count >= MAX_ENROLLMENTS) {
        printf("选课记录已达上限，无法继续选课。\n");
        return;
    }

    if (!prompt_validated_id("请输入学号", student_id, ID_LEN)) {
        return;
    }
    if (!prompt_validated_id("请输入课程号", course_id, ID_LEN)) {
        return;
    }

    sidx = find_student_index(student_id);
    if (sidx < 0) {
        printf("学生不存在，无法选课。\n");
        return;
    }

    cidx = find_course_index(course_id);
    if (cidx < 0) {
        printf("课程不存在，无法选课。\n");
        return;
    }

    if (find_enrollment_index(student_id, course_id) >= 0) {
        printf("该学生已选该课程，请勿重复选课。\n");
        return;
    }

    Course *c = get_course(cidx);
    if (c->selected_count >= c->capacity) {
        printf("课程容量已满，选课失败。\n");
        return;
    }

    snprintf(enrollments[enrollment_count].student_id, ID_LEN, "%s", student_id);
    snprintf(enrollments[enrollment_count].course_id, ID_LEN, "%s", course_id);
    enrollments[enrollment_count].has_score = 0;
    enrollments[enrollment_count].score = 0.0;

    enrollment_count++;
    c->selected_count++;
    printf("选课成功。\n");
}

void drop_course(void) {
    char student_id[ID_LEN];
    char course_id[ID_LEN];
    int eidx;
    int cidx;

    if (!prompt_validated_id("请输入学号", student_id, ID_LEN)) {
        return;
    }
    if (!prompt_validated_id("请输入课程号", course_id, ID_LEN)) {
        return;
    }

    eidx = find_enrollment_index(student_id, course_id);
    if (eidx < 0) {
        printf("未找到该选课记录，退课失败。\n");
        return;
    }

    cidx = find_course_index(course_id);
    if (cidx >= 0) {
        Course *c = get_course(cidx);
        if (c->selected_count > 0) {
            c->selected_count--;
        }
    }

    remove_enrollment_at(eidx);
    printf("退课成功。\n");
}

void list_student_courses(void) {
    char student_id[ID_LEN];
    int i;
    int found = 0;

    if (!prompt_validated_id("请输入学号", student_id, ID_LEN)) {
        return;
    }

    if (find_student_index(student_id) < 0) {
        printf("学生不存在。\n");
        return;
    }

    printf("\n==== 已选课程列表 ====\n");
    for (i = 0; i < enrollment_count; i++) {
        if (strcmp(enrollments[i].student_id, student_id) == 0) {
            int cidx = find_course_index(enrollments[i].course_id);
            found = 1;
            if (cidx >= 0) {
                Course *c = get_course(cidx);
                printf("课程号:%s 课程名:%s 学分:%.2f ", c->id,
                       c->name, c->credit);
            } else {
                printf("课程号:%s 课程名:已删除 ", enrollments[i].course_id);
            }

            if (enrollments[i].has_score) {
                printf("成绩:%.2f\n", enrollments[i].score);
            } else {
                printf("成绩:未录入\n");
            }
        }
    }

    if (!found) {
        printf("当前没有已选课程。\n");
    }
}

void input_score(void) {
    char student_id[ID_LEN];
    char course_id[ID_LEN];
    int eidx;
    double score;

    if (!prompt_validated_id("请输入学号", student_id, ID_LEN)) {
        return;
    }
    if (!prompt_validated_id("请输入课程号", course_id, ID_LEN)) {
        return;
    }

    eidx = find_enrollment_index(student_id, course_id);
    if (eidx < 0) {
        printf("未找到对应选课记录，无法录入成绩。\n");
        return;
    }

    if (!prompt_score("请输入成绩", &score)) {
        return;
    }

    enrollments[eidx].has_score = 1;
    enrollments[eidx].score = score;
    printf("成绩录入成功。\n");
}

void query_scores(void) {
    char student_id[ID_LEN];
    int i;
    int found = 0;

    if (!prompt_validated_id("请输入学号", student_id, ID_LEN)) {
        return;
    }

    if (find_student_index(student_id) < 0) {
        printf("学生不存在。\n");
        return;
    }

    printf("\n==== 成绩查询结果 ====\n");
    for (i = 0; i < enrollment_count; i++) {
        if (strcmp(enrollments[i].student_id, student_id) == 0) {
            int cidx = find_course_index(enrollments[i].course_id);
            found = 1;
            if (cidx >= 0) {
                Course *c = get_course(cidx);
                printf("课程号:%s 课程名:%s ", c->id, c->name);
            } else {
                printf("课程号:%s 课程名:已删除 ", enrollments[i].course_id);
            }

            if (enrollments[i].has_score) {
                printf("成绩:%.2f\n", enrollments[i].score);
            } else {
                printf("成绩:未录入\n");
            }
        }
    }

    if (!found) {
        printf("当前没有可查询的成绩记录。\n");
    }
}

void enrollment_menu(void) {
    int choice;
    InputStatus status;

    while (1) {
        printf("\n===== 选课操作 =====\n");
        printf("1. 学生选课\n");
        printf("2. 学生退课\n");
        printf("3. 查询学生已选课程\n");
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
            enroll_course();
            break;
        case 2:
            drop_course();
            break;
        case 3:
            list_student_courses();
            break;
        case 0:
            return;
        default:
            printf("无效选项，请重新输入。\n");
            break;
        }
    }
}

void score_menu(void) {
    int choice;
    InputStatus status;

    while (1) {
        printf("\n===== 成绩管理 =====\n");
        printf("1. 录入成绩\n");
        printf("2. 查询成绩\n");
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
            input_score();
            break;
        case 2:
            query_scores();
            break;
        case 0:
            return;
        default:
            printf("无效选项，请重新输入。\n");
            break;
        }
    }
}
