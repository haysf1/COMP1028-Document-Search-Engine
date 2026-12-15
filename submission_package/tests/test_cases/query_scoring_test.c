#include "query_ranker.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    /* Create posting lists for two indexed terms. */
    Posting apple_p2 = {2, 1, NULL};
    Posting apple_p1 = {1, 2, &apple_p2};

    Posting banana_p3 = {3, 4, NULL};
    Posting banana_p4 = {4, 4, &banana_p3};
    Posting banana_p1 = {1, 3, &banana_p4};

    /* Create the inverted index. */
    TermNode banana = {"banana", &banana_p1, NULL};
    TermNode apple = {"apple", &apple_p1, &banana};

    InvertedIndex index = {&apple, 2};

    /* Query contains apple twice and banana once. */
    char *query_words[] = {"apple", "banana", "apple"};
    TokenList query = {query_words, 3};

    ResultSet *results = run_query(&index, &query);

    if (results == NULL)
    {
        printf("[FAIL] Result allocation\n");
        return 1;
    }

    /* Four documents should match. */
    if (results->count != 4)
    {
        printf("[FAIL] Expected 4 results, got %d\n", results->count);
        free_result_set(results);
        return 1;
    }

    /* Check accumulated scores and ranking order. */
    int expected_ids[] = {1, 3, 4, 2};
    int expected_scores[] = {5, 4, 4, 1};

    for (int i = 0; i < 4; i++)
    {
        if (results->items[i].doc_id != expected_ids[i] ||
            results->items[i].score != expected_scores[i])
        {
            printf("[FAIL] Ranking or score incorrect at position %d\n", i + 1);
            printf("Expected: doc_id=%d, score=%d\n",
                   expected_ids[i], expected_scores[i]);
            printf("Actual: doc_id=%d, score=%d\n",
                   results->items[i].doc_id,
                   results->items[i].score);

            free_result_set(results);
            return 1;
        }
    }

    printf("[PASS] Multiple query terms accumulate scores\n");
    printf("[PASS] Duplicate query terms are counted only once\n");
    printf("[PASS] Results are sorted by score descending\n");
    printf("[PASS] Equal scores are sorted by doc_id ascending\n");

    print_result_set(results, 0);

    free_result_set(results);

    printf("\nAll scoring and ranking tests passed!\n");
    return 0;
}
