#include <stdio.h>
#include "common.h"
#include "utils.h"
#include "student.h"
#include "course.h"
#include "enrollment.h"

static void main_menu(void);

static void main_menu(void) {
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
