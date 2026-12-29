#include "结构.存在概念引用.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;

void 重构_存在概念引用类::取同根引用(读取请求& 求, const 稳定码& 点) const {
    求.项.push_back(读取项{宿主字段项{点, 键_[0]}});
}

bool 重构_存在概念引用类::核同根引用(const 读取结果& 读, std::size_t 起, const 稳定码& 点, 答& 回) const {
    return 核引用(读.逐项.at(起), 点, 键_[0], 根_, 回);
}

void 重构_存在概念引用类::取证(读取请求& 求, const 稳定码& 点) const {
    求.项.push_back(标记项("HY-Ego/2220/存在根/v1"));
    求.项.push_back(标记项("HY-Ego/2220/存在根类型/v1"));
    求.项.push_back(标记项("HY-Ego/4240/存在概念引用/v1"));
    求.项.push_back(读取项{宿主字段项{根_, 类型键_}});
    求.项.push_back(读取项{邻接项{根_, 方向::入向, 边类::父子}});
    if (点 != 稳定码{}) 取同根引用(求, 点);
}

bool 重构_存在概念引用类::核验(const 读取结果& 读, std::size_t 起, const 稳定码& 点, 答& 回) const {
    const auto& 项 = 读.逐项;
    if (!正确标记(项.at(起), "HY-Ego/2220/存在根/v1", 根_, 回)
        || !正确标记(项.at(起+1), "HY-Ego/2220/存在根类型/v1", 根类_, 回)
        || !正确标记(项.at(起+2), "HY-Ego/4240/存在概念引用/v1", 键_[0], 回)
        || !核引用(项.at(起+3), 根_, 类型键_, 根类_, 回)) return false;
    if (!项.at(起+4).empty()) { 回.状态 = 判::损坏; return false; }
    return 点 == 稳定码{} || 核同根引用(读, 起+5, 点, 回);
}

bool 重构_存在概念引用类::签发(变化组& 组, 本片位置 本, 答& 回) const {
    if (!就绪_ || 本.序位 >= 组.项.size() || !std::holds_alternative<新节点>(组.项[本.序位].操作)) {
        回.状态 = 判::前提变化;
        return false;
    }
    读取请求 求;
    取证(求, {});
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回) || !核验(读, 0, {}, 回)) return false;
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{根_}}});
    return true;
}
} // namespace 海中鱼巣
