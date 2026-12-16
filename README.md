# PF-Sudoku-Project
Sudoku Project for PF by BSCS26001 and BSCS26079
## How to play Sudoku

### Objective 
Fill the **9×9 grid** with digits from **1 to 9** so that every cell is completed without breaking any placement rules.

### Rules 
Every digit placed on the board must be unique within three regions:
1. **Row Rule:** Each horizontal row (1–9) must contain the digits `1` through `9` with no duplicates.
2. **Column Rule:** Each vertical column (1–9) must contain the digits `1` through `9` with no duplicates.
3. **3×3 Box Rule:** Each of the nine **3×3 subgrids** (separated by lines on the board) must contain the digits `1` through `9` with no duplicates.

### Gameplay and controls 
* **Clues vs. Player Entries:** The game starts with pre-filled numbers (**clues**) loaded from `puzzle.txt`. Clues are locked and cannot be changed or erased.Clues are displayed in **Cyan, and player entries are displayed in **Yellow* (mapped to a–i for 1–9 on the grid).
* **Conflict Highlighting:** Conflicting entries on the board are highlighted in *Red*, and check scans the board for errors and completion.
* **Placing a Number:** Enter the **row** (`1–9`), **column** (`1–9`), and **value** (`1–9`). If the move breaks any of the three rules above, the game rejects it and tells you which rule was violated and why.
* **Erasing a Cell:** Use erase r c to clear any player-entered cell back to `.`.
* **Pencil Notes:** Use note r c v to toggle temporary candidate digits in empty cells. Active notes are displayed in *Gray*.
* **Winning the Game:** Once all 81 cells are filled and obey all three rules, the puzzle is solved and the game displays your total move count and completion time,  and saves your score to the leaderboard for the current difficulty.


## Work Division 

### Phase 1 
The development of Phase 1 is divided as given below:
* **Architecture and skeleton setup by BSCS26079:** Constructed the core `Sudoku` struct, defined all required function prototypes, and built the number-based main menu loop (with Phase 2 placeholders) as the foundation for the project, and implemented `placeNumber()`, `eraseNumber()`, and `checkCompletion()`.

