#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 500
#define MAX_COURSES 500
#define MAX_ENROLLMENTS 5000
#define ID_LEN 20
#define NAME_LEN 64
#define GENDER_LEN 16
#define MAJOR_LEN 64

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    char gender[GENDER_LEN];
    char major[MAJOR_LEN];
} Student;

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    double credit;
    int capacity;
    int selected_count;
} Course;

typedef struct {
    char student_id[ID_LEN];
    char course_id[ID_LEN];
    int has_score;
    double score;
} Enrollment;

typedef enum { INPUT_OK, INPUT_CANCEL, INPUT_EOF, INPUT_INVALID } InputStatus;
typedef enum { MATCH_EXACT = 1, MATCH_CONTAINS = 2 } MatchMode;

static Student students[MAX_STUDENTS];
static Course courses[MAX_COURSES];
static Enrollment enrollments[MAX_ENROLLMENTS];

static int student_count = 0;
static int course_count = 0;
static int enrollment_count = 0;

void trim_newline(char *s);
InputStatus read_line_ex(const char *prompt, char *buf, int size, int allow_cancel);
InputStatus read_int_ex(const char *prompt, int *out, int allow_cancel);
InputStatus read_double_ex(const char *prompt, double *out, int allow_cancel);
int is_valid_score(double score);
int is_valid_id(const char *s);
int is_non_blank_text(const char *s);
int is_valid_gender(const char *s);
int is_valid_plain_text(const char *s);

int find_student_index(const char *id);
int find_course_index(const char *id);
int find_enrollment_index(const char *student_id, const char *course_id);

void add_student(void);
void query_student(void);
void modify_student(void);
void delete_student(void);
void list_students(void);

void add_course(void);
void query_course(void);
void modify_course(void);
void delete_course(void);
void list_courses(void);

void enroll_course(void);
void drop_course(void);
void list_student_courses(void);

void input_score(void);
void query_scores(void);

int pick_student_by_search(const char *scene_title);
int pick_course_by_search(const char *scene_title);

void student_menu(void);
void course_menu(void);
void enrollment_menu(void);
void score_menu(void);
void main_menu(void);

static void remove_student_at(int index);
static void remove_course_at(int index);
static void remove_enrollment_at(int index);
static void delete_enrollments_by_student(const char *student_id);
static void delete_enrollments_by_course(const char *course_id);
static void consume_remaining_line(void);
static void handle_input_eof(void);
static void print_operation_cancelled(void);
static int contains_substr(const char *text, const char *kw);
static int student_field_match(const Student *s, int field, MatchMode mode,
                               const char *keyword);
static int course_field_match(const Course *c, int field, MatchMode mode,
                              const char *keyword);
static void print_student_brief(int index, int serial);
static void print_course_brief(int index, int serial);
static int prompt_validated_id(const char *label, char *out, int size);
static int prompt_plain_text(const char *label, char *out, int size);
static int prompt_gender(const char *label, char *out, int size);
static int prompt_positive_int(const char *label, int *out);
static int prompt_positive_double(const char *label, double *out);
static int prompt_score(const char *label, double *out);
static int confirm_yes_no(const char *label);
static int utf8_next_codepoint(const unsigned char *s, unsigned int *cp, int *len);

void trim_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

static void consume_remaining_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void handle_input_eof(void) {
    printf("\n输入结束，系统退出。\n");
    exit(0);
}

static void print_operation_cancelled(void) {
    printf("已取消当前操作，返回上一级菜单。\n");
}

InputStatus read_line_ex(const char *prompt, char *buf, int size, int allow_cancel) {
    size_t len;

    if (size <= 1) {
        return INPUT_INVALID;
    }

    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        return INPUT_EOF;
    }

    len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        consume_remaining_line();
    }

    trim_newline(buf);

    if (allow_cancel && strcmp(buf, "/q") == 0) {
        return INPUT_CANCEL;
    }

    if (buf[0] == '\0') {
        return INPUT_INVALID;
    }

    return INPUT_OK;
}

InputStatus read_int_ex(const char *prompt, int *out, int allow_cancel) {
    char buf[128];
    char *end = NULL;
    long value;
    InputStatus status;

    status = read_line_ex(prompt, buf, (int)sizeof(buf), allow_cancel);
    if (status != INPUT_OK) {
        return status;
    }

    errno = 0;
    value = strtol(buf, &end, 10);
    if (errno != 0 || end == buf || *end != '\0') {
        return INPUT_INVALID;
    }

    *out = (int)value;
    return INPUT_OK;
}

