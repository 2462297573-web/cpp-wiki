#include<iostream>
#include<cassert>
#include<string>
#include<vector>
using namespace std;

void test_vector(){
    vector<int> v;
    v.push_back(1);
    v.push_back(2);
    assert(v.size() == 2);
    assert(v[0] == 1);
    v.pop_back();
    assert(v.size()==1);
    cout << "vector test passed" << endl;
}

int main(){
    test_vector();
    cout << "All tests passed" << endl;
    return 0;
}

