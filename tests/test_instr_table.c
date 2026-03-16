#include <stdio.h>
#include "../src/instr_table.h"

int main() {
    int passed = 0;
    int failed = 0;

    const InstrSpec *spec = instr_lookup("add");
    if (spec && spec->format == FMT_R && spec->opcode == 0x33 && spec->funct3 == 0x0 && spec->funct7 == 0x00) {
        passed++;
    } else {
        printf("Failed on add lookup\n");
        failed++;
    }

    spec = instr_lookup("bgeu");
    if (spec && spec->format == FMT_B && spec->opcode == 0x63 && spec->funct3 == 0x7) {
        passed++;
    } else {
        printf("Failed on bgeu lookup\n");
        failed++;
    }

    spec = instr_lookup("not_exist");
    if (!spec) {
        passed++;
    } else {
        printf("Failed on non-existent instruction lookup\n");
        failed++;
    }

    if (failed == 0) {
        printf("All %d test(s) passed for instr_table.\n", passed);
        return 0;
    } else {
        printf("%d test(s) failed.\n", failed);
        return 1;
    }
}
