#include<iostream>
#include<stack>
#include<vector>
using namespace std;

int main(){
    vector<int> nums{10,20,30,40};
    stack<int> numbers;
    for(int n:nums){
        numbers.push(n);
    }
    while(!numbers.empty()){
        cout<<numbers.top()<<endl;
        numbers.pop();
    }
    return 0;
}    