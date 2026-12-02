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

//  Insertion sort 
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        int shiftedHere = 0;
        string shifted = "";
        while (j >= 0) {                  // index check first, not counted as comparison
            cmpCount++;                   // comparison arr[j] > key (also when it fails)
            if (arr[j] > key) {
                if (verbose) shifted += to_string(arr[j]) + " ";
                arr[j + 1] = arr[j];      // shift right
                shiftCount++; shiftedHere++;
                j--;
            } else break;                 // '>' (not '>=') keeps equal keys stable
        }
        arr[j + 1] = key;                 // place key (not counted as a shift)
        if (verbose) {
            cout << "  i=" << i << " key=" << key << " shifted: "
                 << (shiftedHere ? shifted : string("none ")) << "-> ";
            printArr(arr, n); cout << "\n";
        }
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
    cout << "\n--- Insertion ---\n";
    copyArr(R, work, 5); resetCounters();
    cout << "Repeated/negative input "; printArr(work, 5); cout << "\n";
    insertionSort(work, 5);
    cout << "  Result: "; printArr(work, 5);
    cout << "  comparisons=" << cmpCount << " shifts=" << shiftCount << "  sorted=" << (isSortedAsc(work, 5) ? "YES" : "NO") << "\n";
    copyArr(one, work, 1); resetCounters();
    cout << "Single element "; printArr(work, 1); cout << "\n";
    insertionSort(work, 1);
    cout << "  Result: "; printArr(work, 1);
    cout << "  comparisons=" << cmpCount << " shifts=" << shiftCount << "  sorted=" << (isSortedAsc(work, 1) ? "YES" : "NO") << "\n";
    int *empty = new int[1];   // valid allocated array, logical size 0
    resetCounters();
    cout << "Empty array (n = 0)\n";
    insertionSort(empty, 0);
    cout << "  returned without error, comparisons=" << cmpCount << "\n";
    delete[] empty;
}

int main() {
    const int N1[5] = {6, 2, 4, 5, 1}, N2[5] = {1, 2, 4, 5, 6}, N3[5] = {6, 5, 4, 2, 1}, N4[5] = {1, 2, 4, 3, 5};
    const int *ins[4] = {N1, N2, N3, N4};
    const char *lbl[4] = {"Mixed", "Sorted", "Reverse-sorted", "Nearly sorted"};
    int work[5];
    for (int t = 0; t < 4; t++) {
        cout << "\n" << lbl[t] << " input "; printArr(ins[t], 5); cout << "\n";
        copyArr(ins[t], work, 5); resetCounters();
        insertionSort(work, 5);
        cout << "  Result: "; printArr(work, 5);
        cout << "  comparisons=" << cmpCount << " shifts=" << shiftCount << "\n";
    }
    extraCases();
    return 0;
}