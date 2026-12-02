#include <iostream>
using namespace std;

void printArr(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << " ";
    }
    cout << endl;
}

void copyArr(int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void selectionSort(int arr[], int n) {
    int comps = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;

        // find smallest element in unsorted part
        for (int j = i + 1; j < n; j++) {
            comps++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }

        // only swap if min is at a diffrent index
        if (minIdx != i) {
            int temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
            swaps++;
        }

        cout << "Pass " << (i + 1) << ": ";
        printArr(arr, n);
    }

    cout << "Total comparisons: " << comps << ", Total swaps: " << swaps << "\n";
}

int main() {
    cout << "Task 2: Selection Sort\n\n";

    int arr1[] = {6, 2, 4, 5, 1};
    int arr2[] = {1, 2, 4, 5, 6};
    int temp[5];

    cout << "Input: {6, 2, 4, 5, 1}\n";
    copyArr(arr1, temp, 5);
    selectionSort(temp, 5);

    cout << "\nInput: {1, 2, 4, 5, 6}\n";
    copyArr(arr2, temp, 5);
    selectionSort(temp, 5);

    return 0;
}
