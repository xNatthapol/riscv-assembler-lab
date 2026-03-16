#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

void parse_line(const char *line, ParsedLine *parsed) {
    memset(parsed, 0, sizeof(ParsedLine));
    if (!line) return;

    char buf[256];
    strncpy(buf, line, 255);
    buf[255] = '\0';

    // Strip comments
    char *hash = strchr(buf, '#');
    if (hash) *hash = '\0';

    // Delimiters for tokens: comma, space, tab, newline, parentheses
    const char *delims = " ,\t\r\n()";

    char *colon = strchr(buf, ':');
    char *start = buf;

    if (colon) {
        *colon = '\0';
        // Extract label
        char label_buf[MAX_TOKEN_LEN] = {0};
        if (sscanf(buf, "%31s", label_buf) == 1) {
            strncpy(parsed->label, label_buf, MAX_TOKEN_LEN - 1);
        }
        start = colon + 1;
    }

    char *token = strtok(start, delims);
    if (token) {
        strncpy(parsed->mnemonic, token, MAX_TOKEN_LEN - 1);
        token = strtok(NULL, delims);
        while (token && parsed->num_operands < MAX_OPERANDS) {
            strncpy(parsed->operands[parsed->num_operands++], token, MAX_TOKEN_LEN - 1);
            token = strtok(NULL, delims);
        }
    }
}
