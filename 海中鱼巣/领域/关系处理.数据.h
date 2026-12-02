
#pragma once

#include "关系概念.数据.h"

#include <memory>

namespace 海中鱼巣 {
struct 统一关系绑定 final {
    std::int64_t 逻辑位置;
    稳定编码 存在;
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
    std::vector<稳定编码> 候选;
    std::vector<std::vector<统一关系绑定>> 见证;
    std::vector<基础联合节点快照> 正式读据;
    std::optional<统一关系使用> 已核使用;
    std::shared_ptr<const 基础持久视图> 正式视图;
};
} // namespace 海中鱼巣
