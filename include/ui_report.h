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
                if ((input_status = read_input(path, sizeof(path))) <= 0)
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

int save_report(const DocumentList *docs, const InvertedIndex *index,
                const ResultSet *last_results, const char *path)
{
    FILE *file;
    int i;
    int status = 0;

    if (docs == NULL || index == NULL || path == NULL || path[0] == '\0')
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
    fprintf(file, "Total documents: %d\n", docs->count);
    fprintf(file, "Unique indexed terms: %d\n", index->term_count);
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
        fprintf(file, "Total results: %d\n", last_results->count);
        fprintf(file, "Rank\tDocument ID\tScore\tFilename\n");
        for (i = 0; i < last_results->count; i++)
        {
            fprintf(file, "%d\t%d\t\t%d\t%s\n", i + 1,
                    last_results->items[i].doc_id,
                    last_results->items[i].score,
                    document_name(docs, last_results->items[i].doc_id));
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
