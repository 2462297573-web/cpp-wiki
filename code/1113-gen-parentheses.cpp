// LeetCode 22. Generate Parentheses —— 他自己从零写出来的回溯版（2026-11-13）
// 关键：不是"生成所有组合再筛选"，而是"每一步只走合法的路"
#include<iostream>
#include<vector>
#include<string>
using namespace std;

void backtrack(int open, int close, int n, string& cur, vector<string>& res) {
    if ((int)cur.size() == n * 2) {      // ① base case：长度满了，一定合法
        res.push_back(cur);
        return;
    }
    if (open < n) {                      // ② 还能放左括号
        cur.push_back('(');
        backtrack(open + 1, close, n, cur, res);
        cur.pop_back();                  // ← 撤销（回溯的名字来源）
    }
    if (close < open) {                  // ③ 右括号少于左括号，才能放
        cur.push_back(')');
        backtrack(open, close + 1, n, cur, res);
        cur.pop_back();
    }
}

int main() {
    for (int n = 1; n <= 4; n++) {
        string cur;
        vector<string> res;
        backtrack(0, 0, n, cur, res);
        cout << "n=" << n << " 共 " << res.size() << " 个: ";
        for (auto& s : res) cout << s << " ";
        cout << endl;
    }
    return 0;
}
