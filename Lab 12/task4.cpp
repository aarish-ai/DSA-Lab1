#include <iostream>
using namespace std;

int g_comps = 0;
int g_n = 0;

void swapVals(int &a, int &b) {
    int t = a;
    a = b;
    b = t;
}

void printMarked(int arr[], int n, int pivotIdx) {
    for (int i = 0; i < n; i++) {
        if (i == pivotIdx) {
            cout << "[" << arr[i] << "]";
        } else {
            cout << arr[i];
        }
        if (i < n - 1) cout << " ";
    }
    cout << endl;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        g_comps++;
        if (arr[j] <= pivot) {
            i++;
            swapVals(arr[i], arr[j]);
        }
    }

    swapVals(arr[i + 1], arr[high]);
    int p = i + 1;

    // show array with marked pivot and recursive ranges
    cout << "Partition (" << low << ".." << high << ") -> ";
    printMarked(arr, g_n, p);
    cout << "  pivot=" << pivot << ", pivotIdx=" << p
         << ", left=[" << low << ".." << (p - 1) << "]"
         << ", right=[" << (p + 1) << ".." << high << "]\n";

    return p;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

void runTest(const char* label, int input[], int n) {
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = input[i];

    g_comps = 0;
    g_n = n;
    cout << label << "\n";
    quickSort(arr, 0, n - 1);

    cout << "Final sorted: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << (i < n - 1 ? " " : "");
    }
    cout << "\nPivot comparisons: " << g_comps << "\n\n";
}

int main() {
    cout << "Task 4: Quick Sort (Lomuto Partitioning)\n\n";

    int a1[] = {6, 2, 4, 5, 3};
    int a2[] = {1, 2, 3, 4, 5};
    int a3[] = {5, 4, 3, 2, 1};
    int a4[] = {3, 3, 3, 3, 3};

    runTest("Test 1 {6, 2, 4, 5, 3}:", a1, 5);
    runTest("Test 2 {1, 2, 3, 4, 5}:", a2, 5);
    runTest("Test 3 {5, 4, 3, 2, 1}:", a3, 5);
    runTest("Test 4 {3, 3, 3, 3, 3}:", a4, 5);

    return 0;
}
