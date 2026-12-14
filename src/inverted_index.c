#include "inverted_index.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <errno.h>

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
    if (index == NULL || tokens == NULL ||
        tokens->tokens == NULL || doc_id <= 0)
    {
        return;
    }

    for (int i = 0; i < tokens->count; i++)
    {
        const char *term = tokens->tokens[i];

        if (term == NULL || term[0] == '\0')
        {
            continue;
        }

        TermNode *term_node = find_term_node(index, term);

        if (term_node != NULL)
        {
            Posting *posting = find_posting(term_node, doc_id);

            if (posting != NULL)
            {
                if (posting->term_freq < INT_MAX)
                {
                    posting->term_freq++;
                }
            }
            else
            {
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
        Posting *current_posting = current_term->postings;

        while (current_posting != NULL)
        {
            Posting *next_posting = current_posting->next;
            free(current_posting);
            current_posting = next_posting;
        }

        free(current_term->term);
        free(current_term);

        current_term = next_term;
    }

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

/* Read one whitespace-delimited token safely */
static int read_index_token(
    FILE *file,
    char *buffer,
    size_t size
)
{
    int ch;
    size_t length = 0;

    if (file == NULL || buffer == NULL || size < 2)
    {
        return 0;
    }

    /* Skip leading whitespace */
    do
    {
        ch = fgetc(file);

        if (ch == EOF)
        {
            return 0;
        }
    }
    while (isspace((unsigned char)ch));

    /* Read the token */
    while (ch != EOF && !isspace((unsigned char)ch))
    {
        if (length >= size - 1)
        {
            /* Consume the rest of an oversized token */
            while ((ch = fgetc(file)) != EOF &&
                   !isspace((unsigned char)ch))
            {
            }

            return 0;
        }

        buffer[length++] = (char)ch;
        ch = fgetc(file);
    }

    if (ch == EOF && ferror(file))
    {
        return 0;
    }

    buffer[length] = '\0';

    return 1;
}

/* Read a non-negative integer */
static int read_index_nonnegative_integer(
    FILE *file,
    int *value
)
{
    char buffer[64];
    char *end;
    long number;

    if (!read_index_token(file, buffer, sizeof(buffer)))
    {
        return 0;
    }

    errno = 0;
    number = strtol(buffer, &end, 10);

    if (errno == ERANGE || end == buffer ||
        *end != '\0' || number < 0 || number > INT_MAX)
    {
        return 0;
    }

    *value = (int)number;

    return 1;
}

/* Read a positive integer */
static int read_index_positive_integer(
    FILE *file,
    int *value
)
{
    if (!read_index_nonnegative_integer(file, value))
    {
        return 0;
    }

    return *value > 0;
}

/* Save the inverted index in a text file */
int save_index_to_file(
    const InvertedIndex *index,
    const char *path
)
{
    FILE *file;
    TermNode *term_node;
    Posting *posting;
    int term_count = 0;
    int posting_count;
    int status = 0;

    if (index == NULL || path == NULL || path[0] == '\0')
    {
        return -1;
    }

    /* Validate the index before saving */
    term_node = index->head;

    while (term_node != NULL)
    {
        if (term_node->term == NULL ||
            term_node->term[0] == '\0')
        {
            return -1;
        }

        for (size_t i = 0; term_node->term[i] != '\0'; i++)
        {
            if (isspace((unsigned char)term_node->term[i]))
            {
                return -1;
            }
        }

        if (find_term_node(index, term_node->term) != term_node)
        {
            return -1;
        }

        posting_count = 0;
        posting = term_node->postings;

        while (posting != NULL)
        {
            if (posting->doc_id <= 0 ||
                posting->term_freq <= 0 ||
                posting_count == INT_MAX)
            {
                return -1;
            }

            if (find_posting(term_node, posting->doc_id) != posting)
            {
                return -1;
            }

            posting_count++;
            posting = posting->next;
        }

        if (posting_count == 0 || term_count == INT_MAX)
        {
            return -1;
        }

        term_count++;
        term_node = term_node->next_term;
    }

    if (term_count != index->unique_terms_count)
    {
        return -1;
    }

    file = fopen(path, "w");

    if (file == NULL)
    {
        return -1;
    }

    if (fprintf(file, "DOCSEARCH_INDEX 1\n") < 0 ||
        fprintf(file, "TERMS %d\n", term_count) < 0)
    {
        status = -1;
    }

    term_node = index->head;

    while (term_node != NULL && status == 0)
    {
        posting_count = 0;
        posting = term_node->postings;

        while (posting != NULL)
        {
            posting_count++;
            posting = posting->next;
        }

        if (fprintf(file, "TERM %s %d\n",
                    term_node->term, posting_count) < 0)
        {
            status = -1;
            break;
        }

        posting = term_node->postings;

        while (posting != NULL)
        {
            if (fprintf(file, "POST %d %d\n",
                        posting->doc_id,
                        posting->term_freq) < 0)
            {
                status = -1;
                break;
            }

            posting = posting->next;
        }

        term_node = term_node->next_term;
    }

    if (status == 0 && fprintf(file, "ENDINDEX\n") < 0)
    {
        status = -1;
    }

    if (ferror(file))
    {
        status = -1;
    }

    if (fclose(file) == EOF)
    {
        status = -1;
    }

    return status;
}

/* Load an inverted index from a text file */
InvertedIndex *load_index_from_file(const char *path)
{
    FILE *file;
    InvertedIndex *new_index;
    TermNode *last_term = NULL;
    Posting *last_posting;
    TermNode *term_node;
    char token[4096];
    int version;
    int term_count;
    int posting_count;
    int doc_id;
    int term_freq;

    if (path == NULL || path[0] == '\0')
    {
        return NULL;
    }

    file = fopen(path, "r");

    if (file == NULL)
    {
        return NULL;
    }

    /* Validate the file header and version */
    if (!read_index_token(file, token, sizeof(token)) ||
        strcmp(token, "DOCSEARCH_INDEX") != 0 ||
        !read_index_positive_integer(file, &version) ||
        version != 1)
    {
        fclose(file);
        return NULL;
    }

    /* Read the number of terms (zero is allowed) */
    if (!read_index_token(file, token, sizeof(token)) ||
        strcmp(token, "TERMS") != 0 ||
        !read_index_nonnegative_integer(file, &term_count))
    {
        fclose(file);
        return NULL;
    }

    new_index = create_empty_index();

    if (new_index == NULL)
    {
        fclose(file);
        return NULL;
    }

    /* Read every term and its postings */
    for (int i = 0; i < term_count; i++)
    {
        if (!read_index_token(file, token, sizeof(token)) ||
            strcmp(token, "TERM") != 0 ||
            !read_index_token(file, token, sizeof(token)) ||
            !read_index_positive_integer(file, &posting_count) ||
            find_term_node(new_index, token) != NULL)
        {
            goto load_error;
        }

        term_node = malloc(sizeof(TermNode));

        if (term_node == NULL)
        {
            goto load_error;
        }

        term_node->term = copy_string(token);

        if (term_node->term == NULL)
        {
            free(term_node);
            goto load_error;
        }

        term_node->postings = NULL;
        term_node->next_term = NULL;

        if (last_term == NULL)
        {
            new_index->head = term_node;
        }
        else
        {
            last_term->next_term = term_node;
        }

        last_term = term_node;
        new_index->unique_terms_count++;

        last_posting = NULL;

        /* Read all postings for this term */
        for (int j = 0; j < posting_count; j++)
        {
            if (!read_index_token(file, token, sizeof(token)) ||
                strcmp(token, "POST") != 0 ||
                !read_index_positive_integer(file, &doc_id) ||
                !read_index_positive_integer(file, &term_freq))
            {
                goto load_error;
            }

            if (find_posting(term_node, doc_id) != NULL)
            {
                goto load_error;
            }

            Posting *new_posting = malloc(sizeof(Posting));

            if (new_posting == NULL)
            {
                goto load_error;
            }

            new_posting->doc_id = doc_id;
            new_posting->term_freq = term_freq;
            new_posting->next = NULL;

            if (last_posting == NULL)
            {
                term_node->postings = new_posting;
            }
            else
            {
                last_posting->next = new_posting;
            }

            last_posting = new_posting;
        }
    }

    /* Validate the end marker */
    if (!read_index_token(file, token, sizeof(token)) ||
        strcmp(token, "ENDINDEX") != 0)
    {
        goto load_error;
    }

    /* Reject any additional data after the end marker */
    if (read_index_token(file, token, sizeof(token)) ||
        ferror(file))
    {
        goto load_error;
    }

    if (fclose(file) == EOF)
    {
        free_entire_index(new_index);
        return NULL;
    }

    return new_index;

load_error:
    fclose(file);
    free_entire_index(new_index);

    return NULL;
}
