#include<iostream>
struct Node {
    int data;
    Node* next;

    Node(int val) : data(val), next(nullptr) {}
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() : head(nullptr) {}
    ~LinkedList() { clear(); } // prevent memory leaks

    void insertFront(int val);
    void insertBack(int val);
    void deleteNode(int val);
    void display() const;
    void clear();
};
void LinkedList::insertFront(int val) {
    Node* newNode = new Node(val);
    newNode->next = head;  // new node points to old head
    head = newNode;        // head now points to new node
}
void LinkedList::insertBack(int val) {
    Node* newNode = new Node(val);
    if (!head) { head = newNode; return; }

    Node* temp = head;
    while (temp->next) temp = temp->next; // walk to last node
    temp->next = newNode;
}
void LinkedList::deleteNode(int val) {
    if (!head) return;

    if (head->data == val) {       // deleting the head
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node* prev = head;
    while (prev->next && prev->next->data != val)
        prev = prev->next;

    if (prev->next) {              // found it
        Node* toDelete = prev->next;
        prev->next = toDelete->next; // bypass the node
        delete toDelete;
    }
}
void LinkedList::display() const {
    Node* temp = head;
    while (temp) {
        std::cout << temp->data;
        if (temp->next) std::cout << " -> ";
        temp = temp->next;
    }
    std::cout << "\n";
}

void LinkedList::clear() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;  // free each node
    }
}
int main() {
    LinkedList ll;

    ll.insertBack(10);
    ll.insertBack(20);
    ll.insertBack(30);
    ll.insertFront(5);

    ll.display();       // 5 -> 10 -> 20 -> 30

    ll.deleteNode(20);
    ll.display();       // 5 -> 10 -> 30

    return 0;           // destructor calls clear() automatically
}