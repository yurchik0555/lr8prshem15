#include <iostream>
#include <fstream>
#include <string>
#include <clocale>

using namespace std;

const int ROWS = 8;
const int COLS = 5;

void inputMatrix(int a[ROWS][COLS])
{
    cout << "Введіть елементи масиву " << ROWS << " x " << COLS << ":" << endl;
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
    }
    cin.ignore(); // прибираємо '\n' після останнього числа
}

void printMatrix(int a[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            cout << a[i][j] << "\t";
        }
        cout << endl;
    }
}

void writeMatrixToFile(int a[ROWS][COLS], const string &filename)
{
    ofstream fout(filename);
    if (!fout.is_open())
    {
        cout << "Не вдалося відкрити файл " << filename << " для запису." << endl;
        return;
    }

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            fout << a[i][j] << " ";
        }
        fout << endl;
    }

    fout.close();
    cout << "Масив записано у файл " << filename << endl;
}

bool readMatrixFromFile(int a[ROWS][COLS], const string &filename)
{
    ifstream fin(filename);
    if (!fin.is_open())
    {
        cout << "Не вдалося відкрити файл " << filename << " для читання." << endl;
        return false;
    }

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (!(fin >> a[i][j]))
            {
                cout << "У файлі недостатньо даних для заповнення масиву." << endl;
                fin.close();
                return false;
            }
        }
    }

    fin.close();
    return true;
}

// завдання 1
// Введення масиву з клавіатури, запис у файл,
// потім читання з файлу, обмін 1-го рядка і 3-го стовпця, запис у файл
void task1()
{
    int a[ROWS][COLS];

    // 1) Ввід з клавіатури
    inputMatrix(a);

    // 2) Запис у файл
    cout << "Введіть назву файлу для запису масиву: ";
    string fileOut1;
    getline(cin, fileOut1);

    writeMatrixToFile(a, fileOut1);

    // 3) Читання з файлу для перетворення (можна ту саму назву)
    cout << "Введіть назву файлу, з якого читати масив для перетворення: ";
    string fileIn;
    getline(cin, fileIn);

    if (!readMatrixFromFile(a, fileIn))
    {
        cout << "Помилка читання масиву. Завдання 1 перервано." << endl << endl;
        return;
    }

    cout << "Початковий масив:" << endl;
    printMatrix(a);

    // 4) Обмін елементів першого рядка (0) і третього стовпця (2)
    int limit = (ROWS < COLS) ? ROWS : COLS;
    for (int k = 0; k < limit; k++)
    {
        int temp = a[0][k];
        a[0][k] = a[k][2];
        a[k][2] = temp;
    }

    cout << "Масив після заміни елементів першого рядка і третього стовпця:" << endl;
    printMatrix(a);

    // 5) Запис перетвореного масиву у файл
    cout << "Введіть назву файлу для запису перетвореного масиву: ";
    string fileOut2;
    getline(cin, fileOut2);

    writeMatrixToFile(a, fileOut2);

    cout << endl;
}

// завдання 2
// В заданому рядку видалити всі пропуски (вхід/вихід – файли)
void task2()
{
    string inFileName, outFileName;

    cout << "Введіть назву вхідного файлу: ";
    getline(cin, inFileName);

    ifstream fin(inFileName);
    if (!fin.is_open())
    {
        cout << "Не вдалося відкрити файл: " << inFileName << endl << endl;
        return;
    }

    string line;
    if (!getline(fin, line))
    {
        cout << "Файл порожній або сталася помилка читання." << endl << endl;
        fin.close();
        return;
    }
    fin.close();

    string result = "";
    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] != ' ')
        {
            result += line[i];
        }
    }

    cout << "Рядок без пропусків: " << result << endl;

    cout << "Введіть назву вихідного файлу: ";
    getline(cin, outFileName);

    ofstream fout(outFileName);
    if (!fout.is_open())
    {
        cout << "Не вдалося відкрити файл: " << outFileName << " для запису." << endl << endl;
        return;
    }

    fout << result << endl;
    fout.close();

    cout << "Результат записано у файл: " << outFileName << endl << endl;
}

//меню
int main()
{
    setlocale(LC_ALL, ""); // для нормального відображення української

    int choice;

    do
    {
        cout << "Меню" << endl;
        cout << "1. Завдання 1: Масив 8x5 і робота з файлами" << endl;
        cout << "2. Завдання 2: Видалити всі пропуски у рядку (файли)" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1:
                task1();
                break;

            case 2:
                task2();
                break;

            case 0:
                cout << "Вихід..." << endl;
                break;

            default:
                cout << "Невірний вибір!" << endl;
        }

    } while (choice != 0);

    return 0;
}
