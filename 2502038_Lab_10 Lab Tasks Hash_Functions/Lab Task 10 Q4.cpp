
#include <iostream>
#include <string>
using namespace std;

class Order {
public:
    int orderID;
    string customerName;
    string productName;
};

class HashTable {
private:
    Order table[10];
    bool occupied[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            occupied[i] = false;
        }
    }

    void insert(int id, string customer, string product) {
        int index = id % 10;

        while (occupied[index]) {
            index = (index + 1) % 10;
        }

        table[index].orderID = id;
        table[index].customerName = customer;
        table[index].productName = product;

        occupied[index] = true;
    }

    void display() {
        cout << "\nFinal Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            cout << "Index " << i << ": ";

            if (occupied[i]) {
                cout << table[i].orderID << " "
                     << table[i].customerName << " "
                     << table[i].productName;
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

    ht.insert(501, "Ali", "Laptop");
    ht.insert(511, "Ahmed", "Mobile");
    ht.insert(521, "Sara", "Headphones");
    ht.insert(506, "Bilal", "Keyboard");
    ht.insert(516, "Ayesha", "Mouse");
    ht.insert(526, "Hassan", "Monitor");
    ht.insert(508, "Fatima", "Printer");
    ht.insert(518, "Usman", "Tablet");

    ht.display();

    return 0;
}

