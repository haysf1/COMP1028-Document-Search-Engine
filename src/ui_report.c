
#include "ui_report.h"
#include "loader.h"
#include "tokenizer.h"
#include "inverted_index.h"
#include "query_ranker.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

static int read_input(char *buffer, int size)
{
    int ch;

    if (fgets(buffer, size, stdin) == NULL)
    {
        return 0;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin))
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        buffer[0] = '\0';
        printf("Input too long.\n");
        return -1;
    }

    buffer[strcspn(buffer, "\r\n")] = '\0';
    return 1;
}

static const char *document_name(const DocumentList *docs, int doc_id)
{
    int i;

    for (i = 0; i < docs->count; i++)
    {
        if (docs->items[i].doc_id == doc_id)
        {
            const char *name = docs->items[i].filename;
            return name != NULL ? name : "Unknown document";
        }
    }

    return "Unknown document";
}

static void display_results(const DocumentList *docs,
                            const ResultSet *rs, int top_n)
{
    int i;
    int limit;

    if (rs->count == 0)
    {
        printf("No matching documents.\n");
        return;
    }

    limit = top_n <= 0 || top_n > rs->count
            ? rs->count : top_n;

    printf("Rank\tDocument ID\tScore\tFilename\n");

    for (i = 0; i < limit; i++)
    {
        printf("%d\t%d\t\t%d\t%s\n",
               i + 1,
               rs->items[i].doc_id,
               rs->items[i].score,
               document_name(docs, rs->items[i].doc_id));
    }
}

static void display_menu(void)
{
    printf("\n========================\n");
    printf("    Document Search Engine\n");
    printf("========================\n");
    printf("1. Load Collection\n");
    printf("2. Build Index\n");
    printf("3. Show Statistics\n");
    printf("4. Search Documents\n");
    printf("5. Save Report\n");
    printf("6. Exit\n");
    printf("========================\n");
    printf("Enter your choice: ");
}

