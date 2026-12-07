#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <ctime>
#include <cctype>
using namespace std;

const int Size = 9;
struct move{
    int row;
    int col;
    char pr_value;
}
struct Sudoku {
    char board[Size][Size];
    char initial[Size][Size];
    bool completed;
    int moveCount;
    time_t startTime;

    move history[81];
    int historyIndex;
};
bool readInt(int* value);
void newGame(Sudoku* s, const char* filename);
void printBoard(const Sudoku* s);
bool placeNumber(Sudoku* s, int row, int col, int value);
bool isValidMove(const Sudoku* s, int row, int col, char value, string& errorMsg);
void eraseNumber(Sudoku* s, int row, int col);
bool checkCompletion(Sudoku* s);
void playGame(Sudoku* s);

bool saveGame(const Sudoku* s, const char* filename);
bool loadGame(Sudoku* s, const char* filename);
void undoMove(Sudoku* s);
void saveHighscore(int timetaken);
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
        cout << "5. Board status(Phase 2)\n";
        cout << "6. Undo Move(Phase 2)\n";
        cout << "7. Display Highscores (Phase 2)\n";
        cout << "8. Show Candidates (Phase 2)\n";
        cout << "9. Hint (Phase 2)\n";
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
           if (saveGame(&game, "savegame.dat")) {
                cout << "Game saved successfully!\n";
            } else {
                cout << "Failed to save game.\n";
            }
        }
        else if (choice == 4) // Load game
        {
            if (loadGame(&game, "savegame.dat")) {
                cout << "Game loaded successfully!\n";
                printBoard(&game);
            } else {
                cout << "Failed to load game. Make sure a saved game exists.\n";
            }
        }
        else if (choice == 5) // Board status 
        {
            cout << "Not implemented in Phase 1" << endl;
        }
        else if (choice == 6) // Undo Move
        {
           undoMove(&game);
           printBoard(&game);
        }
        else if (choice == 7) // Display Highscores
        {
            showHighscores();
        }
        else if (choice == 8) // Show Candidates
        {
            cout << "Not implemented in Phase 1" << endl;
        }
        else if (choice == 9) // Hint
        {
            cout << "Not implemented in Phase 1" << endl;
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
void printBoard(const Sudoku* s) {
    cout << "\n    1 2 3   4 5 6   7 8 9\n";
    cout << "  +-------+-------+-------+\n";
    for (int i = 0; i < Size; i++) {
        cout << (i + 1) << " | ";
        for (int j = 0; j < Size; j++) {
            char displayChar = s->board[i][j];
            if (s->initial[i][j] == '.' && displayChar != '.') {
                displayChar = 'a' + (displayChar - '1');
            }
            cout << displayChar << " ";
            if ((j + 1) % 3 == 0 && j != 8) {
                cout << "|";
            }
        }
        cout << "|\n";
        if ((i + 1) % 3 == 0) {
            cout << "  +-------+-------+-------+\n";
        }
    }
    cout << "a = 1   b = 2   c = 3   d = 4   e = 5   f = 6   g = 7   h = 8   i = 9 \n";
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
        cout << "Invalid move: "<<errorMsg << endl;
        return false;
    }
    else {
        s->history[s->historyIndex].row = row;
        s->history[s->historyIndex].col = col;
        s->history[s->historyIndex].pr_value = s->board[row][col];   // Phase 2 
        s->historyIndex++;
    }
    s->board[row][col] = charValue;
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
    else {    //p2
        s->history[s->historyIndex].row = row;
        s->history[s->historyIndex].col = col;
        s->history[s->historyIndex].pr_value = s->board[row][col];   // Phase 2 
        s->historyIndex++;
    }
    s->board[row][col] = '.';
    cout << "cell erased" << endl;
}
bool checkCompletion(Sudoku*s){
    for(int i=0; i<Size; i++){
        for(int j=0; j<Size; j++){
            if(s->board[i][j] == '.') return false;
        }
    }
    string errorMsg;
    for(int i=0; i<Size; i++){
        for(int j=0; j<Size; j++){
            char v = s->board[i][j];
            s->board[i][j]='.';
            if(!isValidMove(s,i,j,v, errorMsg)){
                s->board[i][j]=v;
                return false;
            }
            s->board[i][j]=v;
        }
    }
    s->completed = true;
    double seconds = difftime(time(0), s->startTime);
    cout<<"\n==========================================================================="<<"\n";
    cout<<"Congratulations! You completed the puzzle in "<<(int)seconds<<" seconds with "<<s->moveCount<<" moves."<<"\n";
    cout<<"\n==========================================================================="<<"\n";
    saveHighscore((int)seconds); //p2
    return true;
}
void playGame(Sudoku* s) {
    string command;
    printBoard(s);
    cout << "\nCommands:\n";
    cout << "  move r c v  (e.g., move 2 3 5)\n";
    cout << "  erase r c   (e.g., erase 2 3)\n";
    cout << "  check       (checks if solved)\n";
    cout << "  quit        (returns to main menu)\n";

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
                cin.ignore(10000, '\n');y
            }
        } 
        else {
            cout << "Unknown command.\n";
            cin.ignore(10000, '\n');
        }
    }
}

