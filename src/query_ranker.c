#include "query_ranker.h"

ResultSet *run_query(const InvertedIndex *index, const TokenList *query_tokens)
{
    /* TODO: implement in feature‑query‑rank branch
     * lookup each query term, merge postings, accumulate score, sort ResultSet
     */
    (void) index;
    (void) query_tokens;
    return NULL;
}

void free_result_set(ResultSet *rs)
{
    /* TODO: implement in feature‑query‑rank branch
     * free inner items array, then ResultSet struct itself
     * safe for NULL input
     */
    if (rs == NULL)
    {
        return;
    }
    (void) rs;
}

void print_result_set(const ResultSet *rs, int top_n)
{
    /* TODO: debug print for standalone demo / individual video */
    (void) rs;
    (void) top_n;
}
