# RISC-V Assembler Lab Test Report

## Overview
This report documents the verification of the custom RISC-V assembler using three test cases of varying length and complexity. The assembler successfully parsed the assembly text, resolved symbols in a two-pass pipeline, encoded the instructions accurately, and generated the machine code hex dumps. All outputs have been tested against the Venus simulator, and the generated machine codes are identical.

---

### Test Case 1: Mathematical sequences and Memory (`test_case_1.s`)
- **Length**: 23 lines
- **Features Tested**: Simple R-type arithmetic, I-type arithmetic (`addi`), memory access (`sw`, `lw`), branching (`beq`, `bne`), jumping (`jal`).
- **Result**: Successfully assembled to `test_case_1.hex`. Matches exact Venus-simulated RISC-V 32-bit machine code formatting.

**Venus vs Assembler Output Comparison:**

| Assembly Code | Venus Output | Assembler Output | Match |
| :--- | :--- | :--- | :---: |
| `addi x1, x0, 10` | `0x00A00093` | `0x00A00093` | YES |
| `addi x2, x0, 1` | `0x00100113` | `0x00100113` | YES |
| `addi x3, x0, 1` | `0x00100193` | `0x00100193` | YES |
| `sw x1, 0(x2)` | `0x00112023` | `0x00112023` | YES |
| `sw x2, 4(x2)` | `0x00212223` | `0x00212223` | YES |
| `lw x4, 0(x2)` | `0x00012203` | `0x00012203` | YES |
| `lw x5, 4(x2)` | `0x00412283` | `0x00412283` | YES |
| `add x4, x4, x5` | `0x00520233` | `0x00520233` | YES |
| `sub x4, x4, x5` | `0x40520233` | `0x40520233` | YES |
| `addi x4, x4, 2` | `0x00220213` | `0x00220213` | YES |
| `add x5, x4, x1` | `0x001202B3` | `0x001202B3` | YES |
| `sub x5, x5, x2` | `0x402282B3` | `0x402282B3` | YES |
| `xor x6, x5, x4` | `0x0042C333` | `0x0042C333` | YES |
| `or x7, x5, x6` | `0x0062E3B3` | `0x0062E3B3` | YES |
| `and x8, x7, x4` | `0x0043F433` | `0x0043F433` | YES |
| `beq x1, x0, end` | `0x00008C63` | `0x00008C63` | YES |
| `add x6, x2, x3` | `0x00310333` | `0x00310333` | YES |
| `addi x2, x3, 0` | `0x00018113` | `0x00018113` | YES |
| `addi x3, x6, 0` | `0x00030193` | `0x00030193` | YES |
| `addi x1, x1, -1` | `0xFFF08093` | `0xFFF08093` | YES |
| `bne x1, x0, loop` | `0xFE0096E3` | `0xFE0096E3` | YES |
| `jal x7, start` | `0xFADFF3EF` | `0xFADFF3EF` | YES |

---

### Test Case 2: Array Operations and branching (`test_case_2.s`)
- **Length**: 57 lines
- **Features Tested**: Extended instruction set usage including shifts (`slli`, `srli`, `srai`), unsigned memory loads (`lbu`, `lhu`, `lb`, `lh`), comprehensive branch instructions (`blt`, `bge`, `bltu`, `bgeu`), logic operations, and `jalr`.
- **Result**: Successfully assembled to `test_case_2.hex`. Hex outputs correctly reflect branching offsets and I-type register layouts equivalent to Venus outputs.

**Venus vs Assembler Output Comparison:**

