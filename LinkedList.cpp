#include <iostream>
#include <cstdlib>   // for calloc, free
#include <cstring>   // for strcpy
using namespace std;

struct Student {
    int rollNo;
    char name[50];
    float marks;
    Student* next;
};
struct

Student *syc = nullptr;   // syc = start/head of the list
Student *last = nullptr;  // last = tail of the list

// ---------- CREATE ----------
void createNode() {
    Student *student = (Student*) calloc(1, sizeof(Student));

    cout << "\nEnter Roll No: ";
    cin >> student->rollNo;
    cout << "Enter Name: ";
    cin >> student->name;
    cout << "Enter Marks: ";
    cin >> student->marks;

    student->next = nullptr;

    if (syc == nullptr) {
        syc = student;
        last = student;
    } else {
        last->next = student;
        last = student;
    }
    cout << "Student added successfully!\n";
}

// ---------- READ (display all) ----------
void displayAll() {
    if (syc == nullptr) {
        cout << "\nList is empty.\n";
        return;
    }
    Student* temp = syc;
    int count = 1;
    cout << "\nStudent Linked List:\n======================\n";
    while (temp != nullptr) {
        cout << "Student " << count << ":\n";
        cout << "  Roll No: " << temp->rollNo << endl;
        cout << "  Name   : " << temp->name << endl;
        cout << "  Marks  : " << temp->marks << endl;
        cout << "----------------------" << endl;
        temp = temp->next;
        count++;
    }
}

// ---------- READ (search one by roll no) ----------
void readOne() {
    int roll;
    cout << "\nEnter Roll No to search: ";
    cin >> roll;

    Student* temp = syc;
    while (temp != nullptr) {
        if (temp->rollNo == roll) {
            cout << "\nStudent Found:\n";
            cout << "  Roll No: " << temp->rollNo << endl;
            cout << "  Name   : " << temp->name << endl;
            cout << "  Marks  : " << temp->marks << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Student with Roll No " << roll << " not found.\n";
}

// ---------- UPDATE ----------
void updateNode() {
    int roll;
    cout << "\nEnter Roll No to update: ";
    cin >> roll;

    Student* temp = syc;
    while (temp != nullptr) {
        if (temp->rollNo == roll) {
            cout << "Enter new Name: ";
            cin >> temp->name;
            cout << "Enter new Marks: ";
            cin >> temp->marks;
            cout << "Student updated successfully!\n";
            return;
        }
        temp = temp->next;
    }
    cout << "Student with Roll No " << roll << " not found.\n";
}

// ---------- DELETE ----------
void deleteNode() {
    int roll;
    cout << "\nEnter Roll No to delete: ";
    cin >> roll;

    Student *temp = syc, *prev = nullptr;

    while (temp != nullptr && temp->rollNo != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Student with Roll No " << roll << " not found.\n";
        return;
    }

    if (prev == nullptr) {
        // deleting the first node (head)
        syc = temp->next;
        if (syc == nullptr) {
            last = nullptr;   // list became empty
        }
    } else {
        prev->next = temp->next; // bypass the node to delete
        if (temp == last) {
            last = prev;        // updated tail if needed
        }
    }

    free(temp);
    cout << "Student deleted successfully!\n";
}

// ---------- Free entire list (cleanup) ----------
void deleteList() {
    Student* temp = syc;
    while (temp != nullptr) {
        Student* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    syc = nullptr;
    last = nullptr;
}

// ---------- MENU ----------
int main() {
    int choice;
    do {
        cout << "\n===== Student Menu =====\n";
        cout << "1. Add Student (Create)\n";
        cout << "2. Display All Students (Read All)\n";
        cout << "3. Search Student by Roll No (Read One)\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: createNode(); break;
            case 2: displayAll(); break;
            case 3: readOne(); break;
            case 4: updateNode(); break;
            case 5: deleteNode(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 6);

    deleteList();  // free remaining memory before exit
    return 0;
}