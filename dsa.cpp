#include <iostream>
#include <vector>
#include <list>

using namespace std;

//LINKED LIST
class LinkedList {
private:
    struct Node {
        int data;
        Node* next;

        Node(int d) : data(d), next(nullptr) {}
    };

    Node* head;

public:
    LinkedList() : head(nullptr) {}

    //Destructor to free memory
    ~LinkedList() {
        while(head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    void insert(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    void display() const {
        Node* curr = head;
        while (curr) {
            cout << curr->data << " -> ";
            curr = curr->next;
        }
        cout << "NULL\n";
    }
};

//STACK USING LINKED LIST
class Stack {
private:
    struct Node {
        int data;
        Node* next;

        Node(int d) : data(d), next(nullptr) {}
    };

    Node* topNode;

public:
    Stack() : topNode(nullptr) {}

    ~Stack() {
        while (topNode) {
            pop();
        }
    }

    void push(int value) {
        Node* newNode = new Node(value);
        newNode->next = topNode;
        topNode = newNode;
    }

    void pop() {
        if (!topNode) {
            cout << "Stack is empty\n";
            return;
        }
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }

    void display() const {
        Node* curr = topNode;
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << "\n";
    }
 };

 //BINARY SEARCH TREE
class BST {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;

        Node(int d) : data(d), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insert(Node* node, int value) {
        if (!node) return new Node(value);
        if (value < node->data)
            node->left = insert(node->left, value);
        else
            node->right = insert(node->left, value);
        return node;
    }

    bool search(Node* node, int value) const {
        if (!node) return false;
        if (node->data == value) return true;
        if (value < node->data)
            return search(node->left, value);
        return search(node->right, value);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
public:
    BST() : root(nullptr) {}

    ~BST() {
        destroy(root);
    }

    void insert(int value) {
        root = insert(root, value);
    }

    void search(int value) const {
        cout << (search(root, value) ? "Found\n" : "Not Found\n");
    }

};

//HAS TABLE (CHAINING)
class HashTable {
private:
    static const int SIZE = 10;
    vector<list<int>> table;

    int hash(int key) const {
        return key % SIZE;
    }

public:
    HashTable() : table(SIZE) {}

    void insert(int key) {
        table[hash(key)].push_back(key);
    }

    void search(int key) const {
        int index = hash(key);
        for (int x : table[index]) {
            if( x == key) {
                cout << "Found\n";
                return;
            }
        }
        cout << "Not found!\n";
    }
};

int main() {
    LinkedList list;
    Stack stack;
    BST tree;
    HashTable hashtable;

    int choice, value;

    while (true) {
        cout << "\n=======DATA STRUCTURES MENU=========\n";
        cout << "1) Insert into a linked list\n";
        cout << "2) Push/Pop Stack\n";
        cout << "3) Insert/Search BST\n";
        cout << "4) Hash Table insert/Search\n";
        cout << "5) Quit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Value: ";
            cin >> value;
            list.insert(value);
            list.display();
            break;

        case 2:
            cout << "1) Push 2) Pop : ";
            cin >> choice;
            if (choice == 1) {
                cout << "Enter value: ";
                cin >> value;
                stack.push(value);
            } else {
                stack.pop();
            }
            stack.display();
            break;

        case 3:
            cout << "1) Insert 2) Search : ";
            cin >> choice;
            cout << "Enter Value: ";
            cin >> value;
            if (choice == 1) 
                tree.insert(value);
            else
                tree.search(value);
            break;

        case 4:
            cout << "1) Insert 2) Search : ";
            cin >> choice;
            cout << "Enter key: ";
            cin >> value;
            if (choice == 1)
                hashtable.insert(value);
            else
                hashtable.search(value);
            break;

        case 5:
            cout << "GOODBYE\n";
            return 0;

        default:
            cout << "Invalid Choice\n ";
                
        }
    }
}