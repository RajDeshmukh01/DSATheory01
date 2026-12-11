#include <stdio.h>   // Standard I/O functions: printf
#include <stdlib.h>  // Standard library functions: malloc, free, NULL

struct node {
    int data;             // Store the value for this list node
    struct node* next;    // Pointer to the next node in the list
};

struct node* head = NULL; // Head pointer to the first node in the list

void insert(int data, int n){
    // Allocate a new node and initialize its data and next pointer
    struct node* temp1 = (struct node*)malloc(sizeof(struct node));
    temp1->data = data;   // Store the new data in the allocated node
    temp1->next = NULL;   // New node does not point to anything yet

    if(n==1){
        // Insert at the beginning when position is 1
        temp1->next = head; // New node points to old head
        head = temp1;       // Head is updated to new node
        return;             // Done with insertion
    }

    // temp2 will traverse to the node just before position n
    struct node* temp2 = head;
    for(int i = 0; i < n-2; i++){
        temp2 = temp2->next; // Move temp2 forward one node at a time
    }

    // Link the new node into the list
    temp1->next = temp2->next; // New node points to node that was previously at n
    temp2->next = temp1;       // Previous node now points to the new node
}

void print() {
    struct node* temp = head; // Start from the head of the list
    while(temp != NULL){
        printf("%d ", temp->data); // Print current node data
        temp = temp->next;          // Move to next node
    }
}

int main(){
    head = NULL;       // Start with an empty list
    insert(2,1);       // Insert 2 at position 1: list becomes 2
    insert(3,2);       // Insert 3 at position 2: list becomes 2->3
    insert(4,1);       // Insert 4 at position 1: list becomes 4->2->3
    insert(5,2);       // Insert 5 at position 2: list becomes 4->5->2->3
    print();           // Print the linked list contents
    return 0;          // Exit program successfully
}   