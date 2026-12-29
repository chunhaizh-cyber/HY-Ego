#pragma once

#include "学习.未决记录.h"
#include "新_需求类.h"
#include "词典.数据.h"

namespace 海中鱼巣 {
class 新_词类;
class 新_方法类;
class 概念_名称关系类;
// 正式任务名册分域用。仅核不可变的需求节点类型，不进入学习记录、执行资格或队列锁。
bool 是学习需求节点类型(稳定编码 D);

struct 新学习读据服务 final {
    const 新_存在类& 存在;
    const 新_词类& 词;
    const 概念_名称关系类& 名称;
    const 新_特征类& 特征;
    const 概念_特征类& 类型;
    const 概念_二次特征类& 比较;
    const 特征任务成员读取接口& 任务;
    const 新_方法类* 方法 = nullptr;
};

// 仅由自我核收真实筹办工作后交付。缺少 F 时不虚构信息节点。
struct 新学习子项来源 final {
    稳定编码 父需求, 父任务;
    std::uint64_t 工作号 = 0;
    新词典学习缺口种类 种类{};
    std::optional<稳定编码> 空特征;
    friend bool operator==(const 新学习子项来源&, const 新学习子项来源&) = default;
};

class 新学习材料核收;
struct 新学习出生请求 final {
    新学习记录标识 记录;
    std::uint64_t 来源序号 = 0, 修订 = 0, 步骤 = 0, 交接号 = 0;
    新需求目标定义 目标;
    std::optional<新学习子项来源> 子项;
    std::shared_ptr<const 新学习材料核收> 材料核收;
};

struct 新正式学习需求 final {
    稳定编码 自我, 需求, 词条;
    新学习记录标识 记录;
    新需求目标定义 目标;
    std::optional<新学习子项来源> 子项;
    bool 活动 = false;
    std::int64_t 权重 = 0;
    std::optional<新学习方向定位> 方向;
    稳定编码 缺失头{};
    稳定编码 结构概念{};
    稳定编码 所教操作{};
    稳定编码 词出现{}, 句段{};
    稳定编码 语言出现() const noexcept { return 句段.值 ? 句段 : 词出现; }
    稳定编码 目标信息() const noexcept { return 语言出现().值 ? 语言出现() : 所教操作.值 ? 所教操作 : 结构概念.值 ? 结构概念 : 缺失头.值 ? 缺失头 : 词条; }
    static constexpr auto 执行域 = 新需求执行域::自我执行;
};

struct 新正式学习结果 final {
    新学习治理状态 状态;
    std::optional<新正式学习需求> 信息;
    std::vector<基础联合节点快照> 保护;
};
} // namespace 海中鱼巣
