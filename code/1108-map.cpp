#include<iostream>
#include<map>
#include<string>
using namespace std;

int main(){
    map<double,string> byScore;
    byScore[85.5] = "小明";
    byScore[92.0] = "小红";
    byScore[70.0] = "小李";
    for(auto it=byScore.begin();it!=byScore.end();it++){
        cout<<it->first<<" "<<it->second<<endl;
    }
    byScore[85.5] = "小刚";          // 同分，会覆盖
for (auto& p : byScore) cout << p.first << "  " << p.second << endl;
cout << "size = " << byScore.size() << endl;

return 0;
}