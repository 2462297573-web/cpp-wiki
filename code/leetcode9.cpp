class Solution {
public:
    bool isPalindrome(int x) {
        vector<int> number;
        if(x<0)return false;
        if(x>0&&x<=9)return true;
        int left;
        if(x>=10){
            while(x>=10){
            left=x%10;
            number.push_back(left);
            x=x/10;
            if(x<10)number.push_back(x);
        }
        for(int i=0;i<number.size()/2;i++){
            if(number[i]!=number[(number.size()-i-1)])return false;
        }
        }
        return true;

        
    }
};