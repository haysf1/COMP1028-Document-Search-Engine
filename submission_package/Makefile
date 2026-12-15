CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Iinclude

SRCS = src/loader.c src/tokenizer.c src/inverted_index.c src/query_ranker.c src/ui_report.c

TEST_DIR = tests/test_cases

.PHONY: all clean test benchmark

all: search_engine

search_engine: src/main.c $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

test_loader: $(TEST_DIR)/loader_test.c src/loader.c
	$(CC) $(CFLAGS) $^ -o $@

test_tokenizer: $(TEST_DIR)/tokenizer_test.c src/tokenizer.c
	$(CC) $(CFLAGS) $^ -o $@

test_inverted: $(TEST_DIR)/inverted_index_test.c src/inverted_index.c
	$(CC) $(CFLAGS) $^ -o $@

test_query1: $(TEST_DIR)/query_ranker_test.c src/query_ranker.c src/inverted_index.c src/tokenizer.c
	$(CC) $(CFLAGS) $^ -o $@

test_query2: $(TEST_DIR)/query_scoring_test.c src/query_ranker.c src/inverted_index.c src/tokenizer.c
	$(CC) $(CFLAGS) $^ -o $@

test_ui: $(TEST_DIR)/ui_report_test.c $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

test_persistent: $(TEST_DIR)/persistent_index_test.c src/inverted_index.c
	$(CC) $(CFLAGS) $^ -o $@

test_linear: $(TEST_DIR)/linear_scan_test.c src/query_ranker.c src/inverted_index.c src/tokenizer.c
	$(CC) $(CFLAGS) $^ -o $@

benchmark: tests/benchmark.c src/loader.c src/tokenizer.c src/inverted_index.c src/query_ranker.c
	$(CC) $(CFLAGS) $^ -o benchmark

test: test_loader test_tokenizer test_inverted test_query1 test_query2 test_ui test_persistent test_linear
	./test_loader
	./test_tokenizer
	./test_inverted
	./test_query1
	./test_query2
	./test_ui
	./test_persistent
	./test_linear

clean:
	rm -f search_engine benchmark
	rm -f test_loader test_tokenizer test_inverted
	rm -f test_query1 test_query2 test_ui test_persistent test_linear
	rm -f report.txt m4_test_output.tmp m5_test_report.txt m5_menu_report.txt
