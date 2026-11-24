#include "tokenizer.h"

TokenList tokenize_text(const char* raw_text)
{
    /* TODO: implement in feature‑tokenizer branch
     * steps: lowercase, remove punctuation, split tokens, skip empty tokens
     * return stack‑allocated TokenList, inner tokens is heap‑allocated
     */
    TokenList result = {NULL, 0};
    (void) raw_text;
    return result;
}

void free_token_list(TokenList tl)
{
    /* TODO: implement in feature‑tokenizer branch
     * free each token string, then tokens array
     * DO NOT free &tl ! tl is stack‑allocated struct
     */
    (void) tl;
}
