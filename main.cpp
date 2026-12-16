#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <ctime>
#include <cctype>
#include <cstdlib>
using namespace std;

const int Size = 9;
struct Move {
    int row;
    int col;
    char pr_value;
};
struct Sudoku {
    char board[Size][Size];
    char initial[Size][Size];
    bool completed;
    int moveCount;
    time_t startTime;
    Move history[81];
    int historyIndex;
    bool notes[Size][Size][10];
    int difficulty;
};
bool readInt(int* value);
void newGame(Sudoku* s, const char* filename);
void printBoard(Sudoku* s);
bool placeNumber(Sudoku* s, int row, int col, int value);
bool isValidMove(const Sudoku* s, int row, int col, char value, string& errorMsg);
void eraseNumber(Sudoku* s, int row, int col);
bool checkCompletion(Sudoku* s);
void playGame(Sudoku* s);

bool solveBoard(Sudoku* s, int& recursiveCalls);
void showCandidates(const Sudoku* s, int row, int col);
void giveHint(Sudoku* s);
int countSolutions(Sudoku* s, int limit);
void generatePuzzle(Sudoku* s, int difficulty);

bool saveGame(const Sudoku* s, const char* filename);
bool loadGame(Sudoku* s, const char* filename);
void undoMove(Sudoku* s);
void saveHighscore(int timetaken, int difficulty = 1);
void displayHighscores();
int main() {
    Sudoku game = {};
    int choice = -1;
    newGame(&game, "puzzle.txt");
    while (choice != 0) {
        cout << "\n ======SUDOKU======\n";
        cout << "1. New game\n";
        cout << "2. Play a Move\n";
        cout << "3. Save game (Phase 2)\n";
        cout << "4. Load game (Phase 2)\n";
        cout << "5. Solve Puzzle(Phase 2)\n";
        cout << "6. Undo Move(Phase 2)\n";
        cout << "7. Display Highscores (Phase 2)\n";
        cout << "8. Show Candidates (Phase 2)\n";
        cout << "9. Hint (Phase 2)\n";
        cout << "10. Generate New Puzzle (Phase 2)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!readInt(&choice)) {
            cout << "Enter a valid number\n";
            choice = -1;
            continue;
        }
        if (choice == 1) {
            newGame(&game, "puzzle.txt");
            if (game.startTime != 0) {
                cout << "Puzzle loaded successfully!\n";
                printBoard(&game);
            }
            else {
                cout << "Failed to load puzzle. Check file name and format.\n";
            }
        }
        else if (choice == 2) {
            if (game.startTime == 0) {
                cout << "Please load a puzzle first (Option 1).\n";
            }
            else {
                playGame(&game);
            }
        }
        else if (choice == 3) // Save game
        {
            string filename;
            cout << "Enter save filename (e.g., mygame.dat): ";
            cin >> filename;
            if (saveGame(&game, filename.c_str())) {
                cout << "Game saved successfully to " << filename << "!\n";
            }
            else {
                cout << "Failed to save game.\n";
            }
        }
        else if (choice == 4) // Load game
        {
            string filename;
            cout << "Enter load filename (e.g., mygame.dat): ";
            cin >> filename;
            if (loadGame(&game, filename.c_str())) {
                cout << "Game loaded successfully!\n";
                printBoard(&game);
            }
            else {
                cout << "Failed to load game. Make sure a saved game exists.\n";
            }
        }
        else if (choice == 5) // Solve puzzle 
        {
            if (game.startTime == 0) {
                cout << "Please load or generate a puzzle first.\n";
            }
            else {
                int recursiveCalls = 0;
                time_t startSolve = time(0);
                Sudoku solvedGame = game;

                if (solveBoard(&solvedGame, recursiveCalls)) {
                    time_t endSolve = time(0);
                    double secondsTaken = difftime(endSolve, startSolve);
                    cout << "\n--- SOLVER RESULTS ---\n";
                    cout << "Recursive calls made: " << recursiveCalls << "\n";
                    cout << "Time taken to solve: " << (int)secondsTaken << " seconds\n";
                    printBoard(&solvedGame);
                }
                else {
                    cout << "No solution exists for this board.\n";
                }
            }
        }
        else if (choice == 6) // Undo Move
        {
            undoMove(&game);
            printBoard(&game);
        }
        else if (choice == 7) // Display Highscores
        {
            displayHighscores();
        }
        else if (choice == 8) // Show Candidates
        {
            int r, c;
            cout << "Enter row and column (1-9): ";
            readInt(&r);
            readInt(&c);
            showCandidates(&game, r - 1, c - 1);
        }
        else if (choice == 9) // Hint
        {
            giveHint(&game);
            printBoard(&game);
        }
        else if (choice == 10) { // Generate Puzzle
            int difficulty;
            cout << "Select difficulty:\n1. Easy\n2. Medium\n3. Hard\nEnter choice: ";
            if (!readInt(&difficulty) || difficulty < 1 || difficulty > 3) {
                cout << "Invalid difficulty.\n";
                continue;
            }
            generatePuzzle(&game, difficulty);
            printBoard(&game);
        }
        else if (choice == 0) {
            cout << "Exiting the game. Goodbye!\n";
        }
        else {
            cout << "Invalid choice. Please try again.\n";
        }
    }
    return 0;
}
bool readInt(int* value) {
    if (cin >> *value) {
        cin.ignore(10000, '\n');
        return true;
    }
    cin.clear();
    cin.ignore(10000, '\n');
    return false;
}
void newGame(Sudoku* s, const char* filename) {
    ifstream fin(filename);
    if (!fin) {
        s->startTime = 0;
        return;
    }
    Sudoku temp = {};
    string line;
    for (int i = 0; i < Size; i++) {
        if (!(getline(fin, line)) || line.length() < 9) {
            s->startTime = 0;
            return;
        }
        for (int j = 0; j < Size; j++) {
            char c = line[j];
            if (c != '.' && (c < '1' || c > '9')) {
                s->startTime = 0;
                return;
            }
            temp.board[i][j] = c;
            temp.initial[i][j] = c;
        }
    }
    fin.close();
    string errorMsg;
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            if (temp.initial[i][j] != '.') {
                char v = temp.board[i][j];
                temp.board[i][j] = '.';
                if (!isValidMove(&temp, i, j, v, errorMsg)) {
                    s->startTime = 0;
                    return;
                }
                temp.board[i][j] = v;
            }
        }
    }
    *s = temp;
    s->moveCount = 0;
    s->startTime = time(0);
    s->completed = false;

}
void printBoard(Sudoku* s) {
    cout << "\n    1 2 3   4 5 6   7 8 9\n";
    cout << "  +-------+-------+-------+\n";
    for (int i = 0; i < Size; i++) {
        cout << (i + 1) << " | ";
        for (int j = 0; j < Size; j++) {
            char displayChar = s->board[i][j];
            bool isPlayer = false;
            bool isConflict = false;
            if (displayChar != '.' && s->initial[i][j] == '.') {
                string errorMsg;
                char temp = s->board[i][j];
                s->board[i][j] = '.';
                if (!isValidMove(s, i, j, temp, errorMsg)) {
                    isConflict = true;
                }
                s->board[i][j] = temp;
            }

            // Convert player digits to letters a..i
            if (s->initial[i][j] == '.' && displayChar != '.') {
                displayChar = 'a' + (displayChar - '1');
                isPlayer = true;
            }

            if(displayChar == '.') {
                bool hasNotes = false;
                for(int n = 1; n <= 9; n++) {
                    if(s->notes[i][j][n]) { hasNotes = true; break; }
                }
                if (hasNotes) {
                    cout<<"\033[90m* \033[0m";  
                } else {
                    cout<<". ";                 
                }
            }
            else if(isConflict) {
                cout << "\033[31m" << displayChar << "\033[0m ";
            }
            else if(isPlayer) {
                cout << "\033[33m" << displayChar << "\033[0m "; 
            }
            else{
                cout << "\033[36m" << displayChar << "\033[0m ";
            }

            if ((j+1)%3==0 && j!=8) {cout<<"| ";}
        }
        cout << "|\n";
        if ((i + 1) % 3 == 0) cout << "  +-------+-------+-------+\n";
    }

    cout<< "\033[36mCyan=Clues \033[33mYellow=You \033[31mRed=Error \033[90mGray=Notes\033[0m\n";
    cout<<"a = 1   b = 2   c = 3   d = 4   e = 5   f = 6   g = 7   h = 8   i = 9 \n";
    bool notesHeader = false;
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            bool has=false;
            for (int n=1; n<=9; n++) {
                if (s->notes[i][j][n]) { has=true;break; }
            }
            if (has) {
                if (!notesHeader) {
                    cout<<"\nNotes:\n";
                    notesHeader=true;
                }
                cout << "  (" << i + 1 << "," << j + 1 << "): ";
                for (int n = 1; n <= 9; n++) {
                    if (s->notes[i][j][n]) cout<<n<<" ";
                }
                cout << "\n";
            }
        }
    }

    cout << "\nCommands:\n";
    cout << "  move r c v  (e.g., move 2 3 5)\n";
    cout << "  erase r c   (e.g., erase 2 3)\n";
    cout << "  note r c v  (e.g., note 2 3 5  - toggles a pencil mark)\n";
    cout << "  check       (checks if solved)\n";
    cout << "  quit        (returns to main menu)\n";
}