InputStatus read_double_ex(const char *prompt, double *out, int allow_cancel) {
    char buf[128];
    char *end = NULL;
    double value;
    InputStatus status;

    status = read_line_ex(prompt, buf, (int)sizeof(buf), allow_cancel);
    if (status != INPUT_OK) {
        return status;
    }

    errno = 0;
    value = strtod(buf, &end);
    if (errno != 0 || end == buf || *end != '\0') {
        return INPUT_INVALID;
    }

    *out = value;
    return INPUT_OK;
}

int is_valid_score(double score) { return score >= 0.0 && score <= 100.0; }

int is_valid_id(const char *s) {
    size_t i;
    size_t len = strlen(s);

    if (len == 0 || len >= ID_LEN) {
        return 0;
    }

    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)s[i];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return 0;
        }
    }

    return 1;
}

int is_non_blank_text(const char *s) {
    size_t i;
    for (i = 0; s[i] != '\0'; i++) {
        if (!isspace((unsigned char)s[i])) {
            return 1;
        }
    }
    return 0;
}

int is_valid_gender(const char *s) {
    return strcmp(s, "男") == 0 || strcmp(s, "女") == 0 || strcmp(s, "其他") == 0;
}

static int utf8_next_codepoint(const unsigned char *s, unsigned int *cp, int *len) {
    unsigned char b0 = s[0];
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    if (b0 < 0x80) {
        *cp = b0;
        *len = 1;
        return 1;
    }

    if ((b0 & 0xE0) == 0xC0) {
        b1 = s[1];
        if ((b1 & 0xC0) != 0x80) {
            return 0;
        }
        *cp = ((unsigned int)(b0 & 0x1F) << 6) | (unsigned int)(b1 & 0x3F);
        *len = 2;
        return *cp >= 0x80;
    }

    if ((b0 & 0xF0) == 0xE0) {
        b1 = s[1];
        b2 = s[2];
        if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80) {
            return 0;
        }
        *cp = ((unsigned int)(b0 & 0x0F) << 12) |
              ((unsigned int)(b1 & 0x3F) << 6) | (unsigned int)(b2 & 0x3F);
        *len = 3;
        return *cp >= 0x800;
    }

    if ((b0 & 0xF8) == 0xF0) {
        b1 = s[1];
        b2 = s[2];
        b3 = s[3];
        if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80) {
            return 0;
        }
        *cp = ((unsigned int)(b0 & 0x07) << 18) |
              ((unsigned int)(b1 & 0x3F) << 12) |
              ((unsigned int)(b2 & 0x3F) << 6) | (unsigned int)(b3 & 0x3F);
        *len = 4;
        return *cp >= 0x10000 && *cp <= 0x10FFFF;
    }

    return 0;
}

int is_valid_plain_text(const char *s) {
    const unsigned char *p = (const unsigned char *)s;

    if (!is_non_blank_text(s)) {
        return 0;
    }

    while (*p != '\0') {
        unsigned int cp = 0;
        int len = 0;

        if (!utf8_next_codepoint(p, &cp, &len)) {
            return 0;
        }

        if (cp <= 0x7F) {
            if (!(isalpha((unsigned char)cp) || cp == ' ')) {
                return 0;
            }
        } else {
            int is_cjk = (cp >= 0x3400 && cp <= 0x4DBF) ||
                         (cp >= 0x4E00 && cp <= 0x9FFF) ||
                         (cp >= 0xF900 && cp <= 0xFAFF);
            if (!is_cjk) {
                return 0;
            }
        }

        p += len;
    }

    return 1;
}

