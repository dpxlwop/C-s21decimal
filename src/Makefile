CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Werror 
LDFLAGS = -fprofile-arcs -ftest-coverage $(shell pkg-config --cflags --libs check)
CLANG_FORMAT_CONFIG = ../materials/linters/.clang-format

TARGET = s21_decimal.a

ARITHMETICS = arithmetics/s21_add.c arithmetics/s21_sub.c arithmetics/s21_mul.c arithmetics/s21_div.c
COMPARSION = comparsion/s21_less.c comparsion/s21_greater.c comparsion/s21_equal.c
CONVERTATION = convertation/int.c convertation/float.c
OTHER = other/floor.c other/round.c other/truncate.c other/negate.c
INTERNAL = internal/decimal_compare.c internal/decimal_normalize.c internal/decimal_scale.c internal/decimal_sign.c
BIG_DEC = big_decimal/big_decimal.c

SRCS = $(OTHER) $(INTERNAL) $(BIG_DEC) $(COMPARSION) $(CONVERTATION) $(ARITHMETICS)
OBJS = $(SRCS:.c=.o)

TESTS = tests/test_*.c 
MAIN_TEST = tests/test.c

$(TARGET): $(OBJS)
	ar rcs $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


all: $(TARGET)


test: clean
	$(CC) $(CFLAGS) $(MAIN_TEST) $(TESTS) $(SRCS) -o test_runner $(LDFLAGS)
	./test_runner

UNAME_S := $(shell uname)
ifeq ($(UNAME_S),Darwin)
    OPEN_CMD = open
else ifeq ($(UNAME_S),Linux)
    OPEN_CMD = xdg-open
else
    OPEN_CMD =
endif

gcov_report: test
	lcov --capture --directory . --output-file coverage.info
	lcov --remove coverage.info '*/tests/*' '/usr/*' --output-file coverage.info || true
	genhtml coverage.info --output-directory coverage_report
	$(OPEN_CMD) coverage_report/index.html

valgrind: clean test
	valgrind --leak-check=full --track-origins=yes ./test_runner

asan:
	$(CC) -g -fsanitize=address -fno-omit-frame-pointer \
	$(MAIN_TEST) $(TESTS) $(SRCS) \
	-o test_asan \
	$(shell pkg-config --cflags --libs check) -lm
	./test_asan

clang:
	@if [ -f "$(CLANG_FORMAT_CONFIG)" ]; then \
		clang-format -style=file:$(CLANG_FORMAT_CONFIG) -n $(SRCS) $(HDRS); \
		clang-format -style=file:$(CLANG_FORMAT_CONFIG) -i $(SRCS) $(HDRS); \
		echo "SUCCES $(CLANG_FORMAT_CONFIG): $(SRCS) $(HDRS)"; \
	else \
		echo "ERROR: clang-format not found in $(CLANG_FORMAT_CONFIG)"; \
		exit 1; \
	fi

clang-check:
	@if [ -f "$(CLANG_FORMAT_CONFIG)" ]; then \
		clang-format -style=file:$(CLANG_FORMAT_CONFIG) -n $(SRCS) $(HDRS);\
		echo "SUCCES $(CLANG_FORMAT_CONFIG): $(SRCS) $(HDRS)"; \
	else \
		echo "ERROR: clang-format not found in $(CLANG_FORMAT_CONFIG)"; \
		exit 1; \
	fi


rebuild: clean all

clean:
	rm -f $(TARGET)
	rm -f $(OBJS)
	rm -f test_runner
	rm -rf *.gcno *.gcda *.c.gcov coverage.info out test_runner
	rm -rf */*.gcno */*.gcda */*.c.gcov coverage_report
	rm -rf *.gcno *.gcda *.c.gcov coverage.info coverage_report out

.PHONY: all test gcov_report valgrind clang clang-check rebuild clean