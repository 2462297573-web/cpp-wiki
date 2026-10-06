#include <iostream>
#include <string>
using namespace std;

int main() {
    int age;
    string name;
    cout <<"what is your name?" << endl;
    cin >> name;
    cout <<"how old are you?" << endl;
    cin >>age;
    
    cout <<"hi" << name << ", you are " << age << " years old " << endl;
    return 0;
}