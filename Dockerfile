FROM gcc:13-bookworm

WORKDIR /app

COPY . .

RUN gcc -std=c11 -O2 -Wall -Wextra -pedantic input.c student.c course.c enrollment.c score.c menu.c -o course_system \
    && chmod +x qa/run_all.sh

CMD ["./course_system"]
