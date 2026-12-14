#include "ui_report.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures = 0;

static void check(const char *name, int passed)
{
    printf("[%s] %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed)
        failures++;
}

static int contains(const char *path, const char *text)
{
    FILE *file = fopen(path, "r");
    char line[512];
    int found = 0;
    if (file == NULL)
        return 0;
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strstr(line, text) != NULL)
        {
            found = 1;
            break;
        }
    }
    fclose(file);
    return found;
}

int main(int argc, char *argv[])
{
    DocumentList docs = {0};
    Document documents[3] = {
        {.doc_id = 1, .filename = "first.txt"},
        {.doc_id = 2, .filename = "energy.txt"},
        {.doc_id = 3, .filename = "third.txt"}
    };
    InvertedIndex index = {0};
    ResultSet results = {0};
    const char *path = "m5_test_report.txt";

    if (argc > 1 && strcmp(argv[1], "--menu") == 0)
    {
        run_menu(&index, &docs);
        return 0;
    }

    docs.items = documents;
    docs.count = 3;
    index.term_count = 5;

    check("Save report without search results",
          save_report(&docs, &index, NULL, path) == 0);
    check("Report title", contains(path, "Document Search Engine Report"));
    check("Document count", contains(path, "Total documents: 3"));
    check("Index statistics", contains(path, "Unique indexed terms: 5"));
    check("No results message", contains(path, "No search results available."));
    check("Empty result set", save_report(&docs, &index, &results, path) == 0 &&
          contains(path, "No matching documents."));

    {
        results.items = calloc(1, sizeof *results.items);
        if (results.items == NULL)
        {
            check("Allocate test result", 0);
        }
        else
        {
            results.count = 1;
            results.capacity = 1;
            results.items[0].doc_id = 2;
            results.items[0].score = 7;
            check("Save ranked result", save_report(&docs, &index, &results, path) == 0);
            check("Result count", contains(path, "Total results: 1"));
            check("Rank, document ID and score", contains(path, "1\t2\t\t7\tenergy.txt"));
            free(results.items);
        }
    }

    check("NULL documents", save_report(NULL, &index, NULL, path) == -1);
    check("NULL index", save_report(&docs, NULL, NULL, path) == -1);
    check("NULL path", save_report(&docs, &index, NULL, NULL) == -1);
    check("Empty path", save_report(&docs, &index, NULL, "") == -1);
    check("File open failure", save_report(&docs, &index, NULL,
          "m5_test_report.txt/invalid.txt") == -1);
    remove(path);

    printf("\n%d test(s) failed.\n", failures);
    return failures == 0 ? 0 : 1;
}
