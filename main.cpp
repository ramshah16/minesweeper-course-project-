#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

bool readInt(int* value);
char** createGrid(int rows, int cols);
void drawScreen(char** grid, int rows, int cols, int totalHoles, int flags, int moves);
void deleteGrid(char** grid, int rows);
void placeHolesRandomly(char** solution, int rows, int cols, int totalHoles);
void calculateClues(char** solution, int rows, int cols);
bool loadTestBoard(const char* filename, char*** solution, int* rows, int* cols, int* totalHoles);
void safeFirstMove(char** solution, int rows, int cols, int hitR, int hitC);
void revealCells(char** playerBoard, char** solutionBoard, int rows, int cols, int r, int c);
void revealAllHoles(char** playerBoard, char** solutionBoard, int rows, int cols);
bool checkWin(char** playerBoard, char** solutionBoard, int rows, int cols);
void giveHint(char** playerBoard, int rows, int cols);

int main() {
    srand(static_cast<unsigned int>(time(0))); // Random number generator

    int mode = 0;
    bool invalid = true;

    // Select Game Mode (Normal vs Test Mode)
    while (invalid) {
        cout << "Select Mode (1 = Normal Mode, 2 = Test Mode): " << endl;
        if (readInt(&mode)) {
            if (mode == 1 || mode == 2) invalid = false;
            else {
                cout << "Invalid choice :( " << endl;
                cout << "Enter 1 or 2 :)" << endl;
            }
        }
        else cout << "Please enter a number! :)" << endl;
    }

    int rows = 0, cols = 0, holes = 0;
    char** solutionBoard = nullptr;

    if (mode == 1) {
        // normal mode
        invalid = true;
        while (invalid) {
            cout << "Enter number of rows (2 TO 30): " << endl;
            if (readInt(&rows)) {
                if (rows >= 2 && rows <= 30) invalid = false;
                else {
                    cout << "Invalid rows :( " << endl;
                    cout << "Try Again :) " << endl;
                }
            }
            else cout << "Please enter a number :)" << endl;
        }

        invalid = true;
        while (invalid) {
            cout << "Enter number of columns (2 TO 30): " << endl;
            if (readInt(&cols)) {
                if (cols >= 2 && cols <= 30) invalid = false;
                else {
                    cout << "Invalid columns :( " << endl;
                    cout << "Try Again :) " << endl;
                }
            }
            else cout << "Please enter a number :)" << endl;
        }

        int totalSquares = rows * cols;
        invalid = true;
        while (invalid) {
            cout << "Enter the number of holes you want in the grid (1 TO " << totalSquares - 1 << "): " << endl;
            if (readInt(&holes)) {
                if (holes >= 1 && holes <= totalSquares - 1) invalid = false;
                else {
                    cout << "Invalid number of holes :( " << endl;
                    cout << "Try Again :) " << endl;
                }
            }
            else cout << "Please enter a number :)" << endl;
        }

        solutionBoard = createGrid(rows, cols);
        placeHolesRandomly(solutionBoard, rows, cols, holes);
        calculateClues(solutionBoard, rows, cols);
    }
    else {
        // test mode
        if (!loadTestBoard("test_board.txt", &solutionBoard, &rows, &cols, &holes)) {
            cout << "Error: Could not open or read test_board.txt  :(" << endl;
            return 1;
        }
        calculateClues(solutionBoard, rows, cols);
        cout << "Loaded test_board.txt successfully!! (" << rows << "x" << cols << " with " << holes << " holes)" << endl;
    }

    // Create the visible player board filled with .
    char** playerBoard = createGrid(rows, cols);

    int flags = 0;
    int moves = 0;
    bool firstMoveDone = false;
    bool gameOver = false;

    // Start timer when gameplay begins
    time_t startTime = time(0);

    // Command Loop
    while (!gameOver) {
        drawScreen(playerBoard, rows, cols, holes, flags, moves);

        cout << "Commands: r (reveal), f (flag), h (hint), q (quit)" << endl;
        cout << "Enter command: ";

        char cmd;
        if (!(cin >> cmd)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input :( " << endl;
            cout << "Try Again :) " << endl;
            continue;
        }

        cmd = static_cast<char>(tolower(cmd));

        if (cmd == 'h') {
            giveHint(playerBoard, rows, cols);
        }
        else if (cmd == 'q') {
            int elapsedSeconds = static_cast<int>(difftime(time(0), startTime));
            cout << "Thanks for playing! Total hops: " << moves
                << " | Time taken: " << elapsedSeconds << " seconds. Goodbye :)" << endl;
            break;
        }
        else if (cmd == 'r' || cmd == 'f') {
            int rInput, cInput;
            cout << "Enter row and column number: " << endl;
            if (!readInt(&rInput) || !readInt(&cInput)) {
                cout << "Invalid coordinates :( " << endl;
                cout << "Try Again :) " << endl;
                continue;
            }

            // Convert 1-based user coordinates to 0-based array indices
            int r = rInput - 1;
            int c = cInput - 1;

            // Validate coordinates are inside the grid
            if (r < 0 || r >= rows || c < 0 || c >= cols) {
                cout << "Out of bounds :( " << endl;
                cout << "Row must be 1 to " << rows << " and Col must be 1 to " << cols << " :)" << endl;
                continue;
            }

            if (cmd == 'f') {
                if (playerBoard[r][c] == '.') {
                    playerBoard[r][c] = '!';
                    flags++;
                    moves++;
                }
                else if (playerBoard[r][c] == '!') {
                    playerBoard[r][c] = '.';
                    flags--;
                    moves++;
                }
                else {
                    cout << "Cannot place a warning sign on an already uncovered square! :(" << endl;
                    cout << "Try Again :) " << endl;
                }
            }
            else if (cmd == 'r') {
                // Block uncovering a square with a flag
                if (playerBoard[r][c] == '!') {
                    cout << "That square has a '!' warning sign! Remove it first before uncovering :)" << endl;
                    continue;
                }
                if (playerBoard[r][c] != '.') {
                    cout << "That square is already uncovered! :)" << endl;
                    continue;
                }

                // Safe First Move rule: if very first 'r' hits 'H', relocate it
                if (!firstMoveDone) {
                    firstMoveDone = true;
                    if (solutionBoard[r][c] == 'H') {
                        safeFirstMove(solutionBoard, rows, cols, r, c);
                    }
                }

                moves++;

                // Loss condition
                if (solutionBoard[r][c] == 'H') {
                    revealAllHoles(playerBoard, solutionBoard, rows, cols);
                    int elapsedSeconds = static_cast<int>(difftime(time(0), startTime));

                    drawScreen(playerBoard, rows, cols, holes, flags, moves);
                    cout << "BOOM! You hit a hole :( at (" << rInput << ", " << cInput << ")! Game Over!" << endl;
                    cout << "Total Hops (Moves): " << moves << " | Time Taken: " << elapsedSeconds << " seconds" << endl;
                    gameOver = true;
                }
                else {
                    revealCells(playerBoard, solutionBoard, rows, cols, r, c);

                    // Win condition
                    if (checkWin(playerBoard, solutionBoard, rows, cols)) {
                        revealAllHoles(playerBoard, solutionBoard, rows, cols);
                        int elapsedSeconds = static_cast<int>(difftime(time(0), startTime));

                        drawScreen(playerBoard, rows, cols, holes, flags, moves);
                        cout << "CONGRATULATIONS! Your bunny found all the safe carrots! YOU WIN! :)" << endl;
                        cout << "Total Hops (Moves): " << moves << " | Time Taken: " << elapsedSeconds << " seconds" << endl;
                        gameOver = true;
                    }
                }
            }
        }
        else {
            cin.ignore(10000, '\n'); // remove bad input from buffer
            cout << "Invalid command :( " << endl;
            cout << "Use 'r row col', 'f row col', 'h', or 'q' :)" << endl;
        }
    }

    // Free dynamic memory
    deleteGrid(playerBoard, rows);
    deleteGrid(solutionBoard, rows);

    return 0;
}

bool readInt(int* value) {
    if (cin >> *value) return true;
    cin.clear();
    cin.ignore(10000, '\n');
    return false;
}

char** createGrid(int rows, int cols) {
    char** grid = new char* [rows];
    for (int i = 0; i < rows; i++) {
        grid[i] = new char[cols];
        for (int j = 0; j < cols; j++) {
            grid[i][j] = '.';
        }
    }
    return grid;
}

// Randomly hide holes without duplicates
void placeHolesRandomly(char** solution, int rows, int cols, int totalHoles) {
    int placed = 0;
    while (placed < totalHoles) {
        int r = rand() % rows;
        int c = rand() % cols;
        if (solution[r][c] != 'H') {
            solution[r][c] = 'H';
            placed++;
        }
    }
}

// Calculate clue numbers by checking all 8 neighbors
void calculateClues(char** solution, int rows, int cols) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (solution[r][c] == 'H') continue; // Skip holes

            int holeCount = 0;
            // Check all 8 neighbors (-1 to +1 in row and col)
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue; // Skip self

                    int nr = r + dr;
                    int nc = c + dc;

                    // Check board boundaries
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        if (solution[nr][nc] == 'H') {
                            holeCount++;
                        }
                    }
                }
            }
            solution[r][c] = static_cast<char>('0' + holeCount); // because our board is char type
        }
    }
}

