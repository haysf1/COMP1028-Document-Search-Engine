#include "tokenizer.h"
#include <stdlib.h>
#include <string.h>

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

