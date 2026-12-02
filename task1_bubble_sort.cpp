// Lab 12 - Task 1: Bubble Sort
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

// ---------------- Task 1: Bubble sort ----------------
void bubbleSort(int arr[], int n, bool verbose = false) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swapCount++;
            }
        }
        if (verbose) { cout << "  Pass " << pass + 1 << ": "; printArr(arr, n); cout << "\n"; }
    }
}

void bubbleSortOptimized(int arr[], int n, bool verbose = false) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swapCount++;
                swapped = true;
            }
        }
        if (verbose) { cout << "  Pass " << pass + 1 << ": "; printArr(arr, n); cout << "\n"; }
        if (!swapped) break;   // no swaps -> already sorted
    }
}


int main() {
    // ===== Task 1 =====
    cout << "================ TASK 1: BUBBLE SORT ================\n";
    int mixed[] = {6, 2, 4, 5, 1}, sortedA[] = {1, 2, 4, 5, 6};
    int w[5];
    const char* names[] = {"Mixed {6,2,4,5,1}", "Sorted {1,2,4,5,6}"};
    int* inputs[] = {mixed, sortedA};
    for (int t = 0; t < 2; t++) {
        cout << "\n-- " << names[t] << " : normal bubble --\n";
        copyArr(inputs[t], w, 5); resetCounters(); bubbleSort(w, 5, true);
        cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "\n";
        cout << "-- " << names[t] << " : optimized bubble --\n";
        copyArr(inputs[t], w, 5); resetCounters(); bubbleSortOptimized(w, 5, true);
        cout << "  comparisons=" << cmpCount << " swaps=" << swapCount << "\n";
    }
    cout << "\nExplanation: on sorted input the first pass makes no swaps, so the swapped flag stays\n"
            "false and the optimized version stops after 1 pass (n-1 comparisons) instead of n-1 passes.\n";

    return 0;
}
