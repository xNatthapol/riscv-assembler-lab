#include <stdio.h>
#include "../src/encode.h"

int main() {
    int passed = 0;
    int failed = 0;

    // add x1, x2, x3 -> 0000000 00011 00010 000 00001 0110011 -> 0x003100b3
    uint32_t inst_add = encode_r(0x33, 0x0, 0x00, 1, 2, 3);
    if (inst_add == 0x003100b3) passed++; else { printf("Fail encode_r\n"); failed++; }

    // addi x1, x2, -1 -> 111111111111 00010 000 00001 0010011 -> 0xfff10093
    uint32_t inst_addi = encode_i(0x13, 0x0, 1, 2, (uint32_t)-1);
    if (inst_addi == 0xfff10093) passed++; else { printf("Fail encode_i: %x\n", inst_addi); failed++; }

    // jal x1, -4 -> imm20=1, imm10:1=1111111110, imm11=1, imm19:12=11111111
    uint32_t inst_jal = encode_j(0x6f, 1, (uint32_t)-4);
    if (inst_jal == 0xffdff0ef) passed++; else { printf("Fail encode_j: %x\n", inst_jal); failed++; }

    if (failed == 0) {
        printf("All %d test(s) passed for encode.\n", passed);
        return 0;
    } else {
        printf("%d test(s) failed.\n", failed);
        return 1;
    }
}
