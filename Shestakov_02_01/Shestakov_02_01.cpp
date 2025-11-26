#include <iostream>
#include <string>
#include <conio.h>

using namespace std;

class Book {
public:
    string genre;
    string author;
    int publicationYear;
    double price;

    Book(string g = "", string a = "", int year = 0, double p = 0.0) : genre(g), author(a), publicationYear(year), price(p) {}

    bool operator<(const Book& other) const {
        if (publicationYear != other.publicationYear) {
            return publicationYear < other.publicationYear;
        }
        return author < other.author;
    }

    bool operator>(const Book& other) const {
        if (publicationYear != other.publicationYear) {
            return publicationYear > other.publicationYear;
        }
        return author > other.author;
    }

    void display() const {
        cout << "Жанр: " << genre << ", Автор: " << author << ", Год издания: " << publicationYear << ", Цена: " << price << endl;
    }
};

void addNewBook(Book*& books, int& count) {
    string genre, author;
    int year;
    double price;

    cout << "Введите жанр книги: ";
    getline(cin, genre);

    cout << "Введите автора книги: ";
    getline(cin, author);

    cout << "Введите год издания книги: ";
    while (!(cin >> year)) {
        cout << "Некорректный ввод. Пожалуйста, введите число для года издания: ";
    }

    cout << "Введите цену книги: ";
    while (!(cin >> price)) {
        cout << "Некорректный ввод. Пожалуйста, введите число для цены: ";
    }

    Book* newBooks = new Book[count + 1];
    for (int i = 0; i < count; ++i) {
        newBooks[i] = books[i];
    }
    newBooks[count] = Book(genre, author, year, price);

    delete[] books;
    books = newBooks;
    count++;

    cout << "Книга успешно добавлена в память." << endl;
}

void displayAllBooks(Book* books, int count) {
    if (count == 0 || books == nullptr) {
        cout << "Список книг пуст." << endl;
        return;
    }
    cout << "\n--- Список всех книг ---" << endl;
    for (int i = 0; i < count; ++i) {
        books[i].display();
    }
    cout << "-----------------------\n" << endl;
}

void bubbleSortAscending(Book* books, int count) {
    if (count <= 1 || books == nullptr) {
        return;
    }
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - 1 - i; ++j) {
            if (books[j] > books[j + 1]) {
                swap(books[j], books[j + 1]);
            }
        }
    }
}

void bubbleSortDescending(Book* books, int count) {
    if (count <= 1 || books == nullptr) {
        return;
    }
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - 1 - i; ++j) {
            if (books[j] < books[j + 1]) {
                swap(books[j], books[j + 1]);
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "RU");

    Book* library = nullptr;
    int bookCount = 0;
    int choice;

    while (true) {
        cout << "Выберите действие:" << endl;
        cout << "1. Добавить новую книгу" << endl;
        cout << "2. Посмотреть все книги" << endl;
        cout << "3. Отсортировать книги по возрастанию" << endl;
        cout << "4. Отсортировать книги по убыванию" << endl;
        cout << "5. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addNewBook(library, bookCount);
            cout << "Нажмите любую клавишу что бы продолжить...";
            _getch();
            system("cls");
            break;
        case 2:
            displayAllBooks(library, bookCount);
            cout << "Нажмите любую клавишу что бы продолжить...";
            _getch();
            system("cls");
            break;
        case 3:
            if (bookCount > 0) {
                bubbleSortAscending(library, bookCount);
                cout << "Книги отсортированы по возрастанию." << endl;
                displayAllBooks(library, bookCount);
            }
            else {
                cout << "Нет книг для сортировки." << endl;
            }
            cout << "Нажмите любую клавишу что бы продолжить...";
            _getch();
            system("cls");
            break;
        case 4:
            if (bookCount > 0) {
                bubbleSortDescending(library, bookCount);
                cout << "Книги отсортированы по убыванию." << endl;
                displayAllBooks(library, bookCount);
            }
            else {
                cout << "Нет книг для сортировки." << endl;
            }
            cout << "Нажмите любую клавишу что бы продолжить...";
            _getch();
            system("cls");
            break;
        case 5:
            system("exit");
            cout << "Выход из программы." << endl;
            delete[] library;
            return 0;
        default:
            cout << "Неверный выбор. Попробуйте снова." << endl;
            system("cls");
        }
    }
}