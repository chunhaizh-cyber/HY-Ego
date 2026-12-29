#include "结构.段落.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;

auto 重构_段落类::划分(const 重构_条文& 文) -> std::vector<区间> {
    // 只处理材料层已核实的UTF-8 全文，CR 和 LF 各占一个标量但不计入段内。
    std::vector<区间> 段;
    if (文.用途 != 重构_条款::加法原文 && 文.用途 != 重构_条款::接入原文) return 段;
    std::int64_t 起 = 0, 位 = 0;
    for (unsigned char 字 : 文.原文) {
        if ((字 & 0xc0) == 0x80) continue;
        if (字 == '\n' || 字 == '\r') {
            if (位 > 起) 段.emplace_back(起, 位);
            起 = 位 + 1;
        }
        ++位;
    }
    if (位 > 起) 段.emplace_back(起, 位);
    return 段;
}

void 重构_段落类::参加(变化组& 组, const 键组& 键, 本片位置 父, std::span<const 区间> 范围) {
    std::int64_t 序 = 0;
    for (auto [起, 止] : 范围) {
        本片位置 段{组.项.size()};
        组.项.push_back(变化项{新节点{端点{父}, ++序}});
        组.项.push_back(变化项{新字段{段, 键[0], 端点{键[3]}}});
        组.项.push_back(变化项{新字段{段, 键[6], 直接值{起}}});
        组.项.push_back(变化项{新字段{段, 键[7], 直接值{止}}});
    }
}

bool 重构_段落类::核段(const 读取结果& 读, const 键组& 键, const 外部关系& 边,
    std::size_t 位, 区间 范围, 答& 回) {
    const auto& 行 = 读.逐项;
    auto 入 = 条文内部::取边(行.at(位), 回);
    if (!入 || !核引用(行.at(位+1), 边.目标, 键[0], 键[3], 回)) return false;
    if (*入 != 边) { 回.状态 = 判::损坏; return false; }
    for (std::size_t i = 0; i < 2; ++i) {
        auto 值 = 条文内部::取值(行.at(位+2+i), 边.目标, 键[6+i], 回);
        if (!值) return false;
        auto 数 = std::get_if<std::int64_t>(值);
        if (!数 || *数 != (i ? 范围.second : 范围.first)) { 回.状态 = 判::损坏; return false; }
    }
    return true;
}
} // namespace 海中鱼巣
