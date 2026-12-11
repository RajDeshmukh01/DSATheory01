#include <stdio.h>

int linearSearch(int array[], int size, int key) {
    for (int i = 0; i < size; i++) {
        if (array[i] == key) {
            return i;
        }
    }
    return -1;
}

int binarySearch(int array[], int size, int key) {
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int middle = low + (high - low) / 2;

        if (array[middle] == key) {
            return middle;
        } else if (key < array[middle]) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }
    return -1;
}

void clearInputBuffer(void) {
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

int main(void) {
    int array[100];
    int choice;
    int size;
    int key;
    int index;
    int validInput;

    do {
        choice = 0;
        printf("\n--- Searching ---\n");
        printf("1. Linear Search\n");
        printf("2. Binary Search (enter sorted values)\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                choice = 3;
            } else {
                printf("Invalid choice. Enter a number from 1 to 3.\n");
                clearInputBuffer();
            }
            continue;
        }
        clearInputBuffer();

        if (choice == 3) {
            continue;
        }
        if (choice != 1 && choice != 2) {
            printf("Choose 1, 2, or 3.\n");
            continue;
        }

        printf("Enter number of elements (1-100): ");
        if (scanf("%d", &size) != 1) {
            if (feof(stdin)) {
                choice = 3;
            } else {
                printf("Invalid size. Enter a whole number from 1 to 100.\n");
                clearInputBuffer();
            }
            continue;
        }
        clearInputBuffer();
        if (size < 1 || size > 100) {
            printf("Size must be between 1 and 100.\n");
            continue;
        }

        printf("Enter %d integer values: ", size);
        validInput = 1;
        for (int i = 0; i < size; i++) {
            if (scanf("%d", &array[i]) != 1) {
                printf("Invalid value. Enter whole numbers only.\n");
                if (feof(stdin)) {
                    choice = 3;
                } else {
                    clearInputBuffer();
                }
                validInput = 0;
                break;
            }
        }
        clearInputBuffer();
        if (!validInput) {
            continue;
        }

        if (choice == 2) {
            int sorted = 1;
            for (int i = 1; i < size; i++) {
                if (array[i] < array[i - 1]) {
                    sorted = 0;
                    break;
                }
            }
            if (!sorted) {
                printf("Binary search needs values in ascending order.\n");
                continue;
            }
        }

        printf("Enter value to search for: ");
        if (scanf("%d", &key) != 1) {
            if (feof(stdin)) {
                choice = 3;
            } else {
                printf("Invalid value. Enter a whole number.\n");
                clearInputBuffer();
            }
            continue;
        }
        clearInputBuffer();

        if (choice == 1) {
            index = linearSearch(array, size, key);
        } else {
            index = binarySearch(array, size, key);
        }

        if (index == -1) {
            printf("%d was not found.\n", key);
        } else {
            printf("%d was found at index %d (position %d).\n", key, index, index + 1);
        }
    } while (choice != 3);

    printf("Goodbye!\n");
    return 0;
}