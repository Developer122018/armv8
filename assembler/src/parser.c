#include "../lib/parser.h"
#include <stdlib.h>
#include <string.h>

int32_t parse_int(char* integer) {
    return strtol(integer, NULL, 0);
}

int32_t parse_instruction(char* instruction, symbol_table* table) {
    // TODO
    char* opcode = strtok(instruction, " ");
    if (equals(opcode, "add")) {

    } else if (equals(opcode, "adds")) {

    } else if (equals(opcode, "sub")) {

    } else if (equals(opcode, "subs")) {

    } else if (equals(opcode, "cmp")) {

    } else if (equals(opcode, "cmn")) {

    } else if (equals(opcode, "neg")) {

    } else if (equals(opcode, "negs")) {

    } else if (equals(opcode, "and")) {

    } else if (equals(opcode, "ands")) {

    } else if (equals(opcode, "bic")) {

    } else if (equals(opcode, "bics")) {

    } else if (equals(opcode, "eor")) {

    } else if (equals(opcode, "orr")) {

    } else if (equals(opcode, "eon")) {

    } else if (equals(opcode, "orn")) {

    } else if (equals(opcode, "tst")) {

    } else if (equals(opcode, "movk")) {

    } else if (equals(opcode, "movn")) {

    } else if (equals(opcode, "movz")) {

    } else if (equals(opcode, "mov")) {

    } else if (equals(opcode, "mvn")) {

    } else if (equals(opcode, "madd")) {

    } else if (equals(opcode, "msub")) {

    } else if (equals(opcode, "mul")) {

    } else if (equals(opcode, "mneg")) {

    } else if (equals(opcode, "b")) {

    } else if (strncmp(opcode, "b.", 2) == 0) {
        // Conditional branch - check opcode starts with "b."

    } else if (equals(opcode, "br")) {

    } else if (equals(opcode, "str")) {

    } else if (equals(opcode, "ldr")) {

    } else {
        printf("ERROR: Invalid opcode in assembly instruction");
        exit(1);
    }
    return 0;
}
