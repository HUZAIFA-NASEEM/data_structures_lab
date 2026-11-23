
#include <iostream>
#include <string>
using namespace std;
struct Medicine {
    string name;
    int medicineID, expiryDate;
    Medicine *left, *right;
    Medicine(string n, int id, int date) {
        name = n;
        medicineID = id;
        expiryDate = date;
        left = right = nullptr;
    }
};
class MedicineMinHeap {
    Medicine* heap[100];
    int size;
    void swapNodes(int a, int b) {
        Medicine* temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }
    void heapifyUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (heap[i]->expiryDate < heap[p]->expiryDate) {
                swapNodes(i, p);
                i = p;
            } else break;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int smallest = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;

            if (l < size && heap[l]->expiryDate < heap[smallest]->expiryDate)
                smallest = l;

            if (r < size && heap[r]->expiryDate < heap[smallest]->expiryDate)
                smallest = r;

            if (smallest == i) break;

            swapNodes(i, smallest);
            i = smallest;
        }
    }
public:
    MedicineMinHeap() {
        size = 0;
    }
    void insert(string name, int id, int date) {
        heap[size] = new Medicine(name, id, date);
        heapifyUp(size);
        size++;
    }
    void display() {
        cout << "\nMedicine Min Heap:\n";
        for (int i = 0; i < size; i++) {
            cout << "Medicine: " << heap[i]->name
                 << " ID: " << heap[i]->medicineID
                 << " Expiry Date: " << heap[i]->expiryDate << endl;
        }
    }
    void deleteNearestExpiry() {
        if (size == 0) return;
        cout << "\nDeleted Medicine: " << heap[0]->name
             << " Expiry Date: " << heap[0]->expiryDate << endl;
        delete heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (size > 0)
            heapifyDown(0);
    }
};
int main() {
    MedicineMinHeap medicines;
    medicines.insert("Panadol", 301, 20271215);
    medicines.insert("Brufen", 302, 20261130);
    medicines.insert("Augmentin", 303, 20280520);
    medicines.insert("Disprin", 304, 20261210);
    medicines.insert("Calpol", 305, 20270115);
    medicines.insert("Flagyl", 306, 20261125);
    cout << "Original Medicine Heap:";
    medicines.display();
    medicines.deleteNearestExpiry();
    cout << "\nUpdated Medicine Heap:";
    medicines.display();
    return 0;
}

