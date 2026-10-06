#include <iostream>
using namespace std;

int main(){
    for(int i =1; i <= 10; i++){
        if(i == 4){
            cout <<"it is rainy ,stop running"<<endl;
            continue;
        }
        if(i == 8){
            cout <<"it is too dark ,stop running"<<endl;
            break;
        }
        cout <<"you have run"<< i <<" rounds"<<endl;
    }
    cout<<"the circle is over"<<endl;

    return 0;
}