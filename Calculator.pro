# ============================================
# 模拟计算器 — Qt 项目文件
# 双击此文件即可在 Qt Creator 中打开
# ============================================

QT       += core gui widgets
TEMPLATE  = app
TARGET    = Calculator
CONFIG   += c++17

# 源文件
SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/calculator_engine.cpp \
    src/expression_parser.cpp

# 头文件
HEADERS += \
    src/mainwindow.h \
    src/calculator_engine.h \
    src/expression_parser.h \
    src/register_memory.h

# Windows下不显示控制台黑框
win32:CONFIG -= console
