#include <stdio.h>
#include <stdlib.h>

void clearInputBuffer(void) {
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

void bubbleSort(int array[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int array[], int size) {
    for (int i = 1; i < size; i++) {
        int value = array[i];
        int j = i - 1;

        while (j >= 0 && array[j] > value) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = value;
    }
}

void selectionSort(int array[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }

        int temp = array[i];
        array[i] = array[minIndex];
        array[minIndex] = temp;
    }
}

void merge(int array[], int temp[], int left, int middle, int right) {
    // i and j point to the first unmerged elements in the two sorted halves.
    // k is the position where the next smallest element will be stored.
    int i = left;
    int j = middle + 1;
    int k = left;

    // Compare the elements at the heads of both halves and copy the smaller
    // one into temp. The <= keeps the sort stable for equal elements.
    while (i <= middle && j <= right) {
        if (array[i] <= array[j]) {
            temp[k++] = array[i++];
        } else {
            temp[k++] = array[j++];
        }
    }

    // Only one half can remain after the comparison loop; copy any leftovers.
    while (i <= middle) {
        temp[k++] = array[i++];
    }
    while (j <= right) {
        temp[k++] = array[j++];
    }

    // Transfer the merged range from the temporary array back into array.
    for (i = left; i <= right; i++) {
        array[i] = temp[i];
    }
}

void mergeSortRange(int array[], int temp[], int left, int right) {
    // A range with one element (or no elements) is already sorted.
    if (left >= right) {
        return;
    }

    // Split the range near the middle to avoid overflow in middle + right.
    int middle = left + (right - left) / 2;

    // Recursively sort and then merge the two smaller halves.
    mergeSortRange(array, temp, left, middle);
    mergeSortRange(array, temp, middle + 1, right);
    merge(array, temp, left, middle, right);
}

void mergeSort(int array[], int size, int temp[]) {
    // Start the recursive sort over the entire array, using temp for merging.
    mergeSortRange(array, temp, 0, size - 1);
}

int partition(int array[], int low, int high) {
    int pivot = array[low];
    int i = low;

    for (int j = low + 1; j <= high; j++) {
        if (array[j] <= pivot) {
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }

    int temp = array[low];
    array[low] = array[i];
    array[i] = temp;
    return i;
}

void quickSort(int array[], int low, int high) {
    if (low < high) {
        int pivotIndex = partition(array, low, high);
        quickSort(array, low, pivotIndex - 1);
        quickSort(array, pivotIndex + 1, high);
    }
}

int main(void) {
    int choice;

    while (1) {
        printf("\n--- Sorting Algorithms ---\n");
        printf("1. Bubble Sort\n");
        printf("2. Insertion Sort\n");
        printf("3. Selection Sort\n");
        printf("4. Merge Sort\n");
        printf("5. Quick Sort\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                break;
            }
            clearInputBuffer();
            printf("Invalid choice. Enter a number from 1 to 6.\n");
            continue;
        }
        clearInputBuffer();

        if (choice == 6) {
            break;
        }
        if (choice < 1 || choice > 6) {
            printf("Invalid choice. Enter a number from 1 to 6.\n");
            continue;
        }

        int size;
        printf("Enter the number of elements: ");
        if (scanf("%d", &size) != 1) {
            if (feof(stdin)) {
                break;
            }
            clearInputBuffer();
            printf("Invalid size.\n");
            continue;
        }
        clearInputBuffer();

        if (size <= 0 || (size_t)size > (size_t)-1 / sizeof(int)) {
            printf("Size must be a positive number that can fit in memory.\n");
            continue;
        }

        int* array = malloc((size_t)size * sizeof(int));
        if (array == NULL) {
            printf("Memory allocation failed.\n");
            continue;
        }

        printf("Enter %d elements:\n", size);
        int validInput = 1;
        for (int i = 0; i < size; i++) {
            if (scanf("%d", &array[i]) != 1) {
                if (!feof(stdin)) {
                    clearInputBuffer();
                }
                printf("Invalid element.\n");
                validInput = 0;
                break;
            }
        }
        clearInputBuffer();

        if (!validInput) {
            free(array);
            if (feof(stdin)) {
                break;
            }
            continue;
        }

        if (choice == 1) {
            bubbleSort(array, size);
        } else if (choice == 2) {
            insertionSort(array, size);
        } else if (choice == 3) {
            selectionSort(array, size);
        } else if (choice == 4) {
            int* temp = malloc((size_t)size * sizeof(int));
            if (temp == NULL) {
                printf("Memory allocation failed.\n");
                free(array);
                continue;
            }
            mergeSort(array, size, temp);
            free(temp);
        } else {
            quickSort(array, 0, size - 1);
        }

        printf("Sorted array: ");
        for (int i = 0; i < size; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
        free(array);
    }

    printf("Goodbye!\n");
    return 0;
}