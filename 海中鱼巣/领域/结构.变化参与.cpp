#include "结构.变化参与.h"

namespace 海中鱼巣 {
bool 重构_变化参与::拒(结 状态) { 回.状态 = 状态; return false; }
bool 重构_变化参与::读(const 基础数据::读取请求& 求, 基础数据::读取结果& 结果) {
    return 定键内部::取保护(库, 求, 结果, 组, 回);
}
bool 重构_变化参与::取字段(码 本, std::initializer_list<码> 列, 基础数据::读取结果& 结果) {
    基础数据::读取请求 求;
    for (auto 项 : 列) 求.项.push_back(基础数据::读取项{基础数据::宿主字段项{本, 项}});
    return 读(求, 结果);
}
const 基础数据::字段关系* 重构_变化参与::字(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名) {
    return 定键内部::单字段(读回.逐项.at(i), 本, 名, 回);
}
bool 重构_变化参与::引(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, 码& 目标, 码* 字号) {
    auto* 项 = 字(读回, i, 本, 名);
    if (!项) return false;
    auto* 点 = std::get_if<码>(&项->内容);
    if (!点 || *点 == 码{}) return 拒();
    目标 = *点;
    if (字号) *字号 = 项->编码;
    return true;
}
bool 重构_变化参与::核(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, 码 目标) {
    return 定键内部::核引用(读回.逐项.at(i), 本, 名, 目标, 回);
}
bool 重构_变化参与::数(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, std::int64_t& 目标) {
    auto* 值 = 条文内部::取值(读回.逐项.at(i), 本, 名, 回);
    if (!值) return false;
    auto* 项 = std::get_if<std::int64_t>(值);
    if (!项) return 拒();
    目标 = *项;
    return true;
}
bool 重构_变化参与::等(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, std::int64_t 值) {
    std::int64_t 实{};
    return 数(读回, i, 本, 名, 实) && (实 == 值 || 拒());
}
bool 重构_变化参与::父(码 本, 码 上, std::int64_t 角色) {
    using namespace 基础数据;
    读取请求 求;
    求.项.push_back(读取项{邻接项{本, 方向::入向, 边类::父子, 角色==9501 ? std::optional<std::int64_t>{角色} : std::nullopt}});
    读取结果 见;
    if (!读(求, 见)) return false;
    auto* 边 = 条文内部::取边(见.逐项[0], 回);
    return 边 && ((边->源 == 上 && 边->目标 == 本 && 边->角色 == 角色) || 拒());
}
重构_变化参与::位 重构_变化参与::建(端 父点, std::int64_t 角色) {
    位 本{组.项.size()};
    组.项.push_back(基础数据::变化项{基础数据::新节点{父点, 角色}});
    return 本;
}
void 重构_变化参与::加(端 本, 码 名, 端 值) {
    组.项.push_back(基础数据::变化项{基础数据::新字段{本, 名, 值}});
}
void 重构_变化参与::记(端 本, 码 名, std::int64_t 值) {
    组.项.push_back(基础数据::变化项{基础数据::新字段{本, 名, 基础数据::直接值{值}}});
}
void 重构_变化参与::改(码 字号, 基础数据::写入内容 值) {
    组.项.push_back(基础数据::变化项{基础数据::改字段{字号, 值}});
}
} // namespace 海中鱼巣
