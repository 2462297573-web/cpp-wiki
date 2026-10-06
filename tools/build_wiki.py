# -*- coding: utf-8 -*-
"""生成 C++ 学习知识库的数据文件（assets/data.js）"""
import os, re, json, io, sys, time, hashlib

# ================================================================ 配置区
# 代码目录：以后新写的 .cpp 放进这里，更新时会被自动收录
SRC = r"D:\cpp\scripts"
if len(sys.argv) > 1:
    SRC = sys.argv[1]

# 输出目录：脚本所在目录的上一层，也就是 cpp-wiki 文件夹本身
OUT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# 笔记目录：放 .md 文件，每个文件会变成一个页面
NOTES = os.path.join(OUT, "notes")

CODE_DIR = os.path.join(OUT, "code")

# ---------------------------------------------------------------- 读取源码
MISSING = []

def read_src(name):
    """读取源码，自动识别 UTF-8 / GBK。文件不存在时返回 None 而不是崩溃。"""
    p = os.path.join(SRC, name)
    if not os.path.isfile(p):
        if name not in MISSING:
            MISSING.append(name)
        return None, "missing"
    with open(p, "rb") as f:
        b = f.read()
    for enc in ("utf-8", "gbk"):
        try:
            return b.decode(enc), enc
        except UnicodeDecodeError:
            continue
    return b.decode("utf-8", "replace"), "utf-8?"

def cb(*names):
    blocks = []
    for n in names:
        src, enc = read_src(n)
        if src is None:
            blocks.append('```\n（找不到 %s —— 可能被重命名、移动或删除了）\n```' % n)
            continue
        blocks.append('```cpp title="%s"\n%s\n```' % (n, src.rstrip("\n")))
    return "\n\n".join(blocks)

def expand(body):
    def sub(m):
        names = [x.strip() for x in m.group(1).split(",") if x.strip()]
        return cb(*names)
    return re.sub(r"@@CB:([^@]+)@@", sub, body)

PAGES = []
def page(**kw):
    PAGES.append(kw)

# ---------------------------------------------------------------- 总览
page(
    id="home", short="学习地图", title="C++ 学习知识库",
    subtitle="把 `D:\\cpp\\scripts` 里半个多月写下的全部代码，按知识点重新整理成一份可以随时回来翻的网页笔记。",
    tags=["总览"], files=[], 
    body="""
## 你的学习轨迹

从 9 月 13 日写下第一个 `cout`，到 10 月 5 日的冒泡排序，一共 12 个学习日。

| 日期 | 那天写了什么 | 涉及知识点 |
| --- | --- | --- |
| 9.13 | 变量、四则运算 | 变量 / 类型 / 运算符 |
| 9.15 | 投票资格判断、两数求和 | 输入输出 / if-else |
| 9.16 | 1 到 n 求和、算体积、打折 | for / while / 函数 |
| 9.17 | 值传递实验 | 形参是副本 / 引用传递 |
| 9.18 | 成绩统计、矩阵、数组传参 | 数组 / 二维数组 |
| 9.19 | 跑步计数、菜单、星期 | break / continue / switch |
| 9.21 | 交换两个数、成绩统计 | 指针 / vector |
| 9.22 | 学生结构体 | struct |
| 9.23 | 学生信息录入 | struct + vector |
| 9.28 | 学生管理系统 | 综合项目 / CRUD |
| 9.29 | 文件读写 | fstream |
| 10.5 | 冒泡排序 | 算法入门 |

@@STATS@@

## 知识地图

这份笔记按下面 10 个章节展开。第 1~7 章是按知识点重组的代码笔记，每一页都包含三样东西：**这个概念是什么**、**你的原始代码**、**写得好的地方和可以改进的地方**；第 8 章是 10.6 理论课的课堂笔记；第 9 章是答疑原文。

- **1 · 起步** —— 第一个程序、输入输出、变量与运算符
- **2 · 流程控制** —— if-else、for/while、break/continue、switch
- **3 · 函数** —— 函数定义与调用、值传递与引用传递
- **4 · 数组与指针** —— 一维数组、二维数组、数组传参、指针
- **5 · 组合数据** —— vector、结构体
- **6 · 文件与项目** —— 文件读写、学生管理系统
- **7 · 算法起步** —— 冒泡排序
- **8 · 理论课笔记** —— 10.6 那节理论课的课堂笔记：运算符优先级、条件表达式、`sizeof`、
  算法与三种基本结构、`if` 的单/双/多分支，还有 6 道课堂例题
- **9 · 答疑记录** —— 在 DeepSeek 上从零学 C++ 的 **整段对话原文**：126 轮问答、68 张截图，
  从人生第一行 `cout` 一直问到学生管理系统写完，按当时的学习阶段分成 12 段

## 怎么用这份知识库

- 左栏是目录，按章节排好；按 `/` 或 `Ctrl+K` 可以直接搜关键词（中文、文件名、代码里的函数名都能搜到）。
- 想找我当初是怎么问的，搜关键词就行（比如 `targetIndex`、`ios::app`），第 9 章的问答原文也一起搜。
- 每段代码右上角有「复制代码」，可以直接粘回去编译。
- 带 **可以改进** 标记的地方是最值得回看的——那些正是你现在的水平和下一步之间的差距。
- 右上角可以切换夜间模式，设置会被记住。

> 打开方式：双击 `index.html` 就行，不需要联网、不需要装任何东西。

## 还没整理进来的部分

计概的提问记录和思维导图还没进来，见 [[todo|待整理清单]]。

C++ 的提问记录已经**全部**整理进 [[qa-00|第 9 章]]（126 轮问答，原文照录）。
""")

# ---------------------------------------------------------------- 学习方式
page(
    id="study", short="学习方式", title="学习方式：怎么用这份知识库学 C++",
    subtitle="和 Codex 一起训练的四步流程、三条铁律，以及那份「复习清单」。",
    tags=["学习方式"],
    files=[],
    body="""
## 为什么要单独写一页

2026 年 10 月 6 日复盘前三周的学习，发现三个问题：

1. **练习量严重不足** —— 三周写了 824 行代码、31 个文件，平均每个文件 26 行；
   最大的一个程序 169 行，而且里面有明显「把几段代码拼起来」的痕迹。
2. **总结被外包了** —— 一直让 AI 帮忙总结，读到的是别人的压缩结果，记忆痕迹很浅。
3. **几乎没练过调试** —— 整个 20 万字的问答里，「断点」只出现过 1 次、「复盘」0 次。

于是有了下面这套规则。它不是学习方法论，是约束条件。

## 每次训练的四个环节

1. **回忆测验（5 分钟）** —— 从上次的内容里抽 3～5 道小题。不给选项、不给提示，要默写。
2. **代码时间（20 分钟）** —— 自己敲、自己编译、自己跑。AI 只给任务和一个「能跑失败的起点」。
3. **独立练习（15 分钟）** —— 一道比现有水平高一点的变形题。卡住了，要先说清「卡在哪一步、试过什么」。
4. **写总结（5 分钟）** —— 3～5 行，用自己的话。写完之后 AI 才补漏。

## 三条铁律

- 每个程序**跑之前先写下预期输出**，跑完再对答案；不一致就自己找原因。
- 交上来的代码要带**一句你的思路**。没有思路的代码不批改 —— 因为没法判断是不是你自己写的。
- **AI 不给能直接运行的完整答案**，除非你卡了三轮、并且已经把思路说清楚。

## 复习节奏

每学完一个知识点，排进四个时间点：

| 时间点 | 做什么 |
| --- | --- |
| 隔天 | 默写核心代码、说出关键概念 |
| 第 3 天 | 做一道变形题 |
| 第 7 天 | 不看资料，从头写一遍 |
| 第 30 天 | 只看别人的代码，说出问题在哪 |

<note class="tip" title="为什么必须主动回忆">
「昨天学的，第二天打开代码就想不起来」是正常的，遗忘曲线就是这样，再看一遍的效果很差。

有效的是**主动回忆**：合上资料，把代码默写出来，卡住了再去看。费劲的那一下，记忆才真正长进去。
</note>

## 记录在哪

`training\\训练记录.md` —— 每节课的日期、内容、卡点、错题、当前复习清单都在那里。

它不会显示在这个网页里（那还是你自己的一份笔记），但换新窗口的时候，让 AI 先读它，就能接着往下走。

**谁来更新**：每次训练结束（你说「今天到这」），AI 会自动把这次的内容、卡点、错题追加进去，
并刷新复习清单的日期 —— 这是写进规则里的默认动作，不用你提醒。
但你自己那 3～5 行总结要你先写，AI 只补客观部分。

> 说明一点：AI 不会「自己想起来」。它只在对话里行动。所以记录能自动更新，靠的是
> 「训练结束时更新」这条规则，以及可以另外设置的定时提醒。

## 怎么开始一次训练

对这个文件夹说一句：

> 读一下 training 里的训练记录，我们继续

或者直接说想练什么，比如「今天练数组」。
""")

# ---------------------------------------------------------------- 1 · 起步
page(
    id="hello", short="第一个程序与输入输出", title="第一个程序与输入输出",
    subtitle="从 `hello world` 到能跟用户对话：`cout`、`cin`、`main` 函数。",
    tags=["起步", "输入输出"], date="9.13 — 9.15",
    files=["Untitled-1.cpp", "Untitled-3.cpp", "9.15practise2.cpp", "9.15practise.cpp"],
    body="""
## 最小程序的结构

`Untitled-1.cpp` 是所有 C++ 程序的骨架：

@@CB:Untitled-1.cpp@@

逐行拆开看：

1. `#include <iostream>` —— 把「输入输出」这套工具搬进程序。没有它就不能用 `cout` / `cin`。
2. `using namespace std;` —— C++ 把标准库的东西都放在 `std` 这个命名空间里，这句话让你可以直接写 `cout` 而不是 `std::cout`。
3. `int main() { ... }` —— 程序的入口。操作系统运行你的程序时，就从这里的第一行开始执行。
4. `return 0;` —— 告诉系统「我正常结束了」。0 表示成功，非 0 一般表示出错。
5. 每条语句结尾的 `;` —— C++ 用分号断句。**漏分号是最常见的编译错误**，报错信息通常指向下一行，别被骗了。

## 输出：cout 和 <<

`cout` 是「字符输出流」，`<<` 是「把右边的数据塞进左边的流里」。可以连着塞：

```cpp
cout << "hi" << name << ", you are " << age << " years old " << endl;
```

`endl` 有两个作用：**换行**，并且**把缓冲区里的内容立刻推出去**。想省一点性能可以用 `"\\n"` 代替，初学阶段用 `endl` 更直观。

## 输入：cin 和 >>

`Untitled-3.cpp` 是你的第一个「互动程序」：

@@CB:Untitled-3.cpp@@

注意 `cin >> name;` 遇到**空格、Tab、换行**就会停下来。所以输入 `Li Ming` 只会读到 `Li`。想读一整行带空格的文字，要用：

```cpp
getline(cin, name);
```

## 两数求和：完整的输入 → 计算 → 输出

`9.15practise2.cpp` 是最经典的入门结构：

@@CB:9.15practise2.cpp@@

这三步就是之后所有程序的通用骨架：**拿到数据 → 处理数据 → 输出结果**。

<note class="tip" title="关于那个没写完的文件">
`9.15practise.cpp` 只有 31 字节，内容是：

@@CB:9.15practise.cpp@@

写到 `using name` 就停了——这是半个多月里唯一一个没写完的文件，留着也算一个小小的纪念。
</note>

<note class="good" title="✅ 写得好的地方">
- 变量命名有意义（`number1`、`number2`、`sum`），一眼能看懂在干什么。
- 输入前会先用 `cout` 提示用户要输入什么，这是很好的交互习惯。
- 每个语句的分号、大括号配对都没有出错——这对新手其实不容易。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- `int number1; int number2;` 可以合并写成 `int number1, number2;`，也可以直接在声明时简化。
- `#include <string>` 写进去了，但这里其实没有用到 `string`，属于多余的头文件。
- `sum` 在计算和输出之间没有别的用途，也可以直接 `cout << number1 + number2;`，不过先写中间变量是好习惯，不用改。
</note>

## 小练习

1. 让程序先问名字再问年龄，最后输出 `你好，XX！你今年 N 岁。`
2. 把 `9.15practise2.cpp` 改成可以求差、求积、求商（提示：注意整数除法）。
""")

