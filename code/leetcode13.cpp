class Solution {
public:
    // 辅助函数：把罗马字符转换成对应的整数
    int getValue(char c) {
        switch(c) {
            case 'I': return 1;
            case 'V': return 5;
            case 'X': return 10;
            case 'L': return 50;
            case 'C': return 100;
            case 'D': return 500;
            case 'M': return 1000;
            default: return 0;
        }
    }

    int romanToInt(string s) {
        int sum = 0;
        int n = s.length();
        
        // 遍历字符串中的每一个字符
        for (int i = 0; i < n; i++) {
            int currentVal = getValue(s[i]);
            
            // 如果当前字符不是最后一个字符，并且它比右边的字符小
            // 注意这里 i + 1 < n 是为了防止数组越界（类似你上次遇到的错误）
            if (i + 1 < n && currentVal < getValue(s[i + 1])) {
                sum -= currentVal; // 减去当前值
            } else {
                sum += currentVal; // 否则加上当前值
            }
        }
        
        return sum;
    }
};