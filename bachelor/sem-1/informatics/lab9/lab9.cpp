#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n, n1, n2;
    cout << "Сколько строк записать в F1 (минимум 10): ";
    cin >> n;
    cout << "Введите номера строк N1 и N2 (между ними будем искать): ";
    cin >> n1 >> n2;
    cin.ignore();

    FILE* f1 = fopen("F1.txt", "w");
    if (f1 == NULL) {
        cout << "Ошибка открытия F1.txt\n";
        return 1;
    }

    char line[256];
    for (int i = 1; i <= n; i++) {
        cout << "Строка " << i << ": ";
        cin.getline(line, 256);
        fputs(line, f1);
        fputs("\n", f1);
    }
    fclose(f1);

    f1 = fopen("F1.txt", "r");
    FILE* f2 = fopen("F2.txt", "w");
    if (f1 == NULL || f2 == NULL) {
        cout << "Ошибка при копировании\n";
        return 1;
    }

    int num = 0;
    while (fgets(line, 256, f1) != NULL) {
        num++;
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len--;
        }

        if (num > n1 && num < n2 && len > 0 && line[0] == 'А' && line[len - 1] == 'С') {
            fputs(line, f2);
            fputs("\n", f2);
        }
    }

    fclose(f1);
    fclose(f2);

    f2 = fopen("F2.txt", "r");
    if (f2 == NULL) {
        cout << "Ошибка открытия F2.txt\n";
        return 1;
    }

    char firstLine[256];
    if (fgets(firstLine, 256, f2) == NULL) {
        cout << "В F2 нет строк, слов 0\n";
    } else {
        int words = 0;
        bool inWord = false;
        for (int i = 0; firstLine[i] != '\0'; i++) {
            if (firstLine[i] != ' ' && firstLine[i] != '\n') {
                if (!inWord) {
                    words++;
                    inWord = true;
                }
            } else {
                inWord = false;
            }
        }
        cout << "Слов в первой строке F2: " << words << endl;
    }
    fclose(f2);

    return 0;
}
