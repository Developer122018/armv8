# Group 56 C Project

![](https://gitlab.doc.ic.ac.uk/lab2526_summer/armv8_56/badges/master/pipeline.svg)

Documentation for all functions is in the correspending header file.

## Compiling

The emulator, assembler, and LED can be compiled by running `make` in the root folder (or `make [task]` for a specific binary, note the LED task requires `assembler_bin` in the project root). Alternatively manual compilation (and also compilation of the extension) can be done with the commands below.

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
