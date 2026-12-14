CC      = musl-gcc
CFLAGS  = -g -Wall -Wextra -Iinclude -MMD -MP
LDFLAGS = -static

SRCDIR  = src
OBJDIR  = out
TARGET  = $(OBJDIR)/main

# Every .c file in src/ except main.c is compiled to its own object file in out/.
SRCS    = $(filter-out $(SRCDIR)/main.c, $(wildcard $(SRCDIR)/*.c))
OBJS    = $(patsubst $(SRCDIR)/%.c, $(OBJDIR)/%.o, $(SRCS))
DEPS    = $(OBJS:.o=.d)

IMAGE = distro-dev
KVM   = $(if $(wildcard /dev/kvm),--device /dev/kvm)

.DEFAULT_GOAL := all
.PHONY: all shell clean image

all:
	@echo "TODO"

shell: $(TARGET)

$(TARGET): $(SRCDIR)/main.c $(OBJS) | $(OBJDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(SRCDIR)/main.c $(OBJS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $@

clean:
	rm -rf $(OBJDIR)


image:
	docker build -t $(IMAGE) .
	docker run --rm -it $(KVM) -v "$(CURDIR)":/work:ro $(IMAGE) sh scripts/boot.sh || echo "error: image failed (see output above)"
-include $(DEPS)