page(
    id="variables", short="变量、类型与运算符", title="变量、类型与运算符",
    subtitle="`int` 和 `double` 的区别，以及那个把人坑惨的整数除法。",
    tags=["起步", "数据类型"], date="9.13",
    files=["9.13变量.cpp", "9.13practise2.cpp", "916price.cpp"],
    body="""
## 变量就是一个贴了标签的盒子

`9.13变量.cpp` 是最小的例子：

@@CB:9.13变量.cpp@@

`int` 说明这个盒子装的是**整数**，`age` 是标签，`18` 是放进去的东西。C++ 是**静态类型**语言，盒子一旦声明成 `int`，之后就只能装整数。

## 常用类型对照

| 类型 | 装什么 | 例子 |
| --- | --- | --- |
| `int` | 整数 | `18`、`-3`、`1000` |
| `double` | 小数（双精度） | `3.14`、`0.9` |
| `float` | 小数（单精度，精度低） | `3.14f` |
| `char` | 单个字符 | `'A'`、`'7'` |
| `bool` | 真 / 假 | `true`、`false` |
| `string` | 一串文字（需 `#include <string>`） | `"hello"` |

## 运算符：+-*/ 和 %

注意 `9.13practise2.cpp`，这里藏着新手最容易踩的坑：

@@CB:9.13practise2.cpp@@

`a = 20`，`b = 6`，程序输出的 `a / b` 是 **3**，不是 3.33333。

原因：**两个整数相除，结果还是整数，小数部分被直接丢掉**（不是四舍五入，是截断）。

想得到小数，至少要把其中一边变成小数：

```cpp
double quot = a / 2.0;        // 10.0
double quot2 = (double)a / b; // 3.33333
```

**你后来自己把这个坑填上了。** `913practise2.cpp` 是同一段程序改过的版本：

@@CB:913practise2.cpp@@

把 `a`、`b` 声明成 `double` 之后，`a / b` 终于输出了 `3.33333`——这就是类型选择带来的差别。

顺带注意：`sum`、`diff`、`prod` 仍然是 `int`，小数部分照样会被丢掉。只是因为 20+6、20-6、20×6 的结果恰好都是整数，所以看不出问题。如果换成 `20 / 7`，差别就会立刻暴露出来。

还有一个运算符 `%` 取余数，是整数专享：

```cpp
int r = 20 % 6;   // r = 2
```

判断奇偶、循环取位、日期计算都会用到它。

## 实战：带折扣的计价

`916price.cpp` 把类型、输入、判断串了起来：

@@CB:916price.cpp@@

这里 `price`、`kilogram` 都用了 `double`——由于要处理小数金额，选这个类型是对的。如果写成 `int price`，输入 `3.5` 时小数部分会直接丢失，算出来的总价就错了。

<note class="good" title="✅ 写得好的地方">
- 金额相关的变量主动选了 `double`，类型意识是对的。
- `total = price * kilogram;` 先算出总价再判断，避免了重复计算。
- 折扣用 `total * 0.9` 表示，比写 `total - total * 0.1` 简洁。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 输出里 `u have to pay` 这种缩写，在正式程序里建议写成 `You have to pay`，可读性更好。
- `total >= 100` 是个「魔法数字」，如果之后要改成 200 就需要翻代码找。可以在开头写 `const double DISCOUNT_THRESHOLD = 100;`。
- 金额建议输出时控制小数位，`cout << fixed << setprecision(2) << total;`（需要 `#include <iomanip>`），否则会出现 `89.99999` 这种尴尬数字。
</note>

## 命名规范速查

| 写法 | 风格 | 常见场景 |
| --- | --- | --- |
| `maxScore` | 小驼峰（camelCase） | 变量、函数名 |
| `MaxScore` | 大驼峰（PascalCase） | 类名、结构体名 |
| `MAX_SCORE` | 全大写加下划线 | 常量 |
| `max_score` | 下划线 | C 风格 / 标准库内部 |

你现在的 `maxscore`、`maxScore` 两种混用，建议统一成 `maxScore`。
""")

# ---------------------------------------------------------------- 2 · 流程控制
page(
    id="branch", short="条件判断 if / else", title="条件判断：if 和 else",
    subtitle="让程序学会「看情况办事」。",
    tags=["流程控制", "分支"], date="9.15 — 9.16",
    files=["915age.cpp", "916price.cpp"],
    body="""
## if 的基本形状

`915age.cpp` 是一个标准的二选一：

@@CB:915age.cpp@@

结构是这样的：

```
if (条件) {
    // 条件成立时执行
} else {
    // 条件不成立时执行
}
```

**括号里的是条件，大括号里的是要做的事。** 条件成立叫 `true`，不成立叫 `false`。

## 关系运算符

| 运算符 | 含义 | 例子 |
| --- | --- | --- |
| `>` `<` | 大于 / 小于 | `age > 18` |
| `>=` `<=` | 大于等于 / 小于等于 | `age >= 18` |
| `==` | 等于 | `score == 100` |
| `!=` | 不等于 | `day != 0` |

> **新手第一坑**：`==` 是判断相等，`=` 是赋值。写 `if (age = 18)` 不会报错，但会**把 18 赋值给 age**，然后判断 18 是否为真——几乎永远是真的。这种 bug 特别难找。

## 多条件：&& 和 ||

```cpp
if (age >= 18 && age < 60) { ... }   // 两个都成立才算
if (score > 90 || isWinner) { ... }  // 一个成立就算
if (!found) { ... }                  // ! 是「取反」
```

## else if：多路分支

当选项超过两个时，用 `else if` 串起来：

```cpp
if (score >= 90)       cout << "A";
else if (score >= 80)  cout << "B";
else if (score >= 60)  cout << "C";
else                   cout << "D";
```

**顺序很重要。** 判断是从上往下走的，一旦某个条件成立，后面的都会被跳过。所以把大的范围写在前面（先判 `>= 90` 再判 `>= 80`）才能得到正确结果。

## 你的第二个例子

`916price.cpp` 用 `if / else` 处理了打折：

@@CB:916price.cpp@@

<note class="good" title="✅ 写得好的地方">
- `if / else` 的大括号配对、缩进都很整齐。
- `915age.cpp` 里用 `age >= 18` 而不是 `age > 17`，语义更直接。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- `915age.cpp` 只分了「能投票 / 不能投票」两种。如果想把 18 岁以下再细分（比如未成年人），就要用 `else if`——这是很好的下一步练习。
- `916price.cpp` 的输出里 `"u have to pay "` 和数字之间没有空格控制，读起来有点挤，可以写成 `"You have to pay " << total << " dollars"`。
</note>

## 小练习

1. 写一个成绩等级程序：输入 0–100 的分数，输出 A / B / C / D。
2. 写一个判断闰年的程序：能被 4 整除但不能被 100 整除，或者能被 400 整除。
   （提示：这里必须用到 `%` 和 `&&`、`||`。）
""")

page(
    id="loop", short="循环 for / while", title="循环：for 和 while",
    subtitle="让程序重复干活。累加、遍历、计数全靠它。",
    tags=["流程控制", "循环"], date="9.16",
    files=["916for.cpp", "916while.cpp"],
    body="""
## 为什么需要循环

要算 1 到 100 的和，你不会想写 100 行 `sum = sum + 1; sum = sum + 2; ...`。循环让程序自己重复。

## for 循环：次数明确的场景

`916for.cpp` 把 1 到 n 的求和做成了通用的：

@@CB:916for.cpp@@

`for` 的括号里有三段，用分号隔开：

```
for (① 初始化 ; ② 继续条件 ; ③ 每轮结束后做什么)
```

- ① `int count = 1` —— 循环变量从 1 开始
- ② `count <= number1` —— 只要还满足这个条件就继续
- ③ `count++` —— 每轮结束把 count 加 1

执行顺序是 **① → ② → 循环体 → ③ → ② → 循环体 → ③ → …**，直到 ② 不成立就退出。

## while 循环：条件明确的场景

`916while.cpp` 用 `while` 做了同一件事：

@@CB:916while.cpp@@

```
① 先准备好变量
while (② 条件) {
    循环体
    ③ 更新变量
}
```

`while` 把三段拆散了：初始化在循环外，更新写在循环体最后。

> **新手第二坑**：忘了写 ③（`count = count + 1;`），条件永远成立，程序就会**死循环**，只能强制关掉。这是每个人都会经历一次的事故。

## 两种累加器写法的对比

`sum = sum + count;` 和 `sum += count;` 完全等价。还有：

| 写法 | 含义 |
| --- | --- |
| `sum += count` | `sum = sum + count` |
| `sum -= count` | `sum = sum - count` |
| `sum *= 2` | `sum = sum * 2` |
| `count++` | `count = count + 1` |
| `count--` | `count = count - 1` |

## 另一段代码里的循环

`918matrix.cpp` 和 `921practise.cpp` 也大量用了循环——它们分别在本知识库的「二维数组」和「vector」两页里。

<note class="good" title="✅ 写得好的地方">
- `916for.cpp` 没有写死 100，而是让用户输入上限，说明已经在想「怎么让代码更通用」——这是很重要的思维转变。
- `sum` 在循环**外面**初始化为 0，位置正确。（如果写在循环里面，每轮都会被清零，最后结果就是最后一个数。）
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- `916while.cpp` 里 `count = count +1;` 中间少了空格，建议写 `count = count + 1;`，或者直接用 `count++;`。
- 两个程序都只在最后打印结果。测试时可以先在循环里 `cout << count << " " << sum << endl;` 观察每轮的变化，这样能真正看懂累加过程。
</note>

## 小练习

1. 用循环求 1 到 n 之间的**奇数和**。（提示：`if (i % 2 == 1)`）
2. 求 n 的阶乘（1×2×3×…×n）。（提示：`sum` 要改成 `result`，初始值必须是 **1** 而不是 0。）
3. 打印九九乘法表。（提示：两层 for 循环。）
""")

page(
    id="jump", short="break 与 continue", title="break 与 continue",
    subtitle="两个能「打断」循环的关键字，区别一定要分清。",
    tags=["流程控制", "循环"], date="9.19",
    files=["919break.cpp"],
    body="""
## 用跑步来理解

`919break.cpp` 用了一个很形象的比喻：

@@CB:919break.cpp@@

运行结果大致是：

```
you have run 1 rounds
you have run 2 rounds
you have run 3 rounds
it is rainy ,stop running
you have run 5 rounds
you have run 6 rounds
you have run 7 rounds
it is too dark ,stop running
the circle is over
```

## 两者的区别

| 关键字 | 作用 | 用跑步比喻 |
| --- | --- | --- |
| `continue` | **跳过本轮剩下的语句**，直接进入下一轮 | 第 4 圈下雨，跳过这圈不跑，第 5 圈继续 |
| `break` | **直接终止整个循环**，后面的轮次全不执行 | 第 8 圈天黑了，直接收工回家 |

关键差别：`continue` 是「这一圈不算」，`break` 是「今天到此为止」。

## 代码执行的细节

在第 4 圈，程序是这样走的：

1. 进入循环体，`cout << "you have run" << 4 ...` **还没有执行**
2. 先碰到 `if (i == 4)` 成立 → 打印「下雨」→ 执行 `continue`
3. `continue` 让程序**立刻跳到 `i++`**，跳过本轮的 `cout`
4. 所以输出里**没有** `you have run 4 rounds`

第 8 圈同理，但 `break` 会让整个 `for` 结束，所以 9、10 两圈都不再执行，直接打印最后的「the circle is over」。

> **注意**：`break` 和 `continue` 后面写的代码都是**永远不会执行**的。这个例子里顺序写得对（先判断再输出）。

<note class="good" title="✅ 写得好的地方">
- 用「跑步遇到下雨/天黑」来理解 `continue` / `break`，这个类比选得非常好，说明你是真的理解了两个关键字的区别，而不是死记。
- `continue` 和 `break` 都放在了 `cout` 之前，位置正确。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- `cout <<"it is rainy ,stop running"` 里逗号前面的空格应该去掉，写成 `"It is rainy, stop running"`。
- 输出句子首字母建议统一大写，看着更像正式程序。
- 可以试试把 `if (i == 4)` 改成 `if (i % 2 == 0)`，用取余来判断——这能顺便复习 `%`。
</note>

## 小练习

1. 打印 1 到 20，但跳过所有 3 的倍数（用 `continue`）。
2. 从 1 开始累加，问：加到多少时和超过 1000？（用 `while(true)` + `break`）
3. 找出 1 到 100 里第一个能被 7 和 11 同时整除的数（用 `break` 提前结束）。
""")

