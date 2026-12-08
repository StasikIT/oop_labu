// Завдання 5
// Абстрактний клас геометричне ТІЛО (Body) з віртуальними методами
// обчислення площі поверхні та об'єму.
// Похідні класи ПІРАМІДА (Pyramid) та КУЛЯ (Sphere) зі своїми
// віртуальними методами обчислення площі поверхні та об'єму.

#include <iostream>
#include <string>
#include <cmath>
#include <limits>
#include <cstdlib>
#include <windows.h>

using namespace std;

const double PI = 3.14159265358979323846;

// Допоміжна функція: введення додатного числа з перевіркою
double inputPositive(const string& prompt) {
    double x;
    cout << prompt;
    while (!(cin >> x) || x <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка! Введіть додатне число: ";
    }
    return x;
}

// ===================== Абстрактний клас ТІЛО =====================
class Body {
protected:
    string name;  // назва тіла

public:
    Body(const string& n) : name(n) {}

    // Віртуальний деструктор для коректного видалення нащадків
    virtual ~Body() {}

    // Чисто віртуальні методи (роблять клас абстрактним)
    virtual double surfaceArea() const = 0;  // площа поверхні
    virtual double volume() const = 0;       // об'єм
    virtual void printParams() const = 0;    // виведення параметрів

    // Звичайний метод, спільний для всіх тіл
    void printInfo() const {
        cout << "Тіло: " << name << endl;
        printParams();
        cout << "  Площа поверхні S = " << surfaceArea() << endl;
        cout << "  Об'єм V = " << volume() << endl;
    }

    string getName() const { return name; }
};

// ===================== Похідний клас ПІРАМІДА =====================
// Правильна чотирикутна піраміда: сторона основи a, висота h
class Pyramid : public Body {
private:
    double a;  // сторона основи (квадрат)
    double h;  // висота піраміди

public:
    Pyramid(double side, double height)
        : Body("Піраміда"), a(side), h(height) {}

    // Апофема (висота бічної грані)
    double apothem() const {
        return sqrt(h * h + (a / 2) * (a / 2));
    }

    // Площа поверхні: площа основи + площа 4 бічних граней
    // S = a^2 + 2 * a * апофема
    double surfaceArea() const override {
        return a * a + 2 * a * apothem();
    }

    // Об'єм: V = (1/3) * a^2 * h
    double volume() const override {
        return a * a * h / 3.0;
    }

    void printParams() const override {
        cout << "  Сторона основи a = " << a
             << ", висота h = " << h
             << ", апофема = " << apothem() << endl;
    }
};

// ===================== Похідний клас КУЛЯ =====================
class Sphere : public Body {
private:
    double R;  // радіус

public:
    Sphere(double r) : Body("Куля"), R(r) {}

    // Площа поверхні: S = 4 * PI * R^2
    double surfaceArea() const override {
        return 4 * PI * R * R;
    }

    // Об'єм: V = (4/3) * PI * R^3
    double volume() const override {
        return 4.0 / 3.0 * PI * R * R * R;
    }

    void printParams() const override {
        cout << "  Радіус R = " << R << endl;
    }
};

int main() {
    // Українські літери в консолі (файл збережено в UTF-8)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // Body b("Тіло");  // ПОМИЛКА: не можна створити об'єкт абстрактного класу

    cout << "=== Піраміда (правильна чотирикутна) ===" << endl;
    double a = inputPositive("Введіть сторону основи a: ");
    double h = inputPositive("Введіть висоту h: ");

    cout << "\n=== Куля ===" << endl;
    double r = inputPositive("Введіть радіус R: ");

    // Масив вказівників на абстрактний базовий клас
    const int N = 2;
    Body* bodies[N];
    bodies[0] = new Pyramid(a, h);
    bodies[1] = new Sphere(r);

    // Поліморфний виклик віртуальних методів
    cout << "\n=== Результати ===" << endl;
    for (int i = 0; i < N; i++) {
        bodies[i]->printInfo();
        cout << endl;
    }

    // Яке тіло має більший об'єм
    if (bodies[0]->volume() > bodies[1]->volume())
        cout << "Більший об'єм має: " << bodies[0]->getName() << endl;
    else if (bodies[0]->volume() < bodies[1]->volume())
        cout << "Більший об'єм має: " << bodies[1]->getName() << endl;
    else
        cout << "Об'єми однакові" << endl;

    // Звільнення пам'яті
    for (int i = 0; i < N; i++)
        delete bodies[i];

    system("pause");
    return 0;
}
