#include <QApplication>
#include "mainwindow.h"

/**
 * 模拟计算器 — 程序入口
 *
 * 基于 Qt Widgets 的桌面计算器应用
 * 3人小组课程设计项目
 * 浙江工业大学 2026年暑期
 */
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // 应用元信息
    QApplication::setApplicationName("模拟计算器");
    QApplication::setApplicationVersion("1.0");
    QApplication::setOrganizationName("CalculatorTeam");

    // 设置全局默认字体（fallback）
    QFont defaultFont("Segoe UI", 10);
    defaultFont.setStyleHint(QFont::SansSerif);
    app.setFont(defaultFont);

    MainWindow window;
    window.show();

    return app.exec();
}
