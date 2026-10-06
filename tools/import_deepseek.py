# -*- coding: utf-8 -*-
"""把 DeepSeek 的问答记录导入知识库。

用法：
    python -X utf8 tools/import_deepseek.py work/ds_all.json

输入 JSON 是一个数组，每项形如：
    {"abs": 42825, "role": "q" 或 "a", "md": "正文（Markdown）", "imgs": ["assets/shots/xxx.webp"]}

脚本会按下面 GROUPS 的顺序，把连续的「一问一答」切成若干页，写进 qa/ 目录。
写完之后跑一次 tools/build_wiki.py，这些文件就会出现在第 8 章。
想调整分页，只改 GROUPS 里的区间即可（编号是问答的序号，从 1 开始）。
"""
import io, json, os, re, sys

FENCE = chr(96) * 3
OUT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
QA_DIR = os.path.join(OUT, "qa")

# (编号, 文件名, 标题, 副标题, 起始序号, 结束序号)
GROUPS = [
    ("01", "起步", "起步：第一段代码与「怎么跑起来」",
     "人生第一行 cout、在线编译器、VS Code、环境变量，以及自动补全为什么老跳出来", 1, 14),
    ("02", "运行按钮上", "VS Code 运行按钮踩坑记（上）",
     "只读编辑器、Ctrl+, 打不开设置、Run Code 没有窗口——那几天几乎全在跟编辑器搏斗", 15, 29),
    ("03", "运行按钮下", "VS Code 运行按钮踩坑记（下）",
     "换个路径、换台电脑、在线编辑器能不能存文件，最后回到老老实实敲命令行", 30, 48),
    ("04", "运算符与判断", "关系运算符、输入与 if 判断",
     "为什么判断相等要写两个等号、输入小数会怎样，还有一次「出题考你」", 49, 55),
    ("05", "函数", "函数：参数列表、返回值与作用域",
     "实参复制给形参、return 把结果递回来、多参数、void，以及中文乱码", 56, 69),
    ("06", "数组", "数组与二维数组",
     "五个 score 盒子、为什么 int size 能控制长度、matrix[3][4] 为什么不能写成 matrix34", 70, 83),
    ("07", "vector", "vector 与循环",
     "push_back 是怎么把数字塞进去的、temp 为什么能存很多个数字、范围 for", 84, 95),
    ("08", "最值与下标", "最值初始化，和下标那些坑",
     "用第一个元素初始化 max/min、scores[i] 到底代表什么", 96, 102),
    ("09", "struct", "struct：把几个数据打包成一个",
     "「我们前面好像没学 struct 是什么」——从这里开始就有了学生这个整体", 103, 108),
    ("10", "运算符笔记", "理论课笔记：运算符与表达式",
     "课上抄下来的笔记，以及「先学哪个」的取舍", 109, 115),
    ("11", "学生管理系统", "学生管理系统 V1 → V2 → V3",
     "菜单、增删查改、防误删确认、文件读写、找不到文件，一路做到数据不会丢", 116, 123),
    ("12", "收尾精读", "阶段总结与逐行精读",
     "把这一阶段学过的东西收个尾，再请它逐行讲一段代码", 124, 126),
]

def demote(md):
    """把标题整体下沉一级，避免和页面里的小节标题打架。代码块内部不动。"""
    out, fence = [], False
    for line in md.split("\n"):
        if line.startswith(FENCE):
            fence = not fence
            out.append(line)
            continue
        if not fence:
            m = re.match(r"^(#{1,4})\s+(.*)$", line)
            if m:
                out.append("#" * min(len(m.group(1)) + 1, 4) + " " + m.group(2))
                continue
        out.append(line)
    return "\n".join(out)

def quote(text):
    lines = [l.rstrip() for l in text.strip().split("\n")]
    return "\n".join(("> " + l).rstrip() for l in lines)

def label(text):
    t = re.sub(r"\s+", " ", text).strip()
    t = re.sub(r"^#+\s*", "", t)
    if not t:
        return "（我发了一张截图）"
    return t[:38] + ("…" if len(t) > 38 else "")

def shots(imgs, prefix):
    if not imgs:
        return ""
    if len(imgs) == 1:
        return "\n![%s](%s)\n" % (prefix or "截图", imgs[0])
    out = []
    for i, p in enumerate(imgs, 1):
        out.append("\n![%s %d](%s)" % (prefix or "截图", i, p))
    return "\n".join(out) + "\n"

