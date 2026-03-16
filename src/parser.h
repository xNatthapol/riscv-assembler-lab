#ifndef PARSER_H
#define PARSER_H

#define MAX_OPERANDS 3
#define MAX_TOKEN_LEN 32

typedef struct {
    char label[MAX_TOKEN_LEN];
    char mnemonic[MAX_TOKEN_LEN];
    char operands[MAX_OPERANDS][MAX_TOKEN_LEN];
    int num_operands;
} ParsedLine;

void parse_line(const char *line, ParsedLine *parsed);

#endif // PARSER_H
