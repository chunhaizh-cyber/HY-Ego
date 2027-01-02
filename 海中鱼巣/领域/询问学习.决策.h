#pragma once
#include "字段询问.数据.h"

namespace 海中鱼巣 {

// 仅在本次读取内由正式定义投影。角色按关系中的位置排列，不能排序。
struct 新学习问题 final {
    基础数据::稳定码 需求, 任务, 原结构, 所求, 语种, 窗口, 会话, 说话者, 受询者;
    std::vector<基础数据::稳定码> 已知角色;
    std::vector<基础数据::稳定码> 依据;

    bool 同一事项(const 新学习问题&) const noexcept;
    bool 同一问题(const 新学习问题&) const noexcept;
};

enum class 新学习询问状态 : std::uint8_t {
    材料不适用, 可发问, 等待原问, 待核答据, 来源冲突
};

struct 新询问学习决策 final {
    新学习询问状态 状态 = 新学习询问状态::材料不适用;
    std::optional<基础数据::稳定码> 表达需求;
    bool 可发问() const noexcept { return 状态 == 新学习询问状态::可发问 && !表达需求; }
    bool 核同原问(基础数据::稳定码 e) const noexcept {
        return (状态 == 新学习询问状态::等待原问 || 状态 == 新学习询问状态::待核答据)
            && e != 基础数据::稳定码{} && 表达需求 == e;
    }
};

// 输入已由语言所有者验证。无该对象的正式角色合同就不能发问。
std::optional<新学习问题> 取得学习问题(const 正式表达需求&);

} // namespace 海中鱼巣
