import random 
import time
from dataclasses import dataclass

GRID_SIZE : int = 10

@dataclass
class cell:
    mine : bool = False
    revealed : bool = False
    flagged : bool = False
    nearby_mines : int = 0
    def display(game_over : bool):
        if self.flagged:
            return 'F'
        elif not self.revealed:
            return 'M' if game_over and self.mine else '#'
        return ' ' if self.nearby_mines == 0 and self.revealed else '0' + self.nearby_mines


def display_graph(table : list[list[Cell]], game_over : bool = False) -> None:
    pass


def count_nearby_mines(table : list[list[Cell]], x : int, y : int) -> int:
    nearby_mines = 0
    (left_bound, right_bound, upper_bound, lower_bound) = (
        -1 if x > 0 else 0,
        1 if x < GRID_SIZE else 0,
        -1 if y > 0 else 0,
        1 if y < GRID_SIZE else 0
    )
    for i in range(left_bound, right_bound + 1):
        for j in range(upper_bound, lower_bound + 1):
            if (i, j) == (0, 0):
                continue
            if table[y + j][x + i].mine:
                nearby_mines += 1
    return nearby_mines


def reveal_square(table : list[list[Cell]], column : int, row : int) -> None:
    pass


def update_table(table : [list[list[Cell]], row : str, column : int, action : str) -> None:
    pass



