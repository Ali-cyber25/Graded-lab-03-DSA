#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;

    Node(int value) 
    {
        data = value;
        next = NULL;
    }
};

class Josephus 
{
private:
    Node* head;

public:

    Josephus() 
    {
        head = NULL;
    }

    void createCircle(int n) 
    {
        Node* tail = NULL;

        for (int i = 1; i <= n; i++)
        {
            Node* newNode = new Node(i);
            if (head == NULL) 
            {
                head = newNode;
                tail = newNode;
            }
            else 
            {
                tail->next = newNode;
                tail = newNode;
            }
        }

        tail->next = head;
    }

    void displayCircle()
    {
        if (head == NULL)
            return;

        Node* temp = head;

        do 
        {
            cout << temp->data;

            temp = temp->next;

            if (temp != head)
                cout << " ";

        } while (temp != head);

        cout << endl;
    }

    void showCircle()
    {
        Node* temp = head;

        cout << "\nCreating circle: ";

        do
        {
            cout << temp->data << " -> ";
            temp = temp->next;
        } 
        while (temp != head);

        cout << "(back to " << head->data << ")" << endl;
    }

    void startGame(int n, int start, int skip) 
    {
        createCircle(n);

        Node* current = head;
        Node* previous = NULL;

        while (current->data != start)
        {
            previous = current;
            current = current->next;
        }

        if (previous == NULL) 
        {
            previous = head;

            while (previous->next != head)
            {
                previous = previous->next;
            }
        }

        showCircle();

        cout << "\n--- Game Start ---\n";

        int round = 1;

        while (current->next != current) 
        {
            cout << "\nRound " << round
                << ": Counting... ";

            for (int i = 0; i < skip; i++)
            {
                cout << current->data << " (skip) -> ";

                previous = current;
                current = current->next;
            }

            cout << current->data
                << "  =>  Person " << current->data
                << " is eliminated!" << endl;

            Node* deletedNode = current;

            previous->next = current->next;
            current = current->next;

            if (deletedNode == head)
            {
                head = current;
            }

            delete deletedNode;

            cout << "          Circle now: ";
            displayCircle();

            round++;
        }

        cout << "\n*** GAME OVER ***" << endl;

        cout << "*** SURVIVOR : Person "
            << current->data << " ***" << endl;

        delete current;
        head = NULL;
    }

    void menu()
    {
        int choice;

        do 
        {
            cout << "\n============================" << endl;
            cout << "THE JOSEPHUS PROBLEM" << endl;
            cout << "============================" << endl;

            cout << "MENU:" << endl;
            cout << "  1. Start Game" << endl;
            cout << "  2. Exit" << endl;

            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) 
            {

                int n, start, skip;

                cout << "\nEnter total number of people: ";
                cin >> n;

                if (n <= 0)
                {
                    cout << "Invalid number of people!" << endl;
                    continue;
                }

                cout << "Enter starting person number: ";
                cin >> start;

                if (start < 1 || start > n)
                {
                    cout << "Invalid starting person!" << endl;
                    continue;
                }

                cout << "Enter how many to skip: ";
                cin >> skip;

                if (skip < 0)
                {
                    cout << "Skip cannot be negative!" << endl;
                    continue;
                }

                startGame(n, start, skip);
            }

            else if (choice == 2)
            {
                cout << "\nGoodbye!" << endl;
            }

            else 
            {
                cout << "\nInvalid choice! Try again." << endl;
            }

        } 
        while (choice != 2);
    }

    ~Josephus() 
    {
        if (head != NULL)
        {
            Node* current = head->next;

            while (current != head) 
            {
                Node* temp = current;
                current = current->next;
                delete temp;
            }

            delete head;
        }
    }
};

int main() {

    Josephus game;

    game.menu();

    return 0;
}
