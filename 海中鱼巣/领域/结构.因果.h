#pragma once
#include "结构.场景.h"

namespace 海中鱼巣 {
struct 重构_发生材料 {
    基础数据::稳定码 动态;
    重构_概念身份 实例概念;
    重构_场景身份 场景;
    重构_固定投影 必有条件, 结果;
};
struct 重构_发生结果 : 重构_结构回执 { std::optional<重构_发生材料> 信息; };
struct 重构_因果身份 { 基础数据::稳定码 编码; };
struct 重构_形成输入 { 基础数据::稳定码 动态; 重构_状态身份 前态; };
// 单角色，未知动作，使用未定。条件与结果各一项且共用 FT。
struct 重构_单角色因果 {
    重构_因果身份 身份;
    重构_概念身份 角色, 特征类型, 条件, 结果;
    std::array<基础数据::稳定码,2> 形成来源;
    std::int64_t 符合, 不符合, 自我尝试, 自我尝试符合;
};
struct 重构_经验结果 : 重构_结构回执 { std::optional<重构_单角色因果> 信息; };
struct 重构_因果根身份 { 基础数据::稳定码 编码; };
struct 重构_因果根结果 : 重构_结构回执 { std::optional<重构_因果根身份> 根; };

// 按库由宿主持有，生命周期覆盖因果服务。
class 重构_因果根引用 final {
    friend class 重构_因果类;
    std::optional<重构_因果根身份> 绑定_;
public:
    重构_因果根引用() = default;
    重构_因果根引用(const 重构_因果根引用&) = delete;
    重构_因果根引用& operator=(const 重构_因果根引用&) = delete;
};
// 原结算所有者签发的角色域及参数，不含本次执行或许可。
struct 重构_先天条件 {
    std::int64_t 种类{};
    std::vector<std::int64_t> 角色;
    std::vector<基础数据::稳定码> 参数;
    bool operator==(const 重构_先天条件&) const = default;
};
struct 重构_先天原据 {
    std::array<重构_先天条件,16> 条件;
    基础数据::稳定码 治理{},场景概念{},动作{},自我{},任务{},集合{},服务值{},状态{},完成域{},任务服务值{};
    bool operator==(const 重构_先天原据&) const = default;
};
struct 重构_结算规则 {
    重构_先天原据 据;
    基础数据::稳定码 定义{},版本{};
    std::array<基础数据::稳定码,14> 关系{};
    std::array<基础数据::稳定码,16> 条件{};
    bool operator==(const 重构_结算规则&) const = default;
};
struct 重构_先天因果核交结果 : 重构_结构回执 { std::optional<重构_结算规则> 信息; };
struct 重构_来源分支 {
    std::vector<std::int64_t> 输入,引入;
    // 各阶段保留出现顺序。角色合法按输入序和输出角色分别实例化。
    std::array<std::vector<std::int64_t>,3> 条件;
    bool operator==(const 重构_来源分支&) const = default;
};
struct 重构_来源原据 {
    using 码=基础数据::稳定码;
    std::array<码,11> 配置{};
    std::array<std::vector<std::int64_t>,19> 角色签名,参数签名;
    std::array<std::vector<std::int64_t>,2> 结果签名;
    std::array<重构_来源分支,4> 分支;
    bool operator==(const 重构_来源原据&) const = default;
};
struct 重构_来源规则族 {
    using 码=基础数据::稳定码;
    重构_来源原据 据;
    码 元数据{};
    std::array<码,9> 角色{};
    std::array<码,19> 关系{};
    std::array<码,2> 治理{},结果{},动作{};
    std::array<码,4> 概念{},规则{};
    std::array<std::array<std::vector<码>,3>,4> 条件;
    bool operator==(const 重构_来源规则族&) const = default;
};
struct 重构_来源核交 : 重构_结构回执 { std::optional<重构_来源规则族> 信息; };
class 重构_因果类 final {
    friend class 重构_世界树变化组合;

    friend class 内部治理先天因果初始化服务;
    重构_来源核交 办来源(const 重构_来源原据&,const 重构_动态概念类&,const 重构_场景类&,
        bool,基础数据::变化组) const noexcept;
    friend class 服务值结算本能运行服务;
    重构_先天因果核交结果 办先天(const 重构_先天原据&,bool,基础数据::变化组) const noexcept;
    新_基础数据集& 库_;
    重构_因果根引用& 引用_;
    std::array<基础数据::稳定码,14> 键_{};
    bool 就绪_ = false;
    using 样本读取 = 重构_加工结果(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&,
        基础数据::变化组&, struct 重构_二值域据&) noexcept;
    重构_经验结果 发布或复用经验因果(样本读取&, const 重构_场景类&, const 重构_加工服务&,
        const std::array<重构_形成输入,2>&) const noexcept;
    重构_经验结果 登记普通符合(样本读取&, const 重构_场景类&, const 重构_加工服务&, 重构_因果身份,
        重构_形成输入) const noexcept;
    重构_经验结果 读取经验因果(样本读取&, const 重构_场景类&, const 重构_加工服务&, 重构_因果身份) const noexcept;
    重构_经验结果 读定义(样本读取&, const 重构_场景类&, const 重构_加工服务&, 重构_因果身份,
        基础数据::变化组*) const noexcept;
    bool 核来源(样本读取&, const 重构_场景类&, const 重构_加工服务&, const std::array<重构_形成输入,2>&,
        bool, 基础数据::变化组&, 重构_单角色因果&, std::array<基础数据::端点,2>&, 重构_结构回执&) const;
public:
    重构_因果类(新_基础数据集& 库, 重构_因果根引用& 引用) noexcept : 库_(库), 引用_(引用) {}
    重构_因果类(const 重构_因果类&) = delete;
    重构_发生结果 核发生输入(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&,
        基础数据::稳定码 动态, std::span<const 重构_状态身份> 窗口) const noexcept;
    重构_因果根结果 初始化(重构_引导方式) noexcept;
    重构_因果根结果 读取组织根() const noexcept;
};
} // namespace 海中鱼巣
