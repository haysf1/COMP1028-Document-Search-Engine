
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "inverted_index.h"

int main(void)
{
    printf("Starting Inverted Index Tests...\n");

    /* Test 1: Create an empty index */
    InvertedIndex *index = create_empty_index();

    assert(index != NULL);
    assert(index->head == NULL);
    assert(index->unique_terms_count == 0);

    printf("[PASS] Create empty index\n");

    /* Test 2: Insert document tokens */
    char *words1[] = {
        "apple",
        "banana",
        "apple"
    };

    TokenList doc1 = {
        .tokens = words1,
        .count = 3
    };

    insert_document(index, 1, &doc1);

    Posting *apple = lookup_term(index, "apple");

    assert(apple != NULL);
    assert(apple->doc_id == 1);
    assert(apple->term_freq == 2);

    printf("[PASS] Insert document and count repeated words\n");

    /* Test 3: Insert another document */
    char *words2[] = {
        "apple",
        "orange"
    };

    TokenList doc2 = {
        .tokens = words2,
        .count = 2
    };

    insert_document(index, 2, &doc2);

    apple = lookup_term(index, "apple");

    int found_doc1 = 0;
    int found_doc2 = 0;

    while (apple != NULL)
    {
        if (apple->doc_id == 1 && apple->term_freq == 2)
            found_doc1 = 1;

        if (apple->doc_id == 2 && apple->term_freq == 1)
            found_doc2 = 1;

        apple = apple->next;
    }

    assert(found_doc1);
    assert(found_doc2);

    printf("[PASS] Multiple documents posting list\n");

    /* Test 4: Look up a missing term */
    assert(lookup_term(index, "grape") == NULL);

    printf("[PASS] Look up missing term\n");

    /* Test 5: Check statistics */
    CollectionStats stats = {0};

    get_index_statistics(index, &stats);

    assert(stats.total_terms == 5);
    assert(stats.unique_terms == 3);

    printf("[PASS] Index statistics\n");

    /* Test 6: Print index */
    print_index(index);

    /* Test 7: Free memory */
    free_entire_index(index);

    free_entire_index(NULL);

    printf("[PASS] Free entire index\n");

    printf("\nAll tests passed!\n");

    return 0;
}
