#include<iostream>
using namespace std;

int calculateSum(int limit){
    int sum = 0;
    for(int count =1;count <= limit; count++){
        sum = sum + count;
    }
    limit = 100;
    cout<<"the limit in the function is "<<limit<<endl;
    return sum;
}

int main(){
    int number;
    cout<<"please enter a number you want, and then I will calculate the sum from 1 to that number"<< endl;
    cin >>number;

    int result = calculateSum(number);
    cout << "The sum from 1 to "<< number << " is "<< result << endl;

    cout<<"前台的number是"<<number<<endl;

    return 0;
}