#pragma once
#include "结构.定键.h"
#include "结构.场景.h"
#include "结构.根目标.h"
#include "结构.先天概念.h"

namespace 海中鱼巣 {
enum class 重构_需求执行域 { 自我执行 = 1, 被认知 };
enum class 重构_目标形式 { 值 = 1, 变化方向 };
enum class 重构_目标方向 { 增加 = 1, 减少 };
struct 重构_需求目标布局 {
    基础数据::稳定码 主体{}, 目标节点{}, 信息类型{}, 特征类型{};
    重构_需求执行域 执行域{};
    std::optional<重构_目标形式> 形式;
    std::optional<基础数据::稳定码> 值域, 比较关系;
    std::optional<重构_目标方向> 方向;
};
struct 重构_目标布局结果 : 重构_结构回执 { std::optional<bool> 完整; };
enum class 重构_需求根 { 安全=1, 服务=2 };
struct 重构_双根服务 {
    const 重构_存在类& 存在;
    重构_组成服务 组成;
    const 重构_特征值类& 值;
    重构_场景身份 现实;
    const 重构_先天概念类& 图;
    const 重构_根目标类& 关系;
};
struct 重构_根需求 {
    基础数据::稳定码 需求{}, 列表{}, 目标{};
    std::int64_t 权重{}, 活动{};
    std::array<重构_特征身份,6> 目标组{};
    重构_根目标 规则{};
};
struct 重构_双根 {
    基础数据::稳定码 树{};
    std::array<重构_根需求,2> 根{};
    重构_单例信息 自我;
};
struct 重构_双根结果 : 重构_结构回执 { std::optional<重构_双根> 信息; };
struct 重构_根目标值结果 : 重构_结构回执 { std::optional<std::int64_t> 值; };
struct 重构_完成服务 {
    重构_双根 原;
    重构_根需求 子;
    基础数据::稳定码 父{},父边{},服务特征{};
    std::int64_t 来源{},当前{},差{};
    std::uint64_t 精确幅度{};
    bool 饱和{};
};
struct 重构_完成服务结果 : 重构_结构回执 { std::optional<重构_完成服务> 信息; };
// 原来话工作中的同根读数，仅用于向治理交接，字段 F 不能当字段概念。
struct 重构_原需求缺项 {
    基础数据::稳定码 原需求{},形式确定值特征{};
    std::int64_t 内容确认{},求助{};
    bool 三栏已定{},本轮核定{};
    std::optional<重构_目标形式> 已取形式;
    基础数据::稳定码 形式来源{};
    std::optional<基础数据::发布结果> 首建回执;
    基础数据::稳定码 域确定特征{},比较确定特征{};
    基础数据::稳定码 域{},域出处{},比较{},比较出处{};
};
// 只在本轮受保护的原问读取中有效。确定值、内容确认、求助分别来自 D 的三个 F。
struct 重构_答前字段 {
    基础数据::稳定码 首件{},确定值特征{};
    std::int64_t 已定{},确认{},求助{};
    基础数据::稳定码 完善需求{},完善任务{};
    std::int64_t 补问活动{},完善活动{};
    // 仅本次原链核验，空缺不能由另一栏的写回回执补足。
    std::optional<重构_目标形式> 形式;
    基础数据::稳定码 来源{};
    bool 缺域{},缺比较{},缺方向{};
    int 槽{};
    基础数据::稳定码 类型{},内容{},单位{},目标域{};
    std::int64_t 下限{},上限{};
};
class 重构_需求类 final {
    friend class 重构_登记定键;
    friend class 接收需求认知服务;
    class 待完善参与 final : public 重构_登记所有者 {
        const 重构_需求类& 主_;
        const 重构_组成服务& 组_;
        const 基础数据::变化组& 证_;
        const 重构_登记节点& 头_;
    public:
        mutable 重构_原需求缺项 实读;
        mutable std::vector<基础数据::稳定码> 未定字段;
        待完善参与(const 重构_需求类& 主,const 重构_组成服务& 组,const 基础数据::变化组& 证,
            const 重构_登记节点& 头):主_(主),组_(组),证_(证),头_(头){}
        重构_结构结论 核交(新_基础数据集&,const 重构_登记节点&,std::span<const 基础数据::本片位置>,
            std::size_t,基础数据::变化组&,std::optional<基础数据::端点>&) const override;
    };
    重构_登记结果 办直接认知(const 重构_存在类&,const 重构_组成服务&,const 重构_先天概念类&,
        基础数据::稳定码 主体,基础数据::稳定码 目标,基础数据::稳定码 类型,基础数据::稳定码 原采用,
        基础数据::稳定码 语境场景,基础数据::变化组&,bool,bool,重构_原需求缺项&,基础数据::变化组*) const noexcept;
    friend class 重构_任务承接;
    bool 投影服务成员(const 重构_完成服务&,基础数据::稳定码,bool&,
        基础数据::变化组&,重构_结构回执&) const;
    friend class 服务值结算本能运行服务;
    bool 首子(const 重构_双根服务&,重构_完成服务&,基础数据::变化组&,重构_结构回执&,bool&) const;
    bool 建首子(const 重构_双根服务&,重构_完成服务&,基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_双根初始化;
    using 取自我=重构_单例结果 (*)(const 重构_双根服务&,基础数据::变化组&) noexcept;
    using 根槽=std::array<基础数据::稳定码,6>;
    新_基础数据集* 库_{};
    bool 受控_{};
    std::array<基础数据::稳定码,33> 键_{};
    const 重构_根目标类* 条件_{};
    bool 办完善子(const 重构_双根服务&,const 重构_完成服务&,const struct 重构_完善来源&,
        bool,重构_根需求&,基础数据::变化组&,重构_结构回执&) const;
    bool 办取得子(const 重构_双根服务&,const 重构_完成服务&,const struct 重构_取得提议&,
        bool,重构_根需求&,基础数据::变化组&,重构_结构回执&) const;
    bool 写子目标(const 重构_双根服务&,基础数据::稳定码,const 重构_根需求&,重构_根需求&,
        const struct 重构_取得提议*,基础数据::变化组&,重构_结构回执&,
        const struct 重构_完善来源* 完善=nullptr,
        std::span<const std::pair<基础数据::稳定码,std::int64_t>> 调权={}) const;
    bool 核树(const 重构_双根服务&,重构_双根&,std::optional<std::size_t>,bool,
        基础数据::变化组&,重构_结构回执&) const;
    bool 核比较栏(基础数据::稳定码,基础数据::稳定码,基础数据::稳定码,std::int64_t,
        基础数据::稳定码&,基础数据::稳定码&,基础数据::变化组&,重构_结构回执&) const;
    bool 核单点栏(const 重构_组成服务&,基础数据::稳定码,基础数据::稳定码,std::int64_t,
        基础数据::稳定码&,基础数据::稳定码&,基础数据::变化组&,重构_结构回执&) const;
    bool 办值目标引用回答(const 重构_组成服务&,基础数据::稳定码,const 重构_答前字段&,基础数据::稳定码,
        基础数据::稳定码,bool,基础数据::变化组&,重构_结构回执&) const;
    bool 核形式栏(基础数据::稳定码,std::int64_t,重构_原需求缺项&,基础数据::变化组&,重构_结构回执&) const;
    bool 办形式回答(const 重构_组成服务&,基础数据::稳定码,const 重构_答前字段&,基础数据::稳定码,
        std::int64_t,bool,基础数据::变化组&,重构_结构回执&) const;
    bool 核单栏原问结构(新_基础数据集&,const 重构_先天概念类&,const 重构_组成服务&,const struct 重构_本问&,
        重构_答前字段&,基础数据::变化组&,重构_结构回执&) const;
    bool 取槽(const 重构_先天概念类&,根槽&,基础数据::变化组&,重构_结构回执&) const;
    bool 核根(const 重构_双根服务&,重构_根需求&,std::size_t,const 根槽&,
        基础数据::变化组&,重构_结构回执&,bool 相等=false) const;
    重构_双根结果 办双根(const 重构_双根服务&,std::array<std::int64_t,2>,
        const std::array<重构_概念身份,2>*,取自我,基础数据::变化组* 联=nullptr) const noexcept;
    重构_登记定键 登记_;
    static 重构_结构结论 核登记(const 重构_登记节点&);
public:
    重构_结构回执 初始化双根(新_基础数据集&,重构_引导方式,const 重构_根目标类* = nullptr) noexcept;
    重构_根目标值结果 按角色读取根目标值(const 重构_双根服务&,重构_需求根,
        基础数据::稳定码 D,重构_存在身份 E,重构_概念身份 FT) const noexcept;
    重构_结构回执 初始化登记(新_基础数据集&, 重构_引导方式) noexcept;
    重构_登记结果 发布(const 重构_登记节点&, const 重构_登记所有者*) const noexcept;
    重构_登记定位结果 按登记码定位(基础数据::稳定码) const noexcept;
    重构_登记定位结果 按来源项查询(基础数据::稳定码) const noexcept;
    重构_登记结果 按码读取(基础数据::稳定码, const 重构_登记所有者*) const noexcept;

    // 只核字段组合。适用性、准入及满足状态由需求所有者决定。
    static 重构_目标布局结果 核目标布局(const 重构_需求目标布局&) noexcept;
};
} // namespace 海中鱼巣
