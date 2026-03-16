#include "encode.h"

uint32_t encode_r(uint8_t opcode, uint8_t funct3, uint8_t funct7, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    return (opcode & 0x7F) |
           ((rd & 0x1F) << 7) |
           ((funct3 & 0x7) << 12) |
           ((rs1 & 0x1F) << 15) |
           ((rs2 & 0x1F) << 20) |
           ((funct7 & 0x7F) << 25);
}

uint32_t encode_i(uint8_t opcode, uint8_t funct3, uint8_t rd, uint8_t rs1, uint32_t imm) {
    return (opcode & 0x7F) |
           ((rd & 0x1F) << 7) |
           ((funct3 & 0x7) << 12) |
           ((rs1 & 0x1F) << 15) |
           ((imm & 0xFFF) << 20);
}

uint32_t encode_s(uint8_t opcode, uint8_t funct3, uint8_t rs1, uint8_t rs2, uint32_t imm) {
    uint32_t imm4_0 = imm & 0x1F;
    uint32_t imm11_5 = (imm >> 5) & 0x7F;
    return (opcode & 0x7F) |
           (imm4_0 << 7) |
           ((funct3 & 0x7) << 12) |
           ((rs1 & 0x1F) << 15) |
           ((rs2 & 0x1F) << 20) |
           (imm11_5 << 25);
}

uint32_t encode_b(uint8_t opcode, uint8_t funct3, uint8_t rs1, uint8_t rs2, uint32_t imm) {
    uint32_t imm11 = (imm >> 11) & 0x1;
    uint32_t imm4_1 = (imm >> 1) & 0xF;
    uint32_t imm10_5 = (imm >> 5) & 0x3F;
    uint32_t imm12 = (imm >> 12) & 0x1;
    return (opcode & 0x7F) |
           (imm11 << 7) |
           (imm4_1 << 8) |
           ((funct3 & 0x7) << 12) |
           ((rs1 & 0x1F) << 15) |
           ((rs2 & 0x1F) << 20) |
           (imm10_5 << 25) |
           (imm12 << 31);
}

uint32_t encode_j(uint8_t opcode, uint8_t rd, uint32_t imm) {
    uint32_t imm19_12 = (imm >> 12) & 0xFF;
    uint32_t imm11 = (imm >> 11) & 0x1;
    uint32_t imm10_1 = (imm >> 1) & 0x3FF;
    uint32_t imm20 = (imm >> 20) & 0x1;
    return (opcode & 0x7F) |
           ((rd & 0x1F) << 7) |
           (imm19_12 << 12) |
           (imm11 << 20) |
           (imm10_1 << 21) |
           (imm20 << 31);
}
