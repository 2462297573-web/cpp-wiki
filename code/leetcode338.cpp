#include<iostream>
#include<vector>
using namespace std;

class Solution {
public:
    vector<int> countBits(int n) {
        vector<int> nums;
        for(int i=0;i<=n;i++){
            if(i==0||i==1)nums.push_back(1);
            if(i>=2){
                int counter=0;
                int m=n;
                while(m>0){
                    if((m&1)==1){
                        counter++;
                        m>>1;
                    }
                }
                nums.push_back(counter);
            }
        
        }
        return nums;
        
    }
};

int main(){
    int x;
    cin>>x;
    Solution n;
    n.countBits(x);
    for(int i=0;i<=x;i++){
        cout<<n.countBits(x)[i]<<" ";
    }
}