#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Класс Student
class Student {
    string name;
    string surname;
    int age;
public:
    Student() : name(""), surname(""), age(0) {}
    Student(const string& n, const string& s, int a) : name(n), surname(s), age(a) {}

    // Печать данных
    void Print() const {
        cout << "Name: " << name << " Surname: " << surname << "\tAge: " << age << endl;
    }

    // Ввод данных
    void Input() {
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Surname: ";
        cin >> surname;
        cout << "Enter Age: ";
        cin >> age;
    }

    // Сохранение в файл
    void SaveFile(const string& fileName) const {
        ofstream file(fileName.c_str());
        if (!file) {
            cout << "Cannot open file for writing." << endl;
            return;
        }
        file << name << "\n" << surname << "\n" << age << "\n";
    }

    // Загрузка из файла
    void LoadFile(const string& fileName) {
        ifstream file(fileName.c_str());
        if (!file) {
            cout << "Cannot open file for reading." << endl;
            return;
        }
        getline(file, name);
        getline(file, surname);
        file >> age;
    }
};

int main() {
    // Пример работы
    Student obj1("Ivan", "Ivanov", 19);
    obj1.SaveFile("student.txt");

    Student obj2;
    obj2.LoadFile("student.txt");
    obj2.Print();

    return 0;
}
