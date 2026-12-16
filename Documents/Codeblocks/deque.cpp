#include <iostream>
#define MAX_SIZE 5
using namespace std;

class Queue {
private:
    int arr[MAX_SIZE];
    int front;
    int rear;
    int count;

public:
    Queue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue Overflow! Cannot enqueue " << value << ".\n";
        } else {
            rear = (rear + 1) % MAX_SIZE;
            arr[rear] = value;
            count++;
            cout << value << " enqueued to the queue.\n";
        }
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow! Cannot dequeue.\n";
            return -1;
        } else {
            int value = arr[front];
            front = (front + 1) % MAX_SIZE;
            count--;
            cout << value << " dequeued from the queue.\n";
            return value;
        }
    }

    int peek() {
        if (isEmpty()) {
            cout << "Queue is empty! No front element.\n";
            return -1;
        } else {
            return arr[front];
        }
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == MAX_SIZE;
    }
};

int main() {
    Queue queue;

    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    queue.enqueue(40);
    queue.enqueue(50);

    queue.enqueue(60);

    cout << "Front element is: " << queue.peek() << "\n";

    queue.dequeue();
    queue.dequeue();

    if (queue.isEmpty()) {
        cout << "Queue is empty.\n";
    } else {
        cout << "Queue is not empty.\n";
    }

    if (queue.isFull()) {
        cout << "Queue is full.\n";
    } else {
        cout << "Queue is not full.\n";
    }

    return 0;
}

