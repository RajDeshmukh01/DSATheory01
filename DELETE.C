#include <stdio.h>
#include <stdlib.h>
 struct node {
    int data;
    struct node* next;
 };
struct node* head = NULL; // head = start/head of the list
void Insert(int data) {
    struct node* temp1 = (struct node*)malloc(sizeof(struct node));
    temp1->data = data;
    temp1->next = head;
    head = temp1;
}
void print() {
    struct node* temp = head;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}
void deleteNode(int n) {
    struct node* temp1 = head;
    if (n == 1) {
        head = temp1->next;   // change head
        free(temp1);         // free old head
        return;
    }
    for (int i = 0; i < n - 2; i++) {
        temp1 = temp1->next; // temp1 points to (n-1)th node
    }
    struct node* temp2 = temp1->next; // temp2 points to nth node
    temp1->next = temp2->next;        // unlink the nth node from the list
    free(temp2);                      // free memory
}

int main() {
    head = NULL; // empty list
    Insert(2);
    Insert(3);
    Insert(4);
    Insert(5);
    print();
    int n;
    printf("enter a number to delete: ");
    scanf("%d", &n);
    deleteNode(n);
    print();
}