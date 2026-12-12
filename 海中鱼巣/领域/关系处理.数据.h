
#pragma once

#include "关系概念.数据.h"

#include <memory>
#include <tuple>

namespace 海中鱼巣 {
enum class 新方法参数关系种类 : std::int64_t;
struct 统一关系特征实例 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系特征实例&, const 统一关系特征实例&) = default;
    friend bool operator<(const 统一关系特征实例& a, const 统一关系特征实例& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系正式特征类型 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系正式特征类型&, const 统一关系正式特征类型&) = default;
    friend bool operator<(const 统一关系正式特征类型& a, const 统一关系正式特征类型& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系带单位I64 final {
    std::int64_t 数值;
    稳定编码 单位;
    friend bool operator==(const 统一关系带单位I64&, const 统一关系带单位I64&) = default;
    friend bool operator<(const 统一关系带单位I64& a, const 统一关系带单位I64& b) noexcept {
        if (a.单位 != b.单位) return a.单位 < b.单位;
        return a.数值 < b.数值;
    }
};
struct 统一关系需求 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系需求&, const 统一关系需求&) = default;
    friend bool operator<(const 统一关系需求& a, const 统一关系需求& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系服务确认 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系服务确认&, const 统一关系服务确认&) = default;
    friend bool operator<(const 统一关系服务确认& a, const 统一关系服务确认& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系任务 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系任务&, const 统一关系任务&) = default;
    friend bool operator<(const 统一关系任务& a, const 统一关系任务& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系存在概念 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系存在概念&, const 统一关系存在概念&) = default;
    friend bool operator<(const 统一关系存在概念& a, const 统一关系存在概念& b) noexcept { return a.身份 < b.身份; }
};
template<class 标记>
struct 统一关系消息角色节点 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系消息角色节点&,const 统一关系消息角色节点&) = default;
    friend bool operator<(const 统一关系消息角色节点& a,const 统一关系消息角色节点& b) noexcept {
        return a.身份 < b.身份;
    }
};
struct 统一关系外设消息标记;
struct 统一关系外设网页确认标记;
using 统一关系外设网页确认 = 统一关系消息角色节点<统一关系外设网页确认标记>;
struct 统一关系外设窗口标记;
struct 统一关系外设正文标记;
struct 统一关系外设场景标记;
using 统一关系外设消息 = 统一关系消息角色节点<统一关系外设消息标记>;
using 统一关系外设窗口 = 统一关系消息角色节点<统一关系外设窗口标记>;
using 统一关系外设正文 = 统一关系消息角色节点<统一关系外设正文标记>;
using 统一关系外设场景 = 统一关系消息角色节点<统一关系外设场景标记>;
struct 统一关系单位标记;
struct 统一关系特征概念标记;
using 统一关系正式单位 = 统一关系消息角色节点<统一关系单位标记>;
using 统一关系特征概念 = 统一关系消息角色节点<统一关系特征概念标记>;
struct 统一关系状态节点标记;
struct 统一关系具体因果标记;
using 统一关系具体因果 = 统一关系消息角色节点<统一关系具体因果标记>;
enum class 统一关系因果触发 : std::uint8_t { 尚未确定 = 0, 主动调用 = 1, 被动触发 = 2 };
struct 统一关系特征值材料节点标记;
using 统一关系特征值材料节点 = 统一关系消息角色节点<统一关系特征值材料节点标记>;
// 正式物理类型为 UTF8，不把值材料文字作为节点名称或业务单位。
struct 统一关系UTF8值材料 final {
    std::string 文本;
    friend bool operator==(const 统一关系UTF8值材料&, const 统一关系UTF8值材料&) = default;
    friend bool operator<(const 统一关系UTF8值材料& a, const 统一关系UTF8值材料& b) noexcept { return a.文本 < b.文本; }
};
// 身份为冻结动作定义子节点；归属只用于按 owner 读回并校验引用。
struct 统一关系因果动作定义引用 final {
    稳定编码 身份, 归属;
    friend bool operator==(const 统一关系因果动作定义引用&,const 统一关系因果动作定义引用&) = default;
    friend bool operator<(const 统一关系因果动作定义引用& a,const 统一关系因果动作定义引用& b) noexcept {
        return a.身份 != b.身份 ? a.身份 < b.身份 : a.归属 < b.归属;
    }
};
// 证据因果用于独立验证正式发生身份；判断不把它当成关系参数。
struct 统一关系已知因果发生身份 final {
    稳定编码 身份, 证据因果;
    friend bool operator==(const 统一关系已知因果发生身份&,const 统一关系已知因果发生身份&) = default;
    friend bool operator<(const 统一关系已知因果发生身份& a,const 统一关系已知因果发生身份& b) noexcept {
        return a.身份 != b.身份 ? a.身份 < b.身份 : a.证据因果 < b.证据因果;
    }
};
struct 统一关系物理世界总根标记;
using 统一关系物理世界总根 = 统一关系消息角色节点<统一关系物理世界总根标记>;
struct 统一关系子场景来源节点标记;
using 统一关系子场景来源节点 = 统一关系消息角色节点<统一关系子场景来源节点标记>;
struct 统一关系状态冻结准确材料标记;
using 统一关系状态冻结准确材料 = 统一关系消息角色节点<统一关系状态冻结准确材料标记>;
enum class 统一关系需求活动状态 : std::uint8_t { 活动=1, 等待, 已满足, 失活 };
enum class 统一关系需求完善阶段 : std::uint8_t { 待完善=1, 已完善 };
struct 统一关系需求目标列表标记;
using 统一关系需求目标列表 = 统一关系消息角色节点<统一关系需求目标列表标记>;
struct 统一关系需求权重 final {
    std::int64_t 数量;
    friend bool operator==(const 统一关系需求权重&,const 统一关系需求权重&) = default;
    friend bool operator<(const 统一关系需求权重& a,const 统一关系需求权重& b) noexcept {
        return a.数量 < b.数量;
    }
};
struct 统一关系正式方法头 final {
    稳定编码 身份, 所属方法;
    friend bool operator==(const 统一关系正式方法头&,const 统一关系正式方法头&) = default;
    friend bool operator<(const 统一关系正式方法头& a,const 统一关系正式方法头& b) noexcept {
        if (a.身份 != b.身份) return a.身份 < b.身份;
        return a.所属方法 < b.所属方法;
    }
};
struct 统一关系本能登记名 final {
    std::string 文本;
    friend bool operator==(const 统一关系本能登记名&,const 统一关系本能登记名&) = default;
    friend bool operator<(const 统一关系本能登记名& a,const 统一关系本能登记名& b) noexcept {
        return a.文本 < b.文本;
    }
};
struct 统一关系方法参数位置 final {
    std::uint32_t 编号;
    friend bool operator==(const 统一关系方法参数位置&,const 统一关系方法参数位置&) = default;
    friend bool operator<(const 统一关系方法参数位置& a,const 统一关系方法参数位置& b) noexcept {
        return a.编号 < b.编号;
    }
};
// 规格是有序定义的内容材料，不是另一个方法节点或当次参数值。
struct 统一关系方法有序规格材料 final {
    std::uint32_t 序位;
    std::int64_t 信息类型;
    稳定编码 范围;
    std::vector<稳定编码> 必需特征组;
    std::uint32_t 所属存在位置;
    friend bool operator==(const 统一关系方法有序规格材料&,const 统一关系方法有序规格材料&) = default;
    friend bool operator<(const 统一关系方法有序规格材料& a,const 统一关系方法有序规格材料& b) {
        if (a.序位 != b.序位) return a.序位 < b.序位;
        if (a.信息类型 != b.信息类型) return a.信息类型 < b.信息类型;
        if (a.范围 != b.范围) return a.范围 < b.范围;
        if (a.必需特征组 != b.必需特征组) return a.必需特征组 < b.必需特征组;
        return a.所属存在位置 < b.所属存在位置;
    }
};
struct 统一关系正式参数内容路径 final {
    std::vector<稳定编码> 有序项;
    friend bool operator==(const 统一关系正式参数内容路径&,const 统一关系正式参数内容路径&) = default;
    friend bool operator<(const 统一关系正式参数内容路径& a,const 统一关系正式参数内容路径& b) {
        return a.有序项 < b.有序项;
    }
};
struct 统一关系正式参数宿主标记;
struct 统一关系正式参数范围标记;
struct 统一关系正式内容存在引用标记;
using 统一关系正式参数宿主 = 统一关系消息角色节点<统一关系正式参数宿主标记>;
using 统一关系正式参数范围 = 统一关系消息角色节点<统一关系正式参数范围标记>;
using 统一关系正式内容存在引用 = 统一关系消息角色节点<统一关系正式内容存在引用标记>;
struct 统一关系I64多分量域 final {
    稳定编码 定义;
    friend bool operator==(const 统一关系I64多分量域&,const 统一关系I64多分量域&) = default;
    friend bool operator<(const 统一关系I64多分量域& a,const 统一关系I64多分量域& b) noexcept { return a.定义 < b.定义; }
};
struct 统一关系结构分量序位 final {
    std::size_t 顺序;
    friend bool operator==(const 统一关系结构分量序位&,const 统一关系结构分量序位&) = default;
    friend bool operator<(const 统一关系结构分量序位& a,const 统一关系结构分量序位& b) noexcept { return a.顺序 < b.顺序; }
};
struct 统一关系结构分量角色标记;
using 统一关系结构分量角色 = 统一关系消息角色节点<统一关系结构分量角色标记>;
struct 统一关系I64分量范围 final {
    std::optional<稳定编码> 单位;
    std::vector<std::pair<std::int64_t,std::int64_t>> 闭区间;
    friend bool operator==(const 统一关系I64分量范围&,const 统一关系I64分量范围&) = default;
    friend bool operator<(const 统一关系I64分量范围& a,const 统一关系I64分量范围& b) {
        if (a.单位 != b.单位) return a.单位 < b.单位;
        return a.闭区间 < b.闭区间;
    }
};
struct 统一关系二次特征定义 final {
    稳定编码 身份;
    friend bool operator==(const 统一关系二次特征定义&,const 统一关系二次特征定义&) = default;
    friend bool operator<(const 统一关系二次特征定义& a,const 统一关系二次特征定义& b) noexcept { return a.身份 < b.身份; }
};
struct 统一关系二次特征输入位置 final {
    std::int64_t 顺位, 角色;
    friend bool operator==(const 统一关系二次特征输入位置&,const 统一关系二次特征输入位置&) = default;
    friend bool operator<(const 统一关系二次特征输入位置& a,const 统一关系二次特征输入位置& b) noexcept {
        return std::tie(a.顺位,a.角色) < std::tie(b.顺位,b.角色);
    }
};
struct 统一关系二次特征输入范围 final {
    std::int64_t 来源;
    std::optional<稳定编码> 类型;
    friend bool operator==(const 统一关系二次特征输入范围&,const 统一关系二次特征输入范围&) = default;
    friend bool operator<(const 统一关系二次特征输入范围& a,const 统一关系二次特征输入范围& b) noexcept {
        return std::tie(a.来源,a.类型) < std::tie(b.来源,b.类型);
    }
};
struct 统一关系二次特征I64结果域 final {
    std::optional<稳定编码> 单位;
    std::vector<std::pair<std::int64_t,std::int64_t>> 闭区间;
    std::vector<std::int64_t> 域解释;
    friend bool operator==(const 统一关系二次特征I64结果域&,const 统一关系二次特征I64结果域&) = default;
    friend bool operator<(const 统一关系二次特征I64结果域& a,const 统一关系二次特征I64结果域& b) noexcept {
        return std::tie(a.单位,a.闭区间,a.域解释) < std::tie(b.单位,b.闭区间,b.域解释);
    }
};
enum class 统一关系原消息角色 : std::uint8_t { 说话者=1, 受话者=2 };
enum class 统一关系集合非空要求 : std::uint8_t { 不要求=0, 要求=1 };
enum class 统一关系概念引用类别 : std::uint8_t { 存在引用=1 };
struct 统一关系状态模式样本标记;
using 统一关系状态模式样本 = 统一关系消息角色节点<统一关系状态模式样本标记>;
struct 统一关系动态模式样本标记;
using 统一关系动态模式样本 = 统一关系消息角色节点<统一关系动态模式样本标记>;
struct 统一关系动态节点标记;
using 统一关系动态节点 = 统一关系消息角色节点<统一关系动态节点标记>;
struct 统一关系动作动态标记;
using 统一关系动作动态 = 统一关系消息角色节点<统一关系动作动态标记>;
struct 统一关系任务治理状态 final {
    std::int64_t 枚举值;
    friend bool operator==(const 统一关系任务治理状态&,const 统一关系任务治理状态&) = default;
    friend bool operator<(const 统一关系任务治理状态& a,const 统一关系任务治理状态& b) noexcept {
        return a.枚举值 < b.枚举值;
    }
};
struct 统一关系语言节点标记;
using 统一关系语言节点 = 统一关系消息角色节点<统一关系语言节点标记>;
struct 统一关系语言登记键 final {
    std::string 文本;
    friend auto operator<=>(const 统一关系语言登记键&,const 统一关系语言登记键&) = default;
};
struct 统一关系规范词面 final {
    std::string 文本;
    friend auto operator<=>(const 统一关系规范词面&,const 统一关系规范词面&) = default;
};
struct 统一关系名称词条标记;
using 统一关系名称词条 = 统一关系消息角色节点<统一关系名称词条标记>;
struct 统一关系指代概念标记;
using 统一关系指代概念 = 统一关系消息角色节点<统一关系指代概念标记>;
struct 统一关系目标值域概念标记;
using 统一关系目标值域概念 = 统一关系消息角色节点<统一关系目标值域概念标记>;
struct 统一关系目标比较概念标记;
using 统一关系目标比较概念 = 统一关系消息角色节点<统一关系目标比较概念标记>;
enum class 统一关系自我根角色 : std::int64_t { 安全 = 1, 服务 };
enum class 统一关系需求执行域 : std::int64_t { 自我执行 = 1, 被认知 };
enum class 统一关系需求目标方向 : std::int64_t { 增加 = 1, 减少 };
struct 统一关系结构定义标记;
using 统一关系结构定义 = 统一关系消息角色节点<统一关系结构定义标记>;
struct 统一关系结构内容范围标记;
using 统一关系结构内容范围 = 统一关系消息角色节点<统一关系结构内容范围标记>;
struct 统一关系需求结构概念标记;
using 统一关系需求结构概念 = 统一关系消息角色节点<统一关系需求结构概念标记>;
struct 统一关系普通场景标记;
using 统一关系普通场景 = 统一关系消息角色节点<统一关系普通场景标记>;
struct 统一关系治理场景标记;
using 统一关系治理场景 = 统一关系消息角色节点<统一关系治理场景标记>;
enum class 统一关系治理参与角色 : std::uint8_t { 任务虚拟存在 = 1, 方法虚拟存在 = 3 };
enum class 统一关系场景范围形态 : std::uint8_t { 含起点 = 1, 严格后代 };
struct 统一关系特征类型根标记;
using 统一关系特征类型根 = 统一关系消息角色节点<统一关系特征类型根标记>;
struct 统一关系任务虚拟存在标记;
using 统一关系任务虚拟存在 = 统一关系消息角色节点<统一关系任务虚拟存在标记>;
struct 统一关系任务迁移记录标记;
using 统一关系任务迁移记录 = 统一关系消息角色节点<统一关系任务迁移记录标记>;
struct 统一关系动态定义项标记;
using 统一关系动态定义项 = 统一关系消息角色节点<统一关系动态定义项标记>;
enum class 统一关系动作概念位置 : std::uint8_t { 执行主体=1, 作用目标=2 };
struct 统一关系治理动作定义材料 final {
    稳定编码 身份, 动作概念;
    friend bool operator==(const 统一关系治理动作定义材料&,const 统一关系治理动作定义材料&) = default;
    friend bool operator<(const 统一关系治理动作定义材料& a,const 统一关系治理动作定义材料& b) noexcept {
        return std::tie(a.身份,a.动作概念) < std::tie(b.身份,b.动作概念);
    }
};
struct 统一关系动作参数角色标记;
using 统一关系动作参数角色 = 统一关系消息角色节点<统一关系动作参数角色标记>;
struct 统一关系动作参数规格引用 final {
    稳定编码 身份, 角色;
    friend bool operator==(const 统一关系动作参数规格引用&,const 统一关系动作参数规格引用&) = default;
    friend bool operator<(const 统一关系动作参数规格引用& a,const 统一关系动作参数规格引用& b) noexcept {
        return std::tie(a.身份,a.角色) < std::tie(b.身份,b.角色);
    }
};
struct 统一关系词条知识来源标记;
using 统一关系词条知识来源 = 统一关系消息角色节点<统一关系词条知识来源标记>;
struct 统一关系词条场景材料 final {
    稳定编码 身份, 参照词条;
    friend bool operator==(const 统一关系词条场景材料&,const 统一关系词条场景材料&) = default;
    friend bool operator<(const 统一关系词条场景材料& a,const 统一关系词条场景材料& b) noexcept {
        return std::tie(a.身份,a.参照词条) < std::tie(b.身份,b.参照词条);
    }
};
struct 统一关系概念因果定义标记;
using 统一关系概念因果定义 = 统一关系消息角色节点<统一关系概念因果定义标记>;
struct 统一关系概念因果角色位置 final {
    std::int64_t 序位;
    friend bool operator==(const 统一关系概念因果角色位置&,const 统一关系概念因果角色位置&) = default;
    friend bool operator<(const 统一关系概念因果角色位置& a,const 统一关系概念因果角色位置& b) noexcept { return a.序位 < b.序位; }
};
struct 统一关系概念因果分支位置 final {
    std::size_t 序位;
    friend bool operator==(const 统一关系概念因果分支位置&,const 统一关系概念因果分支位置&) = default;
    friend bool operator<(const 统一关系概念因果分支位置& a,const 统一关系概念因果分支位置& b) noexcept { return a.序位 < b.序位; }
};
struct 统一关系因果形成来源材料 final {
    稳定编码 身份;
    std::int64_t 来源种类;
    std::optional<稳定编码> 发生场景;
    friend bool operator==(const 统一关系因果形成来源材料&,const 统一关系因果形成来源材料&) = default;
    friend bool operator<(const 统一关系因果形成来源材料& a,const 统一关系因果形成来源材料& b) noexcept {
        return std::tie(a.身份,a.来源种类,a.发生场景) < std::tie(b.身份,b.来源种类,b.发生场景);
    }
};
struct 统一关系先天因果定义标记;
using 统一关系先天因果定义 = 统一关系消息角色节点<统一关系先天因果定义标记>;
struct 统一关系先天效果材料标记;
using 统一关系先天效果材料 = 统一关系消息角色节点<统一关系先天效果材料标记>;
struct 统一关系先天条件引用 final {
    稳定编码 身份;
    std::int64_t 序位;
    friend bool operator==(const 统一关系先天条件引用&,const 统一关系先天条件引用&) = default;
    friend bool operator<(const 统一关系先天条件引用& a,const 统一关系先天条件引用& b) noexcept {
        return std::tie(a.身份,a.序位) < std::tie(b.身份,b.序位);
    }
};
struct 统一关系正式部分服务要求标记;
using 统一关系正式部分服务要求 = 统一关系消息角色节点<统一关系正式部分服务要求标记>;
struct 统一关系正式要求理解 final {
    稳定编码 身份, 原要求;
    friend bool operator==(const 统一关系正式要求理解&,const 统一关系正式要求理解&) = default;
    friend bool operator<(const 统一关系正式要求理解& a,const 统一关系正式要求理解& b) noexcept {
        return std::tie(a.身份,a.原要求) < std::tie(b.身份,b.原要求);
    }
};
struct 统一关系正式要求分项 final {
    稳定编码 理解, 原要求;
    std::uint8_t 分项;
    friend bool operator==(const 统一关系正式要求分项&,const 统一关系正式要求分项&) = default;
    friend bool operator<(const 统一关系正式要求分项& a,const 统一关系正式要求分项& b) noexcept {
        return std::tie(a.理解,a.原要求,a.分项) < std::tie(b.理解,b.原要求,b.分项);
    }
};
struct 统一关系动作能力材料标记;
// 正式动作概念仅作候选能力的具名来源，待核动作仍使用自己的冻结材料。
using 统一关系动作能力材料 = 统一关系消息角色节点<统一关系动作能力材料标记>;
struct 统一关系动态二次特征项标记;
using 统一关系动态二次特征项 = 统一关系消息角色节点<统一关系动态二次特征项标记>;
struct 统一关系动态概念标记;
using 统一关系动态概念 = 统一关系消息角色节点<统一关系动态概念标记>;
using 统一关系状态节点 = 统一关系消息角色节点<统一关系状态节点标记>;
struct 统一关系语言场景差异 final {
    std::int64_t 值;
    friend auto operator<=>(const 统一关系语言场景差异&,const 统一关系语言场景差异&) = default;
};
struct 统一关系时间差纳秒 final {
    std::int64_t 值;
    friend auto operator<=>(const 统一关系时间差纳秒&,const 统一关系时间差纳秒&) = default;
};
struct 统一关系强时间材料 final {
    std::int64_t 语义, 纳秒;
    friend bool operator==(const 统一关系强时间材料&,const 统一关系强时间材料&) = default;
    friend bool operator<(const 统一关系强时间材料& a,const 统一关系强时间材料& b) noexcept {
        return a.语义 != b.语义 ? a.语义 < b.语义 : a.纳秒 < b.纳秒;
    }
};
struct 统一关系比较规则材料 final {
    std::int64_t 编号;
    friend bool operator==(const 统一关系比较规则材料&,const 统一关系比较规则材料&) = default;
    friend bool operator<(const 统一关系比较规则材料& a,const 统一关系比较规则材料& b) noexcept { return a.编号 < b.编号; }
};
struct 统一关系I64区间材料 final {
    稳定编码 单位;
    std::vector<std::pair<std::int64_t,std::int64_t>> 闭区间;
    friend bool operator==(const 统一关系I64区间材料&,const 统一关系I64区间材料&) = default;
    friend bool operator<(const 统一关系I64区间材料& a,const 统一关系I64区间材料& b) noexcept {
        return a.单位 != b.单位 ? a.单位 < b.单位 : a.闭区间 < b.闭区间;
    }
};
enum class 统一关系当前消息方向 : std::uint8_t { 接收=1, 发送=2 };
struct 统一关系来源保护接收变化 final {
    稳定编码 身份, 原消息;
    friend bool operator==(const 统一关系来源保护接收变化&,const 统一关系来源保护接收变化&) = default;
    friend bool operator<(const 统一关系来源保护接收变化& a,const 统一关系来源保护接收变化& b) noexcept {
        if (a.身份 != b.身份) return a.身份 < b.身份;
        return a.原消息 < b.原消息;
    }
};
struct 统一关系正式消息集合 final {
    稳定编码 身份, 窗口;
    统一关系当前消息方向 方向;
    friend bool operator==(const 统一关系正式消息集合&,const 统一关系正式消息集合&) = default;
    friend bool operator<(const 统一关系正式消息集合& a,const 统一关系正式消息集合& b) {
        if (a.身份 != b.身份) return a.身份 < b.身份;
        if (a.窗口 != b.窗口) return a.窗口 < b.窗口;
        return a.方向 < b.方向;
    }
};
struct 统一关系宿主窗口键 final {
    std::string 公开宿主会话, 对话框标识;
    friend bool operator==(const 统一关系宿主窗口键&,const 统一关系宿主窗口键&) = default;
    friend bool operator<(const 统一关系宿主窗口键& a,const 统一关系宿主窗口键& b) noexcept {
        return a.公开宿主会话 != b.公开宿主会话 ? a.公开宿主会话 < b.公开宿主会话
            : a.对话框标识 < b.对话框标识;
    }
};
struct 统一关系外设消息来源 final {
    std::string 公开宿主会话, 对话框标识;
    std::int64_t 方向;
    std::uint64_t 序号;
    friend bool operator==(const 统一关系外设消息来源&,const 统一关系外设消息来源&) = default;
    friend bool operator<(const 统一关系外设消息来源& a,const 统一关系外设消息来源& b) noexcept {
        if (a.公开宿主会话 != b.公开宿主会话) return a.公开宿主会话 < b.公开宿主会话;
        if (a.对话框标识 != b.对话框标识) return a.对话框标识 < b.对话框标识;
        if (a.方向 != b.方向) return a.方向 < b.方向;
        return a.序号 < b.序号;
    }
};
struct 统一关系方法标记;
using 统一关系方法 = 统一关系消息角色节点<统一关系方法标记>;
struct 统一关系缺失方法事项标记;
using 统一关系缺失方法事项 = 统一关系消息角色节点<统一关系缺失方法事项标记>;
struct 统一关系任务执行状态 final {
    std::int64_t 枚举值;
    friend auto operator<=>(const 统一关系任务执行状态&,const 统一关系任务执行状态&) = default;
};
struct 统一关系需求分解来源 final {
    稳定编码 身份, 所属需求;
    friend bool operator==(const 统一关系需求分解来源&,const 统一关系需求分解来源&) = default;
    friend bool operator<(const 统一关系需求分解来源& a,const 统一关系需求分解来源& b) noexcept {
        if (a.身份 != b.身份) return a.身份 < b.身份;
        return a.所属需求 < b.所属需求;
    }
};
struct 统一关系执行实例标记;
using 统一关系执行实例 = 统一关系消息角色节点<统一关系执行实例标记>;
struct 统一关系任务候选材料标记;
using 统一关系任务候选材料 = 统一关系消息角色节点<统一关系任务候选材料标记>;
struct 统一关系方法模拟输入方案标记;
using 统一关系方法模拟输入方案 = 统一关系消息角色节点<统一关系方法模拟输入方案标记>;
struct 统一关系消息原文范围标记;
using 统一关系消息原文范围 = 统一关系消息角色节点<统一关系消息原文范围标记>;
struct 统一关系方法学习记录标记;
using 统一关系方法学习记录 = 统一关系消息角色节点<统一关系方法学习记录标记>;
struct 统一关系方法实例根标记;
using 统一关系方法实例根 = 统一关系消息角色节点<统一关系方法实例根标记>;
struct 统一关系方法配对标记;
using 统一关系方法配对 = 统一关系消息角色节点<统一关系方法配对标记>;
struct 统一关系方法执行分支标记;
using 统一关系方法执行分支 = 统一关系消息角色节点<统一关系方法执行分支标记>;
struct 统一关系方法步骤标记;
using 统一关系方法步骤 = 统一关系消息角色节点<统一关系方法步骤标记>;
struct 统一关系方法步骤序位 final {
    std::int64_t 序位;
    friend auto operator<=>(const 统一关系方法步骤序位&, const 统一关系方法步骤序位&) = default;
};
struct 统一关系方法条件项标记;
struct 统一关系方法结果项标记;
using 统一关系方法条件项 = 统一关系消息角色节点<统一关系方法条件项标记>;
using 统一关系方法结果项 = 统一关系消息角色节点<统一关系方法结果项标记>;
struct 统一关系方法虚拟存在标记;
using 统一关系方法虚拟存在 = 统一关系消息角色节点<统一关系方法虚拟存在标记>;
enum class 统一关系方法启用 : std::uint8_t { 停用, 启用 };
using 统一关系参数值 = std::variant<稳定编码, 统一关系特征实例, 统一关系正式特征类型,
    统一关系带单位I64, 统一关系需求, 统一关系服务确认, 统一关系任务, 统一关系存在概念,
    统一关系外设消息, 统一关系外设窗口, 统一关系外设正文, 统一关系外设场景, 统一关系外设消息来源, 统一关系当前消息方向, 统一关系I64区间材料,
    统一关系正式单位,统一关系特征概念,统一关系比较规则材料,统一关系状态节点,统一关系强时间材料,统一关系时间差纳秒,统一关系具体因果,统一关系因果触发,统一关系状态模式样本,统一关系动态模式样本,统一关系动态节点,统一关系动作动态,统一关系动态概念,统一关系任务虚拟存在,统一关系任务治理状态,统一关系任务迁移记录,统一关系特征类型根,统一关系普通场景,统一关系治理场景,统一关系治理参与角色,统一关系场景范围形态,统一关系需求结构概念,统一关系名称词条,统一关系指代概念,统一关系语言节点,统一关系语言登记键,统一关系规范词面,统一关系需求执行域,统一关系需求目标方向,统一关系目标值域概念,统一关系目标比较概念,统一关系动态定义项,统一关系结构定义,统一关系结构内容范围,统一关系自我根角色,统一关系方法,统一关系方法虚拟存在,统一关系方法启用,统一关系方法配对,统一关系方法条件项,统一关系方法结果项,统一关系方法执行分支,统一关系方法步骤,统一关系方法步骤序位,统一关系方法实例根,统一关系缺失方法事项,统一关系任务候选材料,统一关系消息原文范围,统一关系方法学习记录,统一关系特征值材料节点,统一关系UTF8值材料,统一关系因果动作定义引用,统一关系已知因果发生身份,统一关系物理世界总根,统一关系子场景来源节点,统一关系宿主窗口键,统一关系外设网页确认,统一关系状态冻结准确材料,统一关系需求活动状态,统一关系需求完善阶段,统一关系需求目标列表,统一关系需求权重,统一关系本能登记名,统一关系方法参数位置,统一关系方法有序规格材料,新方法参数关系种类,统一关系概念引用类别,统一关系I64多分量域,统一关系结构分量序位,统一关系结构分量角色,统一关系I64分量范围,统一关系正式参数宿主,统一关系正式参数范围,统一关系正式内容存在引用,统一关系正式参数内容路径,统一关系正式方法头,统一关系正式消息集合,统一关系来源保护接收变化,统一关系集合非空要求,统一关系二次特征定义,统一关系二次特征输入位置,
    统一关系二次特征输入范围,统一关系二次特征I64结果域,统一关系动作能力材料,
    统一关系正式部分服务要求,统一关系正式要求理解,统一关系正式要求分项,统一关系原消息角色,
    统一关系先天因果定义,统一关系先天效果材料,统一关系先天条件引用,统一关系因果形成来源材料,
    统一关系概念因果定义,统一关系概念因果角色位置,统一关系概念因果分支位置,
    统一关系词条知识来源,统一关系词条场景材料,统一关系动作概念位置,统一关系治理动作定义材料,
    统一关系动作参数角色,统一关系动作参数规格引用,统一关系动态二次特征项,统一关系方法模拟输入方案,统一关系语言场景差异,统一关系执行实例,统一关系任务执行状态,统一关系需求分解来源>;

struct 统一关系绑定 final {
    std::int64_t 逻辑位置;
    统一关系参数值 值;
    friend bool operator==(const 统一关系绑定&, const 统一关系绑定&) = default;
};

struct 统一关系使用 final {
    稳定编码 定义;
    std::vector<统一关系绑定> 外参;
};

struct 统一关系使用结果 final {
    统一关系状态 状态 = 统一关系状态::未绑定;
    std::optional<统一关系使用> 使用;
    std::vector<基础联合节点快照> 正式读据;
};

struct 统一关系处理结果 final {
    统一关系状态 状态 = 统一关系状态::依赖未就绪;
    std::vector<统一关系参数值> 候选;
    std::vector<std::vector<统一关系绑定>> 见证;
    std::vector<基础联合节点快照> 正式读据;
    std::optional<统一关系使用> 已核使用;
};
} // namespace 海中鱼巣
