#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "common.h"
#include <ctype.h>

/*
 * Tokenizer module (Member B).
 * Applied to BOTH document text AND user query string (coursework requirement: identical normalization rule).
 * Processing steps:
 *  1. Convert all alphabetic characters to lowercase
 *  2. Remove punctuation characters
 *  3. Split input into separate tokens
 *  4. Discard any empty tokens produced by multiple separators
 *
 * @param raw_text: input null‑terminated C string, can be document or user query
 * @return TokenList struct (returned on stack).
 *         Inner tokens array is heap‑allocated.
 * Call free_token_list() to release heap‑allocated inner token strings.
 * TokenList struct itself lives on stack, do NOT free the struct itself.
 */
TokenList tokenize_text(const char* raw_text);

/*
 * Release heap‑allocated token strings inside TokenList.
 * The TokenList struct itself is stack‑allocated, do NOT free tl itself.
 */
void free_token_list(TokenList tl);

#endif
