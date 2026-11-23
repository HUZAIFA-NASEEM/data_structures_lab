//task 2
#include <iostream>
#include <string>
using namespace std;
struct Patient {
    string name;
    int patientID, priority;
    Patient *left, *right;
    Patient(string n, int id, int p) {
        name = n;
        patientID = id;
        priority = p;
        left = right = nullptr;
    }
};
class PatientMaxHeap {
    Patient* heap[100];
    int size;
    void swapNodes(int a, int b) {
        Patient* temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }
    void heapifyUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;

            if (heap[i]->priority > heap[p]->priority) {
                swapNodes(i, p);
                i = p;
            } else break;
        }
    }
    void heapifyDown(int i) {
        while (true) {
            int largest = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;

            if (l < size && heap[l]->priority > heap[largest]->priority)
                largest = l;

            if (r < size && heap[r]->priority > heap[largest]->priority)
                largest = r;

            if (largest == i) break;

            swapNodes(i, largest);
            i = largest;
        }
    }
public:
    PatientMaxHeap() {
        size = 0;
    }
    void insert(string name, int id, int priority) {
        heap[size] = new Patient(name, id, priority);
        heapifyUp(size);
        size++;
    }
    void display() {
        cout << "\nPatient Heap:\n";
        for (int i = 0; i < size; i++) {
            cout << heap[i]->name
                 << " ID: " << heap[i]->patientID
                 << " Priority: " << heap[i]->priority << endl;
        }
    }
    void highestPriority() {
        if (size > 0) {
            cout << "\nHighest Priority Patient: "
                 << heap[0]->name
                 << " Priority: " << heap[0]->priority << endl;
        }
    }
    void deleteHighest() {
        if (size == 0) return;
        cout << "\nTreated Patient: " << heap[0]->name << endl;
        delete heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (size > 0)
            heapifyDown(0);
    }
};
int main() {
    PatientMaxHeap patients;
    patients.insert("Ali", 201, 5);
    patients.insert("Ahmed", 202, 9);
    patients.insert("Sara", 203, 7);
    patients.insert("Ayesha", 204, 10);
    patients.insert("Usman", 205, 6);
    patients.insert("Fatima", 206, 8);
    cout << "All Patients:";
    patients.display();
    patients.highestPriority();
    patients.deleteHighest();
    cout << "\nUpdated Patient Heap:";
    patients.display();
    patients.highestPriority();
    return 0;
}

