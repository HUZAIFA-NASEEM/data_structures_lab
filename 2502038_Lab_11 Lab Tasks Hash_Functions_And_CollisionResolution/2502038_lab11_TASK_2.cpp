
#include <iostream>
#include <string>
using namespace std;
const int SIZE = 10;
class Book {
public:
    int id;
    string title;
    string author;
    Book* next;
    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        next = NULL;
    }
};
class BookHashTable {
private:
    Book* table[SIZE];
    int hashFunction(int id) {
        return id % SIZE;
    }
public:
    BookHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }
   void insert(int id, string title, string author) {
        int index = hashFunction(id);
        Book* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "Book already exists!\n";
                return;
            }
            current = current->next;
        }
        Book* newBook = new Book(id, title, author);
        newBook->next = table[index];
        table[index] = newBook;
        cout << "Book inserted successfully!\n";
    }
    void search(int id) {
        int index = hashFunction(id);
        Book* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "Book Found!\n";
                cout << "Book ID: " << current->id << endl;
                cout << "Title: " << current->title << endl;
                cout << "Author: " << current->author << endl;
                return;
            }
            current = current->next;
        }
        cout << "Book not found!\n";
    }
    void deleteBook(int id) {
        int index = hashFunction(id);
        Book* current = table[index];
        Book* previous = NULL;
        while (current != NULL) {
            if (current->id == id) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                cout << "Book deleted successfully!\n";
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Book not found!\n";
    }
    void update(int id, string newTitle, string newAuthor) {
        int index = hashFunction(id);
        Book* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                current->title = newTitle;
                current->author = newAuthor;
                cout << "Book updated successfully!\n";
                return;
            }
            current = current->next;
        }
        cout << "Book not found!\n";
    }
    void display() {
        cout << "\n----- BOOK HASH TABLE -----\n";
        for (int i = 0; i < SIZE; i++) {
            Book* current = table[i];
            cout << "Index " << i << ": ";
            while (current != NULL) {
                cout << "[" << current->id << ", "
                     << current->title << ", "
                     << current->author << "] -> ";

                current = current->next;
            }

            cout << "NULL\n";
        }
    }
    ~BookHashTable() {
        for (int i = 0; i < SIZE; i++) {
            Book* current = table[i];

            while (current != NULL) {
                Book* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};
int main() {
    BookHashTable library;
    library.insert(201, "C++ Basics", "Ali");
    library.insert(211, "Data Structures", "Ahmed");
    library.insert(221, "Algorithms", "Usman");
    library.insert(202, "Computer Networks", "Hassan");
    library.insert(212, "Operating Systems", "Bilal");
    library.insert(222, "Artificial Intelligence", "Zain");
    library.insert(203, "Database Systems", "Hamza");
    library.display();
    cout << "\n--- SEARCH BOOK ---\n";
    library.search(211);
    cout << "\n--- UPDATE BOOK ---\n";
    library.update(211, "Advanced Data Structures", "Ahmed Khan");
    library.display();
    cout << "\n--- DELETE BOOK ---\n";
    library.deleteBook(221);
    library.display();
    cout << "\n--- INSERT NEW BOOK ---\n";
    library.insert(213, "Python Programming", "Usama");
    library.display();

    return 0;
}

