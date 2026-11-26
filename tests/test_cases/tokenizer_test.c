#include <stdio.h>
#include "tokenizer.h"
/* Internal statistics functions implemented in tokenizer.c */
int count_unique_words(TokenList tl);
int get_word_frequency(TokenList tl, const char *word);
void print_token_statistics(TokenList tl);
static int run_test(
    const char *test_name,
    const char *input,
    int expected_count
)
{
    TokenList result;
    int passed = 1;
    int i;

    result = tokenize_text(input);

    printf("\nTest: %s\n", test_name);

    if (input == NULL)
    {
        printf("Input: (NULL)\n");
    }
    else
    {
        printf("Input: %s\n", input);
    }

    printf("Expected count: %d\n", expected_count);
    printf("Actual count: %d\n", result.count);

    if (result.count != expected_count)
    {
        passed = 0;
    }

    for (i = 0; i < result.count; i++)
    {
        printf("Token %d: %s\n", i + 1, result.tokens[i]);
    }

    if (passed)
    {
        printf("RESULT: PASS\n");
    }
    else
    {
        printf("RESULT: FAIL\n");
    }

    free_token_list(result);

    return passed;
}
static int run_statistics_test(void)
{
    TokenList result;
    int passed = 1;

    printf("\nTest: Word frequency and unique word count\n");

    result = tokenize_text(
        "computer science computer programming science"
    );

    printf("Input: computer science computer programming science\n");

    printf("\nExpected statistics:\n");
    printf("Total tokens: 5\n");
    printf("Unique words: 3\n");
    printf("computer: 2\n");
    printf("science: 2\n");
    printf("programming: 1\n");

    printf("\nActual statistics:\n");
    print_token_statistics(result);

    if (result.count != 5)
    {
        passed = 0;
    }

    if (count_unique_words(result) != 3)
    {
        passed = 0;
    }

    if (get_word_frequency(result, "computer") != 2)
    {
        passed = 0;
    }

    if (get_word_frequency(result, "science") != 2)
    {
        passed = 0;
    }

    if (get_word_frequency(result, "programming") != 1)
    {
        passed = 0;
    }

    if (get_word_frequency(result, "unknown") != 0)
    {
        passed = 0;
    }

    free_token_list(result);

    if (passed)
    {
        printf("RESULT: PASS\n");
    }
    else
    {
        printf("RESULT: FAIL\n");
    }

    return passed;
}
int main(void)
{
    int passed = 0;
    int total = 0;

    total++;
    passed += run_test(
        "Trailing space",
        "Hello World ",
        2
    );

    total++;
    passed += run_test(
        "No trailing separator",
        "Hello World",
        2
    );

    total++;
    passed += run_test(
        "Punctuation and uppercase",
        "Hello, WORLD!",
        2
    );

    total++;
    passed += run_test(
        "Multiple words with stopword",
        "Computer science is interesting.",
        3
    );

    total++;
    passed += run_test(
        "Repeated separators",
        "Hello,,,   World!!!",
        2
    );

    total++;
    passed += run_test(
        "Empty input",
        "",
        0
    );

    total++;
    passed += run_test(
        "Numbers",
        "123 456 789",
        3
    );

    total++;
    passed += run_test(
        "Mixed punctuation with stopword",
        "Hello-world! C programming, is fun.",
        5
    );

    total++;
    passed += run_test(
        "Long word",
        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz",
        1
    );

    total++;
    passed += run_test(
        "Tabs and newlines",
        "Hello\tWorld\nComputer\rScience",
        4
    );

    total++;
    passed += run_test(
        "NULL input",
        NULL,
        0
    );

    total++;
    passed += run_test(
        "Punctuation only",
        "!!!,,,???",
        0
    );

    total++;
    passed += run_test(
        "Whitespace only",
        "   \t\n\r   ",
        0
    );

    total++;
    passed += run_test(
        "Stopword removal",
        "the computer is very interesting and useful",
        4
    );

    total++;
    passed += run_test(
        "All stopwords",
        "a an and are as at be by for from has he in is it its of on that the to was were will with",
        0
    );

    total++;
    passed += run_test(
        "Stopword case insensitive",
        "THE Computer IS Interesting AND Useful",
        3
    );

    total++;
    passed += run_test(
        "Stopwords with punctuation",
        "The, computer! is; useful.",
        2
    );
    
    total++;
    passed += run_statistics_test();
    printf("\n================================\n");
    printf("Passed: %d / %d\n", passed, total);
    printf("Failed: %d / %d\n", total - passed, total);
    printf("================================\n");

    return (passed == total) ? 0 : 1;
}
