#include <stdio.h>
#include <string.h>
#include "../src/parser.h"

int test_parse(const char *line, const char *exp_label, const char *exp_mnem, int exp_num_ops, const char **exp_ops) {
    ParsedLine p;
    parse_line(line, &p);

    if (strcmp(p.label, exp_label) != 0) {
        printf("Fail label: got '%s' expected '%s'\n", p.label, exp_label);
        return 0;
    }
    if (strcmp(p.mnemonic, exp_mnem) != 0) {
        printf("Fail mnem: got '%s' expected '%s'\n", p.mnemonic, exp_mnem);
        return 0;
    }
    if (p.num_operands != exp_num_ops) {
        printf("Fail num_ops: got %d expected %d\n", p.num_operands, exp_num_ops);
        return 0;
    }
    for (int i = 0; i < exp_num_ops; i++) {
        if (strcmp(p.operands[i], exp_ops[i]) != 0) {
            printf("Fail op[%d]: got '%s' expected '%s'\n", i, p.operands[i], exp_ops[i]);
            return 0;
        }
    }
    return 1;
}

int main() {
    int passed = 0;
    int failed = 0;

    const char *ops1[] = {"x1", "x2", "x3"};
    if (test_parse("loop: add x1, x2, x3", "loop", "add", 3, ops1)) passed++; else failed++;

    const char *ops2[] = {"x1", "4", "x2"};
    if (test_parse("lw x1, 4(x2)", "", "lw", 3, ops2)) passed++; else failed++;

    const char *ops3[] = {"x1", "x2", "loop"};
    if (test_parse("  beq x1, x2, loop # inline comment", "", "beq", 3, ops3)) passed++; else failed++;

    const char *ops4[] = {};
    if (test_parse("done:", "done", "", 0, ops4)) passed++; else failed++;

    const char *ops5[] = {"x1", "x1", "5"};
    if (test_parse("addi x1, x1, 5", "", "addi", 3, ops5)) passed++; else failed++;

    if (test_parse("# just a comment", "", "", 0, NULL)) passed++; else failed++;

    if (failed == 0) {
        printf("All %d test(s) passed for parser.\n", passed);
        return 0;
    } else {
        printf("%d test(s) failed.\n", failed);
        return 1;
    }
}