page(
    id="switch", short="switch 多路分支", title="switch：多路分支和它的坑",
    subtitle="选项很多时比一堆 else if 更清爽——但少写一个 case 会静悄悄地出错。",
    tags=["流程控制", "分支"], date="9.19",
    files=["919switch.cpp", "919week.cpp"],
    body="""
## switch 的形状

`919switch.cpp` 是一个饮料选择器：

@@CB:919switch.cpp@@

结构：

```
switch (表达式) {
    case 值1:
        ...;
        break;
    case 值2:
        ...;
        break;
    default:
        ...;
}
```

和 `if / else` 的分工：

| 用 if / else | 用 switch |
| --- | --- |
| 判断范围（`score >= 60`） | 判断**具体的几个值**（1、2、3） |
| 条件复杂、要组合 `&&` `\\|\\|` | 选项是离散的、互斥的 |

## break 为什么必须有

如果某个 `case` 后面不写 `break`，程序不会停下来，而是**继续往下执行下一个 case**——这叫做「穿透（fall-through）」。

```cpp
case 1:
    cout << "你选了可乐" << endl;   // 忘了 break
case 2:
    cout << "你选了雪碧" << endl;   // 选 1 的人会看到这句
    break;
```

有时候穿透是故意用的（多个 case 共享同一段代码），但绝大多数时候它是 bug。这就是你注释里写的「每个 case 后面通常都要加 break」——这句话记得很准。

## 一个真实的坑：漏写 case 5

`919week.cpp` 是星期判断程序。它的前四个 case 都很整齐，但请看 **case 4 和 case 6 之间**：

@@CB:919week.cpp@@

发现了什么？——**`case 5:` 这三个字符不见了。**

现在的实际行为是：

| 你输入 | 程序输出 | 对不对 |
| --- | --- | --- |
| 1 | It is Monday | ✅ |
| 4 | It is Thursday | ✅ |
| 5 | please input the right day of the week(1-7) | ❌ |
| 6 | It is Saturday | ✅ |

原因：`switch` 只认识 1、2、3、4、6、7 这六个标签。输入 5 时找不到匹配，直接掉进 `default`。

更隐蔽的是这一行：

```cpp
    cout<<"it is Friday"<<endl;
    break;

    case 6:
```

这里的 `cout << "it is Friday"` 紧跟在 `case 4` 的 `break;` 后面，**它没有任何 case 标签**，所以是「永远执行不到的死代码」。编译器一般不会为此报错——这就是为什么这类 bug 特别值得亲手排查一次。

<note class="warn" title="⚠️ 怎么修">
把 `case 4` 和 `case 6` 之间改成：

```cpp
        case 4:
        cout<<"it is Thursday"<<endl;
        break;

        case 5:
        cout<<"it is Friday"<<endl;
        break;

        case 6:
```

改完之后，输入 5 就能正常输出 `it is Friday` 了。
</note>

<note class="good" title="✅ 写得好的地方">
- 每个正常分支都规规矩矩写了 `break`，这个习惯非常对。
- 知道用 `default` 兜底，并且提示信息写明了合法范围 `(1-7)`，比单纯说「输入错误」友好得多。
- `919switch.cpp` 里的注释说明你是**理解了才写的**，不是为了交差。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 除了补上 `case 5:`，建议把每天的输出文字和判断分开：先用 `switch` 只负责判断合法性，再统一输出，代码会更短。
- 星期这种「值 → 文字」的映射，后面可以用数组来做：`string names[7] = {"Monday", ...};` 然后 `cout << names[day-1];` —— 一行顶七个 case。这就是数组的威力，见 [[array|一维数组]]。
- `919switch.cpp` 里 `int choice;` 声明后没初始化，虽然 `cin` 总会覆盖它，但良好的习惯是 `int choice = 0;`。
</note>

## 小练习

1. 给 `919switch.cpp` 加一个 `case 4`「你选了咖啡」。
2. 用 `switch` 写一个简易计算器：输入两个数和一个运算符（+ - * /），输出结果。（提示：`switch` 的判断对象可以是 `char`。）
3. 故意删掉一个 `break` 跑一次，亲眼看看「穿透」的效果。
""")

# ---------------------------------------------------------------- 3 · 函数
page(
    id="function", short="函数基础", title="函数：把代码打包起来",
    subtitle="写一次，用很多次；改一处，到处生效。",
    tags=["函数"], date="9.16",
    files=["916function.cpp", "916square.cpp"],
    body="""
## 为什么要有函数

`916for.cpp` 里那段「从 1 加到 n」的代码，如果程序里要在十个地方用，就得抄十遍。函数把这段代码打包起来，起个名字，之后叫名字就行。

## 函数的三要素

看 `916square.cpp`：

@@CB:916square.cpp@@

```
  返回类型   函数名      参数列表
     ↓        ↓           ↓
    int   calculateVolumn(int a, int b, int c)
    {
        int volumn = a * b * c;   ← 函数体
        return volumn;            ← 返回结果
    }
```

- **返回类型**：这个函数算出什么类型的值。`int` 表示返回整数。不返回任何东西就写 `void`。
- **函数名**：调用时用的名字。
- **参数列表**：外面要传进来什么数据。

调用时写 `函数名(参数)`，比如 `calculateVolumn(lenth, width, height)`，它的值就是 `return` 回来的东西。

## 形参是副本，不是原件

这是理解函数最关键的一点。看 `916function.cpp`：

@@CB:916function.cpp@@

它在函数里写了 `limit = 100;`，然后打印出来。运行结果是：

```
please enter a number you want...
5
the limit in the function is 100
The sum from 1 to 5 is 15
```

**注意最后一行是 `1 to 5`，不是 `1 to 100`。**

因为在 `main` 里，`number` 是 5。调用 `calculateSum(number)` 时，C++ 把 5 这个**值复制**给了函数里的 `limit`。之后函数里怎么改 `limit`，改的都是一份副本，`main` 里的 `number` 照样是 5。

> 记住这句话：**形参是实参的复印件**。在复印件上涂改，原件不会有任何变化。

如果你的本意就是让函数改到外面那个变量，就得用引用（在类型后面加 `&`），见 [[params|值传递与引用传递]]。

<note class="good" title="✅ 写得好的地方">
- 能自己写出「把重复的求和逻辑抽成函数」这一步，说明你已经在用程序员的思路组织代码了。
- `916function.cpp` 这个「函数里改 limit」的试验很有价值——你是主动去试探语言的边界，这比单纯抄代码学得快得多。
- `916square.cpp` 里用了 `int result = calculateVolumn(...)` 接住返回值再输出，思路清晰。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- **拼写**：`calculateVolumn` 应该是 `calculateVolume`（Volume 是「体积」），`lenth` 应该是 `length`。拼错不影响运行，但会影响以后搜索和理解，早点改掉更省事。
- `916function.cpp` 里那句 `cout<<"前台的number是"` 是想印证「外面的 number 没变」，但变量名写成了中文夹英文。建议改成 `cout << "[main] number is still " << number << endl;`，一看就懂。
- 建议把 `calculateSum` 里那句演示用的 `cout` 删掉。函数应该专注计算，把「显示」交给 `main`——这叫「单一职责」。
- 加个 `const`：`int calculateSum(const int limit)` 能防止你不小心在函数里改到形参。
</note>

## 小练习

1. 写一个函数 `int maxOf(int a, int b)` 返回两个数里较大的那个。
2. 写一个函数 `double circleArea(double r)` 算圆面积（π 用 `3.14159` 或 `#include <cmath>` 里的 `M_PI`）。
3. 写一个 `bool isPrime(int n)` 判断质数，然后在 `main` 里打印 1–100 的所有质数。
""")

page(
    id="params", short="值传递与引用传递", title="值传递与引用传递",
    subtitle="为什么函数改不了外面的变量？以及怎么让它改得了。",
    tags=["函数"], date="9.17",
    files=["917copy.cpp"],
    body="""
## 一个精心设计的对比实验

`917copy.cpp` 用两个函数做了对照，这个思路非常对：

@@CB:917copy.cpp@@

预期的输出是：

```
调用后 a = 10
调用后 b = 999
```

**同样的赋值 `x = 999;`，一个改了外面，一个没改。**

## 三种传参方式

| 写法 | 名字 | 函数里改 x，外面会变吗 |
| --- | --- | --- |
| `void f(int x)` | 值传递 | ❌ 不会（x 是副本） |
| `void f(int &x)` | 引用传递 | ✅ 会（x 就是外面那个变量） |
| `void f(int *x)` | 指针传递 | ✅ 会（要写 `*x = 999;`） |

对照代码：

```cpp
void changeCopy(int x)  { x = 999; }   // 改的是副本，外面 a 一直是 10
void changeReal(int &x) { x = 999; }   // x 是 b 的别名，外面 b 变成 999
```

`&` 在这里的意思是「**引用**」——给外面那个变量起了个小名。对 `x` 的所有操作，都在直接操作 `b` 本人。

## 什么时候该用哪个

- **大多数时候用值传递。** 函数只管算，不动外面的东西，程序最好推理、最不容易出 bug。
- **需要「带回结果」时用引用。** 比如 `void getMinMax(vector<int>& v, int& mn, int& mx)`，一次返回两个值。
- **传大对象（vector、string）时用引用加 const。** `void print(const vector<int>& v)` —— 既不复制（快），又保证不改（安全）。

> 这就是为什么 `printArray(int arr[], int size)` 里数组能被改，而 `int x` 不行：数组传给函数时传的是「首地址」，本质上就是指针（详见 [[array-param|数组作为函数参数]]）。

<note class="good" title="✅ 写得好的地方">
- **对照组设计得非常好。** 你没满足于「知道有这两种」，而是写了两段几乎一样的代码去实测差别——这是很扎实的学习方法。
- 变量名 `changeCopy` / `changeReal` 直接点明了意图，比 `f1` / `f2` 好得多。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 可以再加第三个函数做完整闭环：`void changePointer(int *x) { *x = 999; }`，调用 `changePointer(&b);`。这样三种方式就都验证过了，而且会自然过渡到下一章的指针。
- 打印信息建议写成 `cout << "after changeCopy: a = " << a << endl;`，中英混排容易在控制台出现乱码（这个文件本身就是 GBK 编码保存的，换个编辑器打开可能会花屏）。
- 建议统一文件编码。目前你的代码里 UTF-8 和 GBK 混用，中文输出在不同机器上时好时坏。
</note>

## 小练习

1. 写 `void swap(int& a, int& b)` 交换两个整数，在 `main` 里验证。
2. 写 `void addOne(int x)` 和 `void addOneRef(int& x)`，观察区别。
3. 思考题：如果参数是 `vector<int>& v`，函数里 `v.push_back(1)`，外面的 vector 会变长吗？（动手试试。）
""")

