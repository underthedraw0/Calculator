#include "calculator_engine.h"
#include <QRegularExpression>
#include <cmath>
#include <stdexcept>

CalculatorEngine::CalculatorEngine(QObject *parent)
    : QObject(parent)
    , currentInput_("0")
    , lastResult_(0.0)
    , lastOperand_(0.0)
    , state_(State::INPUT)
    , waitingForOperand_(true)
{
}

// ============================================================
// 格式化工具
// ============================================================

QString CalculatorEngine::formatNumber(double value) {
    if (std::isnan(value))
        return "Error";
    if (std::isinf(value))
        return value > 0 ? "Infinity" : "-Infinity";

    // 用足够精度输出，再去掉尾部多余零
    QString str = QString::number(value, 'g', 15);

    // 对于科学计数法（如 1e+10），保持原样
    if (str.contains('e') || str.contains('E'))
        return str;

    // 确保有小数点时至少一位小数，否则保持整数
    // g 格式已经很好了，直接返回
    return str;
}

double CalculatorEngine::currentValue() const {
    return currentInput_.toDouble();
}

void CalculatorEngine::setError(const QString &msg) {
    state_ = State::ERROR;
    currentInput_ = "Error";
    expression_.clear();
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
    emit errorOccurred(msg);
}

QString CalculatorEngine::fullExpression() const {
    // 从表达式文本中提取可求值的表达式
    // 格式类似 "3 + 5 × 2"
    QString expr = expression_ + currentInput_;
    // 替换显示用的符号为计算用符号
    expr.replace("×", "*");
    expr.replace("÷", "/");
    expr.replace("−", "-");
    // 去掉空格
    expr.remove(' ');
    return expr;
}

// ============================================================
// 数字输入
// ============================================================

void CalculatorEngine::inputDigit(int digit) {
    if (state_ == State::ERROR) {
        clearAll();
    }

    if (state_ == State::RESULT) {
        // 按了等号后再输入数字：开启新表达式
        currentInput_ = "0";
        expression_.clear();
        waitingForOperand_ = true;
    }

    if (waitingForOperand_) {
        currentInput_ = QString::number(digit);
        waitingForOperand_ = false;
    } else {
        if (currentInput_ == "0" && digit != 0) {
            currentInput_ = QString::number(digit);
        } else if (currentInput_ == "0" && digit == 0) {
            // 多输入0忽略
        } else {
            currentInput_ += QString::number(digit);
        }
    }

    state_ = State::INPUT;
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
}

// ============================================================
// 小数点
// ============================================================

void CalculatorEngine::inputDecimal() {
    if (state_ == State::ERROR) {
        clearAll();
    }
    if (state_ == State::RESULT) {
        currentInput_ = "0";
        expression_.clear();
        waitingForOperand_ = true;
    }

    if (waitingForOperand_) {
        currentInput_ = "0.";
        waitingForOperand_ = false;
    } else {
        if (!currentInput_.contains('.')) {
            currentInput_ += '.';
        }
    }

    state_ = State::INPUT;
    emit displayChanged(currentInput_);
}

// ============================================================
// 运算符
// ============================================================

void CalculatorEngine::inputOperator(const QString &op) {
    if (state_ == State::ERROR) return;

    if (state_ == State::RESULT) {
        // 刚算了结果，又按运算符：用结果继续运算
        expression_ = formatNumber(lastResult_) + " " + op + " ";
        currentInput_ = "0";
        waitingForOperand_ = true;
        state_ = State::OPERATOR;
        lastOperator_ = op;
        emit expressionChanged(expression_);
        return;
    }

    if (waitingForOperand_ && !expression_.isEmpty()) {
        // 连续按运算符：替换最后一个运算符
        // 表达式格式："3 + "，替换 "+" 为新的运算符
        int lastSpace = expression_.lastIndexOf(' ');
        if (lastSpace > 0) {
            int secondLast = expression_.lastIndexOf(' ', lastSpace - 1);
            if (secondLast >= 0) {
                expression_ = expression_.left(secondLast + 2) + op + " ";
            }
        }
    } else {
        // 正常流程：把当前数字追加到表达式，再加运算符
        expression_ += currentInput_ + " " + op + " ";
    }

    lastOperator_ = op;
    waitingForOperand_ = true;
    state_ = State::OPERATOR;

    emit expressionChanged(expression_);
}

