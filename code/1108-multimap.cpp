#include<iostream>
#include<map>
using namespace std;

int main(){
    multimap<double,string> m;
    m.insert({85.5,"小明"});
    m.insert({92.0,"小红"});
    m.insert({70.0,"小李"});
    m.insert({85.5,"小刚"});
    for(auto p:m){
        cout<<p.first<<" "<<p.second<<endl;
    }
    auto range=m.equal_range(85.5);
    cout<<"equal_range: ";
    for(auto p=range.first;p!=range.second;p++){
        cout<<p->first<<" "<<p->second<<endl;
    }
    for(auto p=range.first;p!=range.second;p++){
        if(p->second=="小明"){
            m.erase(p);
            break;
        }
    }
    for(auto p:m){
        cout<<p.first<<" "<<p.second<<endl;
    }
    return 0;
}