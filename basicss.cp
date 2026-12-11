#include <iostream>
#include <cstdlib>   // for calloc
#include <cstring>   // for strcpy
using namespace std;

struct Student {
    int rollNo;
    char name[50];
    float marks;
    Student* next;
};

int main() {
    Student *syc = nullptr;   // syc = start/head of the list
    Student *last = nullptr;  // last = tail of the list
    Student *student;         // student = pointer used to create each new node

    int n;
    cout << "How many students do you want to add? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        // Allocate memory for a new student using calloc
        student = (Student*) calloc(1, sizeof(Student));

        cout << "\nEnter Roll No: ";
        cin >> student->rollNo;
        cout << "Enter Name: ";
        cin >> student->name;
        cout << "Enter Marks: ";
        cin >> student->marks;

        student->next = nullptr;

        // If list is empty, syc and last both point to the new node
        if (syc == nullptr) {
            syc = student;
            last = student;
        } else {
            // Attach new node after 'last', then move 'last' forward
            last->next = student;
            last = student;
        }
    }

    // Display using syc to walk through the list from the start
    cout << "\nStudent Linked List:\n";
    cout << "======================\n";
    Student* temp = syc;   // temp walks the list so syc/head stays untouched
    int count = 1;
    while (temp != nullptr) {
        cout << "Student " << count << ":\n";
        cout << "  Roll No: " << temp->rollNo << endl;
        cout << "  Name   : " << temp->name << endl;
        cout << "  Marks  : " << temp->marks << endl;
        cout << "----------------------" << endl;
        temp = temp->next;
        count++;
    }

    // Free allocated memory
    temp = syc;
    while (temp != nullptr) {
        Student* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }

    return 0;
}