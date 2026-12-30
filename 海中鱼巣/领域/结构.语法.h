#pragma once
#include "结构.语言.h"

namespace 海中鱼巣 {
enum class 重构_语法种类 : std::int64_t { 语序=1, 形态, 一致 };
struct 重构_角色出现数 {
    std::string 局部;
    std::int64_t 最少{},最多{};
    bool operator==(const 重构_角色出现数&) const = default;
};
struct 重构_角色先后 {
    std::string 前,后;
    bool operator==(const 重构_角色先后&) const = default;
};
struct 重构_子模式约束 {
    std::string 局部;
    基础数据::稳定码 子模式{};
    bool operator==(const 重构_子模式约束&) const = default;
};
struct 重构_语法定义 {
    std::string 编号;
    重构_语法种类 种类{};
    std::string 条件, 结果文本;
    std::variant<std::monostate,重构_角色出现数,重构_角色先后,重构_子模式约束> 约束;
    std::optional<基础数据::稳定码> 依据;
    bool operator==(const 重构_语法定义&) const = default;
};
struct 重构_规则声明 {
    重构_语法定义 定义;
    std::int64_t 来源行{};
    std::string 来源批次;
};
struct 重构_计量行 {
    std::array<std::string,4> 内容;
    std::int64_t 来源行{};
    bool 离散{};
};
class 重构_规则组 final {
    friend class 重构_名称初始化;
    std::vector<重构_计量行> 计量_;
    friend class 重构_语法类;
    friend class 重构_语法初始化;
    const 重构_语言类* 归属_{};
    重构_语言身份 语种_{};
    重构_材料身份 原文_{};
    std::string 版本_;
    std::vector<重构_规则声明> 项_;
public:
    std::span<const 重构_计量行> 计量声明() const noexcept { return 计量_; }
    std::span<const 重构_规则声明> 规则() const noexcept { return 项_; }
};
struct 重构_规则身份 { 基础数据::稳定码 编码; };
struct 重构_规则记录 {
    重构_规则身份 身份;
    重构_语言身份 语种;
    重构_材料身份 原文;
    std::string 版本;
    重构_规则声明 声明;
};
struct 重构_规则结果 : 重构_结构回执 { std::optional<重构_规则记录> 信息; };
struct 重构_规则批结果 : 重构_结构回执 {
    std::vector<重构_规则结果> 逐项;
    std::size_t 完成数{};
};
class 重构_语法类 final {
    friend class 重构_名称初始化;
    friend class 重构_表达模式类;
    friend class 重构_语法初始化;
    const 重构_语言类& 语言_;
    std::array<基础数据::稳定码,16> 键_{};
    bool 就绪_{}, 首建_{};
    重构_规则结果 处理(重构_语言身份, std::string_view, 重构_规则身份,
        const 重构_规则记录*, 基础数据::变化组* 基础保护=nullptr, bool 仅基础=false) const noexcept;
public:
    explicit 重构_语法类(const 重构_语言类& 语言) noexcept : 语言_(语言) {}
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_规则批结果 登记规则组(const 重构_规则组& 组) noexcept { return 登记规则组(组,0,组.规则().size()); }
    重构_规则批结果 登记规则组(const 重构_规则组&, std::size_t 起点, std::size_t 数量) noexcept;
    重构_规则结果 按编号读取(重构_语言身份, std::string_view) const noexcept;
    重构_规则结果 按码读取(重构_规则身份) const noexcept;
};
} // namespace 海中鱼巣
