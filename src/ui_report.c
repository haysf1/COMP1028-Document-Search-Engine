#include "ui_report.h"
#include "tokenizer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

/*
 * Read one line of user input.
 * Returns 1 on success, 0 on EOF, and -1 on invalid long input.
 */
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

/*
 * Find a document filename using its document ID.
 */
static const char *document_name(const DocumentList *docs, int doc_id)
{
    int i;

    if (docs == NULL)
    {
        return "Unknown document";
    }

    for (i = 0; i < docs->count; i++)
    {
        if (docs->docs[i].doc_id == doc_id)
        {
            return docs->docs[i].filename != NULL
                   ? docs->docs[i].filename
                   : "Unknown document";
        }
    }

    return "Unknown document";
}

/*
 * Check whether every posting in an index refers to
 * a document in the currently loaded collection.
 */
static int index_matches_documents(
    const InvertedIndex *index,
    const DocumentList *docs
)
{
    TermNode *term;
    Posting *posting;
    int i;
    int found;

    if (index == NULL || docs == NULL)
    {
        return 0;
    }

    for (term = index->head;
         term != NULL;
         term = term->next_term)
    {
        for (posting = term->postings;
             posting != NULL;
             posting = posting->next)
        {
            found = 0;

            for (i = 0; i < docs->count; i++)
            {
                if (docs->docs[i].doc_id == posting->doc_id)
                {
                    found = 1;
                    break;
                }
            }

            if (!found)
            {
                return 0;
            }
        }
    }

    return 1;
}

/*
 * Display ranked search results.
 */
static void display_results(
    const DocumentList *docs,
    const ResultSet *rs,
    int top_n
)
{
    int i;
    int limit;

    if (rs == NULL || rs->count == 0)
    {
        printf("No matching documents.\n");
        return;
    }

    limit = (top_n <= 0 || top_n > rs->count)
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

/*
 * Display the main menu.
 */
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
    printf("7. Save Index to File\n");
    printf("8. Load Index from File\n");
    printf("========================\n");
    printf("Enter your choice: ");
}

/*
 * Build a new inverted index from all loaded documents.
 * The caller is responsible for freeing the returned index.
 */
static InvertedIndex *build_document_index(const DocumentList *docs)
{
    InvertedIndex *new_index;
    TokenList tokens;
    int i;

    if (docs == NULL)
    {
        return NULL;
    }

    new_index = create_empty_index();

    if (new_index == NULL)
    {
        return NULL;
    }

    for (i = 0; i < docs->count; i++)
    {
        tokens = tokenize_text(docs->docs[i].text);

        insert_document(new_index, docs->docs[i].doc_id, &tokens);

        free_token_list(tokens);
    }

    return new_index;
}

/*
 * Start the interactive menu.
 * This function owns and releases all loaded documents,
 * the inverted index and the last search result.
 */
