#include <iostream>

void print_grid(int (&grid)[9][9])
{
    int col {};
    for (int row = 0; row < 9; ++row) {
        if (row%3 == 0)
            std::cout << "_________________________\n\n";
        for (col = 0; col < 9; ++col) {
            if (col%3 == 0)
                std::cout << "| ";
            std::cout << grid[row][col] << ' ';
            if (col == 8)
                std::cout << "|\n";
        }
        if (row == 8)
            std::cout << "_________________________\n";
    }
}

void fill_grid(int (&grid)[9][9])
{
    char choice = 'n';
    int num {};
    int i {};
    int j {};
    while (choice != 'y') {
        std::cout << "Insert number: ";
        std::cin >> num;
        if (num<0 || num>9)
            throw std::runtime_error("Numbers must be in range (0-9)");
        std::cout << "at row: ";
        std::cin >> i;
        if (i<1 || i>9)
            throw std::runtime_error("Index must be in range (1-9)");
        --i;
        std::cout << ", column: ";
        std::cin >> j;
        if (j<1 || j>9)
            throw std::runtime_error("Index must be in range (1-9)");
        --j;
        grid[i][j] = num;
        print_grid(grid);
        std::cout << "\nAre you done? (y/n): ";
        std::cin >> choice;
        choice = tolower(choice);
        if (!(choice=='y' || choice=='n'))
            throw std::runtime_error("Choice must be 'y' or 'n'");
    }
    // int j {};
    // int num {};
    // for (int i = 0; i < 9; ++i)
    //     for (j = 0; j < 9; ++j) {
    //         std::cout << "Cell[" << i+1 << "][" << j+1 << "]: ";
    //         std::cin >> num;
    //         if (num<0 || num>9)
    //             throw std::runtime_error("Numbers must be in range (0-9)");
    //         grid[i][j] = num;
    //         print_grid(grid);
    //     }
}

bool is_safe(int (&grid)[9][9], int row, int col, int num)
{
    int r {};
    int c {};
    for (c = 0; c < 9; ++c)
        if (grid[row][c] == num)
            return false;
    for (r = 0; r < 9; ++r)
        if (grid[r][col] == num)
            return false;
    int start_row = row - row % 3;
    int start_col = col - col % 3;
    for (r = 0; r < 3; ++r)
        for (c = 0; c < 3; ++c)
            if (grid[r + start_row][c + start_col] == num)
                return false;
    return true;
}

bool solve_sudoku(int (&grid)[9][9])
{
    int row {};
    int col {};
    bool empty_cell = false;
    for (row = 0; row < 9; ++row) {
        for (col = 0; col < 9; ++col)
            if (grid[row][col] == 0) {
                empty_cell = true;
                break;
            }
        if (empty_cell) {
            break;
        }
    }
    if (!empty_cell)
        return true;
    for (int num = 1; num < 10; ++num)
        if (is_safe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solve_sudoku(grid))
                return true;
            grid[row][col] = 0;
        }
    return false;    // if no solution
}

int main()
{
    int grid[9][9] {};
    std::cout << "Sudoku solver\n";
    print_grid(grid);
    std::cout << "Enter numbers 1 through 9\nEnter 0 for empty cell\n";
    try {
        fill_grid(grid);
        if (solve_sudoku(grid)) {
            std::cin.ignore();
            std::cout << "Press enter to see the answer: ";
            std::cin.get();
            std::cout << "The solution to the puzzle above:\n";
            print_grid(grid);
        }
        else
            std::cout << "No solution exists\n";
        std::cin.get();
    }
    catch (std::runtime_error e) {
        std::cout << e.what() << '\n';
        std::cin.ignore();
        std::cin.get();
    }
}