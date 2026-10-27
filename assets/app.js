/* ===== C++ 学习知识库 · 前端逻辑 ===== */
(function () {
  "use strict";

  var W = window.WIKI || { pages: {}, chapters: [] };

  /* ---------- 工具 ---------- */
  function esc(s) {
    return String(s).replace(/[&<>"']/g, function (c) {
      return { "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c];
    });
  }

  /* ---------- C++ 语法高亮 ---------- */
  var KW = new Set(("if else for while do switch case default break continue return goto using namespace struct class public private protected " +
    "new delete try catch throw sizeof typedef template typename this nullptr true false operator constexpr static_cast dynamic_cast " +
    "const_cast reinterpret_cast friend inline virtual override explicit mutable extern register volatile enum union").split(" "));
  var TY = new Set(("int double float char bool void string size_t long short signed unsigned auto const static vector ostream istream " +
    "ifstream ofstream fstream stringstream wchar_t u8string uint32_t int64_t uint64_t int32_t std").split(" "));

  var TOKEN = /\/\/[^\n]*|\/\*[\s\S]*?\*\/|^[ \t]*#[ \t]*[a-zA-Z]+|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|\b\d[\w.]*\b|[A-Za-z_]\w*|[ \t]+|\n|<<=|>>=|->\*|<<|>>|<=|>=|==|!=|&&|\|\||\+\+|--|\+=|-=|\*=|\/=|%=|->|::|\.\.\.|[^\w\s]/gm;

  function hl(src) {
    var out = "", m;
    TOKEN.lastIndex = 0;
    while ((m = TOKEN.exec(src)) !== null) {
      var t = m[0];
      if (t.charAt(0) === "/" && (t.charAt(1) === "/" || t.charAt(1) === "*")) out += '<span class="tok-com">' + esc(t) + "</span>";
      else if (/^[ \t]*#/.test(t)) out += '<span class="tok-pre">' + esc(t) + "</span>";
      else if (t.charAt(0) === '"' || t.charAt(0) === "'" ) out += '<span class="tok-str">' + esc(t) + "</span>";
      else if (/^\d/.test(t)) out += '<span class="tok-num">' + esc(t) + "</span>";
      else if (/^[A-Za-z_]/.test(t)) {
        if (KW.has(t)) out += '<span class="tok-kw">' + esc(t) + "</span>";
        else if (TY.has(t)) out += '<span class="tok-type">' + esc(t) + "</span>";
        else out += esc(t);
      } else out += esc(t);
    }
    return out;
  }

  /* ---------- Markdown ---------- */
  function inline(s) {
    var t = esc(s);
    // 先把行内代码摘出来，避免代码里的 * 干扰后面的粗体/斜体匹配
    var codes = [];
    t = t.replace(/`([^`]+)`/g, function (_, c) {
      codes.push("<code>" + c + "</code>");
      return "\u0000" + (codes.length - 1) + "\u0000";
    });
    t = t.replace(/\*\*(.+?)\*\*/g, "<strong>$1</strong>");
    t = t.replace(/!\[([^\]]*)\]\(([^)\s]+)\)/g, function (_, alt, src) {
      return '<img class="shot" src="' + src + '" alt="' + alt + '" loading="lazy">';
    });
    t = t.replace(/\[\[([^\]|]+)\|([^\]]+)\]\]/g, function (_, id, label) {
      return '<a href="#/' + id + '">' + label + "</a>";
    });
    t = t.replace(/\[\[([^\]|]+)\]\]/g, function (_, id) {
      var pg = (W.pages || {})[id];
      return '<a href="#/' + id + '">' + (pg ? pg.title : id) + "</a>";
    });
    t = t.replace(/\[([^\]]+)\]\(([^)\s]+)\)/g, '<a href="$2" target="_blank" rel="noreferrer">$1</a>');
    t = t.replace(/(^|[^*\w])\*([^*\n]+)\*/g, "$1<em>$2</em>");
    t = t.replace(/\u0000(\d+)\u0000/g, function (_, i) { return codes[+i]; });
    return t;
  }

  function splitRow(line) {
    var t = line.trim().replace(/^\|/, "").replace(/\|$/, "");
    t = t.replace(/\[\[([^\]]*)\]\]/g, function (_, inner) { return "[[" + inner.split("|").join("\u0001") + "]]"; });
    return t.split("|").map(function (c) { return c.trim().split("\u0001").join("|"); });
  }

  function codeBlock(title, code, lang) {
    return '<div class="code-block">' +
      '<div class="code-head"><span class="code-title">' + esc(title) + "</span>" +
      '<button class="copy-btn" type="button">复制代码</button></div>' +
      '<pre><code class="lang-' + esc(lang || "plain") + '">' + (lang === "cpp" ? hl(code) : esc(code)) + "</code></pre></div>";
  }

  function renderMarkdown(md) {
    var lines = String(md).replace(/\r\n?/g, "\n").split("\n");
    var out = [];
    var i = 0;

    while (i < lines.length) {
      var line = lines[i];
      var m;

      if ((m = /^```([a-zA-Z0-9_+-]*)[ \t]*(.*)$/.exec(line))) {
        var lang = m[1] || "";
        var tm = /title="([^"]*)"/.exec(m[2] || "");
        var title = tm ? tm[1] : (lang === "cpp" ? "代码" : (lang || "示意代码"));
        var buf = [];
        i++;
        while (i < lines.length && !/^```[ \t]*$/.test(lines[i])) { buf.push(lines[i]); i++; }
        i++;
        out.push(codeBlock(title, buf.join("\n"), lang));
        continue;
      }

      if (/^<note\s/.test(line)) {
        var attrs = /^<note\s+([^>]*)>/.exec(line)[1];
        var cls = /class="([^"]*)"/.exec(attrs);
        var ti = /title="([^"]*)"/.exec(attrs);
        var inner = [];
        i++;
        while (i < lines.length && !/^<\/note>/.test(lines[i])) { inner.push(lines[i]); i++; }
        i++;
        out.push('<div class="note ' + esc(cls ? cls[1] : "tip") + '">' +
          (ti ? '<div class="note-title">' + inline(ti[1]) + "</div>" : "") +
          renderMarkdown(inner.join("\n")) + "</div>");
        continue;
      }

      if ((m = /^(#{1,4})[ \t]+(.*)$/.exec(line))) {
        var lv = m[1].length;
        out.push("<h" + lv + ">" + inline(m[2]) + "</h" + lv + ">");
        i++; continue;
      }

      if (/^[ \t]*(-{3,}|\*{3,})[ \t]*$/.test(line)) { out.push("<hr>"); i++; continue; }

      if (/^>[ \t]?/.test(line)) {
        var qb = [];
        while (i < lines.length && /^>[ \t]?/.test(lines[i])) { qb.push(lines[i].replace(/^>[ \t]?/, "")); i++; }
        out.push("<blockquote>" + renderMarkdown(qb.join("\n")) + "</blockquote>");
        continue;
      }

      if (/^[ \t]*\|.*\|[ \t]*$/.test(line) && i + 1 < lines.length && /^[ \t]*\|[ \t:|-]+\|[ \t]*$/.test(lines[i + 1])) {
        var head = splitRow(line);
        var rows = [];
        i += 2;
        while (i < lines.length && /^[ \t]*\|.*\|[ \t]*$/.test(lines[i])) { rows.push(splitRow(lines[i])); i++; }
        var th = "<tr>" + head.map(function (c) { return "<th>" + inline(c) + "</th>"; }).join("") + "</tr>";
        var tb = rows.map(function (r) {
          return "<tr>" + head.map(function (_, k) { return "<td>" + inline(r[k] || "") + "</td>"; }).join("") + "</tr>";
        }).join("");
        out.push('<div class="table-wrap"><table><thead>' + th + "</thead><tbody>" + tb + "</tbody></table></div>");
        continue;
      }

      if (/^[ \t]*[-*][ \t]+/.test(line)) {
        var items = [];
        while (i < lines.length && /^[ \t]*[-*][ \t]+/.test(lines[i])) {
          var txt = lines[i].replace(/^[ \t]*[-*][ \t]+/, "");
          i++;
          while (i < lines.length && /^[ \t]{2,}\S/.test(lines[i]) && !/^[ \t]*[-*][ \t]+/.test(lines[i])) {
            txt += " " + lines[i].trim(); i++;
          }
          items.push("<li>" + inline(txt) + "</li>");
        }
        out.push("<ul>" + items.join("") + "</ul>");
        continue;
      }

      if (/^[ \t]*\d+[.)][ \t]+/.test(line)) {
        var oitems = [];
        while (i < lines.length && /^[ \t]*\d+[.)][ \t]+/.test(lines[i])) {
          var otxt = lines[i].replace(/^[ \t]*\d+[.)][ \t]+/, "");
          i++;
          while (i < lines.length && /^[ \t]{2,}\S/.test(lines[i]) && !/^[ \t]*\d+[.)][ \t]+/.test(lines[i])) {
            otxt += " " + lines[i].trim(); i++;
          }
          oitems.push("<li>" + inline(otxt) + "</li>");
        }
        out.push("<ol>" + oitems.join("") + "</ol>");
        continue;
      }

      if (/^[ \t]*$/.test(line)) { i++; continue; }

      var pb = [];
      while (i < lines.length && !/^[ \t]*$/.test(lines[i]) && !/^```/.test(lines[i]) &&
             !/^#{1,4}[ \t]/.test(lines[i]) && !/^[ \t]*[-*][ \t]+/.test(lines[i]) &&
             !/^[ \t]*\d+[.)][ \t]+/.test(lines[i]) && !/^>[ \t]?/.test(lines[i]) &&
             !/^[ \t]*\|/.test(lines[i]) && !/^<note\s/.test(lines[i])) {
        pb.push(lines[i]); i++;
      }
      if (!pb.length) { pb.push(lines[i]); i++; }   // 保底：无论如何都要前进，避免死循环
      out.push("<p>" + inline(pb.join(" ")) + "</p>");
    }
    return out.join("\n");
  }

  /* ---------- 顺序 / 索引 ---------- */
  var order = [];
  var chapterOf = {};
  (W.chapters || []).forEach(function (ch) {
    (ch.pages || []).forEach(function (pid) {
      if (W.pages[pid]) { order.push(pid); chapterOf[pid] = ch.title; }
    });
  });

  function mdToPlain(md) {
    return String(md)
      .replace(/```[^\n]*\n[\s\S]*?```/g, function (b) { return b.replace(/```[^\n]*\n?/g, ""); })
      .replace(/^[ \t]*#{1,4}[ \t]*/gm, "")
      .replace(/!\[[^\]]*\]\([^)]+\)/g, " ")
      .replace(/\[\[([^\]|]+)\|([^\]]+)\]\]/g, "$2")
      .replace(/\[\[([^\]|]+)\]\]/g, function (_, id) { var pg = (W.pages || {})[id]; return pg ? pg.title : id; })
      .replace(/\[([^\]]+)\]\([^)]+\)/g, "$1")
      .replace(/[`*|>]/g, "")
      .replace(/[ \t]+/g, " ")
      .replace(/\n{2,}/g, "\n");
  }

  var INDEX = order.map(function (pid) {
    var p = W.pages[pid];
    var text = mdToPlain(p.body || "");
    return {
      id: pid,
      title: p.title,
      chapter: chapterOf[pid] || "",
      tags: (p.tags || []).join(" "),
      text: text,
      hay: (p.title + " " + (p.tags || []).join(" ") + " " + (p.files || []).join(" ") + " " + text).toLowerCase()
    };
  });

  /* ---------- DOM ---------- */
  var $nav = document.getElementById("nav");
  var $content = document.getElementById("content");
  var $search = document.getElementById("search");
  var $brandSub = document.getElementById("brandSub");
  var $brandTitle = document.getElementById("brandTitle");
  var $themeBtn = document.getElementById("themeBtn");

  var panel = document.createElement("div");
  panel.className = "search-panel";
  panel.hidden = true;
  document.querySelector(".search-wrap").appendChild(panel);

  /* ---------- 侧栏 ---------- */
  function buildNav() {
    if (W.meta) {
      $brandTitle.textContent = W.meta.title || "C++ 学习知识库";
      $brandSub.textContent = W.meta.subtitle || "";
    }
    var html = "";
    (W.chapters || []).forEach(function (ch) {
      html += '<div class="nav-chapter"><div class="nav-chapter-title">' + esc(ch.title) + "</div>";
      (ch.pages || []).forEach(function (pid) {
        var p = W.pages[pid];
        if (!p) return;
        html += '<a href="#/' + pid + '" data-page="' + pid + '"' + (pid === "home" ? ' class="home-link"' : "") + ">" + esc(p.short || p.title) + "</a>";
      });
      html += "</div>";
    });
    $nav.innerHTML = html;
  }

  function markActive(pid) {
    var links = $nav.querySelectorAll("a");
    for (var i = 0; i < links.length; i++) {
      if (links[i].getAttribute("data-page") === pid) links[i].classList.add("active");
      else links[i].classList.remove("active");
    }
  }

  /* ---------- 渲染页面 ---------- */
  function renderPage(pid) {
    var p = W.pages[pid];
    if (!p) { pid = order[0]; p = W.pages[pid]; }
    if (!p) { $content.innerHTML = "<p>没有内容。</p>"; return; }

    var html = "";
    if (pid !== "home") {
      html += '<div class="page-crumbs">' + esc(chapterOf[pid] || "") + "</div>";
    }
    html += '<div class="page-head">';
    html += '<h1 class="page-title">' + esc(p.title) + "</h1>";
    if (p.subtitle) html += '<p class="page-lede">' + inline(p.subtitle) + "</p>";
    if ((p.tags && p.tags.length) || (p.files && p.files.length)) {
      html += '<div class="chips">';
      (p.tags || []).forEach(function (t) { html += '<span class="chip tag">' + esc(t) + "</span>"; });
      (p.files || []).forEach(function (f) { html += '<span class="chip">' + esc(f) + "</span>"; });
      html += "</div>";
    }
    html += "</div>";

    html += '<div class="prose">' + renderMarkdown(p.body || "") + "</div>";

    var idx = order.indexOf(pid);
    var prev = idx > 0 ? W.pages[order[idx - 1]] : null;
    var next = idx >= 0 && idx < order.length - 1 ? W.pages[order[idx + 1]] : null;
    if (prev || next) {
      html += '<nav class="pager">';
      html += prev ? '<a href="#/' + prev.id + '"><span class="dir">← 上一页</span><span class="lbl">' + esc(prev.title) + "</span></a>" : "<span style=\"flex:1\"></span>";
      html += next ? '<a class="next" href="#/' + next.id + '"><span class="dir">下一页 →</span><span class="lbl">' + esc(next.title) + "</span></a>" : "<span style=\"flex:1\"></span>";
      html += "</nav>";
    }

    $content.innerHTML = html;
    document.title = p.title + " · " + ((W.meta && W.meta.title) || "C++ 学习知识库");
    markActive(pid);
    document.body.classList.remove("nav-open");
    window.scrollTo(0, 0);
  }

  /* ---------- 搜索 ---------- */
  var selIdx = -1;

  function hlTerm(snippet, q) {
    var i = snippet.toLowerCase().indexOf(q);
    if (i < 0) return esc(snippet);
    return esc(snippet.slice(0, i)) + "<mark>" + esc(snippet.slice(i, i + q.length)) + "</mark>" + esc(snippet.slice(i + q.length));
  }

  function doSearch() {
    var q = $search.value.trim().toLowerCase();
    selIdx = -1;
    if (!q) { panel.hidden = true; panel.innerHTML = ""; return; }

    var hits = [];
    for (var i = 0; i < INDEX.length; i++) {
      var it = INDEX[i];
      var pos = it.hay.indexOf(q);
      if (pos < 0) continue;
      var score = it.title.toLowerCase().indexOf(q) >= 0 ? 0 : (it.tags.toLowerCase().indexOf(q) >= 0 ? 1 : 2);
      hits.push({ it: it, score: score, pos: pos });
    }
    hits.sort(function (a, b) { return a.score - b.score; });
    hits = hits.slice(0, 12);

    if (!hits.length) {
      panel.innerHTML = '<div class="sr-empty">没有找到「' + esc($search.value.trim()) + "」</div>";
      panel.hidden = false;
      return;
    }

    panel.innerHTML = hits.map(function (h, k) {
      var full = h.it.text;
      // 在纯文本里定位关键词，做上下文摘要
      var flat = full.toLowerCase();
      var at = flat.indexOf(q);
      var snip;
      if (at >= 0) {
        var a = Math.max(0, at - 38), b = Math.min(full.length, at + q.length + 52);
        snip = (a > 0 ? "…" : "") + full.slice(a, b).replace(/\n/g, " ") + (b < full.length ? "…" : "");
      } else {
        snip = full.slice(0, 90).replace(/\n/g, " ") + "…";
      }
      return '<a class="sr-item" data-k="' + k + '" href="#/' + h.it.id + '">' +
        '<div class="sr-title">' + hlTerm(h.it.title, q) + "</div>" +
        '<div class="sr-path">' + esc(h.it.chapter) + "</div>" +
        '<div class="sr-snippet">' + hlTerm(snip, q) + "</div></a>";
    }).join("");
    panel.hidden = false;
  }

  function moveSel(delta) {
    var items = panel.querySelectorAll(".sr-item");
    if (!items.length) return;
    selIdx = (selIdx + delta + items.length) % items.length;
    for (var i = 0; i < items.length; i++) items[i].classList.toggle("sel", i === selIdx);
    items[selIdx].scrollIntoView({ block: "nearest" });
  }

  /* ---------- 事件 ---------- */
  $search.addEventListener("input", doSearch);
  $search.addEventListener("focus", doSearch);
  $search.addEventListener("keydown", function (e) {
    if (e.key === "ArrowDown") { e.preventDefault(); moveSel(1); }
    else if (e.key === "ArrowUp") { e.preventDefault(); moveSel(-1); }
    else if (e.key === "Enter") {
      var sel = panel.querySelector(".sr-item.sel") || panel.querySelector(".sr-item");
      if (sel) { location.hash = sel.getAttribute("href"); $search.blur(); panel.hidden = true; }
    } else if (e.key === "Escape") { $search.value = ""; panel.hidden = true; $search.blur(); }
  });

  document.addEventListener("click", function (e) {
    if (!e.target.closest(".search-wrap")) panel.hidden = true;

    var copy = e.target.closest(".copy-btn");
    if (copy) {
      var block = copy.closest(".code-block");
      var code = block ? block.querySelector("code") : null;
      if (code) {
        var txt = code.textContent;
        var done = function () {
          copy.textContent = "已复制 ✓";
          copy.classList.add("done");
          setTimeout(function () { copy.textContent = "复制代码"; copy.classList.remove("done"); }, 1600);
        };
        if (navigator.clipboard && navigator.clipboard.writeText) {
          navigator.clipboard.writeText(txt).then(done, function () { fallbackCopy(txt, done); });
        } else fallbackCopy(txt, done);
      }
    }

    if (e.target.closest("#menuBtn")) document.body.classList.toggle("nav-open");
    if (e.target.closest("#scrim")) document.body.classList.remove("nav-open");
  });

  function fallbackCopy(txt, done) {
    var ta = document.createElement("textarea");
    ta.value = txt;
    ta.style.position = "fixed";
    ta.style.opacity = "0";
    document.body.appendChild(ta);
    ta.select();
    try { document.execCommand("copy"); done(); } catch (err) { /* 忽略 */ }
    document.body.removeChild(ta);
  }

  document.addEventListener("keydown", function (e) {
    var tag = (e.target.tagName || "").toLowerCase();
    var typing = tag === "input" || tag === "textarea";
    if (!typing && (e.key === "/" || ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === "k"))) {
      e.preventDefault(); $search.focus(); $search.select();
    }
  });

  /* ---------- 主题 ---------- */
  function applyTheme(t) {
    if (t === "dark") {
      document.documentElement.setAttribute("data-theme", "dark");
      $themeBtn.textContent = "浅色模式";
    } else {
      document.documentElement.removeAttribute("data-theme");
      $themeBtn.textContent = "夜间模式";
    }
  }
  var saved = null;
  try { saved = localStorage.getItem("cppwiki-theme"); } catch (e) { saved = null; }
  if (!saved && window.matchMedia && window.matchMedia("(prefers-color-scheme: dark)").matches) saved = "dark";
  applyTheme(saved);

  $themeBtn.addEventListener("click", function () {
    var now = document.documentElement.getAttribute("data-theme") === "dark" ? "light" : "dark";
    applyTheme(now);
    try { localStorage.setItem("cppwiki-theme", now); } catch (e) { /* 忽略 */ }
  });

  /* ---------- 路由 ---------- */
  function route() {
    var pid = (location.hash || "").replace(/^#\/?/, "") || (order[0] || "home");
    renderPage(pid);
  }
  window.addEventListener("hashchange", route);

  buildNav();
  route();
})();
