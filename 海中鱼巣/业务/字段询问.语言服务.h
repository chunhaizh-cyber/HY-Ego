#pragma once
#include "../领域/结构.定键.h"
#include "../领域/结构.语言.h"
#include "../领域/结构.关系实例.h"
#include <array>

#include "../领域/本能字段询问.运行接口.h"
#include "正式表达需求.h"
#include "../领域/新_语言类.h"

namespace 海中鱼巣 {
class 新_语言类;
class 新_词类;
class 概念_名称关系类;
class 概念_存在类;
class 概念_特征类;
class 新_存在类;
class 新_特征类;
class 新_自然语言世界树类;
class 新_需求类;
class 新_外设世界树类;

struct 重构_引述成文 {
    using 码=基础数据::稳定码;
    struct 段 {
        std::size_t 起{},止{}; // UTF-8 字节半开区间
        码 词{},原句{};
        std::string 局部;
        bool operator==(const 段&) const = default;
    };
    struct 角色 {
        std::string 局部,用途;
        码 身份{},查询范围{};
        bool operator==(const 角色&) const = default;
    };
    码 原消息{},原文{},解析{},采用{},态度{},内容{},指代{},双方{},内窗{},副本{};
    码 组织{},组织出处{},句型{},模式{},语种{},合同{},知识出处{},名称{};
    码 基础疑问{},取值关系{},宿主范围{};
    // E 与第四位共同限定变量的作用域。咨询准备期间 E 尚未产生。
    码 表达{},问题{};
    std::int64_t 待求位{};
    std::int64_t 组织行{},模式行{},原句起{},原句止{};
    std::string 版本,正文;
    // 整命题只传询问的双方、目标 D、FT 和回应域。无 B011-1 角色名或第四待求位。
    std::optional<重构_本问::内容版本> 重述;
    std::optional<重构_确认命题> 命题;
    码 来源句{};
    bool 原问用途齐() const noexcept {
        if(!重述)return !命题 && 待求位==4;
        if(!命题 || 待求位 || 基础疑问!=码{} || 取值关系!=码{} || 模式!=码{} ||
           来源句==码{} || 组织==码{} || 句型==码{} || 组织出处==码{} || 正文.empty())return false;
        const auto& H=*命题;
        return H.主体==逻辑[1].身份 && H.主体==重述->主体 && H.目标==重述->目标 &&
            H.类型==重述->类型 && H.域==重述->域 && H.比较==重述->比较 &&
            H.绑定==重述->固定算法 && H.单位==重述->单位 && H.知识==知识出处 &&
            H.构式==组织出处 && H.比较词!=码{} && 逻辑[4].查询范围!=码{};
    }
    std::array<角色,5> 逻辑{};
    std::vector<段> 文面;
    bool operator==(const 重构_引述成文&) const = default;
};
// 当次工作材料。不得作为 Vt 已冻结、X 已发生或准予执行的证明。
struct 重构_询问筹办据 {
    using 码=基础数据::稳定码;
    码 任务{},虚拟任务{},固定态{},方法{},虚拟方法{},动作{},启用态{},原消息{},双方{};
    std::array<码,3> 规格{},实参{};
    std::size_t 动作目标位{};
    // 方法所有者原图。仅用于核对完整查询，身份仍属原登记，不能当作实例。
    重构_登记节点 声明{};
    码 作用{},交付{},启用特征{},分支{},仅条件{},对数特征{},对数状态{},治理场景{};
    bool operator==(const 重构_询问筹办据&) const = default;
};
struct 重构_引述结果 : 重构_结构回执 {std::optional<重构_引述成文> 候选;};
void 登记枚举字段询问表达模式(新_语言类&,新_词类&,稳定编码 语言);
// 原语言所有者签发成文；不写需求、不选择待问字段、不入列、不发送。
// 仅交原窗共同可见的完整取材范围，不接受候选的切分、所选对象、D 或答案。
struct 重构_重述语境 {
    using 码=基础数据::稳定码;
    码 角色{},内场{},发话者{},受话者{},语言场景{};
    const struct 重构_片段证据& 共同;
    const class 重构_指代类& 指代;
    码 受话规则{};
};
struct 重构_重述读义 {
    using 码=基础数据::稳定码;
    码 角色{},内场{},发话者{},主体{},目标{},类型{},单位{},知识出处{};
    std::int64_t 准确值{};
    std::array<码,3> 名称{};
    std::array<std::size_t,8> 止字节{};
    std::string 正文;
    // 必须由问句本身的正式知识解出，不能从 D 回填。
    基础数据::稳定码 比较{},固定算法{},比较出处{},比较词{},目标域{};
    std::size_t 比较起字节{},比较止字节{};
    码 组织{},句型{};
    bool 求助问{};
    bool operator==(const 重构_重述读义&) const=default;
};
// R131-SUBJECT v0.21b。只对已定位的同窗显式回复交给原任务作版本复核。
struct 重构_显式肯否 {
    基础数据::稳定码 来话{},输出{},实发{},表达{},答方角色{},内场{},答者{},受答者{};
    bool 肯定{};
    bool 求助问{};
    bool operator==(const 重构_显式肯否&) const=default;
};
struct 重构_重述候选 : 重构_结构回执 {
    std::optional<重构_重述读义> 读义;
    std::optional<重构_本问::内容版本> 版本;
};
class 字段询问语言服务 final : public 新字段询问语言接口 {
    friend class 字段询问本能运行服务;
    static bool 签发本问成文(class 网页外设运行模块&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,const struct 重构_原句环境&,const struct 重构_原句结果&,
        const 重构_引述成文&,const struct 重构_外设窗口&,基础数据::稳定码,const 基础数据::变化组&,
        class 重构_出站语言取材&,重构_结构回执&);
public:
    static std::optional<重构_显式肯否> 取显式肯否(const struct 重构_窗口消息结果&,
        const struct 重构_回复取材&) noexcept;
    static 重构_重述候选 核原句重述(const struct 重构_原句环境&,const struct 重构_原句结果&,
        const struct 重构_单值重述材料&,const std::string* 实文=nullptr) noexcept;
    static 重构_重述候选 拟单值确认(const struct 重构_原句环境&,const 重构_重述语境&,
        const struct 重构_单值重述材料&) noexcept;
    static 重构_重述候选 解单值确认(const struct 重构_原句环境&,const 重构_重述语境&,std::string_view) noexcept;
    static 重构_引述结果 办理同窗引述(class 网页外设运行模块&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,const struct 重构_原句环境&,
        const struct 重构_原句结果&,基础数据::稳定码 字段,const 重构_引述成文* 核读=nullptr,
        基础数据::变化组* 联收=nullptr,基础数据::稳定码 表达={}) noexcept;
    // 初始化期登记方向询问的参数知识。构造后只持有只读引用。
    字段询问语言服务(新_语言类&,新_词类&,
        概念_名称关系类&,概念_存在类&,const 概念_特征类&,
        const 新_存在类&,const 新_自然语言世界树类&,const 新_特征类&,
        const 新_需求类* 需求=nullptr,const 新_外设世界树类* 外设=nullptr) noexcept;
    新表达结构组织结果 组织字段询问(const 新正式字段询问目标&,
        const 正式信息参数读取结果&,const 正式信息参数读取结果&) const override;
    新字段询问文字结果 生成名称方向询问(const 正式表达需求&) const override;
    新表达结构组织结果 组织名称方向询问(const 正式表达需求&) const;
    新表达结构组织结果 组织枚举字段询问(
        const 新正式字段询问目标&,const 正式信息参数读取接口&) const override;
    新字段询问文字结果 生成服务结果陈述(稳定编码,const 正式表达需求&,
        std::span<const 基础联合节点快照>) const override;
    新字段询问文字结果 生成服务需求开放询问(const 正式表达需求&) const override;
    新字段询问文字结果 生成双栏原问(const 正式表达需求& 请求) const override;
    新字段询问文字结果 生成已组织字段询问(
        const 新正式字段询问目标&,const 新表达结构组织结果&,const 正式信息参数读取接口&) const override;
    新字段询问文字结果 生成候选话语(
        const 正式表达需求&,const 正式信息参数读取接口&) const;
    新字段询问文字结果 生成字段询问(
        const 新正式字段询问目标&,const 正式信息参数读取接口&) const override;
private:
    新字段询问文字结果 生成需求原问(const 正式表达需求&) const;
    const 新_语言类& 语言_;
    const 新_词类& 词_;
    const 概念_名称关系类& 名称_;
    const 概念_存在类& 存在概念_;
    const 概念_特征类& 特征概念_;
    const 新_存在类& 存在_;
    const 新_自然语言世界树类& 语言世界_;
    const 新_特征类& 特征_;
    const 新_需求类* 需求_;
    const 新_外设世界树类* 外设_;
};
} // namespace 海中鱼巣
