#include <iostream>
#include <string>
using namespace std;

long long cmpCount = 0, swapCount = 0, shiftCount = 0;
void resetCounters() { cmpCount = swapCount = shiftCount = 0; }
void copyArr(const int src[], int dst[], int n) { for (int i = 0; i < n; i++) dst[i] = src[i]; }
void printArr(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "}";
}
void swapInts(int &a, int &b) { int t = a; a = b; b = t; }
bool verbose = true;

// Quick sort (Lomuto) 
bool traceFirstPartition = false;

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    if (traceFirstPartition)
        cout << "  [trace] low=" << low << " high=" << high << " pivot=" << pivot << " i=" << i << "\n";
    for (int j = low; j < high; j++) {
        cmpCount++;                                   // arr[j] vs pivot
        if (arr[j] <= pivot) {
            i++;
            swapInts(arr[i], arr[j]);
            swapCount++;
        }
        if (traceFirstPartition) {
            cout << "  [trace] j=" << j << " i=" << i << " array=";
            printArr(arr, high + 1); cout << "\n";
        }
    }
    swapInts(arr[i + 1], arr[high]);
    swapCount++;
    return i + 1;
}

void printMarked(const int arr[], int n, int p) {
    for (int k = 0; k < n; k++) {
        if (k == p) cout << "[" << arr[k] << "]"; else cout << arr[k];
        cout << (k + 1 < n ? " " : "");
    }
}

int totalN = 0;
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        traceFirstPartition = false;
        if (verbose) {
            cout << "  Partition: pivot=" << arr[p] << " at index " << p << " | array: ";
            printMarked(arr, totalN, p);
            cout << " | left range (" << low << "," << p - 1 << ") right range ("
                 << p + 1 << "," << high << ")\n";
        }
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}



bool isSortedAsc(const int a[], int n) {
    for (int i = 0; i + 1 < n; i++) if (a[i] > a[i + 1]) return false;
    return true;
}

// Extra cases: 
void extraCases() {
    cout << "\n===== EXTRA CASES =====\n";
    const int R[5] = {4, -1, 4, 2, -1};
    const int one[1] = {7};
    int work[5];
    cout << "\n--- Quick ---\n";
    copyArr(R, work, 5); resetCounters();
    cout << "Repeated/negative input "; printArr(work, 5); cout << "\n";
    totalN = 5; quickSort(work, 0, 5 - 1);
    cout << "  Result: "; printArr(work, 5);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 5) ? "YES" : "NO") << "\n";
    copyArr(one, work, 1); resetCounters();
    cout << "Single element "; printArr(work, 1); cout << "\n";
    totalN = 1; quickSort(work, 0, 1 - 1);
    cout << "  Result: "; printArr(work, 1);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 1) ? "YES" : "NO") << "\n";
    int *empty = new int[1];   // valid allocated array, logical size 0
    resetCounters();
    cout << "Empty array (n = 0)\n";
    totalN = 0; quickSort(empty, 0, 0 - 1);
    cout << "  returned without error, comparisons=" << cmpCount << "\n";
    delete[] empty;
}

int main() {
    const int Q1[5] = {6, 2, 4, 5, 3}, Q2[5] = {1, 2, 3, 4, 5}, Q3[5] = {5, 4, 3, 2, 1}, Q4[5] = {3, 3, 3, 3, 3};
    const int *qs[4] = {Q1, Q2, Q3, Q4};
    int work[5];
    for (int t = 0; t < 4; t++) {
        cout << "\nInput "; printArr(qs[t], 5); cout << "\n";
        copyArr(qs[t], work, 5); resetCounters();
        traceFirstPartition = (t == 0); totalN = 5;
        quickSort(work, 0, 4);
        cout << "  Result: "; printArr(work, 5);
        cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "\n";
    }
    extraCases();
    return 0;
}