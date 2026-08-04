import random, time, sys, os
from dataclasses import dataclass

GRID_SIZE: int = 10


@dataclass
class Cell:
    mine: bool = False
    revealed: bool = False
    flagged: bool = False
    nearby_mines: int = 0

    def display(self, game_over: bool):
        if self.flagged:
            return "F"
        elif not self.revealed:
            return "M" if game_over and self.mine else "#"
        return (
            " "
            if self.nearby_mines == 0 and self.revealed
            else int("0") + self.nearby_mines
        )


def display_graph(table: list[list[Cell]], game_over: bool = False) -> None:
    os.system("clear")

    return


def count_nearby_mines(table: list[list[Cell]], x: int, y: int) -> int:
    nearby_mines = 0
    (left_bound, right_bound, upper_bound, lower_bound) = (
        -1 if x > 0 else 0,
        1 if x < GRID_SIZE else 0,
        -1 if y > 0 else 0,
        1 if y < GRID_SIZE else 0,
    )
    for i in range(left_bound, right_bound + 1):
        for j in range(upper_bound, lower_bound + 1):
            if (i, j) == (0, 0):
                continue
            if table[y + j][x + i].mine:
                nearby_mines += 1
    return nearby_mines


def reveal_square(table: list[list[Cell]], column: int, row: int) -> None:
    if (
        table[row][column].nearby_mines == 0
        and not table[row][column].revealed
        and not table[row][column].mine
    ):
        table[row][column].revealed = True
        (left_bound, right_bound, upper_bound, lower_bound) = (
            -1 if column > 0 else 0,
            1 if column < GRID_SIZE else 0,
            -1 if row > 0 else 0,
            1 if row < GRID_SIZE else 0,
        )
        for i in range(left_bound, right_bound + 1):
            for j in range(upper_bound, lower_bound + 1):
                if (i, j) == (0, 0):
                    continue
                reveal_square(table, column + i, row + j)
    elif not table[row][column].revealed and not table[row][column].mine:
        table[row][column].revealed = True


def update_table(table: list[list[Cell]], row: str, column: int, action: str) -> None:
    if action == "d" and not table[int(row) - int("a")][column].mine:
        reveal_square(table, column, int(row) - int("a"))
    elif action == "d" and table[int(row) - int("a")][column].mine:
        display_graph(table, game_over=True)
    else:
        table[int(row) - int("a")][column].flagged = True
