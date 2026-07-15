<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?logo=c%2B%2B" alt="C++17">
  <img src="https://img.shields.io/badge/Qt-6.x-green?logo=qt" alt="Qt 6">
  <img src="https://img.shields.io/badge/CMake-3.16-red?logo=cmake" alt="CMake">
  <img src="https://img.shields.io/badge/license-MIT-brightgreen" alt="MIT">
</p>

<h1 align="center">🧮 模拟计算器</h1>

<p align="center">
  基于 <strong>C++17</strong> 和 <strong>Qt 6</strong> 的桌面计算器<br>
  使用<strong>调度场算法</strong>实现表达式求值
</p>

<p align="center">
  <em>程序语言课程设计 · 2026年暑期</em>
</p>

---

## 📋 功能

### 基础功能（全部实现 ✅）

| 功能 | 说明 |
|------|------|
| 四则运算 | `+` `−` `×` `÷`，支持连续运算如 `3+5×2` |
| 等号重复计算 | 按完等号再按等号，自动用上一次的运算符和操作数继续算 |
| 清除操作 | 三级粒度：退格⌫（删一个字符）、CE（清当前输入）、C（全部清空） |
| 寄存器 | M+、M−、MS、MR、MC，10个存储槽位 |
| 一元运算 | ± 取反、√ 开平方根、1/x 倒数 |
| 运算过程显示 | 副屏实时显示当前表达式 |

### 扩展功能

| 功能 | 说明 |
|------|------|
| x² | 平方运算 |
| % | 百分比 |
| 深色主题 | Catppuccin Mocha 配色方案 |
| 键盘快捷键 | 支持数字键、运算符、Enter等号、Esc清空、Ctrl+C复制 |
| 按钮动画 | 按下按钮80毫秒高亮反馈 |
| 异常处理 | 除零/负数开根显示Error，1.5秒自动恢复 |

---

## 🏗️ 系统架构

采用 MVC 三层架构：

```
┌──────────────────────────────────┐
│  View 层 — MainWindow            │
│  ├─ 运算过程副屏 (QLabel)         │
│  ├─ 主显示屏 (QLineEdit, 28pt)   │
│  └─ 30个按钮 (6类QSS样式)        │
├──────────────────────────────────┤
│  Controller 层 — 信号槽 + 键盘    │
│  ├─ 40+ 条 connect() 连接        │
│  └─ keyPressEvent() 键盘处理     │
├──────────────────────────────────┤
│  Model 层 — 纯C++逻辑            │
│  ├─ CalculatorEngine (状态机)    │
│  ├─ ExpressionParser (调度场)    │
│  └─ RegisterMemory (寄存器)      │
└──────────────────────────────────┘
```

Model 层**不依赖任何 Qt 组件**，换一套 UI 框架也能直接用。

---

## 🔬 核心算法：调度场算法

```
输入:         "3 + 5 × 2"
    ↓ 分词（含一元负号智能识别）
Token序列:    [3, +, 5, ×, 2]
    ↓ 中缀 → 后缀（运算符栈 + 输出队列）
后缀表达式:    [3, 5, 2, ×, +]
    ↓ 后缀求值（一个栈搞定）
结果:         13
```

- **时间复杂度**：O(n)
- **空间复杂度**：O(n)
- **支持**：运算符优先级、结合性、嵌套括号、一元函数

### 四态状态机

```
  按数字             按运算符       按等号
┌──────┐   运算符   ┌────────┐   等号   ┌───────┐
│INPUT │ ────────→ │OPERATOR│ ──────→ │RESULT │
│输入中│           │等待数字 │         │显示结果│
└──────┘           └────────┘         └───┬───┘
    ↑                  │     按数字       │
    │                  └──────────────→  │
    │         按等号（重复计算）          │
    └───────────────────────────────────┘
                      按数字/运算符
                  ← 开启新表达式
```

---

## 📁 项目结构

```
Calculator/
├── CMakeLists.txt              # CMake 构建配置（Qt6/Qt5自动适配）
├── Calculator.pro              # qmake 项目文件（双击在Qt Creator打开）
├── LICENSE                     # MIT 开源协议
├── README.md                   # 本文件
├── .gitignore
├── .gitattributes
├── 一键运行.bat                 # 双击直接运行（Windows）
└── src/
    ├── main.cpp                # 程序入口（28行）
    ├── mainwindow.h/cpp        # 主窗口：界面 + 信号槽 + QSS样式 + 键盘（~620行）
    ├── calculator_engine.h/cpp # 计算引擎：状态机 + 所有操作逻辑（~520行）
    ├── expression_parser.h/cpp # 表达式解析：调度场算法实现（~330行）
    └── register_memory.h       # 寄存器：M+/M-/MR/MC（80行，纯头文件）
```

| 层次 | 文件 | 行数 | 职责 |
|------|------|------|------|
| View + Controller | `mainwindow.h/cpp` | ~620 | UI布局、QSS样式、信号槽连接、键盘事件 |
| Model | `calculator_engine.h/cpp` | ~520 | 四态状态机、输入管理、运算调度 |
| Model | `expression_parser.h/cpp` | ~330 | 分词、调度场中缀转后缀、后缀求值 |
| Model | `register_memory.h` | 80 | 10槽位寄存器（纯头文件） |
| 入口 | `main.cpp` | 28 | QApplication 启动 |

---

## 🚀 编译运行

### 环境要求

- **Qt** 6.x（或 Qt 5.15+）
- **CMake** 3.16+
- 支持 C++17 的编译器（MinGW / MSVC / GCC / Clang）

### 命令行编译

```bash
mkdir build && cd build
cmake ..
cmake --build .
./Calculator        # Linux / macOS
Calculator.exe      # Windows
```

### 在 Qt Creator 中打开

1. 文件 → 打开文件或项目 → 选择 `CMakeLists.txt` 或 `Calculator.pro`
2. 选择编译套件
3. 点运行（Ctrl+R）

---

## ⌨️ 键盘快捷键

| 按键 | 功能 |
|------|------|
| `0`–`9` / 小键盘数字 | 输入数字 |
| `+` `-` `*` `/` | 运算符 |
| `Enter` / `=` | 等号 |
| `Backspace` | 退格（删一个字符） |
| `Esc` | CE（清除当前输入） |
| `Delete` | C（全部清空） |
| `%` | 百分比 |
| `Ctrl+C` | 复制显示屏内容 |

---

## 🎨 配色

界面采用 [Catppuccin Mocha](https://github.com/catppuccin/catppuccin) 深色主题：

| 元素 | 色名 | 色值 |
|------|------|------|
| 窗口背景 | Base | `#1E1E2E` |
| 数字按钮 | Surface0 | `#313244` |
| 运算符按钮 | Surface1 | `#45475A` |
| 等号按钮 | Blue | `#89B4FA` |
| 清除按钮 | Red | `#F38BA8` |
| 显示文字 | Text | `#CDD6F4` |

---

## 📄 许可证

MIT License — 详见 [LICENSE](LICENSE) 文件。
