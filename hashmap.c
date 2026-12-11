
#include <stdio.h>
#include <string.h>
#define SIZE 10

struct Data {
    int key;
    char value[30];
};

struct Data hashTable[SIZE];oiu

int status[SIZE] = {0};

int hashFunction(int key) {
    return key % SIZE;
}

// INSERT
void insert(int key, char value[]) {
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (status[pos] == 1 && hashTable[pos].key == key) {
            printf("Key already exists!\n");
            return;
        }

        if (status[pos] == 0 || status[pos] == 2) {
            hashTable[pos].key = key;
            strcpy(hashTable[pos].value, value);

            status[pos] = 1;

            printf("Inserted successfully!\n");
            return;
        }
    }

    printf("Hash table is full!\n");
}

// SEARCH
void search(int key) {
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (status[pos] == 0)
            break;

        if (status[pos] == 1 && hashTable[pos].key == key) {
            printf("Key: %d\n", hashTable[pos].key);
            printf("Value: %s\n", hashTable[pos].value);
            return;
        }
    }

    printf("Key not found!\n");
}

// DELETE
void deleteKey(int key) {
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (status[pos] == 0)
            break;

        if (status[pos] == 1 && hashTable[pos].key == key) {
            status[pos] = 2;
            printf("Deleted successfully!\n");
            return;
        }
    }

    printf("Key not found!\n");
}

// DISPLAY
void display() {
    printf("\n--- HASH TABLE ---\n");

    for (int i = 0; i < SIZE; i++) {
        printf("Index %d: ", i);

        if (status[i] == 1) {
            printf("Key = %d, Value = %s\n",
                   hashTable[i].key,
                   hashTable[i].value);
        }
        else if (status[i] == 2) {
            printf("DELETED\n");
        }
        else {
            printf("EMPTY\n");
        }
    }
}

// MAIN
int main() {
    int choice, key;
    char value[30];

    do {
        printf("\n--- HASH MAP MENU ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Display\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter key: ");
                scanf("%d", &key);

                printf("Enter value: ");
                scanf("%29s", value);

                insert(key, value);
                break;

            case 2:
                printf("Enter key: ");
                scanf("%d", &key);

                search(key);
                break;

            case 3:
                printf("Enter key: ");
                scanf("%d", &key);

                deleteKey(key);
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
