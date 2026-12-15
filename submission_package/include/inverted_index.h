#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include "common.h"

/*
 * Inverted index module (Member C, core).
 * Maps each term to a posting list of (doc_id, term_freq).
 */

typedef struct TermNode {
    char *term;
    Posting *postings;
    struct TermNode *next_term;
} TermNode;

typedef struct InvertedIndex {
    TermNode *head;
    int unique_terms_count;
} InvertedIndex;

/* Create an empty index. Returns NULL on allocation failure. */
InvertedIndex *create_empty_index(void);

/* Insert all tokens of one document; repeated words increase term_freq. */
void insert_document(InvertedIndex *index, int doc_id, const TokenList *tokens);

/*
 * Return the posting list for one term, or NULL if not found.
 * The pointer is internal and read-only: do NOT free it.
 */
Posting *lookup_term(const InvertedIndex *index, const char *term);

/* Fill statistics struct from index data. */
void get_index_statistics(const InvertedIndex *index, CollectionStats *out_stats);

/* Free every term, string, posting and the index itself. */
void free_entire_index(InvertedIndex *index);

/* Print the whole index for debugging and demo output. */
void print_index(const InvertedIndex *index);

/*
 * Save an inverted index to a text file.
 * Returns 0 on success, or -1 on failure.
 */
int save_index_to_file(
    const InvertedIndex *index,
    const char *path
);

/*
 * Load an inverted index from a text file.
 * Returns a newly allocated index, or NULL on failure.
 * The caller is responsible for freeing the returned index.
 */
InvertedIndex *load_index_from_file(const char *path);

#endif
