CC      = gcc
CFLAGS  = -g -Wall -Wextra -fsanitize=address,undefined
TARGET  = main

# Every .c file except main.c is compiled to its own object file.
SRCS    = $(filter-out main.c, $(wildcard *.c))
OBJS    = $(SRCS:.c=.o)
HEADERS = $(wildcard include/*.h)

.PHONY: run build clean

run: build
	./$(TARGET)

build: $(TARGET)

$(TARGET): main.c $(OBJS) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ main.c $(OBJS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)
