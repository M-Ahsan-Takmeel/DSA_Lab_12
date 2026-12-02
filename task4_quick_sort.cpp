// Lab 12 - Task 4: Quick Sort (Lomuto)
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

// ---------------- Task 4: Quick sort (Lomuto) ----------------
bool qsVerbose = false;

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        cmpCount++;
        if (arr[j] <= pivot) {
            i++;
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
            if (i != j) swapCount++;
        }
    }
    int t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;
    if (i + 1 != high) swapCount++;
    return i + 1;
}

// first-partition trace helper (shows low, high, pivot, i, j)
void tracePartition(int arr[], int low, int high) {
    int pivot = arr[high], i = low - 1;
    cout << "  low=" << low << " high=" << high << " pivot=" << pivot << "\n";
    for (int j = low; j <= high - 1; j++) {
        bool take = arr[j] <= pivot;
        if (take) {
            i++;
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
        }
        cout << "   j=" << j << " arr[j]<=pivot? " << (take ? "yes" : "no ") << "  i=" << i << "  array=";
        printArr(arr, high + 1); cout << "\n";
    }
    int t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;
    cout << "   final swap arr[" << i + 1 << "] <-> arr[" << high << "]  array=";
    printArr(arr, high + 1); cout << "  pivot index=" << i + 1 << "\n";
}

void quickSort(int arr[], int low, int high, int n = 0) {
    if (low < high) {
        int p = partition(arr, low, high);
        if (qsVerbose) {
            cout << "  partition(" << low << "," << high << "): pivot=" << arr[p]
                 << " at index " << p << " -> ";
            for (int k = 0; k < n; k++) {
                if (k == p) cout << "[" << arr[k] << "]"; else cout << arr[k];
                cout << (k + 1 < n ? " " : "");
            }
            cout << "   left=(" << low << "," << p - 1 << ") right=(" << p + 1 << "," << high << ")\n";
        }
        quickSort(arr, low, p - 1, n);
        quickSort(arr, p + 1, high, n);
    }
}


int main() {
    int w[5];
    // ===== Task 4 =====
    cout << "\n================ TASK 4: QUICK SORT (LOMUTO) ================\n";
    int q[] = {6, 2, 4, 5, 3};
    cout << "\nFirst partition trace on {6,2,4,5,3}:\n";
    copyArr(q, w, 5); tracePartition(w, 0, 4);
    cout << "\nFull recursive sort:\n";
    copyArr(q, w, 5); resetCounters(); qsVerbose = true; quickSort(w, 0, 4, 5); qsVerbose = false;
    cout << "  result="; printArr(w, 5); cout << "  comparisons=" << cmpCount << "\n";

    int qa[] = {1, 2, 3, 4, 5}, qb[] = {5, 4, 3, 2, 1}, qc[] = {3, 3, 3, 3, 3};
    const char* n4[] = {"{1,2,3,4,5}", "{5,4,3,2,1}", "{3,3,3,3,3}"};
    int* i4[] = {qa, qb, qc};
    for (int t = 0; t < 3; t++) {
        cout << "\n-- Quick sort on " << n4[t] << " --\n";
        copyArr(i4[t], w, 5); resetCounters(); qsVerbose = true; quickSort(w, 0, 4, 5); qsVerbose = false;
        cout << "  result="; printArr(w, 5); cout << "  comparisons=" << cmpCount << "\n";
    }

    return 0;
}
