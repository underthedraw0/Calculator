#include "mainwindow.h"
#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFont>
#include <QShortcut>
#include <QTimer>

// ============================================================
// 构造与析构
// ============================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , engine_(new CalculatorEngine(this))
{
    setupUI();
    setupConnections();
    applyStyleSheet();
}

// ============================================================
// UI 布局
// ============================================================

void MainWindow::setupUI() {
    // ---- 窗口基本属性 ----
    setWindowTitle("模拟计算器");
    setFixedSize(340, 560);  // 固定大小，不允许拉伸变形

    // ---- 中心部件 ----
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(8, 12, 8, 8);
    mainLayout->setSpacing(4);

    // ---- 运算过程显示区（副屏） ----
    expressionLabel_ = new QLabel(this);
    expressionLabel_->setObjectName("expressionLabel");
    expressionLabel_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    expressionLabel_->setMinimumHeight(24);
    expressionLabel_->setText("");
    QFont exprFont("Segoe UI", 11);
    exprFont.setStyleHint(QFont::SansSerif);
    expressionLabel_->setFont(exprFont);
    mainLayout->addWidget(expressionLabel_);

    // ---- 主显示屏 ----
    display_ = new QLineEdit(this);
    display_->setObjectName("display");
    display_->setReadOnly(true);
    display_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display_->setText("0");
    display_->setMinimumHeight(56);
    QFont displayFont("Segoe UI", 28);
    displayFont.setStyleHint(QFont::SansSerif);
    display_->setFont(displayFont);
    display_->setFrame(false);
    mainLayout->addWidget(display_);

    // ---- 分隔线 ----
    QFrame *separator = new QFrame(this);
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setObjectName("separator");
    mainLayout->addWidget(separator);

    // ---- 内存指示符 ----
    memoryIndicator_ = new QLabel(this);
    memoryIndicator_->setObjectName("memoryIndicator");
    memoryIndicator_->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    memoryIndicator_->setMinimumHeight(18);
    memoryIndicator_->setText("");
    QFont memFont("Segoe UI", 9);
    memoryIndicator_->setFont(memFont);
    mainLayout->addWidget(memoryIndicator_);

    // ---- 记忆按钮行（水平布局） ----
    QHBoxLayout *memLayout = new QHBoxLayout();
    memLayout->setSpacing(4);

    btnMC_    = createButton("MC",  "btnMemory", "记忆清除 (Memory Clear)");
    btnMR_    = createButton("MR",  "btnMemory", "记忆读取 (Memory Recall)");
    btnMPlus_ = createButton("M+",  "btnMemory", "记忆加 (Memory Add)");
    btnMMinus_= createButton("M-",  "btnMemory", "记忆减 (Memory Subtract)");
    btnMS_    = createButton("MS",  "btnMemory", "记忆存储 (Memory Store)");

    memLayout->addWidget(btnMC_);
    memLayout->addWidget(btnMR_);
    memLayout->addWidget(btnMPlus_);
    memLayout->addWidget(btnMMinus_);
    memLayout->addWidget(btnMS_);
    mainLayout->addLayout(memLayout);

    // ---- 主按键网格 ----
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(4);

    // 行0：功能键
    btnPercent_    = createButton("%",   "btnFunction", "百分比");
    btnCE_         = createButton("CE",  "btnClear",    "清除当前输入");
    btnC_          = createButton("C",   "btnClear",    "全部清空");
    btnBackspace_  = createButton("⌫",   "btnFunction", "退格");

    addButtonToGrid(grid, btnPercent_,    0, 0);
    addButtonToGrid(grid, btnCE_,         0, 1);
    addButtonToGrid(grid, btnC_,          0, 2);
    addButtonToGrid(grid, btnBackspace_,  0, 3);

    // 行1：一元运算 + 除法
    btnReciprocal_ = createButton("1/x", "btnFunction", "倒数");
    btnSquare_     = createButton("x²",  "btnFunction", "平方");
    btnSqrt_       = createButton("√",   "btnFunction", "开平方根");
    btnDivide_     = createButton("÷",   "btnOperator", "除");

    addButtonToGrid(grid, btnReciprocal_, 1, 0);
    addButtonToGrid(grid, btnSquare_,     1, 1);
    addButtonToGrid(grid, btnSqrt_,       1, 2);
    addButtonToGrid(grid, btnDivide_,     1, 3);

    // 行2：7 8 9 ×
    btn7_ = createButton("7", "btnNumber", "数字7");
    btn8_ = createButton("8", "btnNumber", "数字8");
    btn9_ = createButton("9", "btnNumber", "数字9");
    btnMultiply_ = createButton("×", "btnOperator", "乘");

    addButtonToGrid(grid, btn7_,        2, 0);
    addButtonToGrid(grid, btn8_,        2, 1);
    addButtonToGrid(grid, btn9_,        2, 2);
    addButtonToGrid(grid, btnMultiply_, 2, 3);

    // 行3：4 5 6 −
    btn4_ = createButton("4", "btnNumber", "数字4");
    btn5_ = createButton("5", "btnNumber", "数字5");
    btn6_ = createButton("6", "btnNumber", "数字6");
    btnSubtract_ = createButton("−", "btnOperator", "减");

    addButtonToGrid(grid, btn4_,        3, 0);
    addButtonToGrid(grid, btn5_,        3, 1);
    addButtonToGrid(grid, btn6_,        3, 2);
    addButtonToGrid(grid, btnSubtract_, 3, 3);

    // 行4：1 2 3 +
    btn1_ = createButton("1", "btnNumber", "数字1");
    btn2_ = createButton("2", "btnNumber", "数字2");
    btn3_ = createButton("3", "btnNumber", "数字3");
    btnAdd_ = createButton("+", "btnOperator", "加");

    addButtonToGrid(grid, btn1_,  4, 0);
    addButtonToGrid(grid, btn2_,  4, 1);
    addButtonToGrid(grid, btn3_,  4, 2);
    addButtonToGrid(grid, btnAdd_, 4, 3);

    // 行5：± 0 . =
    btnNegate_  = createButton("±",  "btnFunction", "取反");
    btn0_       = createButton("0",  "btnNumber",   "数字0");
    btnDecimal_ = createButton(".",  "btnNumber",   "小数点");
    btnEquals_  = createButton("=",  "btnEquals",   "等于");

    addButtonToGrid(grid, btnNegate_,  5, 0);
    addButtonToGrid(grid, btn0_,       5, 1);
    addButtonToGrid(grid, btnDecimal_, 5, 2);
    addButtonToGrid(grid, btnEquals_,  5, 3);

    mainLayout->addLayout(grid);
}

