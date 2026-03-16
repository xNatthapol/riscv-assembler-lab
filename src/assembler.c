#include "assembler.h"
#include "encode.h"
#include "instr_table.h"
#include "parser.h"
#include "registers.h"
#include "symbols.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int assemble_file(const char *in_file, const char *out_file) {
  FILE *in = fopen(in_file, "r");
  if (!in) {
    fprintf(stderr, "Error opening input file: %s\n", in_file);
    return 0;
  }

  symbols_init();

  // PASS 1
  char line[256];
  uint32_t current_address = 0;
  while (fgets(line, sizeof(line), in)) {
    ParsedLine parsed;
    parse_line(line, &parsed);

    if (strlen(parsed.label) > 0) {
      if (!symbols_add(parsed.label, current_address)) {
        fprintf(stderr, "Error: Duplicate label '%s'\n", parsed.label);
        fclose(in);
        return 0;
      }
    }
    if (strlen(parsed.mnemonic) > 0)
      current_address += 4;
  }

  // PASS 2
  fseek(in, 0, SEEK_SET);
  FILE *out = fopen(out_file, "w");
  current_address = 0;

  while (fgets(line, sizeof(line), in)) {
    ParsedLine parsed;
    parse_line(line, &parsed);

    if (strlen(parsed.mnemonic) == 0)
      continue;

    const InstrSpec *spec = instr_lookup(parsed.mnemonic);
    if (!spec) {
      fprintf(stderr, "Error: Unknown instruction '%s'\n", parsed.mnemonic);
      fclose(in);
      fclose(out);
      return 0;
    }

    uint32_t machine_code = 0;
    int rs1 = 0, rs2 = 0, rd = 0;
    uint32_t imm = 0;

    if (spec->format == FMT_R) {
      rd = parse_register(parsed.operands[0]);
      rs1 = parse_register(parsed.operands[1]);
      rs2 = parse_register(parsed.operands[2]);
      machine_code =
          encode_r(spec->opcode, spec->funct3, spec->funct7, rd, rs1, rs2);
    } else if (spec->format == FMT_I) {
      rd = parse_register(parsed.operands[0]);
      if (spec->opcode == 0x03) { // Load
        imm = strtol(parsed.operands[1], NULL, 0);
        rs1 = parse_register(parsed.operands[2]);
      } else { // I-type ALU
        rs1 = parse_register(parsed.operands[1]);
        imm = strtol(parsed.operands[2], NULL, 0);
        // merge funct7 into imm for shifts
        if (strcmp(parsed.mnemonic, "srai") == 0) {
          imm = (imm & 0x1F) | 0x400; // funct7 is 0x20 << 5
        }
      }
      machine_code = encode_i(spec->opcode, spec->funct3, rd, rs1, imm);
    } else if (spec->format == FMT_S) {
      rs2 = parse_register(parsed.operands[0]);
      imm = strtol(parsed.operands[1], NULL, 0);
      rs1 = parse_register(parsed.operands[2]);
      machine_code = encode_s(spec->opcode, spec->funct3, rs1, rs2, imm);
    } else if (spec->format == FMT_B) {
      rs1 = parse_register(parsed.operands[0]);
      rs2 = parse_register(parsed.operands[1]);
      uint32_t target_addr;
      if (!symbols_find(parsed.operands[2], &target_addr)) {
        fprintf(stderr, "Error: Undefined label '%s'\n", parsed.operands[2]);
        fclose(in);
        fclose(out);
        return 0;
      }
      imm = target_addr - current_address;
      machine_code = encode_b(spec->opcode, spec->funct3, rs1, rs2, imm);
    } else if (spec->format == FMT_J) {
      rd = parse_register(parsed.operands[0]);
      uint32_t target_addr;
      if (!symbols_find(parsed.operands[1], &target_addr)) {
        fprintf(stderr, "Error: Undefined label '%s'\n", parsed.operands[1]);
        fclose(in);
        fclose(out);
        return 0;
      }
      imm = target_addr - current_address;
      machine_code = encode_j(spec->opcode, rd, imm);
    }
    fprintf(out, "0x%08X\n", machine_code);
    current_address += 4;
  }

  fclose(in);
  fclose(out);
  return 1;
}
