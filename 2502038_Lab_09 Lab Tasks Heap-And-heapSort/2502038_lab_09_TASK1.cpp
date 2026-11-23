//task 1
#include <iostream>
#include <string>
using namespace std;
struct Student {
    string name;
    int rollNo, marks;
    Student *left, *right;
    Student(string n, int r, int m) {
        name = n;
        rollNo = r;
        marks = m;
        left = right = nullptr;
    }
};
class StudentMaxHeap {
    Student* heap[100];
    int size;
    void swapNodes(int a, int b) {
        Student* temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }
    void heapifyUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (heap[i]->marks > heap[p]->marks) {
                swapNodes(i, p);
                i = p;
            } else break;
        }
    }
    void heapifyDown(int i) {
        int largest;
        while (true) {
            largest = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            if (l < size && heap[l]->marks > heap[largest]->marks)
                largest = l;
            if (r < size && heap[r]->marks > heap[largest]->marks)
                largest = r;
            if (largest == i) break;
            swapNodes(i, largest);
            i = largest;
        }
    }
public:
    StudentMaxHeap() {
        size = 0;
    }
    void insert(string name, int roll, int marks) {
        heap[size] = new Student(name, roll, marks);
        heapifyUp(size);
        size++;
    }
    void display() {
        cout << "\nStudent Heap:\n";
        for (int i = 0; i < size; i++) {
            cout << heap[i]->name << " Roll: "
                 << heap[i]->rollNo << " Marks: "
                 << heap[i]->marks << endl;
        }
    }
    void deleteHighest() {
        if (size == 0) return;
        cout << "\nDeleted Student: " << heap[0]->name
             << " Marks: " << heap[0]->marks << endl;
        delete heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (size > 0)
            heapifyDown(0);
    }
};
int main() {
    StudentMaxHeap students;
    students.insert("Ali", 101, 85);
    students.insert("Ahmed", 102, 92);
    students.insert("Sara", 103, 78);
    students.insert("Ayesha", 104, 96);
    students.insert("Usman", 105, 88);
    students.insert("Fatima", 106, 90);
    cout << "Original Max Heap:";
    students.display();
    students.deleteHighest();
    cout << "\nUpdated Max Heap:";
    students.display();
    return 0;
}
