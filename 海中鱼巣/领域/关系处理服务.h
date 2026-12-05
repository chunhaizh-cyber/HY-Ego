
#pragma once

#include "关系处理.数据.h"

namespace 海中鱼巣 {
class 关系概念类;
class 新_存在类;
class 新_特征类;

class 关系处理服务 final {
public:
    关系处理服务(const 关系概念类& 登记, const 新_存在类& 存在, const 新_特征类& 特征) noexcept
        : 登记_(登记), 存在_(存在), 特征_(特征) {}


    统一关系使用结果 形成关系使用(稳定编码, std::vector<统一关系绑定>) const noexcept;
    // 含义绑定只校验已知材料和正式读据，保留未定外参。实际求值仍须通过使用入口的前提。
    统一关系使用结果 核验含义已知外参(稳定编码, std::vector<统一关系绑定>) const noexcept;

    统一关系处理结果 补全关系参数(const 统一关系使用&, std::int64_t 角色位) const noexcept;
    统一关系处理结果 读取关系候选(const 统一关系使用&) const noexcept;
    统一关系处理结果 判断关系(const 统一关系使用&) const noexcept;

private:
    统一关系使用结果 核验外参(稳定编码, std::vector<统一关系绑定>, bool 要求使用前提) const noexcept;
    统一关系处理结果 执行(const 统一关系使用&,
        bool 判断, std::optional<std::int64_t> 待补位) const noexcept;

    const 关系概念类& 登记_;
    const 新_存在类& 存在_;
    const 新_特征类& 特征_;
};
} // namespace 海中鱼巣
