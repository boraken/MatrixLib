CC := gcc
GCOV_FLAGS := -fprofile-arcs -ftest-coverage
C_FLAGS := -Wall -Werror -Wextra -pedantic -std=c11 -D_POSIX_C_SOURCE=200809L -Wno-gnu-zero-variadic-macro-arguments
C_FLAGS_FSANITIZE := -fsanitize=address,undefined -fno-omit-frame-pointer -g $(C_FLAGS)

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Linux)
	TEST_LIBS := -lcheck -lm -lsubunit
#	LEAKS_TEST := valgrind --track-origins=yes --tool=memcheck --leak-check=full --show-leak-kinds=all ./test.out
	LEAKS_TEST := valgrind --tool=memcheck --leak-check=yes ./test.out
 else ifeq ($(UNAME_S), Darwin)
	TEST_LIBS := -lcheck
	LEAKS_TEST := leaks -atExit -- ./test.out | grep -e LEAK: -e Checks -e test.c -e Process | grep -v STACK
 else
	TEST_LIBS := -lcheck
	LEAKS_TEST := ./test.out
endif

.PHONY: all test gcov_report clean s21_matrix.o s21_matrix.a test.c test.out test_fsanitize.out test_fsanitize test_gcov.out gcov_report

all: clean s21_matrix.a

s21_matrix.o: s21_matrix.c
	$(CC) $(C_FLAGS) -c $< -o $@

s21_matrix.a: s21_matrix.o
	ar rcs $@ $<

test.out: s21_matrix.a test.c
	$(CC) $(C_FLAGS) test.c -L. $< $(TEST_LIBS) -o $@

test_fsanitize.out: s21_matrix.a test.c
	$(CC) $(C_FLAGS_FSANITIZE) test.c -L. $< $(TEST_LIBS) -o $@

test_fsanitize: clean test_fsanitize.out
	ASAN_OPTIONS="allocator_may_return_null=1:detect_leaks=0" LSAN_OPTIONS=verbosity=0 ./test_fsanitize.out

test_memory: clean test.out
	$(LEAKS_TEST)

test: test_memory test_fsanitize.out
	ASAN_OPTIONS="allocator_may_return_null=1:detect_leaks=0" LSAN_OPTIONS=verbosity=0 ./test_fsanitize.out

test_gcov.out: s21_matrix.c test.c
	$(CC) $(C_FLAGS) test.c $< $(GCOV_FLAGS) $(TEST_LIBS) -o $@

gcov_report: clean test_gcov.out
	./test_gcov.out
	gcovr -r . --html --html-details --exclude 'test\.c' -o $@.html

clean:
	find . -type f \( -name '*.o' -o -name '*.a' -o -name '*.gch' -o -name '*.gcda' -o -name '*.gcno' -o -name '*.info' -o -name '*.out' -o -name '*.html' -o -name '*.css' \) -delete
	rm -rf *.dSYM
