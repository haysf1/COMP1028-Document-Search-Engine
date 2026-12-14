#include "query_ranker.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static int compare_results(const void *a, const void *b)
{
    const ScoreDoc *first = a;
    const ScoreDoc *second = b;

    if (first->score > second->score)
    {
        return -1;
    }

    if (first->score < second->score)
    {
        return 1;
    }

    if (first->doc_id < second->doc_id)
    {
        return -1;
    }

    if (first->doc_id > second->doc_id)
    {
        return 1;
    }

    return 0;
}

static int add_score(ResultSet *rs, int doc_id, int score)
{
    int i;
    int new_capacity;
    ScoreDoc *new_items;

    for (i = 0; i < rs->count; i++)
    {
        if (rs->items[i].doc_id == doc_id)
        {
            if (rs->items[i].score > INT_MAX - score)
            {
                rs->items[i].score = INT_MAX;
            }
            else
            {
                rs->items[i].score += score;
            }

            return 1;
        }
    }

    if (rs->count >= rs->capacity)
    {
        if (rs->capacity > INT_MAX / 2)
        {
            return 0;
        }

        new_capacity = rs->capacity == 0
                       ? 8 : rs->capacity * 2;

        new_items = realloc(rs->items,
                           sizeof(ScoreDoc) * new_capacity);

        if (new_items == NULL)
        {
            return 0;
        }

        rs->items = new_items;
        rs->capacity = new_capacity;
    }

    rs->items[rs->count].doc_id = doc_id;
    rs->items[rs->count].score = score;
    rs->count++;

    return 1;
}

ResultSet *run_query(const InvertedIndex *index,
                     const TokenList *query_tokens)
{
    ResultSet *rs;
    const TermNode *term;
    const Posting *posting;

    int i;
    int j;
    int duplicate;

    rs = malloc(sizeof(ResultSet));

    if (rs == NULL)
    {
        return NULL;
    }

    rs->items = NULL;
    rs->count = 0;
    rs->capacity = 0;

    if (index == NULL || query_tokens == NULL)
    {
        return rs;
    }

    for (i = 0; i < query_tokens->count; i++)
    {
        duplicate = 0;

        for (j = 0; j < i; j++)
        {
            if (strcmp(query_tokens->tokens[i],
                       query_tokens->tokens[j]) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            continue;
        }

        term = index->head;

        while (term != NULL)
        {
            if (strcmp(term->term,
                       query_tokens->tokens[i]) == 0)
            {
                break;
            }

            term = term->next_term;
        }

        if (term == NULL)
        {
            continue;
        }

        posting = term->postings;

        while (posting != NULL)
        {
            if (posting->term_freq > 0)
            {
                if (!add_score(rs,
                               posting->doc_id,
                               posting->term_freq))
                {
                    free_result_set(rs);
                    return NULL;
                }
            }

            posting = posting->next;
        }
    }

    if (rs->count > 1)
    {
        qsort(rs->items,
              rs->count,
              sizeof(ScoreDoc),
              compare_results);
    }

    return rs;
}

void free_result_set(ResultSet *rs)
{
    if (rs == NULL)
    {
        return;
    }

    free(rs->items);
    free(rs);
}

void print_result_set(const ResultSet *rs, int top_n)
{
    int i;
    int limit;

    if (rs == NULL || rs->count == 0)
    {
        printf("No matching documents.\n");
        return;
    }

    if (top_n <= 0 || top_n > rs->count)
    {
        limit = rs->count;
    }
    else
    {
        limit = top_n;
    }

    printf("\nSearch Results:\n");
    printf("Rank\tDocument ID\tScore\n");

    for (i = 0; i < limit; i++)
    {
        printf("%d\t%d\t\t%d\n",
               i + 1,
               rs->items[i].doc_id,
               rs->items[i].score);
    }
}
