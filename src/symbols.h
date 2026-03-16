#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <stdint.h>

#define MAX_SYMBOLS 1024
#define MAX_LABEL_LEN 32

void symbols_init(void);
int symbols_add(const char *label, uint32_t address);
int symbols_find(const char *label, uint32_t *out_address);

#endif // SYMBOLS_H
