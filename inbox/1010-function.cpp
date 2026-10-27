#include <iostream>
using namespace std;

int maxNum(int a, int b, int c){
    int maxscore=a;
    if(b>maxscore){
        maxscore=b;
    }
    if(c>maxscore){
        maxscore=c;
    }
    return maxscore;
}
int main(){
    int e, f, g;
    cout<<"Please input three numbers:"<<endl;
    cin>>e>>f>>g;
    cout<<"The maximum number is: "<<maxNum(e,f,g)<<endl;

    return 0;
}   