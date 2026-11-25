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

static int add_document(DocumentList *list, int doc_id, const char *base_filename, const char *full_filepath)
{
    if (list == NULL || base_filename == NULL || full_filepath == NULL)
        return 0;

    if (list->count >= list->capacity)
    {
        if (!expand_document_list(list))
            return 0;
    }

    Document *new_doc = &list->docs[list->count];
    new_doc->doc_id = doc_id;

    new_doc->filename = strdup(base_filename);
    if (new_doc->filename == NULL)
        return 0;

    new_doc->text = read_entire_file(full_filepath);
    if (new_doc->text == NULL)
    {
        return 0;
    }

    list->count += 1;
    return 1;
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
    if (dir_path == NULL)
        return NULL;

    DocumentList *doc_list = create_empty_document_list();
    if (doc_list == NULL)
    {
        return NULL;
    }

#ifdef _WIN32
    char search_path[1024];
    _snprintf(search_path, sizeof(search_path), "%s\\*.*", dir_path);

    HANDLE hFind;
    WIN32_FIND_DATAA findData;
    hFind = FindFirstFileA(search_path, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
    {
        return NULL;
    }

    do
    {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            const char *fname = findData.cFileName;
            size_t name_len = strlen(fname);
            if (name_len > 4 && strcmp(fname + name_len - 4, ".txt") == 0)
            {
                char full_path[1024];
                _snprintf(full_path, sizeof(full_path), "%s\\%s", dir_path, findData.cFileName);
                int new_id = doc_list->count + 1;
                int ok = add_document(doc_list, new_id, findData.cFileName, full_path);
                (void)ok;
            }
        }
    } while (FindNextFileA(hFind, &findData) != 0);

    FindClose(hFind);

#else
    DIR *dir = opendir(dir_path);
    if (dir == NULL)
    {
        return NULL;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL)
    {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        size_t name_len = strlen(entry->d_name);
        if (name_len > 4 && strcmp(entry->d_name + name_len - 4, ".txt") == 0)
        {
            char full_path[1024];
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
            int new_id = doc_list->count + 1;
            int ok = add_document(doc_list, new_id, entry->d_name, full_path);
            (void)ok;
        }
    }
    closedir(dir);
#endif

    return doc_list;
}