def main():
    src = sys.argv[1] if len(sys.argv) > 1 else "work/ds_all.json"
    items = json.load(io.open(src, encoding="utf-8"))

    turns = []
    cur = None
    for it in items:
        if it.get("role") == "q":
            cur = {"q": it, "a": None}
            turns.append(cur)
        elif cur is not None and cur["a"] is None:
            cur["a"] = it

    if not os.path.isdir(QA_DIR):
        os.makedirs(QA_DIR)

    index_rows = []
    for num, fname, title, sub, a, b in GROUPS:
        chunk = turns[a - 1:b]
        parts = []
        parts.append("# %s · %s" % (int(num), title))
        parts.append("<!--sub: %s -->" % sub)
        parts.append("")
        parts.append('<note class="tip" title="这一页是什么">')
        parts.append("第 %d — %d 轮问答的原文（共 %d 轮）。" % (a, b, len(chunk)))
        parts.append("")
        parts.append("每一小节就是当年的一轮对话：**引用块里是我当时打的字**，下面是 DeepSeek 当时的回答。")
        parts.append("只清掉了网页上的按钮和角标，内容没有改动；我发的截图也一起存了下来。")
        parts.append("</note>")
        parts.append("")
        for k, t in enumerate(chunk, a):
            q, ans = t["q"], t["a"]
            qmd = (q.get("md") or "").strip()
            parts.append("## %d · %s" % (k, label(qmd)))
            parts.append("")
            if qmd:
                parts.append(quote(qmd))
            else:
                parts.append("> （这一轮我没有打字，直接发了一张截图）")
            parts.append("")
            if q.get("imgs"):
                parts.append(shots(q["imgs"], "我发的截图"))
                parts.append("")
            if ans:
                if ans.get("imgs"):
                    parts.append(shots(ans["imgs"], "当时的示意图"))
                    parts.append("")
                parts.append(demote((ans.get("md") or "").strip()))
            parts.append("")
            parts.append("---")
            parts.append("")
        path = os.path.join(QA_DIR, "%s-%s.md" % (num, fname))
        io.open(path, "w", encoding="utf-8").write("\n".join(parts).rstrip() + "\n")
        n_img = sum(len(t["q"].get("imgs") or []) + len((t["a"] or {}).get("imgs") or []) for t in chunk)
        chars = sum(len((t["a"] or {}).get("md") or "") for t in chunk)
        index_rows.append((num, title, a, b, len(chunk), chars, n_img))
        print("写出 %s  （第 %d-%d 轮，约 %d 字，%d 张图）" % (path, a, b, chars, n_img))

    total_chars = sum(len((t["a"] or {}).get("md") or "") + len(t["q"].get("md") or "") for t in turns)
    total_img = sum(len(t["q"].get("imgs") or []) + len((t["a"] or {}).get("imgs") or []) for t in turns)
    idx = []
    idx.append("# 8 · 答疑记录")
    idx.append("<!--sub: 从一个什么都不懂的新手，到把学生管理系统写完：整段对话的原文目录 -->")
    idx.append("")
    idx.append('<note class="tip" title="这一章收录的是什么">')
    idx.append("这是我在 DeepSeek 上从零开始学 C++ 的**整段对话原文**，一共 **%d 轮问答**（约 %.1f 万字，另有 %d 张我自己发的截图）。"
               % (len(turns), total_chars / 10000.0, total_img))
    idx.append("")
    idx.append("对话是连续的：从「我是真正意义上的 0 基础」开始，到把学生管理系统做到数据持久化结束。")
    idx.append("我按当时学习的阶段把它切成了 12 段，方便以后按主题回看。")
    idx.append("</note>")
    idx.append("")
    idx.append("## 这 12 段分别讲什么")
    idx.append("")
    for num, title, a, b, n, chars, n_img in index_rows:
        idx.append("- **[[qa-%s]]** 　第 %d – %d 轮问答 · 约 %.1f 万字 · %d 张图"
                   % (num, a, b, chars / 10000.0, n_img))
    idx.append("")
    idx.append("## 原始链接")
    idx.append("")
    idx.append("这份记录来自我分享出去的对话：[点这里打开原来的 DeepSeek 页面](https://chat.deepseek.com/share/yg0eeprf80tezokwmz)")
    idx.append("")
    idx.append("## 怎么读")
    idx.append("")
    idx.append("- 想复习某个知识点，直接在左上角搜索框里搜关键词（比如 `targetIndex`、`ios::app`），整章都会被搜到。")
    idx.append("- 每一轮问答的标题就是我当时问的那句话，按时间顺序排列，能看出自己是怎么一点点往后走的。")
    idx.append("- 回答里的代码块右上角有「复制代码」，可以直接粘回去编译。")
    idx.append("")
    p0 = os.path.join(QA_DIR, "00-总览.md")
    io.open(p0, "w", encoding="utf-8").write("\n".join(idx).rstrip() + "\n")
    print("写出 %s" % p0)
    print("共 %d 轮问答，约 %d 字正文，%d 张截图" % (len(turns), total_chars, total_img))

main()
