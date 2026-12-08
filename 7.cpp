// Завдання 7
// На основі контейнера vector побудувати двовимірний масив цілих чисел.
// Виконати введення та виведення масиву, пошук максимального
// та мінімального елементів.

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

// Двовимірний масив на основі vector: вектор рядків, кожен рядок — вектор int
typedef vector<vector<int>> Matrix;

// Введення цілого числа з перевіркою
int inputInt(const string& prompt, int minValue) {
    int x;
    cout << prompt;
    while (!(cin >> x) || x < minValue) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка! Введіть ціле число не менше " << minValue << ": ";
    }
    return x;
}

// Введення масиву з клавіатури
void inputMatrix(Matrix& m, int rows, int cols) {
    m.assign(rows, vector<int>(cols));  // створюємо rows рядків по cols елементів
    for (int i = 0; i < rows; i++) {
        cout << "Рядок " << i + 1 << " (" << cols << " чисел через пробіл): ";
        for (int j = 0; j < cols; j++) {
            while (!(cin >> m[i][j])) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Помилка! Введіть рядок " << i + 1 << " заново, починаючи з елемента "
                     << j + 1 << ": ";
            }
        }
    }
}

// Заповнення масиву випадковими числами від minV до maxV
void fillRandom(Matrix& m, int rows, int cols, int minV, int maxV) {
    m.assign(rows, vector<int>(cols));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            m[i][j] = minV + rand() % (maxV - minV + 1);
}

// Виведення масиву у вигляді таблиці
void printMatrix(const Matrix& m) {
    for (size_t i = 0; i < m.size(); i++) {
        for (size_t j = 0; j < m[i].size(); j++)
            cout << setw(6) << m[i][j];
        cout << endl;
    }
}

// Пошук максимального елемента та його позиції
int findMax(const Matrix& m, int& maxRow, int& maxCol) {
    int maxVal = m[0][0];
    maxRow = 0;
    maxCol = 0;
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m[i].size(); j++)
            if (m[i][j] > maxVal) {
                maxVal = m[i][j];
                maxRow = (int)i;
                maxCol = (int)j;
            }
    return maxVal;
}

// Пошук мінімального елемента та його позиції
int findMin(const Matrix& m, int& minRow, int& minCol) {
    int minVal = m[0][0];
    minRow = 0;
    minCol = 0;
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m[i].size(); j++)
            if (m[i][j] < minVal) {
                minVal = m[i][j];
                minRow = (int)i;
                minCol = (int)j;
            }
    return minVal;
}

int main() {
    // Українські літери в консолі (файл збережено в UTF-8)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(nullptr));

    Matrix m;

    int rows = inputInt("Введіть кількість рядків: ", 1);
    int cols = inputInt("Введіть кількість стовпців: ", 1);

    cout << "\nСпосіб заповнення масиву:" << endl;
    cout << "1 - ввести з клавіатури" << endl;
    cout << "2 - заповнити випадковими числами" << endl;
    int choice = inputInt("Ваш вибір: ", 1);

    if (choice == 2) {
        fillRandom(m, rows, cols, -50, 50);
    } else {
        inputMatrix(m, rows, cols);
    }

    cout << "\nДвовимірний масив " << rows << " x " << cols << ":" << endl;
    printMatrix(m);

    int maxRow, maxCol, minRow, minCol;
    int maxVal = findMax(m, maxRow, maxCol);
    int minVal = findMin(m, minRow, minCol);

    cout << "\nМаксимальний елемент: " << maxVal
         << " (рядок " << maxRow + 1 << ", стовпець " << maxCol + 1 << ")" << endl;
    cout << "Мінімальний елемент: " << minVal
         << " (рядок " << minRow + 1 << ", стовпець " << minCol + 1 << ")" << endl;

    system("pause");
    return 0;
}
