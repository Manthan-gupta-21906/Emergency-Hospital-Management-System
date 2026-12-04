
CC = gcc

CFLAGS = -Wall -Wextra -Iinclude \
         $(shell pkg-config --cflags gtk4)

LIBS = $(shell pkg-config --libs gtk4)

TARGET = build/ehms

SOURCES = $(shell find src -name '*.c')
TEST_SOURCES = $(wildcard tests/*.c)
TEST_CORE_SOURCES = $(wildcard src/core/*.c) src/storage/records.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p build
	$(CC) $(SOURCES) $(CFLAGS) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET)

test:
	@set -eu; \
	test_dir=$$(mktemp -d); \
	trap 'rm -rf "$$test_dir"' EXIT; \
	mkdir -p "$$test_dir/data"; \
	printf '%s\n' 'int test_fail_queue_allocation = 0;' > "$$test_dir/test_support.c"; \
	for test_file in $(TEST_SOURCES); do \
		test_name=$$(basename "$$test_file" .c); \
		echo "===== $$test_name ====="; \
		if [ "$$test_name" = "test_hospital_failure" ] || \
		   [ "$$test_name" = "test_treatment_failure" ]; then \
			$(CC) -DTESTING $(CFLAGS) "$$test_file" \
				$(TEST_CORE_SOURCES) -o "$$test_dir/$$test_name"; \
		else \
			$(CC) -DTESTING $(CFLAGS) "$$test_file" \
				"$$test_dir/test_support.c" \
				$(TEST_CORE_SOURCES) -o "$$test_dir/$$test_name"; \
		fi; \
		(cd "$$test_dir" && "./$$test_name"); \
		echo "PASSED: $$test_name"; \
	done; \
	echo "All tests passed."

clean:
	rm -rf build/*

.PHONY: all run test clean
