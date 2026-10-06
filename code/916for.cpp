#include<iostream>
using namespace std;

int main(){
    int sum = 0;
    int number1;
    cout<< "please enter a number you want, and then i will calculate the sum from 1 to that number"<< endl;
    cin >>number1;
    for(int count = 1; count <= number1; count++){
        sum = sum + count;
    }
    cout << "the sum from 1 to "<< number1 << " is "<< sum << endl;

    return 0;
}