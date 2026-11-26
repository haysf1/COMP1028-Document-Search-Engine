#include <stdio.h>
#include <string.h>
#include "tokenizer.h"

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
    printf("Input: %s\n", input);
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
        "Multiple words",
        "Computer science is interesting.",
        4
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
        "Mixed punctuation",
        "Hello-world! C programming, is fun.",
        6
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

    printf("\n================================\n");
    printf("Passed: %d / %d\n", passed, total);
    printf("Failed: %d / %d\n", total - passed, total);
    printf("================================\n");

    return (passed == total) ? 0 : 1;
}
