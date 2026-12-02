#include <iostream>
using namespace std;

void copyArr(int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

void swapVals(int &a, int &b) {
    int t = a;
    a = b;
    b = t;
}

bool isSorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) return false;
    }
    return true;
}

// verify same value frequencies as original array
bool sameFreq(int orig[], int sorted[], int n) {
    for (int i = 0; i < n; i++) {
        int val = orig[i];
        int c1 = 0, c2 = 0;
        for (int j = 0; j < n; j++) {
            if (orig[j] == val) c1++;
            if (sorted[j] == val) c2++;
        }
        if (c1 != c2) return false;
    }
    return true;
}

void bubbleSort(int arr[], int n, int &comps, int &swaps) {
    comps = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            comps++;
            if (arr[j] > arr[j + 1]) {
                swapVals(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
}

void bubbleSortOptimized(int arr[], int n, int &comps, int &swaps) {
    comps = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            comps++;
            if (arr[j] > arr[j + 1]) {
                swapVals(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(int arr[], int n, int &comps, int &swaps) {
    comps = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comps++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) {
            swapVals(arr[i], arr[minIdx]);
            swaps++;
        }
    }
}

void insertionSort(int arr[], int n, int &comps, int &shifts) {
    comps = 0;
    shifts = 0;
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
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
        arr[j + 1] = key;
    }
}

int partition(int arr[], int low, int high, int &comps, int &swaps) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        comps++;
        if (arr[j] <= pivot) {
            i++;
            swapVals(arr[i], arr[j]);
            swaps++;
        }
    }
    swapVals(arr[i + 1], arr[high]);
    swaps++;
    return i + 1;
}

void quickSort(int arr[], int low, int high, int &comps, int &swaps) {
    if (low < high) {
        int p = partition(arr, low, high, comps, swaps);
        quickSort(arr, low, p - 1, comps, swaps);
        quickSort(arr, p + 1, high, comps, swaps);
    }
}

void runSuite(const char* name, int orig[], int n) {
    int buf[10];
    int comps = 0, ops = 0;
    cout << "Case: " << name << " (n=" << n << ")\n";

    copyArr(orig, buf, n);
    bubbleSort(buf, n, comps, ops);
    cout << "  Bubble:     " << (isSorted(buf, n) && sameFreq(orig, buf, n) ? "PASS" : "FAIL")
         << " | comps=" << comps << ", swaps=" << ops << "\n";

    copyArr(orig, buf, n);
    bubbleSortOptimized(buf, n, comps, ops);
    cout << "  OptBubble:  " << (isSorted(buf, n) && sameFreq(orig, buf, n) ? "PASS" : "FAIL")
         << " | comps=" << comps << ", swaps=" << ops << "\n";

    copyArr(orig, buf, n);
    selectionSort(buf, n, comps, ops);
    cout << "  Selection:  " << (isSorted(buf, n) && sameFreq(orig, buf, n) ? "PASS" : "FAIL")
         << " | comps=" << comps << ", swaps=" << ops << "\n";

    copyArr(orig, buf, n);
    insertionSort(buf, n, comps, ops);
    cout << "  Insertion:  " << (isSorted(buf, n) && sameFreq(orig, buf, n) ? "PASS" : "FAIL")
         << " | comps=" << comps << ", shifts=" << ops << "\n";

    copyArr(orig, buf, n);
    comps = 0; ops = 0;
    quickSort(buf, 0, n - 1, comps, ops);
    cout << "  QuickSort:  " << (isSorted(buf, n) && sameFreq(orig, buf, n) ? "PASS" : "FAIL")
         << " | comps=" << comps << ", swaps=" << ops << "\n\n";
}

int main() {
    cout << "Testing and Comparison Suite\n\n";

    int mixed[]   = {6, 2, 4, 5, 1};
    int sorted[]  = {1, 2, 4, 5, 6};
    int rev[]     = {6, 5, 4, 2, 1};
    int repNeg[]  = {4, -1, 4, 2, -1};
    int single[]  = {7};
    int emptyDummy[1] = {0};

    runSuite("Mixed order", mixed, 5);
    runSuite("Already sorted", sorted, 5);
    runSuite("Reverse sorted", rev, 5);
    runSuite("Repeated & negative", repNeg, 5);
    runSuite("Single element", single, 1);
    runSuite("Logical empty", emptyDummy, 0);

    return 0;
}
