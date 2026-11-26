#include "tokenizer.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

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

