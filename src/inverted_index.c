#include "inverted_index.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* Find an existing term node */
static TermNode *find_term_node(
    const InvertedIndex *index,
    const char *term
)
{
    if (index == NULL || term == NULL)
    {
        return NULL;
    }

    TermNode *current = index->head;
/* Check each term node */
    while (current != NULL)
    {
        if (strcmp(current->term, term) == 0)
        {
            return current;
        }

        current = current->next_term;
    }

    return NULL;
}

/* Copy a string into newly allocated memory */
static char *copy_string(const char *source)
{
    if (source == NULL)
    {
        return NULL;
    }

    size_t length = strlen(source) + 1;

    char *copy = malloc(length);

    if (copy == NULL)
    {
        return NULL;
    }

    memcpy(copy, source, length);

    return copy;
}

/* Find a posting by document ID */
static Posting *find_posting(
    TermNode *term_node,
    int doc_id
)
{
    if (term_node == NULL)
    {
        return NULL;
    }

    Posting *current = term_node->postings;

    while (current != NULL)
    {
        if (current->doc_id == doc_id)
        {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

/* Create an empty inverted index */
InvertedIndex *create_empty_index(void)
{
    InvertedIndex *index = malloc(sizeof(InvertedIndex));

    if (index == NULL)
    {
        return NULL;
    }

    index->head = NULL;
    index->unique_terms_count = 0;

    return index;
}

/* Insert all tokens from one document */
void insert_document(
    InvertedIndex *index,
    int doc_id,
    const TokenList *tokens
)
{
    /* Check that all inputs are valid */
    if (index == NULL || tokens == NULL ||
        tokens->tokens == NULL || doc_id <= 0)
    {
        return;
    }
/* Process each token in the document */
    for (int i = 0; i < tokens->count; i++)
    {
        const char *term = tokens->tokens[i];

        if (term == NULL || term[0] == '\0')
        {
            continue;
        }

        /* Check whether the term already exists */
        TermNode *term_node = find_term_node(index, term);

        if (term_node != NULL)
        {
            /* Check whether this document already has the term */
            Posting *posting = find_posting(term_node, doc_id);

            if (posting != NULL)
            {
                /* Increase term frequency */
                if (posting->term_freq < INT_MAX)
                {
                    posting->term_freq++;
                }
            }
            else
            {
                /* Create a new posting */
                Posting *new_posting = malloc(sizeof(Posting));

                if (new_posting == NULL)
                {
                    return;
                }

                new_posting->doc_id = doc_id;
                new_posting->term_freq = 1;
                new_posting->next = term_node->postings;

                term_node->postings = new_posting;
            }
        }
        else
        {
            /* Create a new term node */
            TermNode *new_term = malloc(sizeof(TermNode));

            if (new_term == NULL)
            {
                return;
            }

            new_term->term = copy_string(term);

            if (new_term->term == NULL)
            {
                free(new_term);
                return;
            }

            /* Create its first posting */
            Posting *new_posting = malloc(sizeof(Posting));

            if (new_posting == NULL)
            {
                free(new_term->term);
                free(new_term);
                return;
            }

            new_posting->doc_id = doc_id;
            new_posting->term_freq = 1;
            new_posting->next = NULL;

            new_term->postings = new_posting;

            /* Insert the term at the beginning of the index */
            new_term->next_term = index->head;
            index->head = new_term;

            index->unique_terms_count++;
        }
    }
}

/* Look up a term and return its posting list */
Posting *lookup_term(
    const InvertedIndex *index,
    const char *term
)
{
    if (index == NULL || term == NULL)
    {
        return NULL;
    }

    TermNode *term_node = find_term_node(index, term);

    if (term_node == NULL)
    {
        return NULL;
    }

    return term_node->postings;
}

/* Calculate index statistics */
void get_index_statistics(
    const InvertedIndex *index,
    CollectionStats *out_stats
)
{
    if (out_stats == NULL)
    {
        return;
    }

    out_stats->total_terms = 0;
    out_stats->unique_terms = 0;

    if (index == NULL)
    {
        return;
    }

    TermNode *current_term = index->head;

    while (current_term != NULL)
    {
        out_stats->unique_terms++;

        Posting *current_posting = current_term->postings;

        while (current_posting != NULL)
        {
            out_stats->total_terms += current_posting->term_freq;

            current_posting = current_posting->next;
        }

        current_term = current_term->next_term;
    }
}

/* Free the entire inverted index */
void free_entire_index(InvertedIndex *index)
{
    if (index == NULL)
    {
        return;
    }

    TermNode *current_term = index->head;

    while (current_term != NULL)
    {
        TermNode *next_term = current_term->next_term;

        /* Free the posting list */
        Posting *current_posting = current_term->postings;

        while (current_posting != NULL)
        {
            Posting *next_posting = current_posting->next;

            free(current_posting);

            current_posting = next_posting;
        }

        /* Free the term string and term node */
        free(current_term->term);
        free(current_term);

        current_term = next_term;
    }

    /* Finally free the index itself */
    free(index);
}

/* Print the entire index for debugging */
void print_index(const InvertedIndex *index)
{
    if (index == NULL)
    {
        printf("Inverted index is empty.\n");
        return;
    }

    TermNode *current_term = index->head;

    printf("========== Inverted Index ==========\n");
 /* Print each term and its posting list */
    while (current_term != NULL)
    {
        printf("%s: ", current_term->term);

        Posting *current_posting = current_term->postings;

        while (current_posting != NULL)
        {
            printf(
                "[doc_id=%d, term_freq=%d]",
                current_posting->doc_id,
                current_posting->term_freq
            );

            current_posting = current_posting->next;

            if (current_posting != NULL)
            {
                printf(" -> ");
            }
        }

        printf("\n");

        current_term = current_term->next_term;
    }

    printf("====================================\n");
}
