#pragma once

#include <algorithm>
#include <array>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>
#include "../核心/新_基础数据集.数据.h"

namespace 海中鱼巣 {
// 招呼（7240 §2.1）：发起、维持或结束交往，顶层内容为招呼套语（CONV-EXPR-TEXT §3.5）。
enum class 新表达用途 : std::uint8_t { 陈述=1, 疑问, 祈使, 招呼 };
enum class 新指称类别 : std::uint8_t { 存在=1, 场景, 特征, 状态, 动态, 关系, 因果, 需求, 任务, 方法, 概念, 特征类型, 正式信息=13 };
struct 新绑定指称 final {
    新指称类别 类别=新指称类别::存在; 基础数据::稳定码 节点{},范围概念{};
    friend bool operator==(const 新绑定指称&,const 新绑定指称&)=default;
};
struct 新指代实例引用 final {
    std::optional<基础数据::稳定码> 节点; std::optional<std::int64_t> 局部指称编号;
    friend bool operator==(const 新指代实例引用&,const 新指代实例引用&)=default;
};
struct 新疑问代词实例 final {
    std::int64_t 局部指称编号=0; 基础数据::稳定码 待求类型概念{}; std::int64_t 询问内容=0;
    std::optional<std::int64_t> 类型取材步骤;
    friend bool operator==(const 新疑问代词实例&,const 新疑问代词实例&)=default;
};
struct 新名称描述指称 final {
    std::string 名称; std::optional<std::int64_t> 描述内容;
    friend bool operator==(const 新名称描述指称&,const 新名称描述指称&)=default;
};
struct 新类型化表达值 final {
    基础数据::稳定码 类型{},单位{}; std::variant<std::int64_t,std::string,基础数据::稳定码> 准确值;
    friend bool operator==(const 新类型化表达值&,const 新类型化表达值&)=default;
};
struct 新提问单选绑定 final {
    std::int64_t 内容编号{};
    新类型化表达值 成员;
    friend bool operator==(const 新提问单选绑定&,const 新提问单选绑定&)=default;
};
struct 新匿名表达对象 final {
    std::int64_t 局部指称编号=0; 基础数据::稳定码 范围概念{};
    friend bool operator==(const 新匿名表达对象&,const 新匿名表达对象&)=default;
};
struct 新明确未知 final { friend bool operator==(const 新明确未知&,const 新明确未知&)=default; };
// 问题主体：目标栏问题的被问结构主体（D的需求主体，R120）；目标存在范围：待求目标存在的内容范围（存在根概念）。
enum class 新组织绑定角色 : std::uint8_t { 需求D=1, 字段特征类型, 说话者, 受话者, 字段值域概念, 问题主体, 目标存在范围, 正式信息=8,
    方向名称=9, 所属比较, 被比较方, 参照方, 比较类型 };
struct 新规则角色变量 final {
    新组织绑定角色 角色=新组织绑定角色::需求D;
    friend bool operator==(const 新规则角色变量&,const 新规则角色变量&)=default;
};
struct 新模板局部指称 final {
    std::string 局部角色;
    friend bool operator==(const 新模板局部指称&, const 新模板局部指称&) = default;
};
// 量化局部身份由绑定算子和该算子内的编号共同决定。
struct 新限域变量 final {
    std::int64_t 绑定算子{}, 局部编号{};
    基础数据::稳定码 限域概念;
    friend bool operator==(const 新限域变量&,const 新限域变量&)=default;
};
using 新表达指称=std::variant<新绑定指称,新指代实例引用,新疑问代词实例,新名称描述指称,
    新类型化表达值,新匿名表达对象,新明确未知,新规则角色变量,新模板局部指称,新限域变量>;
enum class 新表达方向 : std::uint8_t { 增加=1, 减少 };
struct 新表达值域 final {
    基础数据::稳定码 值域概念{};
    friend bool operator==(const 新表达值域&,const 新表达值域&)=default;
};
struct 新表达概念条件 final {
    基础数据::稳定码 概念{};
    friend bool operator==(const 新表达概念条件&,const 新表达概念条件&)=default;
};
using 新表达特征值=std::variant<新表达指称,新类型化表达值,新表达方向,新表达概念条件,新表达值域>;
struct 新特征值谓项 final {
    新表达指称 特征类型; 新表达特征值 值;
    struct 关系签名 final {
        基础数据::稳定码 定义, 单位;
        friend bool operator==(const 关系签名&,const 关系签名&)=default;
    };
    std::optional<关系签名> 统一关系;
    friend bool operator==(const 新特征值谓项&,const 新特征值谓项&)=default;
};
struct 新概念归属谓项 final {
    新表达指称 概念;
    friend bool operator==(const 新概念归属谓项&,const 新概念归属谓项&)=default;
};
struct 新同一指认谓项 final {
    新表达指称 另一指称;
    friend bool operator==(const 新同一指认谓项&,const 新同一指认谓项&)=default;
};
struct 新静态含义单元 final {
    新表达指称 主体; std::variant<新特征值谓项,新概念归属谓项,新同一指认谓项> 谓项;
    std::optional<新表达指称> 时间,范围;
    friend bool operator==(const 新静态含义单元&,const 新静态含义单元&)=default;
};
struct 新含义具名角色 final {
    std::string 名称; 新表达指称 指称;
    friend bool operator==(const 新含义具名角色&,const 新含义具名角色&)=default;
};
enum class 新动作表达方式 : std::uint8_t { 尝试=1, 完成 };
struct 新动作发生含义 final {
    std::optional<新表达指称> 主体; 基础数据::稳定码 动作概念{};
    std::vector<新含义具名角色> 对象角色组; 新动作表达方式 方式=新动作表达方式::尝试;
    friend bool operator==(const 新动作发生含义&,const 新动作发生含义&)=default;
};
struct 新状态变化含义 final {
    新表达指称 对象; 基础数据::稳定码 特征类型{};
    std::optional<新表达特征值> 前值,后值或方向; std::optional<新表达指称> 时间;
    friend bool operator==(const 新状态变化含义&,const 新状态变化含义&)=default;
};
struct 新关联主张含义 final {
    std::int64_t 动作发生引用=0,状态变化引用=0;
    friend bool operator==(const 新关联主张含义&,const 新关联主张含义&)=default;
};
struct 新事件含义单元 final {
    std::optional<新动作发生含义> 动作发生; std::optional<新状态变化含义> 状态变化;
    std::optional<新关联主张含义> 关联主张;
    friend bool operator==(const 新事件含义单元&,const 新事件含义单元&)=default;
};
enum class 新内容算子种类 : std::uint8_t { 否定=1, 条件, 引述, 态度, 量化 };
enum class 新态度种类 : std::uint8_t { 需要=1, 期望, 请求执行, 请求达成, 询问, 知道, 理解, 假设 };
// 单项选择的内容引用依次承载各选项；单选限制回答数量，不声明各命题在现实中互斥。
enum class 新确认范围 : std::uint8_t { 真值=1, 填项内容, 单项选择 };
enum class 新量化方式 : std::uint8_t { 全称=1, 存在, 任指 };
struct 新共享角色端点 final {
    std::int64_t 内容编号{};
    std::string 局部角色;
    friend bool operator==(const 新共享角色端点&,const 新共享角色端点&)=default;
    friend auto operator<=>(const 新共享角色端点&,const 新共享角色端点&)=default;
};
struct 新共享角色映射 final {
    新共享角色端点 源角色,目标角色;
    friend bool operator==(const 新共享角色映射&,const 新共享角色映射&)=default;
};
struct 新内容算子 final {
    新内容算子种类 种类=新内容算子种类::否定;
    std::vector<新含义具名角色> 角色组; std::vector<std::int64_t> 内容引用组;
    std::vector<新共享角色映射> 共享角色映射;
    std::optional<新态度种类> 态度种类; std::optional<新确认范围> 确认范围;
    std::optional<新量化方式> 量化方式; std::optional<新表达概念条件> 数量值域;
    friend bool operator==(const 新内容算子&,const 新内容算子&)=default;
};
enum class 新篇章组合种类 : std::uint8_t { 文本顺序=1, 时间顺序, 并列, 转折, 因果, 目的, 说明 };
struct 新篇章组合 final {
    新篇章组合种类 种类=新篇章组合种类::文本顺序; std::vector<std::int64_t> 有序子项组;
    friend bool operator==(const 新篇章组合&,const 新篇章组合&)=default;
};
enum class 新跨场景引用种类 : std::uint8_t { 回应=1, 引用 };
struct 新跨场景含义引用 final {
    新跨场景引用种类 种类=新跨场景引用种类::回应; 基础数据::稳定码 目标语言场景{};
    std::variant<std::int64_t,基础数据::稳定码> 目标项或指代实例;
    friend bool operator==(const 新跨场景含义引用&,const 新跨场景含义引用&)=default;
};
enum class 新招呼种类 : std::uint8_t { 发起=1, 维持, 结束 };
// 招呼套语；只作顶层内容，不引用也不被其它内容项引用。
struct 新招呼含义单元 final {
    新招呼种类 种类=新招呼种类::发起;
    friend bool operator==(const 新招呼含义单元&,const 新招呼含义单元&)=default;
};
// 引用语言所有者已登记的原文范围。字节、来源和区间均以该范围正式读回为准。
struct 新原始语言材料引用 final {
    基础数据::稳定码 范围节点;
    friend bool operator==(const 新原始语言材料引用&,const 新原始语言材料引用&)=default;
};
struct 新模板原文槽 final {
    std::string 局部角色;
    friend bool operator==(const 新模板原文槽&, const 新模板原文槽&) = default;
};
struct 新模板子含义槽 final {
    std::string 局部角色;
    friend bool operator==(const 新模板子含义槽&, const 新模板子含义槽&) = default;
};
struct 新含义原文范围 final {
    std::int64_t 起始=0,长度=0;
    friend bool operator==(const 新含义原文范围&,const 新含义原文范围&)=default;
};
// 对外参数的位置沿正式关系定义；内部组合及共享映射由关系所有者持有。
struct 新关系实例参数 final {
    std::int64_t 逻辑位置{};
    新表达指称 取值;
    基础数据::稳定码 待求单位{};
    friend bool operator==(const 新关系实例参数&,const 新关系实例参数&)=default;
};
struct 新定义关系实例 final {
    基础数据::稳定码 定义;
    std::vector<新关系实例参数> 参数组;
    friend bool operator==(const 新定义关系实例&,const 新定义关系实例&)=default;
};
inline std::optional<std::array<const 新绑定指称*,2>> 读取二元存在关系外参(
    const 新定义关系实例& 关系) {
    if ((关系.定义 == 基础数据::稳定码{}) || 关系.参数组.size() != 2) return {};
    std::array<const 新绑定指称*,2> 结果{};
    for (std::size_t i = 0; i < 结果.size(); ++i) {
        const auto& 参数 = 关系.参数组[i];
        const auto* 引用 = std::get_if<新绑定指称>(&参数.取值);
        if (参数.逻辑位置 != static_cast<std::int64_t>(i) || (参数.待求单位 != 基础数据::稳定码{}) || !引用
            || 引用->类别 != 新指称类别::存在 || (引用->节点 == 基础数据::稳定码{}) || (引用->范围概念 != 基础数据::稳定码{})) return {};
        结果[i] = 引用;
    }
    return 结果;
}

// 纯语义角色形状；关系身份、抽象概念类别和完整读据另由正式 owner 验证。
inline std::optional<std::array<const 新绑定指称*,2>> 读取实例归类关系外参(const 新定义关系实例& 关系) {
    if ((关系.定义 == 基础数据::稳定码{}) || 关系.参数组.size()!=2) return {};
    std::array<const 新绑定指称*,2> 结果{};
    for (std::size_t i=0;i<结果.size();++i) {
        const auto& p=关系.参数组[i];
        const auto* v=std::get_if<新绑定指称>(&p.取值);
        const auto 类型=i==0 ? 新指称类别::存在 : 新指称类别::概念;
        if (p.逻辑位置!=static_cast<std::int64_t>(i) || (p.待求单位 != 基础数据::稳定码{})
            || !v || v->类别!=类型 || (v->节点 == 基础数据::稳定码{}) || (v->范围概念 != 基础数据::稳定码{})) return {};
        结果[i]=v;
    }
    if (结果[0]->节点==结果[1]->节点) return {};
    return 结果;
}

// 取值关系的外参角色。关系身份仍须同正式定义单独核对。
struct 新特征取值外参 final {
    const 新绑定指称* 对象;
    const 新绑定指称* 类型;
    const 新关系实例参数* 值;
};
inline std::optional<新特征取值外参> 读取特征取值外参(const 新定义关系实例& 关系) {
    const auto& 参数=关系.参数组;
    if (参数.size()!=3 || 参数[0].逻辑位置!=0 || 参数[1].逻辑位置!=1 || 参数[2].逻辑位置!=2)
        return {};
    const auto* 对象=std::get_if<新绑定指称>(&参数[0].取值);
    const auto* 类型=std::get_if<新绑定指称>(&参数[1].取值);
    if (!对象 || 对象->类别!=新指称类别::存在 || (对象->节点 == 基础数据::稳定码{}) || (对象->范围概念 != 基础数据::稳定码{})
        || !类型 || 类型->类别!=新指称类别::特征类型 || (类型->节点 == 基础数据::稳定码{}) || (类型->范围概念 != 基础数据::稳定码{})
        || (参数[0].待求单位 != 基础数据::稳定码{}) || (参数[1].待求单位 != 基础数据::稳定码{})) return {};
    return 新特征取值外参{对象,类型,&参数[2]};
}
// 只陈述自我当前还不会履行所指外部服务。具名角色随内容项绑定。
struct 新当前无法履行服务 final {
    friend bool operator==(const 新当前无法履行服务&,const 新当前无法履行服务&)=default;
};
struct 新关系出现 final {
    std::int64_t 编号=0;
    std::variant<新静态含义单元,新事件含义单元,新内容算子,新篇章组合,新跨场景含义引用,新招呼含义单元,
        新原始语言材料引用,新模板原文槽,新模板子含义槽,新定义关系实例,新当前无法履行服务> 内容;
    std::vector<新含义原文范围> 原文范围组; std::vector<基础数据::稳定码> 所用知识组;
    std::vector<新含义具名角色> 角色映射;
    friend bool operator==(const 新关系出现&,const 新关系出现&)=default;
};
inline constexpr char 动作概念模板槽[] = "动作发生.动作概念";
inline constexpr char 状态变化特征类型模板槽[] = "状态变化.特征类型";

inline auto 查找动作概念模板槽(const auto& 角色组) {
    return std::ranges::find_if(角色组, [](const 新含义具名角色& 角色) {
        return 角色.名称 == 动作概念模板槽;
    });
}

inline auto 查找状态变化特征类型模板槽(const auto& 角色组) {
    return std::ranges::find_if(角色组, [](const 新含义具名角色& 角色) {
        return 角色.名称 == 状态变化特征类型模板槽;
    });
}

struct 新关系根定位 final {
    std::optional<std::int64_t> 语言出现编号; 新表达用途 表达用途=新表达用途::陈述; std::int64_t 内容引用=0;
    friend bool operator==(const 新关系根定位&,const 新关系根定位&)=default;
};
struct 新关系实例树 final {
    std::optional<基础数据::稳定码> 身份,所属语言场景;
    // 单一根定位。内容项组仅是调用期的出现索引，正式读写沿根及有序引用进行。
    std::optional<新关系根定位> 根;
    std::vector<新关系出现> 内容项组;
    friend bool operator==(const 新关系实例树&,const 新关系实例树&)=default;
};

// 语序来自组合本身。局部否定只辖其引用的归类项，不能改变相邻项极性。
struct 内联归类项 final {
    const 新关系出现* 叶;
    const 新关系出现* 否定;
};
inline std::optional<std::vector<内联归类项>> 读取内联并列归类(
    const 新关系实例树& 网, const 新关系出现& 父项) {
    const auto* 篇章 = std::get_if<新篇章组合>(&父项.内容);
    if (!篇章 || 篇章->种类 != 新篇章组合种类::并列 || 篇章->有序子项组.size() < 2
        || !父项.角色映射.empty()) return {};
    std::vector<内联归类项> 结果;
    const 新表达指称* 主体 = nullptr;
    const auto 读 = [&](std::int64_t 编号) -> const 新关系出现* {
        const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        if (项 == 网.内容项组.end() || 编号 == 父项.编号 || !项->所用知识组.empty()
            || !项->角色映射.empty()) return nullptr;
        return &*项;
    };
    for (const auto 编号 : 篇章->有序子项组) {
        const auto* 叶 = 读(编号);
        if (!叶) return {};
        const 新关系出现* 否定 = nullptr;
        if (const auto* 操作 = std::get_if<新内容算子>(&叶->内容)) {
            if (操作->种类 != 新内容算子种类::否定 || 操作->内容引用组.size()!=1
                || !操作->角色组.empty() || !操作->共享角色映射.empty() || 操作->态度种类
                || 操作->确认范围 || 操作->量化方式 || 操作->数量值域 || !叶->原文范围组.empty()) return {};
            否定 = 叶;
            叶 = 读(操作->内容引用组.front());
            if (!叶) return {};
        }
        const auto* 静态 = std::get_if<新静态含义单元>(&叶->内容);
        if (!静态 || 静态->时间 || 静态->范围 || !std::holds_alternative<新概念归属谓项>(静态->谓项)
            || (主体 && *主体 != 静态->主体) || std::ranges::find(结果,叶,&内联归类项::叶)!=结果.end()) return {};
        主体 = &静态->主体;
        结果.push_back({叶,否定});
    }
    return 结果;
}

inline std::optional<std::array<const 新关系出现*,2>> 读取内联类属单选(
    const 新关系实例树& 网, const 新关系出现& 根) {
    const auto* 问 = std::get_if<新内容算子>(&根.内容);
    if (!问 || 问->种类 != 新内容算子种类::态度 || 问->态度种类 != 新态度种类::询问
        || 问->确认范围 != 新确认范围::单项选择 || 问->内容引用组.size() != 2
        || 问->内容引用组.front() == 问->内容引用组.back() || 问->角色组.size() != 2
        || !根.角色映射.empty() || !问->共享角色映射.empty() || 问->量化方式 || 问->数量值域)
        return {};

    std::array<const 新关系出现*,2> 叶{};
    for (std::size_t i=0; i<叶.size(); ++i) {
        const auto 项 = std::ranges::find(网.内容项组,问->内容引用组[i],&新关系出现::编号);
        if (项 == 网.内容项组.end() || !项->所用知识组.empty() || !项->角色映射.empty()) return {};
        const auto* 类属 = std::get_if<新静态含义单元>(&项->内容);
        if (!类属 || 类属->时间 || 类属->范围 || !std::holds_alternative<新概念归属谓项>(类属->谓项))
            return {};
        叶[i] = &*项;
    }
    const auto& 第一 = std::get<新静态含义单元>(叶[0]->内容);
    const auto& 第二 = std::get<新静态含义单元>(叶[1]->内容);
    if (第一.主体 != 第二.主体
        || std::get<新概念归属谓项>(第一.谓项).概念 == std::get<新概念归属谓项>(第二.谓项).概念)
        return {};
    return 叶;
}

inline const 新动作发生含义* 读取内联动作叶(const 新关系出现& 项, bool 允许尝试) {
    const auto* 事件 = std::get_if<新事件含义单元>(&项.内容);
    if (!项.所用知识组.empty() || !事件 || !事件->动作发生 || 事件->状态变化 || 事件->关联主张)
        return nullptr;
    const auto& 动作 = *事件->动作发生;
    if ((动作.方式 != 新动作表达方式::完成 && !(允许尝试 && 动作.方式 == 新动作表达方式::尝试))
        || !动作.主体 || 动作.对象角色组.size() != 1 || 动作.对象角色组.front().名称 != "作用目标") return nullptr;
    const auto& 目标 = 动作.对象角色组.front().指称;
    if (std::holds_alternative<新模板局部指称>(*动作.主体)) {
        const auto 槽 = 查找动作概念模板槽(项.角色映射);
        if ((动作.动作概念 != 基础数据::稳定码{}) || 项.角色映射.size() != 1 || 槽 == 项.角色映射.end()
            || !std::holds_alternative<新模板局部指称>(槽->指称)
            || !std::holds_alternative<新模板局部指称>(目标)) return nullptr;
    } else {
        const auto 是存在 = [](const 新表达指称& 指称) {
            const auto* 绑定 = std::get_if<新绑定指称>(&指称);
            return 绑定 && 绑定->类别 == 新指称类别::存在 && (绑定->节点 != 基础数据::稳定码{}) && (绑定->范围概念 == 基础数据::稳定码{});
        };
        if (!项.角色映射.empty() || (动作.动作概念 == 基础数据::稳定码{}) || !是存在(*动作.主体) || !是存在(目标))
            return nullptr;
    }
    return &动作;
}

inline std::optional<std::array<const 新关系出现*,2>> 读取内联共享主体动作(
    const 新关系实例树& 网, const 新关系出现& 父项) {
    const auto* 篇章 = std::get_if<新篇章组合>(&父项.内容);
    if (!篇章 || 篇章->有序子项组.size() != 2 || 篇章->有序子项组[0] == 篇章->有序子项组[1]
        || !父项.角色映射.empty()) return {};
    const bool 是目的 = 篇章->种类 == 新篇章组合种类::目的;
    const bool 是时序 = 篇章->种类 == 新篇章组合种类::时间顺序;
    if (!是目的 && !是时序 && 篇章->种类 != 新篇章组合种类::并列
        && 篇章->种类 != 新篇章组合种类::因果) return {};
    std::array<const 新关系出现*,2> 叶{};
    const 新表达指称* 共同主体 = nullptr;
    for (std::size_t i = 0; i < 叶.size(); ++i) {
        const auto 项 = std::ranges::find(网.内容项组,篇章->有序子项组[i],&新关系出现::编号);
        if (项 == 网.内容项组.end() || 项->编号 == 父项.编号) return {};
        const bool 允许尝试 = (是目的 && i == 0) || (是时序 && i == 1);
        const auto* 动作 = 读取内联动作叶(*项,允许尝试);
        if (!动作 || (共同主体 && *共同主体 != *动作->主体)) return {};
        共同主体 = &*动作->主体;
        叶[i] = &*项;
    }
    return 叶;
}

inline std::optional<std::array<const 新关系出现*,3>> 读取内联转折否定归类(
    const 新关系实例树& 网, const 新关系出现& 父项) {
    const auto* 篇章 = std::get_if<新篇章组合>(&父项.内容);
    if (!篇章 || 篇章->种类 != 新篇章组合种类::转折 || 篇章->有序子项组.size() != 2
        || !父项.角色映射.empty()) return {};
    const auto 读项 = [&](std::int64_t 编号) -> const 新关系出现* {
        const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        return 项 == 网.内容项组.end() || 编号 == 父项.编号 ? nullptr : &*项;
    };
    const auto* 前项 = 读项(篇章->有序子项组[0]);
    const auto* 后项 = 读项(篇章->有序子项组[1]);
    if (!前项 || !后项 || 前项 == 后项 || !后项->所用知识组.empty() || !后项->角色映射.empty()) return {};
    const auto* 否定 = std::get_if<新内容算子>(&后项->内容);
    if (!否定 || 否定->种类 != 新内容算子种类::否定 || 否定->内容引用组.size() != 1
        || !否定->角色组.empty() || !否定->共享角色映射.empty() || 否定->态度种类
        || 否定->确认范围 || 否定->量化方式 || 否定->数量值域) return {};
    const auto* 叶 = 读项(否定->内容引用组.front());
    if (!叶 || 叶 == 前项 || 叶 == 后项 || !叶->所用知识组.empty() || !叶->角色映射.empty()) return {};
    const auto* 静态 = std::get_if<新静态含义单元>(&叶->内容);
    if (!静态 || 静态->时间 || 静态->范围 || !std::holds_alternative<新概念归属谓项>(静态->谓项)) return {};
    return std::array{前项,后项,叶};
}

inline bool 是普通双子句篇章种类(新篇章组合种类 种类) noexcept {
    using K = 新篇章组合种类;
    return 种类 == K::并列 || 种类 == K::时间顺序 || 种类 == K::说明
        || 种类 == K::因果 || 种类 == K::转折 || 种类 == K::目的;
}

inline bool 是普通双子句篇章(const 新关系实例树& 网, const 新关系出现& 项) {
    const auto* 篇章 = std::get_if<新篇章组合>(&项.内容);
    return 篇章 && 篇章->有序子项组.size() == 2 && 篇章->有序子项组[0] != 篇章->有序子项组[1]
        && 是普通双子句篇章种类(篇章->种类)
        && !读取内联并列归类(网,项) && !读取内联共享主体动作(网,项) && !读取内联转折否定归类(网,项);
}

inline bool 是普通多项并列(const 新篇章组合& 篇章) {
    if (篇章.种类 != 新篇章组合种类::并列 || 篇章.有序子项组.size() < 3) return false;
    const std::set<std::int64_t> 子项(篇章.有序子项组.begin(),篇章.有序子项组.end());
    return 子项.size() == 篇章.有序子项组.size();
}

inline bool 是普通子句篇章(const 新关系实例树& 网, const 新关系出现& 项) {
    if (是普通双子句篇章(网,项)) return true;
    const auto* 篇章 = std::get_if<新篇章组合>(&项.内容);
    return 篇章 && 项.角色映射.empty() && 是普通多项并列(*篇章);
}

inline const 新状态变化含义* 读取未限定状态变化(const 新关系出现& 项) noexcept {
    const auto* 事件 = std::get_if<新事件含义单元>(&项.内容);
    if (!事件 || !事件->状态变化 || 事件->动作发生 || 事件->关联主张) return nullptr;
    const auto& 变化 = *事件->状态变化;
    return !变化.前值 && !变化.后值或方向 && !变化.时间 ? &变化 : nullptr;
}

inline bool 是双分支条件算子(const 新关系出现& 项) noexcept {
    const auto* 条件 = std::get_if<新内容算子>(&项.内容);
    return 条件 && 条件->种类 == 新内容算子种类::条件 && 条件->内容引用组.size() == 2
        && 条件->内容引用组.front() != 条件->内容引用组.back();
}

inline bool 是限域关系陈述(const 新关系实例树& 网, const 新关系出现& 项) {
    const auto* 根 = std::get_if<新内容算子>(&项.内容);
    if (!根 || 根->种类 != 新内容算子种类::量化 || !根->量化方式 || 根->内容引用组.size() != 1
        || 根->角色组.size() != 2 || !根->共享角色映射.empty() || 根->态度种类 || 根->确认范围) return false;
    const auto 声明 = std::ranges::find(根->角色组,"变量",&新含义具名角色::名称);
    const auto 范围 = std::ranges::find(根->角色组,"限制域",&新含义具名角色::名称);
    if (声明 == 根->角色组.end() || 范围 == 根->角色组.end()) return false;
    const auto* 变量 = std::get_if<新限域变量>(&声明->指称);
    const auto* 域 = std::get_if<新绑定指称>(&范围->指称);
    if (!变量 || 变量->绑定算子 != 项.编号 || 变量->局部编号 < 0 || (变量->限域概念 == 基础数据::稳定码{})
        || !域 || 域->类别 != 新指称类别::概念 || 域->节点 != 变量->限域概念) return false;
    const auto 子 = std::ranges::find(网.内容项组,根->内容引用组.front(),&新关系出现::编号);
    const auto* 关系 = 子 == 网.内容项组.end() ? nullptr : std::get_if<新定义关系实例>(&子->内容);
    return 关系 && std::ranges::any_of(关系->参数组,[&](const auto& 参数) {
        const auto* 引用 = std::get_if<新限域变量>(&参数.取值);
        return 引用 && *引用 == *变量;
    });
}

inline bool 是普通双子句条件(const 新关系实例树& 网, const 新关系出现& 父项) {
    if (!是双分支条件算子(父项) || !父项.角色映射.empty()) return false;
    const auto& 条件 = std::get<新内容算子>(父项.内容);
    if (!条件.角色组.empty() || !条件.共享角色映射.empty() || 条件.态度种类
        || 条件.确认范围 || 条件.量化方式 || 条件.数量值域) return false;
    return std::ranges::all_of(条件.内容引用组,[&](std::int64_t 编号) {
        auto 子项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        if (编号 == 父项.编号 || 子项 == 网.内容项组.end()) return false;
        // 组合自身引入的否定没有单独的文面。模式证据属于被否定的那一次子句。
        if (子项->所用知识组.empty()) {
            const auto* 否定 = std::get_if<新内容算子>(&子项->内容);
            if (!否定 || 否定->种类 != 新内容算子种类::否定 || 否定->内容引用组.size() != 1
                || !子项->角色映射.empty() || !否定->角色组.empty() || !否定->共享角色映射.empty()
                || 否定->确认范围 || 否定->态度种类 || 否定->量化方式 || 否定->数量值域) return false;
            const auto 子号 = 否定->内容引用组.front();
            if (子号 == 父项.编号 || std::ranges::find(条件.内容引用组,子号) != 条件.内容引用组.end()) return false;
            子项 = std::ranges::find(网.内容项组,子号,&新关系出现::编号);
        }
        return 子项 != 网.内容项组.end() && 子项->所用知识组.size() == 1 && (子项->所用知识组.front() != 基础数据::稳定码{});
    });
}

struct 条件内联子项 final {
    const 新关系出现* 闭合;
    const 新关系出现* 内联;
    bool 内联为前件;
};

inline std::optional<条件内联子项> 读取条件内联子项(
    const 新关系实例树& 网, const 新关系出现& 父项) {
    if (!是双分支条件算子(父项) || !父项.角色映射.empty()) return {};
    const auto& 条件 = std::get<新内容算子>(父项.内容);
    if (!条件.角色组.empty() || !条件.共享角色映射.empty() || 条件.态度种类
        || 条件.确认范围 || 条件.量化方式 || 条件.数量值域) return {};
    const auto 读项 = [&](std::int64_t 编号) -> const 新关系出现* {
        const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        return 项 == 网.内容项组.end() || 编号 == 父项.编号 ? nullptr : &*项;
    };
    const auto* 前件 = 读项(条件.内容引用组.front());
    const auto* 后件 = 读项(条件.内容引用组.back());
    if (!前件 || !后件) return {};
    const auto 是闭合 = [](const 新关系出现& 项) {
        if (const auto* 槽 = std::get_if<新模板子含义槽>(&项.内容))
            return !槽->局部角色.empty() && 项.所用知识组.empty() && 项.角色映射.empty();
        return 项.所用知识组.size() == 1;
    };
    const bool 前件闭合 = 是闭合(*前件);
    if (前件闭合 == 是闭合(*后件)) return {};
    const auto* 内联 = 前件闭合 ? 后件 : 前件;
    if (!内联->所用知识组.empty()) return {};
    return 条件内联子项{前件闭合 ? 前件 : 后件,内联,!前件闭合};
}

struct 条件内联归类子项 final {
    const 新关系出现* 闭合;
    const 新关系出现* 类属;
    bool 类属为前件;
};

inline std::optional<条件内联归类子项> 读取条件内联归类(
    const 新关系实例树& 网, const 新关系出现& 父项) {
    const auto 子项 = 读取条件内联子项(网,父项);
    if (!子项 || !子项->内联->角色映射.empty()) return {};
    const auto* 闭合 = 子项->闭合;
    const auto* 静态 = std::get_if<新静态含义单元>(&子项->内联->内容);
    if (!静态 || 静态->时间 || 静态->范围 || !std::holds_alternative<新概念归属谓项>(静态->谓项))
        return {};
    const auto& 归类 = *静态;
    const auto& 概念 = std::get<新概念归属谓项>(归类.谓项).概念;
    if (const auto* 子句 = std::get_if<新模板子含义槽>(&闭合->内容)) {
        const auto* 主体 = std::get_if<新模板局部指称>(&归类.主体);
        const auto* 类属 = std::get_if<新模板局部指称>(&概念);
        if (!主体 || !类属 || 主体->局部角色.empty() || 类属->局部角色.empty()
            || 主体->局部角色 == 类属->局部角色 || 主体->局部角色 == 子句->局部角色
            || 类属->局部角色 == 子句->局部角色) return {};
    } else {
        const auto* 主体 = std::get_if<新绑定指称>(&归类.主体);
        const auto* 类属 = std::get_if<新绑定指称>(&概念);
        if (!主体 || !类属
            || 主体->类别 != 新指称类别::存在 || 类属->类别 != 新指称类别::概念
            || (主体->节点 == 基础数据::稳定码{}) || (类属->节点 == 基础数据::稳定码{}) || 主体->节点 == 类属->节点
            || (主体->范围概念 != 基础数据::稳定码{}) || (类属->范围概念 != 基础数据::稳定码{})) return {};
    }
    return 条件内联归类子项{闭合,子项->内联,子项->内联为前件};
}

inline std::optional<条件内联子项> 读取条件内联动作(
    const 新关系实例树& 网, const 新关系出现& 父项) {
    const auto 子项 = 读取条件内联子项(网,父项);
    if (!子项) return {};
    const auto* 动作 = 读取内联动作叶(*子项->内联,false);
    if (!动作 || std::holds_alternative<新模板局部指称>(*动作->主体)
        != std::holds_alternative<新模板子含义槽>(子项->闭合->内容)) return {};
    return 子项;
}

enum class 新认知类属内容种类 { 类属主张, 否定类属, 类属真值问 };

struct 新认知内嵌类属成员 final {
    const 新关系出现* 根;
    const 新关系出现* 态度项;
    const 新关系出现* 类属项;
    const 新表达指称* 持有者;
    const 新表达指称* 内层主体;
    const 新表达指称* 类属;
    新认知类属内容种类 内层形状;
    bool 外层否定;
    const 新关系出现* 引述项;
    const 新表达指称* 原说话者;
    std::optional<新态度种类> 态度;
};


struct 新知态内容成员 final {
    const 新关系出现* 根;
    const 新关系出现* 知道项;
    const 新关系出现* 内容项;
    const 新表达指称* 持有者;
    bool 外层否定;
};

inline const 新关系出现* 读取认知内容项(const 新关系实例树& 网,std::int64_t 编号) {
    const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    return 项 == 网.内容项组.end() || !项->角色映射.empty() ? nullptr : &*项;
}

inline const 新内容算子* 读取认知一元算子(const 新关系出现* 项) {
    const auto* 算子 = 项 ? std::get_if<新内容算子>(&项->内容) : nullptr;
    return 算子 && 算子->内容引用组.size() == 1 && 算子->共享角色映射.empty()
        && !算子->量化方式 && !算子->数量值域 ? 算子 : nullptr;
}

inline bool 是认知单内容否定(const 新内容算子& 算子) {
    return 算子.种类 == 新内容算子种类::否定 && 算子.角色组.empty()
        && !算子.态度种类 && !算子.确认范围;
}

inline std::optional<新知态内容成员> 读取知态内容(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述) return {};
    const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
    const auto* 知道项 = 根;
    const auto* 知道 = 读取认知一元算子(知道项);
    if (!知道) return {};
    const bool 外层否定 = 是认知单内容否定(*知道);
    if (外层否定) {
        知道项 = 读取认知内容项(网,知道->内容引用组.front());
        知道 = 读取认知一元算子(知道项);
    }
    if (!知道 || 知道->种类 != 新内容算子种类::态度 || 知道->态度种类 != 新态度种类::知道
        || 知道->确认范围 || 知道->角色组.size() != 1 || 知道->角色组.front().名称 != "持有者") return {};
    const auto* 内容 = 读取认知内容项(网,知道->内容引用组.front());
    if (!内容) return {};
    return 新知态内容成员{根,知道项,内容,&知道->角色组.front().指称,外层否定};
}

