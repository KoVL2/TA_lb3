#include <iostream>
#include <string>
#include <vector>
#include <Windows.h>
using namespace std;

struct Student {
    string name;
    int id;
};

class HashTable {
private:
    vector<Student> table;
    vector<bool> occupied;
    int size;

    int hashFunction(int key) {
        return key % size;
    }

public:
    HashTable(int s) : size(s) {
        table.resize(size);
        occupied.resize(size, false);
    }

    void insert(const Student& s) {
        int index = hashFunction(s.id);
        int startIndex = index;

        while (occupied[index]) {
            index = (index + 1) % size; // лінійне пробування
            if (index == startIndex) {
                cout << "Таблиця заповнена!" << endl;
                return;
            }
        }

        table[index] = s;
        occupied[index] = true;
        cout << "Додано: " << s.name << " (" << s.id << ")" << endl;
    }

    void search(int id) {
        int index = hashFunction(id);
        int startIndex = index;

        while (occupied[index]) {
            if (table[index].id == id) {
                cout << "Знайдено: " << table[index].name << " (" << table[index].id << ")" << endl;
                return;
            }
            index = (index + 1) % size;
            if (index == startIndex) break;
        }
        cout << "Студента з таким номером не знайдено." << endl;
    }

    void remove(int id) {
        int index = hashFunction(id);
        int startIndex = index;

        while (occupied[index]) {
            if (table[index].id == id) {
                occupied[index] = false;
                cout << "Видалено: " << table[index].name << endl;
                return;
            }
            index = (index + 1) % size;
            if (index == startIndex) break;
        }
        cout << "Студента не знайдено для видалення." << endl;
    }

    void display() {
        cout << "\nХеш-таблиця:" << endl;
        int number = 1; // початок з 1, а не з 0

        for (int i = 0; i < size; i++) {
            if (occupied[i]) {
                cout << number << ". " << table[i].name << " (" << table[i].id << ")" << endl;
                number++;
            }
        }

        if (number == 1) {
            cout << "[Таблиця порожня]" << endl;
        }

        cout << endl;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    HashTable table(25);

    // початкове заповнення
    vector<Student> group = {
        {"Косік Владислав Віталійович", 203001},
        {"Бондар Аліна Сергіївна", 203002},
        {"Петренко Артем Андрійович", 203003},
        {"Коваленко Марія Олегівна", 203004},
        {"Іванов Данило Євгенович", 203005},
        {"Шевченко Олександр Віталійович", 203006},
        {"Мельник Катерина Дмитрівна", 203007},
        {"Романюк Назар Володимирович", 203008},
        {"Кушнір Софія Петрівна", 203009},
        {"Савченко Дмитро Сергійович", 203010},
        {"Білик Владлена Романівна", 203011},
        {"Ткачук Іван Михайлович", 203012},
        {"Мороз Анна Валеріївна", 203013},
        {"Гончар Вікторія Олександрівна", 203014},
        {"Кравець Олексій Ігорович", 203015},
        {"Дудник Валерія Іванівна", 203016},
        {"Бойко Арсен Олегович", 203017},
        {"Козак Денис Максимович", 203018},
        {"Павленко Владислава Миколаївна", 203019},
        {"Лисенко Роман Олександрович", 203020},

    };

    for (auto& s : group)
        table.insert(s);

    int choice;
    do {
        cout << "\nМеню:\n";
        cout << "1. Переглянути таблицю\n";
        cout << "2. Знайти студента\n";
        cout << "3. Додати студента\n";
        cout << "4. Видалити студента\n";
        cout << "5. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        if (choice == 1) {
            table.display();
        }
        else if (choice == 2) {
            int id;
            cout << "Введіть номер залікової книжки: ";
            cin >> id;
            table.search(id);
        }
        else if (choice == 3) {
            Student s;
            cout << "Введіть ПІБ: ";
            cin.ignore();
            getline(cin, s.name);
            cout << "Введіть номер залікової книжки: ";
            cin >> s.id;
            table.insert(s);
        }
        else if (choice == 4) {
            int id;
            cout << "Введіть номер залікової книжки: ";
            cin >> id;
            table.remove(id);
        }
    } while (choice != 5);

    return 0;
}
