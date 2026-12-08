#include <iostream>
#include <cstdio>
#include <windows.h>
using namespace std;

struct MusicDisc {
    char title[80];
    char author[80];
    int duration;
    double price;
};

MusicDisc inputDisc() {
    MusicDisc d;
    cout << "Название: "; cin.getline(d.title, 80);
    cout << "Автор: "; cin.getline(d.author, 80);
    cout << "Продолжительность (мин): "; cin >> d.duration;
    cout << "Цена (руб): "; cin >> d.price;
    cin.ignore(1000, '\n');
    return d;
}

void createFile(const char* fname, int n) {
    FILE* f = fopen(fname, "wb");
    if (!f) { perror("Ошибка открытия файла"); return; }
    for (int i = 0; i < n; i++) {
        cout << "\nДиск " << i + 1 << ":\n";
        MusicDisc d = inputDisc();
        if (fwrite(&d, sizeof(MusicDisc), 1, f) != 1) { perror("Ошибка записи"); break; }
    }
    fclose(f);
}

void printFile(const char* fname) {
    FILE* f = fopen(fname, "rb");
    if (!f) { perror("Ошибка открытия файла"); return; }
    MusicDisc d;
    int i = 1;
    while (fread(&d, sizeof(MusicDisc), 1, f) == 1)
        cout << i++ << ". " << d.title << " | " << d.author
             << " | " << d.duration << " мин | " << d.price << " руб.\n";
    if (ferror(f)) perror("Ошибка чтения");
    fclose(f);
}

bool hasDuration(const MusicDisc& d, int targetDuration) {
    return d.duration == targetDuration;
}

void deleteFirstByDuration(const char* fname, int targetDuration) {
    FILE* in = fopen(fname, "rb");
    FILE* out = fopen("temp.dat", "wb");
    if (!in || !out) { perror("Ошибка открытия файла"); return; }
    MusicDisc d;
    bool deleted = false;
    while (fread(&d, sizeof(MusicDisc), 1, in) == 1) {
        if (!deleted && hasDuration(d, targetDuration))
            deleted = true;
        else
            fwrite(&d, sizeof(MusicDisc), 1, out);
    }
    fclose(in); fclose(out);
    remove(fname); rename("temp.dat", fname);
}

void addTwoAfterIndex(const char* fname, int targetNum,
                      const MusicDisc& d1, const MusicDisc& d2) {
    FILE* in = fopen(fname, "rb");
    FILE* out = fopen("temp.dat", "wb");
    if (!in || !out) { perror("Ошибка открытия файла"); return; }
    MusicDisc d;
    int index = 0;
    while (fread(&d, sizeof(MusicDisc), 1, in) == 1) {
        index++;
        fwrite(&d, sizeof(MusicDisc), 1, out);
        if (index == targetNum) {
            fwrite(&d1, sizeof(MusicDisc), 1, out);
            fwrite(&d2, sizeof(MusicDisc), 1, out);
        }
    }
    fclose(in); fclose(out);
    remove(fname); rename("temp.dat", fname);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int n;
    cout << "Количество дисков (не менее 5): ";
    cin >> n; cin.ignore(1000, '\n');
    if (n < 5) n = 5;

    createFile("discs.dat", n);
    cout << "\nИсходный файл:\n";
    printFile("discs.dat");

    int dur;
    cout << "\nПродолжительность для удаления первого элемента (мин): ";
    cin >> dur; cin.ignore(1000, '\n');
    deleteFirstByDuration("discs.dat", dur);
    cout << "\nПосле удаления:\n";
    printFile("discs.dat");

    int num;
    cout << "\nНомер элемента, после которого добавить 2 диска: ";
    cin >> num; cin.ignore(1000, '\n');
    cout << "Новый диск 1:\n";
    MusicDisc d1 = inputDisc();
    cout << "Новый диск 2:\n";
    MusicDisc d2 = inputDisc();
    addTwoAfterIndex("discs.dat", num, d1, d2);
    cout << "\nПосле добавления:\n";
    printFile("discs.dat");

    return 0;
}
