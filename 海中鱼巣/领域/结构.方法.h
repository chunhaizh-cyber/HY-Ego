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
struct 重构_方法组织 {
    基础数据::稳定码 组织根, 缺失列表;
    bool operator==(const 重构_方法组织&) const = default;
};
struct 重构_方法组织结果 : 重构_结构回执 { std::optional<重构_方法组织> 信息; };
enum class 重构_方法成员类 { 已登记, 待完善头, 缺失头 };
struct 重构_方法成员结果 : 重构_结构回执 {
    std::optional<std::vector<基础数据::稳定码>> 成员;
};
class 重构_方法类 final {
    新_基础数据集& 库_;
    std::array<基础数据::稳定码,10> 键_{};
    bool 就绪_{};
    bool 核组织(基础数据::读取请求&, 基础数据::读取结果&, 重构_结构回执&) const;
public:
    explicit 重构_方法类(新_基础数据集& 库) noexcept : 库_(库) {}
    重构_方法类(const 重构_方法类&) = delete;
    重构_方法类& operator=(const 重构_方法类&) = delete;
    重构_方法组织结果 初始化(重构_引导方式) noexcept;
    重构_方法组织结果 读取组织() const noexcept;
    重构_方法成员结果 读取成员(重构_方法成员类) const noexcept;
    // 参数按原序号核验，不对位置排序或按概念去重。
    static 重构_规格布局结果 核规格布局(const 重构_方法规格布局&) noexcept;
};
} // namespace 海中鱼巣