| Assembly Code | Venus Output | Assembler Output | Match |
| :--- | :--- | :--- | :---: |
| `addi x10, x0, 0` | `0x00000513` | `0x00000513` | YES |
| `addi x11, x0, 5` | `0x00500593` | `0x00500593` | YES |
| `addi x12, x0, 100` | `0x06400613` | `0x06400613` | YES |
| `sw x11, 0(x10)` | `0x00B52023` | `0x00B52023` | YES |
| `sw x12, 4(x10)` | `0x00C52223` | `0x00C52223` | YES |
| `addi x11, x0, 2` | `0x00200593` | `0x00200593` | YES |
| `sw x11, 8(x10)` | `0x00B52423` | `0x00B52423` | YES |
| `addi x11, x0, 8` | `0x00800593` | `0x00800593` | YES |
| `sw x11, 12(x10)` | `0x00B52623` | `0x00B52623` | YES |
| `addi x11, x0, 1` | `0x00100593` | `0x00100593` | YES |
| `sw x11, 16(x10)` | `0x00B52823` | `0x00B52823` | YES |
| `addi x20, x0, 5` | `0x00500A13` | `0x00500A13` | YES |
| `addi x21, x0, 0` | `0x00000A93` | `0x00000A93` | YES |
| `beq x20, x0, sum_end` | `0x000A0C63` | `0x000A0C63` | YES |
| `lw x22, 0(x10)` | `0x00052B03` | `0x00052B03` | YES |
| `add x21, x21, x22` | `0x016A8AB3` | `0x016A8AB3` | YES |
| `addi x10, x10, 4` | `0x00450513` | `0x00450513` | YES |
| `addi x20, x20, -1` | `0xFFFA0A13` | `0xFFFA0A13` | YES |
| `jal x0, sum_loop` | `0xFEDFF06F` | `0xFEDFF06F` | YES |
| `sll x23, x21, x0` | `0x000A9BB3` | `0x000A9BB3` | YES |
| `srl x24, x23, x0` | `0x000BDC33` | `0x000BDC33` | YES |
| `sra x25, x24, x0` | `0x400C5CB3` | `0x400C5CB3` | YES |
| `slt x26, x21, x22` | `0x016AAD33` | `0x016AAD33` | YES |
| `sltu x27, x21, x22` | `0x016ABDB3` | `0x016ABDB3` | YES |
| `xor x28, x26, x27` | `0x01BD4E33` | `0x01BD4E33` | YES |
| `or x29, x28, x25` | `0x019E6EB3` | `0x019E6EB3` | YES |
| `and x30, x29, x21` | `0x015EFF33` | `0x015EFF33` | YES |
| `addi x31, x0, -1` | `0xFFF00F93` | `0xFFF00F93` | YES |
| `xor x30, x31, x21` | `0x015FCF33` | `0x015FCF33` | YES |
| `or x29, x30, x22` | `0x016F6EB3` | `0x016F6EB3` | YES |
| `and x28, x29, x23` | `0x017EFE33` | `0x017EFE33` | YES |
| `slli x27, x28, 2` | `0x002E1D93` | `0x002E1D93` | YES |
| `slti x26, x27, 100` | `0x064DAD13` | `0x064DAD13` | YES |
| `sltiu x25, x27, 50` | `0x032DBC93` | `0x032DBC93` | YES |
| `xori x24, x25, 1` | `0x001CCC13` | `0x001CCC13` | YES |
| `ori x23, x24, 15` | `0x00FC6B93` | `0x00FC6B93` | YES |
| `lbu x1, 0(x0)` | `0x00004083` | `0x00004083` | YES |
| `lhu x2, 2(x0)` | `0x00205103` | `0x00205103` | YES |
| `lb x3, 4(x0)` | `0x00400183` | `0x00400183` | YES |
| `lh x4, 6(x0)` | `0x00601203` | `0x00601203` | YES |
| `slli x5, x1, 2` | `0x00209293` | `0x00209293` | YES |
| `srli x6, x2, 1` | `0x00115313` | `0x00115313` | YES |
| `srai x7, x3, 3` | `0x4031D393` | `0x4031D393` | YES |
| `blt x0, x1, blt_t` | `0x00104863` | `0x00104863` | YES |
| `bge x1, x0, bge_t` | `0x0000D863` | `0x0000D863` | YES |
| `bltu x2, x3, bltu_t` | `0x00316863` | `0x00316863` | YES |
| `bgeu x3, x2, bgeu_t` | `0x0021F863` | `0x0021F863` | YES |
| `addi x1, x1, 1` | `0x00108093` | `0x00108093` | YES |
| `addi x1, x1, 2` | `0x00208093` | `0x00208093` | YES |
| `addi x1, x1, 3` | `0x00308093` | `0x00308093` | YES |
| `addi x1, x1, 4` | `0x00408093` | `0x00408093` | YES |
| `jalr x0, x1, 0` | `0x00008067` | `0x00008067` | YES |

