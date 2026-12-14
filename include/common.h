#ifndef COMMON_H
#define COMMON_H

#include <stdlib.h>

/*
 * common.h - shared types used by every module.
 * Everyone must use these definitions; do not redefine them locally.
 */

/* One loaded text document. */
typedef struct Document {
    int doc_id;       /* unique id, starts from 1 */
    char *filename;   /* file name, allocated by loader */
    char *text;       /* raw file content, allocated by loader */
} Document;

/* Dynamic array of documents. */
typedef struct DocumentList {
    Document *docs;
    int count;
    int capacity;
} DocumentList;

/* One posting: a document and how many times a term appears in it. */
typedef struct Posting {
    int doc_id;
    int term_freq;
    struct Posting *next;
} Posting;

/* Dynamic array of processed words (tokens). */
typedef struct TokenList {
    char **tokens;
    int count;
} TokenList;

/* Collection / index statistics for menu show‑stats feature */
typedef struct CollectionStats {
    int total_documents;
    long total_terms;
    int unique_terms;
} CollectionStats;

#endif
