#include <iostream>
using namespace std;

int sudoku[5][5] =
{
    {1,2,3,4,5},
    {5,4,3,2,1},


    {4,3,2,1,5},
    {2,1,5,3,4},
    {5,1,3,4,3},

};


// Function to check valid placement
bool isSafe(int row, int col, int num)
{
    // Check row
    for(int i = 0; i < 9; i++)
    {
        if(sudoku[row][i] == num)
            return false;
    }

    // Check column
    for(int i = 0; i < 5; i++)
    {
        if(sudoku[i][col] == num)
            return false;
    }

    // Check 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(sudoku[i + startRow][j + startCol] == num)
                return false;
        }
    }

    return true;
}


// Backtracking algorithm
bool solveSudoku()
{
    int row = -1;
    int col = -1;

    bool empty = false;


    // Find empty cell
    for(int i = 0; i < 5; i++)
    {
        for(int j = 0; j < 5; j++)
        {
            if(sudoku[i][j] == 0)
            {
                row = i;
                col = j;
                empty = true;
                break;
            }
        }

        if(empty)
            break;
    }


    // Puzzle solved
    if(!empty)
        return true;


    // Try numbers 1-5
    for(int num = 1; num <= 5; num++)
    {
        if(isSafe(row, col, num))
        {
            sudoku[row][col] = num;


            if(solveSudoku())
                return true;


            // Backtrack
            sudoku[row][col] = 0;
        }
    }


    return false;
}


// Display Sudoku
void printSudoku()
{
    for(int i = 0; i < 5; i++)
    {
        for(int j = 0; j < 5; j++)
        {
            cout << sudoku[i][j] << " ";
        }

        cout << endl;
    }
}


int main()
{
    cout << "Original Sudoku:\n";
    printSudoku();


    if(solveSudoku())
    {
        cout << "\nSolved Sudoku:\n";
        printSudoku();
    }
    else
    {
        cout << "No solution exists";
    }


    return 0;
}