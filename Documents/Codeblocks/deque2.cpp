#include <iostream>
#define MAX_SIZE 5
using namespace std;

class Deque {
private:
    int arr[MAX_SIZE];
    int front;
    int rear;
    int count;

public:

    Deque() {
        front = -1;
        rear = -1;
        count = 0;
    }

    void insertFront(int value) {
        if (isFull()) {
            cout << "Deque Overflow! Cannot insert " << value << " at the front.\n";
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        } else {
            front = (front - 1 + MAX_SIZE) % MAX_SIZE;
        }
        arr[front] = value;
        count++;
        cout << value << " inserted at the front.\n";
    }

    void insertRear(int value) {
        if (isFull()) {
            cout << "Deque Overflow! Cannot insert " << value << " at the rear.\n";
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % MAX_SIZE;
        }
        arr[rear] = value;
        count++;
        cout << value << " inserted at the rear.\n";
    }

    int deleteFront() {
        if (isEmpty()) {
            cout << "Deque Underflow! Cannot delete from the front.\n";
            return -1;
        }

        int value = arr[front];
        if (front == rear) {
            front = rear = -1;
        } else {
            front = (front + 1) % MAX_SIZE;
        }
        count--;
        cout << value << " deleted from the front.\n";
        return value;
    }

    int deleteRear() {
        if (isEmpty()) {
            cout << "Deque Underflow! Cannot delete from the rear.\n";
            return -1;
        }

        int value = arr[rear];
        if (front == rear) {
            front = rear = -1;
        } else {
            rear = (rear - 1 + MAX_SIZE) % MAX_SIZE;
        }
        count--;
        cout << value << " deleted from the rear.\n";
        return value;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == MAX_SIZE;
    }

    int getFront() {
        if (isEmpty()) {
            cout << "Deque is empty! No front element.\n";
            return -1;
        }
        return arr[front];
    }

    int getRear() {
        if (isEmpty()) {
            cout << "Deque is empty! No rear element.\n";
            return -1;
        }
        return arr[rear];
    }
};

int main() {
    Deque deque;

    deque.insertRear(10);
    deque.insertRear(20);
    deque.insertFront(5);
    deque.insertFront(2);

    cout << "Front element: " << deque.getFront() << "\n";
    cout << "Rear element: " << deque.getRear() << "\n";

    deque.deleteFront();
    deque.deleteRear();

    cout << "Front element: " << deque.getFront() << "\n";
    cout << "Rear element: " << deque.getRear() << "\n";

    return 0;
}

