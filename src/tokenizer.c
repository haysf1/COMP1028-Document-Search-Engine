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
    (void) raw_text;
    return result;
}
