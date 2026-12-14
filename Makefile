CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Iinclude

SRCS = src/loader.c src/tokenizer.c src/inverted_index.c src/query_ranker.c src/ui_report.c

TEST_DIR = tests/test_cases

.PHONY: all clean test

# Compile the full integrated program
all: search_engine

search_engine: src/main.c $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

# M1: Document Loader
test_loader: $(TEST_DIR)/loader_test.c src/loader.c
	$(CC) $(CFLAGS) $^ -o $@

# M2: Tokenizer
test_tokenizer: $(TEST_DIR)/tokenizer_test.c src/tokenizer.c
	$(CC) $(CFLAGS) $^ -o $@

# M3: Inverted Index
test_inverted: $(TEST_DIR)/inverted_index_test.c src/inverted_index.c
	$(CC) $(CFLAGS) $^ -o $@

# M4: Query Ranker basic tests
test_query1: $(TEST_DIR)/query_ranker_test.c src/query_ranker.c src/inverted_index.c
	$(CC) $(CFLAGS) $^ -o $@

# M4: Query Scoring tests
test_query2: $(TEST_DIR)/query_scoring_test.c src/query_ranker.c src/inverted_index.c
	$(CC) $(CFLAGS) $^ -o $@

# M5: UI and Report
test_ui: $(TEST_DIR)/ui_report_test.c $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

# Compile and run all unit tests
test: test_loader test_tokenizer test_inverted test_query1 test_query2 test_ui
	./test_loader
	./test_tokenizer
	./test_inverted
	./test_query1
	./test_query2
	./test_ui

# Remove generated executables and temporary test files
clean:
	rm -f search_engine
	rm -f test_loader test_tokenizer test_inverted
	rm -f test_query1 test_query2 test_ui
	rm -f report.txt m4_test_output.tmp m5_test_report.txt m5_menu_report.txt