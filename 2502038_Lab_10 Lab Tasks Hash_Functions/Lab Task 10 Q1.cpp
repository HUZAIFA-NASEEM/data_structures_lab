
#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int patientID;
    string patientName;
    string disease;
};

class HashTable {
private:
    Patient table[10];
    bool occupied[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            occupied[i] = false;
        }
    }

    void insert(int id, string name, string disease) {
        int index = id % 10;

        while (occupied[index]) {
            index = (index + 1) % 10;
        }

        table[index].patientID = id;
        table[index].patientName = name;
        table[index].disease = disease;

        occupied[index] = true;
    }

    void display() {
        cout << "\nFinal Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            cout << "Index " << i << ": ";

            if (occupied[i]) {
                cout << table[i].patientID << " "
                     << table[i].patientName << " "
                     << table[i].disease;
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

    ht.insert(201, "Ahmed", "Fever");
    ht.insert(211, "Sara", "Flu");
    ht.insert(221, "Ali", "Diabetes");
    ht.insert(205, "Hassan", "Allergy");
    ht.insert(215, "Ayesha", "Asthma");
    ht.insert(208, "Bilal", "Fever");

    ht.display();

    return 0;
}

