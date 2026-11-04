#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* next;
};

int main() {
    Node a, b, c;
    a.value = -5; a.next = &b;
    b.value = -1; b.next = &c;
    c.value = -9; c.next = nullptr;

    Node* p = &a;
    int counter=0;
    int max=a.value;
    while (p != nullptr) {
        cout << p->value << " ";
        counter++;
        if(p->value>max)max=p->value;
        p=p->next;
    }
    cout << endl;
    cout<<"count:"<<counter<<endl;
    cout<<"max="<<max<<endl;
    cout<<sizeof(Node)<<endl;
}
