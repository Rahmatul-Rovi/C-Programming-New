#include <iostream>
using namespace std;

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];  // The value to insert
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];  // Shift bigger values to the right
            j--;
        }
        arr[j + 1] = key;  // Insert at the right place
    }
}
 int main()
 {
     int arr[] = {2,4,1,6,8,9};
     int n = sizeof(arr) / sizeof(arr[0]);

     insertionSort(arr, n);
     for(int i=0; i<n; i++){
         cout<< arr[i] << " ";
     }
     return 0;
 }
