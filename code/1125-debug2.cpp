// 调试课 #2：这段代码里藏了 5 个错，每个错对应一种不同的报错类型。
// 任务：不许先看下面注释，直接编译，把 5 条 error 抄下来，逐条说"错在哪、怎么改"。
// 改完一处重新编译一次（别一次全改，那样对不上号）。
#include <iostream>
#include <vector>
using namespace std;

class Wrap {
    int data[3];
public:
    Wrap() { for (int i = 0; i < 3; i++) data[i] = i; }
    int& operator[](int i) { return data[i]; }
};

class Counter {
    int count;
public:
    Counter() : count(0) {}
    int get() { return count; }
    void inc() { count++;}
};

int add(int a, int b){
    return a+b;
}

int main() {
    Wrap w;
    w[0] = 9;

    Counter c;
    c.inc();
    cout << c.get() << endl;

    cout << add(1, 2) << endl;

    int* p = new int(5);
    cout << *p << endl;

    return 0;
}
