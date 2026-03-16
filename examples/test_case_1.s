# =========================================================
# Test Case 1: Mathematical sequences and Memory
# =========================================================
start:
    addi x1, x0, 10
    addi x2, x0, 1
    addi x3, x0, 1
    
    # mem test
    sw x1, 0(x2)
    sw x2, 4(x2)
    lw x4, 0(x2)
    lw x5, 4(x2)
    
    # arithmetic
    add x4, x4, x5
    sub x4, x4, x5
    addi x4, x4, 2
    add x5, x4, x1
    sub x5, x5, x2
    xor x6, x5, x4
    or x7, x5, x6
    and x8, x7, x4
    
loop:
    beq x1, x0, end
    add x6, x2, x3
    addi x2, x3, 0
    addi x3, x6, 0
    addi x1, x1, -1
    bne x1, x0, loop
end:
    jal x7, start
