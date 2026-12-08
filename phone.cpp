// Варіант 10: клас МОБІЛЬНИЙ ТЕЛЕФОН (SIM-карта, телефонна книга, рахунок)
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// ---------- SIM-КАРТА ----------
class SimCard
{
    string number, oper;
public:
    SimCard(const string& n, const string& o) : number(n), oper(o) {}
    ~SimCard() {}
    string getNumber() const { return number; }
    string getOperator() const { return oper; }
};

// ---------- РАХУНОК ----------
class Account
{
    double balance;
public:
    Account(double start = 0) : balance(start) {}
    ~Account() {}
    bool topUp(double sum)
    {
        if (!(sum > 0)) return false;
        balance += sum;
        return true;
    }
    void withdraw(double sum)
    {
        balance -= sum;
        if (balance < 0) balance = 0;
    }
    double getBalance() const { return balance; }
};

// ---------- ТЕЛЕФОННА КНИГА ----------
struct Contact
{
    string name, number;
};

class PhoneBook
{
    vector<Contact> list;
public:
    PhoneBook() {}
    ~PhoneBook() {}
    void add(const string& name, const string& number) { list.push_back({name, number}); }
    bool valid(int i) const { return i >= 1 && i <= (int)list.size(); }
    bool edit(int i, const string& name, const string& number)
    {
        if (!valid(i)) return false;
        list[i - 1] = {name, number};
        return true;
    }
    bool remove(int i)
    {
        if (!valid(i)) return false;
        list.erase(list.begin() + (i - 1));
        return true;
    }
    Contact get(int i) const { return list[i - 1]; }   // перед викликом перевірити valid(i)
    bool empty() const { return list.empty(); }
    void show() const
    {
        if (list.empty()) { cout << "Книга порожня\n"; return; }
        for (size_t i = 0; i < list.size(); i++)
            cout << i + 1 << ". " << list[i].name << " - " << list[i].number << "\n";
    }
};

// ---------- МОБІЛЬНИЙ ТЕЛЕФОН ----------
class MobilePhone
{
    string model;
    SimCard sim;
    PhoneBook book;
    Account account;
    const double price;   // вартість хвилини, грн
public:
    MobilePhone(const string& m, const string& number, const string& oper, double money)
        : model(m), sim(number, oper), account(money), price(1.5) {}
    ~MobilePhone() {}

    PhoneBook& getBook() { return book; }

    void info() const
    {
        cout << "Телефон: " << model << "\n"
             << "Номер: " << sim.getNumber() << " (" << sim.getOperator() << ")\n";
    }
    void topUp(double sum)
    {
        if (account.topUp(sum)) cout << "Рахунок поповнено\n";
        else cout << "Сума має бути більшою за 0\n";
    }
    void showBalance() const
    {
        cout << "Залишок: " << fixed << setprecision(2) << account.getBalance() << " грн\n";
    }
    void call(const string& number)
    {
        int maxMinutes = (int)(account.getBalance() / price);
        if (maxMinutes < 1) { cout << "Недостатньо коштів для дзвінка\n"; return; }

        cout << "Дзвінок на " << number << "...\n";
        int minutes = rand() % 10 + 1;   // імітація тривалості 1..10 хв
        if (minutes > maxMinutes)
        {
            minutes = maxMinutes;
            cout << "Кошти закінчуються, дзвінок перервано\n";
        }
        account.withdraw(minutes * price);
        cout << "Тривалість: " << minutes << " хв\n";
        showBalance();
    }
};

// ---------- ДОПОМІЖНІ ФУНКЦІЇ ----------
string readLine(const string& prompt)
{
    cout << prompt;
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}

double readNumber(const string& prompt)
{
    string s = readLine(prompt);
    return atof(s.c_str());   // якщо введено не число, буде 0
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);   // українські літери у Windows
#endif
    srand((unsigned)time(nullptr));   // різна тривалість дзвінків щоразу
    MobilePhone phone("Samsung Galaxy", "+380501234567", "Vodafone", 20);
    phone.getBook().add("Mama", "+380671111111");
    phone.getBook().add("Ivan", "+380932222222");

    while (true)
    {
        cout << "\n===== МЕНЮ =====\n"
             << "1. Інформація про телефон\n"
             << "2. Поповнити рахунок\n"
             << "3. Залишок на рахунку\n"
             << "4. Показати телефонну книгу\n"
             << "5. Додати контакт\n"
             << "6. Редагувати контакт\n"
             << "7. Видалити контакт\n"
             << "8. Подзвонити контакту з книги\n"
             << "9. Подзвонити на інший номер\n"
             << "0. Вихід\n";
        string choice = readLine("Ваш вибір: ");
        PhoneBook& book = phone.getBook();

        if (choice == "0") break;
        else if (choice == "1") phone.info();
        else if (choice == "2") phone.topUp(readNumber("Сума поповнення: "));
        else if (choice == "3") phone.showBalance();
        else if (choice == "4") book.show();
        else if (choice == "5")
        {
            string name = readLine("Ім'я: ");
            string number = readLine("Номер: ");
            book.add(name, number);
            cout << "Контакт додано\n";
        }
        else if (choice == "6" || choice == "7" || choice == "8")
        {
            book.show();
            if (book.empty()) continue;
            int i = (int)readNumber("Номер контакту у списку: ");
            if (!book.valid(i)) { cout << "Такого контакту немає\n"; continue; }

            if (choice == "6")
            {
                string name = readLine("Нове ім'я: ");
                string number = readLine("Новий номер: ");
                book.edit(i, name, number);
                cout << "Контакт змінено\n";
            }
            else if (choice == "7")
            {
                book.remove(i);
                cout << "Контакт видалено\n";
            }
            else
            {
                Contact c = book.get(i);
                cout << "Вибрано: " << c.name << "\n";
                phone.call(c.number);
            }
        }
        else if (choice == "9") phone.call(readLine("Номер: "));
        else cout << "Невірний пункт меню\n";
    }
    return 0;
}
