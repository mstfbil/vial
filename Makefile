SRCDIR = src
BINDIR = bin
BUILDROOT = build

MODE ?= release
BUILDDIR = $(BUILDROOT)/$(MODE)

C_SRCS = $(shell find $(SRCDIR) -name '*.c')
CXX_SRCS = $(shell find $(SRCDIR) -name '*.cpp')
OBJS = $(patsubst $(SRCDIR)/%.c, $(BUILDDIR)/%.o, $(C_SRCS)) \
           $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(CXX_SRCS))
DEPS = $(OBJS:.o=.d)

CC ?= clang
CXX ?= clang++
LINKER = $(if $(CXX_SRCS),$(CXX),$(CC))

RAYLIB_CFLAGS := $(subst -I,-isystem, $(shell pkg-config --cflags raylib))
RAYLIB_LIBS := $(shell pkg-config --libs raylib) -lm

COMMON_FLAGS = -Wall -Wextra -MMD -MP -Iinclude -isystemvendor/raylib-cpp/include $(RAYLIB_CFLAGS)

ifeq ($(MODE),debug)
    MODE_FLAGS = -g -O0 -DDEBUG -fsanitize=address,undefined -fno-omit-frame-pointer
    LDFLAGS += -fsanitize=address,undefined
else
    MODE_FLAGS = -O2
endif

CFLAGS += $(COMMON_FLAGS) $(MODE_FLAGS)
CXXFLAGS += $(COMMON_FLAGS) $(MODE_FLAGS) -std=c++20
LDFLAGS += $(RAYLIB_LIBS)

TARGET = $(BINDIR)/vial

all: $(TARGET)

debug:
	@$(MAKE) MODE=debug all

run: all
	./$(TARGET)

debug-run: debug
	./$(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(LINKER) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -rf $(BUILDROOT) $(BINDIR)

.PHONY: all debug run debug-run clean