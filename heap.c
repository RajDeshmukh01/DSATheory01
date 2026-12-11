
#include <stdio.h>
#define SIZE 100

int heap[SIZE];
int n = 0;

void insert(int value) {
    if (n == SIZE) {
        printf("Heap is full!\n");
        return;
    }
    int i = n;
    heap[i] = value;
    n++;

    
    while (i > 0) {
        int parent = (i - 1) / 2;

        if (heap[i] > heap[parent]) {
            int temp = heap[i];
            heap[i] = heap[parent];
            heap[parent] = temp;

            i = parent;
        }
        else {
            break;
        }
    }

    printf("Inserted successfully!\n");
}

void deleteMax() {
    if (n == 0) {
        printf("Heap is empty!\n");
        return;
    }

    printf("Deleted element: %d\n", heap[0]);

    heap[0] = heap[n - 1];
    n--;

    // Heapify Down
    int i = 0;

    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < n && heap[left] > heap[largest])
            largest = left;

        if (right < n && heap[right] > heap[largest])
            largest = right;

        if (largest != i) {
            int temp = heap[i];
            heap[i] = heap[largest];
            heap[largest] = temp;

            i = largest;
        }
        else {
            break;
        }
    }
}

void peek() {
    if (n == 0)
        printf("Heap is empty!\n");
    else
        printf("Maximum element: %d\n", heap[0]);
}

void display() {
    if (n == 0) {
        printf("Heap is empty!\n");
        return;
    }

    printf("Heap elements: ");

    for (int i = 0; i < n; i++) {
        printf("%d ", heap[i]);
    }

    printf("\n");
}

int main() {
    int choice, value;

    do {
        printf("\n--- MAX HEAP MENU ---\n");
        printf("1. Insert\n");
        printf("2. Delete Maximum\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insert(value);
                break;

            case 2:
                deleteMax();
                break;

            case 3:
                peek();
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}
