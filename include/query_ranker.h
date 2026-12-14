#ifndef QUERY_RANK_H
#define QUERY_RANK_H

#include "common.h"
#include "inverted_index.h"

/*
 * Query, scoring and ranking module (Member D).
 * Looks up query terms in the index, merges matched documents,
 * accumulates scores and sorts the result.
 * Scoring formula: score = sum of term_freq of each matched query term.
 * Note: ResultSet is intermediate calculation container, it does NOT store filename.
 * UI / report layer will look up filename from DocumentList by doc_id.
 */

/* Single scored entry for query result (intermediate data, no filename) */
typedef struct ScoreDoc {
    int doc_id;
    int score;       /* int for sum‑of‑term‑freq scoring */
} ScoreDoc;

/* Dynamic‑array container for matched query documents */
typedef struct ResultSet {
    ScoreDoc *items;
    int count;
    int capacity;
} ResultSet;

/*
 * run_query: execute search using pre‑tokenized query tokens.
 * @param index: read‑only reference to built inverted index
 * @param query_tokens: normalized token list from tokenizer
 * @return heap‑allocated ResultSet*.
 *         Returns empty ResultSet (count=0) if zero matching documents.
 *         Returns NULL if critical memory allocation failure.
 * Caller must invoke free_result_set() to release memory.
 */
ResultSet *run_query(const InvertedIndex *index, const TokenList *query_tokens);

/*
 * Free all memory inside ResultSet and the struct itself.
 * Safe when passing NULL pointer.
 */
void free_result_set(ResultSet *rs);

/*
 * Debug / demo print function.
 * top_n <= 0: print all entries.
 */
void print_result_set(const ResultSet *rs, int top_n);

#endif
