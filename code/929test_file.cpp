#include<iostream>
#include<fstream>

using namespace std;

int main(){

    ofstream outputFile("student.txt");

    outputFile<<"yingyingpig 21 0"<<endl;
    outputFile<<"bbpig 1 0"<<endl;

    outputFile.close();
    cout<<"data storation success!"<<endl;
    return 0;

}