#include "expression_parser.h"
#include <cctype>
#include <cmath>
#include <sstream>
#include <stdexcept>

// ============================================================
// 公开接口
// ============================================================

double ExpressionParser::evaluate(const std::string &expr) {
    if (expr.empty()) return 0.0;
    auto tokens = tokenize(expr);
    if (tokens.empty()) return 0.0;
    auto postfix = infixToPostfix(tokens);
    return evalPostfix(postfix);
}

double ExpressionParser::applyUnary(const std::string &op, double value) {
    if (op == "negate") {
        return -value;
    }
    if (op == "sqrt") {
        if (value < 0.0)
            throw std::runtime_error("负数不能开平方根");
        return std::sqrt(value);
    }
    if (op == "reciprocal") {
        if (value == 0.0)
            throw std::runtime_error("除数不能为零");
        return 1.0 / value;
    }
    if (op == "percent") {
        return value / 100.0;
    }
    if (op == "square") {
        return value * value;
    }
    throw std::runtime_error("未知的一元运算: " + op);
}

// ============================================================
// 步骤1：字符串 → Token 序列
// ============================================================

std::vector<Token> ExpressionParser::tokenize(const std::string &expr) {
    std::vector<Token> tokens;
    size_t i = 0;
    bool expectUnary = true;  // 表达式开头或左括号后，运算符视为一元

    while (i < expr.size()) {
        char ch = expr[i];

        // 跳过空格
        if (std::isspace(static_cast<unsigned char>(ch))) {
            ++i;
            continue;
        }

        // 数字（含小数点）
        if (std::isdigit(static_cast<unsigned char>(ch)) || ch == '.') {
            std::string numStr;
            while (i < expr.size() &&
                   (std::isdigit(static_cast<unsigned char>(expr[i])) ||
                    expr[i] == '.')) {
                numStr += expr[i];
                ++i;
            }
            Token t;
            t.type = TokenType::NUMBER;
            t.value = std::stod(numStr);
            tokens.push_back(t);
            expectUnary = false;
            continue;
        }

        // 运算符
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%') {
            // 处理一元正负号
            if ((ch == '+' || ch == '-') && expectUnary) {
                if (ch == '-') {
                    Token t;
                    t.type = TokenType::FUNCTION;
                    t.op = "negate";
                    tokens.push_back(t);
                }
                // '+' 一元正号直接忽略
                ++i;
                expectUnary = true;  // 仍然期待一元
                continue;
            }

            Token t;
            t.type = TokenType::OPERATOR;
            t.op = std::string(1, ch);
            tokens.push_back(t);
            expectUnary = true;  // 运算符后又期待一元
            ++i;
            continue;
        }

        // 括号
        if (ch == '(') {
            Token t;
            t.type = TokenType::LPAREN;
            t.op = "(";
            tokens.push_back(t);
            expectUnary = true;
            ++i;
            continue;
        }
        if (ch == ')') {
            Token t;
            t.type = TokenType::RPAREN;
            t.op = ")";
            tokens.push_back(t);
            expectUnary = false;
            ++i;
            continue;
        }

        // 未知字符，跳过
        ++i;
    }

    return tokens;
}

// ============================================================
// 步骤2：中缀 → 后缀（调度场算法）
// ============================================================

std::vector<Token> ExpressionParser::infixToPostfix(
    const std::vector<Token> &tokens) {

    std::vector<Token> output;
    std::stack<Token> opStack;

    for (const auto &tok : tokens) {
        switch (tok.type) {
        case TokenType::NUMBER:
            output.push_back(tok);
            break;

        case TokenType::FUNCTION:
            opStack.push(tok);
            break;

        case TokenType::OPERATOR:
            // 弹出栈中优先级更高或相等的运算符
            while (!opStack.empty() &&
                   opStack.top().type != TokenType::LPAREN &&
                   (opStack.top().precedence() > tok.precedence() ||
                    (opStack.top().precedence() == tok.precedence() &&
                     tok.isLeftAssociative()))) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            opStack.push(tok);
            break;

        case TokenType::LPAREN:
            opStack.push(tok);
            break;

        case TokenType::RPAREN:
            // 弹出直到左括号
            while (!opStack.empty() &&
                   opStack.top().type != TokenType::LPAREN) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            if (!opStack.empty()) {
                opStack.pop();  // 丢弃左括号
            }
            // 如果左括号前是一元函数，也弹出
            if (!opStack.empty() &&
                opStack.top().type == TokenType::FUNCTION) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            break;

        default:
            break;
        }
    }

    // 弹出栈中剩余运算符
    while (!opStack.empty()) {
        output.push_back(opStack.top());
        opStack.pop();
    }

    return output;
}

// ============================================================
// 步骤3：后缀求值
// ============================================================

double ExpressionParser::evalPostfix(const std::vector<Token> &postfix) {
    std::stack<double> st;

    for (const auto &tok : postfix) {
        if (tok.type == TokenType::NUMBER) {
            st.push(tok.value);
        }
        else if (tok.type == TokenType::FUNCTION) {
            // 一元函数
            if (st.empty())
                throw std::runtime_error("表达式错误：缺少操作数");
            double operand = st.top();
            st.pop();
            st.push(applyUnary(tok.op, operand));
        }
        else if (tok.type == TokenType::OPERATOR) {
            // 二元运算符
            if (st.size() < 2)
                throw std::runtime_error("表达式错误：缺少操作数");
            double rhs = st.top(); st.pop();
            double lhs = st.top(); st.pop();

            if (tok.op == "+")      st.push(lhs + rhs);
            else if (tok.op == "-") st.push(lhs - rhs);
            else if (tok.op == "*") st.push(lhs * rhs);
            else if (tok.op == "/") {
                if (rhs == 0.0)
                    throw std::runtime_error("除数不能为零");
                st.push(lhs / rhs);
            }
            else if (tok.op == "%") {
                if (rhs == 0.0)
                    throw std::runtime_error("取模运算除数不能为零");
                st.push(std::fmod(lhs, rhs));
            }
        }
    }

    if (st.empty())
        throw std::runtime_error("表达式错误");

    return st.top();
}
