#include "loader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>
#endif

static char *duplicate_string(const char *source)
{
    size_t length;
    char *copy;

    if (source == NULL)
    {
        return NULL;
    }

    length = strlen(source);

    if (length == SIZE_MAX)
    {
        return NULL;
    }

    copy = malloc(length + 1);

    if (copy == NULL)
    {
        return NULL;
    }

    memcpy(copy, source, length + 1);

    return copy;
}

static char *build_path(const char *dir_path, const char *filename)
{
    size_t dir_length;
    size_t filename_length;
    size_t separator_length;
    size_t total_length;
    char separator;
    char *full_path;

    if (dir_path == NULL || filename == NULL)
    {
        return NULL;
    }

    dir_length = strlen(dir_path);
    filename_length = strlen(filename);

#ifdef _WIN32
    separator = '\\';

    if (dir_length > 0 &&
        (dir_path[dir_length - 1] == '\\' ||
         dir_path[dir_length - 1] == '/'))
    {
        separator_length = 0;
    }
    else
    {
        separator_length = 1;
    }
#else
    separator = '/';

    if (dir_length > 0 && dir_path[dir_length - 1] == '/')
    {
        separator_length = 0;
    }
    else
    {
        separator_length = 1;
    }
#endif

    if (dir_length > SIZE_MAX - separator_length)
    {
        return NULL;
    }

    total_length = dir_length + separator_length;

    if (filename_length > SIZE_MAX - total_length - 1)
    {
        return NULL;
    }

    total_length += filename_length;

    full_path = malloc(total_length + 1);

    if (full_path == NULL)
    {
        return NULL;
    }

    memcpy(full_path, dir_path, dir_length);

    if (separator_length == 1)
    {
        full_path[dir_length] = separator;
    }

    memcpy(
        full_path + dir_length + separator_length,
        filename,
        filename_length
    );

    full_path[total_length] = '\0';

    return full_path;
}

static int expand_document_list(DocumentList *list)
{
    int new_cap;
    Document *new_docs;

    if (list == NULL)
    {
        return 0;
    }

    if (list->capacity == 0)
    {
        new_cap = 4;
    }
    else
    {
        if (list->capacity > INT_MAX / 2)
        {
            return 0;
        }

        new_cap = list->capacity * 2;
    }

    if ((size_t)new_cap > SIZE_MAX / sizeof(Document))
    {
        return 0;
    }

    new_docs = realloc(
        list->docs,
        sizeof(Document) * (size_t)new_cap
    );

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
    DocumentList *list;

    list = malloc(sizeof(DocumentList));

    if (list == NULL)
    {
        return NULL;
    }

    list->docs = NULL;
    list->count = 0;
    list->capacity = 0;

    return list;
}

static char *read_entire_file(const char *filepath)
{
    FILE *fp;
    long file_size;
    size_t read_bytes;
    char *buffer;
    int close_result;

    if (filepath == NULL)
    {
        return NULL;
    }

    fp = fopen(filepath, "rb");

    if (fp == NULL)
    {
        return NULL;
    }

    if (fseek(fp, 0L, SEEK_END) != 0)
    {
        fclose(fp);
        return NULL;
    }

    file_size = ftell(fp);

    if (file_size < 0)
    {
        fclose(fp);
        return NULL;
    }

    if ((uintmax_t)file_size > (uintmax_t)(SIZE_MAX - 1))
    {
        fclose(fp);
        return NULL;
    }

    if (fseek(fp, 0L, SEEK_SET) != 0)
    {
        fclose(fp);
        return NULL;
    }

    buffer = malloc((size_t)file_size + 1);

    if (buffer == NULL)
    {
        fclose(fp);
        return NULL;
    }

    read_bytes = fread(
        buffer,
        sizeof(char),
        (size_t)file_size,
        fp
    );

    if (read_bytes != (size_t)file_size || ferror(fp))
    {
        free(buffer);
        fclose(fp);
        return NULL;
    }

    buffer[read_bytes] = '\0';

    close_result = fclose(fp);

    if (close_result != 0)
    {
        free(buffer);
        return NULL;
    }

    return buffer;
}

