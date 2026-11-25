#include "tokenizer.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static char to_lower_char(char c)
{
    return (char)tolower((unsigned char)c);
}

static int is_separator(char c)
{
    if (c == ' ' || c == '\n' || c == '\r' || c == '\t')
        return 1;
    if (c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':')
        return 1;
    if (c == '(' || c == ')' || c == '"' || c == '\'' || c == '-' || c == '/' || c == '\\')
        return 1;
    return 0;
}

static int ensure_capacity(TokenList *tl, int *cap)
{
    if (tl->count < *cap)
        return 1;

    int new_cap = (*cap == 0) ? 4 : *cap * 2;
    char **new_tokens = realloc(tl->tokens, sizeof(char*) * (size_t)new_cap);
    tl->tokens = new_tokens;
    *cap = new_cap;
    return 1;
}

static int add_token(TokenList *tl, int *cap, const char *tok)
{
    if (tl == NULL || tok == NULL || tok[0] == '\0')
        return 0;

    if (!ensure_capacity(tl, cap))
        return 0;

    tl->tokens[tl->count] = strdup(tok);
    if (tl->tokens[tl->count] == NULL)
        return 0;

    tl->count += 1;
    return 1;
}

void free_token_list(TokenList tl)
{
    for (int i = 0; i < tl.count; i++)
    {
        free(tl.tokens[i]);
    }
    free(tl.tokens);
}

TokenList tokenize_text(const char* raw_text)
{
    TokenList result = {NULL, 0};
    int cap = 0;
    char buf[256];
    int buf_pos = 0;

    size_t len = strlen(raw_text);

    for (size_t i = 0; i < len; i++)
    {
        char ch = to_lower_char(raw_text[i]);

        if (is_separator(ch))
        {
            if (buf_pos > 0)
            {
                /* TODO: hand buf to add_token, then reset buf_pos */
                buf_pos = 0;
            }
        }
        else
        {
            buf[buf_pos++] = ch;
        }
    }

    return result;
}

