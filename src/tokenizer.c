
#include "tokenizer.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <stdio.h>

static const char *stop_words[] = {
    "a", "an", "and", "are", "as", "at",
    "be", "by", "for", "from", "has", "he",
    "in", "is", "it", "its", "of", "on",
    "that", "the", "to", "was", "were",
    "will", "with"
};

static int is_stop_word(const char *buffer, size_t length)
{
    size_t i;
    size_t stop_word_count =
        sizeof(stop_words) / sizeof(stop_words[0]);

    for (i = 0; i < stop_word_count; i++)
    {
        if (strlen(stop_words[i]) == length &&
            strncmp(buffer, stop_words[i], length) == 0)
        {
            return 1;
        }
    }

    return 0;
}

static int add_token(TokenList *tl, int *capacity,
                     const char *buffer, size_t length)
{
    char *new_token;
    char **new_tokens;
    int new_capacity;

    if (tl == NULL || capacity == NULL ||
        buffer == NULL || length == 0)
    {
        return 1;
    }

    if (is_stop_word(buffer, length))
    {
        return 1;
    }

    if (tl->count == INT_MAX)
    {
        return 0;
    }

    if (tl->count >= *capacity)
    {
        if (*capacity == 0)
        {
            new_capacity = 4;
        }
        else
        {
            if (*capacity > INT_MAX / 2)
            {
                return 0;
            }

            new_capacity = *capacity * 2;
        }

        new_tokens = realloc(
            tl->tokens,
            sizeof(char *) * (size_t)new_capacity
        );

        if (new_tokens == NULL)
        {
            return 0;
        }

        tl->tokens = new_tokens;
        *capacity = new_capacity;
    }

    new_token = malloc(length + 1);

    if (new_token == NULL)
    {
        return 0;
    }

    memcpy(new_token, buffer, length);
    new_token[length] = '\0';

    tl->tokens[tl->count] = new_token;
    tl->count++;

    return 1;
}

void free_token_list(TokenList tl)
{
    int i;

    if (tl.tokens == NULL)
    {
        return;
    }

    for (i = 0; i < tl.count; i++)
    {
        free(tl.tokens[i]);
    }

    free(tl.tokens);
}

TokenList tokenize_text(const char *raw_text)
{
    TokenList result = {NULL, 0};

    size_t input_length;
    size_t buffer_position = 0;
    size_t i;

    int capacity = 0;

    char *buffer;

    if (raw_text == NULL)
    {
        return result;
    }

    input_length = strlen(raw_text);

    buffer = malloc(input_length + 1);

    if (buffer == NULL)
    {
        return result;
    }

    for (i = 0; i < input_length; i++)
    {
        unsigned char ch = (unsigned char)raw_text[i];

        if (isspace(ch) || ispunct(ch))
        {
            if (buffer_position > 0)
            {
                if (!add_token(
                        &result,
                        &capacity,
                        buffer,
                        buffer_position))
                {
                    free(buffer);
                    free_token_list(result);

                    result.tokens = NULL;
                    result.count = 0;

                    return result;
                }

                buffer_position = 0;
            }
        }
        else
        {
            buffer[buffer_position] =
                (char)tolower(ch);

            buffer_position++;
        }
    }

    if (buffer_position > 0)
    {
        if (!add_token(
                &result,
                &capacity,
                buffer,
                buffer_position))
        {
            free(buffer);
            free_token_list(result);

            result.tokens = NULL;
            result.count = 0;

            return result;
        }
    }

    free(buffer);

    return result;
}
/*
 * Count the number of unique words in a token list.
 */
int count_unique_words(TokenList tl)
{
    int unique_count = 0;
    int i;
    int j;
    int found;

    for (i = 0; i < tl.count; i++)
    {
        found = 0;

        for (j = 0; j < i; j++)
        {
            if (strcmp(tl.tokens[i], tl.tokens[j]) == 0)
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            unique_count++;
        }
    }

    return unique_count;
}

/*
 * Get the frequency of a specific word in a token list.
 */
int get_word_frequency(TokenList tl, const char *word)
{
    int frequency = 0;
    int i;

    if (word == NULL)
    {
        return 0;
    }

    for (i = 0; i < tl.count; i++)
    {
        if (strcmp(tl.tokens[i], word) == 0)
        {
            frequency++;
        }
    }

    return frequency;
}

/*
 * Print total token count, unique word count and word frequencies.
 */
void print_token_statistics(TokenList tl)
{
    int i;
    int j;
    int already_printed;

    printf("Total tokens: %d\n", tl.count);
    printf("Unique words: %d\n", count_unique_words(tl));
    printf("\nWord frequencies:\n");

    for (i = 0; i < tl.count; i++)
    {
        already_printed = 0;

        for (j = 0; j < i; j++)
        {
            if (strcmp(tl.tokens[i], tl.tokens[j]) == 0)
            {
                already_printed = 1;
                break;
            }
        }

        if (!already_printed)
        {
            printf("%s: %d\n",
                   tl.tokens[i],
                   get_word_frequency(tl, tl.tokens[i]));
        }
    }
}
