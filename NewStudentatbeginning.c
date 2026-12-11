#include <iostream>
using namespace std;

struct Student {
    int rollNo;
    char name[50];
    float marks;
    Student* next;
};

Student* head = nullptr;   // head = start/head of the list

void insert(int x)
{
    Student* temp = new Student;

    temp->rollNo = x;
    temp->next = head;
    head = temp;
}

void Print()
{
    Student* temp = head;

    cout << "List: ";

    while (temp != nullptr)
    {
        cout << temp->rollNo << " ";
        temp = temp->next;
    }

    cout << endl;
}

int main()
{
    head = nullptr;

    cout << "how many numbers: ";

    int n, i, x;
    cin >> n;

    for (i = 0; i < n; i++)
    {
        cout << "enter a number";
        cin >> x;

        insert(x);
        Print();
    }

    return 0;
}
