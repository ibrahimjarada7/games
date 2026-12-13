"""Regression checks for the documented commands and game boundaries."""
import importlib.util
from pathlib import Path
import re
import subprocess
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import MagicMock, patch

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("coin_catcher", ROOT / "coin-catcher/coin_catcher.py")
coin = importlib.util.module_from_spec(spec)
# The logic tests do not require Tk or a desktop window.
with patch.dict(sys.modules, {"tkinter": MagicMock()}):
    spec.loader.exec_module(coin)


class CommandLineTests(unittest.TestCase):
    def run_program(self, name, commands):
        executable = ROOT / name / ("play" if name == "dice-game" else "order")
        result = subprocess.run([str(executable)], input=commands, text=True,
                                capture_output=True, timeout=5)
        self.assertEqual(result.returncode, 0, result.stderr)
        return result.stdout

    def test_dice_average_uses_actual_rolls_and_resets(self):
        output = self.run_program("dice-game", "r\n" * 35 + "a\na\nq\n")
        rolls = [int(x) for x in re.findall(r"Dice value: ([0-9]+)", output)]
        self.assertEqual(len(rolls), 35)  # Exceeds initial history capacity.
        self.assertTrue(all(1 <= x <= 6 for x in rolls))
        self.assertIn(f"Average of your last 35 rolls: {sum(rolls) / 35:.2f}", output)
        self.assertIn("No rolls yet", output)

    def test_dice_empty_average_and_invalid_command(self):
        output = self.run_program("dice-game", "a\nx\nq\n")
        self.assertIn("No rolls yet", output)
        self.assertIn("Invalid command", output)

    def test_menu_quantities_and_total(self):
        output = self.run_program("menu-cart", "t\nt\nc\na\nw\no\nq\n")
        self.assertIn("Quantity = 2 | Subtotal = $21.98", output)
        self.assertIn("Your total is $29.42", output)

    def test_menu_empty_cart_and_invalid_command(self):
        output = self.run_program("menu-cart", "o\nx\nq\n")
        self.assertIn("There are currently no items", output)
        self.assertIn("Invalid symbol", output)
        self.assertIn("Your total is $0.00", output)

    def test_end_of_input_exits_both_programs(self):
        for name in ["dice-game", "menu-cart"]:
            for commands in ["", "r\n" if name == "dice-game" else "t\n"]:
                with self.subTest(name=name, commands=commands):
                    self.run_program(name, commands)


class CoinCatcherTests(unittest.TestCase):
    def setUp(self):
        self.game = coin.CoinCatcherGame.__new__(coin.CoinCatcherGame)
        self.game.canvas = MagicMock()
        self.game.catcher, self.game.coin = 1, 2
        self.game.time_text, self.game.score_text = 3, 4
        self.game.start_time = 0
        self.game.game_over = False
        self.game.score = 0

    def test_catcher_stays_inside_each_boundary(self):
        cases = [("a", [0, 50, 80, 130]), ("w", [50, 0, 130, 80]),
                 ("d", [620, 50, 700, 130]), ("s", [50, 620, 130, 700])]
        self.game.check_collision = MagicMock()
        for key, bounds in cases:
            self.game.canvas.coords.return_value = bounds
            with patch.object(coin.time, "monotonic", return_value=1):
                self.game.move(SimpleNamespace(keysym=key))
            self.game.canvas.move.assert_called_with(self.game.catcher, 0, 0)

    def test_timer_expiration_stops_movement_and_scoring(self):
        with patch.object(coin.time, "monotonic", return_value=coin.time_limit):
            self.game.move(SimpleNamespace(keysym="w"))
        self.assertTrue(self.game.game_over)
        self.game.canvas.move.assert_not_called()
        self.game.check_collision()
        self.assertEqual(self.game.score, 0)
        self.game.end_game()
        self.game.canvas.create_text.assert_called_once()

    def test_coin_collection_updates_score_and_position(self):
        self.game.canvas.coords.side_effect = [[0, 0, 80, 80], [20, 20, 100, 100], None]
        with patch.object(coin.random, "randint", return_value=100):
            self.game.check_collision()
        self.assertEqual(self.game.score, 1)
        self.game.canvas.itemconfig.assert_called_with(self.game.score_text, text="Score: 1")
        self.game.canvas.coords.assert_called_with(self.game.coin, 60, 60, 140, 140)


if __name__ == "__main__":
    unittest.main()
