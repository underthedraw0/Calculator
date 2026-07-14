@echo off
:: 模拟计算器 — 一键运行脚本
:: 双击此文件即可直接运行计算器，无需打开 Qt Creator
start "" "%~dp0build_qmake\release\Calculator.exe"
