#pragma once
#include "词典.义项.h"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../核心/新_基础数据集.数据.h"

namespace 海中鱼巣 {

struct 新词典查询键 final {
    基础数据::稳定码 词条语言, 规范化合同;
    std::string 原规范化词面, 查询词面, 源语种;
    friend bool operator==(const 新词典查询键&, const 新词典查询键&) = default;
};

// 外设身份仅作追溯定位；不是内部世界对外设节点的强引用。
struct 新词典外设来源标识 final {
    std::uint64_t 场景 = 0, 查询记录 = 0;
    friend bool operator==(const 新词典外设来源标识&, const 新词典外设来源标识&) = default;
};

// 仅用于旧任务读据的值副本，不提供存储或定位。
struct 新词典内部义项 final {
    基础数据::稳定码 节点, 所属材料, 正文材料;
    std::size_t 序号 = 0;
    std::uint64_t 外设消息标识 = 0;
    词典义项材料 内容;
};
struct 新词典材料信息 final {
    基础数据::稳定码 节点, 内部组织, 内部词典来源, 释义语言;
    新词典查询键 查询键;
    std::string 可信批次标识, 原包标识;
    新词典外设来源标识 外设来源;
    std::vector<新词典内部义项> 义项组;
};

enum class 新词典材料操作状态 : std::uint8_t {
    已完成 = 1, 已复用, 未找到, 条件不具备,
    输入拒绝, 未装配, 未支持, 资源失败, 引用仍存在
};



enum class 新词典学习缺口种类 : std::uint8_t {
    参数未定位 = 1, 参数特征未形成, 参数当前值未取得,
    来源不可用, 方法条件未具备
};

struct 新词典学习缺口 final {
    新词典学习缺口种类 种类{};
    std::uint32_t 参数序号 = 0;
    std::optional<基础数据::稳定码> 信息节点, 特征类型;
    std::optional<std::uint64_t> 条件项序号;
    friend bool operator==(const 新词典学习缺口&, const 新词典学习缺口&) = default;
};

} // namespace 海中鱼巣
