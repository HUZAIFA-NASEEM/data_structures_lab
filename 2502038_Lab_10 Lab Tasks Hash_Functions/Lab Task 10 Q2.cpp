
#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int bookID;
    string bookTitle;
    string authorName;
};

class HashTable {
private:
    Book table[10];
    bool occupied[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            occupied[i] = false;
        }
    }

    void insert(int id, string title, string author) {
        int index = id % 10;

        while (occupied[index]) {
            index = (index + 1) % 10;
        }

        table[index].bookID = id;
        table[index].bookTitle = title;
        table[index].authorName = author;

        occupied[index] = true;
    }

    void display() {
        cout << "\nFinal Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            cout << "Index " << i << ": ";

            if (occupied[i]) {
                cout << table[i].bookID << " "
                     << table[i].bookTitle << " "
                     << table[i].authorName;
            }
            else {
                cout << "Empty";
            }

            cout << endl;
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(301, "Data Structures", "Mark Allen");
    ht.insert(311, "C++ Programming", "Bjarne");
    ht.insert(321, "Database Systems", "Elmasri");
    ht.insert(305, "Computer Networks", "Tanenbaum");
    ht.insert(315, "Operating Systems", "Galvin");
    ht.insert(308, "Artificial Intelligence", "Russell");

    ht.display();

    return 0;
}

