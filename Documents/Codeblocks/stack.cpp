#include <iostream>
using namespace std;

#define MAX_SIZE 5

int stack[MAX_SIZE];
int top = -1;

void push(int value) {
    if (top == MAX_SIZE - 1) {
        cout << "Stack Overflow! Cannot push " << value << ".\n";
    } else {
        top++;
        stack[top] = value;
        cout << value << " pushed into the stack.\n";
    }
}

int pop() {
    if (top == -1) {
        cout << "Stack Underflow! The stack is empty.\n";
        return -1;
    } else {
        int value = stack[top];
        top--;
        cout << value << " popped from the stack.\n";
        return value;
    }
}

int peek() {
    if (top == -1) {
        cout << "Stack is empty! No top element.\n";
        return -1;
    } else {
        return stack[top];
    }
}

bool isEmpty() {
    return top == -1;
}

bool isFull() {
    return top == MAX_SIZE - 1;
}

int main() {
    push(10);
    push(20);
    push(30);
    push(40);
    push(50);

    push(60);

    cout << "Top element is: " << peek() << "\n";

    pop();
    pop();

    if (isEmpty()) {
        cout << "Stack is empty.\n";
    } else {
        cout << "Stack is not empty.\n";
    }

    if (isFull()) {
        cout << "Stack is full.\n";
    } else {
        cout << "Stack is not full.\n";
    }

    return 0;
}
