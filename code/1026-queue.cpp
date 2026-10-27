#include<iostream>
#include<queue>
#include<vector>
using namespace std;

int main(){
    vector<int> nums{10,20,30,40};
    queue<int> numbers;
    for(int n:nums){
        numbers.push(n);
    }
    while(!numbers.empty()){
        cout<<numbers.front()<<endl;
        numbers.pop();
    }
    return 0;
}    