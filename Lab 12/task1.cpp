#include <iostream>
using namespace std;

// print array helper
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

void bubbleSort(int arr[], int n) {
    int comps = 0;
    int swaps = 0;

    // normal bubble sort with n-1 passes
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            comps++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
        cout << "Pass " << (i + 1) << ": ";
        printArr(arr, n);
    }

    cout << "Total comparisons: " << comps << ", Total swaps: " << swaps << "\n";
}


void bubbleSortOptimized(int arr[], int n) {
    int comps = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            comps++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        cout << "Pass " << (i + 1) << ": ";
        printArr(arr, n);

        // stop early if no swaps hapened
        if (!swapped) {
            cout << "No swaps in pass " << (i + 1) << ", stoping early.\n";
            break;
        }
    }

    cout << "Total comparisons: " << comps << ", Total swaps: " << swaps << "\n";
}

int main() {
    cout << "Task 1: Bubble Sort\n\n";

    int arr1[] = {6, 2, 4, 5, 1};
    int n1 = 5;
    int temp[5];

    cout << "Input: {6, 2, 4, 5, 1}\n";
    cout << "Normal Bubble Sort:\n";
    copyArr(arr1, temp, n1);
    bubbleSort(temp, n1);

    cout << "\nOptmized Bubble Sort:\n";
    copyArr(arr1, temp, n1);
    bubbleSortOptimized(temp, n1);

    int arr2[] = {1, 2, 4, 5, 6};
    int n2 = 5;

    cout << "\nInput: {1, 2, 4, 5, 6}\n";
    cout << "Normal Bubble Sort:\n";
    copyArr(arr2, temp, n2);
    bubbleSort(temp, n2);

    cout << "\nOptmized Bubble Sort:\n";
    copyArr(arr2, temp, n2);
    bubbleSortOptimized(temp, n2);

    return 0;
}
