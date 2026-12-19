CC      = musl-gcc
CFLAGS  = -g -Wall -Wextra -I$(SHELLDIR)/include -MMD -MP
LDFLAGS = -static

SRCDIR  = src
SHELLDIR = $(SRCDIR)/shell
OBJDIR  = out
TARGET  = $(OBJDIR)/main
TESTS   = $(OBJDIR)/run_tests

MAIN    = $(SHELLDIR)/main.c
SRCS    = $(filter-out $(MAIN), $(shell find $(SHELLDIR) -name '*.c' -not -path '$(SHELLDIR)/tests/*'))
OBJS    = $(patsubst $(SRCDIR)/%.c, $(OBJDIR)/%.o, $(SRCS))
TEST_SRCS = $(shell find $(SHELLDIR)/tests -name '*.c')
TEST_OBJS = $(patsubst $(SRCDIR)/%.c, $(OBJDIR)/%.o, $(TEST_SRCS))
DEPS    = $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.DEFAULT_GOAL := all
.PHONY: all shell clean setup run test new_ext make_pkg

all: shell

shell: $(TARGET)

$(TARGET): $(MAIN) $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(MAIN) $(OBJS)

$(TEST_OBJS): CFLAGS += -I$(SHELLDIR)/tests

test: $(TESTS)
	./$(TESTS)

$(TESTS): $(TEST_OBJS) $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(TEST_OBJS) $(OBJS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

KERNEL_PKG = linux-image-generic
setup:
	sudo apt-get update
	
	sudo apt-get install -y --no-install-recommends build-essential musl musl-dev musl-tools curl ca-certificates qemu-system-x86 cpio gzip $(KERNEL_PKG)
	
	command -v cargo >/dev/null || (curl https://sh.rustup.rs -sSf | sh -s -- -y --profile minimal --default-toolchain stable)	
	
	"$$HOME/.cargo/bin/rustup" target add x86_64-unknown-linux-musl
	@# Sanity checks: fail if anything is missing
	ls /boot/vmlinuz-*
	musl-gcc --version
	
	"$$HOME/.cargo/bin/cargo" --version
	qemu-system-x86_64 --version
run: setup
	sudo sh scripts/boot.sh
-include $(DEPS)
