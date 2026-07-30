#include <chrono>
#include <iostream>
#include <random>
#include <ranges>
#include <thread>
#include <vector>
constexpr int GRID_SIZE = 10;
struct Cell {
  bool mine = false;
  bool revealed = false;
  bool flagged = false;
  int nearby_mines = 0;
  char display(bool game_over) const {
    if (flagged)
      return 'F';
    if (!revealed)
      return (game_over && mine) ? 'M' : '#';
    return (nearby_mines == 0 && revealed) ? ' ' : '0' + nearby_mines;
  }
};
void display_graph(const std::vector<std::vector<Cell>> &table,
                   const bool game_over = false) {
  system("cls");
  char letters[GRID_SIZE];
  std::cout << "  ";
  for (int i : std::views::iota(0, GRID_SIZE)) {
    std::cout << i << ' ';
    letters[i] = static_cast<char>(i + 97);
  }
  for (const auto &[row, letter] : std::views::zip(table, letters)) {
    std::cout << "\n" << letter << ' ';
    for (const auto &element : row)
      std::cout << element.display(game_over) << ' ';
  }
  std::cout << "\n";
  if (game_over) {
    std::cout << "Game Over!";
    exit(0);
  }
  return;
}
int count_nearby_mines(const std::vector<std::vector<Cell>> &table, const int x,
                       const int y) {
  int nearby_mines = 0, left_bound = (x > 0) ? -1 : 0,
      right_bound = (x < GRID_SIZE - 1) ? 1 : 0, upper_bound = (y > 0) ? -1 : 0,
      lower_bound = (y < GRID_SIZE - 1) ? 1 : 0;
  for (int i = left_bound; i <= right_bound; i++) {
    for (int j = upper_bound; j <= lower_bound; j++) {
      if (i == 0 && j == 0)
        continue;
      if (table[y + j][x + i].mine)
        nearby_mines++;
    }
  }
  return nearby_mines;
}
void reveal_square(std::vector<std::vector<Cell>> &table, const int column,
                   const int row) {
  if (table[row][column].nearby_mines == 0 && !table[row][column].revealed &&
      !table[row][column].mine) {
    table[row][column].revealed = true;
    int left_bound = (column > 0) ? -1 : 0,
        right_bound = (column < GRID_SIZE - 1) ? 1 : 0,
        upper_bound = (row > 0) ? -1 : 0,
        lower_bound = (row < GRID_SIZE - 1) ? 1 : 0;
    for (int i = left_bound; i <= right_bound; i++) {
      for (int j = upper_bound; j <= lower_bound; j++) {
        if (i == 0 && j == 0)
          continue;
        reveal_square(table, column + i, row + j);
      }
    }
  } else if (!table[row][column].revealed && !table[row][column].mine)
    table[row][column].revealed = true;
}
void update_table(std::vector<std::vector<Cell>> &table, const char row,
                  const int column, const char action) {
  if (action == 'd' && !table[row - 'a'][column].mine)
    reveal_square(table, column, row - 'a');
  else if (action == 'd' && table[row - 'a'][column].mine)
    display_graph(table, true);
  else
    table[row - 'a'][column].flagged = true;
}
int main() {
  std::mt19937 gen(std::random_device{}());
  std::uniform_int_distribution<> dist(0, GRID_SIZE - 1);
  std::vector<std::vector<Cell>> game_graph(GRID_SIZE,
                                            std::vector<Cell>(GRID_SIZE));
  for (int i = 0; i < (GRID_SIZE * GRID_SIZE) / 4; i++)
    game_graph[dist(gen)][dist(gen)].mine = true;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++)
      game_graph[i][j].nearby_mines = count_nearby_mines(game_graph, i, j);
  }
  std::string input = " ";
  std::cout << "welcome to my mine sweeper game" << "\n";
  std::this_thread::sleep_for(std::chrono::milliseconds(1000));
  display_graph(game_graph);
  std::this_thread::sleep_for(std::chrono::milliseconds(1000));
  std::cin >> input;
  while (input != "q") {
    update_table(game_graph, input[0], input[1] - '0', input[2]);
    display_graph(game_graph);
    std::cout
        << "Input the coordinates of the cell you want to either dig out or "
           "flag (ex: a4f is for flagging a4, and b5d is for digging b5)\nOr "
        << "press q then enter to quit the game\n";
    std::cin >> input;
  }
  return 0;
}