static int add_document(
    DocumentList *list,
    int doc_id,
    const char *base_filename,
    const char *full_filepath
)
{
    Document *new_doc;

    if (list == NULL ||
        base_filename == NULL ||
        full_filepath == NULL)
    {
        return 0;
    }

    if (list->count >= list->capacity)
    {
        if (!expand_document_list(list))
        {
            return 0;
        }
    }

    new_doc = &list->docs[list->count];

    new_doc->doc_id = doc_id;
    new_doc->filename = NULL;
    new_doc->text = NULL;

    new_doc->filename = duplicate_string(base_filename);

    if (new_doc->filename == NULL)
    {
        return 0;
    }

    new_doc->text = read_entire_file(full_filepath);

    if (new_doc->text == NULL)
    {
        free(new_doc->filename);
        new_doc->filename = NULL;

        return 0;
    }

    list->count++;

    return 1;
}

void free_document_list(DocumentList *list)
{
    int i;

    if (list == NULL)
    {
        return;
    }

    for (i = 0; i < list->count; i++)
    {
        free(list->docs[i].filename);
        free(list->docs[i].text);
    }

    free(list->docs);
    free(list);
}

DocumentList *load_documents(const char *dir_path)
{
    DocumentList *doc_list;

    if (dir_path == NULL)
    {
        return NULL;
    }

    doc_list = create_empty_document_list();

    if (doc_list == NULL)
    {
        return NULL;
    }

#ifdef _WIN32

    {
        char *search_path;
        HANDLE hFind;
        WIN32_FIND_DATAA findData;

        search_path = build_path(dir_path, "*");

        if (search_path == NULL)
        {
            free_document_list(doc_list);
            return NULL;
        }

        hFind = FindFirstFileA(search_path, &findData);

        free(search_path);

        if (hFind == INVALID_HANDLE_VALUE)
        {
            free_document_list(doc_list);
            return NULL;
        }

        for (;;)
        {
            const char *fname;
            size_t name_len;
            char *full_path;

            fname = findData.cFileName;

            if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            {
                name_len = strlen(fname);

                if (name_len > 4 &&
                    strcmp(fname + name_len - 4, ".txt") == 0)
                {
                    full_path = build_path(dir_path, fname);

                    if (full_path == NULL)
                    {
                        FindClose(hFind);
                        free_document_list(doc_list);
                        return NULL;
                    }

                    if (!add_document(
                            doc_list,
                            doc_list->count + 1,
                            fname,
                            full_path))
                    {
                        free(full_path);
                        FindClose(hFind);
                        free_document_list(doc_list);
                        return NULL;
                    }

                    free(full_path);
                }
            }

            if (FindNextFileA(hFind, &findData) == 0)
            {
                DWORD error_code;

                error_code = GetLastError();

                if (error_code != ERROR_NO_MORE_FILES)
                {
                    FindClose(hFind);
                    free_document_list(doc_list);
                    return NULL;
                }

                break;
            }
        }

        FindClose(hFind);
    }

#else

    {
        DIR *dir;
        struct dirent *entry;

        dir = opendir(dir_path);

        if (dir == NULL)
        {
            free_document_list(doc_list);
            return NULL;
        }

        for (;;)
        {
            const char *fname;
            size_t name_len;
            char *full_path;
            struct stat file_info;

            errno = 0;
            entry = readdir(dir);

            if (entry == NULL)
            {
                if (errno != 0)
                {
                    closedir(dir);
                    free_document_list(doc_list);
                    return NULL;
                }

                break;
            }

            fname = entry->d_name;

            if (strcmp(fname, ".") == 0 ||
                strcmp(fname, "..") == 0)
            {
                continue;
            }

            name_len = strlen(fname);

            if (name_len <= 4 ||
                strcmp(fname + name_len - 4, ".txt") != 0)
            {
                continue;
            }

            full_path = build_path(dir_path, fname);

            if (full_path == NULL)
            {
                closedir(dir);
                free_document_list(doc_list);
                return NULL;
            }

            if (stat(full_path, &file_info) != 0 ||
                !S_ISREG(file_info.st_mode))
            {
                free(full_path);
                continue;
            }

            if (!add_document(
                    doc_list,
                    doc_list->count + 1,
                    fname,
                    full_path))
            {
                free(full_path);
                closedir(dir);
                free_document_list(doc_list);
                return NULL;
            }

            free(full_path);
        }

        closedir(dir);
    }

#endif

    return doc_list;
}
