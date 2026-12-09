#include <iostream>
#include <clocale>

using namespace std;

int board[8][8] = {0};

// Проверка, можно ли поставить ферзя в (row, col)
bool isSafe(int row, int col) {
    for(int i = 0; i < row; i++) {
        if(board[i][col] == 1) return false; // Проверка столбца
    }
    for(int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if(board[i][j] == 1) return false; // Левая верхняя диагональ
    }
    for(int i = row - 1, j = col + 1; i >= 0 && j < 8; i--, j++) {
        if(board[i][j] == 1) return false; // Правая верхняя диагональ
    }
    return true;
}

// Рекурсивная расстановка ферзей (по одному в каждой строке)
bool solve(int row) {
    if(row == 8) return true; // Все 8 ферзей расставлены

    for(int col = 0; col < 8; col++) {
        if(isSafe(row, col)) {
            board[row][col] = 1;
            if(solve(row + 1)) return true;
            board[row][col] = 0; // Откат (backtracking)
        }
    }
    return false;
}

int main() {
    setlocale(LC_ALL, "Russian");

    if(solve(0)) {
        cout << "Решение задачи о 8 ферзях:" << endl;
        for(int i = 0; i < 8; i++) {
            for(int j = 0; j < 8; j++) {
                cout << (board[i][j] ? "Q " : ". ");
            }
            cout << endl;
        }
    }

    return 0;
}
