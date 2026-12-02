// Lab 12 - Task 3: Insertion Sort
#include <iostream>
#include <string>
using namespace std;

long long cmpCount = 0, swapCount = 0, shiftCount = 0;

void resetCounters() { cmpCount = swapCount = shiftCount = 0; }

void printArr(const int a[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ", " : "");
    cout << "}";
}

void copyArr(const int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

bool isSorted(const int a[], int n) {
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return false;
    return true;
}

// ---------------- Task 3: Insertion sort ----------------
void insertionSort(int arr[], int n, bool verbose = false) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        int shiftsThisIter = 0;
        while (j >= 0) {                   // index check first, not counted
            cmpCount++;                    // value comparison (also counts the failing one)
            if (arr[j] > key) {            // '>' (not '>=') keeps equal keys stable
                arr[j + 1] = arr[j];
                shiftCount++; shiftsThisIter++;
                j--;
            } else break;
        }
        arr[j + 1] = key;
        if (verbose) {
            cout << "  i=" << i << " key=" << key << " shifted=" << shiftsThisIter << " -> ";
            printArr(arr, n); cout << "\n";
        }
    }
}


int main() {
    int mixed[] = {6, 2, 4, 5, 1}, sortedA[] = {1, 2, 4, 5, 6};
    int w[5];
    // ===== Task 3 =====
    cout << "\n================ TASK 3: INSERTION SORT ================\n";
    int rev[] = {6, 5, 4, 2, 1}, nearly[] = {1, 2, 4, 3, 5};
    const char* n3[] = {"Mixed {6,2,4,5,1}", "Sorted {1,2,4,5,6}", "Reverse {6,5,4,2,1}", "Nearly sorted {1,2,4,3,5}"};
    int* i3[] = {mixed, sortedA, rev, nearly};
    for (int t = 0; t < 4; t++) {
        cout << "\n-- " << n3[t] << " --\n";
        copyArr(i3[t], w, 5); resetCounters(); insertionSort(w, 5, true);
        cout << "  comparisons=" << cmpCount << " shifts=" << shiftCount << "\n";
    }
    cout << "\nStability demo: using arr[j] > key (strict) stops at an equal element, so the key lands\n"
            "AFTER equal values already in the prefix and equal keys keep their original order.\n";

    return 0;
}
