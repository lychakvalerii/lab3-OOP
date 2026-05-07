#include <iostream>
#include <string>
#include <cmath>
#include <clocale>
#include <Windows.h>

using namespace std;

const double PI = 3.141592653589793;


class Cube {
private:
    double side;   // Довжина ребра
    string color;  // Колiр

public:
    // Конструктор за замовчуванням
    Cube() : side(1.0), color("Білий") {}

    // Конструктор з параметрами
    Cube(double s, string c) {
        setSide(s);
        setColor(c);
    }

    // Методи доступу (Setters/Getters)
    void setSide(double s) {
        this->side = (s > 0) ? s : 1.0;
    }

    void setColor(string c) {
        if (!c.empty()) this->color = c;
    }

    double getSide() const { return side; }
    string getColor() const { return color; }

    // Геометричнi розрахунки
    double area() const { return 6.0 * side * side; }
    double volume() const { return pow(side, 3); }
    double diagonal() const { return side * sqrt(3.0); }
    double sphereVol() const { return (PI * pow(side, 3)) / 6.0; }

    void display() const {
        cout << "\n--- ПАРАМЕТРИ КУБА ---" << endl;
        cout << "Колiр:     " << color << endl;
        cout << "Сторона:   " << side << endl;
        cout << "Площа:     " << area() << endl;
        cout << "Об'єм:     " << volume() << endl;
        cout << "Дiагональ: " << diagonal() << endl;
        cout << "Об'єм впис. сфери: " << sphereVol() << endl;
        cout << "-----------------------" << endl;
    }
};


class Multiset {
private:
    unsigned int* counts; // Масив лiчильникiв (динамiчний)
    unsigned int low;     // Початок дiапазону
    unsigned int high;    // Кiнець дiапазону
    unsigned int size;    // Розмiр масиву
    int state;            // Стан (0-OK, 1-Mem, 2-Range)
    static int totalObjs; // Статичне поле (лiчильник об'єктiв)

public:
    // Конструктор
    Multiset(unsigned int start = 0, unsigned int end = 100) : low(start), high(end) {
        if (high <= low) {
            size = 0;
            counts = nullptr;
            state = 2;
        }
        else {
            size = high - low;
            counts = new(nothrow) unsigned int[size];
            if (!counts) {
                state = 1;
            }
            else {
                state = 0;
                for (unsigned int i = 0; i < size; i++) counts[i] = 0;
            }
        }
        totalObjs++;
    }

    // Конструктор копiювання (глибоке копiювання для динамiчної пам'ятi)
    Multiset(const Multiset& other) {
        low = other.low;
        high = other.high;
        size = other.size;
        state = other.state;
        counts = new unsigned int[size];
        for (unsigned int i = 0; i < size; i++) counts[i] = other.counts[i];
        totalObjs++;
    }

    // Оператор присвоєння
    Multiset& operator=(const Multiset& other) {
        if (this != &other) {
            delete[] counts; // Видаляємо стару пам'ять
            low = other.low;
            high = other.high;
            size = other.size;
            state = other.state;
            counts = new unsigned int[size];
            for (unsigned int i = 0; i < size; i++) counts[i] = other.counts[i];
        }
        return *this;
    }

    // Деструктор
    ~Multiset() {
        delete[] counts;
        totalObjs--;
    }

    void setElement(unsigned int num, unsigned int val = 1) {
        if (num < low || num >= high) state = 2;
        else if (counts) counts[num - low] = val;
    }

    unsigned int getElement(unsigned int num) const {
        if (num < low || num >= high) return 0;
        return counts[num - low];
    }

    static int getObjectCount() { return totalObjs; }

    void printState() const {
        cout << "\n--- СТАН МУЛЬТИСЕТА ---" << endl;
        cout << "Дiапазон: [" << low << ", " << high << ")" << endl;
        cout << "Код стану: " << state << " (0-OK, 1-Пам'ять, 2-Межi)" << endl;
        cout << "Активних об'єктiв: " << totalObjs << endl;
    }
};

int Multiset::totalObjs = 0;


int main() {
    // Встановлюємо кодування UTF-8 (65001)
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    int choice;
    while (true) {
        cout << "\n********** ГОЛОВНЕ МЕНЮ **********" << endl;
        cout << "1. Тестування Куба (Завдання 1)" << endl;
        cout << "2. Тестування Мультисета (Завдання 2)" << endl;
        cout << "0. Вихiд" << endl;
        cout << "Ваш вибiр: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) {
            double s; string c;
            cout << "Введiть сторону: "; cin >> s;
            cout << "Введiть колiр: "; cin >> c;
            Cube myCube(s, c);
            myCube.display();
        }
        else if (choice == 2) {
            unsigned int start, end;
            cout << "Введiть дiапазон (start end): "; cin >> start >> end;
            Multiset mySet(start, end);

            while (true) {
                int act;
                cout << "\n--- МЕНЮ МУЛЬТИСЕТА ---" << endl;
                cout << "1. Додати значення числу\n2. Отримати кiлькiсть\n3. Стан пам'ятi\n0. Назад\nВибiр: ";
                cin >> act;
                if (act == 0) break;

                if (act == 1) {
                    unsigned int n, v;
                    cout << "Число та к-сть: "; cin >> n >> v;
                    mySet.setElement(n, v);
                }
                else if (act == 2) {
                    unsigned int n;
                    cout << "Яке число перевiрити? "; cin >> n;
                    cout << "Кiлькiсть: " << mySet.getElement(n) << endl;
                }
                else if (act == 3) {
                    mySet.printState();
                }
            }
        }
    }

    return 0;
}