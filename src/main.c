#include <stdio.h>
#include "assembler.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <input.s> [output.hex]\n", argv[0]);
        return 1;
    }
    const char *in_file = argv[1];
    const char *out_file = (argc > 2) ? argv[2] : "a.hex";
    
    if (assemble_file(in_file, out_file)) {
        printf("Assembly successful. Output written to %s\n", out_file);
        return 0;
    } else {
        printf("Assembly failed.\n");
        return 1;
    }
}
