#include<iostream>
#include<unordered_map>
using namespace std;

int main(){
    unordered_map<string, int> cnt;
cnt["apple"] = 3;
cnt["pear"]  = 1;
cnt["apple"]++;

cout << "apple: " << cnt["apple"] << endl;        // 4
cout << "count(pear): " << cnt.count("pear") << endl;  // 1
cout << "count(banana): " << cnt.count("banana") << endl;  // 0

if (cnt.find("pear") != cnt.end()) cout << "找到 pear" << endl;

for (auto& p : cnt) cout << p.first << ":" << p.second << endl;
}