inline std::optional<新知态内容成员> 读取认知内嵌关系(const 新关系实例树& 网) {
    const auto 知态 = 读取知态内容(网);
    if (!知态 || 网.内容项组.size() != (知态->外层否定 ? 3u : 2u)
        || !std::holds_alternative<新定义关系实例>(知态->内容项->内容)) return {};
    return 知态;
}

inline std::optional<新认知内嵌类属成员> 读取类属内容链(
    const 新关系实例树& 网,const 新关系出现* 根,std::size_t 外层项数) {
    const auto* 当前=根;
    const auto* 层=读取认知一元算子(当前);
    if (!层) return {};
    const 新关系出现* 引述项{};
    const 新表达指称* 原说话者{};
    if (层->种类==新内容算子种类::引述) {
        if (层->态度种类 || 层->确认范围 || 层->角色组.size()!=1 || 层->角色组.front().名称!="原说话者") return {};
        引述项=当前;
        原说话者=&层->角色组.front().指称;
        当前=读取认知内容项(网,层->内容引用组.front());
        层=读取认知一元算子(当前);
    }
    // 否定只修饰其直接子项。引述内部的否定也可以直接作用于归类命题。
    const auto* 态度项=当前;
    const bool 否定=层 && 是认知单内容否定(*层);
    if (否定) {
        态度项=读取认知内容项(网,层->内容引用组.front());
        层=读取认知一元算子(态度项);
    }
    const 新表达指称* 持有者{};
    std::optional<新态度种类> 态度;
    if (层 && 层->种类==新内容算子种类::态度) {
        态度=层->态度种类;
        if ((态度!=新态度种类::知道 && 态度!=新态度种类::理解 && 态度!=新态度种类::期望)
            || 层->确认范围 || 层->角色组.size()!=1 || 层->角色组.front().名称!="持有者") return {};
        持有者=&层->角色组.front().指称;
        当前=读取认知内容项(网,层->内容引用组.front());
    } else {
        if (!引述项) return {};
        态度项=nullptr;
    }
    const bool 外层否定=否定 && 态度项;
    using 内容种类 = 新认知类属内容种类;
    auto 内层形状 = 内容种类::类属主张;
    const auto* 类属项 = 当前;
    if (const auto* 包装 = 读取认知一元算子(类属项)) {
        if (是认知单内容否定(*包装)) {
            内层形状 = 内容种类::否定类属;
        } else if ((态度==新态度种类::知道 || 态度==新态度种类::理解)
            && 包装->种类 == 新内容算子种类::态度 && 包装->态度种类 == 新态度种类::询问
            && 包装->确认范围 == 新确认范围::真值 && 包装->角色组.empty()) {
            内层形状 = 内容种类::类属真值问;
        } else {
            return {};
        }
        类属项 = 读取认知内容项(网,包装->内容引用组.front());
    }
    if (网.内容项组.size() != 外层项数 + 1u + (引述项 ? 1u : 0u) + (态度项 ? 1u : 0u) + (外层否定 ? 1u : 0u)
        + (内层形状 == 内容种类::类属主张 ? 0u : 1u)) return {};
    const auto* 静态 = 类属项 ? std::get_if<新静态含义单元>(&类属项->内容) : nullptr;
    const auto* 类属 = 静态 ? std::get_if<新概念归属谓项>(&静态->谓项) : nullptr;
    if (!类属 || 静态->时间 || 静态->范围) return {};
    return 新认知内嵌类属成员{根,态度项,类属项,持有者,&静态->主体,&类属->概念,
        内层形状,外层否定,引述项,原说话者,态度};
}

