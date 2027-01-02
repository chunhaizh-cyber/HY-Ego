#pragma once
#include <functional>
#include "结构.概念.h"
#include "结构.先天概念.h"
#include "结构.场景.h"
#include "结构.方法.h"
#include "结构.状态.h"

namespace 海中鱼巣 {
class 服务对象新需求本能运行服务;
struct 重构_登记方法身份 { 基础数据::稳定码 编码{}; };
struct 重构_方法登记环境 {
    新_基础数据集& 库;
    重构_概念类& 概念;
    const 重构_先天概念类& 图;
    const 重构_场景类& 场景;
    const 重构_特征类& 特征;
    const 重构_状态类& 状态;
    const 重构_方法类& 方法;
};
struct 重构_补全声明 {
    基础数据::稳定码 被认知{},完整{},动作{};
    std::string_view 登记名;
};
struct 重构_方法初态 {
    基础数据::稳定码 场景{},专属{};
    std::array<基础数据::稳定码,3> 特征{},状态{};
};
// 只交正式治理事实。序位依次为启用、条件结果配对数、已知结果配对数，不代表已取得配对内容。
struct 重构_方法治理投影 {
    基础数据::稳定码 场景{},专属{};
    std::array<重构_值史状态,3> 各项{};
};
// 工作与管理交接的声明定位证据，不是执行许可、实参或结果。
struct 重构_补全筹办据 {
    基础数据::稳定码 方法{},虚拟存在{},动作{},作用{},结果{},规格{},启用{},固定态{};
    bool operator==(const 重构_补全筹办据&) const = default;
};
struct 重构_补全治理结果 : 重构_登记结果 {
    std::optional<重构_补全声明> 声明;
    std::optional<重构_方法初态> 初态;
    std::optional<重构_方法治理投影> 治理;
};

struct 重构_表达配对 {
    基础数据::稳定码 方法{},虚拟存在{},启用特征{},动作{},参数{},必需项{},标识类型{},队列类型{};
    基础数据::稳定码 条件{},条件项{},结果{},结果项{};
    bool operator==(const 重构_表达配对&) const = default;
};
struct 重构_窗口实参据 {
    基础数据::稳定码 规格{},对象{},必需项{};
    bool operator==(const 重构_窗口实参据&) const = default;
};
struct 重构_表达条件结果 : 重构_结构回执 {
    std::vector<重构_窗口实参据> 有序实参;
    std::optional<重构_表达配对> 配对;
    std::array<基础数据::稳定码,2> 标识态{};
    基础数据::稳定码 外场{},外窗{},队列特征{},队列固定态{},队列快照{}; // 当次外设核验，不进入 Vt
};
struct 重构_声明治理结果 : 重构_登记结果 {
    基础数据::稳定码 分支{},仅条件{};
    基础数据::稳定码 动作{};
    std::vector<基础数据::稳定码> 可能结果,登记改变;
    std::optional<重构_方法初态> 初态;
    std::optional<重构_方法治理投影> 治理;
};
// 调用期证据。所有码由原所有者在同库范围内取得，参数按位置核同，允许同范围。
struct 重构_原声明 {
    using 码=基础数据::稳定码;
    struct 规格 {
        重构_登记种 类别;
        码 范围;
        std::optional<std::int64_t> 所属{};
        std::vector<码> 必需{};
        bool operator==(const 规格&) const = default;
    };
    struct 组合 {
        std::vector<规格> 各位;
        std::vector<码> 改变;
        码 另域{},明确{},引用字段{};
        bool operator==(const 组合&) const = default;
    };
    std::function<重构_结构结论(基础数据::变化组&,组合&)> 联取;
    组合 证;
    码 多项组{};
    // 具名所有者按同一保护签发完整规格和位置一的登记改变。
    std::function<重构_结构结论(基础数据::变化组&,std::vector<规格>&,码&)> 位置取证;
    std::string_view 登记名;
    const char *出处{},*作用域{},*信息类型{},*操作{},*执行者{},*限制{},*交付限定{};
    // 所有者签发的直接事实配对，位置一的条件取必需 FT，结果按正式定义取对应 FT。
    struct 直接配对 { const char* 持有条件; const char* 主要结果; };
    std::optional<直接配对> 首配对;
    std::vector<bool> 分支必要;
    bool 按位落实引用{};
    std::string 约束;
    码 目标{},结果{},动作{};
    // 目标是方法召回范围。动作按正式角色位置取实际作用对象。
    std::size_t 动作目标位{1};
    std::string 映射名() const { return "HY-Ego/5380/作用目标映射至参数"+std::to_string(动作目标位)+"/v1"; }
    std::vector<规格> 参数;
    // 零规格时仅原所有者可签发直接主体和一项登记改变，证据加入本次保护。
    std::function<重构_结构结论(基础数据::变化组&,码&,码&)> 直接取证;
    重构_先天图结果 (*取证)(const 重构_方法登记环境&) noexcept{};
    bool (*核域)(const 重构_先天图结果&,const 重构_原声明&){};
};

// 仅供同一次方法登记或独读，所有位置均指向原变化组。
struct 重构_治理参与 {
    using 端=基础数据::端点;
    新_基础数据集& 库;
    基础数据::变化组& 组;
    重构_结构回执& 回;
    bool 建;
    std::span<const 基础数据::稳定码> 键;
    端 方法,虚拟,场景{},专属{};
    std::array<基础数据::稳定码,3> 类型{};
    std::array<端,3> 特征{},状态{};
    std::array<std::int64_t,3> 初值{1,0,0};
    重构_方法治理投影 实况{};
    bool 符合首态{};
    端 具体分支{},具体配对{};
    端 新(std::optional<端> 父,std::int64_t 角色);
    bool 字(端,基础数据::稳定码,基础数据::写入内容);
    bool 子(端,std::int64_t,端&);
    bool 拒(重构_结构结论 码=重构_结构结论::损坏) const { 回.状态=码;return false; }
};
class 重构_方法登记 final : public 重构_登记所有者 {
    friend class 服务对象新需求本能运行服务;
    const 重构_方法登记环境& 环_;
    friend class 新_任务管理线程类;
    friend class 重构_任务承接;
    bool 参加实例(重构_治理参与&,const 重构_登记节点&,std::vector<基础数据::端点>&) const;
    friend class 字段询问本能运行服务;
    friend class 服务对象本能运行服务;
    friend class 新_本能函数集;
    friend class 进入场景本能运行服务;
    重构_原声明 声明_;
    std::array<基础数据::稳定码,17> 键_{};
    mutable 基础数据::稳定码 分支_{},仅条件_{},引用条件_{},引用结果_{};
    bool 核引用配对(重构_治理参与&,std::span<const 基础数据::端点>,bool,bool=false) const;
    重构_结构回执 首次落实(const class 重构_主体取样&,const struct 重构_主体方法据&,
        const struct 重构_加工服务&,const class 重构_因果类&,基础数据::稳定码,基础数据::稳定码,基础数据::变化组) noexcept;
    重构_结构回执 首对(const class 重构_询问模拟&,const struct 重构_询问筹办据&,
        const struct 重构_加工服务&,const class 重构_因果类&,基础数据::稳定码,基础数据::变化组) noexcept;
    bool 核分支(重构_治理参与&,std::span<const 基础数据::端点>,bool) const;
    bool 核条件(重构_治理参与&,基础数据::端点,基础数据::端点,std::span<const 基础数据::端点>,bool) const;
    bool 要求首证_{};
    mutable std::optional<重构_方法初态> 读回_;
    mutable std::optional<重构_方法治理投影> 治理_;
    bool 按作用结果定位(基础数据::稳定码,基础数据::稳定码,重构_登记定位&,
        基础数据::稳定码&,基础数据::变化组&,重构_结构回执&) const;
    static 重构_先天图结果 词条范围(const 重构_方法登记环境& 环) noexcept {
        return 重构_先天概念类::核独立范围(环.概念,重构_独立领域::词条);
    }
    static 重构_先天图结果 声明范围(const 重构_方法登记环境& 环) noexcept { return 环.图.补全范围(环.库); }
    explicit 重构_方法登记(const 重构_方法登记环境& 环) noexcept : 环_(环) {}
    重构_登记节点 生成() const;
    重构_声明治理结果 办(重构_原声明,bool,基础数据::稳定码,基础数据::变化组* = nullptr);
    重构_结构结论 核交(新_基础数据集&,const 重构_登记节点&,std::span<const 基础数据::本片位置>,
        std::size_t,基础数据::变化组&,std::optional<基础数据::端点>&) const override;
};
} // namespace 海中鱼巣
