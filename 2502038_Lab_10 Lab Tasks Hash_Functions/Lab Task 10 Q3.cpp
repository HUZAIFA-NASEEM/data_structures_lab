
#include <iostream>
#include <string>
using namespace std;

class Registration {
public:
    int registrationID;
    string studentName;
    string courseCode;
};

class HashTable {
private:
    Registration table[10];
    bool occupied[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            occupied[i] = false;
        }
    }

    void insert(int id, string name, string course) {
        int index = id % 10;

        while (occupied[index]) {
            index = (index + 1) % 10;
        }

        table[index].registrationID = id;
        table[index].studentName = name;
        table[index].courseCode = course;

        occupied[index] = true;
    }

    void display() {
        cout << "\nFinal Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            cout << "Index " << i << ": ";

            if (occupied[i]) {
                cout << table[i].registrationID << " "
                     << table[i].studentName << " "
                     << table[i].courseCode;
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

    ht.insert(401, "Usman", "CS101");
    ht.insert(411, "Fatima", "AI201");
    ht.insert(421, "Hamza", "SE301");
    ht.insert(406, "Zain", "CS102");
    ht.insert(416, "Maryam", "AI202");
    ht.insert(426, "Hassan", "SE302");
    ht.insert(408, "Ayesha", "CS103");

    ht.display();

    return 0;
}

