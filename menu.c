#include "menu.h"
#include "input.h"
#include "student.h"
#include "course.h"
#include "enrollment.h"
#include "score.h"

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

void main_menu(void) {
    int choice;
    InputStatus status;

    while (1) {
        printf("\n========== 选课系统 ==========\n");
        printf("1. 学生信息管理\n");
        printf("2. 课程信息管理\n");
        printf("3. 选课操作\n");
        printf("4. 成绩管理\n");
        printf("0. 退出系统\n");

        status = read_int_ex("请选择功能模块（输入 /q 退出）: ", &choice, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            printf("感谢使用选课系统，再见！\n");
            return;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入整数选项。\n");
            continue;
        }

        switch (choice) {
        case 1:
            student_menu();
            break;
        case 2:
            course_menu();
            break;
        case 3:
            enrollment_menu();
            break;
        case 4:
            score_menu();
            break;
        case 0:
            printf("感谢使用选课系统，再见！\n");
            return;
        default:
            printf("无效选项，请重新输入。\n");
            break;
        }
    }
}

int main(void) {
    printf("欢迎使用学生选课管理系统。\n");
    main_menu();
    return 0;
}
