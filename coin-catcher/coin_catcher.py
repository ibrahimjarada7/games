import tkinter as tk
import random
import time


WINDOW_SIZE = 700
BALL_SIZE = 40
time_limit = 20

class CoinCatcherGame:
    def __init__(self, root):
        self.root = root
        self.root.title("Coin Catcher - Tkinter Edition")

        self.canvas = tk.Canvas(root, width=WINDOW_SIZE, height=WINDOW_SIZE, bg="light blue")
        self.canvas.pack()

        self.start_time = time.monotonic()
        self.game_over = False
        self.score = 0

        # starting positions
        self.catcher_x = WINDOW_SIZE // 2
        self.catcher_y = WINDOW_SIZE // 2

        self.coin_x = random.randint(50, WINDOW_SIZE - 50)
        self.coin_y = random.randint(50, WINDOW_SIZE - 50)

        # create objects
        self.catcher = self.canvas.create_oval(
            self.catcher_x - BALL_SIZE,
            self.catcher_y - BALL_SIZE,
            self.catcher_x + BALL_SIZE,
            self.catcher_y + BALL_SIZE,
            fill="blue"
        )

        self.coin = self.canvas.create_oval(
            self.coin_x - BALL_SIZE,
            self.coin_y - BALL_SIZE,
            self.coin_x + BALL_SIZE,
            self.coin_y + BALL_SIZE,
            fill="red"
        )

        self.score_text = self.canvas.create_text(
            80, 20, text="Score: 0", font=("Arial", 16)
        )

        self.time_text = self.canvas.create_text(
            500, 20, text="Time: 20", font=("Arial", 16)
        )

        root.bind("<KeyPress>", self.move)

        self.update_game()

    def move(self, event):
        if self.game_over:
            return
        if time.monotonic() - self.start_time >= time_limit:
            self.end_game()
            return
        step = 20
        movement = {"w": (0, -step), "s": (0, step),
                    "a": (-step, 0), "d": (step, 0)}
        if event.keysym.lower() not in movement:
            return
        dx, dy = movement[event.keysym.lower()]
        x0, y0, x1, y1 = self.canvas.coords(self.catcher)
        dx = max(-x0, min(dx, WINDOW_SIZE - x1))
        dy = max(-y0, min(dy, WINDOW_SIZE - y1))
        self.canvas.move(self.catcher, dx, dy)

        self.check_collision()

    def check_collision(self):
        if self.game_over:
            return
        catcher_pos = self.canvas.coords(self.catcher)
        coin_pos = self.canvas.coords(self.coin)

        # simple bounding-box collision
        if (catcher_pos[0] < coin_pos[2] and
            catcher_pos[2] > coin_pos[0] and
            catcher_pos[1] < coin_pos[3] and
            catcher_pos[3] > coin_pos[1]):

            self.score += 1
            self.canvas.itemconfig(self.score_text, text=f"Score: {self.score}")

            # move coin to new random location
            new_x = random.randint(50, WINDOW_SIZE - 50)
            new_y = random.randint(50, WINDOW_SIZE - 50)

            self.canvas.coords(
                self.coin,
                new_x - BALL_SIZE,
                new_y - BALL_SIZE,
                new_x + BALL_SIZE,
                new_y + BALL_SIZE
            )

    def update_game(self):
        if self.game_over:
            return
        elapsed = int(time.monotonic() - self.start_time)
        remaining = max(0, time_limit - elapsed)

        self.canvas.itemconfig(self.time_text, text=f"Time: {remaining}")

        if remaining > 0:
            self.root.after(100, self.update_game)
        else:
            self.end_game()

    def end_game(self):
        if self.game_over:
            return
        self.game_over = True
        self.canvas.itemconfig(self.time_text, text="Time: 0")
        self.canvas.create_text(
            WINDOW_SIZE // 2,
            WINDOW_SIZE // 2,
            text=f"GAME OVER\nFinal Score: {self.score}",
            font=("Arial", 24),
            fill="black"
        )


def main():
    root = tk.Tk()
    game = CoinCatcherGame(root)
    root.mainloop()


if __name__ == "__main__":
    main()

