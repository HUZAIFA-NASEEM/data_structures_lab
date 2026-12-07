
#include <iostream>
#include <string>
using namespace std;
const int SIZE = 10;
class Patient {
public:
    int id;
    string name;
    int age;
    string doctor;
    Patient* next;
    Patient(int i, string n, int a, string d) {
        id = i;
        name = n;
        age = a;
        doctor = d;
        next = NULL;
    }
};
class HospitalHashTable {
private:
    Patient* table[SIZE];
    int hashFunction(int id) {
        return id % SIZE;
    }
public:
    HospitalHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }
    void insert(int id, string name, int age, string doctor) {
        int index = hashFunction(id);
        Patient* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "Patient already exists!\n";
                return;
            }
            current = current->next;
        }
        Patient* newPatient =
            new Patient(id, name, age, doctor);
       newPatient->next = table[index];
        table[index] = newPatient;
        cout << "Patient inserted successfully!\n";
    }
    void search(int id) {
        int index = hashFunction(id);
        Patient* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "\nPatient Found!\n";
                cout << "Patient ID: " << current->id << endl;
                cout << "Name: " << current->name << endl;
                cout << "Age: " << current->age << endl;
                cout << "Doctor: " << current->doctor << endl;
                return;
            }
           current = current->next;
        }
        cout << "Patient not found!\n";
    }
    void deletePatient(int id) {
        int index = hashFunction(id);
        Patient* current = table[index];
        Patient* previous = NULL;
        while (current != NULL) {
            if (current->id == id) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;
                delete current;
                cout << "Patient deleted successfully!\n";
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Patient not found!\n";
    }
    void update(int id, string newName,
                int newAge, string newDoctor) {
        int index = hashFunction(id);
        Patient* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                current->name = newName;
                current->age = newAge;
                current->doctor = newDoctor;
                cout << "Patient updated successfully!\n";
                return;
            }
            current = current->next;
        }
        cout << "Patient not found!\n";
    }
    void display() {
        cout << "\n----- HOSPITAL PATIENT HASH TABLE -----\n";
        for (int i = 0; i < SIZE; i++) {
            Patient* current = table[i];
            cout << "Index " << i << ": ";
            while (current != NULL) {
                cout << "[ID: " << current->id
                     << ", Name: " << current->name
                     << ", Age: " << current->age
                     << ", Doctor: " << current->doctor
                     << "] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }
    ~HospitalHashTable() {
        for (int i = 0; i < SIZE; i++) {
            Patient* current = table[i];
            while (current != NULL) {
                Patient* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};
int main() {
    HospitalHashTable hospital;
    hospital.insert(401, "Ali", 25, "Dr. Ahmed");
    hospital.insert(411, "Usman", 30, "Dr. Bilal");
    hospital.insert(421, "Hassan", 40, "Dr. Zain");
    hospital.insert(402, "Ahmed", 35, "Dr. Ali");
    hospital.insert(412, "Hamza", 28, "Dr. Usman");
    hospital.insert(422, "Bilal", 45, "Dr. Hassan");
    hospital.insert(403, "Zain", 22, "Dr. Hamza");
    hospital.display();
    cout << "\n--- SEARCH PATIENT ---\n";
    hospital.search(411);
    cout << "\n--- UPDATE PATIENT ---\n";
    hospital.update(411, "Usman Khan", 31, "Dr. Ahmed");
    hospital.display();
    cout << "\n--- DELETE PATIENT ---\n";
    hospital.deletePatient(421);
    hospital.display();
    cout << "\n--- INSERT NEW PATIENT ---\n";
    hospital.insert(413, "Kashif", 27, "Dr. Bilal");
    hospital.display();

    return 0;
}

