// Lab 12 - Task 2: Selection Sort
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

// ---------------- Task 2: Selection sort ----------------
void selectionSort(int arr[], int n, bool verbose = false) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            cmpCount++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) {                 // swap only if needed
            int t = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = t;
            swapCount++;
        }
        if (verbose) { cout << "  Pass " << i + 1 << " (min at index " << minIdx << "): "; printArr(arr, n); cout << "\n"; }
    }
}


int main() {
    int mixed[] = {6, 2, 4, 5, 1}, sortedA[] = {1, 2, 4, 5, 6};
    int w[5];
    const char* names[] = {"Mixed {6,2,4,5,1}", "Sorted {1,2,4,5,6}"};
    int* inputs[] = {mixed, sortedA};
    // ===== Task 2 =====
    cout << "\n================ TASK 2: SELECTION SORT ================\n";
    for (int t = 0; t < 2; t++) {
        cout << "\n-- " << names[t] << " --\n";
        copyArr(inputs[t], w, 5); resetCounters(); selectionSort(w, 5, true);
        cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "\n";
    }

    return 0;
}
