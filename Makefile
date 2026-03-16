CC=gcc
CFLAGS=-Wall -Wextra -Isrc

all: assembler examples

SRC=src/assembler.c src/parser.c src/registers.c src/instr_table.c src/symbols.c src/encode.c
MAIN_SRC=src/main.c $(SRC)

assembler:
	$(CC) $(CFLAGS) $(MAIN_SRC) -o assembler

examples: assembler
	./assembler examples/test_case_1.s examples/test_case_1.hex
	./assembler examples/test_case_2.s examples/test_case_2.hex
	./assembler examples/test_case_3.s examples/test_case_3.hex

test_registers:
	$(CC) $(CFLAGS) tests/test_registers.c src/registers.c -o test_registers

test_parser:
	$(CC) $(CFLAGS) tests/test_parser.c src/parser.c -o test_parser

test_instr_table:
	$(CC) $(CFLAGS) tests/test_instr_table.c src/instr_table.c -o test_instr_table

test_symbols:
	$(CC) $(CFLAGS) tests/test_symbols.c src/symbols.c -o test_symbols

test_encode:
	$(CC) $(CFLAGS) tests/test_encode.c src/encode.c -o test_encode

test_assembler:
	$(CC) $(CFLAGS) tests/test_assembler.c $(SRC) -o test_assembler

test: test_registers test_parser test_instr_table test_symbols test_encode test_assembler
	./test_registers
	./test_parser
	./test_instr_table
	./test_symbols
	./test_encode
	./test_assembler

clean:
	rm -f test_registers test_parser test_instr_table test_symbols test_encode test_assembler assembler test.s test.hex a.hex examples/*.hex
