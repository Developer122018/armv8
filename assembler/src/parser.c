#include "../lib/parser.h"
#include <stdlib.h>

int32_t parse_int(char* integer) {
    return strtol(integer, NULL, 0);
}

int32_t parse_instruction(char* instruction, symbol_table* table) {
    // TODO
    return 0;
}
