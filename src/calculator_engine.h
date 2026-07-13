#ifndef CALCULATOR_ENGINE_H
#define CALCULATOR_ENGINE_H

#include <QObject>
#include <QString>
#include <stdexcept>
#include "expression_parser.h"
#include "register_memory.h"

/**
 * 计算器引擎 — Model 层核心
 *
 * 职责：
 *   - 管理当前输入的表达式字符串
 *   - 调用 ExpressionParser 完成计算
 *   - 维护上一次运算信息（用于等号重复功能）
 *   - 管理寄存器
 *
 * 通过 Qt 信号通知 View 层更新显示。
 */
class CalculatorEngine : public QObject {
    Q_OBJECT

public:
    enum class State {
        INPUT,          // 正在输入数字
        OPERATOR,       // 刚输入了运算符，等待下一个数字
        RESULT,         // 刚按了等号，显示了结果
        ERROR           // 错误状态
    };

    explicit CalculatorEngine(QObject *parent = nullptr);

    // ---- 输入处理 ----
    void inputDigit(int digit);              // 数字 0-9
    void inputDecimal();                     // 小数点
    void inputOperator(const QString &op);   // +, -, *, /
    void inputEquals();                      // =
    void inputBackspace();                   // 退格
    void clearEntry();                       // CE — 清除当前输入
    void clearAll();                         // C / AC — 全部清空

    // ---- 一元运算（立即对当前显示的值执行） ----
    void negate();                           // ± 取反
    void squareRoot();                       // √ 开根号
    void square();                           // x² 平方
    void reciprocal();                       // 1/x 倒数
    void percent();                          // % 百分比

    // ---- 直接设置值（用于 MR 等操作） ----
    void setDisplayValue(double value);      // 直接设置显示值并重置状态

    // ---- 寄存器操作 ----
    void memoryAdd(int slot = 0);            // M+
    void memorySubtract(int slot = 0);       // M-
    void memoryStore(int slot = 0);          // MS
    double memoryRecall(int slot = 0) const; // MR
    void memoryClear();                      // MC
    bool hasMemory() const;                  // 是否有存储值

    // ---- 查询 ----
    QString displayText() const;             // 当前显示的数字
    QString expressionText() const;          // 运算过程文本
    State state() const { return state_; }

signals:
    void displayChanged(const QString &text);        // 主显示屏变化
    void expressionChanged(const QString &text);     // 运算过程变化
    void memoryStateChanged(bool hasMemory);         // 内存状态变化
    void errorOccurred(const QString &errorMsg);     // 出错

private:
    // 格式化数字：去掉尾部多余的零
    static QString formatNumber(double value);
    // 获取当前显示值
    double currentValue() const;
    // 设置错误状态
    void setError(const QString &msg);
    // 获取完整表达式用于求值
    QString fullExpression() const;

    ExpressionParser parser_;
    RegisterMemory    memory_;

    QString currentInput_;      // 当前正在输入的数字字符串
    QString expression_;        // 完整表达式字符串（用于展示）
    double  lastResult_;        // 上一次计算结果
    QString lastOperator_;      // 上一个运算符（用于等号重复）
    double  lastOperand_;       // 上一个操作数（用于等号重复）
    State   state_;
    bool    waitingForOperand_; // 是否等待输入新操作数（刚按了运算符）
};

#endif // CALCULATOR_ENGINE_H