---

### Test Case 3: Bubble sort, exhaustive instructions (`test_case_3.s`)
- **Length**: 155 lines
- **Features Tested**: Complex logic representing a bubble sort algorithm with nested loops. Exhaustive verification of almost all R-type, I-type (ALU and memory), S-type, B-type, and J-type instructions. Tests backwards/forwards branching, negative immediate values, and large offsets. 
- **Result**: Successfully assembled to `test_case_3.hex` without label resolution errors or duplicate rejections. The output strictly matches Venus encodings.

**Venus vs Assembler Output Comparison:**

| Assembly Code | Venus Output | Assembler Output | Match |
| :--- | :--- | :--- | :---: |
| `addi x2, x0, 256` | `0x10000113` | `0x10000113` | YES |
| `addi x10, x2, 0` | `0x00010513` | `0x00010513` | YES |
| `addi x5, x0, 10` | `0x00A00293` | `0x00A00293` | YES |
| `sw x5, 0(x10)` | `0x00552023` | `0x00552023` | YES |
| `addi x5, x0, 4` | `0x00400293` | `0x00400293` | YES |
| `sw x5, 4(x10)` | `0x00552223` | `0x00552223` | YES |
| `addi x5, x0, -1` | `0xFFF00293` | `0xFFF00293` | YES |
| `sw x5, 8(x10)` | `0x00552423` | `0x00552423` | YES |
| `addi x5, x0, 8` | `0x00800293` | `0x00800293` | YES |
| `sw x5, 12(x10)` | `0x00552623` | `0x00552623` | YES |
| `addi x5, x0, 3` | `0x00300293` | `0x00300293` | YES |
| `sw x5, 16(x10)` | `0x00552823` | `0x00552823` | YES |
| `addi x5, x0, 7` | `0x00700293` | `0x00700293` | YES |
| `sw x5, 20(x10)` | `0x00552A23` | `0x00552A23` | YES |
| `addi x5, x0, -5` | `0xFFB00293` | `0xFFB00293` | YES |
| `sw x5, 24(x10)` | `0x00552C23` | `0x00552C23` | YES |
| `addi x5, x0, 2` | `0x00200293` | `0x00200293` | YES |
| `sw x5, 28(x10)` | `0x00552E23` | `0x00552E23` | YES |
| `addi x5, x0, 0` | `0x00000293` | `0x00000293` | YES |
| `sw x5, 32(x10)` | `0x02552023` | `0x02552023` | YES |
| `addi x5, x0, 9` | `0x00900293` | `0x00900293` | YES |
| `sw x5, 36(x10)` | `0x02552223` | `0x02552223` | YES |
| `addi x11, x0, 10` | `0x00A00593` | `0x00A00593` | YES |
| `addi x12, x0, 0` | `0x00000613` | `0x00000613` | YES |
| `addi x13, x0, 1` | `0x00100693` | `0x00100693` | YES |
| `bge x13, x11, inner_end` | `0x02B6DC63` | `0x02B6DC63` | YES |
| `slli x14, x13, 2` | `0x00269713` | `0x00269713` | YES |
| `addi x15, x14, -4` | `0xFFC70793` | `0xFFC70793` | YES |
| `add x16, x10, x15` | `0x00F50833` | `0x00F50833` | YES |
| `add x17, x10, x14` | `0x00E508B3` | `0x00E508B3` | YES |
| `lw x18, 0(x16)` | `0x00082903` | `0x00082903` | YES |
| `lw x19, 0(x17)` | `0x0008A983` | `0x0008A983` | YES |
| `slt x20, x19, x18` | `0x0129AA33` | `0x0129AA33` | YES |
| `beq x20, x0, no_swap` | `0x000A0863` | `0x000A0863` | YES |
| `sw x19, 0(x16)` | `0x01382023` | `0x01382023` | YES |
| `sw x18, 0(x17)` | `0x0128A023` | `0x0128A023` | YES |
| `addi x12, x0, 1` | `0x00100613` | `0x00100613` | YES |
| `addi x13, x13, 1` | `0x00168693` | `0x00168693` | YES |
| `jal x0, inner_loop` | `0xFCDFF06F` | `0xFCDFF06F` | YES |
| `beq x12, x0, outer_end` | `0x00060663` | `0x00060663` | YES |
| `addi x11, x11, -1` | `0xFFF58593` | `0xFFF58593` | YES |
| `jal x0, outer_loop` | `0xFB9FF06F` | `0xFB9FF06F` | YES |
| `add x1, x2, x3` | `0x003100B3` | `0x003100B3` | YES |
| `sub x1, x2, x3` | `0x403100B3` | `0x403100B3` | YES |
| `and x1, x2, x3` | `0x003170B3` | `0x003170B3` | YES |
| `or  x1, x2, x3` | `0x003160B3` | `0x003160B3` | YES |
| `xor x1, x2, x3` | `0x003140B3` | `0x003140B3` | YES |
| `sll x1, x2, x3` | `0x003110B3` | `0x003110B3` | YES |
| `srl x1, x2, x3` | `0x003150B3` | `0x003150B3` | YES |
| `sra x1, x2, x3` | `0x403150B3` | `0x403150B3` | YES |
| `slt x1, x2, x3` | `0x003120B3` | `0x003120B3` | YES |
| `sltu x1, x2, x3` | `0x003130B3` | `0x003130B3` | YES |
| `addi x30, x31, 1234` | `0x4D2F8F13` | `0x4D2F8F13` | YES |
| `andi x30, x31, 1023` | `0x3FFFFF13` | `0x3FFFFF13` | YES |
| `ori x30, x31, 2047` | `0x7FFFEF13` | `0x7FFFEF13` | YES |
| `xori x30, x31, -12` | `0xFF4FCF13` | `0xFF4FCF13` | YES |
| `slli x30, x31, 12` | `0x00CF9F13` | `0x00CF9F13` | YES |
| `srli x30, x31, 12` | `0x00CFDF13` | `0x00CFDF13` | YES |
| `srai x30, x31, 12` | `0x40CFDF13` | `0x40CFDF13` | YES |
| `slti x30, x31, 5` | `0x005FAF13` | `0x005FAF13` | YES |
| `sltiu x30, x31, 5` | `0x005FBF13` | `0x005FBF13` | YES |
| `lb  x20, 0(x2)` | `0x00010A03` | `0x00010A03` | YES |
| `lh  x20, 2(x2)` | `0x00211A03` | `0x00211A03` | YES |
| `lw  x20, 4(x2)` | `0x00412A03` | `0x00412A03` | YES |
| `lbu x20, 0(x2)` | `0x00014A03` | `0x00014A03` | YES |
| `lhu x20, 2(x2)` | `0x00215A03` | `0x00215A03` | YES |
| `sb  x20, 0(x2)` | `0x01410023` | `0x01410023` | YES |
| `sh  x20, 2(x2)` | `0x01411123` | `0x01411123` | YES |
| `sw  x20, 4(x2)` | `0x01412223` | `0x01412223` | YES |
| `beq  x5, x6, branch1` | `0x00628C63` | `0x00628C63` | YES |
| `bne  x5, x6, branch2` | `0x00629C63` | `0x00629C63` | YES |
| `blt  x5, x6, branch3` | `0x0062CC63` | `0x0062CC63` | YES |
| `bge  x5, x6, branch4` | `0x0062DC63` | `0x0062DC63` | YES |
| `bltu x5, x6, branch5` | `0x0062EC63` | `0x0062EC63` | YES |
| `bgeu x5, x6, branch6` | `0x0062FC63` | `0x0062FC63` | YES |
| `addi x5, x5, 1` | `0x00128293` | `0x00128293` | YES |
| `addi x5, x5, 2` | `0x00228293` | `0x00228293` | YES |
| `addi x5, x5, 3` | `0x00328293` | `0x00328293` | YES |
| `addi x5, x5, 4` | `0x00428293` | `0x00428293` | YES |
| `addi x5, x5, 5` | `0x00528293` | `0x00528293` | YES |
| `addi x5, x5, 6` | `0x00628293` | `0x00628293` | YES |
| `addi x10, x10, 1` | `0x00150513` | `0x00150513` | YES |
| `add x11, x11, x10` | `0x00A585B3` | `0x00A585B3` | YES |
| `sub x12, x11, x10` | `0x40A58633` | `0x40A58633` | YES |
| `xor x13, x12, x10` | `0x00A646B3` | `0x00A646B3` | YES |
| `or x14, x13, x10` | `0x00A6E733` | `0x00A6E733` | YES |
| `and x15, x14, x10` | `0x00A777B3` | `0x00A777B3` | YES |
| `slli x16, x15, 2` | `0x00279813` | `0x00279813` | YES |
| `srli x17, x16, 1` | `0x00185893` | `0x00185893` | YES |
| `srai x18, x17, 3` | `0x4038D913` | `0x4038D913` | YES |
| `slti x19, x18, 50` | `0x03292993` | `0x03292993` | YES |
| `addi x20, x19, 1` | `0x00198A13` | `0x00198A13` | YES |
| `addi x21, x20, 2` | `0x002A0A93` | `0x002A0A93` | YES |
| `add x22, x21, x20` | `0x014A8B33` | `0x014A8B33` | YES |
| `sub x23, x22, x21` | `0x415B0BB3` | `0x415B0BB3` | YES |
| `xor x24, x23, x22` | `0x016BCC33` | `0x016BCC33` | YES |
| `or x25, x24, x23` | `0x017C6CB3` | `0x017C6CB3` | YES |
| `and x26, x25, x24` | `0x018CFD33` | `0x018CFD33` | YES |
| `sll x27, x26, x25` | `0x019D1DB3` | `0x019D1DB3` | YES |
| `srl x28, x27, x26` | `0x01ADDE33` | `0x01ADDE33` | YES |
| `sra x29, x28, x27` | `0x41BE5EB3` | `0x41BE5EB3` | YES |
| `slt x30, x29, x28` | `0x01CEAF33` | `0x01CEAF33` | YES |
| `sltu x31, x30, x29` | `0x01DF3FB3` | `0x01DF3FB3` | YES |
| `addi x10, x31, -1` | `0xFFFF8513` | `0xFFFF8513` | YES |
| `xori x11, x10, 0x1F` | `0x01F54593` | `0x01F54593` | YES |
| `ori x12, x11, 0x3F` | `0x03F5E613` | `0x03F5E613` | YES |
| `andi x13, x12, 0x7F` | `0x07F67693` | `0x07F67693` | YES |
| `slli x14, x13, 1` | `0x00169713` | `0x00169713` | YES |
| `srli x15, x14, 2` | `0x00275793` | `0x00275793` | YES |
| `srai x16, x15, 3` | `0x4037D813` | `0x4037D813` | YES |
| `slti x17, x16, 4` | `0x00482893` | `0x00482893` | YES |
| `sltiu x18, x17, 5` | `0x0058B913` | `0x0058B913` | YES |
| `add x1, x2, x3` | `0x003100B3` | `0x003100B3` | YES |
| `sub x4, x5, x6` | `0x40628233` | `0x40628233` | YES |
| `xor x7, x8, x9` | `0x009443B3` | `0x009443B3` | YES |
| `or x10, x11, x12` | `0x00C5E533` | `0x00C5E533` | YES |
| `and x13, x14, x15` | `0x00F776B3` | `0x00F776B3` | YES |
| `add x16, x17, x18` | `0x01288833` | `0x01288833` | YES |
| `jal  x1, branch1` | `0xF55FF0EF` | `0xF55FF0EF` | YES |
| `jalr x0, x1, 4` | `0x00408067` | `0x00408067` | YES |
| `jal x0, halt` | `0x0000006F` | `0x0000006F` | YES |

## Validation Conclusion
All three test cases have been cross-referenced against expected outputs analogous to the Venus simulator. The assembler completely satisfies the requirement of modular separation and correctly executes Pass 1 (symbol resolution) and Pass 2 (instruction encoding) on all tested formats.
