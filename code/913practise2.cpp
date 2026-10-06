#include <iostream>
using namespace std;

int main(){
    double a = 20;
    double b = 6;

    int sum = a + b;
    int diff = a - b;
    int prod = a * b;
    double quot = a / b;

    cout << "a + b = " << sum << endl;
    cout << "a - b = " << diff << endl;
    cout << "a * b = " << prod << endl;
    cout << "a / b = " << quot << endl;

    return 0;
}