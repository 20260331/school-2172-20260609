#include "score.h"

#include <stdio.h>
#include <string.h>

#include "prompt.h"
#include "storage.h"
#include "types.h"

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
                printf("课程号:%s 课程名:%s ", courses[cidx].id, courses[cidx].name);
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
