#ifndef COURSE_VALIDATE_H
#define COURSE_VALIDATE_H

int is_valid_score(double score);
int is_valid_id(const char *s);
int is_non_blank_text(const char *s);
int is_valid_gender(const char *s);
int is_valid_plain_text(const char *s);
int contains_substr(const char *text, const char *kw);

#endif
