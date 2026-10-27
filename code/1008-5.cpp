#include<iostream>
using namespace std;

int main(){
    int a[3];
    int maxscore,minscore;
    for(int i=0;i<3;i++){
        cin>>a[i];
        if(i==0){
            maxscore = a[i];
            minscore = a[i];

        }
        if(a[i]>maxscore){
            maxscore = a[i];
        }
        if(a[i]<minscore){
            minscore = a[i];
        }
    
    }
    cout<<"max="<<maxscore<<endl;
    cout<<"min="<<minscore<<endl;
    return 0;
}