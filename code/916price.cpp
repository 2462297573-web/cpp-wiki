#include<iostream>
using namespace std;

int main(){
    double price;
    double kilogram;
    double total;

    cout << "how much is the apple per kilo?" << endl;
    cin >>price;
    cout << "how many kilos do you want to buy?" <<endl;
    cin >> kilogram;
    total = price * kilogram;
    if (total >= 100){
        cout << "u have to pay " << total*0.9 << "cuz if u buy more than 100$ u get 10% discount" << endl;
    }

        else{
            cout << "u have to pay " << total << endl;
        }
    
    return 0;
}