# ---------------------------------------------------------------- 4 · 数组与指针
page(
    id="array", short="一维数组", title="一维数组",
    subtitle="一次存一组数据，配上循环就能批量处理。",
    tags=["数组"], date="9.18",
    files=["918array.cpp"],
    body="""
## 数组是什么

一个 `int score;` 只能存一个数。要存 5 个学生的成绩，就需要 5 个变量——或者一个数组：`int scores[5];`

```
scores:  [ 88 ][ 92 ][ 75 ][ 60 ][ 99 ]
下标:       0     1     2     3     4
```

**下标从 0 开始**，所以 5 个元素的合法下标是 0～4。这是 C++ 的规矩，一开始容易记混。

## 你的代码

`918array.cpp` 一次做了四件事：录入、求和、求平均、找最大最小。

@@CB:918array.cpp@@

最值得说的是这一段：

```cpp
if (i==0){
    maxscore = scores[i];
    minscore = scores[i];
}
```

在循环的第一轮，把第一个数同时当作「当前最大」和「当前最小」的初始值。**这个处理是必要且正确的**——因为 `int maxscore;` 声明后里面是内存里的随机值（所谓「垃圾值」），如果直接拿它跟成绩比，结果可能完全错乱。你用 `i==0` 这一轮来初始化，是很聪明的做法。

另一种更简洁的写法是直接声明时就初始化：

```cpp
int maxscore = scores[0];
int minscore = scores[0];
for (int i = 1; i < 5; i++) { ... }   // 从 1 开始，第 0 个已经比过了
```

## 遍历数组的标准骨架

```cpp
for (int i = 0; i < 5; i++) {
    cout << scores[i] << " ";
}
```

注意条件写的是 `i < 5` 而不是 `i <= 5`。**写成 `<=` 就会访问 `scores[5]`，越界**——这是 C++ 里最危险的一类错误，因为它**不一定报错**，而是悄悄读写到别的内存上去，导致莫名其妙的崩溃或错误结果。

后面学了 vector 就可以用更安全的范围 for：

```cpp
for (int s : scores) cout << s << " ";
```

<note class="good" title="✅ 写得好的地方">
- 用 `i==0` 这一轮初始化最大/最小值，避免了「垃圾值」导致的错误结果——这是个真正重要的细节，很多人第一次写都会踩。
- `int scores[5]` 的容量和循环里的 5 对应得上，没有越界。
- 输出分了三段（原数组、平均分、最大最小），条理清楚。
- `sum/5.0` 写成了浮点除法，如果写 `sum/5` 平均分就会被截断成整数——这里你写对了。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- **5 是魔法数字**，出现了 6 次。建议在开头写 `const int N = 5;`，然后统一用 `N`。以后要改成 10 个成绩，只需要改一处。
- `maxscore` 命名建议改成 `maxScore`（小驼峰），和 `minscore` 保持一致。
- 求和的循环和输出的循环可以合并成一个，少写一遍遍历。
- 整个程序是一次性的：只能读一组数据。可以套一层 `while(true)` 做成「继续输入吗？(y/n)」的形式。
</note>

## 小练习

1. 把成绩数组改成可以让用户输入个数（最多 100 个），再统计。
2. 统计有多少个成绩高于平均分。
3. 把数组反转后输出（提示：`swap(scores[i], scores[4-i])`，只交换前一半）。
""")

page(
    id="matrix", short="二维数组", title="二维数组",
    subtitle="表格、矩阵、棋盘——都是二维数组。",
    tags=["数组"], date="9.18",
    files=["918matrix.cpp"],
    body="""
## 二维数组就是「数组的数组」

`int matrix[3][4];` 可以想成一个 3 行 4 列的表格：

```
          col0  col1  col2  col3
row0  [    1     2     3     4  ]
row1  [    5     6     7     8  ]
row2  [    9    10    11    12  ]
```

访问方式：`matrix[行][列]`，比如 `matrix[1][2]` 是第 1 行第 2 列（值是 7）。行列同样**从 0 开始**。

## 你的代码

@@CB:918matrix.cpp@@

这个程序做了三件事：录入 12 个数、按 3×4 打印出来、求和。

## 双层循环是固定套路

```
for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 4; col++) {
        // 处理 matrix[row][col]
    }
}
```

执行顺序是：**外层走一步，内层走完一整圈**。也就是

```
(0,0) (0,1) (0,2) (0,3) → (1,0) (1,1) (1,2) (1,3) → (2,0) ... (2,3)
```

正好是「一行一行、从左到右」的顺序，和人的阅读习惯一致。所以你输出的图形和输入顺序是对应的。

> **命名建议**：这个变量叫 `matrix`（矩阵）其实是数学上的词。在 C++ 语境里叫 `grid` 或 `table` 或 `data` 更自然。

## 二维数组在内存里是「平」的

C++ 的二维数组本质是**按行连成一条线**存的：

```
[1][2][3][4][5][6][7][8][9][10][11][12]
 ← 第0行 →  ← 第1行 →  ← 第2行 →
```

这就是所谓「行优先（row-major）」存储。理解这一点，以后学指针和内存布局会轻松很多。数组名 `matrix` 实际上就是第一行第一个元素的地址，`matrix[row][col]` 会被翻译成「从起点往后数 `row*4 + col` 个」。

<note class="good" title="✅ 写得好的地方">
- 用 `row` / `col` 做循环变量名，比 `i` / `j` 直观得多——一眼就知道哪个在外层、哪个在内层。
- 录入和求和合并在同一次遍历里完成，效率意识不错。
- 输出的双层循环里，内层结束后用 `cout << endl;` 换行，所以打印出来的正好是 3×4 的形状。这个细节处理得对。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 3 和 4 是魔法数字，建议 `const int ROWS = 3, COLS = 4;`。
- 提示信息 `"please enter 12 numbers"` 是写死的。如果行列数改了，提示就错了。可以用 `ROWS * COLS` 动态拼出这个数字。
- 输出里 `"the graph u enter is"` —— 「图」应该是 `grid`/`table`，不是 `graph`。另外 `u` 建议写成 `you`。
- 可以加一个「打印每一行的和」，练习在双层循环里做行级统计。
</note>

## 小练习

1. 打印矩阵的**转置**（行列互换，3×4 变成 4×3）。
2. 求两条对角线之和（如果是方阵）。
3. 用二维数组打印一个 5×5 的乘法表。
""")

page(
    id="array-param", short="数组作为函数参数", title="数组作为函数参数",
    subtitle="为什么传数组还要额外传长度？这个问题的答案通向指针。",
    tags=["数组", "函数"], date="9.18",
    files=["918Function.cpp"],
    body="""
## 你的代码

`918Function.cpp` 把「打印数组」抽成了一个函数：

@@CB:918Function.cpp@@

注意调用方式：`printArray(scores, number);` —— **数组名不带方括号**，然后**额外传了一个 `number` 表示实际有几个元素**。

## 为什么不能只传数组

因为 C++ 的数组传给函数时，**会「退化」成指向第一个元素的指针**。函数拿到的是：

- 起点在哪（第一个元素的地址）
- 但**不知道总共有多少个**

所以在函数内部 `sizeof(arr)` 得到的不是数组总字节数，而是「一个指针的大小」（64 位系统上是 8）。真正想拿长度，只能从外面传进来。

因此下面这两种写法**完全等价**：

```cpp
void printArray(int arr[], int size)    // 看起来像数组
void printArray(int *arr, int size)     // 实际就是指针
```

`int arr[]` 里的方括号**是空的**——写 `int arr[5]` 编译器也不会检查，反而会误导读代码的人。

## 还有一个更重要的问题：越界

```cpp
int scores[100];
int number;
cin >> number;              // 如果用户输入 200 呢？
for (int i = 0; i < number; i++) {
    cin >> scores[i];       // i 到 100 就写到数组外面去了
}
```

`scores` 只能装 100 个，但代码没有拦住 `number > 100` 的情况。这种错误在 C++ 里**不会自动报错**——它会继续往后面的内存上写，可能覆盖别的变量，最后表现为「程序莫名崩溃」或「数据莫名其妙变了」。

至少要加一道保险：

```cpp
if (number > 100) {
    cout << "Too many! Max is 100." << endl;
    return 0;
}
```

而这正是 `vector` 存在的理由：`vector` 会自己记住长度、自己扩容，见 [[vector|vector 动态数组]]。

<note class="good" title="✅ 写得好的地方">
- 主动把打印逻辑抽成函数，避免了在 `main` 里重复写循环——这是很好的代码组织意识。
- 知道要额外传 `size`/`number`，说明你已经感觉到「函数不知道数组有多长」这件事了。
- 函数名 `printArray` 一看就懂，参数名 `arr` / `size` 也符合惯例。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 加上 `number > 100` 的检查（见上文）。
- `size` 用作参数名时会和标准库里的 `std::size` 撞名，建议改成 `count` 或 `length`。
- 可以顺手写一个 `int sumArray(int arr[], int size)`，练习「函数返回计算结果」。
- 提示信息 `"how many numbers do u want to enter?"` 里的 `u` 建议写成 `you`——正式代码里尽量别用缩写。
</note>

## 小练习

1. 写 `double average(int arr[], int size)` 返回平均值。
2. 写 `void reverse(int arr[], int size)` 原地反转数组，然后打印验证。
3. 把 `918array.cpp` 里的「求最大最小」也抽成函数 `int maxOf(int arr[], int size)`，让 `main` 只剩调用。
""")

page(
    id="pointer", short="指针入门", title="指针入门",
    subtitle="地址、解引用、以及「用指针交换两个数」。",
    tags=["指针"], date="9.21",
    files=["921pointer.cpp"],
    body="""
## 先理解「地址」

每个变量在内存里都有一个门牌号，这个门牌号就是**地址**。

```cpp
int a = 10;
cout << &a;      // 0x7ffd4a2b1c3c 这样的地址（& 是「取地址」）
```

而**指针**就是「专门用来存地址的变量」：

```cpp
int *p = &a;     // p 里装的是 a 的地址
```

理解这两个符号：

| 符号 | 名字 | 作用 |
| --- | --- | --- |
| `&a` | 取地址 | 拿到 a 的住址 |
| `*p` | 解引用 | 按地址找过去，拿到住的东西 |

`p` 是一张写着地址的纸条；`*p` 是按这张纸条找过去、把门打开。

## 你的代码

`921pointer.cpp` 用指针实现了两个数的交换：

@@CB:921pointer.cpp@@

关键在这一段：

```cpp
void swapNumbers(int *p1, int *p2) {
    int temp = *p2;    // 把 p2 指向的值（也就是 b）暂存起来
    *p2 = *p1;         // 把 p1 指向的值（a）写进 b 的位置
    *p1 = temp;        // 把暂存的 b 写进 a 的位置
}
```

注意函数里操作的是 `*p1`、`*p2`（**它们指向的内容**），而不是 `p1`、`p2`（地址本身）。这一点是理解指针的关键：

- 写 `p1 = p2;` → 只是让两张纸条指向同一个地方，原来的变量毫发无损
- 写 `*p1 = *p2;` → 把 b 的值**复制到 a 所在的位置**，a 真的被改了

再看调用：`swapNumbers(&a, &b);` —— 要传地址，所以加了 `&`。函数签名说「我要两个 `int*`」，你就得给两个地址。

## 为什么这段代码能改到外面的 a 和 b

回忆 [[params|值传递与引用传递]] 那一页：`changeCopy(int x)` 改不了外面，因为 `x` 是副本。

但这里传的是**地址的副本**——副本（纸条）虽然也是复印件，但它**指向的还是同一个地方**。顺着复印件上的地址找过去，门后面就是真正的 `a` 和 `b`。

> 一句话记住：**值传递传的是内容，指针传递传的是位置。** 内容改了没用，位置改了才生效。

## 引用其实是指针的「语法糖」

用引用写同样的事，代码会短很多：

```cpp
void swapNumbers(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}
// 调用时直接写 swapNumbers(a, b); —— 不用写 &
```

功能完全一样，但省掉了所有 `*` 和 `&`。所以现代 C++ 里，**能用引用就用引用**，指针主要用在：需要表示「可能没有」（`nullptr`）、需要做算术、需要管理动态内存的时候。

<note class="good" title="✅ 写得好的地方">
- 这是你代码里第一次用指针，而且**一次就写对了**——`&a`、`&b` 传地址，函数里用 `*p1` 操作内容，三个环节都没错。
- 用 `int temp` 暂存再交换，顺序没有写反（先存、再覆盖、最后写回），这个顺序如果搞错就会丢掉一个值。
- 函数名 `swapNumbers` 用词准确，参数名 `p1` / `p2` 带 `p` 前缀，一眼能看出是指针。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 建议再加一个用引用实现的版本，写在同一个文件里对比。这样「指针 vs 引用」的区别就彻底记住了。
- 现在两个数必须由用户手动输入。可以再加一层 `while(true)` 做连续测试，不用每次重跑程序。
- 学到这里可以顺手记一句：`std::swap(a, b)` 是标准库早就写好的交换函数，`#include <utility>` 就能直接用。自己实现一遍之后再用它，理解会更深。
</note>

## 小练习

1. 写 `void triple(int *p)` 让指向的数乘以 3。
2. 写一个返回最大值的指针的函数：`int* maxPtr(int *a, int *b)`。
3. 思考题：`int *p;` 之后直接 `*p = 5;` 会发生什么？为什么？（提示：这个指针没有指向任何有效的内存，叫做「野指针」。）
""")

