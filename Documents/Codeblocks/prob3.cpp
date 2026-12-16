#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct Activity {
    int start, finish;
};

bool compare(Activity a, Activity b) {
    return a.finish < b.finish;
}

void activitySelection(Activity arr[], int n) {
    sort(arr, arr + n, compare);
    int lastFinish = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i].start >= lastFinish) {
            cout << "(" << arr[i].start << "," << arr[i].finish << ") ";
            lastFinish = arr[i].finish;
        }
    }
}

int main() {
    Activity arr[] = {{5, 9}, {1, 2}, {3, 4}, {0, 6}, {5, 7}, {8, 9}};
    int n = sizeof(arr) / sizeof(arr[0]);
    activitySelection(arr, n);
    return 0;
}

