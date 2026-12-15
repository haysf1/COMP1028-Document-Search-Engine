#include "query_ranker.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures = 0;

static void check(const char *name, int passed)
{
    fprintf(stderr, "[%s] %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed)
        failures++;
}

static int capture(const ResultSet *rs, int top_n,
                   char *output, size_t size)
{
    const char *path = "m4_test_output.tmp";
    FILE *file;
    size_t n;

    if (freopen(path, "w", stdout) == NULL)
        return 0;

    print_result_set(rs, top_n);
    if (fflush(stdout) == EOF)
        return 0;

    file = fopen(path, "r");
    if (file == NULL)
        return 0;

    n = fread(output, 1, size - 1, file);
    output[n] = '\0';
    if (ferror(file))
    {
        fclose(file);
        return 0;
    }
    fclose(file);
    return 1;
}

static void check_empty_query(const char *name, ResultSet *rs)
{
    check(name, rs == NULL || rs->count == 0);
    free_result_set(rs);
}

int main(void)
{
    InvertedIndex index = {0};
    TokenList empty_query = {0};
    TokenList query = {0};
    ResultSet empty_results = {0};
    ResultSet *results;
    char word[] = "apple";
    char *words[] = {word};
    char output[4096];

    query.tokens = words;
    query.count = 1;

    check_empty_query("Empty query", run_query(&index, &empty_query));
    check_empty_query("No matching documents in empty index",
                      run_query(&index, &query));

    check("NULL result set message",
          capture(NULL, 5, output, sizeof output) &&
          strstr(output, "No matching documents.") != NULL);

    check("Empty result set message",
          capture(&empty_results, 5, output, sizeof output) &&
          strstr(output, "No matching documents.") != NULL);

    results = calloc(1, sizeof *results);
    if (results == NULL)
    {
        check("Allocate result set", 0);
        return 1;
    }

    results->items = calloc(3, sizeof *results->items);
    if (results->items == NULL)
    {
        free(results);
        check("Allocate result items", 0);
        return 1;
    }

    results->count = 3;
    results->items[0].doc_id = 2;
    results->items[0].score = 7;
    results->items[1].doc_id = 1;
    results->items[1].score = 5;
    results->items[2].doc_id = 3;
    results->items[2].score = 2;

    check("Print result header",
          capture(results, 3, output, sizeof output) &&
          strstr(output, "Rank\tDocument ID\tScore") != NULL);

    if (capture(results, 3, output, sizeof output))
    {
        const char *first = strstr(output, "1\t2\t\t7");
        const char *second = strstr(output, "2\t1\t\t5");
        const char *third = strstr(output, "3\t3\t\t2");
        check("Print document IDs and scores in supplied order",
              first && second && third && first < second && second < third);
    }
    else
        check("Print document IDs and scores in supplied order", 0);

    check("Print top 1 result only",
          capture(results, 1, output, sizeof output) &&
          strstr(output, "1\t2\t\t7") != NULL &&
          strstr(output, "2\t1\t\t5") == NULL &&
          strstr(output, "3\t3\t\t2") == NULL);

    check("Top N larger than result count",
          capture(results, 10, output, sizeof output) &&
          strstr(output, "3\t3\t\t2") != NULL &&
          strstr(output, "\n4\t") == NULL);

    check("Top N is zero",
          capture(results, 0, output, sizeof output) &&
          strstr(output, "3\t3") != NULL);

    check("Top N is negative",
          capture(results, -1, output, sizeof output) &&
          strstr(output, "3\t3") != NULL);

    free_result_set(NULL);
    check("Free NULL result set without crashing", 1);
    free_result_set(results);
    fprintf(stderr, "[INFO] Heap result cleanup called; use a leak checker.\n");
    fprintf(stderr, "[INFO] Nonempty-index scoring and sorting require an M3 fixture.\n");

    fclose(stdout);
    remove("m4_test_output.tmp");
    fprintf(stderr, "\n%d test(s) failed.\n", failures);
    return failures == 0 ? 0 : 1;
}