void run_menu(InvertedIndex *index, DocumentList *docs)
{
    char input[1024];
    char path[512];
    char query[1024];

    int running = 1;
    int documents_loaded = 0;
    int index_built = 0;
    int top_n = 5;
    int input_status;

    long requested;
    char *end;

    ResultSet *last_results = NULL;
    TokenList query_tokens;

    if (index == NULL || docs == NULL)
    {
        printf("Error: Invalid system data.\n");
        return;
    }

    while (running)
    {
        display_menu();

        input_status = read_input(input, sizeof(input));

        if (input_status == 0)
        {
            break;
        }

        if (input_status < 0)
        {
            continue;
        }

        if (strlen(input) != 1)
        {
            printf("Invalid choice. Please enter 1 to 6.\n");
            continue;
        }

        switch (input[0])
        {
            case '1':

                printf("Enter document collection path: ");

                input_status = read_input(path, sizeof(path));

                if (input_status <= 0)
                {
                    if (input_status == 0)
                    {
                        running = 0;
                    }

                    break;
                }

                if (path[0] == '\0')
                {
                    printf("Invalid path.\n");
                    break;
                }

                free_result_set(last_results);
                last_results = NULL;

                documents_loaded = 0;
                index_built = 0;

                if (load_collection(docs, path) == 0)
                {
                    documents_loaded = 1;
                    printf("Documents loaded successfully.\n");
                }
                else
                {
                    printf("Failed to load documents.\n");
                }

                break;

            case '2':

                if (!documents_loaded)
                {
                    printf("Please load documents first.\n");
                    break;
                }

                free_result_set(last_results);
                last_results = NULL;

                index_built = 0;

                if (build_index(index, docs) == 0)
                {
                    index_built = 1;
                    printf("Index built successfully.\n");
                }
                else
                {
                    printf("Failed to build index.\n");
                }

                break;

            case '3':

                if (!documents_loaded)
                {
                    printf("No documents loaded.\n");
                    break;
                }

                printf("\n-- Collection Statistics --\n");

                printf("Total documents: %d\n",
                       docs->count);

                if (index_built)
                {
                    printf("Unique indexed terms: %d\n",
                           index->term_count);
                }
                else
                {
                    printf("Index has not been built.\n");
                }

                break;

            case '4':

                if (!index_built)
                {
                    printf("Please build the index first.\n");
                    break;
                }

                printf("Enter search keywords: ");

                input_status = read_input(query, sizeof(query));

                if (input_status <= 0)
                {
                    if (input_status == 0)
                    {
                        running = 0;
                    }

                    break;
                }

                free_result_set(last_results);
                last_results = NULL;

                if (query[0] == '\0')
                {
                    printf("Search query cannot be empty.\n");
                    break;
                }

                query_tokens = tokenize_text(query);

                if (query_tokens.count == 0)
                {
                    printf("No valid search terms.\n");
                    free_token_list(query_tokens);
                    break;
                }

                last_results = run_query(index, &query_tokens);

                free_token_list(query_tokens);

                if (last_results == NULL)
                {
                    printf("Search failed.\n");
                }
                else
                {
                    printf("Enter top N (0 for all, Enter for 5): ");

                    input_status = read_input(input, sizeof(input));

                    if (input_status == 0)
                    {
                        running = 0;
                        break;
                    }

                    top_n = 5;

                    if (input_status > 0 && input[0] != '\0')
                    {
                        errno = 0;

                        requested = strtol(input, &end, 10);

                        if (errno == 0 && *end == '\0' &&
                            requested >= 0 && requested <= INT_MAX)
                        {
                            top_n = (int)requested;
                        }
                        else
                        {
                            printf("Invalid top N. Using 5.\n");
                        }
                    }

                    display_results(docs, last_results, top_n);
                }

                break;

            case '5':

                if (!documents_loaded || !index_built)
                {
                    printf("Please load documents and build the index first.\n");
                    break;
                }

                printf("Enter report file name: ");

                input_status = read_input(path, sizeof(path));

                if (input_status <= 0)
                {
                    if (input_status == 0)
                    {
                        running = 0;
                    }

                    break;
                }

                if (path[0] == '\0')
                {
                    strcpy(path, "report.txt");
                }

                if (save_report(docs, index, last_results, path) == 0)
                {
                    printf("Report saved successfully.\n");
                }
                else
                {
                    printf("Failed to save report.\n");
                }

                break;

            case '6':

                running = 0;
                printf("Exiting the program.\n");

                break;

            default:

                printf("Invalid choice. Please enter 1 to 6.\n");

                break;
        }
    }

    free_result_set(last_results);
}

int save_report(const DocumentList *docs,
                const InvertedIndex *index,
                const ResultSet *last_results,
                const char *path)
{
    FILE *file;
    int i;
    int status = 0;

    if (docs == NULL || index == NULL ||
        path == NULL || path[0] == '\0')
    {
        return -1;
    }

    file = fopen(path, "w");

    if (file == NULL)
    {
        return -1;
    }

    fprintf(file, "=====================\n");
    fprintf(file, "Document Search Engine Report\n");
    fprintf(file, "=====================\n");

    fprintf(file, "\nCollection Statistics\n");

    fprintf(file, "Total documents: %d\n",
            docs->count);

    fprintf(file, "Unique indexed terms: %d\n",
            index->term_count);

    fprintf(file, "\nSearch Results\n");

    if (last_results == NULL)
    {
        fprintf(file, "No search results available.\n");
    }
    else if (last_results->count == 0)
    {
        fprintf(file, "No matching documents.\n");
    }
    else
    {
        fprintf(file, "Total results: %d\n",
                last_results->count);

        fprintf(file, "Rank\tDocument ID\tScore\tFilename\n");

        for (i = 0; i < last_results->count; i++)
        {
            fprintf(file, "%d\t%d\t\t%d\t%s\n",
                    i + 1,
                    last_results->items[i].doc_id,
                    last_results->items[i].score,
                    document_name(docs,
                    last_results->items[i].doc_id));
        }
    }

    if (ferror(file))
    {
        status = -1;
    }

    if (fclose(file) == EOF)
    {
        status = -1;
    }

    return status;
}
