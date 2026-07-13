#ifndef EXPRESSION_PARSER_H
#define EXPRESSION_PARSER_H

#include <string>
#include <vector>
#include <stack>
#include <stdexcept>

/**
 * 表达式解析器 — 基于调度场算法（Shunting-yard Algorithm）
 *
 * 核心流程：
 *   1. Tokenizer   : 将字符串 "3+5*2" 拆分为 token 序列
 *   2. 中缀→后缀  : 用调度场算法将中缀表达式转为后缀（逆波兰）
 *   3. 求值        : 用栈对后缀表达式求值
 *
 * 支持的运算：
 *   二元：+  -  *  /  %（取模）
 *   一元：√(sqrt)  ±(negate)  1/x(reciprocal)
 *   括号：(  )
 */

// ---- Token 定义 ----
enum class TokenType {
    NUMBER,         // 数字（含小数）
    OPERATOR,       // 运算符
    FUNCTION,       // 一元函数：sqrt, negate, reciprocal, percent
    LPAREN,         // (
    RPAREN,         // )
    END             // 表达式结束标记
};

struct Token {
    TokenType type;
    double value = 0.0;          // 当 type == NUMBER 时有效
    std::string op;              // 当 type == OPERATOR / FUNCTION 时有效

    // 判断运算符优先级（数值越大优先级越高）
    int precedence() const {
        if (op == "+" || op == "-") return 1;
        if (op == "*" || op == "/" || op == "%") return 2;
        if (type == TokenType::FUNCTION) return 3;  // 一元函数最高
        return 0;
    }

    // 是否左结合（同一优先级从左往右算）
    bool isLeftAssociative() const {
        // 除了一元函数外都是左结合
        return type != TokenType::FUNCTION;
    }
};

// ---- 表达式解析器 ----
class ExpressionParser {
public:
    ExpressionParser() = default;

    /**
     * 计算表达式字符串的值
     * @param expr  中缀表达式，如 "3+5*(2-8)"
     * @return      计算结果
     * @throws      std::runtime_error 当表达式非法或除零时
     */
    double evaluate(const std::string &expr);

    /**
     * 计算一元运算
     * @param op     函数名: "sqrt", "negate", "reciprocal", "percent"
     * @param value  输入值
     * @return       运算结果
     * @throws       std::runtime_error 当运算非法时（如 sqrt(-1) 或 1/0）
     */
    static double applyUnary(const std::string &op, double value);

private:
    // 步骤1：字符串 → token 序列
    std::vector<Token> tokenize(const std::string &expr);

    // 步骤2：中缀 token → 后缀 token（调度场算法）
    std::vector<Token> infixToPostfix(const std::vector<Token> &tokens);

    // 步骤3：后缀 token → 数值结果
    double evalPostfix(const std::vector<Token> &postfix);
};

#endif // EXPRESSION_PARSER_H
