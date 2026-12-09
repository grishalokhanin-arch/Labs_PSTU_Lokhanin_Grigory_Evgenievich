#include <iostream>
#include <cstdlib>
#include <ctime>
#include <clocale>

using namespace std;

// 1. Формирование и заполнение двумерного динамического массива
int** createMatrix(int rows, int cols) {
    int** matr = new int*[rows];
    for(int i = 0; i < rows; i++) {
        matr[i] = new int[cols];
        for(int j = 0; j < cols; j++) {
            matr[i][j] = rand() % 10; // Случайные числа от 0 до 9
        }
    }
    return matr;
}

// 2. Печать двумерного массива
void printMatrix(int** matr, int rows, int cols) {
    if(rows == 0) {
        cout << "Массив пуст (все строки удалены)." << endl;
        return;
    }
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) cout << matr[i][j] << " ";
        cout << endl;
    }
}

// 3. Удаление строк, содержащих заданное число
int** removeRows(int** matr, int rows, int cols, int target, int& newRows) {
    newRows = 0;
    for(int i = 0; i < rows; i++) {
        bool found = false;
        for(int j = 0; j < cols; j++) {
            if(matr[i][j] == target) { found = true; break; }
        }
        if(!found) newRows++;
    }

    int** res = new int*[newRows];
    int idx = 0;
    for(int i = 0; i < rows; i++) {
        bool found = false;
        for(int j = 0; j < cols; j++) {
            if(matr[i][j] == target) { found = true; break; }
        }
        if(!found) {
            res[idx] = new int[cols];
            for(int j = 0; j < cols; j++) res[idx][j] = matr[i][j];
            idx++;
        }
    }
    return res;
}

// 4. Освобождение динамической памяти
void deleteMatrix(int** matr, int rows) {
    for(int i = 0; i < rows; i++) delete[] matr[i];
    delete[] matr;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    int rows, cols, target;
    cout << "Введите количество строк и столбцов: ";
    cin >> rows >> cols;

    int** matr = createMatrix(rows, cols);
    cout << "Исходный массив:" << endl;
    printMatrix(matr, rows, cols);

    cout << "Введите число для удаления строк: ";
    cin >> target;

    int newRows = 0;
    int** newMatr = removeRows(matr, rows, cols, target, newRows);
    cout << "Новый массив после удаления строк с числом " << target << ":" << endl;
    printMatrix(newMatr, newRows, cols);

    deleteMatrix(matr, rows);
    deleteMatrix(newMatr, newRows);
    return 0;
}