inline std::optional<新认知内嵌类属成员> 读取认知内嵌类属(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述) return {};
    return 读取类属内容链(网,读取认知内容项(网,网.根.value().内容引用),0);
}

// 外问只确认知态。持有者必须复用受询者，内部的询问不引入第二次对话。
inline std::optional<新认知内嵌类属成员> 读取真值问内知态(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::疑问) return {};
    const auto* 根=读取认知内容项(网,网.根.value().内容引用);
    const auto* 问=读取认知一元算子(根);
    if (!问 || 问->种类!=新内容算子种类::态度 || 问->态度种类!=新态度种类::询问
        || 问->确认范围!=新确认范围::真值 || 问->角色组.size()!=2) return {};
    const auto L=std::ranges::find(问->角色组,"受询者",&新含义具名角色::名称);
    if (L==问->角色组.end() || std::ranges::find(问->角色组,"询问者",&新含义具名角色::名称)==问->角色组.end()) return {};
    const auto 义=读取类属内容链(网,读取认知内容项(网,问->内容引用组.front()),1);
    if (!义 || 义->引述项 || 义->外层否定 || !义->持有者 || *义->持有者!=L->指称
        || (义->态度!=新态度种类::知道 && 义->态度!=新态度种类::理解)) return {};
    return 义;
}

