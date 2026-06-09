#include "enrollment.h"
#include "input.h"
#include "student.h"
#include "course.h"

Enrollment enrollments[MAX_ENROLLMENTS];
int enrollment_count = 0;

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
            if (cidx >= 0 && courses[cidx].selected_count > 0) {
                courses[cidx].selected_count--;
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

    if (courses[cidx].selected_count >= courses[cidx].capacity) {
        printf("课程容量已满，选课失败。\n");
        return;
    }

    snprintf(enrollments[enrollment_count].student_id, ID_LEN, "%s", student_id);
    snprintf(enrollments[enrollment_count].course_id, ID_LEN, "%s", course_id);
    enrollments[enrollment_count].has_score = 0;
    enrollments[enrollment_count].score = 0.0;

    enrollment_count++;
    courses[cidx].selected_count++;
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
    if (cidx >= 0 && courses[cidx].selected_count > 0) {
        courses[cidx].selected_count--;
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
                printf("课程号:%s 课程名:%s 学分:%.2f ", courses[cidx].id,
                       courses[cidx].name, courses[cidx].credit);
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
