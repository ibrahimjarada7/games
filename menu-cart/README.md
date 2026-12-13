# Menu Cart

A C command-line cafe ordering program with a four-item menu, an expandable shopping cart, quantity tracking, and checkout totals.

## Build and run

Requires a C compiler and Make. From this folder:

```sh
make
./order
```

On Windows, use WSL or another compatible compiler/Make environment.

## Commands

| Command | Action |
| --- | --- |
| `t` | Add a turkey and cheese sandwich ($10.99) |
| `c` | Add a cheese pizza slice ($4.95) |
| `a` | Add an apple ($1.49) |
| `w` | Add a water bottle ($1.00) |
| `o` | Review cart quantities and item subtotals |
| `m` | Show the menu again |
| `q` | Display the total and exit |

Enter one command at a time and press Enter. Selecting an item repeatedly increases its quantity instead of adding duplicate rows. Invalid selections and empty carts display helpful messages. End-of-input exits cleanly.

Totals use the listed prices; taxes and payments are not implemented. There is no remove-item command or saved order history.

## Code layout

- [order.c](order.c) handles selections, cart storage, and checkout.
- [disp.c](disp.c) displays the menu and cart.
- [disp.h](disp.h) defines the shared item record and display interfaces.

Run `make clean` to remove generated build files. Automated checks at the repository root cover repeated selections, all menu items, invalid input, empty checkout, and end-of-input.

[Back to project index](../README.md)