// 只读祈使填项请求的物理形状；正式模板角色类别、关系定义及领域证据仍由各 owner 复核。
struct 新直接只读祈使取值形状 final {
    const 新关系出现* 根;
    const 新关系出现* 取值;
    const 新内容算子* 询问;
    const 新定义关系实例* 关系;
};

inline std::optional<新直接只读祈使取值形状> 读取直接只读祈使取值形状(
    const 新关系实例树& 网, bool 模板 = false) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::祈使
        || 网.内容项组.size()!=2) return {};
    const auto* 根=读取认知内容项(网,网.根.value().内容引用);
    const auto* 问=根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
    if (!问 || 问->种类!=新内容算子种类::态度 || 问->态度种类!=新态度种类::询问
        || 问->确认范围!=新确认范围::填项内容 || 问->内容引用组.size()!=1
        || 问->角色组.size()!=2 || !问->共享角色映射.empty()
        || 问->量化方式 || 问->数量值域 || !根->角色映射.empty()) return {};
    const auto* 叶=读取认知内容项(网,问->内容引用组.front());
    const auto* 关系=叶 ? std::get_if<新定义关系实例>(&叶->内容) : nullptr;
    if (!关系 || 叶==根 || (关系->定义 == 基础数据::稳定码{}) || !叶->角色映射.empty()) return {};
    const auto& 参数=关系->参数组;
    if (参数.size()!=3 || 参数[0].逻辑位置!=0 || 参数[1].逻辑位置!=1 || 参数[2].逻辑位置!=2)
        return {};
    const auto H=std::ranges::find(问->角色组,std::string_view{"询问者"},&新含义具名角色::名称);
    const auto L=std::ranges::find(问->角色组,std::string_view{"受询者"},&新含义具名角色::名称);
    if (H==问->角色组.end() || L==问->角色组.end()) return {};
    if (模板) {
        for (const auto& p : 参数) if ((p.待求单位 != 基础数据::稳定码{})) return {};
        const std::array 指称{&H->指称,&L->指称,&参数[0].取值,&参数[1].取值,&参数[2].取值};
        std::array<std::string_view,5> 已用{};
        for (std::size_t i=0;i<指称.size();++i) {
            const auto* 局部=std::get_if<新模板局部指称>(指称[i]);
            if (!局部 || 局部->局部角色.empty()
                || std::find(已用.begin(),已用.begin()+i,局部->局部角色)!=已用.begin()+i) return {};
            已用[i]=局部->局部角色;
        }
    } else {
        const auto 具体存在=[](const 新表达指称& 指称) {
            const auto* E=std::get_if<新绑定指称>(&指称);
            return E && E->类别==新指称类别::存在 && (E->节点 != 基础数据::稳定码{}) && (E->范围概念 == 基础数据::稳定码{});
        };
        if (!具体存在(H->指称) || !具体存在(L->指称)) return {};
        const auto 外参=读取特征取值外参(*关系);
        const auto* 待求=外参 ? std::get_if<新疑问代词实例>(&外参->值->取值) : nullptr;
        if (!待求 || 待求->局部指称编号<0 || 待求->询问内容!=根->编号 || 待求->类型取材步骤
            || 待求->待求类型概念!=外参->类型->节点 || (外参->值->待求单位 == 基础数据::稳定码{})) return {};
    }
    return 新直接只读祈使取值形状{根,叶,问,关系};
}