// Safe First Move - move hole to first empty square from (0, 0) and recalculate clues
void safeFirstMove(char** solution, int rows, int cols, int hitR, int hitC) {
    bool moved = false;
    for (int i = 0; i < rows && !moved; i++) {
        for (int j = 0; j < cols && !moved; j++) {
            if (solution[i][j] != 'H' && !(i == hitR && j == hitC)) {
                solution[i][j] = 'H';
                moved = true;
            }
        }
    }

    solution[hitR][hitC] = '.';
    calculateClues(solution, rows, cols);
}

// Load hole positions from file
bool loadTestBoard(const char* filename, char*** solution, int* rows, int* cols, int* totalHoles) {
    ifstream reader(filename);
    if (!reader.is_open()) return false;

    // if empty file
    if (!(reader >> *rows >> *cols >> *totalHoles)) {
        reader.close();
        return false;
    }

    *solution = createGrid(*rows, *cols);

    int r, c;
    int loadedHoles = 0;
    for (int i = 0; i < *totalHoles; i++) {
        if (reader >> r >> c) {
            // Convert 1 based file to 0 based array
            int zeroR = r - 1;
            int zeroC = c - 1;
            if (zeroR >= 0 && zeroR < *rows && zeroC >= 0 && zeroC < *cols) {
                if ((*solution)[zeroR][zeroC] != 'H') {
                    (*solution)[zeroR][zeroC] = 'H';
                    loadedHoles++;
                }
            }
        }
    }

    *totalHoles = loadedHoles;
    reader.close();
    return true;
}

