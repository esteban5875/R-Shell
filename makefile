CC      = gcc
CFLAGS  = -g -Wall -Wextra -fsanitize=address,undefined -Iinclude
TARGET  = main

SRCDIR  = core
OBJDIR  = out

# Every .c file in core/ except main.c is compiled to its own object file in out/.
SRCS    = $(filter-out $(SRCDIR)/main.c, $(wildcard $(SRCDIR)/*.c))
OBJS    = $(patsubst $(SRCDIR)/%.c, $(OBJDIR)/%.o, $(SRCS))
HEADERS = $(wildcard include/*.h)

.PHONY: run build clean

run: build
	./$(TARGET)

build: $(TARGET)

$(TARGET): main.c $(OBJS) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ main.c $(OBJS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(HEADERS) | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $@

clean:
	rm -f $(TARGET) $(OBJDIR)/*.o
