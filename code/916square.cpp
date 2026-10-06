#include <iostream>
using namespace std;

int calculateVolumn(int a,int b,int c){
    int volumn = a*b*c;
    return volumn;
}

int main(){
    int lenth,width,height;
    cout<<"please enter the lenth,width and height of the box"<<endl;
    cin>>lenth>>width>>height;
    int result = calculateVolumn(lenth,width,height);
    cout<<"the volumn1 of the box is "<<result<<endl;

    return 0;
}