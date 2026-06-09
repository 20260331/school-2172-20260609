#include "student.h"

#include <stdio.h>
#include <string.h>

#include "prompt.h"
#include "search.h"
#include "storage.h"
#include "types.h"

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
