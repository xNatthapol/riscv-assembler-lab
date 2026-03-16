#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stdint.h>

typedef enum {
    FMT_R,
    FMT_I,
    FMT_S,
    FMT_B,
    FMT_U,
    FMT_J,
    FMT_UNKNOWN
} InstrFormat;

typedef struct {
    const char *name;
    InstrFormat format;
    uint8_t opcode;
    uint8_t funct3;
    uint8_t funct7;
} InstrSpec;

const InstrSpec* instr_lookup(const char *mnemonic);

#endif // INSTR_TABLE_H
