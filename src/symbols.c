#include "symbols.h"
#include <string.h>

typedef struct {
    char label[MAX_LABEL_LEN];
    uint32_t address;
} Symbol;

static Symbol symbol_table[MAX_SYMBOLS];
static int num_symbols = 0;

void symbols_init(void) {
    num_symbols = 0;
}

int symbols_add(const char *label, uint32_t address) {
    if (!label || num_symbols >= MAX_SYMBOLS) return 0;
    
    // Check for duplicates
    for (int i = 0; i < num_symbols; i++) {
        if (strcmp(symbol_table[i].label, label) == 0) {
            return 0; // Duplicate found
        }
    }
    
    strncpy(symbol_table[num_symbols].label, label, MAX_LABEL_LEN - 1);
    symbol_table[num_symbols].label[MAX_LABEL_LEN - 1] = '\0';
    symbol_table[num_symbols].address = address;
    num_symbols++;
    return 1;
}

int symbols_find(const char *label, uint32_t *out_address) {
    if (!label || !out_address) return 0;
    
    for (int i = 0; i < num_symbols; i++) {
        if (strcmp(symbol_table[i].label, label) == 0) {
            *out_address = symbol_table[i].address;
            return 1; // Found
        }
    }
    return 0; // Not found
}
