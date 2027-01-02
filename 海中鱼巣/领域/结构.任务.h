#pragma once
#include "结构.定键.h"
#include "结构.状态.h"
#include "词典.义项.h"

namespace 海中鱼巣 {
struct 重构_任务归属布局 {
    基础数据::稳定码 任务{}, 建立需求{}, 虚拟存在{}, 反指任务{}, 状态特征{}, 状态持有者{};
};
struct 重构_组成服务;
struct 重构_承接链 {
    重构_任务归属布局 归属;
    基础数据::稳定码 出处{};
    重构_值史状态 状态;
};
struct 重构_承接核读结果 : 重构_结构回执 { std::optional<重构_承接链> 信息; };
struct 重构_任务成员结果 : 重构_结构回执 { std::optional<std::vector<重构_登记定位>> 成员; };
struct 重构_服务治理定义 {
    基础数据::稳定码 节点{},自我概念{},服务值类型{},完成服务{};
    bool operator==(const 重构_服务治理定义&) const = default;
};
struct 重构_服务治理结果 : 重构_结构回执 { std::optional<重构_服务治理定义> 信息; };
struct 重构_迁移定义 {
    std::int64_t 前{},后{};
    基础数据::稳定码 节点{},任务角色{},目标类型{};
    bool operator==(const 重构_迁移定义&) const = default;
};
// §6.4 记录仅由所属 X 或 N 持有，A 取自主动作，不在记录上重复保存。
struct 重构_查阅回执 {
    using 码=基础数据::稳定码;
    码 身份{},词条{},特征{},场景{},记录{},材料{},前态{},后态{},动态{};
    新词典查阅结局 结局{};
    enum class 阶段 : std::int64_t { 未取得=1, 已取得未采用, 已采用 } 采用{};
    enum class 变化 : std::int64_t { 未开始, 待处理, 已形成, 无需形成 } 进度{};
    std::optional<std::int64_t> 原因;
    bool operator==(const 重构_查阅回执&) const = default;
};
class 重构_任务类 final {
    std::array<基础数据::稳定码,16> 查阅键_{};
    struct 查阅原件 {
        重构_查阅回执 值;
        std::array<基础数据::稳定码,17> 字段{};
    };
    bool 读查阅(基础数据::稳定码,查阅原件&,基础数据::变化组&,重构_结构回执&) const;
    bool 首持查阅(基础数据::稳定码,const 重构_查阅回执&,const std::optional<基础数据::端点>&,
        基础数据::变化组&,基础数据::本片位置&,重构_结构回执&) const;
    bool 续持查阅(const 查阅原件&,std::optional<基础数据::稳定码>,std::optional<基础数据::端点>,
        std::optional<基础数据::端点>,std::optional<std::int64_t>,基础数据::变化组&,重构_结构回执&) const;
    friend class 动作方法投影服务;
    重构_结构回执 核迁移表(基础数据::稳定码,bool,std::vector<重构_迁移定义>&,基础数据::变化组* = nullptr) const noexcept;
    friend class 新_任务管理线程类;
    bool 同次目标(基础数据::稳定码,const struct 重构_服务筹办目标&,bool&,基础数据::变化组&,重构_结构回执&) const;
    bool 核空工作(基础数据::稳定码,基础数据::稳定码,基础数据::稳定码,
        std::array<基础数据::稳定码,3>&,std::uint64_t&,基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_停门装配;
    std::array<基础数据::稳定码,2> 工作键_{};
    std::array<基础数据::稳定码,6> 查无键_{};
    std::array<基础数据::稳定码,8> 记录键_{};
    std::array<基础数据::稳定码,39> 执行键_{};
    std::array<基础数据::稳定码,19> 评估键_{};
    std::array<基础数据::稳定码,11> 要求键_{};
    std::array<基础数据::稳定码,26> 候选键_{};
    重构_结构回执 初始化工作编号(重构_引导方式) noexcept;
    重构_结构回执 核工作上界(bool 首建,bool 保留,std::uint64_t& 起点,std::uint64_t& 上界) const noexcept;
    friend class 服务值结算本能运行服务;
    重构_结构回执 核任务范围(新_基础数据集&,基础数据::稳定码,bool,基础数据::稳定码&) const noexcept;
    重构_服务治理结果 办理治理定义(新_基础数据集&,重构_服务治理定义,基础数据::变化组,bool) const noexcept;
    friend class 重构_任务承接;
    重构_登记定键 登记_;
    std::array<基础数据::稳定码,18> 键_{};
    bool 允许承接_{};
    static 重构_结构结论 核登记(const 重构_登记节点&);
public:
    重构_结构回执 初始化登记(新_基础数据集&, 重构_引导方式) noexcept;
    重构_登记结果 发布(const 重构_登记节点&, const 重构_登记所有者*) const noexcept;
    重构_登记定位结果 按登记码定位(基础数据::稳定码) const noexcept;
    重构_登记定位结果 按表达需求查询(基础数据::稳定码) const noexcept;
    重构_登记定位结果 按建立需求查询(基础数据::稳定码) const noexcept;
    重构_登记结果 按码读取(基础数据::稳定码, const 重构_登记所有者*) const noexcept;

    // 只核登记与状态事实。服务归属及集合完整性由原任务所有者签发。
    重构_承接核读结果 按建立需求核承接(基础数据::稳定码 需求,基础数据::稳定码 治理场景,
        const 重构_组成服务&,const 重构_特征值类&,const 重构_登记所有者&) const noexcept;
    重构_任务成员结果 核登记成员(std::span<const 基础数据::稳定码>) const noexcept;

    // 只核交付投影。建立需求不代表该任务服务的全部需求。
    static 重构_结构回执 核归属布局(const 重构_任务归属布局&) noexcept;
};
} // namespace 海中鱼巣
