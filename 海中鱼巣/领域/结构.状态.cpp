#include "结构.颜色参与.h"
#include "结构.场景.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
using namespace 特征结构内部;
namespace {
constexpr std::array<const char*, 7> 标记{类型标记, "HY-Ego/4212/状态节点类型/v1",
    "HY-Ego/4212/实例特征字段/v1", "HY-Ego/4212/固定值字段/v1",
    "HY-Ego/4212/实例绝对UTC纳秒/v1", "HY-Ego/4212/首次形成UTC纳秒/v1", "HY-Ego/4212/引用计数字段/v1"};
}

答 重构_状态类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (&库_ != &场景_.库_) { 回.状态 = 判::输入非法; return; }
        if (!场景_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!初始化键(库_, 方式, 标记, 键_, 回)) return;
        if (场景_.键_[0] != 键_[0]) { 失败(回, 判::前提变化); return; }
        就绪_ = true;
    });
}

重构_固定结果 重构_状态类::读取固定投影(重构_状态身份 身份) const noexcept {
    return 受理<重构_固定结果>([&](重构_固定结果& 回) {
        重构_固定投影 实{};
        if (!读取固定组({&身份, 1}, {&实, 1}, 回)) return;
        回.信息 = 实;
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_状态类::读取固定组(std::span<const 重构_状态身份> 身份组,
    std::span<重构_固定投影> 输出, 答& 回, 变化组* 保护) const {
    if (!就绪_ || !场景_.就绪_) { 回.状态 = 判::未初始化; return false; }
    if (身份组.empty() || 输出.size() != 身份组.size()) { 回.状态 = 判::输入非法; return false; }
    回.步骤 = 步::定位;
    读取请求 求;
    const auto& 列表键 = 场景_.状态列表键();
    for (const auto& 身份 : 身份组) {
        const auto& 点 = 身份.编码;
        if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return false; }
        求.项.push_back(读取项{按码项{种类::节点, 点}});
        求.项.push_back(读取项{宿主字段项{点, 键_[0]}});
        for (std::size_t i = 2; i < 键_.size(); ++i) 求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
        求.项.push_back(读取项{目标引用项{点, 列表键}});
    }
    读取结果 全;
    if (!(保护 ? 取保护(库_, 求, 全, *保护, 回) : 取(库_, 求, 全, 回))) return false;
    回.步骤 = 步::核验;
    读取结果 读;
    读.逐项.resize(键_.size()+1);
    std::size_t 位 = 0, 序 = 0;
    for (const auto& 身份 : 身份组) {
        const auto& 点 = 身份.编码;
        for (auto& 项 : 读.逐项) 项 = std::move(全.逐项.at(位++));
        if (!核类型(读, 点, 键_[0], 键_[1], 回)) return false;
        auto* 字 = 单字段(读.逐项[2], 点, 键_[2], 回);
        if (!字) return false;
        auto* 特征 = std::get_if<稳定码>(&字->内容);
        if (!特征 || *特征 == 稳定码{} || *特征 == 点) { 回.状态 = 判::损坏; return false; }
        重构_固定投影 实{};
        实.状态 = 身份;
        实.特征 = {*特征};
        if (!提取准确值(读.逐项[3], 点, 键_[3], 实.固定值, 回)) return false;
        auto 取数 = [&](std::size_t i, std::int64_t& 数) {
            auto* 字段 = 单字段(读.逐项[i], 点, 键_[i], 回);
            if (!字段) return false;
            auto* 直 = std::get_if<直接值>(&字段->内容);
            auto* 值 = 直 ? std::get_if<std::int64_t>(直) : nullptr;
            if (!值 || *值 < 0) { 回.状态 = 判::损坏; return false; }
            数 = *值;
            return true;
        };
        if (!取数(4, 实.实例绝对UTC纳秒) || !取数(5, 实.首次形成UTC纳秒) || !取数(6, 实.引用计数)) return false;
        const auto& 组 = 读.逐项.back();
        if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return false; }
        auto* 挂 = 组[0].全项 ? std::get_if<字段关系>(&*组[0].全项) : nullptr;
        if (!挂 || 挂->宿主 == 稳定码{} || 挂->宿主 == 点 || 挂->键 != 列表键 || 挂->内容 != 字段内容{点}
            || 挂->编码 != 组[0].编码 || 挂->编码 == 稳定码{} || 实.引用计数 < 1) {
            回.状态 = 判::损坏;
            return false;
        }
        实.发生场景 = 挂->宿主;
        实.挂接 = 挂->编码;
        输出[序++] = 实;
    }
    return true;
}

void 重构_状态类::参加首次(稳定码 根, 端点 特征, 稳定码 值, std::int64_t 时, 变化组& 组) const {
    本片位置 本{组.项.size()};
    组.项.push_back(变化项{新节点{端点{特征}, 9410}});
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
    组.项.push_back(变化项{新字段{本, 键_[2], 端点{特征}}});
    组.项.push_back(变化项{新字段{本, 键_[3], 端点{值}}});
    for (auto i : {4,5,6}) 组.项.push_back(变化项{新字段{本, 键_[i], 直接值{i == 6 ? 1 : 时}}});
    场景_.参加状态(根, 本, 组);
}

bool 重构_状态类::参加颜色(重构_颜色参与& 事) const {
    if (!就绪_ || &库_ != &事.库) return 事.拒(判::未初始化);
    auto& 旧 = 事.旧;
    if (事.状态码.size() != 旧.历史.size()) return 事.拒();
    if (!事.新建) {
        std::vector<重构_状态身份> 身份;
        for (auto 码 : 事.状态码) 身份.push_back({码});
        旧.状态组.resize(身份.size());
        if (!读取固定组(身份, 旧.状态组, 事.回)) return false;
        std::sort(旧.状态组.begin(), 旧.状态组.end(), [](const auto& 甲, const auto& 乙) {
            return 甲.实例绝对UTC纳秒 < 乙.实例绝对UTC纳秒;
        });
        for (auto& 实 : 旧.状态组) {
            if (实.特征.编码 != 旧.特征.编码 || 实.发生场景 != 事.场 || 实.首次形成UTC纳秒 != 实.实例绝对UTC纳秒
                || 实.引用计数 != static_cast<std::int64_t>(身份.size()) || !实.固定值) return 事.拒();
            auto* 值 = std::get_if<稳定码>(&*实.固定值);
            if (!值 || std::find(旧.聚合.begin(), 旧.聚合.end(), 重构_颜色材料身份{*值}) == 旧.聚合.end()) return 事.拒();
        }
        auto& 前 = 旧.状态组.back();
        if (前.固定值 != 重构_准确值载体{旧.当前.编码}) return 事.拒();
        if (事.改变) {
            if (事.时间 <= 前.实例绝对UTC纳秒) return 事.拒(判::前提变化);
            读取结果 读;
            if (!事.取字段(前.状态.编码, {键_[6]}, 读) || !事.等(读, 0, 前.状态.编码, 键_[6], 1)) return false;
            事.改(读.逐项[0][0].编码, 直接值{std::int64_t{2}});
        }
    }
    if (!事.改变) return true;
    auto 本 = 事.建(事.特征, 9410);
    事.后态 = 本;
    事.加(本, 键_[0], 键_[1]);
    事.加(本, 键_[2], 事.特征);
    事.加(本, 键_[3], 事.输入->编码);
    for (auto i : {4,5}) 事.记(本, 键_[i], 事.时间);
    事.记(本, 键_[6], 事.新建 ? 1 : 2);
    场景_.参加状态(事.场, 本, 事.组);
    return true;
}
} // namespace 海中鱼巣