# ---------------------------------------------------------------- 5 · 组合数据
page(
    id="vector", short="vector 动态数组", title="vector：能自己变长的数组",
    subtitle="不用再猜要存几个，装多少自己扩。",
    tags=["容器", "vector"], date="9.21",
    files=["921vector.cpp", "921practise.cpp"],
    body="""
## 数组的两个麻烦

1. **长度必须写死。** `int scores[100];` 你只能存 100 个，存 101 个就越界。
2. **想知道有几个元素，得自己记。** 数组自己不知道。

`vector` 就是来解决问题的：它**能自动扩容**，而且**自己知道长度**。

```cpp
#include <vector>
vector<int> scores;      // 一开始是空的，长度 0
scores.push_back(88);    // 加一个，现在长度 1
scores.push_back(92);    // 再加一个，长度 2
cout << scores.size();   // 2  ← 它自己知道！
```

## 你的代码

`921vector.cpp` 是最基础的使用方式：

@@CB:921vector.cpp@@

三个关键操作：

| 操作 | 作用 |
| --- | --- |
| `scores.push_back(x)` | 在末尾加一个元素（数组自动变长） |
| `scores.size()` | 当前有几个元素 |
| `scores[i]` | 像数组一样按下标访问（0 到 size()-1） |
| `scores.empty()` | 是不是空的（返回 `true` / `false`） |
| `scores.clear()` | 清空所有元素 |

> **注意 `size()` 的类型**：它返回的是 `size_t`（无符号整数），不是 `int`。所以循环变量最好写 `for (size_t i = 0; ...)`，或者在比较时写成 `i < (int)scores.size()`，否则编译器会提示「有符号和无符号比较」的警告。这是个很常见的细节。

## 更进一步：一次算完所有统计

`921practise.cpp` 把求和、最大、最小、平均一次做完，是很实用的一段：

@@CB:921practise.cpp@@

值得看的是这里同时用了两种取值方式：

```cpp
double temp;
cin >> temp;
sum = sum + temp;        // 用刚读进来的 temp
scores.push_back(temp);
...
if(scores[i] > maxScore){ // 用刚存进 vector 的值
    maxScore = scores[i];
}
```

`temp` 和 `scores[i]` 是同一个值的两种拿法，都对（因为 `push_back` 之后马上访问 `scores[i]`）。但混着用容易看花眼，建议统一：

```cpp
double temp;
cin >> temp;
scores.push_back(temp);
sum += temp;
if (i == 0 || temp > maxScore) maxScore = temp;
if (i == 0 || temp < minScore) minScore = temp;
```

用 `i == 0 || ...` 这个写法，就不需要单独写一个 `if(i == 0){...}` 块了。

## 用 vector 比数组好在哪

| | 数组 `int a[100]` | `vector<int>` |
| --- | --- | --- |
| 长度 | 写死，改不了 | 自动增长 |
| 知道长度 | ❌ 要自己记 | ✅ `a.size()` |
| 越界 | 不报错，危险 | `a.at(i)` 会抛异常 |
| 传参 | 要额外传长度 | 直接传，`.size()` 还在 |
| 内存 | 一直在 | 可以 `clear()` 释放 |

**结论：在 C++ 里，能不用裸数组就不用。** `vector` 是默认选择。

<note class="good" title="✅ 写得好的地方">
- 两个程序都正确地用了 `push_back` 加数据、`size()` 取长度，没有越界。
- `921practise.cpp` 里 `sum`、`maxScore`、`minScore` 都声明为 `double`，和读入的 `double temp` 类型一致，避免了类型转换带来的精度问题——这个细节考虑得对。
- `maxScore` / `minScore` 用 `i == 0` 初始化，和 `918array.cpp` 里同样的思路，说明这个技巧你已经内化了。
- 平均数用 `sum/scores.size()` 而不是写死 `n`，更不容易出错。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- `921practise.cpp` 里循环变量 `i` 是 `int`，但 `scores.size()` 是 `size_t`，比较时会有警告。改成 `size_t i = 0` 或者 `(int)scores.size()`。
- 输入过程中反复 `cout << "please enter the number" << endl;` 会刷屏。建议在循环外提示一次 `"Enter " << n << " numbers: "`。
- `double maxScore;` 声明后到 `i == 0` 之前有一段「未初始化」的空档期，虽然没被用到，但养成 `double maxScore = 0;` 的习惯更安全。
- `921vector.cpp` 最后打印时没有加分隔符之外的信息，可以加个 `"You entered N scores: "`，看起来更完整。
</note>

## 小练习

1. 把 `918array.cpp`（成绩统计数组版）用 `vector` 重写一遍，对比代码长度。
2. 写程序：不断读入数字直到用户输入 `0`，然后输出所有数字的和。
   （提示：`while(cin >> x && x != 0) v.push_back(x);`）
3. 找出 vector 里有多少个数大于平均值。
4. 进阶：把 vector 里的数**去重**后输出（提示：对每个数检查前面是否出现过）。
""")

page(
    id="struct", short="结构体 struct", title="结构体：自定义数据类型",
    subtitle="把「一个学生的姓名、年龄、成绩」捆成一个整体。",
    tags=["结构体"], date="9.22 — 9.23",
    files=["922struct_basic.cpp", "923practise.cpp"],
    body="""
## 为什么需要结构体

前面存学生数据，要开三个数组：

```cpp
string names[100];
int ages[100];
double scores[100];
```

问题很明显：**同一个学生的数据散落在三个数组里**，一旦要排序或删除，三个数组必须同步移动，非常容易错位。

结构体把相关的数据打包成一个新类型：

```cpp
struct Student {
    string name;
    int age;
    double score;
};
```

从此 `Student` 就成了和 `int`、`double` 一样的类型，可以声明变量、放进 vector、传给函数。

## 你的代码

`922struct_basic.cpp` 是最标准的结构体 + vector 组合：

@@CB:922struct_basic.cpp@@

关键点：

1. **定义**：`struct Student { ... };` —— 注意结尾的**分号不能少**，这是新手常漏的。
2. **访问成员**：用点号 `.`，比如 `temp.name`、`classList[i].score`。
3. **`Student temp;` 是个临时盒子**：先装满，再 `push_back` 进去。这是录入数据最常用的模式。

## 第二次练习

`923practise.cpp` 又写了一遍同样的结构，说明你确实是靠重复练习把它写熟的：

@@CB:923practise.cpp@@

两次对比可以看出进步：第二次的输入提示更整齐（`name:` / `age:` / `score:`），变量名也从 `n` 变成了有意义的 `number`… 实际上 `923practise.cpp` 里用的是 `n`，而 `922struct_basic.cpp` 里也是 `n`。两段代码结构几乎一样，可以只留一个，把另一个改造成「加一个查找功能」，这样练习的价值更大。

## 结构体 + 函数

结构体可以直接当参数传给函数，这一点比多个数组方便太多：

```cpp
void printStudent(const Student& s) {   // 用 const& 避免复制
    cout << s.name << " " << s.age << " " << s.score << endl;
}

double averageScore(const vector<Student>& list) {
    double sum = 0;
    for (const Student& s : list) sum += s.score;
    return list.empty() ? 0 : sum / list.size();
}
```

`const Student& s` 这个写法值得记住：**`&` 表示不复制（快），`const` 表示函数里不会改它（安全）**。传结构体和 vector 时几乎都这么写。

## 范围 for：遍历的省事写法

```cpp
for (const Student& s : classList) {   // 只读
    cout << s.name << endl;
}
for (Student& s : classList) {         // 要改就加 &
    s.score += 5;
}
```

比 `for (int i = 0; i < classList.size(); i++)` 少一堆下标运算，也不容易越界。

<note class="good" title="✅ 写得好的地方">
- `struct` 定义、`push_back`、按下标访问成员这三步全部正确，结尾分号也没漏。
- 录入时用 `Student temp;` 先组装再放进去，这是最不容易出错的写法。
- `#include <string>` 和 `#include <vector>` 都补上了，没有漏头文件。
- 两遍练习结构一致，说明你已经形成了稳定的「结构体套路」。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 输出没有对齐。`cout << classList[i].name << " " << classList[i].age << ...` 会挤成一行。可以用 `setw` 对齐：

```cpp
#include <iomanip>
cout << left << setw(12) << s.name << setw(6) << s.age << s.score << endl;
```

- `int n;` 建议改成 `int count;`，语义更清楚。
- 两个文件内容重复度很高。建议保留 `922struct_basic.cpp` 作为「标准写法」，把 `923practise.cpp` 改造成带查找/删除的版本——那样就自然过渡到下面那个综合项目了。
- 加一个 `void printList(const vector<Student>& list)` 函数，把输出逻辑从 `main` 里搬出去。
</note>

## 小练习

1. 给 `Student` 加一个 `string id;` 学号字段，重新录入。
2. 写 `Student findByName(const vector<Student>& list, const string& name)` 按姓名查找。
3. 把学生按成绩从高到低排序输出（提示：可以用 [[sort|冒泡排序]]，交换时直接 `swap(classList[i], classList[j])` —— 结构体整体交换，不用管它有几个成员，这就是结构体的好处）。
""")

# ---------------------------------------------------------------- 6 · 文件与项目
page(
    id="file", short="文件读写", title="文件读写",
    subtitle="让数据活到程序关闭之后。",
    tags=["文件", "fstream"], date="9.29",
    files=["929test_file.cpp", "929file_input.cpp", "student.txt"],
    body="""
## 为什么需要文件

之前所有程序都是「关掉就忘」——`vector` 里的数据活在内存里，程序一退出就没了。想让数据留下来，就得写进文件。

## 写文件：ofstream

`929test_file.cpp` 是最小的写文件例子：

@@CB:929test_file.cpp@@

三行就是一整套流程：

```cpp
ofstream outputFile("student.txt");              // ① 打开（不存在就创建）
outputFile << "yingyingpig 21 0" << endl;        // ② 写（用法和 cout 一模一样）
outputFile.close();                              // ③ 关掉
```

**注意 `<<` 的方向和 `cout` 一样**——`ofstream` 就是「指向文件的 cout」。这是 C++ 流设计最优雅的地方：学会了 `cout`，文件输出几乎没有新东西要学。

> `close()` 其实在做两件事：把缓冲区里还没落盘的内容真正写进文件，并释放文件。**忘了 close，最后一段内容可能丢失。**

## 读文件：ifstream

`929file_input.cpp` 把文件读回 `vector<Student>`：

@@CB:929file_input.cpp@@

最精彩的是这个循环：

```cpp
while(inputFile >> temp.name >> temp.age >> temp.score){
    classList.push_back(temp);
}
```

这一行做了三件事：

1. `>>` 从文件里**按空白字符（空格、换行、Tab）切分**，依次读进三个成员。
2. `>>` 本身有返回值——读成功是「真」，读到文件末尾（EOF）或格式不对是「假」。
3. 所以整个表达式可以直接当 `while` 的条件：**只要还能读，就继续读**。

这是 C++ 里读文件的**标准惯用法**，写得非常地道。对应的 `student.txt` 内容正好是三列：

@@CB:student.txt@@

<note class="tip" title="顺带说一个你目录里的文件">
`D:/cpp/scripts/tempCodeRunnerFile.cpp` 是 VS Code 的 Code Runner 插件留下的**临时文件**：

@@CB:tempCodeRunnerFile.cpp@@

它是一段写文件的代码片段，没有 `main`、也编译不了。这种文件可以放心删掉——它只是插件运行代码时的中转产物，下次运行还会重新生成。
</note>

## 常见的坑

| 坑 | 现象 | 解决 |
| --- | --- | --- |
| 文件不存在 | 读出来是空的，不报错 | 检查 `if (!inputFile) { ... }`（你写了 ✅） |
| 路径问题 | 「明明有这个文件啊」 | 相对路径是相对于**程序运行的目录**，不是源码目录 |
| 忘了 close | 最后几行丢失 | 显式 `close()`，或者让它离开作用域自动关 |
| 中文乱码 | 读出来是乱码 | 文件编码（UTF-8 / GBK）要和程序期望的一致 |

关于路径，这是最容易被坑的一条。VS Code 里点运行，工作目录通常是**源码所在目录**或项目根目录；但如果你是双击 `.exe` 运行，工作目录就变成 `.exe` 所在的目录了。同一个程序换个方式启动，就可能找不到文件。

**解决办法**：用绝对路径 `ifstream inputFile("D:/cpp/scripts/student.txt");`，或者把数据文件放在和 `.exe` 同一个目录里。

<note class="good" title="✅ 写得好的地方">
- `while (inputFile >> temp.name >> temp.age >> temp.score)` 这个写法非常标准，一次读一整条记录，天然处理了「文件有多少行」的问题——不用先数行数。
- 打开文件后先检查 `if (!inputFile)` 并给出提示，这是写文件 IO 必须做的事，你没漏。
- 读完主动 `inputFile.close()`，习惯很好。
- 写文件时用 `endl` 正确分行，读的时候才能按行切分。
- `929test_file.cpp` 写数据、`929file_input.cpp` 读数据，两个文件配合起来正好是一对完整实验。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- **编码**：`student.txt` 目前是纯 ASCII，没问题。但如果以后存中文名字，请统一用 UTF-8 保存，并在代码里保持一致，否则会出现乱码。
- 读文件的循环里没有校验数据合法性。如果某一行只有两个字段，`>>` 会读失败并退出循环，剩下的数据被静默丢弃。可以在循环里加个计数，最后打印「成功读取 N 条」——你已经打印了 `classList.size()`，这已经是很好的检查了 ✅。
- 文件名写死了。建议改成从命令行或用户输入获取，或者定义 `const string FILENAME = "student.txt";` 放在开头。
- `929file_input.cpp` 里结构体 `Student` 定义在两处（这个文件和 `928students.cpp`）。理想做法是抽到一个 `student.h` 头文件里 —— 这就是「多文件编程」的第一步。
</note>

## 小练习

1. 写一个程序：把用户输入的 5 句话追加到一个 `notes.txt` 末尾（提示：`ofstream f("notes.txt", ios::app);`，`app` 是 append 追加模式）。
2. 统计 `student.txt` 里有多少行、平均年龄是多少。
3. 把 `student.txt` 读到 vector 后，按成绩排序，再写回一个新文件 `sorted.txt`。
4. 挑战：如果 `student.txt` 里某一行格式不对（比如少了成绩），程序应该怎么处理而不是静默跳过？
""")