// ============================================================
// 等号
// ============================================================

void CalculatorEngine::inputEquals() {
    if (state_ == State::ERROR) {
        clearAll();
        return;
    }

    if (state_ == State::RESULT) {
        // 重复上一次计算：用上一次的运算符和操作数
        // 例如：之前是 4-2+3=5，再按等号：5+3=8（重复最后一个运算符和操作数）
        try {
            double current = currentInput_.toDouble();
            QString expr = formatNumber(current) + " "
                         + lastOperator_ + " "
                         + formatNumber(lastOperand_);
            // 替换符号
            expr.replace("×", "*");
            expr.replace("÷", "/");
            expr.replace("−", "-");

            double result = parser_.evaluate(expr.toStdString());
            expression_ = formatNumber(current) + " "
                        + lastOperator_ + " "
                        + formatNumber(lastOperand_) + " =";
            currentInput_ = formatNumber(result);
            lastResult_ = result;
            // lastOperand_ 保持不变

            emit displayChanged(currentInput_);
            emit expressionChanged(expression_);
        } catch (const std::runtime_error &e) {
            setError(QString::fromStdString(e.what()));
        }
        return;
    }

    // 正常计算
    try {
        QString expr = expression_ + currentInput_;
        expr.replace("×", "*");
        expr.replace("÷", "/");
        expr.replace("−", "-");

        // 记录操作数（用于后续等号重复）
        // 找最后一个运算符后面的数字
        if (!waitingForOperand_) {
            lastOperand_ = currentInput_.toDouble();
        }

        double result = parser_.evaluate(expr.toStdString());
        expression_ = expression_ + currentInput_ + " =";
        currentInput_ = formatNumber(result);
        lastResult_ = result;
        state_ = State::RESULT;
        waitingForOperand_ = true;

        emit displayChanged(currentInput_);
        emit expressionChanged(expression_);
    } catch (const std::runtime_error &e) {
        setError(QString::fromStdString(e.what()));
    }
}

// ============================================================
// 退格
// ============================================================

void CalculatorEngine::inputBackspace() {
    if (state_ == State::ERROR) {
        clearAll();
        return;
    }
    if (state_ == State::RESULT) {
        clearAll();
        return;
    }
    if (waitingForOperand_) return;  // 正在等操作数，没有可删的

    if (currentInput_.length() > 1) {
        currentInput_.chop(1);
    } else {
        currentInput_ = "0";
        waitingForOperand_ = true;
    }

    // 修正 -0 这种情况
    if (currentInput_ == "-") {
        currentInput_ = "0";
    }

    emit displayChanged(currentInput_);
}

// ============================================================
// 清空
// ============================================================

void CalculatorEngine::clearEntry() {
    currentInput_ = "0";
    waitingForOperand_ = true;
    if (state_ == State::ERROR) {
        expression_.clear();
    }
    state_ = State::INPUT;
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
}

void CalculatorEngine::clearAll() {
    currentInput_ = "0";
    expression_.clear();
    lastResult_ = 0.0;
    lastOperand_ = 0.0;
    lastOperator_.clear();
    waitingForOperand_ = true;
    state_ = State::INPUT;
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
}

// ============================================================
// 一元运算
// ============================================================

void CalculatorEngine::negate() {
    if (state_ == State::ERROR) return;
    if (state_ == State::RESULT) {
        // 对结果取反
        double val = lastResult_;
        val = -val;
        currentInput_ = formatNumber(val);
        lastResult_ = val;
        expression_ = "negate(" + formatNumber(-val) + ")";
        state_ = State::RESULT;
    } else {
        double val = currentInput_.toDouble();
        val = -val;
        currentInput_ = formatNumber(val);
    }
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
}

