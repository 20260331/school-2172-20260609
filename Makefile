CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -pedantic
TARGET = course_system
SRCS = main.c common.c student.c course.c enrollment.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
