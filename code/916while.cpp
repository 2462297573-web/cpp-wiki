#include<iostream>
using namespace std;

int main(){
    int count = 1;
    int sum = 0;

    while (count <= 100){
        sum =  sum + count;
        count = count +1;

    }
    cout << "the sum from 1 to 100 is"<< sum << endl;

    return 0;
}