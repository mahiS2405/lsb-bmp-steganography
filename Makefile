CC       := gcc
CFLAGS   := -Wall -Wextra -std=c11
TARGET   := steganography
SRCS     := main.c encode.c decode.c
OBJS     := $(SRCS:.c=.o)

TEST_BIN  := test_steganography
TEST_SRCS := tests/test_steganography.c encode.c decode.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	$(CC) $(CFLAGS) -I. -o $(TEST_BIN) $(TEST_SRCS)
	./$(TEST_BIN)
	@rm -f $(TEST_BIN)
	@sh tests/test_cli.sh

clean:
	rm -f $(OBJS) $(TARGET) $(TEST_BIN) a.out *.exe default.bmp
