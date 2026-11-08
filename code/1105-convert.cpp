#include<iostream>
#include<string>
using namespace std;

int main(){
    string s;
    cin >> s;
    int decimal=0;
    int n;
    cin>>n;
    for(int i=0;i<s.size();i++){
        if(s[i]>='0' && s[i]<='9'){
            decimal*=n;
            decimal+=(s[i]-'0');
            
        }
        else if(s[i]>='A' && s[i]<='F'){
            decimal*=n;
            decimal+=(s[i]-'A'+10);
            
        }

    }
    cout<<decimal<<endl;
}