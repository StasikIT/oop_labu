// Завдання 4
// Ієрархія класів ОСОБА (Person) і СЛУЖБОВЕЦЬ (Employee).
// Перевизначення виведення у потік (<<) і введення з потоку (>>).
// Визначення успадкованих методів.

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <windows.h>

using namespace std;

// ===================== Базовий клас ОСОБА =====================
class Person {
protected:
    string surname;   // прізвище
    string name;      // ім'я
    int age;          // вік

public:
    // Конструктори
    Person() : surname("Невідомо"), name("Невідомо"), age(0) {}

    Person(const string& s, const string& n, int a)
        : surname(s), name(n), age(a) {}

    virtual ~Person() {}

    // Методи доступу (успадковуються класом СЛУЖБОВЕЦЬ)
    void setSurname(const string& s) { surname = s; }
    void setName(const string& n) { name = n; }
    void setAge(int a) { age = (a >= 0) ? a : 0; }

    string getSurname() const { return surname; }
    string getName() const { return name; }
    int getAge() const { return age; }

    // Успадкований метод: повне ім'я
    string getFullName() const {
        return surname + " " + name;
    }

    // Успадкований метод: чи повнолітня особа
    bool isAdult() const {
        return age >= 18;
    }

    // Віртуальний метод: хто це
    virtual string getType() const {
        return "Особа";
    }

    // Віртуальний метод виведення (перевизначається у нащадку)
    virtual void print(ostream& os) const {
        os << "Прізвище: " << surname
           << ", ім'я: " << name
           << ", вік: " << age;
    }

    // Віртуальний метод введення (перевизначається у нащадку)
    virtual void input(istream& is) {
        cout << "Прізвище: ";
        is >> surname;
        cout << "Ім'я: ";
        is >> name;
        cout << "Вік: ";
        while (!(is >> age) || age < 0) {
            is.clear();
            is.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть вік ще раз: ";
        }
    }

    // Оператори потоку викликають віртуальні методи,
    // тому працюють правильно і для нащадків
    friend ostream& operator<<(ostream& os, const Person& p) {
        p.print(os);
        return os;
    }

    friend istream& operator>>(istream& is, Person& p) {
        p.input(is);
        return is;
    }
};

// ===================== Похідний клас СЛУЖБОВЕЦЬ =====================
class Employee : public Person {
private:
    string position;  // посада
    double salary;    // оклад
    int experience;   // стаж (років)

public:
    // Конструктори (викликають конструктор базового класу)
    Employee() : Person(), position("Немає"), salary(0), experience(0) {}

    Employee(const string& s, const string& n, int a,
             const string& pos, double sal, int exp)
        : Person(s, n, a), position(pos), salary(sal), experience(exp) {}

    // Власні методи доступу
    void setPosition(const string& p) { position = p; }
    void setSalary(double s) { salary = (s >= 0) ? s : 0; }
    void setExperience(int e) { experience = (e >= 0) ? e : 0; }

    string getPosition() const { return position; }
    double getSalary() const { return salary; }
    int getExperience() const { return experience; }

    // Власний метод: оклад з надбавкою за стаж (2% за кожен рік)
    double getSalaryWithBonus() const {
        return salary * (1 + 0.02 * experience);
    }

    // Перевизначений метод
    string getType() const override {
        return "Службовець";
    }

    // Перевизначене виведення: спочатку дані ОСОБИ, потім свої
    void print(ostream& os) const override {
        Person::print(os);
        os << ", посада: " << position
           << ", оклад: " << salary
           << ", стаж: " << experience << " р.";
    }

    // Перевизначене введення: спочатку дані ОСОБИ, потім свої
    void input(istream& is) override {
        Person::input(is);
        cout << "Посада: ";
        is >> position;
        cout << "Оклад: ";
        while (!(is >> salary) || salary < 0) {
            is.clear();
            is.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть оклад ще раз: ";
        }
        cout << "Стаж (років): ";
        while (!(is >> experience) || experience < 0) {
            is.clear();
            is.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть стаж ще раз: ";
        }
    }
};

int main() {
    // Українські літери в консолі (файл збережено в UTF-8)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // 1. Об'єкти, створені конструкторами
    Person p1("Петренко", "Іван", 45);
    Employee e1("Коваленко", "Олена", 30, "Бухгалтер", 18000, 7);

    cout << "=== Виведення через operator<< ===" << endl;
    cout << p1.getType() << ": " << p1 << endl;
    cout << e1.getType() << ": " << e1 << endl;

    // 2. Успадковані методи, викликані для СЛУЖБОВЦЯ
    cout << "\n=== Успадковані методи у класі СЛУЖБОВЕЦЬ ===" << endl;
    cout << "Повне ім'я (getFullName): " << e1.getFullName() << endl;
    cout << "Вік (getAge): " << e1.getAge() << endl;
    cout << "Повнолітній (isAdult): " << (e1.isAdult() ? "так" : "ні") << endl;
    e1.setAge(31); // успадкований сетер
    cout << "Після setAge(31): " << e1 << endl;
    cout << "Оклад з надбавкою за стаж: " << e1.getSalaryWithBonus() << endl;

    // 3. Введення з потоку
    cout << "\n=== Введення ОСОБИ (operator>>) ===" << endl;
    Person p2;
    cin >> p2;

    cout << "\n=== Введення СЛУЖБОВЦЯ (operator>>) ===" << endl;
    Employee e2;
    cin >> e2;

    cout << "\n=== Введені дані ===" << endl;
    cout << p2.getType() << ": " << p2 << endl;
    cout << e2.getType() << ": " << e2 << endl;

    // 4. Поліморфізм: вказівники на базовий клас
    cout << "\n=== Поліморфізм (масив вказівників Person*) ===" << endl;
    Person* people[] = { &p1, &e1, &p2, &e2 };
    for (Person* p : people) {
        cout << p->getType() << " -> " << *p << endl;
    }

    system("pause");
    return 0;
}
