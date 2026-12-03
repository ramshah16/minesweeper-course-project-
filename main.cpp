#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

bool readInt(int* value);
char** createGrid(int rows, int cols);
void drawScreen(char** grid, int rows, int cols, int totalHoles, int flags, int moves);
void deleteGrid(char** grid, int rows);
void placeHolesRandomly(char** solution, int rows, int cols, int totalHoles);
void calculateClues(char** solution, int rows, int cols);
bool loadTestBoard(const char* filename, char*** solution, int* rows, int* cols, int* totalHoles);

int main() {
    srand(static_cast<unsigned int>(time(0)));

    int mode = 0;
    bool invalid = true;

    // Select Game Mode (Normal vs Test Mode)
    while (invalid) {
        cout << "Select Mode (1 = Normal Mode, 2 = Test Mode): " << endl;
        if (readInt(&mode)) {
            if (mode == 1 || mode == 2) invalid = false;
            else cout << "Invalid choice! Enter 1 or 2 :)" << endl;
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
                else cout << "Invalid rows! Try again :)" << endl;
            }
            else cout << "Please enter a number! :)" << endl;
        }

        invalid = true;
        while (invalid) {
            cout << "Enter number of columns (2 TO 30): " << endl;
            if (readInt(&cols)) {
                if (cols >= 2 && cols <= 30) invalid = false;
                else cout << "Invalid columns! Try again :)" << endl;
            }
            else cout << "Please enter a number! :)" << endl;
        }

        int totalSquares = rows * cols;
        invalid = true;
        while (invalid) {
            cout << "Enter the number of holes you want in the grid (1 TO " << totalSquares - 1 << "): " << endl;
            if (readInt(&holes)) {
                if (holes >= 1 && holes <= totalSquares - 1) invalid = false;
                else cout << "Invalid number of holes! Try again :)" << endl;
            }
            else cout << "Please enter a number! :)" << endl;
        }

        solutionBoard = createGrid(rows, cols);
        placeHolesRandomly(solutionBoard, rows, cols, holes);
        calculateClues(solutionBoard, rows, cols);
    }
    else {
        // test mode
        if (!loadTestBoard("test_board.txt", &solutionBoard, &rows, &cols, &holes)) {
            cout << "Error: Could not open or read test_board.txt!" << endl;
            return 1;
        }
        calculateClues(solutionBoard, rows, cols);
        cout << "Loaded test_board.txt successfully! (" << rows << "x" << cols << " with " << holes << " holes)" << endl;
    }

    // Create the visible player board filled with .
    char** playerBoard = createGrid(rows, cols);

    int flags = 0;
    int moves = 0;

    // Display the initial game screen
    drawScreen(playerBoard, rows, cols, holes, flags, moves);

   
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
            solution[r][c] = static_cast<char>('0' + holeCount);
        }
    }
}

// Load hole positions from file
bool loadTestBoard(const char* filename, char*** solution, int* rows, int* cols, int* totalHoles) {
    ifstream reader(filename);
    if (!reader.is_open()) return false;

    //if empty file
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
    cout << "           (\\_/)                        " << endl;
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