page(
    id="project", short="项目：学生管理系统", title="项目实战：学生管理系统",
    subtitle="半个多月里最大的一段代码——把结构体、vector、函数、文件全串起来了。",
    tags=["项目", "综合"], date="9.28",
    files=["928students.cpp", "student.txt"],
    body="""
## 这是你的第一个完整程序

`928students.cpp` 有 200 多行，把前面学的所有东西用上了：

- **结构体** → `Student`
- **vector** → `classList`
- **函数** → `main` 里的四大功能块
- **文件读写** → 启动时加载、修改后保存
- **switch** → 菜单分发
- **循环** → 主循环 + 各种遍历
- **查找** → 按名字线性查找

这已经是一个有「增、查、删、存」的 CRUD 小程序了。

@@CB:928students.cpp@@

## 三个写得特别好的地方

### 1. 用 targetIndex 记下标再删除

```cpp
int targetIndex = -1;   // 用来记录找到的学生在 vector 中的下标
for (int i = 0; i < classList.size(); i++) {
    if (classList[i].name == deleteName) {
        targetIndex = i;
        break;
    }
}
if (targetIndex == -1) { ... 没找到 ... }
```

这是**非常正确的做法**，而且你的注释里也写清楚了「用 targetIndex 来删除，就不会有作用域的问题了」。

如果不这么做，很多人的第一反应是「在循环里直接 `erase`」——那样会出大问题：`erase` 之后，后面的元素会整体前移，`i` 的指向就乱了，可能漏删或越界。**先找到下标，出了循环再删**，是完全正确的模式。

### 2. 找到了先问一句「确认删除」

```cpp
cout << "找到了学生：" << classList[targetIndex].name << endl;
cout << "确认删除请输入1, 取消请输入0: ";
```

**危险操作前要二次确认**，这是真实的软件设计习惯，不是作业里会要求的。你自己想到并且做了。

### 3. 启动时自动加载数据

程序一进来就从 `student.txt` 读入已有数据，并且打印「已加载 N 条学生数据」，让用户知道当前状态。这是有「产品意识」的做法。

## 需要修的三个问题

<note class="warn" title="🐞 问题 1：删除之后没有保存到文件">

`case 1`（添加）里，加完学生会写回文件：

```cpp
classList.push_back(temp);
cout<<"input successfully!";
ofstream outputFile("student.txt");
for (int i = 0; i < classList.size(); i++) { ... }
outputFile.close();
```

但 `case 4`（删除）里，`classList.erase(...)` 之后**没有写文件**。结果是：这次运行中删掉了，下次启动又重新冒出来了。

更麻烦的是，写文件的代码被放到了「输入无效」的分支里：

```cpp
else {
    cout << "输入无效，请重新选择。" << endl;
    ofstream outputFile("student.txt");     // ← 位置错了
    for (int i = 0; i < classList.size(); i++) { ... }
    outputFile.close();
}
```

也就是说：**用户输入 1（确认删除）时数据没保存，输入一个乱码数字时反而保存了。**

修法：把写文件的逻辑抽成一个函数，在「添加后」和「删除后」都调用它。

```cpp
void saveToFile(const vector<Student>& list) {
    ofstream out("student.txt");
    for (size_t i = 0; i < list.size(); i++) {
        out << list[i].name << " " << list[i].age << " " << list[i].score << endl;
    }
    out.close();
}
```

然后 `case 1` 和 `case 4` 各自在改完数据后调用一次 `saveToFile(classList);` 就行。
</note>

<note class="warn" title="🐞 问题 2：加载逻辑写了两遍 if">

```cpp
ifstream inputFile("student.txt");
if(!inputFile){
    cout<<"can't find the file!"<<endl;
}
if (inputFile) {
    ...
}
```

两个 `if` 判断的是同一件事，可以合并成 `if / else`：

```cpp
ifstream inputFile("student.txt");
if (!inputFile) {
    cout << "没有找到 student.txt，将新建一个。" << endl;
} else {
    Student temp;
    while (inputFile >> temp.name >> temp.age >> temp.score) {
        classList.push_back(temp);
    }
    inputFile.close();
    cout << "已加载 " << classList.size() << " 条学生数据。" << endl;
}
```

顺带说：现在这个写法其实是对的（能正常工作），只是读起来绕。另外 `if(!inputFile)` 那一行的缩进顶格写了，而里面又缩进了一大段，看着突兀——建议统一缩进风格。
</note>

<note class="warn" title="🐞 问题 3：main 太长了，该拆函数了">

现在 `main` 里有 200 行，包含了菜单、添加、查看、查找、删除、保存六件事。现在的写法能跑，但会越来越难改。

比如要加一个「按成绩排序」功能，你得在 200 行里找到该插在哪。

建议拆成：

```cpp
void loadFromFile(vector<Student>& list, const string& filename);
void saveToFile(const vector<Student>& list, const string& filename);
void addStudent(vector<Student>& list);
void listStudents(const vector<Student>& list);
void findStudent(const vector<Student>& list);
void deleteStudent(vector<Student>& list);
void showMenu();
```

然后 `main` 会变成非常清爽的样子：

```cpp
int main() {
    vector<Student> classList;
    loadFromFile(classList, "student.txt");

    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: addStudent(classList);    saveToFile(classList, "student.txt"); break;
            case 2: listStudents(classList);  break;
            case 3: findStudent(classList);   break;
            case 4: deleteStudent(classList); saveToFile(classList, "student.txt"); break;
            case 0: cout << "See you next time!" << endl; return 0;
            default: cout << "无效输入，请重新选择" << endl;
        }
    }
}
```

**一眼就能看懂整个程序的流程**——这就是「函数」真正的价值：它让 `main` 变成一份目录。
</note>

## 几个小地方

- `cout<<"score"` 少了冒号，可以写成 `cout << "score: ";`
- `cout<<"input successfully!";` 末尾少了 `endl`，后面紧接着是菜单，会挤在同一行。
- `case 3` 的查找是「读到第一个匹配就停」。如果有同名学生，只会找到第一个。可以改成打印所有匹配。
- 名字如果用 `getline` 读，就能支持带空格的名字了。
- 输入 `age`、`score` 时如果用户输入了字母，`cin` 会进入错误状态，之后所有 `cin` 都失效、程序陷入死循环。这是新手程序最常见的「假死」原因。简单处理：

```cpp
cin >> choice;
if (cin.fail()) {          // 输入了非数字
    cin.clear();           // 清除错误状态
    cin.ignore(10000, '\n'); // 丢掉这一行
    cout << "请输入数字！" << endl;
    continue;
}
```

<note class="good" title="✅ 整体评价">
这是半个多月里最有含金量的一段代码。它不是因为「代码漂亮」而重要，而是因为**你已经独立完成了一个有输入、有存储、有增删查、有错误处理的完整程序**。上面挑出来的问题——保存时机、函数拆分、输入校验——恰好就是「能跑的程序」到「好维护的程序」之间的那道门槛。跨过去，你的水平会上一个台阶。
</note>

## 下一步可以做的三件事

1. **先修 bug**：把保存逻辑抽成 `saveToFile`，在添加和删除后都调用。这是最有价值的一次重构。
2. **再拆函数**：按上面列的签名把 `main` 拆开，感受一下「`main` 变成目录」的效果。
3. **加新功能**：
   - 按成绩排序输出（用 [[sort|冒泡排序]]，`swap(classList[i], classList[j])` 直接交换整个结构体）
   - 修改学生信息
   - 统计（平均分、最高分、及格率）
   - 支持带空格的名字（`getline`）
""")

