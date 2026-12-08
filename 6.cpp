// Завдання 10
// Параметризований шаблонний клас МНОЖИНА (Set<T>) для збереження елементів
// і виконання операцій над ними: об'єднання, перетин, різниця, порівняння,
// введення та виведення.

#include <iostream>
#include <limits>
#include <cstdlib>
#include <windows.h>

using namespace std;

template <typename T>
class Set {
private:
    T* data;       // динамічний масив елементів
    int size;      // кількість елементів
    int capacity;  // місткість масиву

    // Збільшення місткості масиву
    void grow() {
        capacity = (capacity == 0) ? 4 : capacity * 2;
        T* newData = new T[capacity];
        for (int i = 0; i < size; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
    }

public:
    // Конструктор за замовчуванням
    Set() : data(nullptr), size(0), capacity(0) {}

    // Конструктор з масиву
    Set(const T* arr, int n) : data(nullptr), size(0), capacity(0) {
        for (int i = 0; i < n; i++)
            add(arr[i]);
    }

    // Конструктор копіювання
    Set(const Set& other) : data(nullptr), size(0), capacity(0) {
        for (int i = 0; i < other.size; i++)
            add(other.data[i]);
    }

    // Оператор присвоєння
    Set& operator=(const Set& other) {
        if (this != &other) {
            clear();
            for (int i = 0; i < other.size; i++)
                add(other.data[i]);
        }
        return *this;
    }

    // Деструктор
    ~Set() {
        delete[] data;
    }

    // Чи містить множина елемент
    bool contains(const T& x) const {
        for (int i = 0; i < size; i++)
            if (data[i] == x)
                return true;
        return false;
    }

    // Додати елемент (у множині не буває повторів)
    bool add(const T& x) {
        if (contains(x))
            return false;
        if (size == capacity)
            grow();
        data[size++] = x;
        return true;
    }

    // Видалити елемент
    bool remove(const T& x) {
        for (int i = 0; i < size; i++) {
            if (data[i] == x) {
                data[i] = data[size - 1];
                size--;
                return true;
            }
        }
        return false;
    }

    // Очистити множину
    void clear() {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }

    // ---------- Операції над множинами ----------

    // Об'єднання: A + B
    Set operator+(const Set& other) const {
        Set result(*this);
        for (int i = 0; i < other.size; i++)
            result.add(other.data[i]);
        return result;
    }

    // Перетин: A * B
    Set operator*(const Set& other) const {
        Set result;
        for (int i = 0; i < size; i++)
            if (other.contains(data[i]))
                result.add(data[i]);
        return result;
    }

    // Різниця: A - B
    Set operator-(const Set& other) const {
        Set result;
        for (int i = 0; i < size; i++)
            if (!other.contains(data[i]))
                result.add(data[i]);
        return result;
    }

    // ---------- Порівняння ----------

    // A <= B : A є підмножиною B
    bool operator<=(const Set& other) const {
        for (int i = 0; i < size; i++)
            if (!other.contains(data[i]))
                return false;
        return true;
    }

    // A >= B : B є підмножиною A
    bool operator>=(const Set& other) const {
        return other <= *this;
    }

    // A == B : множини рівні
    bool operator==(const Set& other) const {
        return size == other.size && (*this <= other);
    }

    // A != B : множини не рівні
    bool operator!=(const Set& other) const {
        return !(*this == other);
    }

    // A < B : A є власною підмножиною B
    bool operator<(const Set& other) const {
        return size < other.size && (*this <= other);
    }

    // A > B : B є власною підмножиною A
    bool operator>(const Set& other) const {
        return other < *this;
    }

    // ---------- Введення та виведення ----------

    // Виведення у вигляді { a, b, c }
    friend ostream& operator<<(ostream& os, const Set& s) {
        os << "{ ";
        for (int i = 0; i < s.size; i++) {
            os << s.data[i];
            if (i < s.size - 1)
                os << ", ";
        }
        os << " }";
        return os;
    }

    // Введення: спочатку кількість елементів, потім самі елементи
    friend istream& operator>>(istream& is, Set& s) {
        s.clear();
        int n;
        cout << "Кількість елементів: ";
        while (!(is >> n) || n < 0) {
            is.clear();
            is.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть невід'ємне ціле число: ";
        }
        if (n > 0)
            cout << "Введіть " << n << " елемент(и) через пробіл: ";
        for (int i = 0; i < n; i++) {
            T x;
            while (!(is >> x)) {
                is.clear();
                is.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Помилка введення! Введіть елемент ще раз: ";
            }
            if (!s.add(x))
                cout << "(елемент " << x << " вже є в множині, пропущено)" << endl;
        }
        return is;
    }
};

// Виведення результатів усіх операцій для двох множин
template <typename T>
void demo(const Set<T>& A, const Set<T>& B) {
    cout << "A = " << A << endl;
    cout << "B = " << B << endl;
    cout << "Об'єднання   A + B = " << (A + B) << endl;
    cout << "Перетин      A * B = " << (A * B) << endl;
    cout << "Різниця      A - B = " << (A - B) << endl;
    cout << "Різниця      B - A = " << (B - A) << endl;
    cout << boolalpha;
    cout << "A == B : " << (A == B) << endl;
    cout << "A != B : " << (A != B) << endl;
    cout << "A <= B (A підмножина B) : " << (A <= B) << endl;
    cout << "A >= B (B підмножина A) : " << (A >= B) << endl;
    cout << "A <  B (A власна підмножина B) : " << (A < B) << endl;
    cout << "A >  B (B власна підмножина A) : " << (A > B) << endl;
    cout << noboolalpha;
}

int main() {
    // Українські літери в консолі (файл збережено в UTF-8)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // 1. Множини цілих чисел, задані в програмі
    cout << "===== 1. Множини цілих чисел (int) =====" << endl;
    int a1[] = { 1, 2, 3, 4, 5 };
    int b1[] = { 4, 5, 6, 7 };
    Set<int> A(a1, 5);
    Set<int> B(b1, 4);
    demo(A, B);

    // 2. Множини дійсних чисел
    cout << "\n===== 2. Множини дійсних чисел (double) =====" << endl;
    double a2[] = { 1.5, 2.5, 3.5 };
    double b2[] = { 1.5, 2.5, 3.5, 4.5 };
    Set<double> D1(a2, 3);
    Set<double> D2(b2, 4);
    demo(D1, D2);

    // 3. Множини символів
    cout << "\n===== 3. Множини символів (char) =====" << endl;
    char a3[] = { 'a', 'b', 'c', 'd' };
    char b3[] = { 'c', 'd', 'e' };
    Set<char> C1(a3, 4);
    Set<char> C2(b3, 3);
    demo(C1, C2);

    // 4. Множини, введені з клавіатури
    cout << "\n===== 4. Введення множин з клавіатури (int) =====" << endl;
    Set<int> X, Y;
    cout << "Множина X:" << endl;
    cin >> X;
    cout << "Множина Y:" << endl;
    cin >> Y;
    cout << endl;
    demo(X, Y);

    // 5. Додавання та видалення елементів
    cout << "\n===== 5. Додавання та видалення =====" << endl;
    X.add(100);
    cout << "X після додавання 100: " << X << endl;
    X.remove(100);
    cout << "X після видалення 100: " << X << endl;
    cout << "Кількість елементів у X: " << X.getSize() << endl;

    system("pause");
    return 0;
}
