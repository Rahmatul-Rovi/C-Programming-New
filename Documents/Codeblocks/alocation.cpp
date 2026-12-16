#include <iostream>
#include <queue>
#include <unordered_set>
using namespace std;

// Function to implement FIFO and return number of page faults
int fifoPageFaults(int pages[], int n, int capacity) {
    unordered_set<int> memory;        // To check quickly if a page is in memory
    queue<int> indexQueue;            // To maintain the FIFO order
    int pageFaults = 0;

    for (int i = 0; i < n; i++) {
        int currentPage = pages[i];

        // If page is not present in memory
        if (memory.find(currentPage) == memory.end()) {
            // If memory is full, remove the oldest page
            if (memory.size() == capacity) {
                int oldestPage = indexQueue.front();
                indexQueue.pop();
                memory.erase(oldestPage);
            }

            // Insert the current page
            memory.insert(currentPage);
            indexQueue.push(currentPage);
            pageFaults++;
        }
        // If page is already present, do nothing
    }

    return pageFaults;
}

int main() {
    int pages[] = {3, 2, 1, 0, 3, 2, 4, 3, 2, 1, 0, 4, 3};
    int n = sizeof(pages) / sizeof(pages[0]);

    int capacity = 3;
    int faultsWith3 = fifoPageFaults(pages, n, capacity);
    cout << "Page Faults with capacity 3: " << faultsWith3 << endl;

    int increasedCapacity = 7;  // capacity increased by 4
    int faultsWith7 = fifoPageFaults(pages, n, increasedCapacity);
    cout << "Page Faults with capacity 7: " << faultsWith7 << endl;

    // Check for Belady's Anomaly
    if (faultsWith7 > faultsWith3) {
        cout << "Belady’s anomaly detected!" << endl;
    } else {
        cout << "No Belady’s anomaly." << endl;
    }

    return 0;
}