void CalculatorEngine::squareRoot() {
    if (state_ == State::ERROR) return;
    try {
        double val = (state_ == State::RESULT) ? lastResult_ : currentInput_.toDouble();
        double result = ExpressionParser::applyUnary("sqrt", val);
        expression_ = "√(" + formatNumber(val) + ")";
        currentInput_ = formatNumber(result);
        lastResult_ = result;
        state_ = State::RESULT;
        waitingForOperand_ = true;
        emit displayChanged(currentInput_);
        emit expressionChanged(expression_);
    } catch (const std::runtime_error &e) {
        setError(QString::fromStdString(e.what()));
    }
}

void CalculatorEngine::reciprocal() {
    if (state_ == State::ERROR) return;
    try {
        double val = (state_ == State::RESULT) ? lastResult_ : currentInput_.toDouble();
        double result = ExpressionParser::applyUnary("reciprocal", val);
        expression_ = "1/(" + formatNumber(val) + ")";
        currentInput_ = formatNumber(result);
        lastResult_ = result;
        state_ = State::RESULT;
        waitingForOperand_ = true;
        emit displayChanged(currentInput_);
        emit expressionChanged(expression_);
    } catch (const std::runtime_error &e) {
        setError(QString::fromStdString(e.what()));
    }
}

void CalculatorEngine::square() {
    if (state_ == State::ERROR) return;
    double val = (state_ == State::RESULT) ? lastResult_ : currentInput_.toDouble();
    double result = val * val;
    expression_ = "sqr(" + formatNumber(val) + ")";
    currentInput_ = formatNumber(result);
    lastResult_ = result;
    state_ = State::RESULT;
    waitingForOperand_ = true;
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
}

void CalculatorEngine::percent() {
    if (state_ == State::ERROR) return;
    double val = (state_ == State::RESULT) ? lastResult_ : currentInput_.toDouble();
    double result = val / 100.0;
    currentInput_ = formatNumber(result);
    lastResult_ = result;
    state_ = State::RESULT;
    waitingForOperand_ = true;
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
}

void CalculatorEngine::setDisplayValue(double value) {
    currentInput_ = formatNumber(value);
    expression_.clear();
    lastResult_ = value;
    lastOperand_ = 0.0;
    lastOperator_.clear();
    waitingForOperand_ = true;
    state_ = State::RESULT;
    emit displayChanged(currentInput_);
    emit expressionChanged(expression_);
}

// ============================================================
// 寄存器操作
// ============================================================

void CalculatorEngine::memoryAdd(int slot) {
    double val = (state_ == State::RESULT) ? lastResult_ : currentInput_.toDouble();
    memory_.add(slot, val);
    emit memoryStateChanged(memory_.hasAnyValue());
}

void CalculatorEngine::memorySubtract(int slot) {
    double val = (state_ == State::RESULT) ? lastResult_ : currentInput_.toDouble();
    memory_.subtract(slot, val);
    emit memoryStateChanged(memory_.hasAnyValue());
}

void CalculatorEngine::memoryStore(int slot) {
    double val = (state_ == State::RESULT) ? lastResult_ : currentInput_.toDouble();
    memory_.store(slot, val);
    emit memoryStateChanged(memory_.hasAnyValue());
}

double CalculatorEngine::memoryRecall(int slot) const {
    return memory_.recall(slot);
}

void CalculatorEngine::memoryClear() {
    memory_.clearAll();
    emit memoryStateChanged(false);
}

bool CalculatorEngine::hasMemory() const {
    return memory_.hasAnyValue();
}

// ============================================================
// 查询
// ============================================================

QString CalculatorEngine::displayText() const {
    return currentInput_;
}

QString CalculatorEngine::expressionText() const {
    return expression_;
}
