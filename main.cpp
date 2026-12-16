#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

// Pastel ANSI color constants
const char* C_RESET = "\033[0m";
const char* C_PINK = "\033[38;5;218m"; // Pastel pink
const char* C_MINT = "\033[38;5;120m"; // Mint green
const char* C_SKY = "\033[38;5;153m"; // Pastel sky blue
const char* C_LAV = "\033[38;5;183m"; // Pastel lavender
const char* C_PEACH = "\033[38;5;216m"; // Pastel peach
const char* C_YELLOW = "\033[38;5;229m"; // Buttercream yellow
const char* C_AQUA = "\033[38;5;159m"; // Pastel aqua

bool readInt(int* value);
char** createGrid(int rows, int cols);
void printBanner();
void storyTime();
void drawScreen(char** grid, int rows, int cols, int totalHoles, int flags, int moves);
void printPastelCell(char cell);
void deleteGrid(char** grid, int rows);
void placeHolesRandomly(char** solution, int rows, int cols, int totalHoles);
void calculateClues(char** solution, int rows, int cols);
bool loadTestBoard(const char* filename, char*** solution, int* rows, int* cols, int* totalHoles);
void safeFirstMove(char** solution, int rows, int cols, int hitR, int hitC);
void revealCells(char** playerBoard, char** solutionBoard, int rows, int cols, int r, int c);
void revealAllHoles(char** playerBoard, char** solutionBoard, int rows, int cols);
bool checkWin(char** playerBoard, char** solutionBoard, int rows, int cols);
void giveHint(char** playerBoard, int rows, int cols);
void loadStats(int played[4], int won[4], int bestTime[4]);
void saveStats(const int played[4], const int won[4], const int bestTime[4]);
void viewStats();
void recordGameResult(int diffIndex, bool didWin, int elapsedSeconds);

