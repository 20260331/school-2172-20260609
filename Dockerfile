FROM gcc:13-bookworm

WORKDIR /app

COPY . .

RUN gcc -std=c11 -O2 -Wall -Wextra -pedantic main.c utils.c ui.c student.c course.c enrollment.c -o course_system \
    && chmod +x qa/run_all.sh

CMD ["./course_system"]
