#include<fstream>
#include<iostream>
using namespace std;

int countLines(const string& path){
    ifstream in(path);
    if(!in)return -1;
    int count = 0;
    string line;
    while(getline(in,line)){
        count++;
    }
    return count;
}

void appendLog(const string& msg){
    ofstream out("log.txt",ios::app);
    if(!out)return;
    out<<msg<<endl;
}

void loadLog(const string& path){
    ifstream in(path);
    if(!in)return;
    string line;
    while(getline(in,line)){
        cout<<line<<endl;
    }
}

int main(){
    cout<<"Lines in file: "<<countLines("test.txt")<<endl;
    appendLog("This is a log message.");
    loadLog("test.txt");
    return 0;
}