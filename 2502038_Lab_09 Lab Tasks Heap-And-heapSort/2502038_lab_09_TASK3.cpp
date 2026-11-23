
#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct Order {
    int orderID;
    string customerName;
    double amount;
    Order *left, *right;

    Order(int id, string name, double a) {
        orderID = id;
        customerName = name;
        amount = a;
        left = right = nullptr;
    }
};
class OrderMaxHeap {
    Order* heap[100];
    int size;

    void swapNodes(int a, int b) {
        Order* temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }
    void heapifyUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;

            if (heap[i]->amount > heap[p]->amount) {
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

            if (l < size && heap[l]->amount > heap[largest]->amount)
                largest = l;

            if (r < size && heap[r]->amount > heap[largest]->amount)
                largest = r;

            if (largest == i) break;

            swapNodes(i, largest);
            i = largest;
        }
    }
public:
    OrderMaxHeap() {
        size = 0;
    }
    void insert(int id, string name, double amount) {
        heap[size] = new Order(id, name, amount);
        heapifyUp(size);
        size++;
    }
    void display() {
        cout << "\nOrder Max Heap:\n";

        for (int i = 0; i < size; i++) {
            cout << "Order ID: " << heap[i]->orderID
                 << " Customer: " << heap[i]->customerName
                 << " Amount: " << heap[i]->amount << endl;
        }
    }
    vector<double> heapSort() {
        vector<double> deletedAmounts;
        while (size > 0) {
            deletedAmounts.push_back(heap[0]->amount);
            delete heap[0];
            heap[0] = heap[size - 1];
            size--;
            if (size > 0)
                heapifyDown(0);
        }
        return deletedAmounts;
    }
};
int main() {
    OrderMaxHeap orders;
    orders.insert(1, "Ali", 2500);
    orders.insert(2, "Ahmed", 4500);
    orders.insert(3, "Sara", 1200);
    orders.insert(4, "Ayesha", 6000);
    orders.insert(5, "Usman", 3500);
    orders.insert(6, "Fatima", 1800);
    cout << "Original Order Heap:";
    orders.display();
    vector<double> result = orders.heapSort();
    cout << "\nOrder Amounts in Ascending Order:\n";
    for (int i = result.size() - 1; i >= 0; i--) {
        cout << result[i] << " ";
    }
    cout << endl;
    return 0;
}

