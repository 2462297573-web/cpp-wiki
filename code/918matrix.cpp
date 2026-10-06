#include <iostream>
using namespace std;

int main(){
    int sum = 0;

    int matrix[3][4];

    cout << "please enter 12 numbers"<< endl;
    for (int row =0; row <3; row ++){
        for (int col =0;col < 4;col ++){
            cin >> matrix[row][col];
            sum = sum +matrix[row][col];
        }
    }

    cout <<"the graph u enter is"<<endl;
    for(int row =0;row<3;row ++){
        for (int col =0;col<4;col++){
            cout<<matrix[row][col]<<" ";
        }
        cout<<endl;
    }
    cout<< "the sum of the numbers is " <<sum <<endl;

    return 0;
}