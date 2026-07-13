# 模拟计算器 — 程序语言课程设计

浙江工业大学 2026年暑期课程设计 | 3人小组项目

## 功能特性

### 基础功能（全部实现 ✅）
- ✅ 计算器窗口界面
- ✅ 按键输入数字和运算符
- ✅ 四则运算（+ − × ÷）+ 连续运算
- ✅ 等号重复计算
- ✅ 退格、CE（清除当前）、C（全部清空）
- ✅ 寄存器存取：M+ M- MS MR MC
- ✅ 一元运算：±（取反）、√（开根号）、1/x（倒数）
- ✅ 运算过程副屏显示

### 扩展功能
- ✅ x²（平方）、%（百分比）
- ✅ 深色主题UI（Catppuccin Mocha配色）
- ✅ 键盘快捷键支持
- ✅ 异常处理（除零、负数开根等显示Error，1.5秒自动恢复）

## 技术栈

- **语言**：C++17
- **GUI框架**：Qt 6.x（兼容 Qt 5.15+）
- **构建工具**：CMake 3.16+
- **核心算法**：调度场算法（Shunting-yard Algorithm）

## 项目结构

```
Calculator/
├── CMakeLists.txt              # CMake 构建配置
├── src/
│   ├── main.cpp                # 程序入口
│   ├── mainwindow.h/cpp        # 主窗口（View + Controller）
│   ├── calculator_engine.h/cpp # 计算引擎（Model 核心）
│   ├── expression_parser.h/cpp # 表达式解析器（调度场算法）
│   └── register_memory.h       # 寄存器存储
├── report/
│   └── 实验报告.md              # 完整实验报告
└── README.md
```

## 编译运行

### 前置要求
- Qt 6.x（或 Qt 5.15+）
- CMake 3.16+
- 支持 C++17 的编译器（MinGW / MSVC / GCC / Clang）

### 构建步骤

```bash
# 1. 在项目根目录创建 build 目录
mkdir build && cd build

# 2. CMake 配置（如果用 Qt5，将 Qt6 改为 Qt5）
cmake ..

# 3. 编译
cmake --build .

# 4. 运行
./Calculator      # Linux / macOS
Calculator.exe    # Windows
```

### 在 Qt Creator 中打开

1. 启动 Qt Creator
2. 文件 → 打开文件或项目 → 选择 `CMakeLists.txt`
3. 选择编译套件（Kit）
4. 点击运行（Ctrl+R）

## 架构设计

采用 MVC 三层架构：

```
View 层 (MainWindow) ←→ Controller (信号槽映射) ←→ Model 层 (CalculatorEngine)
                                                      ├── ExpressionParser
                                                      └── RegisterMemory
```

- **View**：Qt 按钮、显示屏、副屏（QSS深色主题）
- **Controller**：MainWindow 中的信号槽连接逻辑
- **Model**：纯计算逻辑，不依赖 UI

## 核心算法

表达式求值使用 **调度场算法（Shunting-yard）**：

```
输入: "3 + 5 × 2"
分词: [3, +, 5, ×, 2]
中缀→后缀 (调度场): [3, 5, 2, ×, +]
后缀求值: 3 + (5×2) = 13
```

支持运算符优先级、结合性、一元函数、括号嵌套（底层支持）。

## 注意事项

- 本项目的实验报告在 `report/实验报告.md`，可通过 Pandoc 转为 Word：
  ```bash
  pandoc 实验报告.md -o 实验报告.docx
  ```
- Windows下Qt安装时需勾选 MinGW 组件（或使用 MSVC 配合 Visual Studio）
