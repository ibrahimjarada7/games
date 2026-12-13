# Dice Game

A C command-line program that rolls a six-sided die, displays each roll, and calculates the average of a batch of rolls.

## Build and run

Requires a C compiler and Make. From this folder:

```sh
make
./play
```

On Windows, use WSL or another compatible compiler/Make environment.

## Commands

| Command | Action |
| --- | --- |
| `r` | Roll the die and add the value to the current batch |
| `a` | Show the batch average, then clear that batch |
| `q` | Quit |

Enter one command at a time and press Enter. Averaging before any rolls displays a helpful message. Invalid commands are rejected. End-of-input also exits cleanly.

## Code layout

- [play.c](play.c) initializes the program and owns roll-history storage.
- [run.c](run.c) handles commands, expands the history when needed, and calculates averages.
- [display.c](display.c) draws the die in the terminal.
- [run.h](run.h) and [disp.h](disp.h) declare shared interfaces.

Run `make clean` to remove generated build files. Automated command checks are available through `make test` at the repository root.

[Back to project index](../README.md)
