#include <stdio.h>
#include "../src/registers.h"

int main() {
    int passed = 0;
    int failed = 0;

    struct {
        const char *name;
        int expected;
    } tests[] = {
        {"x0", 0},
        {"x5", 5},
        {"x31", 31},
        {"x32", -1},
        {"x", -1},
        {"y5", -1},
        {"x-1", -1},
        {"x1a", -1},
        {"a1", -1},
        {NULL, -1}
    };

    int num_tests = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < num_tests; i++) {
        int result = parse_register(tests[i].name);
        if (result == tests[i].expected) {
            passed++;
        } else {
            printf("Fail: parse_register(\"%s\") == %d. Expected: %d\n", 
                   tests[i].name ? tests[i].name : "NULL", result, tests[i].expected);
            failed++;
        }
    }

    if (failed == 0) {
        printf("All %d test(s) passed for registers.\n", passed);
        return 0;
    } else {
        printf("%d test(s) failed.\n", failed);
        return 1;
    }
}
