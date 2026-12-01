#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;

struct Owner {
    char fio[80];
    char carNumber[20];
    char phone[20];
    char passport[30];
};

void addOwner(FILE* f, Owner& x) {
    cout << "ФИО: ";
    cin.getline(x.fio, 80);

    cout << "Номер авто: ";
    cin.getline(x.carNumber, 20);

    cout << "Телефон: ";
    cin.getline(x.phone, 20);

    cout << "Номер паспорта: ";
    cin.getline(x.passport, 30);

    fwrite(&x, sizeof(Owner), 1, f);
}

void printFile(const char* name) {
    FILE* f = fopen(name, "rb");

    if (!f) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Owner x;

    cout << "\n--- СОДЕРЖИМОЕ ФАЙЛА ---\n";

    while (fread(&x, sizeof(Owner), 1, f) == 1) {
        x.fio[sizeof(x.fio) - 1] = '\0';
        x.carNumber[sizeof(x.carNumber) - 1] = '\0';
        x.phone[sizeof(x.phone) - 1] = '\0';
        x.passport[sizeof(x.passport) - 1] = '\0';

        cout << x.fio << " | "
             << x.carNumber << " | "
             << x.phone << " | "
             << x.passport << endl;
    }

    fclose(f);
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    const char* fileName = "owners.dat";

    int n;

    cout << "Введите количество владельцев (минимум 5): ";
    if (!(cin >> n)) {
        cout << "Ошибка ввода числа!\n";
        return 1;
    }
    cin.ignore(10000, '\n');

    if (n < 5) {
        cout << "Ошибка: требуется минимум 5 записей!\n";
        return 0;
    }

    FILE* f = fopen(fileName, "wb");

    if (!f) {
        cout << "Ошибка создания файла!\n";
        return 1;
    }

    for (int i = 0; i < n; i++) {
        Owner x;

        cout << "\nВладелец " << i + 1 << "\n";
        addOwner(f, x);
    }

    fclose(f);

    char number[20];
    char surname[80];

    cout << "\nВведите номер авто для удаления: ";
    cin.getline(number, 20);

    cout << "Введите фамилию, перед которой вставить две записи: ";
    cin.getline(surname, 80);

    FILE* in = fopen(fileName, "rb");
    FILE* out = fopen("temp.dat", "wb");

    if (!in || !out) {
        cout << "Ошибка открытия файлов!\n";

        if (in) fclose(in);
        if (out) fclose(out);

        return 1;
    }

    Owner x, extra;

    bool deleted = false;
    bool inserted = false;

    while (fread(&x, sizeof(Owner), 1, in) == 1) {
        if (!deleted && strcmp(x.carNumber, number) == 0) {
            deleted = true;
            continue;
        }

        if (!inserted &&
            strlen(surname) > 0 &&
            strncmp(x.fio, surname, strlen(surname)) == 0) {

            cout << "\nВведите первую новую запись:\n";
            addOwner(out, extra);

            cout << "\nВведите вторую новую запись:\n";
            addOwner(out, extra);

            inserted = true;
        }

        fwrite(&x, sizeof(Owner), 1, out);
    }

    fclose(in);
    fclose(out);

    remove(fileName);
    rename("temp.dat", fileName);

    printFile(fileName);

    if (!deleted)
        cout << "\nЗапись для удаления не найдена.\n";

    if (!inserted)
        cout << "\nФамилия для вставки не найдена.\n";

    return 0;
}