# ---------------------------------------------------------------- 7 · 算法起步
page(
    id="sort", short="冒泡排序", title="冒泡排序",
    subtitle="你的第一个算法，以及一个很聪明的优化。",
    tags=["算法", "排序"], date="10.5",
    files=["1005bubblesort.cpp"],
    body="""
## 排序要解决的问题

把 `[5, 3, 8, 1]` 变成 `[1, 3, 5, 8]`。看起来简单，但这是计算机科学里最基础也最重要的操作之一。

## 冒泡排序的想法

**反复比较相邻的两个数，如果顺序不对就交换。** 每走完一整轮，最大的数就会被「冒」到最右边——就像水里的气泡往上浮。

第一轮：`[5, 3, 8, 1]`

```
5 > 3 ? 交换 → [3, 5, 8, 1]
5 > 8 ? 不换 → [3, 5, 8, 1]
8 > 1 ? 交换 → [3, 5, 1, 8]     ← 8 到位了
```

第二轮（只管前三个）：`[3, 5, 1, 8]` → `[3, 1, 5, 8]` ← 5 到位了
第三轮：`[3, 1, 5, 8]` → `[1, 3, 5, 8]` ← 3 到位了，完成

## 你的代码

@@CB:1005bubblesort.cpp@@

三段结构：

```cpp
for (size_t i = 0; i < n - 1; i++)          // 一共走 n-1 轮
    for (size_t j = 0; j < n - i - 1; j++)  // 每轮比较到哪
        if (arr[j] > arr[j+1])
            swap(arr[j], arr[j+1]);
```

**为什么内层是 `j < n - i - 1`？**

因为每走完一轮，末尾就多一个已经排好的数。第 i 轮结束时，最后 i+1 个元素已经就位，不用再比。所以比较范围逐轮缩短：`n-1`、`n-2`、`n-3`……

**为什么要 `-1`？** 因为比较的是 `arr[j]` 和 `arr[j+1]`，如果 `j` 能取到 `n-1`，`arr[j+1]` 就变成 `arr[n]` 了——越界。所以 `j` 最多到 `n-2`。

## 你写的优化：提前退出

```cpp
bool swapped = false;
for (...) {
    if (arr[j] > arr[j+1]) {
        swap(arr[j], arr[j+1]);
        swapped = true;
    }
}
if (!swapped) {
    break;      // 这一轮一次都没交换 → 已经有序 → 直接结束
}
```

这个优化非常聪明，值得展开说：

- 如果某一轮里**一次交换都没发生**，说明所有相邻元素都已经是有序的，**整个数组已经排好了**。
- 那就没必要再空跑剩下的轮次，直接 `break`。
- 效果：对「本来就有序」或「接近有序」的数组，冒泡排序从 O(n²) 降到 **O(n)**——一趟就结束。

再加上 `bool` 变量的用法（初始 `false`，一旦交换就设 `true`，最后统一判断），这个模式在以后写「查找是否成功」「是否变化」时会一直用到。

## 但目前这个文件还跑不起来

`1005bubblesort.cpp` 里只有函数定义，**没有 `main`**，所以直接编译会报「找不到入口点」。

要运行它，需要补一个 `main`，比如：

```cpp
int main() {
    int nums[] = {5, 3, 8, 1, 9, 2, 7};
    size_t n = sizeof(nums) / sizeof(nums[0]);   // 算数组长度的小技巧

    bubbleSort(nums, n);

    for (size_t i = 0; i < n; i++) cout << nums[i] << " ";
    cout << endl;
    return 0;
}
```

`sizeof(nums) / sizeof(nums[0])` 是算数组长度的标准技巧：总字节数 ÷ 单个元素的字节数。但注意——**这个技巧只在「数组还没退化成指针」的时候有效**，所以在 `bubbleSort` 函数内部不能这么算（这也是为什么要单独传 `n`，见 [[array-param|数组作为函数参数]]）。

## 一个隐藏的边界问题

```cpp
for (size_t i = 0; i < n - 1; i++)
```

`size_t` 是**无符号**类型（不能表示负数）。如果 `n = 0`，那么 `n - 1` 不会变成 -1，而是**回绕成一个巨大的正整数**（约 1.8×10¹⁹）。于是 `0 < 巨大数` 成立，循环会进入，然后访问 `arr[0]`——**数组是空的，越界了**。

修法很简单，开头加一句：

```cpp
if (n < 2) return;   // 0 个或 1 个元素，本来就「有序」，不用排
```

这个坑很隐蔽，但它是「无符号数减法」这一类 bug 的典型代表，早一点认识它没坏处。

<note class="good" title="✅ 写得好的地方">
- 内外层循环的边界都写对了（`i < n-1`、`j < n-i-1`），这两个 `-1` 是冒泡排序最容易写错的地方，你写对了。
- `swapped` 提前退出优化完全正确，而且放在外层循环里判断、内层循环里设置，位置精准。这个优化不是课本上的入门版本，是你自己多想了一步。
- 用了标准库的 `swap()` 而不是手写三行交换，简洁。
- 参数用了 `size_t` 而不是 `int`，和 `n` 的语义（长度不可能为负）匹配，这个选择是对的。
- 测试数据方面，函数只做排序不做输出，把「显示」留给调用者——**职责分离做得好**。
</note>

<note class="warn" title="⚠️ 可以改进的地方">
- 补一个 `main`，让它能真正跑起来（见上文）。
- 开头加 `if (n < 2) return;`，堵住 `n = 0` 时无符号回绕的坑。
- 建议再写一个打印数组的函数 `void printArray(int arr[], size_t n)`，这样测试多个用例时不用重复写循环。
- 下一步可以对比：同样的排序如果用 `vector<int>&` 做参数，是不是不用再传长度了？（答案是：`arr.size()`。这就是 [[vector|vector]] 的好处。）
</note>

## 小练习

1. 给冒泡排序加一个计数器，统计一共比较了多少次、交换了多少次。用有序数组和逆序数组各跑一次，感受 `swapped` 优化的实际效果。
2. 把排序改成**从大到小**（提示：只需把 `>` 改成 `<`）。
3. 用同样的思路写**选择排序**：每轮找出剩下元素里最小的，和第一个位置交换。
4. 进阶：对 `student.txt` 里的学生按成绩排序，输出排名。这是把 [[struct|结构体]] 和排序结合起来——排序时直接 `swap(students[i], students[j])`，不用管结构体有几个成员。
""")

# ---------------------------------------------------------------- 8 · 理论课笔记
# 这一章是 10.6 理论课的课堂笔记，内容放在 course/ 目录里：一个 .md 一页。
# 文件第一行的「# 标题」是页面标题，紧跟的 <!--sub: ... --> 是副标题。
# 想加新的课堂笔记：照着 course/ 里已有的文件写一个 .md 就行。
COURSE_DIR = os.path.join(OUT, "course")
COURSE_PAGES = []
if os.path.isdir(COURSE_DIR):
    for _fn in sorted(os.listdir(COURSE_DIR)):
        if not _fn.lower().endswith(".md") or _fn.lower() == "readme.md":
            continue
        _path = os.path.join(COURSE_DIR, _fn)
        try:
            _txt = io.open(_path, encoding="utf-8").read()
        except UnicodeDecodeError:
            _txt = io.open(_path, encoding="gbk", errors="replace").read()
        _stem = os.path.splitext(_fn)[0]
        _key = re.sub(r"[^a-z0-9]", "", _stem.split("-")[0].lower())
        if not _key:
            _key = hashlib.sha1(_stem.encode("utf-8")).hexdigest()[:5]
        _pid = "co-" + _key
        _title = _stem
        _h = re.search(r"(?m)^#\s+(.+)$", _txt)
        if _h:
            _title = _h.group(1).strip()
            _txt = _txt[:_h.start()] + _txt[_h.end():]
        _sub = "10.6 理论课 · 课堂笔记"
        _s = re.search(r"(?m)^<!--sub:\s*(.+?)\s*-->\s*$", _txt)
        if _s:
            _sub = _s.group(1).strip()
            _txt = _txt[:_s.start()] + _txt[_s.end():]
        COURSE_PAGES.append(_pid)
        PAGES.append({
            "id": _pid,
            "short": _title,
            "title": _title,
            "subtitle": _sub,
            "tags": ["理论课", "课堂笔记"],
            "files": [],
            "body": _txt.strip(),
        })

# ---------------------------------------------------------------- 9 · 答疑记录
# 这一章是 DeepSeek 上的整段问答原文，内容放在 qa/ 目录里：一个 .md 一页。
# 文件第一行的「# 标题」是页面标题，紧跟的 <!--sub: ... --> 是副标题。
# 想加新的问答：把导出的内容交给 tools/import_deepseek.py 生成新的 md，或者自己手写一个。
QA_DIR = os.path.join(OUT, "qa")
QA_PAGES = []
if os.path.isdir(QA_DIR):
    for _fn in sorted(os.listdir(QA_DIR)):
        if not _fn.lower().endswith(".md") or _fn.lower() == "readme.md":
            continue
        _path = os.path.join(QA_DIR, _fn)
        try:
            _txt = io.open(_path, encoding="utf-8").read()
        except UnicodeDecodeError:
            _txt = io.open(_path, encoding="gbk", errors="replace").read()
        _stem = os.path.splitext(_fn)[0]
        _key = re.sub(r"[^a-z0-9]", "", _stem.split("-")[0].lower())
        if not _key:
            _key = hashlib.sha1(_stem.encode("utf-8")).hexdigest()[:5]
        _pid = "qa-" + _key
        _title = _stem
        _h = re.search(r"(?m)^#\s+(.+)$", _txt)
        if _h:
            _title = _h.group(1).strip()
            _txt = _txt[:_h.start()] + _txt[_h.end():]
        _sub = "DeepSeek 答疑原文"
        _s = re.search(r"(?m)^<!--sub:\s*(.+?)\s*-->\s*$", _txt)
        if _s:
            _sub = _s.group(1).strip()
            _txt = _txt[:_s.start()] + _txt[_s.end():]
        QA_PAGES.append(_pid)
        PAGES.append({
            "id": _pid,
            "short": _title,
            "title": _title,
            "subtitle": _sub,
            "tags": ["答疑记录", "DeepSeek"],
            "files": [],
            "body": _txt.strip(),
        })

# ---------------------------------------------------------------- 附录
page(
    id="todo", short="待整理清单", title="待整理清单",
    subtitle="还差哪些材料，以及它们该放到哪里。",
    tags=["附录"],
    files=[],
    body="""
## 已经整理进来的

- `D:\\cpp\\scripts` 里的全部 **31 个 `.cpp` 源文件**（9.13 — 10.5）
- `student.txt` 数据文件
- 已按知识点重组为 10 个章节，每段代码都配了解读
- 10.6 理论课的课堂笔记：已整理成第 8 章的 5 个页面（运算符与表达式、算法与控制结构、if 分支、课堂例题、小结）
- C++ 提问记录：DeepSeek 分享链接里的**整段对话**，126 轮问答 + 68 张截图，已整理成第 9 章的 13 个页面

## 还没进来的

你在 DeepSeek 窗口里留下的这两类内容，目前还在网页上，没有落到本地文件：

| 内容 | 位置 | 状态 |
| --- | --- | --- |
| C++ 提问记录 | DeepSeek 分享链接 | ✅ 已全部整理进第 9 章 |
| C++ 理论课（10.6） | DeepSeek 分享链接 | ✅ 已整理进第 8 章（5 个页面） |
| 计概提问记录 | DeepSeek 对话窗口 | ⏳ 待导出 |
| C++ / 计概思维导图 | DeepSeek 生成 | ⏳ 待导出 |

> 顺带说明：`C:\\Users\\旅行包\\mindmap_gen` 里那 4 张思维导图（光合作用、有丝分裂、减数分裂、有氧呼吸）是**高中生物**的，和这份 C++ 知识库无关，所以没有放进来。如果生物也想做成一份，那套 Python 脚本可以复用。

## 以后怎么往里加东西

三种办法，按省事程度排：

**办法一：把链接或导出文件丢给我（最省事）**

在 DeepSeek 里点分享、拿到链接，或者导出成 Markdown / JSON / PDF，发给我（文件放到 `D:\\cpp` 下告诉我路径就行）。
我会把它抓下来、去掉界面残留、按阶段切页，再重新生成一次知识库。

**办法二：自己写 Markdown，丢进 `notes` 文件夹**

```
cpp-wiki\\notes\\
```

放进去一个 `.md` 文件，它就会自动变成「我的笔记」章节里的一页。第一行写 `# 标题` 当页面名。
适合记自己的理解、错题、课上笔记。

**办法三：用刚做好的导入脚本（成批的问答）**

```
python -X utf8 tools\\import_deepseek.py 导出文件.json
```

`qa/` 文件夹里现在就是 13 个这样的文件。想调整分页，改 `tools\\import_deepseek.py` 顶部的 `GROUPS` 就行；
想改文字，直接改 `qa/` 里的 `.md`（正文是按轮次存的，很好找）。

改完任何一处，双击 `更新知识库.bat` 重跑一次生成脚本即可。新写的 `.cpp` 放进 `D:\\cpp\\scripts`，也会自动出现在「新收录」里。

## 关于「计概」的建议

计概（计算机概论）的知识点和 C++ 语法不太一样，更适合独立成一本书，比如：

- 计算机组成（CPU / 内存 / 磁盘的关系）
- 数据表示（二进制、补码、字符编码）
- 操作系统基础（进程、内存管理、文件系统）
- 网络基础（IP、TCP、HTTP）

这个知识库的框架已经能直接复用——加一个新章节就行，样式和搜索都是现成的。

## 想加什么功能都可以说

这份知识库目前是纯静态的（双击 `index.html` 就能看，不需要联网）。如果你想，还可以加：

- 在每页底部加「我的笔记」区域
- 加一个「错题本」章节，专门记录编译报错和原因
- 加代码运行结果的截图
- 做成可以放到网上分享的版本
""")

# ---------------------------------------------------------------- 自动收录
def _slug(t):
    """把文件名变成稳定的 ASCII id。中文名会退化成 item，所以再补一段内容哈希防止撞车。"""
    keep = "".join(c.lower() for c in t if (c.isascii() and c.isalnum()) or c in "-_")
    keep = keep.strip("-_") or "item"
    h = hashlib.sha1(t.encode("utf-8")).hexdigest()[:5]
    return keep + "-" + h

