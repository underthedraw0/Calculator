#ifndef REGISTER_MEMORY_H
#define REGISTER_MEMORY_H

#include <vector>
#include <algorithm>

/**
 * 寄存器 — 支持多个存储槽位
 *
 * 功能对应计算器上的 M+, M-, MR, MC, MS 按键：
 *   M+  : 将当前值加到指定槽位
 *   M-  : 从指定槽位减去当前值
 *   MS  : 将当前值存入指定槽位（覆盖）
 *   MR  : 读取指定槽位的值
 *   MC  : 清空全部寄存器
 */
class RegisterMemory {
public:
    static constexpr int MAX_SLOTS = 10;

    RegisterMemory() : slots_(MAX_SLOTS, 0.0), has_value_(MAX_SLOTS, false) {}

    // 存入值（覆盖写入）
    void store(int slot, double value) {
        if (slot < 0 || slot >= MAX_SLOTS) return;
        slots_[slot] = value;
        has_value_[slot] = true;
    }

    // 累加到指定槽位
    void add(int slot, double value) {
        if (slot < 0 || slot >= MAX_SLOTS) return;
        slots_[slot] += value;
        has_value_[slot] = true;
    }

    // 从指定槽位减去值
    void subtract(int slot, double value) {
        if (slot < 0 || slot >= MAX_SLOTS) return;
        slots_[slot] -= value;
        has_value_[slot] = true;
    }

    // 读取槽位的值
    double recall(int slot) const {
        if (slot < 0 || slot >= MAX_SLOTS) return 0.0;
        return slots_[slot];
    }

    // 清空指定槽位
    void clearSlot(int slot) {
        if (slot < 0 || slot >= MAX_SLOTS) return;
        slots_[slot] = 0.0;
        has_value_[slot] = false;
    }

    // 清空所有寄存器
    void clearAll() {
        std::fill(slots_.begin(), slots_.end(), 0.0);
        std::fill(has_value_.begin(), has_value_.end(), false);
    }

    // 是否有存储值
    bool hasValue(int slot) const {
        if (slot < 0 || slot >= MAX_SLOTS) return false;
        return has_value_[slot];
    }

    // 是否有任何寄存器存了值（用于显示 M 指示符）
    bool hasAnyValue() const {
        return std::any_of(has_value_.begin(), has_value_.end(),
                           [](bool v) { return v; });
    }

private:
    std::vector<double> slots_;
    std::vector<bool>   has_value_;
};

#endif // REGISTER_MEMORY_H
