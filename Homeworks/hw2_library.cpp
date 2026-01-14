#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Класс посетителя библиотеки
class Visitor {
    string surname;
    int id;
    int takenNow;
    int totalTaken;
public:
    Visitor() : surname(""), id(0), takenNow(0), totalTaken(0) {}
    Visitor(const string& s, int i) : surname(s), id(i), takenNow(0), totalTaken(0) {}

    int GetId() const { return id; }
    string GetSurname() const { return surname; }
    int GetTakenNow() const { return takenNow; }
    int GetTotalTaken() const { return totalTaken; }

    // Посетитель взял книгу
    void TakeBook() {
        takenNow++;
        totalTaken++;
    }

    // Посетитель вернул книгу
    void ReturnBook() {
        if (takenNow > 0) {
            takenNow--;
        }
    }

    void Print() const {
        cout << "Visitor: " << surname << " (id=" << id << ")";
        cout << ", on hands: " << takenNow << ", total taken: " << totalTaken << endl;
    }
};

// Класс книги
class Book {
    string title;
    string author;
    string genre;
    bool onHands;
    int visitorId;
public:
    Book() : title(""), author(""), genre(""), onHands(false), visitorId(0) {}
    Book(const string& t, const string& a, const string& g)
        : title(t), author(a), genre(g), onHands(false), visitorId(0) {}

    string GetTitle() const { return title; }
    string GetAuthor() const { return author; }
    string GetGenre() const { return genre; }
    bool IsOnHands() const { return onHands; }
    int GetVisitorId() const { return visitorId; }

    void GiveTo(int id) {
        onHands = true;
        visitorId = id;
    }

    void TakeBack() {
        onHands = false;
        visitorId = 0;
    }

    void Print() const {
        cout << "Book: " << title << " | " << author << " | " << genre;
        if (onHands) {
            cout << " | on hands (visitor id " << visitorId << ")";
        } else {
            cout << " | in library";
        }
        cout << endl;
    }
};

// Класс библиотеки
class Library {
    vector<Book> books;
    vector<Visitor> visitors;

    // Поиск посетителя по id
    Visitor* FindVisitor(int id) {
        for (size_t i = 0; i < visitors.size(); ++i) {
            if (visitors[i].GetId() == id) {
                return &visitors[i];
            }
        }
        return 0;
    }

    // Поиск книги по названию
    Book* FindBook(const string& title) {
        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].GetTitle() == title) {
                return &books[i];
            }
        }
        return 0;
    }
public:
    // Добавление книги
    void AddBook() {
        string title;
        string author;
        string genre;
        cout << "Title: ";
        getline(cin, title);
        cout << "Author: ";
        getline(cin, author);
        cout << "Genre: ";
        getline(cin, genre);
        books.push_back(Book(title, author, genre));
    }

    // Добавление посетителя
    void AddVisitor() {
        string surname;
        int id;
        cout << "Surname: ";
        getline(cin, surname);
        cout << "ID: ";
        cin >> id;
        cin.ignore();
        visitors.push_back(Visitor(surname, id));
    }

    // Показ всех книг
    void PrintBooks() const {
        for (size_t i = 0; i < books.size(); ++i) {
            books[i].Print();
        }
    }

    // Показ всех посетителей
    void PrintVisitors() const {
        for (size_t i = 0; i < visitors.size(); ++i) {
            visitors[i].Print();
        }
    }

    // Поиск по названию
    void SearchByTitle() const {
        string title;
        cout << "Title: ";
        getline(cin, title);
        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].GetTitle() == title) {
                books[i].Print();
            }
        }
    }

    // Поиск по автору
    void SearchByAuthor() const {
        string author;
        cout << "Author: ";
        getline(cin, author);
        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].GetAuthor() == author) {
                books[i].Print();
            }
        }
    }

    // Поиск по жанру
    void SearchByGenre() const {
        string genre;
        cout << "Genre: ";
        getline(cin, genre);
        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].GetGenre() == genre) {
                books[i].Print();
            }
        }
    }

    // Выдача книги
    void GiveBook() {
        string title;
        int id;
        cout << "Title: ";
        getline(cin, title);
        cout << "Visitor ID: ";
        cin >> id;
        cin.ignore();

        Book* book = FindBook(title);
        Visitor* visitor = FindVisitor(id);
        if (!book || !visitor) {
            cout << "Book or visitor not found." << endl;
            return;
        }
        if (book->IsOnHands()) {
            cout << "Book is already on hands." << endl;
            return;
        }
        if (visitor->GetTakenNow() >= 3) {
            cout << "Visitor already has 3 books." << endl;
            return;
        }
        book->GiveTo(id);
        visitor->TakeBook();
        cout << "Book issued." << endl;
    }

    // Возврат книги
    void ReturnBook() {
        string title;
        cout << "Title: ";
        getline(cin, title);
        Book* book = FindBook(title);
        if (!book) {
            cout << "Book not found." << endl;
            return;
        }
        if (!book->IsOnHands()) {
            cout << "Book is already in library." << endl;
            return;
        }
        Visitor* visitor = FindVisitor(book->GetVisitorId());
        if (visitor) {
            visitor->ReturnBook();
        }
        book->TakeBack();
        cout << "Book returned." << endl;
    }

    // Самый частый посетитель
    void MostFrequentVisitor() const {
        if (visitors.empty()) {
            cout << "No visitors." << endl;
            return;
        }
        const Visitor* best = &visitors[0];
        for (size_t i = 1; i < visitors.size(); ++i) {
            if (visitors[i].GetTotalTaken() > best->GetTotalTaken()) {
                best = &visitors[i];
            }
        }
        cout << "Most frequent visitor:" << endl;
        best->Print();
    }
};

int main() {
    Library library;
    int choice = -1;

    // Простое меню
    while (choice != 0) {
        cout << "\n1 - Add book\n2 - Add visitor\n3 - Show books\n4 - Show visitors\n";
        cout << "5 - Search by title\n6 - Search by author\n7 - Search by genre\n";
        cout << "8 - Give book\n9 - Return book\n10 - Most frequent visitor\n0 - Exit\n";
        cout << "Choose: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                library.AddBook();
                break;
            case 2:
                library.AddVisitor();
                break;
            case 3:
                library.PrintBooks();
                break;
            case 4:
                library.PrintVisitors();
                break;
            case 5:
                library.SearchByTitle();
                break;
            case 6:
                library.SearchByAuthor();
                break;
            case 7:
                library.SearchByGenre();
                break;
            case 8:
                library.GiveBook();
                break;
            case 9:
                library.ReturnBook();
                break;
            case 10:
                library.MostFrequentVisitor();
                break;
            case 0:
                break;
            default:
                cout << "Unknown option." << endl;
                break;
        }
    }

    return 0;
}
