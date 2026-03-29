#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <Windows.h>

using namespace std;

double CalculateDistance(double x1, double y1, double x2, double y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

void GetTriangleType(double x1, double y1, double x2, double y2, double x3, double y3, char* typeStr) {
    double a = CalculateDistance(x1, y1, x2, y2);
    double b = CalculateDistance(x2, y2, x3, y3);
    double c = CalculateDistance(x3, y3, x1, y1);

    double eps = 1e-5;

    if (a > b) swap(a, b);
    if (b > c) swap(b, c);
    if (a > b) swap(a, b);

    if (a + b <= c + eps) {
        strcpy(typeStr, "Не_трикутник");
        return;
    }

    bool isRight = abs(a * a + b * b - c * c) < eps;
    bool isIso = (abs(a - b) < eps) || (abs(b - c) < eps);
    bool isEq = (abs(a - b) < eps) && (abs(b - c) < eps);

    if (isEq) {
        strcpy(typeStr, "Рівносторонній");
    }
    else if (isRight && isIso) {
        strcpy(typeStr, "Прямокутний_рівнобедрений");
    }
    else if (isRight) {
        strcpy(typeStr, "Прямокутний");
    }
    else if (isIso) {
        strcpy(typeStr, "Рівнобедрений");
    }
    else {
        strcpy(typeStr, "Різносторонній");
    }
}

void CreateInputFile(const char* filename) {
    ofstream fout(filename);
    if (!fout) {
        cout << "Помилка створення файлу!" << endl;
        return;
    }

    int n;
    cout << "Скільки трикутників додати? ";
    while (!(cin >> n) || n <= 0) {
        cout << "Помилка! Введіть додатнє число: ";
        cin.clear();
        cin.ignore(10000, 10);
    }

    for (int i = 0; i < n; i++) {
        double x1, y1, x2, y2, x3, y3;
        cout << "Введіть 6 координат для трикутника " << i + 1 << " (через пробіл): ";
        while (!(cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3)) {
            cout << "Помилка! Введіть 6 чисел: ";
            cin.clear();
            cin.ignore(10000, 10);
        }
        fout << x1 << " " << y1 << " " << x2 << " " << y2 << " " << x3 << " " << y3 << endl;
    }

    fout.close();
    cout << "Файл успішно створено!" << endl;
}

void ProcessFile(const char* inFile, const char* outFile) {
    ifstream fin(inFile);
    if (!fin) {
        cout << "Помилка відкриття вхідного файлу!" << endl;
        return;
    }

    ofstream fout(outFile);
    if (!fout) {
        cout << "Помилка відкриття вихідного файлу!" << endl;
        return;
    }

    double x1, y1, x2, y2, x3, y3;
    char typeStr[100];
    int count = 0;

    while (fin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3) {
        GetTriangleType(x1, y1, x2, y2, x3, y3, typeStr);
        fout << x1 << " " << y1 << " " << x2 << " " << y2 << " " << x3 << " " << y3 << " " << typeStr << endl;
        count++;
    }

    fin.close();
    fout.close();
    cout << "Оброблено рядків: " << count << ". Збережено у " << outFile << endl;
}

void PrintFile(const char* filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Помилка відкриття файлу або файл не існує!" << endl;
        return;
    }

    char line[256];
    cout << "=== Вміст файлу " << filename << " ===" << endl;
    while (fin.getline(line, 256)) {
        cout << line << endl;
    }
    cout << "==================================" << endl;
    fin.close();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fileIn[100], fileOut[100];
    cout << "Введіть ім'я вхідного файлу (наприклад, in.txt): ";
    cin >> fileIn;
    cout << "Введіть ім'я вихідного файлу (наприклад, out.txt): ";
    cin >> fileOut;

    int menuItem;

    do {
        cout << endl << "============= МЕНЮ =============" << endl;
        cout << "1 - Створити вхідний файл (введення координат)" << endl;
        cout << "2 - Визначити вид трикутників і записати у новий файл" << endl;
        cout << "3 - Переглянути вхідний файл" << endl;
        cout << "4 - Переглянути вихідний файл" << endl;
        cout << "0 - Вихід" << endl;
        cout << "Введіть номер пункту: ";

        while (!(cin >> menuItem)) {
            cout << "Помилка! Введіть цифру: ";
            cin.clear();
            cin.ignore(10000, 10);
        }

        switch (menuItem) {
        case 1:
            CreateInputFile(fileIn);
            break;
        case 2:
            ProcessFile(fileIn, fileOut);
            break;
        case 3:
            PrintFile(fileIn);
            break;
        case 4:
            PrintFile(fileOut);
            break;
        case 0:
            cout << "Завершення роботи..." << endl;
            break;
        default:
            cout << "Помилкове значення! Спробуйте ще раз." << endl;
        }
    } while (menuItem != 0);

    return 0;
}