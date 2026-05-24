#include "../../assembler/lib/parser.h"
#include <assert.h>

void parse_int_test() {
    printf("\nStarting parse int test...\n");

    assert(parse_int("12251") == 12251);
    assert(parse_int("-231") == -231);
    assert(parse_int("0xaB") == 171);
    assert(parse_int("-0x123") == -291);

    printf("Finished parse int test...\n");
}
