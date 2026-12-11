#include <bits/stdc++.h>
using namespace std;

/*
    Sorting in Data Structures and Algorithms (DSA)
    -----------------------------------------------
    Sorting is the process of arranging data in a specific order,
    usually ascending or descending.

    Common sorting techniques:
    1. Bubble Sort
    2. Selection Sort
    3. Insertion Sort
    4. Merge Sort
    5. Quick Sort
    6. Heap Sort
    7. Counting Sort

    These are implemented as functions so that the logic stays clean,
    reusable, and easy to understand.
*/

void printArray(const vector<int>& arr) {
    cout << "[";
    for (int i = 0; i < (int)arr.size(); i++) {
        cout << arr[i];
        if (i != (int)arr.size() - 1) cout << ", ";
    }
    cout << "]\n";
}

void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// 1. Bubble Sort
// Repeatedly compares adjacent elements and swaps them if they are in wrong order.
// Time Complexity: O(n^2)
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swapValues(arr[j], arr[j + 1]);
            }
        }
    }
}

// 2. Selection Sort
// Finds the smallest element in the remaining array and places it at the front.
// Time Complexity: O(n^2)
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swapValues(arr[i], arr[minIndex]);
        }
    }
}

// 3. Insertion Sort
// Builds the sorted array one item at a time by inserting each element into its correct position.
// Time Complexity: O(n^2)
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 4. Merge Sort
// Divides the array into two halves, sorts both halves, and merges them.
// Time Complexity: O(n log n)
void mergeArray(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> leftArr(n1), rightArr(n2);

    for (int i = 0; i < n1; i++) leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; j++) rightArr[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k++] = leftArr[i++];
        } else {
            arr[k++] = rightArr[j++];
        }
    }

    while (i < n1) arr[k++] = leftArr[i++];
    while (j < n2) arr[k++] = rightArr[j++];
}

void mergeSortRecursive(vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSortRecursive(arr, left, mid);
    mergeSortRecursive(arr, mid + 1, right);
    mergeArray(arr, left, mid, right);
}

void mergeSort(vector<int>& arr) {
    if (arr.size() <= 1) return;
    mergeSortRecursive(arr, 0, arr.size() - 1);
}

// 5. Quick Sort
// Picks a pivot and partitions the array around it.
// Time Complexity: O(n log n) average, O(n^2) worst case
int partitionArray(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swapValues(arr[i], arr[j]);
        }
    }

    swapValues(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortRecursive(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pivotIndex = partitionArray(arr, low, high);
        quickSortRecursive(arr, low, pivotIndex - 1);
        quickSortRecursive(arr, pivotIndex + 1, high);
    }
}

void quickSort(vector<int>& arr) {
    if (arr.empty()) return;
    quickSortRecursive(arr, 0, arr.size() - 1);
}

// 6. Heap Sort
// Uses a max-heap to repeatedly extract the maximum element.
// Time Complexity: O(n log n)
void heap(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        swapValues(arr[i], arr[largest]);
        heap(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        heap(arr, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swapValues(arr[0], arr[i]);
        heap(arr, i, 0);
    }
}

// 7. Counting Sort
// Works well when the range of values is small and integers are non-negative.
// Time Complexity: O(n + k), where k is the range of values
void countingSort(vector<int>& arr) {
    if (arr.empty()) return;

    int maxElement = arr[0];
    for (int x : arr) {
        if (x > maxElement) maxElement = x;
    }

    vector<int> count(maxElement + 1, 0);

    for (int x : arr) {
        count[x]++;
    }

    int index = 0;
    for (int value = 0; value <= maxElement; value++) {
        while (count[value] > 0) {
            arr[index++] = value;
            count[value]--;
        }
    }
}

void printMenu() {
    cout << "\nSorting Algorithms in DSA\n";
    cout << "1. Bubble Sort\n";
    cout << "2. Selection Sort\n";
    cout << "3. Insertion Sort\n";
    cout << "4. Merge Sort\n";
    cout << "5. Quick Sort\n";
    cout << "6. Heap Sort\n";
    cout << "7. Counting Sort\n";
    cout << "8. Run all sorting methods\n";
    cout << "9. Exit\n";
}

void demoSort(const string& name, void (*sortFunction)(vector<int>&), vector<int> arr) {
    cout << "\n--- " << name << " ---\n";
    cout << "Before: ";
    printArray(arr);

    sortFunction(arr);

    cout << "After:  ";
    printArray(arr);
}

int main() {
    cout << "Sorting in Data Structures and Algorithms\n";
    cout << "=====================================\n";

    vector<int> sample = {9, 4, 7, 1, 3, 8, 2, 6, 5};

    int choice = 0;
    while (choice != 9) {
        printMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                demoSort("Bubble Sort", bubbleSort, sample);
                break;
            }
            case 2: {
                demoSort("Selection Sort", selectionSort, sample);
                break;
            }
            case 3: {
                demoSort("Insertion Sort", insertionSort, sample);
                break;
            }
            case 4: {
                demoSort("Merge Sort", mergeSort, sample);
                break;
            }
            case 5: {
                demoSort("Quick Sort", quickSort, sample);
                break;
            }
            case 6: {
                demoSort("Heap Sort", heapSort, sample);
                break;
            }
            case 7: {
                demoSort("Counting Sort", countingSort, sample);
                break;
            }
            case 8: {
                vector<int> allSample = {9, 4, 7, 1, 3, 8, 2, 6, 5};
                demoSort("Bubble Sort", bubbleSort, allSample);

                allSample = {9, 4, 7, 1, 3, 8, 2, 6, 5};
                demoSort("Selection Sort", selectionSort, allSample);

                allSample = {9, 4, 7, 1, 3, 8, 2, 6, 5};
                demoSort("Insertion Sort", insertionSort, allSample);

                allSample = {9, 4, 7, 1, 3, 8, 2, 6, 5};
                demoSort("Merge Sort", mergeSort, allSample);

                allSample = {9, 4, 7, 1, 3, 8, 2, 6, 5};
                demoSort("Quick Sort", quickSort, allSample);

                allSample = {9, 4, 7, 1, 3, 8, 2, 6, 5};
                demoSort("Heap Sort", heapSort, allSample);

                allSample = {9, 4, 7, 1, 3, 8, 2, 6, 5};
                demoSort("Counting Sort", countingSort, allSample);
                break;
            }
            case 9:
                cout << "Exiting sorting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }

    return 0;
}

