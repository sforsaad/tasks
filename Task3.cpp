
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int roll;
    string name;
    float marks;
    Node* next;
};

void insertBeginning(Node*& head, int roll, string name, float marks) {
    Node* n = new Node{ roll, name, marks, NULL };

    if (head == NULL) {
        head = n;
        n->next = head;
        return;
    }

    Node* temp = head;

    while (temp->next != head)
        temp = temp->next;

    n->next = head;
    temp->next = n;
    head = n;
}

void insertEnd(Node*& head, int roll, string name, float marks) {
    Node* n = new Node{ roll, name, marks, NULL };

    if (head == NULL) {
        head = n;
        n->next = head;
        return;
    }

    Node* temp = head;

    while (temp->next != head)
        temp = temp->next;

    temp->next = n;
    n->next = head;
}

void insertAfter(Node*& head, int searchRoll,
    int roll, string name, float marks) {

    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        if (temp->roll == searchRoll) {
            Node* n = new Node{ roll, name, marks, temp->next };
            temp->next = n;
            cout << "Student inserted!\n";
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Roll number not found!\n";
}

void deleteStudent(Node*& head, int roll) {
    if (head == NULL) {
        cout << "No student records!\n";
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    do {
        if (temp->roll == roll) {

            if (temp == head && temp->next == head) {
                head = NULL;
            }
            else if (temp == head) {
                Node* last = head;

                while (last->next != head)
                    last = last->next;

                head = head->next;
                last->next = head;
            }
            else {
                prev->next = temp->next;
            }

            delete temp;
            cout << "Student deleted!\n";
            return;
        }

        prev = temp;
        temp = temp->next;

    } while (temp != head);

    cout << "Student not found!\n";
}

void searchStudent(Node* head, int roll) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        if (temp->roll == roll) {
            cout << "\nRoll Number: " << temp->roll;
            cout << "\nName: " << temp->name;
            cout << "\nMarks: " << temp->marks << endl;
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Student not found!\n";
}

void updateStudent(Node* head, int roll) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        if (temp->roll == roll) {

            cout << "Enter new name: ";
            cin.ignore();
            getline(cin, temp->name);

            cout << "Enter new marks: ";
            cin >> temp->marks;

            cout << "Record updated successfully!\n";
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Student not found!\n";
}

void display(Node* head) {
    if (head == NULL) {
        cout << "No records available!\n";
        return;
    }

    Node* temp = head;

    cout << "\n===== STUDENT RECORDS =====\n";
    cout << "Roll\tName\tMarks\n";

    do {
        cout << temp->roll << "\t"
            << temp->name << "\t"
            << temp->marks << endl;

        temp = temp->next;

    } while (temp != head);
}

void statistics(Node* head) {
    if (head == NULL) {
        cout << "No records available!\n";
        return;
    }

    Node* temp = head;

    float highest = head->marks;
    float lowest = head->marks;
    float total = 0;
    int count = 0;

    do {
        if (temp->marks > highest)
            highest = temp->marks;

        if (temp->marks < lowest)
            lowest = temp->marks;

        total += temp->marks;
        count++;

        temp = temp->next;

    } while (temp != head);

    cout << "Highest Marks: " << highest << endl;
    cout << "Lowest Marks: " << lowest << endl;
    cout << "Average Marks: " << total / count << endl;
}

int main() {
    Node* head = NULL;

    int choice, roll, searchRoll;
    string name;
    float marks;

    do {
        cout << "\n===== STUDENT MANAGEMENT =====\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert After Roll Number\n";
        cout << "4. Delete Student\n";
        cout << "5. Search Student\n";
        cout << "6. Update Student\n";
        cout << "7. Display Records\n";
        cout << "8. Calculate Statistics\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter roll number: ";
            cin >> roll;

            cout << "Enter name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter marks: ";
            cin >> marks;

            insertBeginning(head, roll, name, marks);
            break;

        case 2:
            cout << "Enter roll number: ";
            cin >> roll;

            cout << "Enter name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter marks: ";
            cin >> marks;

            insertEnd(head, roll, name, marks);
            break;

        case 3:
            cout << "Enter roll number after which to insert: ";
            cin >> searchRoll;

            cout << "Enter new roll number: ";
            cin >> roll;

            cout << "Enter student name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter marks: ";
            cin >> marks;

            insertAfter(head, searchRoll, roll, name, marks);
            break;

        case 4:
            cout << "Enter roll number to delete: ";
            cin >> roll;
            deleteStudent(head, roll);
            break;

        case 5:
            cout << "Enter roll number to search: ";
            cin >> roll;
            searchStudent(head, roll);
            break;

        case 6:
            cout << "Enter roll number to update: ";
            cin >> roll;
            updateStudent(head, roll);
            break;

        case 7:
            display(head);
            break;

        case 8:
            statistics(head);
            break;

        case 0:
            cout << "Program ended!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    while (head != NULL)
        deleteStudent(head, head->roll);

    return 0;
}