# 已经被人工写进讲解的源文件
CURATED = set()
for _p in PAGES:
    for _m in re.finditer(r"@@CB:([^@]+)@@", _p.get("body", "")):
        for _n in _m.group(1).split(","):
            _n = _n.strip()
            if _n:
                CURATED.add(_n)

try:
    _files = sorted(os.listdir(SRC))
except OSError:
    _files = []

def _content_hash(name):
    _p = os.path.join(SRC, name)
    if not os.path.isfile(_p):
        return None
    with open(_p, "rb") as _f:
        return hashlib.sha1(_f.read()).hexdigest()

_curated_hash = {}
for _n in sorted(CURATED):
    _h = _content_hash(_n)
    if _h:
        _curated_hash.setdefault(_h, _n)

# 新出现的 .cpp -> 自动生成一页，保证代码不会丢。
# 但如果它和某个已有文件内容一模一样，就只在附录里记一笔，不单独建页。
DUPLICATES = {}
AUTO_PAGES = []
for _n in _files:
    if not _n.endswith(".cpp") or _n in CURATED:
        continue
    _h = _content_hash(_n)
    if _h and _h in _curated_hash:
        DUPLICATES[_n] = _curated_hash[_h]
        continue
    _pid = "auto-" + _slug(os.path.splitext(_n)[0])
    AUTO_PAGES.append(_pid)
    PAGES.append({
        "id": _pid,
        "short": _n,
        "title": _n,
        "subtitle": "自动收录 · 还没有配备讲解",
        "tags": ["自动收录", "待解读"],
        "files": [_n],
        "body": ("## 原始代码\n\n@@CB:" + _n + "@@\n\n"
                 '<note class="tip" title="这一页是自动生成的">\n'
                 "这个文件是更新知识库时自动发现的，还没有配上解读。\n\n"
                 "想让它变成正式的知识点页面，对 Codex 说一句：「解读 " + _n + "」。\n"
                 "</note>"),
    })

# notes 目录里的 .md -> 每篇变成一页
NOTE_PAGES = []
if os.path.isdir(NOTES):
    for _fn in sorted(os.listdir(NOTES)):
        if not _fn.lower().endswith(".md") or _fn.lower() == "readme.md":
            continue
        _path = os.path.join(NOTES, _fn)
        try:
            _txt = io.open(_path, encoding="utf-8").read()
        except UnicodeDecodeError:
            _txt = io.open(_path, encoding="gbk", errors="replace").read()
        _title = os.path.splitext(_fn)[0]
        _h = re.search(r"^#\s+(.+)$", _txt, re.M)
        if _h:
            _title = _h.group(1).strip()
            _txt = _txt[:_h.start()] + _txt[_h.end():]
        _pid = "note-" + _slug(os.path.splitext(_fn)[0])
        NOTE_PAGES.append(_pid)
        PAGES.append({
            "id": _pid,
            "short": _title,
            "title": _title,
            "subtitle": "我自己写的笔记",
            "tags": ["我的笔记"],
            "files": [],
            "body": _txt.strip(),
        })

DUP_LINES = ""
if DUPLICATES:
    _rows = ["| 这个文件 | 和它内容完全相同的是 |", "| --- | --- |"]
    for _k in sorted(DUPLICATES):
        _rows.append("| `%s` | `%s` |" % (_k, DUPLICATES[_k]))
    DUP_LINES = "\n".join(_rows) + "\n\n上面这些文件的内容与另一个文件完全一致，可以放心删掉其中一份。"

EXTRA_CHAPTERS = []
if NOTE_PAGES:
    EXTRA_CHAPTERS.append({"id": "cn", "title": "我的笔记", "pages": NOTE_PAGES})
if AUTO_PAGES:
    EXTRA_CHAPTERS.append({"id": "ca", "title": "新收录（待解读）", "pages": AUTO_PAGES})

# ---------------------------------------------------------------- 章节结构
CHAPTERS = [
    {"id": "c0", "title": "总览",           "pages": ["home", "study"]},
    {"id": "c1", "title": "1 · 起步",        "pages": ["hello", "variables"]},
    {"id": "c2", "title": "2 · 流程控制",    "pages": ["branch", "loop", "jump", "switch"]},
    {"id": "c3", "title": "3 · 函数",        "pages": ["function", "params"]},
    {"id": "c4", "title": "4 · 数组与指针",  "pages": ["array", "matrix", "array-param", "pointer"]},
    {"id": "c5", "title": "5 · 组合数据",    "pages": ["vector", "struct"]},
    {"id": "c6", "title": "6 · 文件与项目",  "pages": ["file", "project"]},
    {"id": "c7", "title": "7 · 算法起步",    "pages": ["sort"]},
    {"id": "c8", "title": "8 · 理论课笔记", "pages": COURSE_PAGES},
    {"id": "c9", "title": "9 · 答疑记录",   "pages": QA_PAGES},
    {"id": "c10", "title": "10 · 附录",      "pages": ["todo"]},
]
CHAPTER_OF = {}
for ch in CHAPTERS:
    for pid in ch["pages"]:
        CHAPTER_OF[pid] = ch["title"]

# 接上自动生成的章节
CHAPTERS.extend(EXTRA_CHAPTERS)
for ch in EXTRA_CHAPTERS:
    for pid in ch["pages"]:
        CHAPTER_OF[pid] = ch["title"]

# ---------------------------------------------------------------- 源文件清单
DATE_OF = {
    "9.13变量.cpp": "9.13", "9.13practise2.cpp": "9.13", "913practise2.cpp": "9.13",
    "9.15practise.cpp": "9.15", "9.15practise2.cpp": "9.15", "915practise2.cpp": "9.15",
    "915age.cpp": "9.15",
    "916for.cpp": "9.16", "916function.cpp": "9.16", "916price.cpp": "9.16",
    "916square.cpp": "9.16", "916while.cpp": "9.16",
    "917copy.cpp": "9.17",
    "918array.cpp": "9.18", "918Function.cpp": "9.18", "918matrix.cpp": "9.18",
    "919break.cpp": "9.19", "919switch.cpp": "9.19", "919week.cpp": "9.19",
    "921pointer.cpp": "9.21", "921practise.cpp": "9.21", "921vector.cpp": "9.21",
    "922struct_basic.cpp": "9.22",
    "923practise.cpp": "9.23",
    "928students.cpp": "9.28",
    "929file_input.cpp": "9.29", "929test_file.cpp": "9.29",
    "1005bubblesort.cpp": "10.5",
}

def inventory():
    names = sorted(os.listdir(SRC))
    cpp = [n for n in names if n.endswith(".cpp")]
    exe = [n for n in names if n.endswith(".exe")]
    binext = [n for n in names if not n.endswith(".exe") and not n.endswith(".cpp")
              and os.path.splitext(n)[1] not in (".cpp", ".exe", ".txt", ".cs") and os.path.getsize(os.path.join(SRC, n)) > 10000]
    other = [n for n in names if n not in cpp and n not in exe and n not in binext]

    rows = []
    total_lines = 0
    for n in cpp:
        src, enc = read_src(n)
        lines = src.count("\n") + (0 if src.endswith("\n") else 1)
        total_lines += lines
        note = ""
        if n == "tempCodeRunnerFile.cpp":
            note = "编辑器中转文件，不是完整程序"
        elif n.startswith("Untitled"):
            note = "未命名练手文件"
        elif n == "9.15practise.cpp":
            note = "未写完（只有 2 行）"
        rows.append((DATE_OF.get(n, "未标注"), n, str(lines), enc.replace("utf-8", "UTF-8").replace("gbk", "GBK"), note))

    table = ["| 日期 | 文件 | 行数 | 编码 | 备注 |", "| --- | --- | --- | --- | --- |"]
    for d, n, l, e, note in rows:
        table.append("| %s | `%s` | %s | %s | %s |" % (d, n, l, e, note))
    return "\n".join(table), len(cpp), total_lines, len(exe), len(binext), other, len(rows)

INV_TABLE, N_CPP, TOTAL_LINES, N_EXE, N_BIN, OTHER_FILES, N_SRC = inventory()
DAYS = len(set(DATE_OF.values()))
N_TOPIC_PAGES = len([p for p in PAGES if p["id"] not in ("home", "todo")])

# ---------------------------------------------------------------- 展开内容
STATS_MD = """
## 数据概览

| 指标 | 数量 |
| --- | --- |
| 学习跨度 | 9.13 — 10.5，共 **%d 个学习日** |
| C++ 源文件 | **%d 个** `.cpp` |
| 代码总行数 | **%d 行** |
| 知识点页面 | **%d 页** |
| 编译产物 | %d 个 `.exe` + %d 个无扩展名可执行文件 |
""" % (DAYS, N_CPP, TOTAL_LINES, N_TOPIC_PAGES, N_EXE, N_BIN)

pages = {}
for p in PAGES:
    body = p.get("body", "")
    body = body.replace("`\\|\\|`", "「逻辑或」")
    if p["id"] == "home":
        body = body.replace("@@STATS@@", STATS_MD)
    if p["id"] == "todo":
        body += "\n\n## 全部源文件清单\n\n" + INV_TABLE + "\n"
        if DUP_LINES:
            body += "\n\n## 内容完全重复的文件\n\n" + DUP_LINES + "\n"
    pages[p["id"]] = {
        "id": p["id"],
        "title": p["title"],
        "short": p.get("short", p["title"]),
        "subtitle": p.get("subtitle", ""),
        "chapter": CHAPTER_OF.get(p["id"], ""),
        "tags": p.get("tags", []),
        "date": p.get("date", ""),
        "files": p.get("files", []),
        "body": expand(body),
    }

META = {
    "title": "C++ 学习知识库",
    "subtitle": "%d 个源文件 · %d 行代码 · %d 个学习日（9.13 — 10.5）" % (N_CPP, TOTAL_LINES, DAYS),
    "builtAt": "2026-10-06",
}

data = {"meta": META, "chapters": CHAPTERS, "pages": pages}
os.makedirs(os.path.join(OUT, "assets"), exist_ok=True)
outjs = os.path.join(OUT, "assets", "data.js")
with open(outjs, "w", encoding="utf-8", newline="\n") as f:
    f.write("/* 由 build_wiki.py 自动生成，请勿手工修改 */\n")
    f.write("window.WIKI = ")
    json.dump(data, f, ensure_ascii=False, indent=1)
    f.write(";\n")

# ---------------------------------------------------------------- 复制源码
os.makedirs(CODE_DIR, exist_ok=True)
copied = 0
for n in sorted(os.listdir(SRC)):
    if not n.endswith(".cpp"):
        continue
    src, _ = read_src(n)
    with open(os.path.join(CODE_DIR, n), "w", encoding="utf-8", newline="\n") as f:
        f.write(src)
    copied += 1

# ---------------------------------------------------------------- 刷新浏览器缓存
# 给 index.html 里的三个静态文件加上版本号，避免更新后浏览器还读旧文件
_index = os.path.join(OUT, "index.html")
if os.path.isfile(_index):
    _t = io.open(_index, encoding="utf-8").read()
    _v = str(int(time.time()))
    for _f in ("style.css", "data.js", "app.js"):
        _t = re.sub(r'assets/' + re.escape(_f) + r'(\?v=\d+)?', 'assets/' + _f + '?v=' + _v, _t)
    io.open(_index, "w", encoding="utf-8", newline="\n").write(_t)
    print("已刷新 index.html 的资源版本号 ->", _v)

print("页面数:", len(pages))
print("章节数:", len(CHAPTERS))
print("源文件:", N_CPP, "行数:", TOTAL_LINES, "学习日:", DAYS)
print("data.js:", os.path.getsize(outjs), "字节")
print("已复制源码:", copied, "个 ->", CODE_DIR)

if MISSING:
    print()
    print("!! 注意：下面这些文件在源码目录里已经找不到了（相关内容会显示为占位符）：")
    for _m in MISSING:
        print("   -", _m)
    print("   如果只是改了名字，把新名字告诉我，我帮你把讲解里的引用一起更新。")
