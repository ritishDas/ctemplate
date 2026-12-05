CC            := gcc
CFLAGS        := -std=c2x -Wall -Wextra -Werror -Iinclude -MMD -MP -DLOG_USE_COLOR 
DEBUG_FLAGS   := -Og -g3 -fsanitize=address,undefined
DEBUG_LDFLAGS := -fsanitize=address,undefined
RELEASE_FLAGS := -O2 -DNDEBUG
LDFLAGS       :=

DEBUG_TARGET   := bin/app
RELEASE_TARGET := bin/app-release
SRCS           := $(shell find src lib -name "*.c")

DEBUG_OBJS   := $(SRCS:%.c=obj/debug/%.o)
RELEASE_OBJS := $(SRCS:%.c=obj/release/%.o)
DEBUG_DEPS   := $(DEBUG_OBJS:.o=.d)
RELEASE_DEPS := $(RELEASE_OBJS:.o=.d)

.PHONY: all debug build release run clean

all: debug

debug: $(DEBUG_TARGET)

$(DEBUG_TARGET): $(DEBUG_OBJS) | bin
	$(CC) $^ -o $@ $(LDFLAGS) $(DEBUG_LDFLAGS)

build: release

release: $(RELEASE_TARGET)

$(RELEASE_TARGET): $(RELEASE_OBJS) | bin
	$(CC) $^ -o $@ $(LDFLAGS)

run: debug
	./$(DEBUG_TARGET)

obj/debug/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c $< -o $@

obj/release/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) -c $< -o $@

bin:
	@mkdir -p $@

-include $(DEBUG_DEPS)
-include $(RELEASE_DEPS)

clean:
	rm -rf obj bin
