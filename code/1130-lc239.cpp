// LeetCode 239. 滑动窗口最大值（2026-11-30 通过）
// 暴力 O(n·k) → 超时；单调队列 O(n) → 通过
//
// 教训：
//   ① n = 10^5 就是"O(n²) 不行"的信号
//   ② nums.size() - k 是无符号减法，k > size 会下溢
//   ③ 自己写的时候把 push_back 写进了内层循环 → 输出 18 个（应 6 个）
#include <deque>
#include <iostream>
#include <vector>
using namespace std;

vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    vector<int> res;
    deque<int> dq;                              // 存【下标】，对应的值从队首到队尾单调递减

    for (int i = 0; i < (int)nums.size(); i++) {
        // ① 淘汰：队尾那些"值 <= 新元素"的，永远当不了最大值了
        while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
        // ② 入队
        dq.push_back(i);
        // ③ 过期：队首下标已经滑出窗口
        if (dq.front() <= i - k) dq.pop_front();
        // ④ 窗口满 k 个后，队首就是当前窗口最大值
        if (i >= k - 1) res.push_back(nums[dq.front()]);
    }
    return res;
}

int main() {
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    auto r = maxSlidingWindow(nums, 3);
    for (int x : r) cout << x << " ";      // 3 3 5 5 6 7
    cout << endl;

    // 递减数组：最大值每轮都会被挤出去，看"次大自动补位"
    vector<int> nums2 = {9, 8, 7, 6, 5};
    auto r2 = maxSlidingWindow(nums2, 3);
    for (int x : r2) cout << x << " ";     // 9 8 7
    cout << endl;
}
