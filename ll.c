#include <stdio.h>
#include <stdlib.h>

typedef struct Student {
    int rollNo;
    char name[50];
    float marks;
    struct Student *next;
} Student;

static Student *syc = NULL;
static Student *last = NULL;

static void discardInputLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void createNode(void) {
    Student *student = (Student *)malloc(sizeof(Student));
    if (student == NULL) {
        printf("Unable to allocate memory for a student.\n");
        return;
    }

    printf("\nEnter Roll No: ");
    if (scanf("%d", &student->rollNo) != 1) {
        printf("Invalid roll number.\n");
        discardInputLine();
        free(student);
        return;
    }

    printf("Enter Name: ");
    if (scanf("%49s", student->name) != 1) {
        printf("Invalid name.\n");
        discardInputLine();
        free(student);
        return;
    }

    printf("Enter Marks: ");
    if (scanf("%f", &student->marks) != 1) {
        printf("Invalid marks.\n");
        discardInputLine();
        free(student);
        return;
    }

    student->next = NULL;
    if (syc == NULL) {
        syc = student;
        last = student;
    } else {
        last->next = student;
        last = student;
    }
    printf("Student added successfully!\n");
}

static void displayAll(void) {
    if (syc == NULL) {
        printf("\nList is empty.\n");
        return;
    }

    Student *temp = syc;
    int count = 1;
    printf("\nStudent Linked List:\n======================\n");
    while (temp != NULL) {
        printf("Student %d:\n", count);
        printf("  Roll No: %d\n", temp->rollNo);
        printf("  Name   : %s\n", temp->name);
        printf("  Marks  : %g\n", temp->marks);
        printf("----------------------\n");
        temp = temp->next;
        count++;
    }
}

static void readOne(void) {
    int roll;
    printf("\nEnter Roll No to search: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        discardInputLine();
        return;
    }

    Student *temp = syc;
    while (temp != NULL) {
        if (temp->rollNo == roll) {
            printf("\nStudent Found:\n");
            printf("  Roll No: %d\n", temp->rollNo);
            printf("  Name   : %s\n", temp->name);
            printf("  Marks  : %g\n", temp->marks);
            return;
        }
        temp = temp->next;
    }
    printf("Student with Roll No %d not found.\n", roll);
}

static void updateNode(void) {
    int roll;
    char newName[50];
    float newMarks;

    printf("\nEnter Roll No to update: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        discardInputLine();
        return;
    }

    Student *temp = syc;
    while (temp != NULL && temp->rollNo != roll) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Student with Roll No %d not found.\n", roll);
        return;
    }

    printf("Enter new Name: ");
    if (scanf("%49s", newName) != 1) {
        printf("Invalid name.\n");
        discardInputLine();
        return;
    }
    printf("Enter new Marks: ");
    if (scanf("%f", &newMarks) != 1) {
        printf("Invalid marks.\n");
        discardInputLine();
        return;
    }

    snprintf(temp->name, sizeof(temp->name), "%s", newName);
    temp->marks = newMarks;
    printf("Student updated successfully!\n");
}

static void deleteNode(void) {
    int roll;
    printf("\nEnter Roll No to delete: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        discardInputLine();
        return;
    }

    Student *temp = syc;
    Student *prev = NULL;
    while (temp != NULL && temp->rollNo != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student with Roll No %d not found.\n", roll);
        return;
    }

    if (prev == NULL) {
        syc = temp->next;
        if (syc == NULL) {
            last = NULL;
        }
    } else {
        prev->next = temp->next;
        if (temp == last) {
            last = prev;
        }
    }

    free(temp);
    printf("Student deleted successfully!\n");
}

static void deleteList(void) {
    Student *temp = syc;
    while (temp != NULL) {
        Student *toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    syc = NULL;
    last = NULL;
}

int main(void) {
    int choice;
    do {
        printf("\n===== Student Menu =====\n");
        printf("1. Add Student (Create)\n");
        printf("2. Display All Students (Read All)\n");
        printf("3. Search Student by Roll No (Read One)\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice, try again.\n");
            discardInputLine();
            continue;
        }

        switch (choice) {
            case 1:
                createNode();
                break;
            case 2:
                displayAll();
                break;
            case 3:
                readOne();
                break;
            case 4:
                updateNode();
                break;
            case 5:
                deleteNode();
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    } while (choice != 6);

    deleteList();
    return 0;
}