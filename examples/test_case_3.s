# =========================================================
# Test Case 3: Bubble sort, exhaustive instructions
# =========================================================
start:
    # set up some pseudo stack or array
    addi x2, x0, 256    # SP
    addi x10, x2, 0     # array ptr
    
    # initialize 10 elements
    addi x5, x0, 10
    sw x5, 0(x10)
    addi x5, x0, 4
    sw x5, 4(x10)
    addi x5, x0, -1
    sw x5, 8(x10)
    addi x5, x0, 8
    sw x5, 12(x10)
    addi x5, x0, 3
    sw x5, 16(x10)
    addi x5, x0, 7
    sw x5, 20(x10)
    addi x5, x0, -5
    sw x5, 24(x10)
    addi x5, x0, 2
    sw x5, 28(x10)
    addi x5, x0, 0
    sw x5, 32(x10)
    addi x5, x0, 9
    sw x5, 36(x10)

    # bubble sort logic
    addi x11, x0, 10    # n = 10
outer_loop:
    addi x12, x0, 0     # swapped = 0
    addi x13, x0, 1     # i = 1
inner_loop:
    bge x13, x11, inner_end
    
    # calc offsets
    slli x14, x13, 2    # x14 = i * 4
    addi x15, x14, -4   # x15 = (i-1) * 4
    add x16, x10, x15   # ptr[i-1]
    add x17, x10, x14   # ptr[i]
    
    lw x18, 0(x16)      # val1
    lw x19, 0(x17)      # val2
    
    ble_impl:
    # blt equivalent check
    slt x20, x19, x18   # val2 < val1 ?
    beq x20, x0, no_swap
    
    # swap
    sw x19, 0(x16)
    sw x18, 0(x17)
    addi x12, x0, 1     # swapped = 1
    
no_swap:
    addi x13, x13, 1
    jal x0, inner_loop
    
inner_end:
    beq x12, x0, outer_end
    addi x11, x11, -1
    jal x0, outer_loop

outer_end:
    
    # logic tests R-type
    add x1, x2, x3
    sub x1, x2, x3
    and x1, x2, x3
    or  x1, x2, x3
    xor x1, x2, x3
    sll x1, x2, x3
    srl x1, x2, x3
    sra x1, x2, x3
    slt x1, x2, x3
    sltu x1, x2, x3
    
    # logic tests I-type
    addi x30, x31, 1234
    andi x30, x31, 1023
    ori x30, x31, 2047
    xori x30, x31, -12
    slli x30, x31, 12
    srli x30, x31, 12
    srai x30, x31, 12
    slti x30, x31, 5
    sltiu x30, x31, 5

    # memory tests
    lb  x20, 0(x2)
    lh  x20, 2(x2)
    lw  x20, 4(x2)
    lbu x20, 0(x2)
    lhu x20, 2(x2)
    sb  x20, 0(x2)
    sh  x20, 2(x2)
    sw  x20, 4(x2)

    # branches
    beq  x5, x6, branch1
    bne  x5, x6, branch2
    blt  x5, x6, branch3
    bge  x5, x6, branch4
    bltu x5, x6, branch5
    bgeu x5, x6, branch6

branch1: addi x5, x5, 1
branch2: addi x5, x5, 2
branch3: addi x5, x5, 3
branch4: addi x5, x5, 4
branch5: addi x5, x5, 5
branch6: addi x5, x5, 6

    addi x10, x10, 1
    add x11, x11, x10
    sub x12, x11, x10
    xor x13, x12, x10
    or x14, x13, x10
    and x15, x14, x10
    slli x16, x15, 2
    srli x17, x16, 1
    srai x18, x17, 3
    slti x19, x18, 50
    addi x20, x19, 1
    addi x21, x20, 2
    add x22, x21, x20
    sub x23, x22, x21
    xor x24, x23, x22
    or x25, x24, x23
    and x26, x25, x24
    sll x27, x26, x25
    srl x28, x27, x26
    sra x29, x28, x27
    slt x30, x29, x28
    sltu x31, x30, x29
    addi x10, x31, -1
    xori x11, x10, 0x1F
    ori x12, x11, 0x3F
    andi x13, x12, 0x7F
    slli x14, x13, 1
    srli x15, x14, 2
    srai x16, x15, 3
    slti x17, x16, 4
    sltiu x18, x17, 5
    add x1, x2, x3
    sub x4, x5, x6
    xor x7, x8, x9
    or x10, x11, x12
    and x13, x14, x15
    add x16, x17, x18

    # jumps
    jal  x1, branch1
    jalr x0, x1, 4
    
halt:
    jal x0, halt
