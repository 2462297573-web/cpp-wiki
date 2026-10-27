# 7 · break 与 continue
<!--sub: 一个跳出整个循环，一个只跳过本次 —— 10.10 理论课（二） -->

## 两个作用，一句话分清

| 关键字 | 作用 |
| --- | --- |
| `break` | **立即跳出整个循环 / switch**，后面的轮次全部不做 |
| `continue` | **结束本次循环**，跳过 `continue` 之后剩下的语句，直接进入下一轮 |

## 对照着看输出

```cpp title="break：到 5 就整体收工"
for (int count = 1; count <= 10; count++) {
    if (count == 5)
        break;
    cout << count << " ";
}
```
```
1 2 3 4
```

```cpp title="continue：5 跳过，其余照做"
for (int count = 1; count <= 10; count++) {
    if (count == 5)
        continue;
    cout << count << " ";
}
```
```
1 2 3 4 6 7 8 9 10
```

## 一个很好用的理解技巧：把 continue 翻过来

看到这种形状：

```cpp
for (...) {
    if (条件)
        continue;
    后面语句;
}
```

它等价于：

```cpp
for (...) {
    if (!条件) {
        后面语句;
    }
}
```

例：输出 0 到 9 里不能被 3 整除的数

```cpp
for (int i = 0; i < 10; i++) {
    if (i % 3 == 0)
        continue;
    cout << i << " ";
}
// 1 2 4 5 7 8
```

## 不用 break 也能做到：flag 标志位

```cpp
int flag = 1;
for (int count = 1; count <= 10 && flag; count++) {
    if (count == 5)
        flag = 0;
    else
        cout << count << " ";
}
// 1 2 3 4
```

`flag` 是一个「开关变量」：条件里加一句 `&& flag`，循环内部把它关掉，效果和 `break` 一样。
后面写查找、判断「到底有没有找到」的时候，这种写法非常常用。

## 在 while 里用 continue，要格外小心

```cpp
int i = 0;
while (i < 10) {
    if (i == 5)
        continue;
    i++;            // ← i == 5 的时候，这句话永远轮不到
}
```

`i` 卡在 5 上不动，条件永远成立 → **死循环**。
for 循环没有这个毛病，因为 `i++` 写在括号里，`continue` 跳不过去。**这也是「能写 for 就写 for」的一个实际理由。**

## 小练习

1. 输出 1 到 30，跳过所有 3 的倍数（用 `continue`）。
2. 不停地读入整数，一旦读到 0 就立刻停止，并输出之前所有数的和（用 `while (true)` + `break`）。
3. 用 flag 写法重写第 2 题，不用 `break`。
