
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertAtBeginning(Node*& head, int value) {
    Node* newNode = new Node{ value, NULL };

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    newNode->next = head;
    temp->next = newNode;
    head = newNode;
}

void insertAtEnd(Node*& head, int value) {
    Node* newNode = new Node{ value, NULL };

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    temp->next = newNode;
    newNode->next = head;
}

void insertAtPosition(Node*& head, int value, int pos) {
    if (pos < 1) {
        cout << "Invalid position!\n";
        return;
    }

    if (pos == 1) {
        insertAtBeginning(head, value);
        return;
    }

    Node* temp = head;

    if (temp == NULL) {
        cout << "Invalid position!\n";
        return;
    }

    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;
        if (temp == head) {
            cout << "Invalid position!\n";
            return;
        }
    }

    Node* newNode = new Node{ value, temp->next };
    temp->next = newNode;
}

void deleteFromBeginning(Node*& head) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    if (head->next == head) {
        delete head;
        head = NULL;
        return;
    }

    Node* temp = head;
    Node* last = head;

    while (last->next != head)
        last = last->next;

    head = head->next;
    last->next = head;
    delete temp;
}

void deleteFromEnd(Node*& head) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    if (head->next == head) {
        delete head;
        head = NULL;
        return;
    }

    Node* temp = head;

    while (temp->next->next != head)
        temp = temp->next;

    delete temp->next;
    temp->next = head;
}

void deleteFromPosition(Node*& head, int pos) {
    if (head == NULL || pos < 1) {
        cout << "Invalid position or empty list!\n";
        return;
    }

    if (pos == 1) {
        deleteFromBeginning(head);
        return;
    }

    Node* temp = head;

    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;

        if (temp == head) {
            cout << "Invalid position!\n";
            return;
        }
    }

    if (temp->next == head) {
        cout << "Invalid position!\n";
        return;
    }

    Node* del = temp->next;
    temp->next = del->next;
    delete del;
}

void search(Node* head, int value) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;
    int pos = 1;

    do {
        if (temp->data == value) {
            cout << "Found at position: " << pos << endl;
            return;
        }

        temp = temp->next;
        pos++;
    } while (temp != head);

    cout << "Element not found!\n";
}

void update(Node* head, int pos, int newValue) {
    if (head == NULL || pos < 1) {
        cout << "Invalid position!\n";
        return;
    }

    Node* temp = head;

    for (int i = 1; i < pos; i++) {
        temp = temp->next;

        if (temp == head) {
            cout << "Invalid position!\n";
            return;
        }
    }

    temp->data = newValue;
    cout << "Value updated successfully!\n";
}

int countNodes(Node* head) {
    if (head == NULL)
        return 0;

    int count = 0;
    Node* temp = head;

    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    return count;
}

void display(Node* head) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    cout << "Circular List: ";

    do {
        cout << temp->data << " -> ";
        temp = temp->next;
    } while (temp != head);

    cout << "(Back to Head)\n";
}

int main() {
    Node* head = NULL;
    int choice, value, pos;

    do {
        cout << "\n===== CIRCULAR LINKED LIST =====\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert at Position\n";
        cout << "4. Delete from Beginning\n";
        cout << "5. Delete from End\n";
        cout << "6. Delete from Position\n";
        cout << "7. Search Element\n";
        cout << "8. Update Element\n";
        cout << "9. Count Nodes\n";
        cout << "10. Display List\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            insertAtBeginning(head, value);
            break;

        case 2:
            cout << "Enter value: ";
            cin >> value;
            insertAtEnd(head, value);
            break;

        case 3:
            cout << "Enter value and position: ";
            cin >> value >> pos;
            insertAtPosition(head, value, pos);
            break;

        case 4:
            deleteFromBeginning(head);
            break;

        case 5:
            deleteFromEnd(head);
            break;

        case 6:
            cout << "Enter position: ";
            cin >> pos;
            deleteFromPosition(head, pos);
            break;

        case 7:
            cout << "Enter value to search: ";
            cin >> value;
            search(head, value);
            break;

        case 8:
            cout << "Enter position and new value: ";
            cin >> pos >> value;
            update(head, pos, value);
            break;

        case 9:
            cout << "Total nodes: " << countNodes(head) << endl;
            break;

        case 10:
            display(head);
            break;

        case 0:
            cout << "Program ended!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    while (head != NULL)
        deleteFromBeginning(head);

    return 0;
}
