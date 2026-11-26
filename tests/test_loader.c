
#include <stdio.h>
#include <string.h>

#include "../include/loader.h"

int main(void)
{
    int i;
    int found_empty = 0;
    int found_doc1 = 0;
    int found_doc2 = 0;

    free_document_list(NULL);
    printf("NULL pointer cleanup: PASS\n");

    DocumentList *list = load_documents("tests/fixtures");

    if (list == NULL)
    {
        printf("FAIL: Document loading failed.\n");
        return 1;
    }

    printf("Document loading successful.\n");
    printf("Total documents: %d\n", list->count);

    for (i = 0; i < list->count; i++)
    {
        printf("\nDocument ID: %d\n", list->docs[i].doc_id);
        printf("Filename: %s\n", list->docs[i].filename);
        printf("Content:\n%s\n", list->docs[i].text);

        if (strcmp(list->docs[i].filename, "doc1.txt") == 0)
        {
            if (strstr(list->docs[i].text, "Hello world.") != NULL)
            {
                found_doc1 = 1;
            }
        }

        if (strcmp(list->docs[i].filename, "doc2.txt") == 0)
        {
            if (strstr(list->docs[i].text, "Computer science") != NULL)
            {
                found_doc2 = 1;
            }
        }

        if (strcmp(list->docs[i].filename, "empty.txt") == 0)
        {
            if (list->docs[i].text[0] == '\0')
            {
                found_empty = 1;
            }
        }
    }

    printf("\n========== TEST SUMMARY ==========\n");
    printf("doc1 content: %s\n", found_doc1 ? "PASS" : "FAIL");
    printf("doc2 content: %s\n", found_doc2 ? "PASS" : "FAIL");
    printf("empty file: %s\n", found_empty ? "PASS" : "FAIL");

    free_document_list(list);

    printf("Memory cleanup: completed.\n");

    if (found_doc1 && found_doc2 && found_empty)
    {
        printf("All tests passed.\n");
        return 0;
    }

    printf("Some tests failed.\n");
    return 1;
}
