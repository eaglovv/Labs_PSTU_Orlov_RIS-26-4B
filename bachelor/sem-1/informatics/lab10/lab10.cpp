#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <windows.h>
using namespace std;

const int MAXLEN = 256;

char** makeArray(int n)
{
    char** arr = new char*[n];
    char buf[MAXLEN];
    for (int i = 0; i < n; i++)
    {
        cout << "Строка " << i + 1 << ": ";
        cin.getline(buf, MAXLEN);
        arr[i] = new char[strlen(buf) + 1];
        strcpy(arr[i], buf);
    }
    return arr;
}

void printArray(char** arr, int n)
{
    if (n == 0)
        cout << "Массив пуст" << endl;
    else
    {
        for (int i = 0; i < n; i++)
            cout << i + 1 << ") " << arr[i] << " (длина " << strlen(arr[i]) << ")" << endl;
    }
}

int findShortest(char** arr, int n)
{
    int index = 0;
    for (int i = 1; i < n; i++)
    {
        if (strlen(arr[i]) < strlen(arr[index]))
            index = i;
    }
    return index;
}

char** deleteString(char** arr, int n, int k)
{
    char** res = new char*[n - 1];
    int j = 0;
    for (int i = 0; i < n; i++)
    {
        if (i != k)
        {
            res[j] = new char[strlen(arr[i]) + 1];
            strcpy(res[j], arr[i]);
            j++;
        }
    }
    return res;
}

void deleteArray(char** arr, int n)
{
    for (int i = 0; i < n; i++)
        delete[] arr[i];
    delete[] arr;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int n, k;
    cout << "Введите количество строк: ";
    cin >> n;
    while (n < 1)
    {
        cout << "Количество должно быть больше 0, введите ещё раз: ";
        cin >> n;
    }
    cin.ignore(10000, '\n');
    char** arr = makeArray(n);
    cout << endl << "Исходный массив:" << endl;
    printArray(arr, n);
    k = findShortest(arr, n);
    cout << endl << "Самая короткая строка: \"" << arr[k] << "\" (номер " << k + 1 << ")" << endl;
    char** res = deleteString(arr, n, k);
    cout << endl << "Массив после удаления:" << endl;
    printArray(res, n - 1);
    deleteArray(arr, n);
    deleteArray(res, n - 1);
    return 0;
}