// 只核直接关系的描述请求。具体网没有领域实参，不能沿此形状读取事实或执行方法。
// 角色类别、外参及待求位置另由正式结构和关系所有者核对。
inline bool 是只读关系描述请求(const 新关系实例树& 网,bool 模板) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::祈使
        || 网.内容项组.size()!=2) return false;
    const auto* 根=读取认知内容项(网,网.根.value().内容引用);
    const auto* 问=根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
    if (!问 || 问->种类!=新内容算子种类::态度 || 问->态度种类!=新态度种类::询问
        || (问->确认范围!=新确认范围::真值 && 问->确认范围!=新确认范围::填项内容)
        || 问->内容引用组.size()!=1 || 问->角色组.size()!=2 || 问->角色组[0].名称!="询问者"
        || 问->角色组[1].名称!="受询者" || !问->共享角色映射.empty() || !根->角色映射.empty()
        || 问->量化方式 || 问->数量值域) return false;
    const auto* 叶=读取认知内容项(网,问->内容引用组.front());
    const auto* 关系=叶 ? std::get_if<新定义关系实例>(&叶->内容) : nullptr;
    if (!关系 || (关系->定义 == 基础数据::稳定码{}) || !叶->角色映射.empty() || 关系->参数组.empty()) return false;
    std::set<std::string_view> 槽;
    const auto 新槽=[&](const 新表达指称& v) {
        const auto* s=std::get_if<新模板局部指称>(&v);
        return s && !s->局部角色.empty() && 槽.insert(s->局部角色).second;
    };
    for (const auto& r:问->角色组) {
        if (模板) { if (!新槽(r.指称)) return false; }
        else {
            const auto* e=std::get_if<新绑定指称>(&r.指称);
            if (!e || e->类别!=新指称类别::存在 || (e->节点 == 基础数据::稳定码{}) || (e->范围概念 != 基础数据::稳定码{})) return false;
        }
    }
    std::size_t 待求=0;
    for (const auto& p:关系->参数组) {
        if ((p.待求单位 != 基础数据::稳定码{})) return false;
        if (模板) { if (!新槽(p.取值)) return false; }
        else if (const auto* q=std::get_if<新疑问代词实例>(&p.取值)) {
            if (q->询问内容!=根->编号 || (q->待求类型概念 == 基础数据::稳定码{}) || q->类型取材步骤) return false;
            ++待求;
        } else {
            const auto* d=std::get_if<新名称描述指称>(&p.取值);
            if (!d || d->名称.empty() || d->描述内容) return false;
        }
    }
    return 模板 || 待求==(问->确认范围==新确认范围::真值 ? 0u : 1u);
}

