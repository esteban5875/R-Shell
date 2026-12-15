CC      = musl-gcc
CFLAGS  = -g -Wall -Wextra -I$(SRCDIR)/include -MMD -MP
LDFLAGS = -static

SRCDIR  = src
OBJDIR  = out
TARGET  = $(OBJDIR)/main
TESTS   = $(OBJDIR)/run_tests

# Every .c file under src/ (including subdirectories) except main.c and src/tests/ is
# compiled to its own object file under out/, mirroring the src/ layout.
SRCS    = $(filter-out $(SRCDIR)/main.c, $(shell find $(SRCDIR) -name '*.c' -not -path '$(SRCDIR)/tests/*'))
OBJS    = $(patsubst $(SRCDIR)/%.c, $(OBJDIR)/%.o, $(SRCS))
TEST_SRCS = $(shell find $(SRCDIR)/tests -name '*.c')
TEST_OBJS = $(patsubst $(SRCDIR)/%.c, $(OBJDIR)/%.o, $(TEST_SRCS))
DEPS    = $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.DEFAULT_GOAL := all
.PHONY: all shell clean setup run test

all: shell

shell: $(TARGET)

$(TARGET): $(SRCDIR)/main.c $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(SRCDIR)/main.c $(OBJS)

$(TEST_OBJS): CFLAGS += -I$(SRCDIR)/tests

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

# Install the toolchain and test environment locally (Debian/Ubuntu).
# This is what the Dockerfile's RUN steps used to do inside the image.
# Ubuntu has no linux-image-amd64 (that is Debian's name); it uses linux-image-generic.
KERNEL_PKG = $(if $(findstring Ubuntu,$(shell . /etc/os-release && echo $$NAME)),linux-image-generic,linux-image-amd64)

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
	sudo sh scripts/boot.s
-include $(DEPS)
