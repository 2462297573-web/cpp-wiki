#include<iostream>
#include<sstream>
using namespace std;

void sumofdigits(string line){
    stringstream ss(line);
    double x,sum=0;
    int count=0;
    int max=0;
    while(ss>>x){
        if(count==0){
            max=x;
        }
        sum+=x;
        count++;
        if(x>max){
            max=x;
        }
        
    }
    stringstream result;
    result<<"count="<<count<<" sum="<<sum<<" max="<<max<<endl;
    cout<<result.str()<<endl;
}

void turn(string line){
    stringstream ss(line);
    string part;
    bool first = true;
    while (getline(ss, part, ',')) {     // 每轮取出一段："12"、"34"、"56"
       if (!first) cout << "-";
       cout << part;
       first = false;
}
cout << endl;                        // 12-34-56
}

int main(){
    string line;
getline(cin, line);            // 读整行："3 7 11 4"
sumofdigits(line);

string src = "12,34,56";
turn(src);

 stringstream ss;

    ss << 1;
    cout << ss.str() << endl;      // 1

    ss.str("");
    ss.clear();

    ss << 2;
    cout << ss.str() << endl;      // 2

    ss.str("");
    ss.clear();

    ss << 3;
    cout << ss.str() << endl;      // 3
return 0;
}