int find_student_index(const char *id) {
    int i;
    for (i = 0; i < student_count; i++) {
        if (strcmp(students[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int find_course_index(const char *id) {
    int i;
    for (i = 0; i < course_count; i++) {
        if (strcmp(courses[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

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

static void remove_student_at(int index) {
    int i;
    for (i = index; i < student_count - 1; i++) {
        students[i] = students[i + 1];
    }
    if (student_count > 0) {
        student_count--;
    }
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

static void remove_enrollment_at(int index) {
    int i;
    for (i = index; i < enrollment_count - 1; i++) {
        enrollments[i] = enrollments[i + 1];
    }
    if (enrollment_count > 0) {
        enrollment_count--;
    }
}

static void delete_enrollments_by_student(const char *student_id) {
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

static void delete_enrollments_by_course(const char *course_id) {
    int i = 0;
    while (i < enrollment_count) {
        if (strcmp(enrollments[i].course_id, course_id) == 0) {
            remove_enrollment_at(i);
        } else {
            i++;
        }
    }
}

static int contains_substr(const char *text, const char *kw) {
    return strstr(text, kw) != NULL;
}

static int prompt_validated_id(const char *label, char *out, int size) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（输入 /q 取消）: ", label);
    while (1) {
        status = read_line_ex(prompt, out, size, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入不能为空，请重试。\n");
            continue;
        }
        if (!is_valid_id(out)) {
            printf("编号格式无效，仅允许字母、数字、下划线、短横线。\n");
            continue;
        }
        return 1;
    }
}

static int prompt_plain_text(const char *label, char *out, int size) {
    char prompt[160];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（仅中文/英文和空格，输入 /q 取消）: ", label);
    while (1) {
        status = read_line_ex(prompt, out, size, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入不能为空，请重试。\n");
            continue;
        }
        if (!is_valid_plain_text(out)) {
            printf("输入无效，不能包含数字或特殊符号，仅支持中文/英文和空格。\n");
            continue;
        }
        return 1;
    }
}

static int prompt_gender(const char *label, char *out, int size) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（男/女/其他，输入 /q 取消）: ", label);
    while (1) {
        status = read_line_ex(prompt, out, size, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入不能为空，请重试。\n");
            continue;
        }
        if (!is_valid_gender(out)) {
            printf("性别输入无效，仅支持：男、女、其他。\n");
            continue;
        }
        return 1;
    }
}

static int prompt_positive_int(const char *label, int *out) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（输入 /q 取消）: ", label);
    while (1) {
        status = read_int_ex(prompt, out, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入整数。\n");
            continue;
        }
        if (*out <= 0) {
            printf("输入无效，请输入大于0的整数。\n");
            continue;
        }
        if (*out > 100) {
            printf("输入无效，数值不能超过100。\n");
            continue;
        }
        return 1;
    }
}

static int prompt_positive_double(const char *label, double *out) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（输入 /q 取消）: ", label);
    while (1) {
        status = read_double_ex(prompt, out, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入数字。\n");
            continue;
        }
        if (*out <= 0) {
            printf("输入无效，请输入大于0的数字。\n");
            continue;
        }
        if (*out > 100.0) {
            printf("输入无效，数值不能超过100。\n");
            continue;
        }
        return 1;
    }
}

static int prompt_score(const char *label, double *out) {
    char prompt[128];
    InputStatus status;

    snprintf(prompt, sizeof(prompt), "%s（0-100，输入 /q 取消）: ", label);
    while (1) {
        status = read_double_ex(prompt, out, 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("输入无效，请输入数字。\n");
            continue;
        }
        if (!is_valid_score(*out)) {
            printf("成绩无效，请输入0到100之间的数字。\n");
            continue;
        }
        return 1;
    }
}

static int confirm_yes_no(const char *label) {
    char input[16];
    InputStatus status;

    while (1) {
        status = read_line_ex(label, input, (int)sizeof(input), 1);
        if (status == INPUT_EOF) {
            handle_input_eof();
        }
        if (status == INPUT_CANCEL) {
            print_operation_cancelled();
            return 0;
        }
        if (status == INPUT_INVALID) {
            printf("请输入 y 或 n。\n");
            continue;
        }

        if (strcmp(input, "y") == 0 || strcmp(input, "Y") == 0 ||
            strcmp(input, "yes") == 0 || strcmp(input, "YES") == 0 ||
            strcmp(input, "是") == 0) {
            return 1;
        }

        if (strcmp(input, "n") == 0 || strcmp(input, "N") == 0 ||
            strcmp(input, "no") == 0 || strcmp(input, "NO") == 0 ||
            strcmp(input, "否") == 0) {
            return 0;
        }

        printf("输入无效，请输入 y 或 n。\n");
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

static void print_student_brief(int index, int serial) {
    printf("%d. 学号:%s 姓名:%s 性别:%s 专业:%s\n", serial, students[index].id,
           students[index].name, students[index].gender, students[index].major);
}

static void print_course_brief(int index, int serial) {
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
