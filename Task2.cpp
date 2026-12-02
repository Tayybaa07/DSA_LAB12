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

//  Selection sort 
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            cmpCount++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) { swapInts(arr[i], arr[minIdx]); swapCount++; }  // swap only if needed
        if (verbose) { cout << "  Pass " << i + 1 << ": "; printArr(arr, n); cout << "\n"; }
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
    cout << "\n--- Selection ---\n";
    copyArr(R, work, 5); resetCounters();
    cout << "Repeated/negative input "; printArr(work, 5); cout << "\n";
    selectionSort(work, 5);
    cout << "  Result: "; printArr(work, 5);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 5) ? "YES" : "NO") << "\n";
    copyArr(one, work, 1); resetCounters();
    cout << "Single element "; printArr(work, 1); cout << "\n";
    selectionSort(work, 1);
    cout << "  Result: "; printArr(work, 1);
    cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "  sorted=" << (isSortedAsc(work, 1) ? "YES" : "NO") << "\n";
    int *empty = new int[1];   // valid allocated array, logical size 0
    resetCounters();
    cout << "Empty array (n = 0)\n";
    selectionSort(empty, 0);
    cout << "  returned without error, comparisons=" << cmpCount << "\n";
    delete[] empty;
}

int main() {
    const int A[5] = {6, 2, 4, 5, 1}, S[5] = {1, 2, 4, 5, 6};
    int work[5];
    for (int t = 0; t < 2; t++) {
        const int *src = (t == 0) ? A : S;
        cout << "\nInput "; printArr(src, 5); cout << "\n";
        copyArr(src, work, 5); resetCounters();
        selectionSort(work, 5);
        cout << "  Result: "; printArr(work, 5);
        cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "\n";
    }
    extraCases();
    return 0;
}