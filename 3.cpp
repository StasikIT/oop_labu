// Завдання 3
// Клас КОЛО: площа, довжина кола, радіус R.
// Перевантаження операцій >> та <<, перевантаження методів розрахунку площі
// та виведення даних, обробка виняткових ситуацій.

#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>
#include <cmath>
#include <cstdlib>
#include <windows.h>

using namespace std;

const double PI = 3.14159265358979323846;

// Власний клас винятку для кола
class CircleException : public runtime_error {
public:
    explicit CircleException(const string& msg) : runtime_error(msg) {}
};

class Circle {
private:
    double R;        // радіус
    double area;     // площа
    double length;   // довжина кола

    // Перерахунок площі та довжини після зміни радіуса
    void recalc() {
        area = PI * R * R;
        length = 2 * PI * R;
    }

    // Перевірка коректності радіуса
    static void checkRadius(double r) {
        if (std::isnan(r) || std::isinf(r))
            throw CircleException("Радіус не є коректним числом!");
        if (r < 0)
            throw CircleException("Радіус не може бути від'ємним!");
        if (r > 1e150)
            throw CircleException("Радіус занадто великий!");
    }

public:
    // Конструктори
    Circle() : R(0), area(0), length(0) {}

    explicit Circle(double r) : R(0), area(0), length(0) {
        setR(r);
    }

    // Встановлення радіуса з обробкою помилок
    void setR(double r) {
        checkRadius(r);
        R = r;
        recalc();
    }

    // Читання полів з перевіркою стану
    double getR() const {
        if (R < 0)
            throw CircleException("Поле радіуса має некоректне значення!");
        return R;
    }

    double getArea() const {
        if (area < 0)
            throw CircleException("Поле площі має некоректне значення!");
        return area;
    }

    double getLength() const {
        if (length < 0)
            throw CircleException("Поле довжини має некоректне значення!");
        return length;
    }

    // ---- Перевантажені методи розрахунку площі ----
    // 1) площа поточного кола
    double calcArea() const {
        return PI * R * R;
    }

    // 2) площа кола з довільним радіусом
    double calcArea(double r) const {
        checkRadius(r);
        return PI * r * r;
    }

    // 3) площа сектора кола з кутом (у градусах)
    double calcArea(double r, double angleDeg) const {
        checkRadius(r);
        if (angleDeg < 0 || angleDeg > 360)
            throw CircleException("Кут сектора має бути від 0 до 360 градусів!");
        return PI * r * r * angleDeg / 360.0;
    }

    // ---- Перевантажені методи виведення даних ----
    // 1) виведення на екран
    void print() const {
        print(cout);
    }

    // 2) виведення у заданий потік
    void print(ostream& os) const {
        os << "Коло: R = " << R
           << ", площа = " << area
           << ", довжина кола = " << length << endl;
    }

    // 3) виведення з заголовком
    void print(const string& title) const {
        cout << "=== " << title << " ===" << endl;
        print(cout);
    }

    // Дружні функції для перевантаження потокових операцій
    friend ostream& operator<<(ostream& os, const Circle& c);
    friend istream& operator>>(istream& is, Circle& c);
};

// Перевантаження операції виведення <<
ostream& operator<<(ostream& os, const Circle& c) {
    os << "Радіус R = " << c.R
       << "; Площа S = " << c.area
       << "; Довжина кола L = " << c.length;
    return os;
}

// Перевантаження операції введення >>
istream& operator>>(istream& is, Circle& c) {
    double r;
    if (!(is >> r)) {
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        throw CircleException("Помилка введення: введено не число!");
    }
    c.setR(r); // тут теж може виникнути виняток
    return is;
}

int main() {
    // Українські літери в консолі (файл збережено в UTF-8)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Circle c1;

    // Введення з повторами, поки дані некоректні
    while (true) {
        try {
            cout << "Введіть радіус кола R: ";
            cin >> c1;
            break;
        }
        catch (const CircleException& e) {
            cout << "Виняток: " << e.what() << " Спробуйте ще раз." << endl;
        }
    }

    // Виведення через перевантажену операцію <<
    cout << "\nДані про коло (operator<<):" << endl;
    cout << c1 << endl;

    // Перевантажені методи виведення
    cout << "\nМетод print():" << endl;
    c1.print();
    cout << endl;
    c1.print("Метод print(заголовок)");

    // Перевантажені методи розрахунку площі
    try {
        cout << "\nПлоща поточного кола: " << c1.calcArea() << endl;
        cout << "Площа кола з R = 5: " << c1.calcArea(5.0) << endl;
        cout << "Площа сектора (R = 5, кут 90): " << c1.calcArea(5.0, 90.0) << endl;
    }
    catch (const CircleException& e) {
        cout << "Виняток: " << e.what() << endl;
    }

    // Читання полів через гетери
    try {
        cout << "\nЧитання полів: R = " << c1.getR()
             << ", S = " << c1.getArea()
             << ", L = " << c1.getLength() << endl;
    }
    catch (const CircleException& e) {
        cout << "Виняток: " << e.what() << endl;
    }

    // Демонстрація обробки виняткових ситуацій
    cout << "\nДемонстрація винятків:" << endl;
    try {
        Circle c2(-3);
    }
    catch (const CircleException& e) {
        cout << "Виняток (конструктор): " << e.what() << endl;
    }

    try {
        c1.setR(-10);
    }
    catch (const CircleException& e) {
        cout << "Виняток (setR): " << e.what() << endl;
    }

    try {
        c1.calcArea(4.0, 400.0);
    }
    catch (const CircleException& e) {
        cout << "Виняток (calcArea): " << e.what() << endl;
    }

    cout << "\nПісля винятків коло не змінилось: " << c1 << endl;

    system("pause");
    return 0;
}
