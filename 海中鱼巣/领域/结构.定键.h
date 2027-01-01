#pragma once
#include "结构.定键取证.h"

// ARCH-L4 需求、任务、方法共同登记，具名参与者独占写入。
namespace 海中鱼巣 {
// 直属子项按原序表达。数值只保存所属位置、参数位置或方向，不装稳定码。
enum class 重构_登记种 { 方法, 方法虚拟存在, 存在规格, 特征规格, 其它规格, 必需特征, 条件, 条件项, 结果, 结果项, 被认知需求, 任务, 任务虚拟存在, 词条规格 };
enum class 重构_登记栏 { 函数绑定, 出处, 作用域, 动作, 参数映射, 共同约束, 登记结果, 信息类型, 范围概念, 特征类型, 条件定义, 对象, 判定定义, 值域, 时间约束, 联合约束, 主体, 目标, 比较关系, 建立需求, 表达需求 };
struct 重构_登记节点 {
    重构_登记种 类别{};
    基础数据::稳定码 身份{};
    std::map<重构_登记栏, 基础数据::稳定码> 引用;
    std::optional<std::int64_t> 数值;
    std::vector<重构_登记节点> 子项;
    bool operator==(const 重构_登记节点&) const = default;
    bool 核栏(std::initializer_list<重构_登记栏> 必, std::initializer_list<重构_登记栏> 可={}) const noexcept;
};
struct 重构_登记结果 : 重构_结构回执 {
    std::optional<重构_登记节点> 信息;
    std::optional<基础数据::稳定码> 启用或状态特征;
};

// 所有者只读核验，成功返回就绪。不得独立发布。被认知D须同组挂概念，M/T须交Vm启用或Vt状态F。
// 由正式所有者核原定义和所属关系。首建按先序提供各节点局部槽。
// 附属组仅追加本所有者事实，局部位置按起位计算。复用和独读仅交原记录前提。
struct 重构_登记所有者 {
    virtual ~重构_登记所有者() = default;
    virtual 重构_结构结论 核交(新_基础数据集&, const 重构_登记节点&,
        std::span<const 基础数据::本片位置>, std::size_t 起位, 基础数据::变化组& 附属组,
        std::optional<基础数据::端点>& 启用或状态特征) const = 0;
};
class 重构_方法类;
class 重构_需求类;
class 重构_任务类;
// 身份投影不承诺规格、治理状态或业务资格。只读定位不替代完整 owner 核交。
struct 重构_登记定位 {
    重构_登记种 类别{};
    基础数据::稳定码 实体{},定位引用{};
    std::optional<基础数据::稳定码> 虚拟存在;
    bool 表达来源{};
    bool operator==(const 重构_登记定位&) const = default;
};
struct 重构_登记定位结果 : 重构_结构回执 { std::optional<重构_登记定位> 信息; };
class 重构_登记定键 final {
    friend class 重构_任务承接;
    friend class 重构_方法类;
    friend class 重构_方法登记;
    friend class 重构_需求类;
    friend class 重构_任务类;
    using 码 = 基础数据::稳定码;
    using 核法 = 重构_结构结论 (*)(const 重构_登记节点&);
    新_基础数据集* 库_{};
    重构_登记种 根类_{};
    重构_登记栏 定位_{};
    核法 核_{};
    std::map<重构_登记种, 码> 类_;
    std::map<重构_登记栏, 码> 栏_;
    码 类型_{}, 数值_{}, 组织_{}, 成员_{};
    重构_结构回执 初始化(新_基础数据集&, 重构_引导方式, 重构_登记种,
        重构_登记栏, 核法, 码 = {}, 码 = {}) noexcept;
    重构_登记定位结果 定位(码,码,const char* 绑定键=nullptr,基础数据::变化组* 共同=nullptr) const noexcept;
    重构_登记结果 办(码, const 重构_登记节点*, const 重构_登记所有者*,基础数据::变化组* 联读=nullptr) const noexcept;
};
} // namespace 海中鱼巣
