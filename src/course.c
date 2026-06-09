#include "course.h"

#include <stdio.h>
#include <string.h>

#include "prompt.h"
#include "search.h"
#include "storage.h"
#include "types.h"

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
