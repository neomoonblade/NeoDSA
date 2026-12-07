CC = gcc
CFLAGS = -g -Wall -MMD -MP
LIBS = 
INCLUDES = -I"src" -I"include"
BUILD_DIR = build
C_FILES = $(shell find . -type f -name '*.c')
O_FILES = $(patsubst ./src/%.c,./$(BUILD_DIR)/%.o,$(C_FILES))
PROGRAM = Program
LIBRARY = libneodsa.a

test:
	@echo $(C_FILES)
	@echo $(O_FILES)

lib: $(LIBRARY)

lib_clean:
	rm -rf $(LIBRARY)

$(LIBRARY): $(O_FILES)
	@echo $(O_FILES)
	ar rcs $@ $(O_FILES)

run: $(PROGRAM)
	./$(PROGRAM)

compile: $(PROGRAM)

clean:
	rm -rf $(BUILD_DIR) $(PROGRAM)

$(PROGRAM): $(O_FILES)
	@echo Linking...
	$(CC) $(CFLAGS) $(INCLUDES) $(O_FILES) -o $@ $(LIBS)

$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@ $(LIBS)
