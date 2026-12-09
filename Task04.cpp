
#include <iostream>
using namespace std;

struct Node {
    int processID;
    int burstTime;
    Node* next;
};

void insertProcess(Node*& head, int id, int burst) {
    if (burst <= 0) {
        cout << "Burst time must be positive!\n";
        return;
    }

    Node* n = new Node{ id, burst, NULL };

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

    cout << "Process added successfully!\n";
}

void displayProcesses(Node* head) {
    if (head == NULL) {
        cout << "No processes available!\n";
        return;
    }

    Node* temp = head;

    cout << "\nProcess ID\tBurst Time\n";

    do {
        cout << temp->processID << "\t\t"
            << temp->burstTime << endl;

        temp = temp->next;

    } while (temp != head);
}

void removeProcess(Node*& head, int id) {
    if (head == NULL) {
        cout << "No processes available!\n";
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    do {
        if (temp->processID == id) {

            if (temp->next == temp) {
                head = NULL;
            }
            else {
                if (temp == head) {
                    Node* last = head;

                    while (last->next != head)
                        last = last->next;

                    head = head->next;
                    last->next = head;
                }
                else {
                    prev->next = temp->next;
                }
            }

            delete temp;
            cout << "Process removed!\n";
            return;
        }

        prev = temp;
        temp = temp->next;

    } while (temp != head);

    cout << "Process not found!\n";
}

void executeRoundRobin(Node*& head, int quantum) {
    if (head == NULL) {
        cout << "No process available!\n";
        return;
    }

    if (quantum <= 0) {
        cout << "Time quantum must be positive!\n";
        return;
    }

    Node* current = head;
    Node* prev = NULL;

    cout << "\n===== EXECUTION STARTED =====\n";

    while (head != NULL) {

        cout << "Process P" << current->processID
            << " is executing.\n";

        if (current->burstTime > quantum) {
            current->burstTime -= quantum;

            cout << "Remaining Burst Time: "
                << current->burstTime << endl;

            prev = current;
            current = current->next;
        }
        else {
            cout << "Process P" << current->processID
                << " completed!\n";

            Node* del = current;

            if (current->next == current) {
                head = NULL;
                current = NULL;
                delete del;
            }
            else {
                if (current == head) {
                    Node* last = head;

                    while (last->next != head)
                        last = last->next;

                    head = head->next;
                    last->next = head;
                    current = head;
                }
                else {
                    prev->next = current->next;
                    current = current->next;
                }

                delete del;
            }
        }

        if (head != NULL) {
            cout << "\nRemaining Processes:\n";
            displayProcesses(head);
        }
    }

    cout << "\nAll processes completed!\n";
}

int main() {
    Node* head = NULL;

    int choice, id, burst, quantum;

    do {
        cout << "\n===== ROUND ROBIN CPU SCHEDULING =====\n";
        cout << "1. Add Process\n";
        cout << "2. Display Processes\n";
        cout << "3. Execute Round Robin\n";
        cout << "4. Remove Process\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter Process ID: ";
            cin >> id;

            cout << "Enter Burst Time: ";
            cin >> burst;

            insertProcess(head, id, burst);
            break;

        case 2:
            displayProcesses(head);
            break;

        case 3:
            cout << "Enter Time Quantum: ";
            cin >> quantum;

            executeRoundRobin(head, quantum);
            break;

        case 4:
            cout << "Enter Process ID to remove: ";
            cin >> id;

            removeProcess(head, id);
            break;

        case 0:
            cout << "Program ended!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    while (head != NULL)
        removeProcess(head, head->processID);

    return 0;
}
