#include "query_ranker.h"
#include "tokenizer.h"
#include "inverted_index.h"

#include <stdio.h>
#include <string.h>

static int tests_run = 0;
static int tests_failed = 0;

static void check(int condition, const char *description)
{
    tests_run++;

    if (condition)
    {
        printf("[PASS] %s\n", description);
    }
    else
    {
        printf("[FAIL] %s\n", description);
        tests_failed++;
    }
}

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

int main(void)
{
    Document documents[4] = {
        {1, "doc1.txt", "apple banana apple"},
        {2, "doc2.txt", "banana orange banana"},
        {3, "doc3.txt", "apple orange orange"},
        {4, "doc4.txt", "grape"}
    };

    DocumentList docs = {documents, 4, 4};

    InvertedIndex *index;
    TokenList document_tokens;
    TokenList query_tokens;

    ResultSet *linear_results;
    ResultSet *index_results;

    int i;

    index = create_empty_index();

    check(index != NULL, "Create inverted index");

    if (index == NULL)
    {
        return 1;
    }

    /* Build the inverted index using the same document collection. */
    for (i = 0; i < docs.count; i++)
    {
        document_tokens = tokenize_text(docs.docs[i].text);

        insert_document(index,
                        docs.docs[i].doc_id,
                        &document_tokens);

        free_token_list(document_tokens);
    }

    /* Test 1: Both methods return identical results. */
    query_tokens = tokenize_text("apple banana");

    linear_results = run_query_linear_scan(&docs, &query_tokens);
    index_results = run_query(index, &query_tokens);

    check(results_equal(linear_results, index_results),
          "Linear scan matches inverted index results");

    check(linear_results != NULL &&
          linear_results->count == 3,
          "Return all three matching documents");

    check(linear_results != NULL &&
          linear_results->items[0].doc_id == 1 &&
          linear_results->items[0].score == 3,
          "Correct score for document 1");

    free_result_set(linear_results);
    free_result_set(index_results);
    free_token_list(query_tokens);

    /* Test 2: Duplicate query terms are counted only once. */
    query_tokens = tokenize_text("apple apple banana");

    linear_results = run_query_linear_scan(&docs, &query_tokens);
    index_results = run_query(index, &query_tokens);

    check(results_equal(linear_results, index_results),
          "Duplicate query terms do not change scoring");

    free_result_set(linear_results);
    free_result_set(index_results);
    free_token_list(query_tokens);

    /* Test 3: Documents with no matching terms are excluded. */
    query_tokens = tokenize_text("watermelon");

    linear_results = run_query_linear_scan(&docs, &query_tokens);

    check(linear_results != NULL &&
          linear_results->count == 0,
          "Unmatched query returns an empty result set");

    free_result_set(linear_results);
    free_token_list(query_tokens);

    /* Test 4: A single matching document is returned correctly. */
    query_tokens = tokenize_text("grape");

    linear_results = run_query_linear_scan(&docs, &query_tokens);

    check(linear_results != NULL &&
          linear_results->count == 1 &&
          linear_results->items[0].doc_id == 4,
          "Correct result for a single matching document");

    free_result_set(linear_results);
    free_token_list(query_tokens);

    /* Test 5: Empty query returns no results. */
    query_tokens = tokenize_text("");

    linear_results = run_query_linear_scan(&docs, &query_tokens);

    check(linear_results != NULL &&
          linear_results->count == 0,
          "Empty query returns no results");

    free_result_set(linear_results);
    free_token_list(query_tokens);

    /* Test 6: Null arguments return an empty result set. */
    linear_results = run_query_linear_scan(NULL, NULL);

    check(linear_results != NULL &&
          linear_results->count == 0,
          "Null arguments are handled safely");

    free_result_set(linear_results);

    free_entire_index(index);

    printf("\nLinear Scan Tests: %d run, %d failed.\n",
           tests_run, tests_failed);

    return tests_failed == 0 ? 0 : 1;
}