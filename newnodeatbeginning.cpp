#include <iostream>
using namespace std;

// Structure representing one student node
struct Student {
    int rollNo;             // Student roll number
    char name[50];          // Student name
    float marks;            // Student marks
    Student* next;          // Pointer to the next node
};

// Pointer to the first node of the linked list
Student* head = nullptr;

// Inserts a new student at the beginning of the list
void insert(int x)
{
    // Create a new student node dynamically
    Student* temp = new Student;

    // Store the roll number
    temp->rollNo = x;

    // Link the new node to the current first node
    temp->next = head;

    // Make the new node the first node
    head = temp;
}

// Displays all roll numbers in the linked list
void Print()
{
    Student* temp = head;

    cout << "List: ";

    // Traverse the list until the end
    while (temp != nullptr)
    {
        cout << temp->rollNo << " ";
        temp = temp->next;
    }

    cout << endl;
}

int main()
{
    int n, x;

    cout << "How many numbers: ";
    cin >> n;

    // Read and insert each number
    for (int i = 0; i < n; i++)
    {
        cout << "Enter a number: ";
        cin >> x;

        insert(x);
        Print();
    }

    // Release dynamically allocated memory
    while (head != nullptr)
    {
        Student* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}