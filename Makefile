NAME = markpress
CC = clang
C_FLAGS = -O -Wall -Wextra -Wwrite-strings -Wswitch-default
SRCS = 	main.c src/filesystem.c src/frontmatter.c
LINKER_FLAGS =
BUILD_DIR = ./build

.PHONY: build
build: main.c
	mkdir -p build
	$(CC) $(C_FLAGS) $(SRCS) $(LINKER_FLAGS) -o $(BUILD_DIR)/$(NAME)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: debug
debug:
	$(CC) -O0 -Wall -Wextra -g $(SRCS) -o $(BUILD_DIR)/$(NAME)

run: build
	$(BUILD_DIR)/$(NAME)
.PHONY: run
