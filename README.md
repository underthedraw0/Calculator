<p align="center">
  <img src="https://img.shields.io/badge/language-C%2B%2B17-blue?logo=c%2B%2B" alt="C++17">
  <img src="https://img.shields.io/badge/framework-Qt%206.x-green?logo=qt" alt="Qt 6">
  <img src="https://img.shields.io/badge/build-CMake-red?logo=cmake" alt="CMake">
  <img src="https://img.shields.io/badge/license-MIT-brightgreen" alt="MIT">
  <img src="https://img.shields.io/badge/platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey" alt="Cross Platform">
</p>

<h1 align="center">🧮 模拟计算器 — Simulated Calculator</h1>

<p align="center">
  A modern desktop calculator built with <strong>C++17</strong> &amp; <strong>Qt 6</strong>,<br>
  featuring the <strong>Shunting-yard algorithm</strong> for expression evaluation.
</p>

<p align="center">
  <em>Course Design Project · Programming Language · 2026 Summer</em>
</p>

---

## ✨ Features

### Core (all implemented ✅)

| Feature | Description |
|---------|-------------|
| 🧮 **Basic Arithmetic** | `+` `−` `×` `÷` with chained operations (e.g., `3+5×2`) |
| 🔁 **Repeat Equals** | Pressing `=` again repeats the last operation |
| ⌫ **Clear Controls** | Three granularities: Backspace (one char), CE (current input), C (all clear) |
| 💾 **Memory Registers** | M+, M−, MS, MR, MC with 10 memory slots |
| √ **Unary Operations** | ± Negate, √ Square Root, 1/x Reciprocal |
| 📝 **Expression Display** | Secondary screen shows the full expression being evaluated |

### Extended

| Feature | Description |
|---------|-------------|
| x² | Square function |
| % | Percentage conversion |
| 🎨 | Dark theme UI (Catppuccin Mocha palette) |
| ⌨️ | Full keyboard shortcut support |
| 🖱️ | Button press animations (80ms feedback) |
| 📋 | Ctrl+C to copy display content |
| ⚠️ | Error handling with 1.5s auto-recovery |

---

## 🏗️ Architecture

```
┌─────────────────────────────────────┐
│  View  — MainWindow                 │
│  ├─ Expression Label (sub-display)   │
│  ├─ Main Display (28pt bold)        │
│  └─ 30 Buttons (6 QSS categories)   │
├─────────────────────────────────────┤
│  Controller — Signal/Slot Layer     │
│  ├─ 40+ connect() bindings          │
│  └─ Keyboard event handler          │
├─────────────────────────────────────┤
│  Model — Pure C++ Logic             │
│  ├─ CalculatorEngine (state machine)│
│  ├─ ExpressionParser (shunting-yard)│
│  └─ RegisterMemory (10 slots)       │
└─────────────────────────────────────┘
```

**MVC sepration**: The Model layer has **zero Qt UI dependencies** — it can be reused with any GUI framework.

---

## 🔬 Core Algorithm: Shunting-yard

```
Input:        "3 + 5 × 2"
    ↓ Tokenize (with unary minus detection)
Tokens:       [3, +, 5, ×, 2]
    ↓ Infix → Postfix (operator stack + output queue)
Postfix:      [3, 5, 2, ×, +]
    ↓ Evaluate (stack machine)
Result:       13
```

- **Time complexity**: O(n)
- **Space complexity**: O(n)
- **Supports**: operator precedence, associativity, nested parentheses, unary functions

### State Machine

```
      digit press         operator press
    ┌──────────┐         ┌──────────┐
    │  INPUT   │────────→│ OPERATOR │
    └──────────┘         └──────────┘
         ↑       equals       │
         │         ↓          │ digit
         │    ┌──────────┐    │
         └────│ RESULT   │←───┘
              └──────────┘
            repeat equals
```

---

## 📁 Project Structure

```
Calculator/
├── CMakeLists.txt              # CMake build config (Qt6/Qt5 auto-detect)
├── Calculator.pro              # qmake project file (Qt Creator)
├── LICENSE                     # MIT License
├── README.md
├── .gitignore
├── .gitattributes
├── 一键运行.bat                 # One-click run script (Windows)
└── src/
    ├── main.cpp                # Entry point (28 lines)
    ├── mainwindow.h/cpp        # Main window — UI + Controller (~620 lines)
    ├── calculator_engine.h/cpp # Engine — State machine + logic (~520 lines)
    ├── expression_parser.h/cpp # Parser — Shunting-yard algorithm (~330 lines)
    └── register_memory.h       # Register — M+/M-/MR/MC (80 lines, header-only)
```

| Layer | File(s) | Lines | Responsibility |
|-------|---------|-------|---------------|
| View + Controller | `mainwindow.h/cpp` | ~620 | UI layout, QSS styling, signal/slot wiring, keyboard input |
| Model | `calculator_engine.h/cpp` | ~520 | 4-state state machine, input management, expression orchestration |
| Model | `expression_parser.h/cpp` | ~330 | Tokenizer, shunting-yard infix→postfix, postfix evaluation |
| Model | `register_memory.h` | 80 | 10-slot memory storage (header-only template) |
| Entry | `main.cpp` | 28 | QApplication bootstrap |

---

## 🚀 Build & Run

### Prerequisites

- **Qt** 6.x (or Qt 5.15+)
- **CMake** 3.16+
- **Compiler** with C++17 support (MinGW / MSVC / GCC / Clang)

### Build

```bash
mkdir build && cd build
cmake ..
cmake --build .
./Calculator        # Linux / macOS
Calculator.exe      # Windows
```

### Or open in Qt Creator

1. File → Open File or Project → select `CMakeLists.txt` or `Calculator.pro`
2. Choose a kit (compiler)
3. Click Run (Ctrl+R)

---

## ⌨️ Keyboard Shortcuts

| Key | Action |
|-----|--------|
| `0`–`9` / Numpad | Input digit |
| `+` `-` `*` `/` | Operators |
| `Enter` / `=` | Equals |
| `Backspace` | Delete last character |
| `Escape` | Clear Entry (CE) |
| `Delete` | Clear All (C) |
| `%` | Percent |
| `Ctrl+C` | Copy display to clipboard |

---

## 🎨 Theme

The UI uses the [Catppuccin Mocha](https://github.com/catppuccin/catppuccin) color palette:

| Element | Color | Hex |
|---------|-------|-----|
| Background | Base | `#1E1E2E` |
| Number buttons | Surface0 | `#313244` |
| Operator buttons | Surface1 | `#45475A` |
| Equals button | Blue | `#89B4FA` |
| Clear buttons | Red | `#F38BA8` |
| Display text | Text | `#CDD6F4` |

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.