void drawScreen(char** grid, int rows, int cols, int totalHoles, int flags, int moves) {
    cout << endl;
    cout << "========================================" << endl;
    cout << "           (\\___/)                        " << endl;
    cout << "           (='.'=)   BUNNY GARDEN       " << endl;
    cout << "           (\")_(\")                      " << endl;
    cout << "========================================" << endl;
    cout << "Holes Left: " << (totalHoles - flags) << "   |   Moves: " << moves << endl << endl;

    // Column headers
    cout << "    ";
    for (int j = 0; j < cols; j++) {
        cout << setw(2) << j + 1 << " ";
    }
    cout << endl << "   +";
    for (int j = 0; j < cols; j++) {
        cout << "---";
    }
    cout << endl;

    // Rows with row numbers
    for (int i = 0; i < rows; i++) {
        cout << setw(2) << i + 1 << " |";
        for (int j = 0; j < cols; j++) {
            cout << setw(2) << grid[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void deleteGrid(char** grid, int rows) {
    for (int i = 0; i < rows; i++) {
        delete[] grid[i];
    }
    delete[] grid;
}

void revealCells(char** playerBoard, char** solutionBoard, int rows, int cols, int startR, int startC) {
    // if out of bounds or already revealed/flagged
    if (startR < 0 || startR >= rows || startC < 0 || startC >= cols) return;
    if (playerBoard[startR][startC] != '.') return;

    // If the starting square is a clue number 1-8, reveal it and stop
    if (solutionBoard[startR][startC] != '0') {
        playerBoard[startR][startC] = solutionBoard[startR][startC];
        return;
    }

    // Reveal the starting 0 patch as v
    playerBoard[startR][startC] = 'v';

    // scan the board until no new cells are uncovered
    bool changed;
    do {
        changed = false;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                // Only check cells that are still hidden grass "."
                if (playerBoard[r][c] != '.') continue;

                // Check if at least one of its 8 neighbors is already an uncovered v
                bool touchesCarrot = false;
                for (int dr = -1; dr <= 1 && !touchesCarrot; dr++) {
                    for (int dc = -1; dc <= 1 && !touchesCarrot; dc++) {
                        if (dr == 0 && dc == 0) continue;

                        int nr = r + dr;
                        int nc = c + dc;

                        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                            if (playerBoard[nr][nc] == 'v') {
                                touchesCarrot = true;
                            }
                        }
                    }
                }

                // If it touches an uncovered v, reveal it as v or a clue number
                if (touchesCarrot) {
                    if (solutionBoard[r][c] == '0') {
                        playerBoard[r][c] = 'v';
                    }
                    else {
                        playerBoard[r][c] = solutionBoard[r][c];
                    }
                    changed = true;
                }
            }
        }
    } while (changed);
}

// Reveal all hidden holes as 'O' when the player wins or loses
void revealAllHoles(char** playerBoard, char** solutionBoard, int rows, int cols) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (solutionBoard[r][c] == 'H') {
                playerBoard[r][c] = 'O';
            }
        }
    }
}

