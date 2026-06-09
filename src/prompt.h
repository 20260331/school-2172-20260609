#ifndef COURSE_PROMPT_H
#define COURSE_PROMPT_H

int prompt_validated_id(const char *label, char *out, int size);
int prompt_plain_text(const char *label, char *out, int size);
int prompt_gender(const char *label, char *out, int size);
int prompt_positive_int(const char *label, int *out);
int prompt_positive_double(const char *label, double *out);
int prompt_score(const char *label, double *out);
int confirm_yes_no(const char *label);

#endif
