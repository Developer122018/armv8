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

For the dinosaur game (with same optional flags as emulator), first install [raylib](https://github.com/raysan5/raylib) and then:

```bash
cd dinosaur_game
gcc main.c src/* -o game $(pkg-config --libs --cflags raylib)
./game
```

## Todo

- Instruction tests (perhaps want to modularise main functions and test that too)
- Instruction processing functions bugfixes
  - Instructions should all be uints in case of shift rights
  - 32 bit vs 64 bit addition and subtraction (making sure 2's complement works, casting MAY fix this we need to see)
- Format emulator output
- Parse and assemble instructions in assembler
- Pi light flashing
- Extension
- Documentation
