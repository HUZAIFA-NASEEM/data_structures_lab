//task 1
#include <iostream>
#include <string>
using namespace std;
const int SIZE = 10;
class Student {
public:
    int id;
    string name;
    string department;
    Student* next;
    Student(int i, string n, string d) {
        id = i;
        name = n;
        department = d;
        next = NULL;
    }
};
class StudentHashTable {
private:
    Student* table[SIZE];
    int hashFunction(int id) {
        return id % SIZE;
    }
public:
    StudentHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }
    void insert(int id, string name, string dept) {
        int index = hashFunction(id);
        Student* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "Student ID already exists!\n";
                return;
            }
            current = current->next;
        }
        Student* newStudent = new Student(id, name, dept);
        newStudent->next = table[index];
        table[index] = newStudent;
        cout << "Student inserted successfully!\n";
    }
    void search(int id) {
        int index = hashFunction(id);
        Student* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "Student Found!\n";
                cout << "ID: " << current->id << endl;
                cout << "Name: " << current->name << endl;
                cout << "Department: " << current->department << endl;
                return;
            }
            current = current->next;
        }
        cout << "Student not found!\n";
    }
    void deleteStudent(int id) {
        int index = hashFunction(id);
        Student* current = table[index];
        Student* previous = NULL;
        while (current != NULL) {
            if (current->id == id) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;
                delete current;
                cout << "Student deleted successfully!\n";
                return;
            }
           previous = current;
            current = current->next;
        }
        cout << "Student not found!\n";
    }
    void update(int id, string newName, string newDept) {
        int index = hashFunction(id);
        Student* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                current->name = newName;
                current->department = newDept;
                cout << "Student updated successfully!\n";
                return;
            }
            current = current->next;
        }
        cout << "Student not found!\n";
    }
    void display() {
        int total;
        cout << "\n----- STUDENT HASH TABLE -----\n";
        for (int i = 0; i < SIZE; i++) {
            Student* current = table[i];
            total = 0;
            cout << "Index " << i << ": ";
            while (current != NULL) {
                cout << "[" << current->id << ", "
                     << current->name << ", "
                     << current->department << "] -> ";

                total++;
                current = current->next;
            }
            cout << "NULL";
            cout << " | Total Students: " << total << endl;
        }
    }
    ~StudentHashTable() {
        for (int i = 0; i < SIZE; i++) {
            Student* current = table[i];

            while (current != NULL) {
                Student* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};
int main() {
    StudentHashTable students;
    students.insert(105, "Ali", "CS");
    students.insert(115, "Ahmed", "SE");
    students.insert(125, "Usman", "AI");
    students.insert(135, "Hassan", "IT");
    students.insert(106, "Bilal", "CS");
    students.insert(116, "Zain", "SE");
    students.insert(126, "Hamza", "AI");
    students.display();
    cout << "\n--- SEARCH OPERATION ---\n";
    students.search(115);
    cout << "\n--- UPDATE OPERATION ---\n";
    students.update(115, "Ahmed Updated", "AI");
    students.display();
    cout << "\n--- DELETE OPERATION ---\n";
    students.deleteStudent(125);
    students.display();
    cout << "\n--- INSERT NEW STUDENT ---\n";
    students.insert(145, "Usama", "CS");
    students.display();

    return 0;
}

