#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QKeyEvent>
#include "calculator_engine.h"

/**
 * 主窗口 — View + Controller 层
 *
 * 负责：
 *   - 构建计算器界面布局
 *   - 将按钮点击信号连接到引擎
 *   - 处理键盘输入
 *   - 应用 QSS 样式
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    void keyPressEvent(QKeyEvent *event) override;  // 键盘事件

private:
    // ---- UI 构建 ----
    void setupUI();
    void setupDisplay();
    void setupButtons();
    void setupConnections();
    void applyStyleSheet();

    // ---- 按钮工厂 ----
    QPushButton* createButton(const QString &text,
                              const QString &objectName = "",
                              const QString &tooltip = "");
    void addButtonToGrid(QGridLayout *grid, QPushButton *btn,
                         int row, int col, int rowSpan = 1, int colSpan = 1);

    // ---- 引擎交互 ----
    void onDigitClicked();
    void onOperatorClicked();
    void onEqualsClicked();
    void onClearClicked();
    void onClearEntryClicked();
    void onBackspaceClicked();
    void onUnaryClicked();
    void onMemoryClicked();
    void onDecimalClicked();
    void onPercentClicked();
    void animateButtonPress(int digit);  // 按钮按下动画

    // ---- UI 组件 ----
    QLabel      *expressionLabel_;   // 运算过程显示（副屏）
    QLineEdit   *display_;           // 主显示屏
    QLabel      *memoryIndicator_;   // 内存指示符 "M"

    // 按钮（需要访问以设置样式等）
    QPushButton *btnMC_, *btnMR_, *btnMPlus_, *btnMMinus_, *btnMS_;
    QPushButton *btnPercent_, *btnCE_, *btnC_, *btnBackspace_;
    QPushButton *btnReciprocal_, *btnSquare_, *btnSqrt_, *btnDivide_;
    QPushButton *btn7_, *btn8_, *btn9_, *btnMultiply_;
    QPushButton *btn4_, *btn5_, *btn6_, *btnSubtract_;
    QPushButton *btn1_, *btn2_, *btn3_, *btnAdd_;
    QPushButton *btnNegate_, *btn0_, *btnDecimal_, *btnEquals_;

    // ---- 引擎 ----
    CalculatorEngine *engine_;
};

#endif // MAINWINDOW_H
