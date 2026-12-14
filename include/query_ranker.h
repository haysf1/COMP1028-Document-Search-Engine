#ifndef QUERY_RANK_H
#define QUERY_RANK_H

#include "common.h"
#include "inverted_index.h"

/*
 * Query, scoring and ranking module.
 * Scores are calculated by summing the term frequencies of
 * each distinct matched query term.
 */

typedef struct ScoreDoc {
    int doc_id;
    int score;
} ScoreDoc;

typedef struct ResultSet {
    ScoreDoc *items;
    int count;
    int capacity;
} ResultSet;

/*
 * Search using the inverted index.
 * Returns an empty ResultSet if no documents match.
 * Returns NULL if memory allocation fails.
 */
ResultSet *run_query(const InvertedIndex *index,
                     const TokenList *query_tokens);

/*
 * Linear scan baseline.
 * Scans and tokenizes every document for each query.
 * Uses the same scoring and ranking rules as run_query().
 */
ResultSet *run_query_linear_scan(const DocumentList *docs,
                                 const TokenList *query_tokens);

/* Release a ResultSet and its internal array. */
void free_result_set(ResultSet *rs);

/* Print search results. top_n <= 0 prints all results. */
void print_result_set(const ResultSet *rs, int top_n);

#endif
