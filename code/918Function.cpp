#include <iostream>
using namespace std;

void printArray(int arr[],int size){
    for(int i =0;i<size;i ++){
        cout << arr[i]<<" ";
    }
    cout<<endl;
}

int main(){
    int scores[100];
    int number;
    cout<< "how many numbers do u want to enter?"<<endl;
    cin>> number;
    cout <<"please enter the number u want"<<endl;
    for(int i =0;i<number ;i ++){
        cin>>scores[i];
    }

    printArray(scores,number);

    return 0;
}