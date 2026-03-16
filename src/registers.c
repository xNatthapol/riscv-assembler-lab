#include "registers.h"
#include <string.h>
#include <stdlib.h>

int parse_register(const char *name) {
    if (!name || name[0] != 'x') {
        return -1;
    }
    
    char *endptr;
    long reg = strtol(name + 1, &endptr, 10);
    
    // Check for trailing characters, parse error, or out-of-bounds register number
    if (*endptr != '\0' || reg < 0 || reg > 31 || name[1] == '\0') {
        return -1;
    }
    
    return (int)reg;
}
