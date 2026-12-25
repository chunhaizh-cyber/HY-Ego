#pragma once
#include "新_场景类.h"
#include <functional>
#include <span>

namespace 海中鱼巣 {
struct 新世界事实服务引用;
struct 动作概念定义;

// 只在本次加工中借用。每段成员均由场景所有者独读，不能从原文、数目或调用者提供的列表生成。
class 抽象材料加工 final {
public:
    static void 声明计数(新世界事实服务引用&,
        const std::function<void(const char*,const char*,const 动作概念定义&)>&);

    static 抽象整体状态 合并保护(std::vector<基础联合节点快照>&,std::vector<基础联合节点快照>);
    // 核对正反两端的实际成员。内部还可以有不属于该组的描述对象。
    static bool 核对成员(稳定编码 整体, std::span<const 稳定编码> 成员,
        std::span<const 基础联合节点快照> 保护, 稳定编码 归属字段);

private:
    friend class 新_本能函数集;
    friend class 新_世界树类;
    friend class 关系处理服务;
    struct 来源段 final {
        稳定编码 工作场景, 整体, 原消息, 原前提, 首次调用, 类别, 数量类型, 单位, 原工作, 描述材料, 范围材料;
        friend bool operator==(const 来源段&,const 来源段&)=default;
        std::vector<稳定编码> 成员;
    };
    // 未形成来源段与已证空组分开。组内成员顺序只用于保留来源，不解释为大小。
    std::vector<来源段> 来源_;
    std::vector<基础联合节点快照> 保护_;
    抽象材料加工() = default;
    抽象整体状态 合入(来源段, std::vector<基础联合节点快照>);
    抽象整体状态 按对象计数(std::optional<std::int64_t>&, bool& 跨范围重叠) const;
};
}
