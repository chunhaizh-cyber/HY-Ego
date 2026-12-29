#pragma once
#include "结构.定键.h"

namespace 海中鱼巣 {
enum class 重构_规格位置类 { 存在 = 1, 特征, 其它 };
struct 重构_参数规格布局 {
    std::size_t 序号{};
    基础数据::稳定码 规格{}, 信息类型{}, 范围概念{};
    重构_规格位置类 类别{};
    std::optional<std::vector<基础数据::稳定码>> 必需特征类型组;
    std::optional<std::size_t> 所属存在位置;
};
struct 重构_方法规格布局 {
    基础数据::稳定码 方法{}, 虚拟存在{}, 反指方法{};
    std::optional<std::vector<重构_参数规格布局>> 参数;
};
struct 重构_规格布局结果 : 重构_结构回执 { std::optional<std::size_t> 失败位置; };
class 重构_方法类 final {
public:
    // 参数按原序号核验，不对位置排序或按概念去重。
    static 重构_规格布局结果 核规格布局(const 重构_方法规格布局&) noexcept;
};
} // namespace 海中鱼巣
