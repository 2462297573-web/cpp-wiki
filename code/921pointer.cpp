#include <iostream>
using namespace std;

void swapNumbers(int *p1, int *p2) {
    int temp = *p2;
    *p2 = *p1;
    *p1 = temp;
}

int main() {
    int a,b;
    cout << "Enter two integers: ";
    cin >> a >> b;

    cout << "Before swapping: a = " << a << ", b = " << b << endl;
    swapNumbers(&a, &b);
    cout << "After swapping: a = " << a << ", b = " << b << endl;

    return 0;
}