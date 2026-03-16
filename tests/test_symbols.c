#include <stdio.h>
#include "../src/symbols.h"

int main() {
    int passed = 0;
    int failed = 0;

    symbols_init();

    if (symbols_add("loop", 12)) passed++; else failed++;
    if (symbols_add("start", 0)) passed++; else failed++;
    
    // Test duplicate
    if (!symbols_add("loop", 24)) passed++; else {
        printf("Failed to reject duplicate label\n");
        failed++;
    }
    
    uint32_t addr;
    if (symbols_find("loop", &addr) && addr == 12) passed++; else failed++;
    if (symbols_find("start", &addr) && addr == 0) passed++; else failed++;
    
    // Test not found
    if (!symbols_find("not_exist", &addr)) passed++; else failed++;

    if (failed == 0) {
        printf("All %d test(s) passed for symbols.\n", passed);
        return 0;
    } else {
        printf("%d test(s) failed.\n", failed);
        return 1;
    }
}