int main() {
    srand(static_cast<unsigned int>(time(0))); // Random number generator

    bool exitProgram = false;

    // Main Starting Menu Loop
    while (!exitProgram) {
        printBanner();
        storyTime();

        cout << C_MINT << "1. Play Game" << C_RESET << endl;
        cout << C_SKY << "2. View Statistics" << C_RESET << endl;
        cout << C_PEACH << "3. Exit" << C_RESET << endl;

        int menuChoice = 0;
        bool invalid = true;
        while (invalid) {
            cout << C_YELLOW << "Enter your choice (1 - 3): " << C_RESET << endl;
            if (readInt(&menuChoice)) {
                if (menuChoice >= 1 && menuChoice <= 3) invalid = false;
                else {
                    cout << C_PEACH << "Invalid choice :( " << endl;
                    cout << "Enter 1, 2, or 3 :)" << C_RESET << endl;
                }
            }
            else cout << C_PEACH << "Please enter a number! :)" << C_RESET << endl;
        }

        if (menuChoice == 3) {
            cout << C_PINK << "Thanks for visiting Bunny Garden! Goodbye :)" << C_RESET << endl;
            break;
        }
        else if (menuChoice == 2) {
            viewStats();
            continue;
        }

        // menuChoice == 1: Start a game
        int mode = 0;
        invalid = true;

        // Select Game Mode (Normal vs Test Mode)
        while (invalid) {
            cout << C_AQUA << "Select Mode (1 = Normal Mode, 2 = Test Mode): " << C_RESET << endl;
            if (readInt(&mode)) {
                if (mode == 1 || mode == 2) invalid = false;
                else {
                    cout << C_PEACH << "Invalid choice :( " << endl;
                    cout << "Enter 1 or 2 :)" << C_RESET << endl;
                }
            }
            else cout << C_PEACH << "Please enter a number! :)" << C_RESET << endl;
        }

        int rows = 0, cols = 0, holes = 0;
        int diffIndex = -1; // 0 = Easy, 1 = Medium, 2 = Hard, 3 = Custom (-1 = Test Mode)
        char** solutionBoard = nullptr;

        if (mode == 1) {
            // Difficulty Menu
            cout << endl;
            cout << C_LAV << "--- Select Difficulty ---" << C_RESET << endl;
            cout << C_MINT << "1. Easy   (9x9 grid, 10 holes)" << C_RESET << endl;
            cout << C_SKY << "2. Medium (16x16 grid, 40 holes)" << C_RESET << endl;
            cout << C_PINK << "3. Hard   (16x30 grid, 99 holes)" << C_RESET << endl;
            cout << C_YELLOW << "4. Custom (Choose your own size and holes)" << C_RESET << endl;

            int diffChoice = 0;
            invalid = true;
            while (invalid) {
                cout << C_AQUA << "Enter difficulty (1 - 4): " << C_RESET << endl;
                if (readInt(&diffChoice)) {
                    if (diffChoice >= 1 && diffChoice <= 4) invalid = false;
                    else {
                        cout << C_PEACH << "Invalid difficulty :( " << endl;
                        cout << "Enter 1, 2, 3, or 4 :)" << C_RESET << endl;
                    }
                }
                else cout << C_PEACH << "Please enter a number :)" << C_RESET << endl;
            }

            diffIndex = diffChoice - 1;

            if (diffChoice == 1) {
                rows = 9;
                cols = 9;
                holes = 10;
            }
            else if (diffChoice == 2) {
                rows = 16;
                cols = 16;
                holes = 40;
            }
            else if (diffChoice == 3) {
                rows = 16;
                cols = 30;
                holes = 99;
            }
            else {
                // Custom difficulty
                invalid = true;
                while (invalid) {
                    cout << C_SKY << "Enter number of rows (2 TO 30): " << C_RESET << endl;
                    if (readInt(&rows)) {
                        if (rows >= 2 && rows <= 30) invalid = false;
                        else {
                            cout << C_PEACH << "Invalid rows :( " << endl;
                            cout << "Try Again :) " << C_RESET << endl;
                        }
                    }
                    else cout << C_PEACH << "Please enter a number :)" << C_RESET << endl;
                }

                invalid = true;
                while (invalid) {
                    cout << C_SKY << "Enter number of columns (2 TO 30): " << C_RESET << endl;
                    if (readInt(&cols)) {
                        if (cols >= 2 && cols <= 30) invalid = false;
                        else {
                            cout << C_PEACH << "Invalid columns :( " << endl;
                            cout << "Try Again :) " << C_RESET << endl;
                        }
                    }
                    else cout << C_PEACH << "Please enter a number :)" << C_RESET << endl;
                }

                int totalSquares = rows * cols;
                invalid = true;
                while (invalid) {
                    cout << C_SKY << "Enter the number of holes you want in the grid (1 TO " << totalSquares - 1 << "): " << C_RESET << endl;
                    if (readInt(&holes)) {
                        if (holes >= 1 && holes <= totalSquares - 1) invalid = false;
                        else {
                            cout << C_PEACH << "Invalid number of holes :( " << endl;
                            cout << "Try Again :) " << C_RESET << endl;
                        }
                    }
                    else cout << C_PEACH << "Please enter a number :)" << C_RESET << endl;
                }
            }

            solutionBoard = createGrid(rows, cols);
            placeHolesRandomly(solutionBoard, rows, cols, holes);
            calculateClues(solutionBoard, rows, cols);
        }
        else {
            // test mode
            if (!loadTestBoard("test_board.txt", &solutionBoard, &rows, &cols, &holes)) {
                cout << C_PEACH << "Error: Could not open or read test_board.txt  :(" << C_RESET << endl;
                continue;
            }
            calculateClues(solutionBoard, rows, cols);
            cout << C_MINT << "Loaded test_board.txt successfully!! (" << rows << "x" << cols << " with " << holes << " holes)" << C_RESET << endl;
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

            cout << C_LAV << "Commands: " << C_MINT << "r (reveal)" << C_LAV << ", " << C_PINK << "f (flag)" << C_LAV << ", "
            << C_YELLOW << "h (hint)" << C_LAV << ", " << C_PEACH << "q (quit)" << C_RESET << endl;
            cout << C_AQUA << "Enter command: " << C_RESET;

            char cmd;
            if (!(cin >> cmd)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << C_PEACH << "Invalid input :( " << endl;
                cout << "Try Again :) " << C_RESET << endl;
                continue;
            }

            cmd = static_cast<char>(tolower(cmd));

            if (cmd == 'h') {
                giveHint(playerBoard, rows, cols);
            }
            else if (cmd == 'q') {
                int elapsedSeconds = static_cast<int>(difftime(time(0), startTime));
                cout << C_PINK << "Returning to main menu! Total hops: " << moves
                    << " | Time taken: " << elapsedSeconds << " seconds :)" << C_RESET << endl;
                break;
            }
            else if (cmd == 'r' || cmd == 'f') {
                int rInput, cInput;
                cout << C_SKY << "Enter row and column number: " << C_RESET << endl;
                if (!readInt(&rInput) || !readInt(&cInput)) {
                    cout << C_PEACH << "Invalid coordinates :( " << endl;
                    cout << "Try Again :) " << C_RESET << endl;
                    continue;
                }

                // Convert 1-based user coordinates to 0-based array indices
                int r = rInput - 1;
                int c = cInput - 1;

                // Validate coordinates are inside the grid
                if (r < 0 || r >= rows || c < 0 || c >= cols) {
                    cout << C_PEACH << "Out of bounds :( " << endl;
                    cout << "Row must be 1 to " << rows << " and Col must be 1 to " << cols << " :)" << C_RESET << endl;
                    continue;
                }

                if (cmd == 'f') {
                    if (playerBoard[r][c] == '.') {
                        if (flags >= holes) {
                            cout << C_PINK << "No warning flags left! Remove an existing '!' flag first :)" << C_RESET << endl;
                        }
                        else {
                            playerBoard[r][c] = '!';
                            flags++;
                            moves++;
                        }
                    }
                    else if (playerBoard[r][c] == '!') {
                        playerBoard[r][c] = '.';
                        flags--;
                        moves++;
                    }
                    else {
                        cout << C_PEACH << "Cannot place a warning sign on an already uncovered square! :(" << endl;
                        cout << "Try Again :) " << C_RESET << endl;
                    }
                }
                else if (cmd == 'r') {
                    // Block uncovering a square with a flag
                    if (playerBoard[r][c] == '!') {
                        cout << C_PINK << "That square has a '!' warning sign! Remove it first before uncovering :)" << C_RESET << endl;
                        continue;
                    }
                    if (playerBoard[r][c] != '.') {
                        cout << C_YELLOW << "That square is already uncovered! :)" << C_RESET << endl;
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
                        cout << C_PEACH << "BOOM! You hit a hole :( at (" << rInput << ", " << cInput << ")! Game Over!" << endl;
                        cout << "Total Hops (Moves): " << moves << " | Time Taken: " << elapsedSeconds << " seconds" << C_RESET << endl;

                        // Record loss in stats.txt (if Normal Mode)
                        if (diffIndex != -1) {
                            recordGameResult(diffIndex, false, elapsedSeconds);
                        }
                        gameOver = true;
                    }
                    else {
                        revealCells(playerBoard, solutionBoard, rows, cols, r, c);

                        // Win condition
                        if (checkWin(playerBoard, solutionBoard, rows, cols)) {
                            revealAllHoles(playerBoard, solutionBoard, rows, cols);
                            int elapsedSeconds = static_cast<int>(difftime(time(0), startTime));

                            drawScreen(playerBoard, rows, cols, holes, flags, moves);
                            cout << C_MINT << "CONGRATULATIONS! Your bunny found all the safe carrots! YOU WIN! :)" << endl;
                            cout << "Total Hops (Moves): " << moves << " | Time Taken: " << elapsedSeconds << " seconds" << C_RESET << endl;

                            // Record win and check best time in stats.txt (if Normal Mode)
                            if (diffIndex != -1) {
                                recordGameResult(diffIndex, true, elapsedSeconds);
                            }
                            gameOver = true;
                        }
                    }
                }
            }
            else {
                cin.ignore(10000, '\n'); // remove bad input from buffer
                cout << C_PEACH << "Invalid command :( " << endl;
                cout << "Use 'r' , 'f', 'h', or 'q' :)" << C_RESET << endl;
            }
        }

        // Free dynamic memory after each game
        deleteGrid(playerBoard, rows);
        deleteGrid(solutionBoard, rows);
    }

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

// Print pastel Bunny Garden header banner
void printBanner() {
    cout << endl;
    cout << C_LAV << "==========================================================" << C_RESET << endl;
    cout << C_PINK << "                    (\\___/)                        " << C_RESET << endl;
    cout << C_PINK << "                    (='.'=)   " << C_LAV << "BUNNY GARDEN" << C_RESET << endl;
    cout << C_PINK << "                    (\")_(\")                      " << C_RESET << endl;
    cout << C_LAV << "==========================================================" << C_RESET << endl;
}

// Print each board symbol in its own pastel ANSI color
void printPastelCell(char cell) {
    const char* color = C_RESET;

    switch (cell) {
    case 'v': color = C_MINT;            break; // Mint green (Safe Carrot Patch)
    case '!': color = C_PINK;            break; // Pastel pink (Warning Flag)
    case 'O': color = C_PEACH;           break; // Peach (Revealed Bunny Hole)
    case '1': color = C_SKY;             break; // Pastel sky blue
    case '2': color = "\033[38;5;157m";  break; // Soft pistachio green
    case '3': color = "\033[38;5;224m";  break; // Blush rose pink
    case '4': color = C_LAV;             break; // Pastel lavender
    case '5': color = "\033[38;5;223m";  break; // Warm apricot / peach
    case '6': color = C_AQUA;            break; // Pastel aqua
    case '7': color = C_YELLOW;          break; // Buttercream pastel yellow
    case '8': color = "\033[38;5;189m";  break; // Lilac mist
    default:  color = "\033[38;5;250m";  break; // Soft light gray for '.' grass
    }

    cout << " " << color << cell << C_RESET << " ";
}

void drawScreen(char** grid, int rows, int cols, int totalHoles, int flags, int moves) {
    printBanner();
    cout << C_PEACH << "Holes Left: " << (totalHoles - flags) << C_LAV << "   |   " << C_SKY << "Moves: " << moves << C_RESET << endl << endl;

    // Column headers
    cout << "    ";
    for (int j = 0; j < cols; j++) {
        cout << C_AQUA << setw(2) << j + 1 << " " << C_RESET;
    }
    cout << endl << C_LAV << "   +";
    for (int j = 0; j < cols; j++) {
        cout << "---";
    }
    cout << C_RESET << endl;

    // Rows with row numbers
    for (int i = 0; i < rows; i++) {
        cout << C_AQUA << setw(2) << i + 1 << C_LAV << " |" << C_RESET;
        for (int j = 0; j < cols; j++) {
            printPastelCell(grid[i][j]);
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

// hint system
void giveHint(char** playerBoard, int rows, int cols) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            // Only inspect visible clue numbers ('1' to '8')
            if (playerBoard[r][c] < '1' || playerBoard[r][c] > '8') continue;

            int clueNum = playerBoard[r][c] - '0'; // ascii code
            int flagCount = 0;
            int hiddenCount = 0;
            int targetR = -1;
            int targetC = -1;

            // Count flagged ('!') and unflagged hidden ('.') neighbors
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue; // holes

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

            // All holes around this clue are already flagged -> remaining hidden neighbor is SAFE
            if (flagCount == clueNum && hiddenCount > 0) {
                cout << endl << C_MINT << "BUNNY HINT: Square (" << (targetR + 1) << ", " << (targetC + 1) << ") is SAFE to uncover!" << endl;
                cout << "Reason: Clue '" << clueNum << "' at (" << (r + 1) << ", " << (c + 1) << ") already has all " << flagCount << " hole(s) flagged around it." << C_RESET << endl;
                return;
            }

            // Remaining hidden neighbors equal remaining holes needed -> hidden neighbor is a HOLE
            int remainingHoles = clueNum - flagCount;
            if (remainingHoles > 0 && hiddenCount == remainingHoles) {
                cout << endl << C_PINK << "BUNNY HINT: Square (" << (targetR + 1) << ", " << (targetC + 1) << ") is a HOLE (flag it)!" << endl;
                cout << "Reason: Clue '" << clueNum << "' at (" << (r + 1) << ", " << (c + 1) << ") still needs " << remainingHoles << " hole(s) and only has " << hiddenCount << " hidden neighbor(s) left." << C_RESET << endl;
                return;
            }
        }
    }

    cout << endl << C_YELLOW << "BUNNY HINT: No guaranteed logical move found right now—try uncovering a new spot! :)" << C_RESET << endl;
}

// Load stats for Easy (0), Medium (1), Hard (2), Custom (3) from stats.txt
void loadStats(int played[4], int won[4], int bestTime[4]) {
    // Default values if stats.txt doesn't exist yet (-1 means no best time recorded yet)
    for (int i = 0; i < 4; i++) {
        played[i] = 0;
        won[i] = 0;
        bestTime[i] = -1;
    }

    ifstream reader("stats.txt");
    if (!reader.is_open()) return;

    for (int i = 0; i < 4; i++) {
        if (!(reader >> played[i] >> won[i] >> bestTime[i])) {
            break;
        }
    }
    reader.close();
}

// Save updated stats to stats.txt
void saveStats(const int played[4], const int won[4], const int bestTime[4]) {
    ofstream writer("stats.txt");
    if (!writer.is_open()) {
        cout << C_PEACH << "Warning: Could not save to stats.txt :(" << C_RESET << endl;
        return;
    }

    for (int i = 0; i < 4; i++) {
        writer << played[i] << " " << won[i] << " " << bestTime[i] << endl;
    }
    writer.close();
}

// Update stats after a win or loss and save to file
void recordGameResult(int diffIndex, bool didWin, int elapsedSeconds) {
    int played[4], won[4], bestTime[4];
    loadStats(played, won, bestTime);

    played[diffIndex]++;
    if (didWin) {
        won[diffIndex]++;
        if (bestTime[diffIndex] == -1 || elapsedSeconds < bestTime[diffIndex]) {
            bestTime[diffIndex] = elapsedSeconds;
        }
    }

    saveStats(played, won, bestTime);
}

// Display formatted statistics table from stats.txt
void viewStats() {
    int played[4], won[4], bestTime[4];
    loadStats(played, won, bestTime);

    const char* diffNames[4] = { "Easy (9x9)", "Medium (16x16)", "Hard (16x30)", "Custom" };
    const char* rowColors[4] = { C_MINT, C_SKY, C_PINK, C_YELLOW };

    cout << endl;
    cout << C_LAV << "========================================================" << endl;
    cout << C_PINK << "               BUNNY GARDEN - STATISTICS                " << endl;
    cout << C_LAV << "========================================================" << endl;
    cout << C_AQUA << left << setw(18) << "Difficulty" << setw(14) << "Played" << setw(12) << "Won" << "Best Time" << endl;
    cout << C_LAV << "--------------------------------------------------------" << C_RESET << endl;

    for (int i = 0; i < 4; i++) {
        cout << rowColors[i] << left << setw(18) << diffNames[i] << setw(14) << played[i] << setw(12) << won[i];

        if (bestTime[i] == -1) {
            cout << "N/A" << C_RESET << endl;
        }
        else {
            cout << bestTime[i] << " sec" << C_RESET << endl;
        }
    }
    cout << C_LAV << "========================================================" << C_RESET << endl;
}
void storyTime()
{
   
    cout << C_PINK << "                        STORYTIME                         " << endl;
    cout << C_LAV << "==========================================================" << endl;
    cout << C_PINK << "Your little bunny's tummy is rumbling, and his favorite\n"
        << "sweet carrots (" << C_MINT << "v" << C_PINK << ") are buried somewhere out in the meadow!\n"
        << "Right now, the entire garden is covered in thick, fluffy\n"
        << "grass (" << C_AQUA << "." << C_PINK << "), hiding both delicious snacks and sneaky,\n"
        << "deep rabbit holes (" << C_PEACH << "O" << C_PINK << ").\n\n"
        << "Use the clue numbers to sniff out danger, and plant a\n"
        << "pastel warning flag (" << C_YELLOW << "!" << C_PINK << ") wherever you suspect a trap is\n"
        << "lurking. Hop carefully - one wrong step and down the\n"
        << "burrow he goes! Best of luck filling your bunny's basket!" << C_RESET << endl;
    cout << C_LAV << "==========================================================" << endl;
    cout << endl;

}