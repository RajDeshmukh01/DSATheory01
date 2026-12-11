#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* next;
};
struct node* head = NULL; // head = start/head of the list
void Insert(int data) {
    struct node* temp1 = (struct node*)malloc(sizeof(struct node));
    temp1 ->data = data;
    temp1->next = head;
    head = temp1;//similar to stack the head is always pointing to the last inserted node
}

void print() {
    struct node* temp = head;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

struct node* reverse(struct node* head) {
    struct node* prev = NULL;
    struct node* current = head;
    struct node* next = NULL;

    while (current != NULL) {
        next = current->next; // Store next node
        current->next = prev; // Reverse the link
        prev = current;       // Move prev to current
        current = next;       // Move to next node
    }
    head = prev;
    return prev; // New head of the reversed list
}
 int main() {
    head = NULL; // empty list
    Insert(2);
    Insert(3);
    Insert(4);
    Insert(5);
    print();
    head = reverse(head);
    print();
 }
 