void MainWindow::setupDisplay() {
    // 已在 setupUI() 中完成，保留空实现供扩展
}

void MainWindow::setupButtons() {
    // 已在 setupUI() 中完成，保留空实现供扩展
}

QPushButton* MainWindow::createButton(const QString &text,
                                       const QString &objectName,
                                       const QString &tooltip) {
    QPushButton *btn = new QPushButton(text, this);
    if (!objectName.isEmpty())
        btn->setObjectName(objectName);
    if (!tooltip.isEmpty())
        btn->setToolTip(tooltip);
    btn->setMinimumHeight(42);
    btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    QFont btnFont("Segoe UI", 13);
    btnFont.setStyleHint(QFont::SansSerif);
    btn->setFont(btnFont);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setFocusPolicy(Qt::NoFocus);  // 防止按钮抢键盘焦点
    return btn;
}

void MainWindow::addButtonToGrid(QGridLayout *grid, QPushButton *btn,
                                  int row, int col, int rowSpan, int colSpan) {
    grid->addWidget(btn, row, col, rowSpan, colSpan);
}

// ============================================================
// 信号与槽连接
// ============================================================

void MainWindow::setupConnections() {
    // ---- 引擎 → UI 更新 ----
    connect(engine_, &CalculatorEngine::displayChanged,
            display_, &QLineEdit::setText);
    connect(engine_, &CalculatorEngine::expressionChanged,
            expressionLabel_, &QLabel::setText);
    connect(engine_, &CalculatorEngine::memoryStateChanged, this,
            [this](bool hasMem) {
        memoryIndicator_->setText(hasMem ? "M" : "");
    });
    connect(engine_, &CalculatorEngine::errorOccurred, this,
            [this](const QString & /*msg*/) {
        // 显示错误后 1.5 秒自动清除
        QTimer::singleShot(1500, this, [this]() {
            if (engine_->state() == CalculatorEngine::State::ERROR) {
                engine_->clearAll();
            }
        });
    });

    // ---- 数字按钮 0-9 ----
    connect(btn0_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(0); });
    connect(btn1_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(1); });
    connect(btn2_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(2); });
    connect(btn3_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(3); });
    connect(btn4_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(4); });
    connect(btn5_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(5); });
    connect(btn6_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(6); });
    connect(btn7_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(7); });
    connect(btn8_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(8); });
    connect(btn9_, &QPushButton::clicked, this, [this]() { engine_->inputDigit(9); });

    // ---- 小数点 ----
    connect(btnDecimal_, &QPushButton::clicked,
            engine_, &CalculatorEngine::inputDecimal);

    // ---- 四则运算符 ----
    connect(btnAdd_,      &QPushButton::clicked, [this]() { engine_->inputOperator("+"); });
    connect(btnSubtract_, &QPushButton::clicked, [this]() { engine_->inputOperator("-"); });
    connect(btnMultiply_, &QPushButton::clicked, [this]() { engine_->inputOperator("*"); });
    connect(btnDivide_,   &QPushButton::clicked, [this]() { engine_->inputOperator("/"); });

    // ---- 等号 ----
    connect(btnEquals_, &QPushButton::clicked,
            engine_, &CalculatorEngine::inputEquals);

    // ---- 清空 ----
    connect(btnC_,  &QPushButton::clicked, engine_, &CalculatorEngine::clearAll);
    connect(btnCE_, &QPushButton::clicked, engine_, &CalculatorEngine::clearEntry);

    // ---- 退格 ----
    connect(btnBackspace_, &QPushButton::clicked,
            engine_, &CalculatorEngine::inputBackspace);

    // ---- 一元运算 ----
    connect(btnNegate_,     &QPushButton::clicked, engine_, &CalculatorEngine::negate);
    connect(btnSqrt_,       &QPushButton::clicked, engine_, &CalculatorEngine::squareRoot);
    connect(btnReciprocal_, &QPushButton::clicked, engine_, &CalculatorEngine::reciprocal);
    connect(btnSquare_,     &QPushButton::clicked, engine_, &CalculatorEngine::square);

    // ---- 百分比 ----
    connect(btnPercent_, &QPushButton::clicked,
            engine_, &CalculatorEngine::percent);

    // ---- 寄存器操作 ----
    connect(btnMPlus_,  &QPushButton::clicked, [this]() { engine_->memoryAdd(0); });
    connect(btnMMinus_, &QPushButton::clicked, [this]() { engine_->memorySubtract(0); });
    connect(btnMS_,     &QPushButton::clicked, [this]() { engine_->memoryStore(0); });
    connect(btnMR_,     &QPushButton::clicked, [this]() {
        if (engine_->hasMemory()) {
            double val = engine_->memoryRecall(0);
            engine_->setDisplayValue(val);
        }
    });
    connect(btnMC_, &QPushButton::clicked, [this]() {
        engine_->memoryClear();
        QTimer::singleShot(200, this, [this]() {
            memoryIndicator_->setText("");
        });
    });
}

