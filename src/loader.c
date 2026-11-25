#include "loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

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

