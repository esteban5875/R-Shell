CC      = musl-gcc
CFLAGS  = -g -Wall -Wextra -I$(SHELLDIR)/include -MMD -MP
LDFLAGS = -static

SRCDIR  = src
SHELLDIR = $(SRCDIR)/shell
OBJDIR  = out
TARGET  = $(OBJDIR)/main
TESTS   = $(OBJDIR)/run_tests

# Every .c file under src/shell/ (including subdirectories) except main.c and
# src/shell/tests/ is compiled to its own object file under out/, mirroring the src/ layout.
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

# Scaffold a new extension: make new_ext EXT=<ext>
# Creates src/ext/<ext>/{main.cpp,core/,include/}, the same layout as cat and ls.
EXTDIR = $(SRCDIR)/ext

new_ext:
	@test -n "$(EXT)" || { echo "usage: make new_ext EXT=<ext>"; exit 1; }
	@case "$(EXT)" in *[!A-Za-z0-9_-]*|-*) echo "error: invalid extension name '$(EXT)'"; exit 1;; esac
	@test ! -e "$(EXTDIR)/$(EXT)" || { echo "error: $(EXTDIR)/$(EXT) already exists"; exit 1; }
	mkdir -p $(EXTDIR)/$(EXT)/core $(EXTDIR)/$(EXT)/include
	touch $(EXTDIR)/$(EXT)/main.cpp

# Scaffold a new package source in the mock server repository: make make_pkg PKG=<pkg>
# Creates <pkg>/{main.cpp,core/,include/} under PKGDIR, same layout as new_ext.
PKGDIR = $(SRCDIR)/pkg/mock-server/repository/source

make_pkg:
	@test -n "$(PKG)" || { echo "usage: make make_pkg PKG=<pkg>"; exit 1; }
	@case "$(PKG)" in *[!A-Za-z0-9_-]*|-*) echo "error: invalid package name '$(PKG)'"; exit 1;; esac
	@test ! -e "$(PKGDIR)/$(PKG)" || { echo "error: $(PKGDIR)/$(PKG) already exists"; exit 1; }
	mkdir -p $(PKGDIR)/$(PKG)/core $(PKGDIR)/$(PKG)/include
	touch $(PKGDIR)/$(PKG)/main.cpp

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
	sudo sh scripts/boot.sh
-include $(DEPS)
