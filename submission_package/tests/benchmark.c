#include "loader.h"
#include "tokenizer.h"
#include "inverted_index.h"
#include "query_ranker.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

/* Check whether two search result sets are identical. */
static int results_equal(const ResultSet *a, const ResultSet *b)
{
    int i;

    if (a == NULL || b == NULL)
    {
        return 0;
    }

    if (a->count != b->count)
    {
        return 0;
    }

    for (i = 0; i < a->count; i++)
    {
        if (a->items[i].doc_id != b->items[i].doc_id ||
            a->items[i].score != b->items[i].score)
        {
            return 0;
        }
    }

    return 1;
}

/* Validate and parse the number of benchmark repetitions. */
static int parse_repetitions(const char *text, int *repetitions)
{
    char *end;
    long value;

    errno = 0;
    value = strtol(text, &end, 10);

    if (errno != 0 || end == text || *end != '\0' ||
        value < 1 || value > INT_MAX)
    {
        return 0;
    }

    *repetitions = (int)value;

    return 1;
}

/* Calculate elapsed CPU time in seconds. */
static double elapsed_seconds(clock_t start, clock_t end)
{
    return (double)(end - start) / CLOCKS_PER_SEC;
}

/*
 * Count raw words using the same whitespace and punctuation
 * delimiters as the tokenizer, without removing stop words.
 */
static unsigned long long count_raw_words(const char *text)
{
    size_t i;
    unsigned long long count = 0;
    int in_word = 0;

    if (text == NULL)
    {
        return 0;
    }

    for (i = 0; text[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)text[i];

        if (isspace(ch) || ispunct(ch))
        {
            in_word = 0;
        }
        else if (!in_word)
        {
            count++;
            in_word = 1;
        }
    }

    return count;
}

int main(int argc, char *argv[])
{
    const char *collection_path;
    const char *query_text;

    int repetitions = 100;
    int i;

    DocumentList *docs = NULL;
    InvertedIndex *index = NULL;

    TokenList document_tokens;
    TokenList query_tokens;

    ResultSet *linear_results = NULL;
    ResultSet *index_results = NULL;
    ResultSet *current_results = NULL;

    clock_t start;
    clock_t end;

    double construction_time;
    double linear_total;
    double index_total;
    double linear_average;
    double index_average;

    unsigned long long total_raw_words = 0;

    /* Validate command-line arguments. */
    if (argc < 3 || argc > 4)
    {
        printf("Usage: %s <collection_path> \"<query>\" [repetitions]\n",
               argv[0]);
        return 1;
    }

    collection_path = argv[1];
    query_text = argv[2];

    if (argc == 4 &&
        !parse_repetitions(argv[3], &repetitions))
    {
        printf("Error: repetitions must be a positive integer.\n");
        return 1;
    }

    /*
     * Measure the complete index construction process:
     * loading documents, tokenizing documents and building the index.
     */
    start = clock();

    /* Load the document collection. */
    docs = load_documents(collection_path);

    if (docs == NULL)
    {
        printf("Error: cannot load document collection.\n");
        return 1;
    }

    /* Create an empty inverted index. */
    index = create_empty_index();

    if (index == NULL)
    {
        printf("Error: cannot create inverted index.\n");
        free_document_list(docs);
        return 1;
    }

    /* Tokenize each document and insert its tokens into the index. */
    for (i = 0; i < docs->count; i++)
    {
        document_tokens = tokenize_text(docs->docs[i].text);

        insert_document(index,
                        docs->docs[i].doc_id,
                        &document_tokens);

        free_token_list(document_tokens);
    }

    /* Finish measuring index construction time. */
    end = clock();
    construction_time = elapsed_seconds(start, end);

    /*
     * Count raw words separately.
     * This is excluded from the index construction timing.
     */
    for (i = 0; i < docs->count; i++)
    {
        total_raw_words += count_raw_words(docs->docs[i].text);
    }

    /* Tokenize the query once for both search methods. */
    query_tokens = tokenize_text(query_text);

    /* Check correctness before measuring performance. */
    linear_results = run_query_linear_scan(docs, &query_tokens);
    index_results = run_query(index, &query_tokens);

    if (linear_results == NULL || index_results == NULL)
    {
        printf("Error: search failed due to memory allocation.\n");

        free_result_set(linear_results);
        free_result_set(index_results);
        free_token_list(query_tokens);
        free_entire_index(index);
        free_document_list(docs);

        return 1;
    }

    if (!results_equal(linear_results, index_results))
    {
        printf("Error: search results do not match.\n");

        free_result_set(linear_results);
        free_result_set(index_results);
        free_token_list(query_tokens);
        free_entire_index(index);
        free_document_list(docs);

        return 1;
    }

    free_result_set(linear_results);
    free_result_set(index_results);

    /* Benchmark A: linear scan search. */
    start = clock();

    for (i = 0; i < repetitions; i++)
    {
        current_results = run_query_linear_scan(docs, &query_tokens);

        if (current_results == NULL)
        {
            printf("Error: linear scan failed.\n");

            free_token_list(query_tokens);
            free_entire_index(index);
            free_document_list(docs);

            return 1;
        }

        free_result_set(current_results);
    }

    end = clock();
    linear_total = elapsed_seconds(start, end);

    /* Benchmark B: inverted index search. */
    start = clock();

    for (i = 0; i < repetitions; i++)
    {
        current_results = run_query(index, &query_tokens);

        if (current_results == NULL)
        {
            printf("Error: inverted index search failed.\n");

            free_token_list(query_tokens);
            free_entire_index(index);
            free_document_list(docs);

            return 1;
        }

        free_result_set(current_results);
    }

    end = clock();
    index_total = elapsed_seconds(start, end);

    /* Calculate average search times. */
    linear_average = linear_total / repetitions;
    index_average = index_total / repetitions;

    /* Display dataset information and benchmark results. */
    printf("\n========== Search Benchmark ==========\n");
    printf("Collection: %s\n", collection_path);
    printf("Documents: %d\n", docs->count);
    printf("Total raw words: %llu\n", total_raw_words);
    printf("Unique indexed terms: %d\n", index->unique_terms_count);
    printf("Query: %s\n", query_text);
    printf("Repetitions: %d\n", repetitions);

    printf("\nCorrectness: PASS\n");
    printf("Both methods returned identical results.\n");

    printf("\n---------- Performance ----------\n");

    printf("Index Construction:\n");
    printf("  Load + tokenize + build: %.6f seconds\n",
           construction_time);

    printf("\nLinear Scan:\n");
    printf("  Total time:   %.6f seconds\n", linear_total);
    printf("  Average time: %.9f seconds/query\n", linear_average);

    printf("\nInverted Index:\n");
    printf("  Total time:   %.6f seconds\n", index_total);
    printf("  Average time: %.9f seconds/query\n", index_average);

    if (index_total > 0.0 && linear_total > 0.0)
    {
        printf("\nSpeedup: %.2f times\n",
               linear_total / index_total);
    }
    else
    {
        printf("\nSpeedup: too small to measure reliably.\n");
    }

    printf("======================================\n");

    /* Release all allocated memory. */
    free_token_list(query_tokens);
    free_entire_index(index);
    free_document_list(docs);

    return 0;
}