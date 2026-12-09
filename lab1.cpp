// Лабораторна робота №1, варіант 10
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

class ZavdClass
{
    double a, b;
public:
    ZavdClass() : a(0), b(0) {}
    ~ZavdClass() {}

    // b[x,y,z]
    void Fn_b(double x, double y, double z)
    {
        double b1 = y + atan(pow(fabs(x * x + z), 0.1));
        double b2 = 2 * z + x + pow(sin(pow(y, 3)), 2);
        double b3 = exp(-(x + z) / (z + 1));
        b = x * (b1 / b2 + b3);
    }

    // a[x,y,z,b], викликати після Fn_b
    void Fn_a(double x, double y, double z)
    {
        double a1 = pow(1 + y, 2);
        double a2 = pow(fabs(x + y), 0.3) / (b * b) + z;
        double a3 = 1 + exp(-(x - z)) + pow(fabs(y), 0.43);
        a = a1 * a2 / a3;
    }

    double geta() const { return a; }
    double getb() const { return b; }
};

int main()
{
    // Ввід даних. Набір 1: 0.481 0.471 -1.321, набір 2: 0.6 0.5 -1.1
    double x, y, z;
    cout << "Введіть x y z: ";
    if (!(cin >> x >> y >> z) || z == -1)
    {
        cout << "Помилка: потрібні три числа, z не дорівнює -1" << endl;
        return 1;
    }
    ZavdClass zavd;

    // Завдання 1
    zavd.Fn_b(x, y, z);
    zavd.Fn_a(x, y, z);
    cout << "Завдання 1" << endl;
    cout << "x = " << x << ", y = " << y << ", z = " << z << endl;
    cout << "a = " << zavd.geta() << endl;
    cout << "b = " << zavd.getb() << endl << endl;

    // Завдання 2: x від -1 до 1 з кроком 0.2
    cout << "Завдання 2" << endl;
    cout << setw(6) << "x" << setw(16) << "a" << setw(16) << "b" << endl;
    for (int i = -5; i <= 5; i++)
    {
        double xt = i / 5.0;
        zavd.Fn_b(xt, y, z);
        cout << setw(6) << xt;
        if (zavd.getb() == 0)   // ділення на b*b неможливе
        {
            cout << setw(16) << "-" << setw(16) << 0
                 << "   (a не визначена)" << endl;
            continue;
        }
        zavd.Fn_a(xt, y, z);
        cout << setw(16) << zavd.geta() << setw(16) << zavd.getb() << endl;
    }
    return 0;
}
