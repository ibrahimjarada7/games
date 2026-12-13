# Coin Catcher

A Python desktop game: move the blue catcher, collect red coins, and score as many points as possible in **20 seconds**.

## Run

Requires Python 3, Tkinter, and a graphical desktop. Tkinter is included with many Python distributions; some Linux installations need their distribution's Tkinter package.

```sh
python3 -m tkinter  # Optional: check that Tkinter opens a window
python3 coin_catcher.py
```

Run these commands from this folder. From the repository root, use `python3 coin-catcher/coin_catcher.py`. On Windows, `python` can be used instead of `python3`.

## Controls

| Key | Action |
| --- | --- |
| W | Move up |
| A | Move left |
| S | Move down |
| D | Move right |

Click the game window if it does not have keyboard focus. Each coin adds one point and moves to a random position. The catcher stays inside the game area. When time runs out, movement and scoring stop and the final score appears. Close and reopen the program to play again.

## How it works

- A class keeps the score, timer, and interface together.
- Keyboard events move the catcher in 20-pixel steps.
- Overlapping bounding boxes trigger coin collection.
- Scheduled timer updates keep the interface responsive.

## Settings

The constants in [coin_catcher.py](coin_catcher.py) control the game:

| Setting | Current value | Meaning |
| --- | --- | --- |
| `WINDOW_SIZE` | 700 | Width and height of the square game area, in pixels |
| `BALL_SIZE` | 40 | Radius of the catcher and coin |
| `time_limit` | 20 | Game duration, in seconds |

## Current limits

There is no restart button, sound, or saved high-score table. Collision detection uses bounding boxes rather than exact circle distance.

[Back to project index](../README.md)
