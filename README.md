# Python and C Projects

Small, runnable projects exploring interactive applications, input handling, and organizing code across files.

| Project | Language | What it does |
| --- | --- | --- |
| [Coin Catcher](coin-catcher/) | Python | Move a catcher with WASD, collect coins, and score points during a 20-second game. |
| [Dice Game](dice-game/) | C | Roll a six-sided die and calculate the average of each batch of rolls. |
| [Menu Cart](menu-cart/) | C | Add cafe items, review quantities, and calculate a checkout total. |

## Get started

```sh
git clone https://github.com/ibrahimjarada7/games.git
cd games
```

Each project folder contains its own README and run instructions. Coin Catcher needs Python 3 with Tkinter and a desktop display. The C projects need a C compiler and Make; on Windows, use WSL or a compatible development environment.

```sh
# Python game
python3 coin-catcher/coin_catcher.py

# C projects
make -C dice-game
./dice-game/play
make -C menu-cart
./menu-cart/order
```

No third-party Python packages are needed for the game or tests.

## Verify the projects

```sh
make
make test
make clean
```

The automated checks build both C programs, exercise their commands and end-of-input handling, and check Coin Catcher's boundary and game-over behavior without opening a window. GitHub Actions runs these checks on pushes and pull requests.

## Repository layout

```text
coin-catcher/    Python game and instructions
dice-game/      C dice program and Makefile
menu-cart/      C ordering program and Makefile
tests/          Automated regression checks
```

The older combined coursework collection remains in [Projects](https://github.com/ibrahimjarada7/Projects) as an archived historical snapshot. Use this repository for maintained versions.
