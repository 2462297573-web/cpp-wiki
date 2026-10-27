#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* next;
};

int main() {
    Node a, b, c;
    a.value = 10; a.next = &b;
    b.value = 20; b.next = &c;
    c.value = 30; c.next = nullptr;

    Node* p = &a;
    while (p != nullptr) {
        cout << p->value << " ";
        p=p->next;
    }
    cout << endl;
    cout<<sizeof(Node)<<endl;
}