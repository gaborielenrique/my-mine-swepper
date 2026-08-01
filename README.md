# terminal-mineswepper
A simple terminal-based implementation of the classic Minesweeper game written in C++, with a Python port currently in progress.

This project was created primarily to practice problem solving, recursion, data structures, and translating game logic into clean code. While the game is intentionally minimalistic, it implements the core mechanics of Minesweeper without relying on external libraries.

Features
- 10×10 game board
- Random mine generation
- Recursive reveal of empty cells (flood fill)
- Flagging suspected mines
- Mine counting for every cell
- Game-over screen that reveals all mines
- Text-based interface that runs entirely in the terminal
- Project Structure:
my-mine-sweeper/
├── c++/          # Complete C++ implementation
├── python/       # Python port (work in progress)
└── README.md
Controls

Each move is entered as a three-character command:

<Row><Column><Action>

Examples:

a4d =	Dig at row a, column 4
c7f =	Flag row c, column 7
q	= Quit the game

Rows are represented by letters (a-j) and columns by numbers (0-9).

C++ Version

The C++ implementation is complete and includes:

- Random mine placement using <random>
- Recursive revealing of connected empty cells
- Neighbor mine counting
- Terminal rendering
- Simple game loop and input handling

Build

Compile with any C++20-compatible compiler.

Example using g++:

g++ -std=c++20 main.cpp -o minesweeper
./minesweeper

Python Version

The Python implementation is a work in progress.

The goal is not simply to translate the C++ code line by line, but to write a more Pythonic version while preserving the same gameplay and functionality.

What I Learned

This project helped me practice:

- Recursive algorithms
- 2D grid manipulation
- Object-oriented programming
- Random number generation
- Separating game logic from display logic
- Translating the same algorithm between programming languages

Future Improvements

Some ideas for future versions include:

- Win condition detection
- Better input validation
- Prevent flagging already revealed cells
- First-click safety (never lose on the first move)
- Adjustable board sizes and difficulty levels
- Colored terminal output
Cross-platform screen clearing
GUI version using SDL, SFML, Qt, or Pygame
Unit tests for the game logic
