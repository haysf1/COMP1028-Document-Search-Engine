#include "query_ranker.h"
#include "tokenizer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* Sort by descending score, then ascending document ID. */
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

/* Add a document score, expanding the result array when necessary. */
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

/* Create an empty result set. */
static ResultSet *create_result_set(void)
{
    ResultSet *rs = malloc(sizeof(ResultSet));

    if (rs == NULL)
    {
        return NULL;
    }

    rs->items = NULL;
    rs->count = 0;
    rs->capacity = 0;

    return rs;
}

/* Sort results if more than one document matched. */
static void sort_results(ResultSet *rs)
{
    if (rs->count > 1)
    {
        qsort(rs->items,
              rs->count,
              sizeof(ScoreDoc),
              compare_results);
    }
}

/* Search using the inverted index. */
ResultSet *run_query(const InvertedIndex *index,
                     const TokenList *query_tokens)
{
    ResultSet *rs;
    const TermNode *term;
    const Posting *posting;

    int i;
    int j;
    int duplicate;

    rs = create_result_set();

    if (rs == NULL)
    {
        return NULL;
    }

    if (index == NULL || query_tokens == NULL)
    {
        return rs;
    }

    if (query_tokens->count > 0 && query_tokens->tokens == NULL)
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

    sort_results(rs);

    return rs;
}

/*
 * Search by scanning every document.
 * Each document is tokenized again for every query.
 */
ResultSet *run_query_linear_scan(const DocumentList *docs,
                                 const TokenList *query_tokens)
{
    ResultSet *rs;
    TokenList document_tokens;

    int i;
    int j;
    int k;
    int duplicate;
    int score;
    int term_frequency;

    rs = create_result_set();

    if (rs == NULL)
    {
        return NULL;
    }

    if (docs == NULL || query_tokens == NULL)
    {
        return rs;
    }

    if (query_tokens->count > 0 && query_tokens->tokens == NULL)
    {
        return rs;
    }

    for (i = 0; i < docs->count; i++)
    {
        /* Tokenize the current document for this query. */
        document_tokens = tokenize_text(
            docs->docs[i].text != NULL ? docs->docs[i].text : ""
        );

        score = 0;

        /* Process each distinct query term only once. */
        for (j = 0; j < query_tokens->count; j++)
        {
            duplicate = 0;

            for (k = 0; k < j; k++)
            {
                if (strcmp(query_tokens->tokens[j],
                           query_tokens->tokens[k]) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate)
            {
                continue;
            }

            /* Count this query term in the document. */
            term_frequency = 0;

            for (k = 0; k < document_tokens.count; k++)
            {
                if (strcmp(document_tokens.tokens[k],
                           query_tokens->tokens[j]) == 0)
                {
                    if (term_frequency < INT_MAX)
                    {
                        term_frequency++;
                    }
                }
            }

            /* Add the term frequency with overflow protection. */
            if (score > INT_MAX - term_frequency)
            {
                score = INT_MAX;
            }
            else
            {
                score += term_frequency;
            }
        }

        /* Only documents with a positive score are returned. */
        if (score > 0)
        {
            if (!add_score(rs, docs->docs[i].doc_id, score))
            {
                free_token_list(document_tokens);
                free_result_set(rs);
                return NULL;
            }
        }

        /* Release the tokens created for this document. */
        free_token_list(document_tokens);
    }

    sort_results(rs);

    return rs;
}

/* Release all memory owned by a result set. */
void free_result_set(ResultSet *rs)
{
    if (rs == NULL)
    {
        return;
    }

    free(rs->items);
    free(rs);
}

/* Print search results. */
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