// 数据结构自身的不变式，header-only，供模板预检与具体实例共用；不读写owner。
inline void 核验关系实例树结构(const 新关系实例树& 网,bool 模板=false) {
    const auto 要求=[](bool 条件){if(!条件)throw std::logic_error("关系实例树结构不合法");};
    要求(网.根.has_value());
    要求(网.根.value().表达用途>=新表达用途::陈述&&网.根.value().表达用途<=新表达用途::招呼);
    if(网.身份)要求((*网.身份 != 基础数据::稳定码{}));if(网.所属语言场景)要求((*网.所属语言场景 != 基础数据::稳定码{}));
    std::map<std::int64_t,const 新关系出现*> 项;
    for(const auto& i:网.内容项组)要求(i.编号>=0&&项.emplace(i.编号,&i).second);
    要求(项.contains(网.根.value().内容引用));
    const auto 根项=网.根.value().内容引用;
    要求((网.根.value().表达用途==新表达用途::招呼)==std::holds_alternative<新招呼含义单元>(项.at(根项)->内容));
    const auto* 根算子=std::get_if<新内容算子>(&项.at(根项)->内容);
    const bool 陈述目标=网.根.value().表达用途==新表达用途::陈述
        && 根算子 && 根算子->种类==新内容算子种类::态度
        && (根算子->态度种类==新态度种类::需要 || 根算子->态度种类==新态度种类::期望)
        && 根算子->内容引用组.size()==1;
    std::map<std::int64_t,int> 路径;
    std::vector<std::int64_t> 查询作用域;
    std::map<std::pair<std::int64_t,std::int64_t>,新疑问代词实例> 待求声明;
    std::vector<新限域变量> 量化变量组;
    std::optional<std::int64_t> 认知内容作用域;
    const auto 内容可达=[&](std::int64_t 根, std::int64_t 目标) {
        std::vector<std::int64_t> 待查{根};
        std::set<std::int64_t> 已查;
        while (!待查.empty()) {
            const auto 编号=待查.back();
            待查.pop_back();
            if (编号==目标) return true;
            if (!已查.insert(编号).second) continue;
            const auto& 内容=项.at(编号)->内容;
            if (const auto* 算子=std::get_if<新内容算子>(&内容))
                待查.insert(待查.end(),算子->内容引用组.begin(),算子->内容引用组.end());
            else if (const auto* 篇章=std::get_if<新篇章组合>(&内容))
                待查.insert(待查.end(),篇章->有序子项组.begin(),篇章->有序子项组.end());
        }
        return false;
    };
    const auto 取共享角色=[&](const 新共享角色端点& 端点) -> const 新表达指称* {
        const auto it=项.find(端点.内容编号);
        if (it==项.end() || 端点.局部角色.empty()
            || 端点.局部角色==状态变化特征类型模板槽 || 端点.局部角色==动作概念模板槽) return nullptr;
        const auto& 角色组=it->second->角色映射;
        const auto 角色=std::ranges::find(角色组,端点.局部角色,&新含义具名角色::名称);
        if (角色==角色组.end() || std::ranges::count(角色组,端点.局部角色,&新含义具名角色::名称)!=1)
            return nullptr;
        return &角色->指称;
    };
    std::function<void(std::int64_t,bool,bool)> 检查;
    std::function<void(const 新表达指称&,bool)> 指称;
    指称=[&](const 新表达指称& v,bool 询问){std::visit([&](const auto& x){
        using T=std::decay_t<decltype(x)>;
        if constexpr(std::is_same_v<T,新绑定指称>){
            要求((x.节点 != 基础数据::稳定码{})&&x.类别>=新指称类别::存在&&x.类别<=新指称类别::正式信息);
            if(x.类别==新指称类别::正式信息)要求((x.范围概念 != 基础数据::稳定码{}));
        }
        else if constexpr(std::is_same_v<T,新指代实例引用>){
            要求(x.节点.has_value()!=x.局部指称编号.has_value());
            if(x.节点)要求((*x.节点 != 基础数据::稳定码{}));else 要求(*x.局部指称编号>=0);
        }
        else if constexpr(std::is_same_v<T,新疑问代词实例>){
            要求(x.局部指称编号>=0 && std::find(查询作用域.begin(),查询作用域.end(),x.询问内容)!=查询作用域.end());
            if(模板)要求(x.类型取材步骤.has_value());
            else 要求((x.待求类型概念 != 基础数据::稳定码{}) && !x.类型取材步骤);
            const auto [已有,插入]=待求声明.try_emplace(std::pair{x.询问内容,x.局部指称编号},x);
            要求(插入 || 已有->second==x);
        }
        else if constexpr(std::is_same_v<T,新限域变量>)
            要求(std::ranges::find(量化变量组,x)!=量化变量组.end());
        else if constexpr(std::is_same_v<T,新规则角色变量>)要求(模板);
        else if constexpr(std::is_same_v<T,新模板局部指称>)要求(模板 && !x.局部角色.empty());
        else if constexpr(std::is_same_v<T,新名称描述指称>){要求(!x.名称.empty()||x.描述内容);if(x.描述内容)检查(*x.描述内容,询问,false);}
        else if constexpr(std::is_same_v<T,新匿名表达对象>)要求(x.局部指称编号>=0&&(x.范围概念 != 基础数据::稳定码{}));
        else if constexpr(std::is_same_v<T,新类型化表达值>)要求((x.类型 != 基础数据::稳定码{}));
    },v);};
    const auto 值=[&](const 新表达特征值& v,bool q){std::visit([&](const auto& x){
        using T=std::decay_t<decltype(x)>;
        if constexpr(std::is_same_v<T,新表达指称>)指称(x,q);
        else if constexpr(std::is_same_v<T,新类型化表达值>)要求((x.类型 != 基础数据::稳定码{}));
        else if constexpr(std::is_same_v<T,新表达概念条件>)要求((x.概念 != 基础数据::稳定码{}));
        else if constexpr(std::is_same_v<T,新表达值域>)要求((x.值域概念 != 基础数据::稳定码{}));
    },v);};
    检查=[&](std::int64_t id,bool 询问,bool 直接认知内容){
        要求(项.contains(id)&&路径[id]!=1);路径[id]=1;
        const auto& i=*项.at(id);
        const auto 动作槽 = 查找动作概念模板槽(i.角色映射);
        if (动作槽 != i.角色映射.end()) {
            const auto* 事件 = std::get_if<新事件含义单元>(&i.内容);
            要求(模板 && 事件 && 事件->动作发生 && (事件->动作发生->动作概念 == 基础数据::稳定码{})
                && std::holds_alternative<新模板局部指称>(动作槽->指称)
                && std::ranges::count(i.角色映射,动作槽->名称,&新含义具名角色::名称) == 1);
        }
        const auto 类型槽 = 查找状态变化特征类型模板槽(i.角色映射);
        if (类型槽 != i.角色映射.end()) {
            const auto* 事件 = std::get_if<新事件含义单元>(&i.内容);
            要求(模板 && 事件 && 事件->状态变化 && (事件->状态变化->特征类型 == 基础数据::稳定码{})
                && std::holds_alternative<新模板局部指称>(类型槽->指称)
                && std::ranges::count(i.角色映射,类型槽->名称,&新含义具名角色::名称) == 1);
        }
        for(const auto& r:i.角色映射)指称(r.指称,询问);
        std::visit([&](const auto& x){using T=std::decay_t<decltype(x)>;
            if constexpr(std::is_same_v<T,新静态含义单元>){
                指称(x.主体,询问);if(x.时间)指称(*x.时间,询问);if(x.范围)指称(*x.范围,询问);
                std::visit([&](const auto& p){using P=std::decay_t<decltype(p)>;
                    if constexpr(std::is_same_v<P,新特征值谓项>){
                        指称(p.特征类型,询问);值(p.值,询问);
                        if(p.统一关系){
                            要求((p.统一关系->定义 != 基础数据::稳定码{}));
                            const auto* 指称值=std::get_if<新表达指称>(&p.值);
                            const auto* 待求=指称值 ? std::get_if<新疑问代词实例>(指称值) : nullptr;
                            const bool 认知填项=认知内容作用域 && 待求 && 待求->询问内容==*认知内容作用域;
                            if(询问 || 认知填项)要求(模板 || (p.统一关系->单位 != 基础数据::稳定码{}));
                            else {
                                要求(认知内容作用域 || (陈述目标 && 根算子->内容引用组.front()==id));
                                const auto* 绑定值=std::get_if<新类型化表达值>(&p.值);
                                const bool 明确未知=指称值 && std::holds_alternative<新明确未知>(*指称值);
                                要求(明确未知 || (绑定值 && std::holds_alternative<std::int64_t>(绑定值->准确值)
                                    && (绑定值->单位 != 基础数据::稳定码{}) && 绑定值->单位==p.统一关系->单位));
                            }
                        }
                    }
                    else if constexpr(std::is_same_v<P,新概念归属谓项>)指称(p.概念,询问);
                    else 指称(p.另一指称,询问);
                },x.谓项);
            } else if constexpr(std::is_same_v<T,新内容算子>){
                要求(x.种类>=新内容算子种类::否定&&x.种类<=新内容算子种类::量化);
                const bool q=x.种类==新内容算子种类::态度&&x.态度种类==新态度种类::询问;
                const bool 认知=x.态度种类==新态度种类::知道 || x.态度种类==新态度种类::理解;
                要求(!认知 || x.种类==新内容算子种类::态度);
                要求(!q || (id==根项 ? (网.根.value().表达用途==新表达用途::疑问
                    || 读取直接只读祈使取值形状(网,模板).has_value() || 是只读关系描述请求(网,模板)) : 认知内容作用域.has_value()));
                const bool 量化=x.种类==新内容算子种类::量化;
                要求(x.种类==新内容算子种类::条件 || x.共享角色映射.empty());
                std::set<std::string> 角色;
                for(const auto& r:x.角色组) {
                    要求(角色.insert(r.名称).second);
                    if (!(量化 && r.名称=="变量")) 指称(r.指称,询问||q);
                }
                const auto 有角色=[&](const char* n){要求(角色.contains(n));};
                // 最小需求含义“持有者需要目标存在”（R120/R121用户裁决2026-11-12）：需要态度不带内容项、
                // 直接以“目标存在”角色给出目标，目标特征类型、形式与值均未知。
                const bool 目标存在需要=x.种类==新内容算子种类::态度&&x.态度种类==新态度种类::需要
                    &&x.内容引用组.empty()&&角色.contains("目标存在");
                const bool 单项选择 = q && x.确认范围 == 新确认范围::单项选择;
                if (单项选择) {
                    const std::set<std::int64_t> 选项(x.内容引用组.begin(),x.内容引用组.end());
                    要求(选项.size() >= 2 && 选项.size() == x.内容引用组.size());
                } else if(x.种类==新内容算子种类::条件)要求(x.内容引用组.size()==2);
                else if(!目标存在需要 && x.种类==新内容算子种类::态度
                    && x.态度种类==新态度种类::需要 && x.内容引用组.empty()) {
                    // 开放问只在直接填项作用域内允许“需要”的内容本身待求。
                    要求(询问 && 根算子 && 根算子->态度种类==新态度种类::询问
                        && 根算子->确认范围==新确认范围::填项内容
                        && 根算子->内容引用组==std::vector<std::int64_t>{id}
                        && 网.内容项组.size()==2 && 角色.size()==2 && 角色.contains("目标内容")
                        && 角色.contains("持有者") && !x.确认范围);
                    for (const auto& r:x.角色组) {
                        if (模板) 要求(std::holds_alternative<新模板局部指称>(r.指称));
                        else if (r.名称=="目标内容") {
                            const auto* v=std::get_if<新疑问代词实例>(&r.指称);
                            要求(v && v->询问内容==根项 && !v->类型取材步骤);
                        } else {
                            const auto* h=std::get_if<新绑定指称>(&r.指称);
                            要求(h && h->类别==新指称类别::存在);
                        }
                    }
                } else if(!目标存在需要)要求(x.内容引用组.size()==1);
                if(x.种类==新内容算子种类::引述)有角色("原说话者");
                if(x.种类==新内容算子种类::态度){
                    要求(x.态度种类.has_value()&&*x.态度种类>=新态度种类::需要&&*x.态度种类<=新态度种类::假设);
                    if(q){
                        // 认知直接引用的真值疑问可只表达被认知的命题范围。
                        const bool 内嵌真值 = 直接认知内容 && x.确认范围==新确认范围::真值 && 角色.empty();
                        if (!内嵌真值) {
                            有角色("询问者");
                            有角色("受询者");
                        }
                        要求(x.确认范围==新确认范围::真值 || x.确认范围==新确认范围::填项内容 || 单项选择);
                        if (单项选择) 要求(角色.size()==2);
                    }
                    else if(认知 || x.态度种类==新态度种类::假设) {
                        有角色(认知 ? "持有者" : "提出者");
                        要求(角色.size()==1 && !x.确认范围 && x.共享角色映射.empty()
                            && !x.量化方式 && !x.数量值域);
                        const auto& 持有者=x.角色组.front().指称;
                        if (const auto* 绑定=std::get_if<新绑定指称>(&持有者))
                            要求(绑定->类别==新指称类别::存在);
                        else 要求((认知 || 模板) && (std::holds_alternative<新规则角色变量>(持有者)
                            || std::holds_alternative<新模板局部指称>(持有者)
                            || std::holds_alternative<新指代实例引用>(持有者)
                            || std::holds_alternative<新疑问代词实例>(持有者)));
                        if (网.根.value().表达用途==新表达用途::疑问)
                            要求(根算子 && 根算子->种类==新内容算子种类::态度
                                && 根算子->态度种类==新态度种类::询问);
                    }
                    else if(x.态度种类==新态度种类::需要||x.态度种类==新态度种类::期望)有角色("持有者");
                    else {有角色("提出者");有角色("受请求者");}
                }
                if (量化) {
                    要求(x.量化方式 && *x.量化方式>=新量化方式::全称 && *x.量化方式<=新量化方式::任指);
                    有角色("变量");有角色("限制域");
                    const auto& 声明=std::ranges::find(x.角色组,std::string{"变量"},&新含义具名角色::名称)->指称;
                    const auto& 范围=std::ranges::find(x.角色组,std::string{"限制域"},&新含义具名角色::名称)->指称;
                    const auto* 变量=std::get_if<新限域变量>(&声明);
                    const auto* 概念=std::get_if<新绑定指称>(&范围);
                    // R146 关系域只指本次谓词投影。类型不能代替限制域，原问与读据由回答发表口核对。
                    要求(变量 && 变量->绑定算子==id && 变量->局部编号>=0 && ((变量->限域概念 != 基础数据::稳定码{})
                        || (模板 && std::holds_alternative<新模板局部指称>(范围))));
                    if (概念 && 概念->类别==新指称类别::关系) {
                        要求(!模板 && 概念->范围概念==变量->限域概念 && !x.数量值域
                            && x.量化方式==新量化方式::存在 && x.角色组.size()==2
                            && x.内容引用组.size()==1 && 项.contains(x.内容引用组.front()));
                        const auto* 谓词=std::get_if<新定义关系实例>(&项.at(x.内容引用组.front())->内容);
                        要求(谓词 && 谓词->定义==概念->节点);
                        std::size_t 待求数=0;
                        for (const auto& p:谓词->参数组) {
                            if (const auto* v=std::get_if<新限域变量>(&p.取值)) {
                                要求(*v==*变量);
                                ++待求数;
                            } else 要求(std::holds_alternative<新绑定指称>(p.取值)
                                || std::holds_alternative<新类型化表达值>(p.取值));
                        }
                        要求(待求数==1);
                    } else 要求((概念 && 概念->类别==新指称类别::概念 && 概念->节点==变量->限域概念)
                        || (模板 && std::holds_alternative<新模板局部指称>(范围)));
                    if (x.数量值域) 要求((x.数量值域->概念 != 基础数据::稳定码{}));
                    if (角色.contains("数量")) {
                        const auto& 数=std::ranges::find(x.角色组,std::string{"数量"},&新含义具名角色::名称)->指称;
                        要求(!x.数量值域 && x.角色组.size()==3);
                        if (模板) 要求(std::holds_alternative<新模板局部指称>(数));
                        else {
                            const auto* v=std::get_if<新类型化表达值>(&数);
                            const auto* n=v ? std::get_if<std::int64_t>(&v->准确值) : nullptr;
                            要求(n && *n>=0 && (v->单位 != 基础数据::稳定码{}) && (*n || x.量化方式!=新量化方式::存在));
                        }
                    }
                    // 单一谓词引用同时确定局部绑定范围。
                    量化变量组.push_back(*变量);
                    检查(x.内容引用组.front(),询问,false);
                    量化变量组.pop_back();
                } else if(认知) {
                    // 已显式指向子项的待求实例只在认知内容内绑定。实际询问仍由外层询问算子产生。
                    const auto 子项=x.内容引用组.front();
                    要求(项.contains(子项));
                    const auto 原认知内容=std::exchange(认知内容作用域,子项);
                    auto 外部查询=std::exchange(查询作用域,std::vector<std::int64_t>{子项});
                    auto 外部量化=std::exchange(量化变量组,{});
                    检查(子项,false,true);
                    量化变量组=std::move(外部量化);
                    查询作用域=std::move(外部查询);
                    认知内容作用域=原认知内容;
                } else {
                    if(q)查询作用域.push_back(id);
                    for(auto c:x.内容引用组)检查(c,询问||q,false);
                    if(q)查询作用域.pop_back();
                }
                std::set<新共享角色端点> 已绑定目标;
                for (const auto& 映射:x.共享角色映射) {
                    const auto 前=x.内容引用组[0],后=x.内容引用组[1];
                    const auto* 源=取共享角色(映射.源角色);
                    const auto* 目标=取共享角色(映射.目标角色);
                    要求(源 && 目标 && *源==*目标 && 已绑定目标.insert(映射.目标角色).second
                        && 内容可达(前,映射.源角色.内容编号) && !内容可达(后,映射.源角色.内容编号)
                        && 内容可达(后,映射.目标角色.内容编号) && !内容可达(前,映射.目标角色.内容编号));
                }
            } else if constexpr(std::is_same_v<T,新定义关系实例>){
                要求((x.定义 != 基础数据::稳定码{}) && !x.参数组.empty());
                std::int64_t 上一位=-1;
                for (const auto& 参数:x.参数组) {
                    要求(参数.逻辑位置>上一位);
                    上一位=参数.逻辑位置;
                    const auto& 材料=参数.取值;
                    const auto* 引用=std::get_if<新绑定指称>(&材料);
                    const auto* 数值=std::get_if<新类型化表达值>(&材料);
                    const bool 待求=std::holds_alternative<新疑问代词实例>(材料);
                    要求((引用 && (引用->类别==新指称类别::存在 || 引用->类别==新指称类别::特征
                        || 引用->类别==新指称类别::特征类型
                        || (引用->类别==新指称类别::概念 && 读取实例归类关系外参(x).has_value())))
                        || (数值 && std::holds_alternative<std::int64_t>(数值->准确值) && (数值->单位 != 基础数据::稳定码{}))
                        || 待求 || std::holds_alternative<新明确未知>(材料)
                        || std::holds_alternative<新名称描述指称>(材料)
                        || std::holds_alternative<新限域变量>(材料)
                        || (模板 && (std::holds_alternative<新模板局部指称>(材料)
                            || std::holds_alternative<新规则角色变量>(材料))));
                    要求((参数.待求单位 == 基础数据::稳定码{}) || 待求
                        || (模板 && std::holds_alternative<新模板局部指称>(材料)));
                    指称(材料,询问);
                }
            } else if constexpr(std::is_same_v<T,新篇章组合>){
                要求(x.种类>=新篇章组合种类::文本顺序&&x.种类<=新篇章组合种类::说明&&x.有序子项组.size()>=2);
                if(x.种类>=新篇章组合种类::转折)要求(x.有序子项组.size()==2);
                for(auto c:x.有序子项组)检查(c,询问,false);
            } else if constexpr(std::is_same_v<T,新事件含义单元>){
                要求(x.动作发生||x.状态变化||x.关联主张);
                if (x.动作发生) {
                    const auto& 动作 = *x.动作发生;
                    要求((动作.动作概念 != 基础数据::稳定码{}) || 动作槽 != i.角色映射.end());
                    要求(动作.方式 == 新动作表达方式::尝试 || 动作.方式 == 新动作表达方式::完成);
                    if (动作.主体) 指称(*动作.主体,询问);
                    for (const auto& 角色 : 动作.对象角色组) 指称(角色.指称,询问);
                }
                if (x.状态变化) {
                    const auto& s = *x.状态变化;
                    指称(s.对象,询问);
                    要求((s.特征类型 != 基础数据::稳定码{}) || 类型槽 != i.角色映射.end());
                    if (s.前值) 值(*s.前值,询问);
                    if (s.后值或方向) 值(*s.后值或方向,询问);
                    if (s.时间) 指称(*s.时间,询问);
                }
                if (x.关联主张) {
                    const auto& 主张 = *x.关联主张;
                    const auto 动作项 = 项.find(主张.动作发生引用);
                    const auto 变化项 = 项.find(主张.状态变化引用);
                    要求(动作项 != 项.end() && 变化项 != 项.end());
                    const auto* 动作事件 = std::get_if<新事件含义单元>(&动作项->second->内容);
                    const auto* 变化事件 = std::get_if<新事件含义单元>(&变化项->second->内容);
                    要求(动作事件 && 动作事件->动作发生);
                    要求(变化事件 && 变化事件->状态变化);
                    检查(主张.动作发生引用, 询问,false);
                    检查(主张.状态变化引用, 询问,false);
                }
            } else if constexpr(std::is_same_v<T,新原始语言材料引用>){
                要求(!模板&&直接认知内容&&(x.范围节点 != 基础数据::稳定码{})&&i.角色映射.empty());
            } else if constexpr(std::is_same_v<T,新模板原文槽>){
                要求(模板 && 直接认知内容 && !x.局部角色.empty()
                    && i.角色映射.empty() && i.原文范围组.empty());
            } else if constexpr(std::is_same_v<T,新模板子含义槽>){
                要求(模板 && id!=根项 && !x.局部角色.empty()
                    && i.角色映射.empty() && i.原文范围组.empty());
            } else if constexpr(std::is_same_v<T,新当前无法履行服务>){
                要求(id==根项 && 网.根.value().表达用途==新表达用途::陈述
                    && i.角色映射.size()==2 && i.角色映射[0].名称=="主体" && i.角色映射[1].名称=="目标内容");
                if(!模板){
                    const auto* a=std::get_if<新绑定指称>(&i.角色映射[0].指称);
                    const auto* d=std::get_if<新绑定指称>(&i.角色映射[1].指称);
                    要求(a && a->类别==新指称类别::存在 && d && d->类别==新指称类别::正式信息);
                }
            } else if constexpr(std::is_same_v<T,新招呼含义单元>){
                要求(id==根项&&x.种类>=新招呼种类::发起&&x.种类<=新招呼种类::结束&&i.角色映射.empty());
            } else {
                要求((x.目标语言场景 != 基础数据::稳定码{})&&(x.种类==新跨场景引用种类::回应||x.种类==新跨场景引用种类::引用));
                std::visit([&](const auto& target){using V=std::decay_t<decltype(target)>;
                    if constexpr(std::is_same_v<V,基础数据::稳定码>)要求((target != 基础数据::稳定码{}));else 要求(target>=0);
                },x.目标项或指代实例);
            }
        },i.内容);
        路径[id]=2;
    };
    检查(网.根.value().内容引用,false,false);
    for(const auto& [id,i]:项){(void)i;要求(路径[id]==2);}
}

