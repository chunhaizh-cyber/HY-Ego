#pragma once
#include "../领域/结构.任务承接.h"
#include "../领域/任务.状态.h"
#include "新_任务工作线程类.h"
#include <functional>
#include <memory>
#include <string_view>
#include <future>
#include <mutex>
#include <stop_token>
#include <variant>

namespace 海中鱼巣 {
using 新服务值结算工程报告函数 = void (*)(std::string_view) noexcept;
// 仅停门期间传递已核身份。运行能力、工程端口须由运行所有者另行绑定。
struct 重构_结算数据 {
    基础数据::稳定码 场景{},自我{},专属{},服务特征{},服务类型{},服务根{},完成服务{};
    基础数据::稳定码 任务{},虚拟存在{},状态特征{},治理场景{},服务集合{},治理定义{};
    基础数据::稳定码 集合类型{},数量变化量{},未新增{},已新增{};
    新服务值结算工程报告函数 工程报告{};
};
struct 重构_承接输入;
struct 重构_前驱环境 {
    const struct 重构_原句环境* 来话;
    const 重构_承接输入& 入;
    const 重构_结算数据& 定位;
    const class 重构_因果类& 因;
    const class 重构_动态概念类& 动;
    const 重构_加工服务& 加工;
    const class 现实执行安全治理* 安全{};
};
struct 重构_逆推结果 : 重构_结构回执 {
    std::optional<重构_取得提议> 提议;
    std::vector<重构_任务现态> 待核候选;
};
struct 重构_调度工作域 final {
private:
    friend class 新_任务管理线程类;
    friend class 新_任务工作线程类;
    std::mutex 互斥;
    const 重构_任务类* 所有者{};
    std::uint64_t 首{},下一{},界{};
    bool 关闭{};
};
struct 重构_调度读取 final {
private:
    friend class 新_任务管理线程类;
    friend class 新_任务工作线程类;
    const 重构_调度工作域* 域{};
    std::uint64_t 工作编号{};
    新任务工作种类 种类{新任务工作种类::读取任务调度材料};
    重构_任务现态 定位{};
    std::optional<重构_迁移前据> 筹办前据;
};
enum class 重构_取得召回结论 { 未核, 无直接候选待来源前驱, 全部停用, 启用未知, 缺配对, 待核条件 };
enum class 重构_完善判断 { 未核, 外来指定服务值, 合法待正式承接 };
struct 重构_完善候选 {
    基础数据::稳定码 消息{},采用{},态度{},整需求{},父需求{},父任务{},依据{};
    重构_完善判断 判断{};
};
// 调用期回执。位置只指向本方法 Vm 的规格，不能充当 Vt 的实参。
struct 重构_取得分支 {
    基础数据::稳定码 条件{},结果{};
    std::vector<基础数据::稳定码> 条件规格;
    std::vector<std::optional<基础数据::稳定码>> 结果规格;
    bool operator==(const 重构_取得分支&) const = default;
};
struct 重构_取得方法 {
    重构_登记节点 实树;
    std::array<基础数据::稳定码,3> 治理状态{};
    std::array<std::optional<重构_准确值载体>,3> 当前{};
    std::vector<std::optional<基础数据::稳定码>> 所属规格;
    std::vector<重构_取得分支> 分支;
    bool operator==(const 重构_取得方法&) const = default;
};
struct 重构_取得工作材料 {
    std::uint64_t 工作编号{};
    重构_任务现态 原任务{};
    基础数据::稳定码 涉及类型{};
    std::vector<重构_取得方法> 全部;
    bool operator==(const 重构_取得工作材料&) const = default;
};
struct 重构_取得工作结果 : 重构_结构回执 {
    std::optional<重构_取得工作材料> 材料;
};
struct 重构_调度终结 {
    std::optional<重构_取得工作材料> 已核取得;
    重构_取得召回结论 取得召回{};
    std::size_t 涉及方法数{},启用方法数{},有配对方法数{};
    重构_结构回执 保段,末次;
    unsigned 最后阶段{},后继阶段{};
    重构_取得承接结果 确认,承接;
    std::vector<重构_任务现态> 待核;
    std::optional<重构_任务现态> 子现态;
    std::uint64_t 父工作{},子工作{};
    bool 已收段{},已收确认{},已收承接{},已停收{};
    std::optional<重构_结构回执> 来话核收;
    std::size_t 本轮原件{},本轮核同{};
    struct 本窗已核 {
        基础数据::稳定码 内场{},局部对端{},原消息{},原主张{};
        bool 已证人类{};
    };
    std::vector<本窗已核> 本轮认知;
    // 与数量目标的直接召回分开。保留全部涉及方法，H/F/D 尚未冻结为 Vt。
    struct 主体筹办 {
        基础数据::稳定码 原消息{},采用{},登记动作{};
        std::array<基础数据::稳定码,3> 有序来源{};
        std::int64_t 求助{};
        重构_取得工作材料 涉及;
    };
    std::vector<主体筹办> 本轮主体;
    std::vector<重构_完善候选> 本轮完善;
    std::vector<重构_答后复核> 本轮答后;
    struct 完善回执 {
        基础数据::稳定码 原需求{};
        重构_取得承接结果 自我,管理,单栏,询问承接;
        std::optional<重构_迁移交接> 首迁;
        std::uint64_t 询问工作号{};
        std::optional<重构_候选交接> 候选交接,因素交接;
        std::optional<重构_实例交接> 实例交接;
        std::optional<重构_询问绑定> 实参;
        std::optional<重构_迁移交接> 检查迁移,待执迁移;
        std::optional<重构_候选交接> 条件交接,进入因素;
        std::optional<重构_迁移交接> 进入迁移,结束迁移,评估迁移,本问等待;
        std::array<基础数据::稳定码,6> 待答决议{};
        std::optional<重构_执行冻结> 许可;
        std::optional<重构_执行事实> 执行;
        std::optional<重构_表达承接结果> 表达承接;
        std::optional<重构_迁移交接> 表达首迁,表达检查迁移;
        std::optional<重构_候选交接> 表达候选,表达因素;
        std::optional<重构_实例交接> 表达实例;
        std::optional<重构_窗口绑定> 表达实参;
        std::optional<重构_候选交接> 表达条件交接;
        std::optional<重构_迁移交接> 表达待执,表达进入,表达结束,表达评估,表达完成;
        std::shared_ptr<const struct 重构_交往内容> 交付角色;
        std::optional<重构_候选交接> 表达进入因素;
        std::optional<重构_执行冻结> 表达送审,表达核准;
        std::optional<重构_执行事实> 表达执行;
        std::int64_t 现实授权时刻{};
        std::shared_ptr<const struct 重构_窗口消息结果> 输出;
        std::shared_ptr<const struct 重构_引述成文> 表达组织;
        std::shared_ptr<const struct 重构_候选材料结果> 表达召回;
        std::shared_ptr<const struct 重构_表达条件结果> 表达条件;
        std::uint64_t 表达工作号{};
        基础数据::稳定码 已有本问{};
        std::shared_ptr<const struct 重构_询问筹办据> 询问;
        std::uint64_t 工作{};
        std::shared_ptr<const struct 重构_补全筹办据> 筹办;
        std::shared_ptr<const struct 重构_引述成文> 引述;
    };
    std::vector<完善回执> 完善交接;
    std::vector<std::shared_ptr<const struct 重构_原句结果>> 本轮语言;
    std::uint64_t 来话工作{};
};
class 新_任务管理线程类 final {
    struct 取得循环;
    static 重构_结构回执 绑定取得循环(const 重构_前驱环境&,const 重构_管理承接结果&,
        class 网页外设运行模块&,const struct 重构_方法登记环境&,
        const std::function<重构_结构回执()>&,std::shared_ptr<取得循环>&) noexcept;
    static 重构_结构结论 准备取得调度(取得循环&) noexcept;
    static 重构_结构结论 唤醒取得调度(取得循环&) noexcept;
    static std::shared_ptr<const 重构_调度终结> 停止取得调度(取得循环&) noexcept;
    friend class 字段询问本能运行服务;
    static 重构_表达承接结果 承接交往表达(const 重构_承接输入&,const 重构_语言类&,
        const 重构_窗口出站环境&,基础数据::稳定码) noexcept;
    static 重构_结构回执 核学习待办(const struct 重构_学习恢复据&,const struct 重构_双根&) noexcept;
    static 重构_结构回执 核调度范围(const 重构_承接输入&,const 重构_管理承接结果&) noexcept;
    static 重构_取得承接结果 承接已确认取得(const 重构_前驱环境&,重构_调度工作域&,
        const 重构_调度读取&,const 重构_取得提议&,基础数据::稳定码) noexcept;
    static 重构_逆推结果 筹办服务取得(const 重构_前驱环境&,重构_调度工作域&,const 重构_调度读取&) noexcept;
    static 重构_结构回执 保留调度段(const 重构_承接输入&,const 重构_管理承接结果&,重构_调度工作域&) noexcept;
    static 重构_结构回执 签发调度读取(重构_调度工作域&,const 重构_承接输入&,const 重构_任务现态&,重构_调度读取&) noexcept;
    friend class 重构_停门装配;
    static bool 核交结算承接(重构_结算数据&,const 重构_管理承接结果&,
        const struct 重构_服务治理定义&,const struct 重构_二次定义&,新服务值结算工程报告函数) noexcept;
    static 重构_管理承接结果 停门承接(const 重构_承接输入&) noexcept;
    friend class 新_自我线程类;
    新_任务管理线程类() = delete;
};
} // namespace 海中鱼巣
