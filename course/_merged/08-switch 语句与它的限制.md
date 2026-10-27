# 8 · switch 语句（课堂笔记）
<!--sub: 语法、三条限制、贯穿，以及「多个 case 共用一个出口」—— 10.10 理论课（三） -->

## 语法

```cpp
switch (表达式) {
    case 常量1:
        语句;
        break;
    case 常量2:
        语句;
        break;
    default:
        语句;
}
```

## 三条限制（考点）

1. **`switch` 后面的表达式必须是整型、字符型、枚举型** —— 也就是说，它的值能当整数看。
   **不能是浮点型（`double`），也不能是字符串。** 想按分数段分档，就得先想清楚判断对象是什么类型。
2. **`case` 后面必须是常量**，不能是变量；而且**各个 case 的值不能重复**。
3. **`default` 是可选的**，表示所有 case 都不匹配时走这条路。它放在最后时后面可以不写 `break`；放在中间就必须写。

## 例：成绩等级

```cpp
char grade;
cin >> grade;

switch (grade) {
    case 'A':
        cout << "85-100" << endl;
        break;
    case 'B':
        cout << "70-84" << endl;
        break;
    case 'C':
        cout << "60-69" << endl;
        break;
    case 'D':
        cout << "<60" << endl;
        break;
    default:
        cout << "error" << endl;
}
```

注意 `case 'A':` 里的 A 是**字符**，要带单引号——不加单引号那是个变量名，编译不过。

## 去掉 break 会怎样：case 贯穿

```cpp
switch (grade) {
    case 'A':
        cout << "85-100" << endl;
    case 'B':
        cout << "70-84" << endl;
    case 'C':
        cout << "60-69" << endl;
    case 'D':
        cout << "<60" << endl;
}
```

输入 `A`，四条会全部打印出来 —— 这叫 **case 贯穿（fall-through）**。

原因：`case` 只是**入口**，程序进去之后就一路往下走，直到撞上 `break` 或者 `switch` 的右花括号。
**所以每个分支后面都要有 break，除非你故意要贯穿。**

## 故意贯穿：多个 case 共用一段代码

```cpp
switch (grade) {
    case 'a':
    case 'A':
        cout << "85-100" << endl;
        break;
    case 'b':
    case 'B':
        cout << "70-84" << endl;
        break;
}
```

`case 'a':` 后面什么都没写，直接落到 `case 'A':` —— 这样大小写都能匹配。**这是贯穿唯一的正当用法。**

## 什么时候用 switch，什么时候用 if

| 用 if / else | 用 switch |
| --- | --- |
| 判断范围（`score >= 60`） | 判断**几个具体的值**（`'A'`、`1`、`2`） |
| 条件复杂、要把好几个条件组合起来 | 选项离散、互斥、个数不多 |

## 小练习

1. 用 `switch` 写一个简易计算器：输入两个数和一个运算符（`+ - * /`），输出结果。
2. 输入 1 到 7，输出对应的星期英文名，并给 `default` 写一句兜底提示。
3. 把第 2 题的某个 `break` 删掉跑一次，先写预期再跑——亲眼看一次贯穿。