// ============================================================
// 键盘事件
// ============================================================

void MainWindow::keyPressEvent(QKeyEvent *event) {
    int key = event->key();
    Qt::KeyboardModifiers mods = event->modifiers();

    // ---- 数字键（主键盘和小键盘） ----
    if (key >= Qt::Key_0 && key <= Qt::Key_9) {
        engine_->inputDigit(key - Qt::Key_0);
        animateButtonPress(key - Qt::Key_0);
        return;
    }

    // ---- 小键盘运算符 ----
    switch (key) {
    case Qt::Key_Plus:
        engine_->inputOperator("+");
        animateButtonPress(-1);  // + button
        return;
    case Qt::Key_Minus:
        engine_->inputOperator("-");
        return;
    case Qt::Key_Asterisk:
        engine_->inputOperator("*");
        return;
    case Qt::Key_Slash:
        engine_->inputOperator("/");
        return;

    // ---- 等号（Enter / =） ----
    case Qt::Key_Enter:
    case Qt::Key_Return:
    case Qt::Key_Equal:
        engine_->inputEquals();
        return;

    // ---- 小数点 ----
    case Qt::Key_Period:
    case Qt::Key_Comma:
        engine_->inputDecimal();
        return;

    // ---- 退格 ----
    case Qt::Key_Backspace:
        engine_->inputBackspace();
        return;

    // ---- 清空 ----
    case Qt::Key_Delete:
        engine_->clearAll();
        return;
    case Qt::Key_Escape:
        engine_->clearEntry();
        return;

    // ---- 百分号 ----
    case Qt::Key_Percent:
        engine_->percent();
        return;

    // ---- 其他 ----
    default:
        break;
    }

    // ---- Ctrl 快捷键 ----
    if (mods & Qt::ControlModifier) {
        switch (key) {
        case Qt::Key_C:  // Ctrl+C → 复制显示屏内容
            if (display_->hasSelectedText() || !display_->text().isEmpty()) {
                display_->selectAll();
                display_->copy();
                display_->deselect();
            }
            return;
        case Qt::Key_V:  // Ctrl+V → 不做粘贴
            return;
        default:
            break;
        }
    }

    QMainWindow::keyPressEvent(event);
}

