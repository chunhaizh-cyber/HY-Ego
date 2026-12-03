
#pragma once

#include "关系概念.数据.h"

#include <memory>

namespace 海中鱼巣 {
struct 统一关系特征实例 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系特征实例&, const 统一关系特征实例&) = default;
    friend bool operator<(const 统一关系特征实例& a, const 统一关系特征实例& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系正式特征类型 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系正式特征类型&, const 统一关系正式特征类型&) = default;
    friend bool operator<(const 统一关系正式特征类型& a, const 统一关系正式特征类型& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系带单位I64 final {
    std::int64_t 数值;
    稳定编码 单位;
    friend bool operator==(const 统一关系带单位I64&, const 统一关系带单位I64&) = default;
    friend bool operator<(const 统一关系带单位I64& a, const 统一关系带单位I64& b) noexcept {
        if (a.单位 != b.单位) return a.单位 < b.单位;
        return a.数值 < b.数值;
    }
};
using 统一关系参数值 = std::variant<稳定编码, 统一关系特征实例, 统一关系正式特征类型, 统一关系带单位I64>;

struct 统一关系绑定 final {
    std::int64_t 逻辑位置;
    统一关系参数值 值;
    friend bool operator==(const 统一关系绑定&, const 统一关系绑定&) = default;
};

struct 统一关系使用 final {
    稳定编码 定义;
    std::vector<统一关系绑定> 外参;
};

class 基础持久视图;
class 基础持久运行包;

struct 统一关系只读上下文 final {
    const 基础持久视图& 视图;
    const 基础持久运行包& 会话;
};


struct 统一关系使用结果 final {
    统一关系状态 状态 = 统一关系状态::未绑定;
    std::optional<统一关系使用> 使用;
};

struct 统一关系处理结果 final {
    统一关系状态 状态 = 统一关系状态::依赖未就绪;
    std::vector<统一关系参数值> 候选;
    std::vector<std::vector<统一关系绑定>> 见证;
    std::vector<基础联合节点快照> 正式读据;
    std::optional<统一关系使用> 已核使用;
    std::shared_ptr<const 基础持久视图> 正式视图;
};
} // namespace 海中鱼巣
