#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/assembler.h"

int main() {
    FILE *f = fopen("test.s", "w");
    fprintf(f, "start:\n");
    fprintf(f, "addi x1, x0, 5\n");
    fprintf(f, "beq x1, x0, start\n");
    fclose(f);

    if (assemble_file("test.s", "test.hex")) {
        printf("Assemble succeeded.\n");
        // Verify out
        FILE *h = fopen("test.hex", "r");
        char line[256];
        int count = 0;
        while (fgets(line, sizeof(line), h)) count++;
        fclose(h);
        if (count == 2) {
            printf("All 1 test(s) passed for assembler.\n");
            system("rm test.s test.hex");
            return 0;
        }
    }
    printf("Test failed for assembler.\n");
    return 1;
}