void run_menu(void)
{
    char input[1024];
    char path[512];
    char query[1024];

    DocumentList *docs = NULL;
    InvertedIndex *index = NULL;
    ResultSet *last_results = NULL;

    int running = 1;
    int top_n = 5;
    int input_status;

    long requested;
    char *end;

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
            printf("Invalid choice. Please enter 1 to 8.\n");
            continue;
        }

        switch (input[0])
        {
            case '1':
            {
                DocumentList *new_docs;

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

                new_docs = load_documents(path);

                if (new_docs == NULL)
                {
                    printf("Failed to load documents.\n");
                    break;
                }

                /* Replace the previous collection only after successful loading. */
                free_result_set(last_results);
                last_results = NULL;

                free_entire_index(index);
                index = NULL;

                free_document_list(docs);
                docs = new_docs;

                printf("Documents loaded successfully.\n");
                printf("Total documents: %d\n", docs->count);

                break;
            }

            case '2':
            {
                InvertedIndex *new_index;

                if (docs == NULL)
                {
                    printf("Please load documents first.\n");
                    break;
                }

                new_index = build_document_index(docs);

                if (new_index == NULL)
                {
                    printf("Failed to create index.\n");
                    break;
                }

                /* Replace the previous index after creating the new one. */
                free_entire_index(index);
                index = new_index;

                free_result_set(last_results);
                last_results = NULL;

                printf("Index built successfully.\n");

                break;
            }

            case '3':
            {
                CollectionStats stats;

                if (docs == NULL)
                {
                    printf("No documents loaded.\n");
                    break;
                }

                printf("\n-- Collection Statistics --\n");
                printf("Total documents: %d\n", docs->count);

                if (index != NULL)
                {
                    get_index_statistics(index, &stats);

                    printf("Total indexed terms: %ld\n",
                           stats.total_terms);
                    printf("Unique indexed terms: %d\n",
                           index->unique_terms_count);
                }
                else
                {
                    printf("Index has not been built.\n");
                }

                break;
            }

            case '4':
            {
                TokenList query_tokens;

                if (index == NULL)
                {
                    printf("Please build or load the index first.\n");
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

                if (query[0] == '\0')
                {
                    printf("Search query cannot be empty.\n");
                    break;
                }

                free_result_set(last_results);
                last_results = NULL;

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
                    break;
                }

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

                    if (errno == 0 && end != input &&
                        *end == '\0' &&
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

                break;
            }

            case '5':
            {
                if (docs == NULL || index == NULL)
                {
                    printf("Please load documents and build or load the index first.\n");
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
                    snprintf(path, sizeof(path), "%s", "report.txt");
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
            }

            case '6':
                running = 0;
                printf("Exiting the program.\n");
                break;

            case '7':
            {
                if (index == NULL)
                {
                    printf("Please build or load the index first.\n");
                    break;
                }

                printf("Enter index file name: ");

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
                    snprintf(path, sizeof(path), "%s", "index.txt");
                }

                if (save_index_to_file(index, path) == 0)
                {
                    printf("Index saved successfully.\n");
                }
                else
                {
                    printf("Failed to save index.\n");
                }

                break;
            }

            case '8':
            {
                InvertedIndex *new_index;
                CollectionStats stats;

                if (docs == NULL)
                {
                    printf("Please load documents before loading an index.\n");
                    break;
                }

                printf("Enter index file name: ");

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
                    snprintf(path, sizeof(path), "%s", "index.txt");
                }

                new_index = load_index_from_file(path);

                if (new_index == NULL)
                {
                    printf("Failed to load index. The file may be invalid or corrupted.\n");
                    break;
                }

                if (!index_matches_documents(new_index, docs))
                {
                    printf("Failed to load index. Document IDs do not match the loaded collection.\n");
                    free_entire_index(new_index);
                    break;
                }

                /* Replace the current index only after all validation succeeds. */
                free_entire_index(index);
                index = new_index;

                free_result_set(last_results);
                last_results = NULL;

                get_index_statistics(index, &stats);

                printf("Index loaded successfully.\n");
                printf("Total indexed terms: %ld\n", stats.total_terms);
                printf("Unique indexed terms: %d\n", stats.unique_terms);

                break;
            }

            default:
                printf("Invalid choice. Please enter 1 to 8.\n");
                break;
        }
    }

    /* Release all resources owned by the menu. */
    free_result_set(last_results);
    free_entire_index(index);
    free_document_list(docs);
}

/*
 * Save collection statistics, scoring information
 * and the latest search results to a report.
 */
int save_report(
    const DocumentList *docs,
    const InvertedIndex *index,
    const ResultSet *last_results,
    const char *path
)
{
    FILE *file;
    int i;
    int status = 0;
    CollectionStats stats;

    if (docs == NULL || index == NULL ||
        path == NULL || path[0] == '\0')
    {
        return -1;
    }

    get_index_statistics(index, &stats);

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
    fprintf(file, "Total indexed terms: %ld\n",
            stats.total_terms);
    fprintf(file, "Unique indexed terms: %d\n",
            index->unique_terms_count);

    fprintf(file, "\nScoring Formula\n");
    fprintf(file,
            "Score(d,q) = Sum of TF(t,d) for each distinct query term t.\n");
    fprintf(file,
            "TF(t,d) represents the frequency of term t in document d.\n");
    fprintf(file,
            "Duplicate query terms are counted only once.\n");
    fprintf(file,
            "Results are sorted by descending score.\n");
    fprintf(file,
            "Ties are resolved by ascending document ID.\n");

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
            fprintf(file, "%d\t%d\t\t%d\t%s\n",
                    i + 1,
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