// 首批三个静态签名的取材算子；知识保存签名，不保存代码或字段反射路径。
// 存在根概念：读取存在根概念作为目标栏问题待求目标存在的内容范围。
enum class 新组织取材算子 : std::uint8_t { 绑定角色=1, 需求字段内容状态, 需求字段值域概念, 存在根概念, 正式字段内容状态=5, 正式字段值域概念=6 };
struct 新组织取材步骤 final {
    std::int64_t 编号=0; 新组织取材算子 算子=新组织取材算子::绑定角色;
    新组织绑定角色 输出角色=新组织绑定角色::需求D;
    friend bool operator==(const 新组织取材步骤&,const 新组织取材步骤&)=default;
};
struct 新表达需求类型 final {
    新表达用途 用途=新表达用途::疑问;
    // 组织知识语义分类，独立于表达对象变体序号。6 已退役，7 为外部服务结果，8 为名称方向询问。
    std::int64_t 对象种类=0;
    friend bool operator==(const 新表达需求类型&,const 新表达需求类型&)=default;
};
enum class 新组织缺材处理 : std::uint8_t { 必需不足=1, 可选略去, 明确表达未知 };
struct 新句型取材对应 final {
    std::string 局部角色;
    新组织绑定角色 来源{};
    friend bool operator==(const 新句型取材对应&,const 新句型取材对应&)=default;
};
struct 新表达组织知识定义 final {
    // 同语种零槽形式按登记次序成文，理解核全部完整形式。
    std::vector<std::string> 零槽文面;
    新表达需求类型 适用类型;
    std::vector<新组织取材算子> 适用条件组;
    std::vector<新组织取材步骤> 取材步骤组;
    新关系实例树 句型展开;
    新组织缺材处理 缺材处理=新组织缺材处理::必需不足;
    struct 关系字段条件 final {
        基础数据::稳定码 字段, 定义;
        friend bool operator==(const 关系字段条件&,const 关系字段条件&)=default;
    };
    std::optional<关系字段条件> 关系字段;
    std::vector<新句型取材对应> 取材对应;
    friend bool operator==(const 新表达组织知识定义&,const 新表达组织知识定义&)=default;
};
struct 新表达组织知识信息 final {
    基础数据::稳定码 节点{}; 新表达组织知识定义 定义;
    std::vector<基础数据::必要前提> 完整保护;
    基础数据::稳定码 目标句型{};
};
enum class 新表达结构组织状态 : std::uint8_t { 已组织=1, 缺组织知识, 多规则待选, 缺材, 前提已变化, 范围未支持, 条件不成立 };
struct 新表达取材材料 final {
    std::int64_t 步骤编号=0; 新组织绑定角色 角色=新组织绑定角色::需求D; 新绑定指称 值;
    friend bool operator==(const 新表达取材材料&,const 新表达取材材料&)=default;
};
struct 新表达结构组织结果 final {
    新表达结构组织状态 状态=新表达结构组织状态::缺组织知识;
    新关系实例树 关系实例树; 基础数据::稳定码 所用组织知识节点{};
    std::vector<新表达取材材料> 取材材料组;
    std::vector<基础数据::必要前提> 完整保护;
    bool 采用范围未决=false;
    基础数据::稳定码 目标句型{};
};

