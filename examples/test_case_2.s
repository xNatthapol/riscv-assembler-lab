# =========================================================
# Test Case 2: Array Operations and branching
# =========================================================
init:
    addi x10, x0, 0
    addi x11, x0, 5
    addi x12, x0, 100
    # store elements
    sw x11, 0(x10)
    sw x12, 4(x10)
    addi x11, x0, 2
    sw x11, 8(x10)
    addi x11, x0, 8
    sw x11, 12(x10)
    addi x11, x0, 1
    sw x11, 16(x10)
    addi x20, x0, 5     # size
    addi x21, x0, 0     # sum

sum_loop:
    beq x20, x0, sum_end
    lw x22, 0(x10)
    add x21, x21, x22
    addi x10, x10, 4
    addi x20, x20, -1
    jal x0, sum_loop

sum_end:
    # shift arithmetic test
    sll x23, x21, x0
    srl x24, x23, x0
    sra x25, x24, x0
    slt x26, x21, x22
    sltu x27, x21, x22
    xor x28, x26, x27
    or x29, x28, x25
    and x30, x29, x21

    # arithmetic and logic section
    addi x31, x0, -1
    xor x30, x31, x21
    or x29, x30, x22
    and x28, x29, x23
    slli x27, x28, 2
    slti x26, x27, 100
    sltiu x25, x27, 50
    xori x24, x25, 1
    ori x23, x24, 15

    # memory unsigned test
    lbu x1, 0(x0)
    lhu x2, 2(x0)
    lb x3, 4(x0)
    lh x4, 6(x0)

    # I-type shift tests
    slli x5, x1, 2
    srli x6, x2, 1
    srai x7, x3, 3

    # branch boundary test
    blt x0, x1, blt_t
    bge x1, x0, bge_t
    bltu x2, x3, bltu_t
    bgeu x3, x2, bgeu_t

blt_t:  addi x1, x1, 1
bge_t:  addi x1, x1, 2
bltu_t:  addi x1, x1, 3
bgeu_t:  addi x1, x1, 4

end:    
    jalr x0, x1, 0
