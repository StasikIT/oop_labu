// Завдання 8
// В одновимірному масиві з n цілих елементів обчислити:
// 1) мінімальний по модулю елемент масиву;
// 2) суму модулів елементів, розташованих після першого елемента, рівного нулю;
// 3) перетворити масив так, щоб у першій половині стояли елементи з парних
//    позицій, а в другій половині — елементи з непарних позицій.
// Позиції рахуються з 1 (як звичайно рахує людина): 1, 2, 3, ...

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <windows.h>

using namespace std;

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
void inputArray(vector<int>& a) {
    cout << "Введіть " << a.size() << " цілих чисел через пробіл: ";
    for (size_t i = 0; i < a.size(); i++) {
        while (!(cin >> a[i])) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть елементи заново, починаючи з елемента "
                 << i + 1 << ": ";
        }
    }
}

// Заповнення масиву випадковими числами від -10 до 10
void fillRandom(vector<int>& a) {
    for (size_t i = 0; i < a.size(); i++)
        a[i] = rand() % 21 - 10;
}

// Виведення масиву
void printArray(const vector<int>& a) {
    for (size_t i = 0; i < a.size(); i++)
        cout << a[i] << " ";
    cout << endl;
}

// 1) Мінімальний по модулю елемент (повертає його індекс)
int minAbsIndex(const vector<int>& a) {
    int idx = 0;
    for (size_t i = 1; i < a.size(); i++)
        if (abs(a[i]) < abs(a[idx]))
            idx = (int)i;
    return idx;
}

// 2) Сума модулів елементів після першого нуля.
// Повертає false, якщо нуля в масиві немає.
bool sumAbsAfterFirstZero(const vector<int>& a, long long& sum) {
    int zeroPos = -1;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i] == 0) {
            zeroPos = (int)i;
            break;
        }
    }
    if (zeroPos == -1)
        return false;

    sum = 0;
    for (size_t i = zeroPos + 1; i < a.size(); i++)
        sum += abs(a[i]);
    return true;
}

// 3) Перетворення масиву: спочатку елементи з парних позицій (2, 4, 6, ...),
// потім з непарних позицій (1, 3, 5, ...).
// Позиція 2 — це індекс 1, позиція 1 — індекс 0.
vector<int> rearrange(const vector<int>& a) {
    vector<int> result;
    // парні позиції: 2, 4, 6 ... -> індекси 1, 3, 5 ...
    for (size_t i = 1; i < a.size(); i += 2)
        result.push_back(a[i]);
    // непарні позиції: 1, 3, 5 ... -> індекси 0, 2, 4 ...
    for (size_t i = 0; i < a.size(); i += 2)
        result.push_back(a[i]);
    return result;
}

int main() {
    // Українські літери в консолі (файл збережено в UTF-8)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(nullptr));

    int n = inputInt("Введіть кількість елементів n: ", 1);
    vector<int> a(n);

    cout << "\nСпосіб заповнення масиву:" << endl;
    cout << "1 - ввести з клавіатури" << endl;
    cout << "2 - заповнити випадковими числами" << endl;
    int choice = inputInt("Ваш вибір: ", 1);

    if (choice == 2)
        fillRandom(a);
    else
        inputArray(a);

    cout << "\nПочатковий масив: ";
    printArray(a);

    // 1) Мінімальний по модулю елемент
    int idx = minAbsIndex(a);
    cout << "\n1) Мінімальний по модулю елемент: " << a[idx]
         << " (позиція " << idx + 1 << ", модуль " << abs(a[idx]) << ")" << endl;

    // 2) Сума модулів після першого нуля
    long long sum;
    if (sumAbsAfterFirstZero(a, sum))
        cout << "2) Сума модулів елементів після першого нуля: " << sum << endl;
    else
        cout << "2) У масиві немає елемента, рівного нулю, суму обчислити неможливо." << endl;

    // 3) Перетворення масиву
    a = rearrange(a);
    cout << "3) Перетворений масив (спочатку парні позиції, потім непарні): ";
    printArray(a);

    system("pause");
    return 0;
}
