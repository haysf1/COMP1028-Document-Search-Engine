#include "loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

static int expand_document_list(DocumentList *list)
{
    if (list == NULL)
        return 0;

    int new_cap;
    if (list->capacity == 0)
    {
        new_cap = 4;
    }
    else
    {
        new_cap = list->capacity * 2;
    }

    Document *new_docs = realloc(list->docs, sizeof(Document) * (size_t)new_cap);
    if (new_docs == NULL)
    {
        return 0;
    }
    list->docs = new_docs;
    list->capacity = new_cap;
    return 1;
}

static DocumentList *create_empty_document_list(void)
{
    DocumentList *lst = malloc(sizeof(DocumentList));
    if (!lst)
        return NULL;
    lst->docs = NULL;
    lst->count = 0;
    lst->capacity = 0;
    return lst;
}

static char *read_entire_file(const char *filepath)
{
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL)
    {
        return NULL;
    }

    fseek(fp, 0L, SEEK_END);
    long fsize = ftell(fp);
    rewind(fp);

    char *buf = malloc((size_t)fsize + 1);
    if (buf == NULL)
    {
        fclose(fp);
        return NULL;
    }

    size_t read_bytes = fread(buf, sizeof(char), (size_t)fsize, fp);
    fclose(fp);
    return buf;
}

void free_document_list(DocumentList *list)
{
    if (list == NULL)
    {
        return;
    }
    for (int i = 0; i < list->count; i++)
    {
        Document *doc = &list->docs[i];
        free(doc->filename);
        free(doc->text);
    }
    free(list->docs);
    free(list);
}

DocumentList *load_documents(const char *dir_path)
{
    (void) dir_path;
    return NULL;
}