// Check if every non-hole square has been uncovered
bool checkWin(char** playerBoard, char** solutionBoard, int rows, int cols) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            // If a square is NOT a hole, and is still hidden ('.') or flagged ('!'), player hasn't won yet
            if (solutionBoard[r][c] != 'H' && (playerBoard[r][c] == '.' || playerBoard[r][c] == '!')) {
                return false;
            }
        }
    }
    return true;
}

//  hint system
void giveHint(char** playerBoard, int rows, int cols) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            // Only inspect visible clue numbers ('1' to '8')
            if (playerBoard[r][c] < '1' || playerBoard[r][c] > '8') continue;

            int clueNum = playerBoard[r][c] - '0'; //ascii code
            int flagCount = 0;
            int hiddenCount = 0;
            int targetR = -1;
            int targetC = -1;

            // Count flagged ('!') and unflagged hidden ('.') neighbors
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue; //holes

                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        if (playerBoard[nr][nc] == '!') {
                            flagCount++;
                        }
                        else if (playerBoard[nr][nc] == '.') {
                            hiddenCount++;
                            if (targetR == -1) {
                                targetR = nr;
                                targetC = nc;
                            }
                        }
                    }
                }
            }

            // Rule 1: All holes around this clue are already flagged -> remaining hidden neighbor is SAFE
            if (flagCount == clueNum && hiddenCount > 0) {
                cout << endl << "BUNNY HINT: Square (" << (targetR + 1) << ", " << (targetC + 1) << ") is SAFE to uncover!" << endl;
                cout << "Reason: Clue '" << clueNum << "' at (" << (r + 1) << ", " << (c + 1) << ") already has all " << flagCount << " hole(s) flagged around it." << endl;
                return;
            }

            // Rule 2: Remaining hidden neighbors equal remaining holes needed -> hidden neighbor is a HOLE
            int remainingHoles = clueNum - flagCount;
            if (remainingHoles > 0 && hiddenCount == remainingHoles) {
                cout << endl << "BUNNY HINT: Square (" << (targetR + 1) << ", " << (targetC + 1) << ") is a HOLE (flag it)!" << endl;
                cout << "Reason: Clue '" << clueNum << "' at (" << (r + 1) << ", " << (c + 1) << ") still needs " << remainingHoles << " hole(s) and only has " << hiddenCount << " hidden neighbor(s) left." << endl;
                return;
            }
        }
    }

    cout << endl << "BUNNY HINT: No guaranteed logical move found right now—try uncovering a new spot! :)" << endl;
}
