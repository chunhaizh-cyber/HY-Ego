#pragma once
#include "../核心/新_基础数据集.数据.h"
#include "任务.状态.h"
#include <map>
#include <set>
#include <vector>
#include <optional>

namespace 海中鱼巣 {
enum class 结算贡献计值类型 : std::int64_t {
    服务叶子 = 1, 治理叶子 = 2, 非服务链叶子 = 3, 直接子汇总 = 4
};
struct 结算完成贡献 final {
    结算贡献计值类型 类型 = 结算贡献计值类型::治理叶子;
    std::int64_t 贡献值 = 0;
    std::vector<基础数据::稳定码> 直接子接收节点组;
    friend bool operator==(const 结算完成贡献&, const 结算完成贡献&) = default;
};
struct 结算直接子结算接收信息 final {
    基础数据::稳定码 节点, 父任务节点, 子任务节点, 来源完成结算节点;
    std::int64_t 贡献值 = 0;
    friend bool operator==(const 结算直接子结算接收信息&, const 结算直接子结算接收信息&) = default;
};
struct 结算贡献反馈定位 final {
    基础数据::稳定码 任务节点, 执行实例节点, 影响评估节点;
    friend bool operator==(const 结算贡献反馈定位&,
        const 结算贡献反馈定位&) = default;
};
enum class 结算贡献推进状态 : std::uint8_t {
    已完成 = 1, 精确重复, 等待直接子结算, 等待直接父任务,
    等待目标分类, 历史结算缺贡献, 无直接父任务,
    父完成结算已封口, 预期已变化, 工程故障, 等待结算配置,
    // R108：本轮放弃结算（任务状态14），无K、无交接。
    已放弃结算
};
struct 结算需求投影 final {
    基础数据::稳定码 节点;
    std::optional<基础数据::稳定码> 父需求节点;
};
struct 结算任务投影 final {
    基础数据::稳定码 节点, 需求节点;
    新任务状态 当前状态;
    std::optional<基础数据::稳定码> 最近执行实例节点, 完成结算节点;
};
struct 本轮结算投影 final {
    基础数据::稳定码 节点, 任务节点, 需求节点, 执行实例节点;
    std::optional<结算完成贡献> 服务贡献;
};

// 调用期的贡献计值投影；不是可写任务仓，也不代表最终消费资格已经核验。
struct 新结算事实图 final {
    bool 需求任务对应已完整 = false;
    std::map<基础数据::稳定码, std::pair<结算需求投影, std::optional<结算任务投影>>> 需求任务对应;
    std::map<基础数据::稳定码, 本轮结算投影> 完成结算组;
    std::map<基础数据::稳定码, std::vector<结算直接子结算接收信息>> 父直接接收组;
    std::map<基础数据::稳定码, 结算贡献计值类型> 叶子类别组;
    // R108：本轮执行服务需求Ds；直接子集 = 父需求为Ds的需求。对应表中同项成员可映射到同一服务任务。
    基础数据::稳定码 本轮服务需求;
    // R108：已被本任务既有K（K链）计入的R；新K不重复计入。
    std::set<基础数据::稳定码> 已计入接收;
};

struct 新结算贡献决策 final {
    结算贡献推进状态 状态 = 结算贡献推进状态::工程故障;
    std::optional<结算完成贡献> 贡献;
    结算贡献反馈定位 来源;
    std::vector<基础数据::稳定码> 待归集直接子需求节点组;
};

// 向上送出：不完整/矛盾的事实图抛工程异常，由调用方既有诊断边界终止。
// X/A、状态闭包与提交前复核仍归各owner；本入口只决定直接子贡献如何计值。
新结算贡献决策 计算结算贡献(const 新结算事实图&, 结算贡献反馈定位);
} // namespace 海中鱼巣
