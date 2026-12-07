
#include <iostream>
#include <string>
using namespace std;
const int SIZE = 10;
class Employee {
public:
    int id;
    string name;
    double salary;
    Employee* next;
    Employee(int i, string n, double s) {
        id = i;
        name = n;
        salary = s;
        next = NULL;
    }
};
class EmployeeHashTable {
private:
    Employee* table[SIZE];
    int hashFunction(int id) {
        return id % SIZE;
    }
public:
    EmployeeHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }
    void insert(int id, string name, double salary) {
        int index = hashFunction(id);
        Employee* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "Employee already exists!\n";
                return;
            }
            current = current->next;
        }
        Employee* newEmployee = new Employee(id, name, salary);
        newEmployee->next = table[index];
        table[index] = newEmployee;

        cout << "Employee inserted successfully!\n";
    }
    void search(int id) {
        int index = hashFunction(id);
        Employee* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                cout << "Employee Found!\n";
                cout << "ID: " << current->id << endl;
                cout << "Name: " << current->name << endl;
                cout << "Salary: " << current->salary << endl;
                return;
            }
            current = current->next;
        }
        cout << "Employee not found!\n";
    }
    void deleteEmployee(int id) {
        int index = hashFunction(id);
        Employee* current = table[index];
        Employee* previous = NULL;

        while (current != NULL) {
            if (current->id == id) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;
                delete current;
                cout << "Employee deleted successfully!\n";
                return;
            }
           previous = current;
            current = current->next;
        }
        cout << "Employee not found!\n";
    }
    void update(int id, string newName, double newSalary) {
        int index = hashFunction(id);
        Employee* current = table[index];
        while (current != NULL) {
            if (current->id == id) {
                current->name = newName;
                current->salary = newSalary;
                cout << "Employee updated successfully!\n";
                return;
            }
            current = current->next;
        }
        cout << "Employee not found!\n";
    }
    void display() {
        cout << "\n----- EMPLOYEE HASH TABLE -----\n";
        for (int i = 0; i < SIZE; i++) {
            Employee* current = table[i];
            cout << "Index " << i << ": ";
            while (current != NULL) {
                cout << "[" << current->id << ", "
                     << current->name << ", "
                     << current->salary << "] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }
    ~EmployeeHashTable() {
        for (int i = 0; i < SIZE; i++) {
            Employee* current = table[i];
            while (current != NULL) {
                Employee* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};
int main() {
    EmployeeHashTable company;
    company.insert(301, "Ali", 50000);
    company.insert(311, "Ahmed", 60000);
    company.insert(321, "Usman", 55000);
    company.insert(302, "Hassan", 70000);
    company.insert(312, "Bilal", 65000);
    company.insert(322, "Zain", 75000);
    company.display();
    cout << "\n--- SEARCH EMPLOYEE ---\n";
    company.search(311);
    cout << "\n--- UPDATE EMPLOYEE ---\n";
    company.update(311, "Ahmed Khan", 80000);
    company.display();
    cout << "\n--- DELETE EMPLOYEE ---\n";
    company.deleteEmployee(321);
    company.display();
    cout << "\n--- INSERT EMPLOYEE ---\n";
    company.insert(331, "Hamza", 90000);
    company.display();

    return 0;
}