* **Function Implementation by BSCS26001:** Writing the implementation for each remaining prototyped function ((`readInt()`, `newGame()`, `printBoard()`, `isValidMove()`, and `playGame()`) based on the agreed-upon structure—handling puzzle loading, board display, move validation, clue protection, and the gameplay loop. And then integrating them into the main menu loop, handling file parsing, board rendering, rule validation, and gameplay mechanics.

### Phase 2 and Bonus feautures
* **Data Management and UI by BSCS26079:** Implemented binary file save/load (`saveGame()`, `loadGame()`), move history undo (`undoMove()`), and difficulty-based high scores (`saveHighscore()`, `displayHighscores()`), along with ANSI color console formatting, conflict highlighting, and main menu integration.
* **Algorithmic Logic and Gameplay by BSCS26001:** Implemented the recursive backtracking solver (`solveBoard()`), hint system (`giveHint()`), candidate checker (`showCandidates()`), puzzle generator with unique-solution counting (`generatePuzzle()`, `countSolutions()`), pencil notes support, and completion/conflict checking updates.


## Core architecture and logic 
### 1. Game State 
The entire game is stored in one `Sudoku` struct and passed by a pointer ('Sudoku* S')
* `board[9][9]`: The live 9×9 grid updated as the player places or erases numbers.
* `initial[9][9]`: A locked copy of the original puzzle clues so fixed numbers cannot be overwritten or erased.
*  `notes[9][9][10]`: 3D boolean array storing active pencil notes (1–9) per cell.
* `history[81] & historyIndex`: Move history stack (row, col, pr_value) supporting undo operations.
* `completed`: Tracks whether the puzzle has been fully and correctly solved.
* `moveCount`: Counts the total valid moves made during the game.
* `startTime`: Stores the starting timestamp to calculate total time taken when the puzzle is solved.
* `difficulty`: Tracks difficulty level (`1` = Easy, `2` = Medium, `3` = Hard) for puzzle generation and high scores.
 
### 2. Functions 
* `readInt()` — Safely reads number inputs from the menu/player without crashing on invalid text.
* `newGame()` — Loads `puzzle.txt`, verifies it has 9 valid rows of 9 characters with no broken rules, and initializes `board` and `initial`.
* `printBoard()` — Displays the 9×9 grid with row/column numbers, 3×3 box dividers, `.` for empty spaces, and a visual difference between clues and player numbers.
* `isValidMove()` — Checks that a move is within range (`1–9`) and does not repeat a number in the same row, column, or 3×3 box.
* `placeNumber()` — Checks that the cell is not a fixed clue, validates the move, places the number on `board`, and updates `moveCount`.
* `eraseNumber()` — Clears a player-entered number back to `.` (when entering `0`) while protecting original clues.
* `checkCompletion()` — Checks if the board is full and valid, then displays the total moves and elapsed time.
* `playGame()` — Runs the main gameplay loop (move, erase, check, quit) until the player wins or exits.
  
**Game Management**
* `newGame()` — Loads a puzzle from `puzzle.txt`, validates the 9×9 grid and clue rules, and initializes the game state.
* `generatePuzzle()` — Generates a full solved grid, removes clues according to difficulty (`Easy`, `Medium`, `Hard`), and uses `countSolutions()` to keep a unique solution.
* `saveGame()` / `loadGame()` — Saves and loads game state via binary files.
* `undoMove()` — Reverts the most recent recorded move from history.

**Gameplay & Logic**
* `playGame()` — Runs the interactive command loop (`move`, `erase`, `note`, `check`, `quit`).
* `placeNumber()` / `eraseNumber()` — Validates and applies moves or erasures, clears cell notes on placement, updates `moveCount`, and records move history.
* `isValidMove()` — Checks coordinate bounds (`1–9`) and row, column, and 3×3 box constraints.
* `checkCompletion()` — Verifies whether the board is completely filled with no rule violations, reports elapsed time and move count, and records high scores.
* `showCandidates()` — Lists valid candidate digits (1–9) for a specified empty cell.

**Solver, Hints & High Scores**
* `solveBoard()` — Solves the board via recursive backtracking and tracks the number of recursive calls.
* `countSolutions()` — Counts valid solutions up to a given limit (2 during puzzle generation to verify uniqueness).
* `giveHint()` — Suggests a naked single when available, or falls back to the solver to suggest a valid next move.
* `saveHighscore()` / `displayHighscores()` — Appends solve times by difficulty and displays sorted top scores.
  

### 3. The Main Menu 
1. **New game: Loads a fresh puzzle from puzzle.txt and starts a new session.
2. **PLay a move: Opens the gameplay loop where you can enter moves, erase player entries using 0, or check if the board is solved.
3. **Save Game: Prompts for a filename and saves the current game state.
4. **Load Game: Prompts for a filename and restores a saved game state.
5. **Solve Puzzle: Runs the backtracking solver on a copy of the board and reports recursive calls, solve time, and the solved grid.
6. **Undo Move: Reverts the last move in history.
7. **Display Highscores: Prompts for a difficulty (1–3) and displays top times.
8. **Show Candidates: Prompts for row and column (1–9) and lists valid candidates for that cell.
9. **Hint: Finds a naked single or solver-backed move suggestion.
10. **Generate New Puzzle: Prompts for difficulty (1–3) and generates a unique-solution puzzle.
0. **Exit: Closes the program.

### 4. How to Use / Gameplay Instructions
To play the Sudoku game, follow these steps:
1. Compile and run the program.
2. Ensure a file named `puzzle.txt` exists in the same directory. The file must contain exactly 9 lines of 9 characters (digits 1-9 for clues, `.` for empty cells).
3. Choose *Option 1* to load puzzle.txt or *Option 10* to generate a new puzzle by difficulty.
4. Choose *Option 2* to enter the gameplay loop.
5.  Use the gameplay commands:
   * `move r c v`: Place value v (1–9) at row r (1–9) and column c (1–9), e.g., move 2 3 5.
   * `erase r c`: Clear a player-entered cell at row r and column c, e.g., erase 2 3.
   * `note r c v`: Toggle a pencil note for digit v (1–9) in an empty cell.
   * `check`: Check whether the board is complete and valid.
   * `quit`: Return to the main menu.
6. Use the main menu options (3–10) for saving/loading, solving, undoing moves, viewing high scores, checking candidates, getting hints, or generating puzzles, and select *Option 0* to exit.
