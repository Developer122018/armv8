# Group 56 C Project

![](https://gitlab.doc.ic.ac.uk/lab2526_summer/armv8_56/badges/master/pipeline.svg)

Documentation for all functions is in the correspending header file.

## Compiling

Compile with the following command (optional arguments in `[]` for optimisations, in `<>` for a stricter compiler):

```bash
cd emulator
gcc main.c src/* -o emulator [-O3 -march=native -flto] <-Wall -Werror -pedantic>
```

Similar for assembler. For tests:

```bash
cd test
gcc test.c ../emulator/src/* ../assembler/src/* -o test -Wall -Werror -pedantic
```

## Todo

- Tests (perhaps want to modularise main functions)
- May need to change emulator error handling
- Parse and execute instructions in emulator
- Format emulator output and load binary file into memory
- Parse and assemble instructions in assembler
- Pi light flashing
- Extension
- Documentation
