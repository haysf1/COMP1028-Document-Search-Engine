#include "inverted_index.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEST_INDEX_FILE "persistent_index_test.tmp"
#define TEST_EMPTY_FILE "persistent_empty_index.tmp"
#define TEST_CORRUPT_FILE "persistent_corrupt_index.tmp"

static int tests_passed = 0;
static int tests_failed = 0;

static void check_result(const char *name, int passed)
{
    if (passed)
    {
        printf("[PASS] %s\n", name);
        tests_passed++;
    }
    else
    {
        printf("[FAIL] %s\n", name);
        tests_failed++;
    }
}

static int compare_posting(
    const InvertedIndex *index,
    const char *term,
    int doc_id,
    int expected_freq
)
{
    Posting *posting = lookup_term(index, term);

    while (posting != NULL)
    {
        if (posting->doc_id == doc_id)
        {
            return posting->term_freq == expected_freq;
        }

        posting = posting->next;
    }

    return 0;
}

static int compare_indexes(
    const InvertedIndex *first,
    const InvertedIndex *second
)
{
    TermNode *term;
    Posting *posting;

    if (first == NULL || second == NULL)
    {
        return 0;
    }

    if (first->unique_terms_count != second->unique_terms_count)
    {
        return 0;
    }

    for (term = first->head; term != NULL; term = term->next_term)
    {
        for (posting = term->postings;
             posting != NULL;
             posting = posting->next)
        {
            if (!compare_posting(
                    second,
                    term->term,
                    posting->doc_id,
                    posting->term_freq))
            {
                return 0;
            }
        }
    }

    return 1;
}

static InvertedIndex *create_test_index(void)
{
    InvertedIndex *index = create_empty_index();

    char *tokens1[] = {
        "computer", "science", "computer"
    };

    char *tokens2[] = {
        "computer", "programming", "science"
    };

    TokenList list1;
    TokenList list2;

    if (index == NULL)
    {
        return NULL;
    }

    list1.tokens = tokens1;
    list1.count = 3;

    list2.tokens = tokens2;
    list2.count = 3;

    insert_document(index, 1, &list1);
    insert_document(index, 2, &list2);

    return index;
}

int main(void)
{
    InvertedIndex *original;
    InvertedIndex *loaded;
    InvertedIndex *empty_index;
    InvertedIndex *loaded_empty;
    FILE *file;

    printf("\n========== Persistent Index Tests ==========\n");

    original = create_test_index();

    check_result("Create test index", original != NULL);

    if (original == NULL)
    {
        return 1;
    }

    /* Test normal save */
    check_result(
        "Save index to file",
        save_index_to_file(original, TEST_INDEX_FILE) == 0
    );

    /* Test normal load */
    loaded = load_index_from_file(TEST_INDEX_FILE);

    check_result("Load index from file", loaded != NULL);

    check_result(
        "Restored index matches original",
        loaded != NULL && compare_indexes(original, loaded)
    );

    check_result(
        "Restore computer frequency in document 1",
        loaded != NULL &&
        compare_posting(loaded, "computer", 1, 2)
    );

    check_result(
        "Restore computer frequency in document 2",
        loaded != NULL &&
        compare_posting(loaded, "computer", 2, 1)
    );

    check_result(
        "Restore science frequency in document 1",
        loaded != NULL &&
        compare_posting(loaded, "science", 1, 1)
    );

    /* Test empty index */
    empty_index = create_empty_index();

    check_result("Create empty index", empty_index != NULL);

    check_result(
        "Save empty index",
        empty_index != NULL &&
        save_index_to_file(empty_index, TEST_EMPTY_FILE) == 0
    );

    loaded_empty = load_index_from_file(TEST_EMPTY_FILE);

    check_result(
        "Load empty index",
        loaded_empty != NULL &&
        loaded_empty->head == NULL &&
        loaded_empty->unique_terms_count == 0
    );

    /* Test corrupted file */
    file = fopen(TEST_CORRUPT_FILE, "w");

    if (file != NULL)
    {
        fprintf(file, "INVALID_HEADER\n");
        fclose(file);
    }

    check_result(
        "Reject corrupted index file",
        file != NULL &&
        load_index_from_file(TEST_CORRUPT_FILE) == NULL
    );

    /* Test duplicate terms */
    file = fopen(TEST_CORRUPT_FILE, "w");

    if (file != NULL)
    {
        fprintf(file,
                "DOCSEARCH_INDEX 1\n"
                "TERMS 2\n"
                "TERM apple 1\n"
                "POST 1 2\n"
                "TERM apple 1\n"
                "POST 2 1\n"
                "ENDINDEX\n");
        fclose(file);
    }

    check_result(
        "Reject duplicate terms",
        file != NULL &&
        load_index_from_file(TEST_CORRUPT_FILE) == NULL
    );

    /* Test invalid document ID */
    file = fopen(TEST_CORRUPT_FILE, "w");

    if (file != NULL)
    {
        fprintf(file,
                "DOCSEARCH_INDEX 1\n"
                "TERMS 1\n"
                "TERM apple 1\n"
                "POST 0 2\n"
                "ENDINDEX\n");
        fclose(file);
    }

    check_result(
        "Reject invalid document ID",
        file != NULL &&
        load_index_from_file(TEST_CORRUPT_FILE) == NULL
    );

    /* Test missing file */
    check_result(
        "Reject nonexistent file",
        load_index_from_file(
            "tests/fixtures/nonexistent_index_file.txt"
        ) == NULL
    );

    /* Test invalid save path */
    check_result(
        "Reject invalid save path",
        save_index_to_file(
            original,
            "tests/fixtures/nonexistent_directory/index.txt"
        ) == -1
    );

    /* Clean up */
    free_entire_index(original);
    free_entire_index(loaded);
    free_entire_index(empty_index);
    free_entire_index(loaded_empty);

    remove(TEST_INDEX_FILE);
    remove(TEST_EMPTY_FILE);
    remove(TEST_CORRUPT_FILE);

    printf("\n============================================\n");
    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);
    printf("============================================\n");

    return tests_failed == 0 ? 0 : 1;
}