struct 新表达组织知识候选 final {
    std::vector<新表达组织知识信息> 候选组;
    std::vector<基础数据::必要前提> 完整保护;
};
struct 新出站正式被询定位 final {
    基础数据::稳定码 信息节点{}, 特征类型{};
    friend bool operator==(const 新出站正式被询定位&,const 新出站正式被询定位&)=default;
};
struct 新出站整数所求规格 final {
    基础数据::稳定码 目标存在, 特征类型, 单位, 待完善字段, 规范来源;
    std::int64_t 下界=0, 上界=0;
    // 非空表示开放模式；成员为概念所有者不可变节点的正式引用。
    std::vector<基础数据::稳定码> 已知成员版本{};
    std::optional<基础数据::稳定码> 场景需求来源{};
    friend bool operator==(const 新出站整数所求规格&,const 新出站整数所求规格&)=default;
};
struct 新出站具体表达信息 final {
    基础数据::稳定码 节点{},场景{},所用组织知识{},来源{}; 新关系实例树 关系实例树; std::string 候选话语原文;
    std::optional<新出站正式被询定位> 正式被询定位;
    std::optional<新出站整数所求规格> 整数所求;
    std::optional<基础数据::稳定码> 所用回答句式{};
};
// CONV-INPUT 最小切片：出站具体表达中对某受话者就需求D某字段的填项询问（按登记顺序）。
struct 新出站字段询问 final {
    基础数据::稳定码 出站节点{},需求D{},字段特征类型{};
};
} // namespace 海中鱼巣
