#include <iostream>
#include <iomanip>
using namespace std;

bool readInt(int* value); 
char** createGrid(int rows, int cols); 
void drawScreen(char** grid, int rows, int cols, int totalHoles, int flags, int moves); 
void deleteGrid(char** grid, int rows); 

int main() {

    int rows, cols, holes;
    bool invalid = true;

    // Validate rows
    while (invalid)
    {
        cout << "Enter number of rows (2 TO 30): " << endl;
        if (readInt(&rows)) // correct data type
        {
            if (rows >= 2 && rows <= 30) invalid = false;
            else cout << "Invalid rows! Try again :)" << endl;
        }
        else cout << "Please enter a number! :)" << endl;
    }

    // Validate columns
    invalid = true; // reset flag!
    while (invalid)
    {
        cout << "Enter number of columns (2 TO 30): " << endl;
        if (readInt(&cols)) // correct data type
        {
            if (cols >= 2 && cols <= 30) invalid = false;
            else cout << "Invalid columns! Try again :)" << endl;
        }
        else cout << "Please enter a number! :)" << endl;
    }

    // Validate number of holes (1 to total squares - 1)
    int totalSquares = rows * cols;
    invalid = true; // reset flag!
    while (invalid)
    {
        cout << "Enter the number of holes you want in the grid (1 TO " << totalSquares - 1 << "): " << endl;
        if (readInt(&holes)) // correct data type
        {
            if (holes >= 1 && holes <= totalSquares - 1) invalid = false;
            else cout << "Invalid number of holes! Try again :)" << endl;
        }
        else cout << "Please enter a number! :)" << endl;
    }

	// Create the grid
    char** board = createGrid(rows, cols);

    int flags = 0;
    int moves = 0;

	// Display the initial game screen
    drawScreen(board, rows, cols, holes, flags, moves);

    // Free dynamic memory
    deleteGrid(board, rows); 
	
	return 0; 
}

bool readInt(int* value)
{
	if (cin >> *value)  return true;  // good input 
	// if bad input 
	cin.clear(); // clear error state
	cin.ignore(10000, '\n'); // clear bad input 
	return false;
}

char** createGrid(int rows, int cols) {
    char** grid = new char* [rows];
    for (int i = 0; i < rows; i++)
    {
        grid[i] = new char[cols];
        for (int j = 0; j < cols; j++)
        {
            grid[i][j] = '.';
        }
    }
    return grid; 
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
    for (int j = 0; j < cols; j++)
    {
        cout << setw(2) << j + 1 << " ";
    }
    cout << endl << "   +";
    for (int j = 0; j < cols; j++)
    {
        cout << "---";
    }
    cout << endl;

    // Rows with row numbers and '.'
    for (int i = 0; i < rows; i++)
    {
        cout << setw(2) << i + 1 << " |";
        for (int j = 0; j < cols; j++)
        {
            cout << setw(2) << grid[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void deleteGrid(char** grid, int rows) {
    for (int i = 0; i < rows; i++)
    {
        delete[] grid[i];
    }
    delete[] grid; 
}
