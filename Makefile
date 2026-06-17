CC      ?= gcc
FILES   ?= main.c src/*
# Turn of string format specifier checks since Macs
# have a slightly different int64_t representation.
CFLAGS  ?= -std=c23\
	-Wall -Werror -Wno-format -pedantic\
	-O3 -march=native -flto -D_GNU_SOURCE

.PHONY: all emulator assembler led dinosur_game

all: emulator assembler led

emulator:
	cd emulator; $(CC) $(FILES) $(CFLAGS) -o emulator_bin
	mv emulator/emulator_bin .

assembler:
	cd assembler; $(CC) $(FILES) $(CFLAGS) -o assembler_bin
	mv assembler/assembler_bin .

led:
	cd led; ../assembler_bin flash.s kernel8.img
	mv led/kernel8.img .

dinosaur_game:
	echo This is target specific. Please install raylib and build manually.
