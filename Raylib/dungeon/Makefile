CC       = gcc
CFLAGS   = -Wall -Wextra -Iinc
LDFLAGS  = -lraylib -lm

BUILD_DIR = build
TARGET    = $(BUILD_DIR)/tiletest
SRCS      = main.c $(wildcard src/*.c)
OBJS      = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean run compdb

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

compdb: clean
	bear -- make all
