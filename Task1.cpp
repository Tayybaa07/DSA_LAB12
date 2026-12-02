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

// Bubble sort 
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {                 // n-1 passes
        for (int j = 0; j < n - 1 - i; j++) {         // shrinking unsorted part
            cmpCount++;
            if (arr[j] > arr[j + 1]) { swapInts(arr[j], arr[j + 1]); swapCount++; }
        }
        if (verbose) { cout << "  Pass " << i + 1 << ": "; printArr(arr, n); cout << "\n"; }
    }
}

void bubbleSortOptimized(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) { swapInts(arr[j], arr[j + 1]); swapCount++; swapped = true; }
        }
        if (verbose) { cout << "  Pass " << i + 1 << ": "; printArr(arr, n); cout << "\n"; }
        if (!swapped) break;                           // no swaps -> already sorted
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
    cout << "\n--- Normal bubble ---\n";
    copyArr(R, work, 5); resetCounters();
    cout << "Repeated/negative input "; printArr(work, 5); cout << "\n";
    bubbleSort(work, 5);
    cout << "  Result: "; printArr(work, 5);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 5) ? "YES" : "NO") << "\n";
    copyArr(one, work, 1); resetCounters();
    cout << "Single element "; printArr(work, 1); cout << "\n";
    bubbleSort(work, 1);
    cout << "  Result: "; printArr(work, 1);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 1) ? "YES" : "NO") << "\n";
    {
    int *empty = new int[1];   // valid allocated array, logical size 0
    resetCounters();
    cout << "Empty array (n = 0)\n";
    bubbleSort(empty, 0);
    cout << "  returned without error, comparisons=" << cmpCount << "\n";
    delete[] empty;
    }
    cout << "\n--- Optimized bubble ---\n";
    copyArr(R, work, 5); resetCounters();
    cout << "Repeated/negative input "; printArr(work, 5); cout << "\n";
    bubbleSortOptimized(work, 5);
    cout << "  Result: "; printArr(work, 5);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 5) ? "YES" : "NO") << "\n";
    copyArr(one, work, 1); resetCounters();
    cout << "Single element "; printArr(work, 1); cout << "\n";
    bubbleSortOptimized(work, 1);
    cout << "  Result: "; printArr(work, 1);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 1) ? "YES" : "NO") << "\n";
    {
    int *empty = new int[1];   // valid allocated array, logical size 0
    resetCounters();
    cout << "Empty array (n = 0)\n";
    bubbleSortOptimized(empty, 0);
    cout << "  returned without error, comparisons=" << cmpCount << "\n";
    delete[] empty;
    }
}

int main() {
    const int A[5] = {6, 2, 4, 5, 1}, S[5] = {1, 2, 4, 5, 6};
    int work[5];
    for (int t = 0; t < 2; t++) {
        const int *src = (t == 0) ? A : S;
        cout << "\nInput "; printArr(src, 5); cout << "\n";
        for (int v = 0; v < 2; v++) {
            copyArr(src, work, 5); resetCounters();
            cout << (v == 0 ? " Normal bubble sort:\n" : " Optimized bubble sort:\n");
            if (v == 0) bubbleSort(work, 5); else bubbleSortOptimized(work, 5);
            cout << "  Result: "; printArr(work, 5);
            cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "\n";
        }
    }
    extraCases();
    return 0;
}