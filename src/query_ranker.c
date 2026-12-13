#include "query_ranker.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ResultSet *run_query(const InvertedIndex *index, const TokenList *query_tokens)
{
    /* TODO: implement in feature‑query‑rank branch
     * lookup each query term, merge postings, accumulate score, sort ResultSet
     */
    (void) index;
    (void) query_tokens;
    return NULL;
}

void free_result_set (ResultSet *rs)
{
    if (rs ==NULL)
    {
        return;
    }
}

void print_result_set(const ResultSet *rs, int top_n)
{
    /* TODO: print the ranked search results.
     * display rank, document ID and relevance score.
     *display up to top_n results.
     * handle NULL and empty result sets.
     */
    int i;
    int limit;
    if (rs == NULL || rs->count ==0)
    {
        printf("No matching documents.\n");
        return;
    }
    if (top_n <=0)
    {
        return;
    }
    limit = top_n;
    if (limit > rs->count)
    {
        limit = rs->count;
    }
    printf("\nSearch Results:\n");
    printf("Rank\tDocument ID\tScore\n");

    for (i=0; i<limit; i++)
        {
            printf("%d\t%d\t\t%.2f\n",
                i+1，
                rs-> items [i].doc_id,
                (double)rs-> items [i].score);
        }
}
  
