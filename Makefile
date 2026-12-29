SRCDIR = src
BINDIR = bin
BUILDDIR = build

C_SRCS = $(shell find $(SRCDIR) -name '*.c')
CXX_SRCS = $(shell find $(SRCDIR) -name '*.cpp')
OBJS = $(patsubst $(SRCDIR)/%.c, $(BUILDDIR)/%.o, $(C_SRCS)) \
       $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(CXX_SRCS))
DEPS = $(OBJS:.o=.d)

CC ?= gcc
CXX ?= g++
LINKER = $(if $(CXX_SRCS),$(CXX),$(CC))

RAYLIB_CFLAGS := $(subst -I,-isystem, $(shell pkg-config --cflags raylib))
COMMON_FLAGS   = -Wall -Wextra -O2 -MMD -MP -Iinclude -isystem vendor/raylib-cpp/include $(RAYLIB_CFLAGS)
CFLAGS += $(COMMON_FLAGS)
CXXFLAGS += $(COMMON_FLAGS) -std=c++20
LDFLAGS ?= $(shell pkg-config --libs raylib) -lm

TARGET = $(BINDIR)/vial

all: $(TARGET)

run: $(TARGET)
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
	rm -rf $(BUILDDIR) $(BINDIR)

.PHONY: all run clean