bool isValidMove(const Sudoku* s, int row, int col, char value, string& errorMsg) {
    if (row < 0 || row >= Size || col < 0 || col >= Size) {
        errorMsg = "Row or Column out of bounds";
        return false;
    }
    for (int j = 0; j < Size; j++) {
        if (s->board[row][j] == value) {
            errorMsg = "Value already exists in this row.";
            return false;
        }
    }
    for (int i = 0; i < Size; i++) {
        if (s->board[i][col] == value) {
            errorMsg = "Value already exists in this column.";
            return false;
        }
    }
    int startRow = row - (row % 3);
    int startCol = col - (col % 3);
    for (int i = startRow; i < startRow + 3; i++) {
        for (int j = startCol; j < startCol + 3; j++) {
            if (s->board[i][j] == value) {
                errorMsg = "Value already exists in this 3x3 box.";
                return false;
            }
        }
    }
    return true;
}
bool placeNumber(Sudoku* s, int row, int col, int value) {
    if (s->initial[row][col] != '.') {
        cout << "Error: That cell is the starting clue and cannot be changed.\n";
        return false;
    }
    if (s->board[row][col] != '.') {
        cout << "Error: The cell is already filled. Please erase it first.\n";
        return false;
    }
    char charValue = '0' + value;
    string errorMsg;
    if (!isValidMove(s, row, col, charValue, errorMsg)) {
        cout << "Invalid move: " << errorMsg << endl;
        return false;
    }
    else {
        s->history[s->historyIndex].row = row;
        s->history[s->historyIndex].col = col;
        s->history[s->historyIndex].pr_value = s->board[row][col];   // Phase 2 
        s->historyIndex++;
    }
    s->board[row][col] = charValue;
    for (int n = 1; n <= 9; n++) {
        s->notes[row][col][n] = false;
    }
    s->moveCount++;
    return true;
}
void eraseNumber(Sudoku* s, int row, int col) {
    if (s->initial[row][col] != '.') {
        cout << "Error: Cannot erase a starting clue.\n";
        return;
    }
    if (s->board[row][col] == '.') {
        cout << "Error: The cell is already empty.\n";
        return;
    }
    else {
        s->history[s->historyIndex].row = row;
        s->history[s->historyIndex].col = col;
        s->history[s->historyIndex].pr_value = s->board[row][col];   // Phase 2 
        s->historyIndex++;
    }
    s->board[row][col] = '.';
    cout << "cell erased" << endl;
}
bool checkCompletion(Sudoku* s) {
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            if (s->board[i][j] == '.') return false;
        }
    }
    string errorMsg;
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            char v = s->board[i][j];
            s->board[i][j] = '.';
            if (!isValidMove(s, i, j, v, errorMsg)) {
                s->board[i][j] = v;
                return false;
            }
            s->board[i][j] = v;
        }
    }
    s->completed = true;
    double seconds = difftime(time(0), s->startTime);
    cout << "\n===========================================================================" << "\n";
    cout << "Congratulations! You completed the puzzle in " << (int)seconds << " seconds with " << s->moveCount << " moves." << "\n";
    cout << "\n===========================================================================" << "\n";
    saveHighscore((int)seconds); //p2
    return true;
}
void playGame(Sudoku* s) {
    string command;
    printBoard(s);

    while (true) {
        cout << "\n> ";
        cin >> command;

        if (command == "quit") {
            cin.ignore(10000, '\n');
            break;
        }
        else if (command == "check") {
            if (checkCompletion(s)) {
                break;
            }
            else {
                cout << "Board is not yet complete or has errors.\n";
            }
        }
        else if (command == "move") {
            int r, c, v;
            if (cin >> r >> c >> v) {
                if (r >= 1 && r <= 9 && c >= 1 && c <= 9 && v >= 1 && v <= 9) {
                    if (placeNumber(s, r - 1, c - 1, v)) {
                        printBoard(s);
                    }
                }
                else {
                    cout << "Invalid input. Rows, columns, and values must be 1-9.\n";
                }
            }
            else {
                cout << "Invalid format. Usage: move r c v\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
        else if (command == "erase") {
            int r, c;
            if (cin >> r >> c) {
                if (r >= 1 && r <= 9 && c >= 1 && c <= 9) {
                    eraseNumber(s, r - 1, c - 1);
                    printBoard(s);
                }
                else {
                    cout << "Invalid coordinates. Rows and columns must be 1-9.\n";
                }
            }
            else {
                cout << "Invalid format. Usage: erase r c\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
        else if (command == "note") {
            int r, c, v;
            if (cin >> r >> c >> v) {
                if (r >= 1 && r <= 9 && c >= 1 && c <= 9 && v >= 1 && v <= 9) {
                    if (s->initial[r - 1][c - 1] != '.') {
                        cout << "Cannot add notes to a clue.\n";
                    }
                    else if (s->board[r - 1][c - 1] != '.') {
                        cout << "Cell is filled. Erase it first.\n";
                    }
                    else {
                        s->notes[r - 1][c - 1][v] = !s->notes[r - 1][c - 1][v];
                        printBoard(s);
                    }
                }
                else {
                    cout << "Inputs must be 1-9.\n";
                }
            }
            else {
                cout << "Invalid format. Usage: note r c v\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
        else {
            cout << "Unknown command.\n";
            cin.ignore(10000, '\n');
        }
    }
}

bool solveBoard(Sudoku* s, int& recursiveCalls) {
    recursiveCalls++;
    for (int row = 0; row < Size; row++) {
        for (int col = 0; col < Size; col++) {
            if (s->board[row][col] == '.') {
                for (int num = 1; num <= 9; num++) {
                    char charValue = '0' + num;
                    string errorMsg;
                    if (isValidMove(s, row, col, charValue, errorMsg)) {
                        s->board[row][col] = charValue;
                        if (solveBoard(s, recursiveCalls)) {
                            return true;
                        }
                        s->board[row][col] = '.';
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void showCandidates(const Sudoku* s, int row, int col) {
    if (row < 0 || row >= Size || col < 0 || col >= Size) {
        cout << "Invalid coordinates.\n";
        return;
    }
    if (s->board[row][col] != '.') {
        cout << "Cell is already filled.\n";
        return;
    }
    cout << "Candidates for (" << row + 1 << "," << col + 1 << "): ";
    string errorMsg;
    bool hasCandidates = false;
    for (int num = 1; num <= 9; num++) {
        if (isValidMove(s, row, col, '0' + num, errorMsg)) {
            cout << num << " ";
            hasCandidates = true;
        }
    }
    if (!hasCandidates) cout << "None (conflict exists)";
    cout << endl;
}

void giveHint(Sudoku* s) {
    string errorMsg;
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            if (s->board[i][j] == '.') {
                int count = 0;
                char candidate = '.';
                for (int num = 1; num <= 9; num++) {
                    if (isValidMove(s, i, j, '0' + num, errorMsg)) {
                        count++;
                        candidate = '0' + num;
                    }
                }
                if (count == 1) {
                    cout << "Hint (Naked Single): Place " << candidate << " at (" << i + 1 << "," << j + 1 << ")\n";
                    s->board[i][j] = candidate;
                    return;
                }
            }
        }
    }
    Sudoku copy = *s;
    int calls = 0;
    if (solveBoard(&copy, calls)) {
        for (int i = 0; i < Size; i++) {
            for (int j = 0; j < Size; j++) {
                if (s->board[i][j] == '.') {
                    cout << "Hint (Solver): Place " << copy.board[i][j] << " at (" << i + 1 << "," << j + 1 << ")\n";
                    return;
                }
            }
        }
    }
    else {
        cout << "No solution exists for this board.\n";
    }
}

int countSolutions(Sudoku* s, int limit) {
    for (int row = 0; row < Size; row++) {
        for (int col = 0; col < Size; col++) {
            if (s->board[row][col] == '.') {
                int count = 0;
                for (int num = 1; num <= 9; num++) {
                    char charValue = '0' + num;
                    string errorMsg;
                    if (isValidMove(s, row, col, charValue, errorMsg)) {
                        s->board[row][col] = charValue;
                        count += countSolutions(s, limit - count);
                        s->board[row][col] = '.';
                        if (count >= limit) {
                            return count;
                        }
                    }
                }
                return count;
            }
        }
    }
    return 1;
}

void generatePuzzle(Sudoku* s, int difficulty) {
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) s->board[i][j] = '.';
    }
    int calls = 0;
    solveBoard(s, calls);
    int targetClues = 40; // Easy
    if (difficulty == 2) targetClues = 32; // Medium
    else if (difficulty == 3) targetClues = 25; // Hard

    int clues = 81;
    while (clues > targetClues) {
        int r = rand() % 9;
        int c = rand() % 9;
        if (s->board[r][c] != '.') {
            char backup = s->board[r][c];
            s->board[r][c] = '.';

            Sudoku copy = *s;
            if (countSolutions(&copy, 2) != 1) {
                s->board[r][c] = backup;
            }
            else {
                clues--;
            }
        }
    }
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            s->initial[i][j] = s->board[i][j];
        }
    }
    s->startTime = time(0);
    s->moveCount = 0;
    s->historyIndex = 0;
    s->completed = false;
    cout << "Generated a new puzzle with " << clues << " clues." << endl;
}
void saveHighscore(int timetaken, int difficulty) {
    string filename = "highscores_" + to_string(difficulty) + ".txt";
    ofstream fout(filename, ios::app);
    if (fout) {
        fout << timetaken << "\n";
        fout.close();
    }
}
void displayHighscores() {
    int diff;
    cout << "Select difficulty to view highscores:\n1. Easy\n2. Medium\n3. Hard\nEnter choice: ";
    cin >> diff;
    if (!readInt(&diff) || diff < 1 || diff > 3) {
        cout << "Invalid difficulty.\n";
        return;
    }
    string filename = "highscores_" + to_string(diff) + ".txt";
    ifstream fin(filename);
    if (!fin) {
        cout << "No high scores yet for this difficulty.\n";
        return;
    }
    int scores[100], count = 0;
    while (fin >> scores[count] && count < 100) {
        count++;
    }
    fin.close();
    if (count == 0) {
        cout << "No high scores yet for this difficulty.\n";
        return;
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (scores[j] > scores[j + 1]) {
                int temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }
    cout << "\n--- Top High Scores ---\n( difficulty: " << diff << " )\n";
    for (int i = 0; i < count && i < 10; i++) {
        cout << (i + 1) << ". " << scores[i] << " seconds\n";
    }
}
bool solveBoard(Sudoku* s, int& recursiveCalls) {
    recursiveCalls++;
    for (int row = 0; row < Size; row++) {
        for (int col = 0; col < Size; col++) {
            if (s->board[row][col] == '.') {
                for (int i = 0; i <= 9; i++) {
                    char charValue = '0' + i;
                    string errorMsg;
                    if (isValidMove(s, row, col, charValue, errorMsg)) {
                        s->board[row][col] = charValue;
                        if (solveBoard(s, recursiveCalls)) {
                            return true;
                        }
                        s->board[row][col] = '.';
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void showCandidates(const Sudoku* s, int row, int col) {
    if (row < 0 || row >= Size || col < 0 || col >= Size) {
        cout << "Invalid coordinates" << endl;
        return;
    }
    if (s->board[row][col] != '.') {
        cout << "Cell is already filled.\n";
        return;
    }
    cout << "Candidates for (" << row + 1 << "," << col + 1 << "): ";
    string errorMsg;
    bool hasCandidates = false;
    for (int i = 0; i < 9; i++) {
        if (isValidMove(s, row, col, '0' + i + 1, errorMsg)) {
            cout << i + 1 << " ";
            hasCandidates = true;
        }
    }
    if (!hasCandidates) cout << "None (conflict exists)";
    cout << endl;
}
void giveHint(Sudoku* s) {
    string errorMsg;
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            if (s->board[i][j] == '.') {
                int count = 0;
                char candidate = '.';
                for (int num = 1; num <= 9; num++) {
                    if (isValidMove(s, i, j, '0' + num, errorMsg)) {
                        count++;
                        candidate = '0' + num;
                    }
                }
                if (count == 1) {
                    cout << "Hint (Naked Single): Place " << candidate << " at (" << i + 1 << "," << j + 1 << ")\n";
                    s->board[i][j] = candidate;
                    return;
                }
            }
        }
    }
    Sudoku copy = *s;
    int calls = 0;
    if (solveBoard(&copy, calls)) {
        for (int i = 0; i < Size; i++) {
            for (int j = 0; j < Size; j++) {
                if (s->board[i][j] == '.') {
                    cout << "Hint (Solver): Place " << copy.board[i][j] << " at (" << i + 1 << "," << j + 1 << ")\n";
                    return;
                }
            }
        }
    }
    else {
        cout << "No solution exists for this board.\n";
    }
}

int countSolutions(Sudoku* s, int limit) {
    for (int row = 0; row < Size; row++) {
        for (int col = 0; col < Size; col++) {
            if (s->board[row][col] == '.') {
                int count = 0;
                for (int num = 1; num <= 9; num++) {
                    char charValue = '0' + num;
                    string errorMsg;
                    if (isValidMove(s, row, col, charValue, errorMsg)) {
                        s->board[row][col] = charValue;
                        count += countSolutions(s, limit - count);
                        s->board[row][col] = '.';
                        if (count >= limit) {
                            return count;
                        }
                    }
                }
                return count;
            }
        }
    }
    return 1;
}
void generatePuzzle(Sudoku* s, int difficulty) {
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) s->board[i][j] = '.';
    }
    int calls = 0;
    solveBoard(s, calls);
    int targetClues = 40;
    if (difficulty == 2) targetClues = 32;
    else if (difficulty == 3) targetClues = 25;

    int clues = 81;
    while (clues > targetClues) {
        int r = rand() % 9;
        int c = rand() % 9;
        if (s->board[r][c] != '.') {
            char backup = s->board[r][c];
            s->board[r][c] = '.';

            Sudoku copy = *s;
            if (countSolutions(&copy, 2) != 1) {
                s->board[r][c] = backup;
            }
            else {
                clues--;
            }
        }
    }
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            s->initial[i][j] = s->board[i][j];
        }
    }
    s->difficulty = difficulty;
    s->startTime = time(0);
    s->moveCount = 0;
    s->historyIndex = 0;
    s->completed = false;
    cout << "Generated a new puzzle with " << clues << " clues." << endl;
}
