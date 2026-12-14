#ifndef LOADER_H
#define LOADER_H

#include "common.h"

/*
 * Loader module (Member A).
 * Reads every .txt file in a directory and stores its raw text.
 * Return value: heap‑allocated DocumentList*.
 * Returns NULL if directory cannot be opened / critical allocation failure.
 * Each document gets doc_id starting from 1.
 * Call free_document_list() to release ALL memory.
 */

/*
 * Load all regular .txt files from dir_path.
 * Each document gets a doc_id starting from 1.
 * Returns NULL if the directory cannot be opened.
 */
DocumentList *load_documents(const char *dir_path);

/*
 * Free: outer DocumentList struct, each filename string, each text string, docs dynamic array.
 * Safe to pass NULL pointer.
 */
void free_document_list(DocumentList *list);

#endif
