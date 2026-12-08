#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>
using namespace std;

const int MAXLINE = 256;

void createFile(const char* fname) {
    FILE* f = fopen(fname, "w");
    if (!f) { perror("Ошибка создания файла"); return; }
    const char* lines[10] = {
        "Осень пришла рано\n",
        "Кот спит на окне\n",
        "Ветер дует с севера\n",
        "Тихий зимний вечер\n",
        "Программирование на языке Си\n",
        "Автоматизированная информационная образовательная система\n",
        "Солнце светит ярко\n",
        "Книга лежит на столе\n",
        "Быстрый алгоритм поиска\n",
        "Работа с текстовыми файлами\n"
    };
    for (int i = 0; i < 10; i++) fputs(lines[i], f);
    fclose(f);
}

void printFile(const char* fname) {
    FILE* f = fopen(fname, "r");
    if (!f) { perror("Ошибка открытия файла"); return; }
    char buf[MAXLINE];
    int n = 1;
    while (fgets(buf, MAXLINE, f))
        cout << n++ << ": " << buf;
    fclose(f);
}

int countVowels(const char* s) {
    const char* vowels[] = {
        "а","е","ё","и","о","у","ы","э","ю","я",
        "А","Е","Ё","И","О","У","Ы","Э","Ю","Я"
    };
    int cnt = 0;
    for (int i = 0; s[i]; i++) {
        for (const char* v : vowels) {
            int len = strlen(v);
            if (strncmp(s + i, v, len) == 0) {
                cnt++;
                i += len - 1;
                break;
            }
        }
    }
    return cnt;
}

int findMaxVowelsLine(const char* fname, int& maxVowels) {
    FILE* f = fopen(fname, "r");
    if (!f) { perror("Ошибка открытия файла"); return 0; }
    char buf[MAXLINE];
    int lineNum = 0, bestLine = 0;
    maxVowels = -1;
    while (fgets(buf, MAXLINE, f)) {
        lineNum++;
        int v = countVowels(buf);
        if (v > maxVowels) {
            maxVowels = v;
            bestLine = lineNum;
        }
    }
    fclose(f);
    return bestLine;
}

void copyExceptLine(const char* f1, const char* f2, int skipLine) {
    FILE* in = fopen(f1, "r");
    FILE* out = fopen(f2, "w");
    if (!in || !out) { perror("Ошибка открытия файла"); return; }
    char buf[MAXLINE];
    int lineNum = 0;
    while (fgets(buf, MAXLINE, in)) {
        lineNum++;
        if (lineNum != skipLine) fputs(buf, out);
    }
    fclose(in); fclose(out);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    createFile("F1.txt");
    cout << "Содержимое файла F1.txt:\n";
    printFile("F1.txt");

    int maxVowels = 0;
    int maxLine = findMaxVowelsLine("F1.txt", maxVowels);
    copyExceptLine("F1.txt", "F2.txt", maxLine);

    cout << "\nСтрока с наибольшим числом гласных: № " << maxLine
         << " (гласных букв: " << maxVowels << ")\n";
    cout << "\nСодержимое файла F2.txt (без строки № " << maxLine << "):\n";
    printFile("F2.txt");

    return 0;
}