void MainWindow::animateButtonPress(int digit) {
    QPushButton *target = nullptr;
    switch (digit) {
    case 0: target = btn0_; break;
    case 1: target = btn1_; break;
    case 2: target = btn2_; break;
    case 3: target = btn3_; break;
    case 4: target = btn4_; break;
    case 5: target = btn5_; break;
    case 6: target = btn6_; break;
    case 7: target = btn7_; break;
    case 8: target = btn8_; break;
    case 9: target = btn9_; break;
    case -1: target = btnAdd_; break;
    default: return;
    }
    if (target) {
        target->setDown(true);
        QTimer::singleShot(80, target, [target]() {
            target->setDown(false);
        });
    }
}

// ============================================================
// QSS 样式表
// ============================================================

void MainWindow::applyStyleSheet() {
    // 由于 Windows 高 DPI 适配问题，使用像素值而非 pt
    setStyleSheet(R"(
        /* ---- 窗口背景 ---- */
        QMainWindow {
            background-color: #1e1e2e;
        }
        QWidget {
            background-color: #1e1e2e;
        }

        /* ---- 运算过程标签 ---- */
        QLabel#expressionLabel {
            color: #a6adc8;
            background: transparent;
            padding: 0px 8px;
        }

        /* ---- 主显示屏 ---- */
        QLineEdit#display {
            color: #cdd6f4;
            background: transparent;
            border: none;
            padding: 4px 8px;
            font-size: 30px;
            font-weight: bold;
        }

        /* ---- 分隔线 ---- */
        QFrame#separator {
            color: #45475a;
            background-color: #45475a;
            max-height: 1px;
            margin: 4px 0px;
        }

        /* ---- 内存指示符 ---- */
        QLabel#memoryIndicator {
            color: #f9e2af;
            background: transparent;
            padding: 0px 8px;
            font-weight: bold;
        }

        /* ---- 数字按钮 ---- */
        QPushButton#btnNumber {
            background-color: #313244;
            color: #cdd6f4;
            border: 1px solid #45475a;
            border-radius: 6px;
            font-size: 15px;
            font-weight: bold;
        }
        QPushButton#btnNumber:hover {
            background-color: #45475a;
        }
        QPushButton#btnNumber:pressed {
            background-color: #585b70;
        }

        /* ---- 运算符按钮 ---- */
        QPushButton#btnOperator {
            background-color: #45475a;
            color: #cdd6f4;
            border: 1px solid #585b70;
            border-radius: 6px;
            font-size: 17px;
            font-weight: bold;
        }
        QPushButton#btnOperator:hover {
            background-color: #585b70;
        }
        QPushButton#btnOperator:pressed {
            background-color: #6c7086;
        }

        /* ---- 等号按钮 ---- */
        QPushButton#btnEquals {
            background-color: #89b4fa;
            color: #1e1e2e;
            border: 1px solid #89b4fa;
            border-radius: 6px;
            font-size: 19px;
            font-weight: bold;
        }
        QPushButton#btnEquals:hover {
            background-color: #74c7ec;
        }
        QPushButton#btnEquals:pressed {
            background-color: #89dceb;
        }

        /* ---- 功能按钮（1/x, x², √, ±, %, ⌫） ---- */
        QPushButton#btnFunction {
            background-color: #313244;
            color: #a6adc8;
            border: 1px solid #45475a;
            border-radius: 6px;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton#btnFunction:hover {
            background-color: #45475a;
        }
        QPushButton#btnFunction:pressed {
            background-color: #585b70;
            color: #cdd6f4;
        }

        /* ---- 清除按钮 ---- */
        QPushButton#btnClear {
            background-color: #f38ba8;
            color: #1e1e2e;
            border: 1px solid #f38ba8;
            border-radius: 6px;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton#btnClear:hover {
            background-color: #eba0ac;
        }
        QPushButton#btnClear:pressed {
            background-color: #f2cdcd;
        }

        /* ---- 记忆按钮 ---- */
        QPushButton#btnMemory {
            background-color: #1e1e2e;
            color: #a6adc8;
            border: 1px solid #45475a;
            border-radius: 6px;
            font-size: 12px;
            font-weight: bold;
            min-height: 34px;
        }
        QPushButton#btnMemory:hover {
            background-color: #313244;
        }
        QPushButton#btnMemory:pressed {
            background-color: #45475a;
            color: #cdd6f4;
        }
    )");
}

// end of mainwindow.cpp
