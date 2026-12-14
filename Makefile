CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Iinclude

SRCS = src/loader.c src/tokenizer.c src/inverted_index.c src/query_ranker.c src/ui_report.c

all: search_engine

# Full integrated program
search_engine: src/main.c $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f search_engine report.txt
	