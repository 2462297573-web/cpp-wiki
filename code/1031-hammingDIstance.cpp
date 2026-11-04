#include<iostream>
using namespace std;


class Solution {
public:
    int hammingDistance(int x, int y) {
        int z=x^y;
        int count=0;
        while(z!=0){
            z=z&(z-1);
            count++;
        }
        return count;
    }
};

int main(){
    int a,b;
    cin>>a>>b;
    Solution sol;
    cout<<sol.hammingDistance(a,b)<<endl;
}