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

void insertionSort(int arr[], int n) {
    int comps = 0;
    int shifts = 0;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // check j >= 0 first before reading arr[j]
        while (j >= 0) {
            comps++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else {
                break;
            }
        }

        // place key in the gap (not counted as shift)
        arr[j + 1] = key;

        cout << "After key " << key << ": ";
        printArr(arr, n);
    }

    cout << "Comparisons: " << comps << ", Right shifts: " << shifts << "\n";
}

int main() {
    cout << "Task 3: Insertion Sort\n\n";

    int a1[] = {6, 2, 4, 5, 1};
    int a2[] = {1, 2, 4, 5, 6};
    int a3[] = {6, 5, 4, 2, 1};
    int a4[] = {1, 2, 4, 3, 5};
    int temp[5];

    cout << "Trace Input {6, 2, 4, 5, 1}:\n";
    copyArr(a1, temp, 5);
    insertionSort(temp, 5);

    cout << "\nSorted Input {1, 2, 4, 5, 6}:\n";
    copyArr(a2, temp, 5);
    insertionSort(temp, 5);

    cout << "\nReverse-Sorted Input {6, 5, 4, 2, 1}:\n";
    copyArr(a3, temp, 5);
    insertionSort(temp, 5);

    cout << "\nNearly Sorted Input {1, 2, 4, 3, 5}:\n";
    copyArr(a4, temp, 5);
    insertionSort(temp, 5);

    return 0;
}
