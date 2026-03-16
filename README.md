# RISC-V Assembler Lab

A custom-built two-pass assembler for the RV32I RISC-V instruction set, written entirely in C. Developed as part of a Computer Systems Laboratory.

## Features
- Modular C architecture (Parser, Symbol Table, Encoder, Instruction Mapping).
- **Two-Pass Pipeline** to correctly handle forward-referenced branch loops and jumps.
- Handles R-type, I-type (ALU/Mem), S-type, B-type, and J-type instruction formats.
- Complete suite of robust unit tests for verifying individual modules.

## Getting Started

### 1. Run Unit Tests
To compile the test suites and verify all internal components are functioning flawlessly:
```bash
make test
```

### 2. Generate Hex Deliverables
To compile the assembler and automatically format and generate the `.hex` machine code outputs for all three included test-case assignments:
```bash
make examples
```

### 3. Run Manually
To use the assembler on your own custom RISC-V assembly file, you should compile the project first:
```bash
make assembler
```

Then run the executable against your assembly file:
```bash
./assembler input.s output.hex
```

If you ever want to clear the generated files and compile from scratch, run:
```bash
make clean
```

## Project Structure
- `src/`: Core C modules (`assembler.c`, `parser.c`, `encode.c`, etc.)
- `tests/`: Unit tests for every core module.
- `examples/`: Complex assembly test cases (`.s`) and their verified machine code outputs (`.hex`), along with the testing report comparing it to the Venus Simulator.
