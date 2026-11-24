#include "inverted_index.h"

InvertedIndex *create_empty_index(void)
{
    /* TODO: implement in feature‑inverted‑index branch */
    return NULL;
}

void insert_document(InvertedIndex *index, int doc_id, const TokenList *tokens)
{
    /* TODO: implement in feature‑inverted‑index branch
     * iterate tokens, insert / update posting list for each term
     */
    (void) index;
    (void) doc_id;
    (void) tokens;
}

Posting *lookup_term(const InvertedIndex *index, const char *term)
{
    /* TODO: implement in feature‑inverted‑index branch
     * return internal read‑only posting list pointer, caller must NOT free
     */
    (void) index;
    (void) term;
    return NULL;
}

void get_index_statistics(const InvertedIndex *index, CollectionStats* out_stats)
{
    /* TODO: implement in feature‑inverted‑index branch
     * fill total_terms, unique_terms into out_stats
     */
    (void) index;
    (void) out_stats;
}

void free_entire_index(InvertedIndex *index)
{
    /* TODO: implement in feature‑inverted‑index branch
     * free each term string, each posting list, TermNode, then index struct
     * safe for NULL input
     */
    if (index == NULL)
    {
        return;
    }
    (void) index;
}

void print_index(const InvertedIndex *index)
{
    /* TODO: debug / demo print for individual video */
    (void) index;
}
