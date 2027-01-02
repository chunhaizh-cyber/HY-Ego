#include "字段询问.语言服务.h"
#include "../核心/日志系统.h"
#include "方向称名.语言服务.h"
#include "方向询问.语言服务.h"
#include "表达.基础语言.h"
#include "表达.组织.h"
#include "转换.语言场景共同.h"
#include "新_外设世界树类.h"
#include "../领域/接收认知来源.数据.h"
#include "../领域/语言.方向称名.h"
#include "../领域/语言含义图.数据.h"
#include "../领域/新_需求类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_存在类.h"
#include "../领域/新_词类.h"
#include "../领域/关系概念类.h"
#include "../领域/关系处理服务.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string_view>

namespace 海中鱼巣 {
namespace {
using 组织状态 = 新表达结构组织状态;
using 文字状态 = 新字段询问文字状态;
using 角色 = 新语言知识参数角色;
using 组成 = 新语言表达组成种类;
using 模式材料 = std::map<角色, std::string_view>;

bool 合并保护(std::vector<基础联合节点快照>& 当前,
    std::span<const 基础联合节点快照> 附加 = {}) {
    std::map<稳定编码, 基础联合节点快照> 唯一;
    const auto 合并 = [&](const auto& 组) {
        for (const auto& 项 : 组) {
            const auto [位置, 新增] = 唯一.try_emplace(项.结构.节点.编码, 项);
            const auto& 已有 = 位置->second;
            if (!新增 && (已有.结构.字段组 != 项.结构.字段组
                || 已有.入向外部关系组 != 项.入向外部关系组
                || 已有.出向外部关系组 != 项.出向外部关系组
                || 已有.入向字段组 != 项.入向字段组)) return false;
        }
        return true;
    };
    if (!合并(当前) || !合并(附加)) return false;
    当前.clear();
    for (auto& [编码, 项] : 唯一) 当前.push_back(std::move(项));
    return true;
}

// 原提问所有者要求一句完整问话。引文保留源句正文，去掉它自己的末尾句号。
std::optional<std::string_view> 可引用单句(const std::string& 原文) {
    if (!新_语言类::严格UTF8字节串有效(原文)) return {};
    std::string_view 文面 = 原文;
    if (文面.ends_with("。")) 文面.remove_suffix(std::string_view("。").size());
    if (文面.empty() || 文面.find_first_of("\r\n.?!\"") != std::string_view::npos) return {};
    for (const auto* 边界 : {"。", "？", "！", "“", "”"})
        if (文面.find(边界) != std::string_view::npos) return {};
    return 文面;
}
std::uint64_t 标量长度(std::string_view 文字) {
    return static_cast<std::uint64_t>(std::ranges::count_if(文字,
        [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; }));
}

struct 期望取值结构 final {
    std::int64_t 询问根;
    const 新内容算子* 询问;
    const 新内容算子* 期望;
    const 新定义关系实例* 取值;
};

std::optional<期望取值结构> 读期望取值结构(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.内容项组.size() != 3
        || 网.根.value().表达用途 != 新表达用途::疑问) return {};
    const auto 内容 = [&](std::int64_t 编号) -> const 新关系出现* {
        const auto 项 = std::ranges::find(网.内容项组, 编号, &新关系出现::编号);
        return 项 == 网.内容项组.end() || !项->角色映射.empty() ? nullptr : &*项;
    };
    const auto 态度 = [&](std::int64_t 编号, 新态度种类 种类) -> const 新内容算子* {
        const auto* 项 = 内容(编号);
        const auto* 算子 = 项 ? std::get_if<新内容算子>(&项->内容) : nullptr;
        return 算子 && 算子->种类 == 新内容算子种类::态度 && 算子->态度种类 == 种类
            && 算子->内容引用组.size() == 1 && 算子->共享角色映射.empty() ? 算子 : nullptr;
    };
    const auto 根 = 网.根.value().内容引用;
    const auto* 问 = 态度(根, 新态度种类::询问);
    if (!问 || 问->确认范围 != 新确认范围::填项内容 || 问->角色组.size() != 2) return {};
    const auto* 期望 = 态度(问->内容引用组.front(), 新态度种类::期望);
    if (!期望 || 期望->角色组.size() != 1 || 期望->确认范围) return {};
    const auto* 项 = 内容(期望->内容引用组.front());
    const auto* 关系 = 项 ? std::get_if<新定义关系实例>(&项->内容) : nullptr;
    if (!关系) return {};
    return 期望取值结构{根, 问, 期望, 关系};
}

const 新表达指称* 读具名角色(const 新内容算子& 算子, std::string_view 名称) {
    const auto 项 = std::ranges::find(算子.角色组, 名称, &新含义具名角色::名称);
    return 项 == 算子.角色组.end() ? nullptr : &项->指称;
}

bool 是期望取值模板(const 新语言结构概念定义& 定义, 稳定编码 取值身份) {
    if (!定义.句型展开) return false;
    const auto 结构 = 读期望取值结构(*定义.句型展开);
    if (!结构 || 结构->取值->定义 != 取值身份) return false;
    const auto 核角色 = [&](const 新表达指称* 指称, 角色 参数,
        新语言知识角色种类 种类, 新语言知识角色类别 类别) {
        const auto* 局部 = 指称 ? std::get_if<新模板局部指称>(指称) : nullptr;
        if (!局部) return false;
        const auto 项 = std::ranges::find(定义.含义角色组, 局部->局部角色, &新语言结构含义角色::局部编号);
        return 项 != 定义.含义角色组.end() && 项->参数角色 == 参数 && 项->种类 == 种类
            && 项->允许类别组 == std::vector{类别};
    };
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const auto* 询问者 = 读具名角色(*结构->询问, "询问者");
    const auto* 受询者 = 读具名角色(*结构->询问, "受询者");
    const auto* 持有者 = 读具名角色(*结构->期望, "持有者");
    if (!核角色(询问者, 角色::询求者, K::领域对象引用, C::存在)
        || !核角色(受询者, 角色::受询者, K::领域对象引用, C::存在)
        || !持有者 || *持有者 != *受询者) return false;
    const auto& 参数 = 结构->取值->参数组;
    return 参数.size() == 3 && 参数[0].逻辑位置 == 0 && 参数[1].逻辑位置 == 1 && 参数[2].逻辑位置 == 2
        && 核角色(&参数[0].取值, 角色::主体, K::领域对象引用, C::存在)
        && 核角色(&参数[1].取值, 角色::特征类型, K::特征类型引用, C::I64标量特征类型)
        && 核角色(&参数[2].取值, 角色::特征值, K::查询变量, C::查询特征值);
}

struct 填项模式 final {
    稳定编码 节点, 结构;
    新语言表达模式信息 正式;
    std::map<std::string, 角色> 槽角色;
    std::optional<新语言结构概念定义> 期望模板;
    std::vector<基础联合节点快照> 保护;
};
struct 填项模式读取 final {
    文字状态 状态 = 文字状态::缺知识;
    std::vector<填项模式> 模式组;
    std::vector<基础联合节点快照> 完整保护;
};
填项模式读取 读填项模式(稳定编码 语种, const 新_语言类& 语言, const 新_词类& 词,
    bool 期望取值 = false) {
    std::optional<稳定编码> 取值身份;
    if (期望取值) {
        const auto 取值 = 关系概念类{}.读取首批特征取值身份();
        using R = 统一关系状态;
        if (取值.状态 == R::资源失败) throw std::bad_alloc{};
        if (取值.状态 == R::前提已变化) return {文字状态::前提已变化};
        if (取值.状态 == R::定义未登记) return {};
        if (取值.状态 != R::已读取 || !取值.身份)
            throw std::logic_error("expected value relation identity unavailable");
        取值身份 = 取值.身份;
    }
    填项模式读取 结果;
    const auto 模式组 = 语言.枚举全部表达模式(语种,词,true,&结果.完整保护);
    if (模式组.状态 == 新语言知识状态::额度不足 || 模式组.状态 == 新语言知识状态::工程未完成)
        throw std::bad_alloc{};
    if (模式组.状态 == 新语言知识状态::读取漂移) return {文字状态::前提已变化};
    if (模式组.状态 == 新语言知识状态::未找到) return {};
    if (模式组.状态 != 新语言知识状态::已完成)
        throw std::logic_error("field question expression modes not completely read");
    for (const auto& 模式 : 模式组.信息组) {
        const auto 结构 = 语言.获取结构概念(模式.结构概念节点);
        if (结构.状态 == 新语言知识状态::读取漂移) return {文字状态::前提已变化};
        if (结构.状态 != 新语言知识状态::已完成 || !结构.信息)
            throw std::logic_error("field question mode structure unavailable");
        const auto& 定义 = 结构.信息->定义;
        if (定义.细目 != 新语言结构目的细目::填项问 || 模式.定义.实现知识节点) continue;
        if (期望取值 ? !是期望取值模板(定义, *取值身份)
            : !定义.句型展开 || !定义.有句型子项() || 定义.固定特征类型.值) continue;
        const auto 有角色 = [&](角色 参数, 新语言知识角色种类 种类, 新语言知识角色类别 类别) {
            return std::ranges::any_of(定义.含义角色组, [&](const auto& 项) {
                return 项.参数角色 == 参数 && 项.种类 == 种类
                    && 项.允许类别组 == std::vector{类别};
            });
        };
        using K = 新语言知识角色种类;
        using C = 新语言知识角色类别;
        if (!期望取值 && (!有角色(角色::特征值, K::查询变量, C::查询特征值)
            || !有角色(角色::主体, K::领域对象引用, C::正式信息节点)
            || !有角色(角色::特征类型, K::特征类型引用, C::正式特征类型))) continue;
        填项模式 项{模式.节点, 模式.结构概念节点, 模式};
        for (const auto& 映射 : 模式.定义.映射组) {
            const auto 语义 = std::ranges::find(定义.含义角色组, 映射.含义角色局部编号,
                &新语言结构含义角色::局部编号);
            if (语义 == 定义.含义角色组.end()) throw std::logic_error("field question mode mapping is not closed");
            项.槽角色.emplace(映射.槽位字母, 语义->参数角色);
        }
        const auto 文面角色 = [&](角色 r) {
            return std::ranges::count_if(项.槽角色, [r](const auto& 槽) { return 槽.second == r; }) == 1;
        };
        if (!文面角色(角色::主体) || !文面角色(角色::特征类型)
            || 项.槽角色.size()!=(期望取值 ? 3u : 2u)) continue;
        if (期望取值) {
            if (!文面角色(角色::特征值)) continue;
            const auto 查询词位 = std::ranges::count_if(模式.定义.组成项组,[&](const auto& 组成项) {
                return 组成项.种类==组成::词条约束槽位 && !组成项.词面.empty()
                    && 项.槽角色.at(组成项.槽位字母)==角色::特征值;
            });
            if (查询词位>1) return {文字状态::多义};
            if (!查询词位) continue;
            const auto 正式=语言.获取表达模式(模式.节点,词);
            if (正式.状态==新语言知识状态::读取漂移) return {文字状态::前提已变化};
            if (正式.状态==新语言知识状态::额度不足 || 正式.状态==新语言知识状态::工程未完成)
                throw std::bad_alloc{};
            if (正式.状态!=新语言知识状态::已完成 || !正式.信息 || 正式.完整保护.empty()
                || 结构.完整保护.empty()) throw std::logic_error("formal query word pattern protection unavailable");
            if (正式.信息->定义!=模式.定义 || 正式.信息->结构概念节点!=模式.结构概念节点)
                return {文字状态::前提已变化};
            项.正式=*正式.信息;
            项.期望模板=定义;
            项.保护=正式.完整保护;
            if (!合并保护(项.保护,结构.完整保护)) return {文字状态::前提已变化};
        }
        结果.模式组.push_back(std::move(项));
    }
    if (!结果.模式组.empty()) 结果.状态 = 文字状态::已生成且唯一回读;
    return 结果;
}

std::vector<模式材料> 解析完整模式(std::string_view 正文, const 填项模式& 模式) {
    const auto 匹配 = 匹配正式表达模式(正文, 模式.正式);
    if (匹配.状态 == 表达模式匹配状态::额度不足) throw std::bad_alloc{};
    std::vector<模式材料> 结果;
    for (const auto& 候选 : 匹配.候选组) {
        模式材料 角色材料;
        bool 完备 = true;
        for (const auto& [槽, 字面] : 候选.材料) {
            const auto [位置, 新增] = 角色材料.try_emplace(模式.槽角色.at(槽), 字面);
            if ((!新增 && 位置->second != 字面) || 字面.empty()) { 完备 = false; break; }
        }
        if (完备) 结果.push_back(std::move(角色材料));
    }
    return 结果;
}

std::string 按模式成文(const 填项模式& 模式, const 模式材料& 材料) {
    表达槽取材 槽材料;
    for (const auto& [槽, 语义] : 模式.槽角色) 槽材料.emplace(槽, 材料.at(语义));
    const auto 正文 = 按正式表达模式成文(模式.正式, 槽材料);
    if (!正文) throw std::logic_error("field expression slot material is invalid");
    return *正文;
}


struct 期望取值问题 final {
    稳定编码 询问者, 受询者, 持有者, 对象, 类型, 关系, 单位;
    friend bool operator==(const 期望取值问题&, const 期望取值问题&) = default;
};

std::optional<期望取值问题> 读期望取值问题(const 新关系实例树& 网) {
    const auto 结构 = 读期望取值结构(网);
    if (!结构) return {};
    const auto 角色节点 = [](const 新内容算子& 算子, std::string_view 名称) {
        const auto* 项 = 读具名角色(算子, 名称);
        const auto* 指称 = 项 ? std::get_if<新绑定指称>(项) : nullptr;
        return 指称 && 指称->类别 == 新指称类别::存在 && !有效(指称->范围概念) ? 指称->节点 : 稳定编码{};
    };
    const auto 参数 = 读取特征取值外参(*结构->取值);
    if (!参数 || !有效(参数->值->待求单位)) return {};
    const auto* 待求 = std::get_if<新疑问代词实例>(&参数->值->取值);
    if (!待求 || 待求->待求类型概念 != 参数->类型->节点 || 待求->询问内容 != 结构->询问根) return {};
    const auto 询问者 = 角色节点(*结构->询问, "询问者");
    const auto 受询者 = 角色节点(*结构->询问, "受询者");
    const auto 持有者 = 角色节点(*结构->期望, "持有者");
    if (!有效(询问者) || !有效(受询者) || !有效(持有者)) return {};
    return 期望取值问题{询问者, 受询者, 持有者, 参数->对象->节点, 参数->类型->节点,
        结构->取值->定义, 参数->值->待求单位};
}

struct 原问引用 final {
    新外设消息信息 消息;
    新需求治理信息 需求;
    新接收统一含义 含义;
    std::vector<基础联合节点快照> 保护;
};
std::optional<原问引用> 读同源需求(const 新外设消息信息& 消息, 稳定编码 语种,
    const 新_外设世界树类& 外设, const 新_需求类& 需求, const 新_语言类& 语言,
    const 新_特征类& 特征,const 新接收认知来源键* 已采用范围=nullptr) {
    const auto 键=已采用范围 ? *已采用范围 : 新接收认知来源键{消息.消息节点,0,标量长度(消息.UTF8正文),{}};
    if (键.接收消息节点!=消息.消息节点 || 键.原文起点>=键.原文终点
        || 键.原文终点>标量长度(消息.UTF8正文)) return {};
    const auto 含义 = 语言.读取接收需求含义(键);
    using H = 新语言含义采用状态;
    if (含义.状态 == H::资源失败) throw std::bad_alloc{};
    if ((含义.状态 != H::已采用 && 含义.状态 != H::精确重复) || !含义.信息
        || 含义.完整保护.empty() || 含义.信息->来源 != 键 || 含义.信息->语言 != 语种) return {};
    const 新接收认知来源 来源{键, 含义.信息->节点};
    const auto D = 需求.查询接收认知来源需求(来源, 语言, 特征);
    if (D.状态 == 新需求操作状态::资源失败) throw std::bad_alloc{};
    if (D.状态 != 新需求操作状态::已找到 || !D.信息 || D.完整保护.empty()
        || D.信息->首次接收认知来源 != 来源 || !D.信息->已知目标) return {};
    const auto M = 外设.读取消息保护(消息.消息节点);
    if (M.状态 == 新外设事实状态::资源失败) throw std::bad_alloc{};
    if (M.状态 != 新外设事实状态::已完成 || !M.消息 || M.完整保护.empty()
        || M.消息->来源 != 消息.来源 || M.消息->UTF8正文 != 消息.UTF8正文
        || M.消息->场景节点 != 消息.场景节点 || M.消息->窗口节点 != 消息.窗口节点) return {};
    auto 保护 = D.完整保护;
    if (!合并保护(保护, 含义.完整保护) || !合并保护(保护, M.完整保护)) return {};
    return 原问引用{*M.消息, *D.信息, *含义.信息, std::move(保护)};
}


std::vector<正式选择模式> 读正式选择模式(稳定编码 语种,const 新_语言类& 语言,const 新_词类& 词,
    std::vector<基础联合节点快照>& 保护,bool& 漂移,bool 填项=false,稳定编码 句型={}) {
    using K=新语言知识状态;
    std::vector<基础联合节点快照> 全集;
    const auto 列表=语言.枚举全部表达模式(语种,词,true,&全集,
        填项 ? 新语言结构目的细目::填项问 : 新语言结构目的细目::选择问);
    const auto 核=[&](K 状态) {
        if (状态==K::额度不足 || 状态==K::工程未完成) throw std::bad_alloc{};
        if (状态==K::读取漂移) {漂移=true;return false;}
        if (状态==K::未找到) return false;
        if (状态!=K::已完成) throw std::logic_error("formal choice knowledge unreadable");
        return true;
    };
    if (!核(列表.状态)) return {};
    if(!合并保护(保护,全集)){漂移=true;return {};}
    std::vector<正式选择模式> 结果;
    std::map<稳定编码,新语言结构概念结果> 句型组;
    for (const auto& 文面:列表.信息组) {
        if(有效(句型) && 文面.结构概念节点!=句型) continue;
        auto [pos,first]=句型组.try_emplace(文面.结构概念节点);
        if (first) pos->second=语言.获取结构概念(文面.结构概念节点);
        const auto& 结构=pos->second;
        if (!核(结构.状态)) return {};
        if (!结构.信息) throw std::logic_error("formal choice structure missing");
        const auto& 定义=结构.信息->定义;
        if (!定义.句型展开) continue;
        if (填项) {
            if (定义.细目!=新语言结构目的细目::填项问 || !定义.有句型子项() || !有效(定义.固定特征类型)) continue;
        } else if (定义.细目!=新语言结构目的细目::选择问) continue;
        const auto& 网=*定义.句型展开;
        const auto 根=std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
        const auto* 算子=根==网.内容项组.end() ? nullptr : std::get_if<新内容算子>(&根->内容);
        if (!算子 || (算子->确认范围!=(填项 ? 新确认范围::填项内容 : 新确认范围::单项选择))) continue;
        const auto 模式=语言.获取表达模式(文面.节点,词);
        if (!核(模式.状态)) return {};
        if (!模式.信息 || 模式.完整保护.empty() || 结构.完整保护.empty())
            throw std::logic_error("formal choice knowledge protection missing");
        if (模式.信息->结构概念节点!=文面.结构概念节点 || 模式.信息->定义!=文面.定义
            || !合并保护(保护,模式.完整保护) || !合并保护(保护,结构.完整保护)) {
            漂移=true;return {};
        }
        结果.push_back({*模式.信息,定义});
    }
    return 结果;
}

std::vector<正式含义模式视图> 取选择模式视图(const std::vector<正式选择模式>& 模式组) {
    std::vector<正式含义模式视图> 结果;
    for (const auto& 项:模式组) 结果.push_back({项.文面,*项.结构.句型展开,项.结构.含义角色组});
    return 结果;
}

std::optional<新需求变化方向> 读方向选项(
    const 新内容算子& 期望,const 新关系出现& 内容,稳定编码 持有者,稳定编码 对象,稳定编码 类型) {
    if (期望.角色组.size()!=1 || 期望.角色组.front().名称!="持有者") return {};
    const auto* 角色=std::get_if<新绑定指称>(&期望.角色组.front().指称);
    if (!角色 || 角色->类别!=新指称类别::存在 || 角色->节点!=持有者) return {};

    const auto* 事件=std::get_if<新事件含义单元>(&内容.内容);
    if (!事件 || !事件->状态变化 || 事件->动作发生 || 事件->关联主张) return {};
    const auto& 状态=*事件->状态变化;
    const auto* 主体=std::get_if<新绑定指称>(&状态.对象);
    if (!主体 || 主体->类别!=新指称类别::存在 || 主体->节点!=对象 || 状态.特征类型!=类型
        || 状态.前值 || 状态.时间 || !状态.后值或方向) return {};
    const auto* 方向=std::get_if<新表达方向>(&*状态.后值或方向);
    if (!方向) return {};
    switch (*方向) {
    case 新表达方向::增加: return 新需求变化方向::增加;
    case 新表达方向::减少: return 新需求变化方向::减少;
    }
    return {};
}

// 选项成员由正式子含义决定，编号仅用于引用原问中的对应选项。
std::vector<新提问单选绑定> 取期望字段选项(const 新关系实例树& 网,稳定编码 值域,
    std::optional<稳定编码> 取值关系,稳定编码 持有者,稳定编码 对象,稳定编码 类型,
    const 新正式字段询问目标* 主动单选=nullptr) {
    if (网.根.has_value()==false) return {};
    const auto 找=[&](std::int64_t 编号)->const 新关系出现* {
        const auto 项=std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        return 项==网.内容项组.end() ? nullptr : &*项;
    };
    const auto* 根=找(网.根.value().内容引用);
    const auto* 问=根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
    if (!问 || 问->确认范围!=新确认范围::单项选择 || 问->内容引用组.size()!=2) return {};
    const auto 角色节点 = [](const 新内容算子& 算子, std::string_view 名称) {
        const auto* 项 = 读具名角色(算子, 名称);
        const auto* 指称 = 项 ? std::get_if<新绑定指称>(项) : nullptr;
        return 指称 && 指称->类别 == 新指称类别::存在 && !有效(指称->范围概念) ? 指称->节点 : 稳定编码{};
    };
    if (主动单选 && (角色节点(*问,"询问者")!=主动单选->说话者
        || 角色节点(*问,"受询者")!=主动单选->受询者)) return {};
    std::vector<新提问单选绑定> 选项;
    std::set<std::int64_t> 已对应;
    for (const auto 编号:问->内容引用组) {
        const auto* 子=找(编号);
        const auto* 期望=子 ? std::get_if<新内容算子>(&子->内容) : nullptr;
        if (!期望 || 期望->态度种类!=新态度种类::期望 || 期望->内容引用组.size()!=1) return {};
        if (主动单选 && (期望->角色组.size()!=1 || 角色节点(*期望,"持有者")!=持有者)) return {};
        const auto* 内容=找(期望->内容引用组.front());
        if (!内容) return {};
        std::optional<std::int64_t> 成员;
        if (!取值关系) {
            if (const auto 方向=读方向选项(*期望,*内容,持有者,对象,类型))
                成员=static_cast<std::int64_t>(*方向);
        } else if (const auto* 关系=std::get_if<新定义关系实例>(&内容->内容);关系 && 关系->定义==*取值关系) {
            const auto 外参=读取特征取值外参(*关系);
            if (外参 && (!主动单选 || (外参->对象->节点==对象 && 外参->类型->节点==类型))
                && std::holds_alternative<新明确未知>(外参->值->取值))
                成员=static_cast<std::int64_t>(新需求目标形式::值);
        } else if (const auto* 事件=std::get_if<新事件含义单元>(&内容->内容);事件 && 事件->状态变化) {
            const auto& 状态=*事件->状态变化;
            const auto* 主体=std::get_if<新绑定指称>(&状态.对象);
            if (主动单选 && (事件->动作发生 || 事件->关联主张 || !主体 || 主体->类别!=新指称类别::存在
                || 主体->节点!=对象 || 状态.特征类型!=类型)) return {};
            if (!状态.前值 && !状态.后值或方向 && !状态.时间)
                成员=static_cast<std::int64_t>(新需求目标形式::变化方向);
        }
        if (!成员 || !已对应.insert(*成员).second) return {};
        选项.push_back({编号,{值域,{},*成员}});
    }
    return 选项;
}
} // namespace

void 登记枚举字段询问表达模式(新_语言类& 语言, 新_词类& 词, 稳定编码 语种) {
    登记方向称名表达模式(语言, 词, 语种);
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    constexpr auto 前引 = "关于您说的“";
    const std::string 版本 = "统一关系正式字段填项-v1";
    if (!词.建立或取得词条({语种, 严格UTF8字节精确规范化合同节点, 前引, {}}).词条节点)
        throw std::logic_error("expected value quote prefix unavailable");
    constexpr auto 期望问词 = "，您希望达到多少？";
    if (!词.建立或取得词条({语种, 严格UTF8字节精确规范化合同节点, 期望问词, {}}).词条节点)
        throw std::logic_error("expected value question wording unavailable");
    const 新语言结构概念定义 期望结构{"SC-引述期望特征取值问", 新语言结构信息种类::特征值,
        新语言结构目的细目::填项问, 新语言知识含义操作::信息请求,
        {{"H", K::子含义引用, 角色::被询内容, {C::子含义}},
         {"V", K::查询变量, 角色::特征值, {C::查询特征值}, true}}};
    const auto 期望登记 = 语言.建立或取得结构概念(期望结构, 版本);
    if (期望登记.状态 != 新语言知识状态::已完成 || !期望登记.信息)
        throw std::logic_error("expected value question structure unavailable");
    新语言表达模式定义 期望模式;
    期望模式.模式标识 = "期望特征取值.同窗引述";
    期望模式.槽位表 = {{"H"}};
    期望模式.组成项组 = {{组成::固定词面, 前引, {}}, {组成::模式槽位, {}, "H"},
        {组成::固定词面, "”", {}}, {组成::固定词面, 期望问词, {}}};
    期望模式.映射组 = {{"H", "H"}};
    if (!词.建立或取得词条({语种, 严格UTF8字节精确规范化合同节点, "”", {}}).词条节点)
        throw std::logic_error("expected value quote delimiter unavailable");
    const auto 期望结果 = 语言.建立或取得表达模式(语种, 期望登记.信息->节点, 期望模式, 版本, 词);
    if (期望结果.状态 != 新语言知识状态::已完成 || !期望结果.信息)
        throw std::logic_error("expected value question expression mode unavailable");
}

namespace {
bool 是需求原问模式(const 新语言结构概念定义& d,const 新语言表达模式信息& m,bool 开放) {
    using K=新语言知识角色种类;
    using C=新语言知识角色类别;
    if (d.种类!=新语言结构信息种类::需求 || d.细目!=新语言结构目的细目::填项问
        || !d.句型展开 || d.含义角色组.size()!=(开放 ? 4u : 5u) || m.定义.实现知识节点
        || m.定义.映射组.size()!=(开放 ? 2u : 3u)) return false;
    const auto 核=[&](const 新表达指称* 指称,角色 r,K k,C c,bool 可省=false) {
        const auto* v=std::get_if<新模板局部指称>(指称);
        if (!v) return false;
        const auto 声明=std::ranges::find(d.含义角色组,v->局部角色,&新语言结构含义角色::局部编号);
        if (声明==d.含义角色组.end() || 声明->种类!=k || 声明->参数角色!=r
            || 声明->可选!=可省 || 声明->允许类别组!=std::vector{c}) return false;
        const auto 映射=std::ranges::find(m.定义.映射组,v->局部角色,&新语言槽位含义映射::含义角色局部编号);
        if (可省) return 映射==m.定义.映射组.end();
        if (映射==m.定义.映射组.end()) return false;
        const auto 种类=k==K::查询变量 ? 组成::词条约束槽位 : 组成::模式槽位;
        return std::ranges::count_if(m.定义.组成项组,[&](const auto& x) {
            return x.种类==种类 && x.槽位字母==映射->槽位字母;
        })==1 && std::ranges::any_of(m.可执行语法,[&](const auto& 规则) {
            const auto* t=std::get_if<新语法角色出现数约束>(&规则);
            return t && t->局部角色==v->局部角色 && t->最少==1 && t->最多==1;
        });
    };
    if (开放) {
        const auto r=读服务需求问位置(*d.句型展开);
        return r && 核(r->询问者,角色::询求者,K::领域对象引用,C::存在,true)
            && 核(r->受询者,角色::受询者,K::领域对象引用,C::存在,true)
            && 核(r->主体,角色::主体,K::领域对象引用,C::存在)
            && 核(r->内容,角色::目标内容,K::查询变量,C::正式信息节点);
    }
    const auto p=读双栏位置(*d.句型展开);
    return p && 核(p->询问者,角色::询求者,K::领域对象引用,C::存在,true)
        && 核(p->受询者,角色::受询者,K::领域对象引用,C::存在,true)
        && 核(p->主体,角色::主体,K::领域对象引用,C::存在)
        && 核(p->对象,角色::目标存在,K::查询变量,C::查询存在)
        && 核(p->类型,角色::特征类型,K::查询变量,C::正式特征类型);
}
} // namespace

字段询问语言服务::字段询问语言服务(新_语言类& 语言,新_词类& 词,
    概念_名称关系类& 名称,概念_存在类& 存在概念,const 概念_特征类& 特征概念,
    const 新_存在类& 存在,const 新_自然语言世界树类& 语言世界,const 新_特征类& 特征,
    const 新_需求类* 需求,const 新_外设世界树类* 外设) noexcept
    :语言_(语言),词_(词),名称_(名称),存在概念_(存在概念),特征概念_(特征概念),存在_(存在),
     语言世界_(语言世界),特征_(特征),需求_(需求),外设_(外设) {
    登记方向名称参数知识(语言, 词, 名称, 存在概念);
}

新表达结构组织结果 字段询问语言服务::组织字段询问(
    const 新正式字段询问目标& 目标,const 正式信息参数读取结果& D,const 正式信息参数读取结果& Q) const {
    return 组织具体表达结构(从字段询问目标形成表达需求(目标),语言_,D,Q,特征概念_,存在_,特征_);
}

新字段询问文字结果 字段询问语言服务::生成名称方向询问(const 正式表达需求& e) const {
    auto 组织=组织名称方向询问(e);
    if (const auto* n=std::get_if<正式表达名称方向>(&e.表达对象); n && n->开放询问())
        (void)记录运行日志(L"表达任务",L"句型组织",L"M="+std::to_wstring(n->原消息.值)
            +L" 状态="+std::to_wstring(int(组织.状态))+L" 组织="+std::to_wstring(组织.所用组织知识节点.值)
            +L" 取材="+std::to_wstring(组织.取材材料组.size()));
    switch (组织.状态) {
    case 组织状态::已组织: break;
    case 组织状态::前提已变化: return {文字状态::前提已变化};
    case 组织状态::缺组织知识: return {文字状态::缺知识};
    case 组织状态::多规则待选: return {文字状态::多义};
    case 组织状态::缺材: return {文字状态::缺指称};
    default: return {文字状态::范围未支持};
    }
    const auto 语种=e.成文参数.语言节点;
    // 本次成文与正文独读共享同一份受保护的全候选。独读不传目标句型。
    std::optional<std::vector<正式选择模式>> 全部;
    std::vector<基础联合节点快照> 全集保护;
    bool 首次填项=false;
    return 方向询问成文(e,std::move(组织),{语言_,词_,名称_,存在概念_,特征概念_,特征_,语言世界_,
        [&](auto& 保护,bool& 漂移,稳定编码 id,bool 填项) -> std::vector<正式选择模式> {
            if (!全部 || 填项!=首次填项) {
                全集保护.clear();
                首次填项=填项;
                全部=读正式选择模式(语种,语言_,词_,全集保护,漂移,填项);
            }
            if (漂移 || !合并保护(保护,全集保护)) { 漂移=true; return {}; }
            if (!有效(id)) return *全部;
            std::vector<正式选择模式> 命中;
            for (const auto& x:*全部) if (x.文面.结构概念节点==id) 命中.push_back(x);
            return 命中;
        }});
}

新表达结构组织结果 字段询问语言服务::组织名称方向询问(const 正式表达需求& e) const {
    using S=新表达结构组织状态;
    using A=新接收指代调用状态;
    using U=新语言含义采用状态;
    using N=概念名称关系查询状态;
    using P=正式结构操作状态;
    using R=新组织绑定角色;
    using C=新指称类别;
    if (!新_语言类::核名称方向表达定义(e)) return {S::范围未支持};
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    const auto 读=语言_.读取正式消息角色(x.原消息,新外设消息方向::接收);
    if (读.状态==A::资源失败) throw std::bad_alloc{};
    if (读.状态==A::前提已变化 || 读.状态==A::引用失效) return {S::前提已变化};
    if (读.状态==A::未找到 || 读.状态==A::材料未就绪) return {S::缺材};
    if (读.状态!=A::已完成 || !读.信息) throw std::logic_error("direction question roles unavailable");
    const auto& r=*读.信息;
    const auto& m=r.消息;
    if (!r.事实 || !有效(*r.事实) || r.内部交互场景!=x.内部场景
        || r.说话者!=e.受话者.节点 || r.受话者!=e.说话者.节点
        || m.消息节点!=x.原消息 || m.来源.方向!=新外设消息方向::接收
        || m.窗口节点!=e.成文参数.交互窗口 || m.场景节点!=e.成文参数.交互作用域)
        return {S::条件不成立};
    if (!新_语言类::严格UTF8字节串有效(m.UTF8正文)) throw std::logic_error("invalid direction question source");
    const 新接收认知来源键 键{x.原消息,0,标量长度(m.UTF8正文),{}};
    const auto 组织填项=[&](稳定编码 FT,稳定编码 对象,const auto& 范围,const auto& 来源保护)->新表达结构组织结果 {
        if (范围.状态==P::前提已变化) return {S::前提已变化};
        if (范围.状态!=P::已读取 || !范围.信息) return {S::缺材};
        const auto 知识=语言_.查询适用表达组织知识({e.表达用途,9});
        const 组织角色绑定 绑定{{R::说话者,e.说话者},{R::受话者,e.受话者},
            {R::正式信息,{C::正式信息,对象,范围.信息->节点}},{R::字段特征类型,{C::特征类型,FT}}};
        新表达结构组织结果 out{S::缺组织知识};
        for (const auto& k:知识.候选组) {
            auto 候选=按已取角色组织含义(k,绑定);
            const bool 同问=核名称填项原问(候选.关系实例树,e);
            (void)记录运行日志(L"表达任务",L"组织知识与需求核同",
                L"组织="+std::to_wstring(k.节点.值)+L" FT="+std::to_wstring(FT.值)
                +L" 状态="+std::to_wstring(int(候选.状态))+L" 同问="+std::to_wstring(同问));
            if (候选.状态!=S::已组织) return 候选;
            if (!同问) continue;
            if (out.状态==S::已组织) return {S::多规则待选};
            out=std::move(候选);
        }
        if (out.状态!=S::已组织) return out;
        if (!合并保护(out.完整保护,来源保护)
            || !合并保护(out.完整保护,知识.完整保护)) return {S::前提已变化};
        if (!核名称填项原问(out.关系实例树,e)) throw std::logic_error("invalid word question projection");
        if constexpr (requires { 范围.完整保护组; }) {
            if (!合并保护(out.完整保护,范围.完整保护组)) return {S::前提已变化};
        }
        return out;
    };
    if (x.求句义()) {
        const auto slot=特征概念_.读取先天特征类型槽(先天特征类型槽::本次句式);
        if (slot.状态==特征概念规则状态::资源失败) throw std::bad_alloc{};
        if (slot.状态==特征概念规则状态::前提已变化) return {S::前提已变化};
        if (slot.类型根!=x.方向类型) return {S::条件不成立};
        auto ref=语言_.读取句式原话(x.采用含义,r);
        if (ref.状态==新语言分界工程状态::资源失败) throw std::bad_alloc{};
        if (!ref.信息 || !合并保护(ref.信息->保护,slot.完整保护组)) return {S::前提已变化};
        return 组织填项(x.方向类型,x.采用含义,存在概念_.读取语言分界材料身份范围概念(),ref.信息->保护);
    }
    const auto u=x.用词序() ? 语言_.读取名称学习词序(键,r,x.采用含义,e.成文参数.语言节点) : 语言_.读取正式接收统一含义(键);
    if (u.状态==U::资源失败) throw std::bad_alloc{};
    if (u.状态==U::前提已变化) return {S::前提已变化};
    if (x.用词序()) {
        auto 词序保护=u.完整保护;
        const auto 挂接=词_.读取已装配名称挂接类型();
        if (!u.词序 || u.词序节点!=x.采用含义
            || std::ranges::count_if(u.词序->词段组,[&](const auto& p){return p.词条==x.词条;})!=1
            || !挂接 || (!x.限本次 && *挂接!=x.方向类型)) return {S::条件不成立};
        if (x.限本次) {
            const auto slot=特征概念_.读取先天特征类型槽(先天特征类型槽::本次词义);
            if (slot.状态==特征概念规则状态::资源失败) throw std::bad_alloc{};
            if (slot.状态==特征概念规则状态::前提已变化) return {S::前提已变化};
            if (slot.类型根!=x.方向类型) return {S::条件不成立};
            const auto 集=语言_.读取单次词义候选(u.词序->前置来源,x.采用含义,词_,名称_,存在概念_);
            using B=新语言分界工程状态;
            if (集.状态==B::资源失败) throw std::bad_alloc{};
            if (集.状态==B::前提已变化) return {S::前提已变化};
            if (!集.信息 || 集.信息->词条!=x.词条) return {S::缺材};
            if (!合并保护(词序保护,slot.完整保护组) || !合并保护(词序保护,集.信息->保护)) return {S::前提已变化};
            // 是否能公开列举只决定提问形式，不改变本次所求和适用范围。
            const auto 范围=存在概念_.读取词条身份范围概念保护();
            if (集.信息->候选.size()>=2 && !std::ranges::all_of(集.信息->候选,&新语境义项::有区别依据))
                return 组织填项(x.方向类型,x.词条,范围,词序保护);
            if (范围.状态==P::依赖未就绪) return {S::缺材};
            if (范围.状态==P::前提已变化) return {S::前提已变化};
            if (范围.状态!=P::已读取 || !范围.信息) return {S::缺材};
            const auto& 行=集.信息->候选;
            if (行.size()<2) return {S::条件不成立};
            const auto 知识=语言_.查询适用表达组织知识({新表达用途::疑问,10});
            const auto 个数=[&](const auto& def) {
                return def.定义.句型展开.内容项组.size()==行.size()+1;
            };
            const auto k=std::ranges::find_if(知识.候选组,个数);
            if (k==知识.候选组.end()) return {S::缺组织知识};
            if (std::ranges::count_if(知识.候选组,个数)!=1) return {S::多规则待选};
            const auto 结构=语言_.获取结构概念(k->目标句型);
            using Z=新语言知识状态;
            if (结构.状态==Z::额度不足 || 结构.状态==Z::工程未完成) throw std::bad_alloc{};
            if (结构.状态==Z::读取漂移 || !合并保护(词序保护,结构.完整保护)) return {S::前提已变化};
            if (结构.状态!=Z::已完成 || !结构.信息) throw std::logic_error("missing question pattern");
            const auto& sc=结构.信息->定义;
            if (sc.固定特征类型!=x.方向类型 || k->定义!=名称取材(sc)) return {S::条件不成立};
            using J=新语言知识角色类别;
            using PRole=新语言知识参数角色;
            正式模板角色取材组 材料;
            std::size_t j=0;
            for (const auto& r:sc.含义角色组) {
                const auto 取=[&](J 类别,新绑定指称 值){
                    材料.emplace(r.局部编号,正式强类型角色取材{类别,值});
                };
                switch (r.参数角色) {
                case PRole::询求者: 取(J::存在,e.说话者); break;
                case PRole::受询者: 取(J::存在,e.受话者); break;
                case PRole::主体: 取(J::正式信息节点,{C::正式信息,x.词条,范围.信息->节点}); break;
                case PRole::归类概念:
                    if (j>=行.size()) return {S::条件不成立};
                    取(J::存在概念,{C::概念,行[j++].概念}); break;
                default: return {S::范围未支持};
                }
            }
            if (j!=行.size()) return {S::条件不成立};
            auto 网=实例化表达关系实例树(k->定义.句型展开,{},{},{sc.含义角色组,材料,{}});
            if (!网 || 取名称选择项(*网,e).size()!=行.size()) return {S::条件不成立};
            新表达结构组织结果 out{S::已组织,std::move(*网),k->节点};
            out.目标句型=k->目标句型;
            if (!合并保护(out.完整保护,词序保护) || !合并保护(out.完整保护,范围.完整保护组)
                || !合并保护(out.完整保护,知识.完整保护)) return {S::前提已变化};
            return out;
        }
        return 组织填项(*挂接,x.词条,存在概念_.读取词条身份范围概念保护(),词序保护);
    }
    if (u.状态==U::未找到) return {S::缺材};
    if (u.状态!=U::已采用 || !u.信息) return {S::条件不成立};
    const auto& 原=*u.信息;
    const auto 端=解码方向称名(原);
    if (原.来源!=键 || 原.节点!=x.采用含义 || 原.网.身份!=原.节点 || 原.原文材料!=m.正文材料节点
        || 原.语言!=e.成文参数.语言节点 || 原.说话者!=r.说话者 || 原.受话者!=r.受话者
        || !端 || 端->名称.节点!=x.词条 || 端->比较.节点!=x.比较概念) return {S::条件不成立};
    if (!端->例证) return {S::缺材};
    const auto& 例=*端->例证;
    if (例.主体[0]!=x.左方 || 例.主体[1]!=x.参照 || 例.类型!=x.比较类型 || 例.单位!=x.单位)
        return {S::条件不成立};

    const auto n=名称_.读取词义方向保护(x.比较概念,x.词条);
    switch (n.状态) {
    case N::已找到: break;
    case N::资源失败: throw std::bad_alloc{};
    case N::读取漂移: case N::依赖已变化: return {S::前提已变化};
    case N::依赖不存在: case N::未找到: return {S::缺材};
    default: throw std::logic_error("direction name read failed");
    }
    if (n.当前值
        || n.类型!=x.方向类型) return {S::条件不成立};
    const auto 关系=存在概念_.读取方向名称参数概念保护();
    const auto 词条=存在概念_.读取词条身份范围概念保护();
    for (const auto* 范围 : {&关系,&词条}) {
        if (范围->状态==P::前提已变化) return {S::前提已变化};
        if (范围->状态==P::未找到 || 范围->状态==P::依赖未就绪) return {S::缺材};
        if (范围->状态!=P::已读取 || !范围->信息) throw std::logic_error("direction question scope invalid");
    }
    if (词条.信息->节点!=端->名称.范围概念) return {S::条件不成立};
    const auto 知识=语言_.查询适用表达组织知识({新表达用途::疑问,8});
    if (知识.候选组.empty()) return {S::缺组织知识};
    if (知识.候选组.size()!=1) return {S::多规则待选};
    const auto& k=知识.候选组.front();
    if (k.定义!=方向询问组织定义(n.类型)) return {S::条件不成立};

    const 组织角色绑定 绑定{{R::说话者,e.说话者},{R::受话者,e.受话者},
        {R::正式信息,{C::正式信息,x.词条,关系.信息->节点}},{R::字段特征类型,{C::特征类型,n.类型}},
        {R::方向名称,端->名称},{R::所属比较,端->比较},{R::被比较方,{C::存在,例.主体[0]}},
        {R::参照方,{C::存在,例.主体[1]}},{R::比较类型,{C::特征类型,例.类型}}};
    auto out=按已取角色组织含义(k,绑定);
    if (out.状态!=S::已组织) return out;
    for (const auto* 保护 : {&u.完整保护,&n.完整保护,&关系.完整保护组,&词条.完整保护组,&知识.完整保护}) {
        if (保护->empty()) throw std::logic_error("direction question proof missing");
        if (!合并保护(out.完整保护,*保护)) return {S::前提已变化};
    }
    if (取方向原问选项(out.关系实例树,e).size()!=3) throw std::logic_error("invalid direction question projection");
    return out;
}

新表达结构组织结果 字段询问语言服务::组织枚举字段询问(
    const 新正式字段询问目标& 目标,const 正式信息参数读取接口& 正式读取) const {
    if (目标.目标栏问题 || 目标.被询内容.正式内容路径.size() != 1) return {组织状态::范围未支持};
    auto 组织 = 组织具体表达结构(从字段询问目标形成表达需求(目标),语言_,正式读取,存在概念_,特征概念_);
    if (组织.状态 != 组织状态::已组织) return 组织;
    const auto 范围 = std::ranges::find(组织.取材材料组, 新组织绑定角色::字段值域概念,
        &新表达取材材料::角色);
    if (范围 == 组织.取材材料组.end()) return {组织状态::范围未支持};
    const auto 定义 = 存在概念_.读取正式结构概念保护(范围->值.节点);
    using S = 正式结构操作状态;
    if (定义.状态 == S::前提已变化) return {组织状态::前提已变化};
    if (定义.状态 == S::依赖未就绪) return {组织状态::缺材};
    if (定义.状态 != S::已读取 || !定义.信息) return {组织状态::范围未支持};
    const auto* 枚举 = std::get_if<基础范围概念定义>(&定义.信息->定义);
    if (!枚举 || 枚举->原语 != 基础概念原语::I64有限枚举 || 枚举->整数参数.empty())
        return {组织状态::范围未支持};
    if (!合并保护(组织.完整保护, 定义.完整保护组)) return {组织状态::前提已变化};
    return 组织;
}

新字段询问文字结果 字段询问语言服务::生成双栏原问(const 正式表达需求& 请求) const {
    if (!std::holds_alternative<正式表达信息字段>(请求.表达对象)) return {新字段询问文字状态::范围未支持};
    return 生成需求原问(请求);
}
新字段询问文字结果 字段询问语言服务::生成服务结果陈述(稳定编码 E,const 正式表达需求& e,
    std::span<const 基础联合节点快照> 来源保护) const {
    using S=新字段询问文字状态;
    using K=新语言知识状态;
    using M=表达模式匹配状态;
    using C=新语言知识角色类别;
    const auto* x=std::get_if<正式表达外部服务结果>(&e.表达对象);
    if (!x || !需求_ || !外设_ || 来源保护.empty() || e.表达用途!=新表达用途::陈述) return {S::范围未支持};
    std::vector<基础联合节点快照> 保护(来源保护.begin(),来源保护.end());
    const auto 语种=e.成文参数.语言节点;
    const auto 取引文=[&]() -> std::optional<std::string> {
        if (语言_.读取正式表达需求(E)!=e) return {};
        const auto d=需求_->读取需求治理信息(x->原需求);
        const auto m=外设_->读取消息(x->原消息);
        if (!d || !d->完整目标 || d->信息完善阶段!=新需求信息完善阶段::已完善
            || !d->首次接收认知来源 || !m || m->窗口节点!=e.成文参数.交互窗口
            || m->场景节点!=e.成文参数.交互作用域 || m->来源.方向!=新外设消息方向::接收) return {};
        const auto& k=d->首次接收认知来源->键;
        const auto 源=读同源需求(*m,语种,*外设_,*需求_,语言_,特征_,&k);
        if (!源 || 源->需求.完整目标!=d->完整目标 || 源->需求.节点!=x->原需求 || 源->含义.节点!=x->采用含义
            || 源->需求.需求主体存在节点!=e.受话者.节点 || !合并保护(保护,源->保护)) return {};
        // M 的范围是 Unicode 标量下标，不能当成 UTF-8 字节偏移。
        const auto& 文=m->UTF8正文;
        std::uint64_t 序=0;
        std::size_t 起=0,止=文.size();
        for (std::size_t i=0;i<文.size();++i) {
            if ((static_cast<unsigned char>(文[i])&0xc0u)==0x80u) continue;
            if (序==k.原文起点) 起=i;
            if (序++==k.原文终点) {止=i;break;}
        }
        return 文.substr(起,止-起);
    };
    const auto 引文=取引文();
    if (!引文) return {S::前提已变化};
    auto 组织=组织具体表达结构(e,语言_,*需求_,存在概念_,特征概念_);
    if (组织.状态!=新表达结构组织状态::已组织)
        return {组织.状态==新表达结构组织状态::多规则待选 ? S::多义 : S::缺知识};
    if (!合并保护(保护,组织.完整保护)) return {S::前提已变化};
    const auto 读模式=[&](std::vector<正式选择模式>& 组) {
        const auto 核=[](K k) {
            if (k==K::额度不足 || k==K::工程未完成) throw std::bad_alloc{};
            if (k==K::读取漂移) return false;
            if (k!=K::已完成) throw std::logic_error("notice knowledge unavailable");
            return true;
        };
        std::vector<基础联合节点快照> 全集;
        const auto 列表=语言_.枚举全部表达模式(语种,词_,true,&全集);
        if (!核(列表.状态) || !合并保护(保护,全集)) return false;
        for (const auto& m:列表.信息组) {
            const auto 结构=语言_.获取结构概念(m.结构概念节点);
            if (!核(结构.状态)) return false;
            if (!结构.信息) throw std::logic_error("missing statement structure");
            const auto& d=结构.信息->定义;
            if (d.种类!=新语言结构信息种类::任务 || d.细目!=新语言结构目的细目::陈述
                || !d.句型展开 || d.句型展开->内容项组.size()!=1
                || !std::holds_alternative<新当前无法履行服务>(d.句型展开->内容项组[0].内容)) continue;
            const auto 模式=语言_.获取表达模式(m.节点,词_);
            if (!核(模式.状态)) return false;
            if (!模式.信息 || 模式.完整保护.empty() || 结构.完整保护.empty() || 全集.empty())
                throw std::logic_error("notice pattern has no protection");
            if (模式.信息->结构概念节点!=m.结构概念节点 || 模式.信息->定义!=m.定义
                || !合并保护(保护,模式.完整保护) || !合并保护(保护,结构.完整保护)) return false;
            组.push_back({*模式.信息,d});
        }
        return true;
    };
    std::vector<正式选择模式> 组;
    if (!读模式(组)) return {S::前提已变化};
    std::erase_if(组,[&](const auto& m){return m.文面.结构概念节点!=组织.目标句型;});
    if (组.empty()) return {S::缺知识};
    const auto 出词=[&](const 新语言结构含义角色& r,const 正式成文角色材料& v)->std::optional<std::string>{
        const auto* p=std::get_if<新表达指称>(&v);
        if (r.参数角色!=角色::目标内容 || !p || *p!=组织.关系实例树.内容项组.front().角色映射[1].指称) return {};
        return 引文;
    };
    const auto 独读=[&](std::string_view 正文)->正式含义文本解释结果 {
        const auto 原句=取引文();
        std::vector<正式选择模式> 复读;
        if (!原句 || !读模式(复读)) return {M::前提变化};
        const auto 角色材料=[&](const 新语言结构含义角色& r,std::optional<std::string_view> 字面,
            std::span<const 新含义原文范围> 区间)->std::optional<正式强类型角色取材>{
            if (r.参数角色==角色::主体 && !字面 && 区间.empty()) return 正式强类型角色取材{C::存在,e.说话者};
            if (r.参数角色!=角色::目标内容 || !字面 || 区间.size()!=1 || *字面!=*原句) return {};
            return 正式强类型角色取材{C::正式信息节点,新绑定指称{新指称类别::正式信息,x->原需求,x->需求范围概念}};
        };
        return 解释正式关系实例树文本(正文,取选择模式视图(复读),角色材料,{},nullptr);
    };
    auto 文=按正式含义模板成文并回读(组织.关系实例树,取选择模式视图(组),出词,独读,{});
    if (文.状态==M::额度不足) throw std::bad_alloc{};
    if (文.状态==M::停止 || 文.状态==M::前提变化) return {S::前提已变化};
    if (文.状态!=M::已完成 || !文.独立回读) return {S::范围未支持};
    return {S::已生成且唯一回读,std::move(文.正文),{文.独立回读->模式},
        std::move(组织.关系实例树),组织.所用组织知识节点,std::move(保护),{}};
}

新字段询问文字结果 字段询问语言服务::生成服务需求开放询问(const 正式表达需求& 请求) const {
    if (!std::holds_alternative<正式表达服务需求内容>(请求.表达对象)) return {新字段询问文字状态::范围未支持};
    return 生成需求原问(请求);
}

新字段询问文字结果 字段询问语言服务::生成需求原问(const 正式表达需求& 请求) const {
    using S=新字段询问文字状态;
    using C=新语言知识角色类别;
    using I=新指称类别;
    using M=表达模式匹配状态;
    const auto* 字段=std::get_if<正式表达信息字段>(&请求.表达对象);
    const auto& 来源=请求.来源关联;
    const auto 语种=请求.成文参数.语言节点;
    const auto* 开放=std::get_if<正式表达服务需求内容>(&请求.表达对象);
    if (开放) {
        if (来源.触发方法节点 || !有效(开放->原任务) || !有效(开放->服务对象) || !有效(开放->登记来源)
            || !有效(开放->内部场景) || !有效(开放->需求范围概念)) return {S::范围未支持};
    } else if (!字段 || 字段->角色!=正式表达字段角色::目标栏 || !有效(字段->定位.信息节点)
        || 字段->定位.正式内容路径.size()!=1 || !有效(字段->范围概念)
        || !来源.触发方法节点 || !有效(*来源.触发方法节点)) return {S::范围未支持};
    if (请求.表达用途!=新表达用途::疑问 || !来源.触发需求节点 || !有效(*来源.触发需求节点)
        || 来源.动作来源 || !有效(语种) || !有效(请求.成文参数.交互窗口) || !有效(请求.成文参数.交互作用域)
        || 请求.说话者.类别!=I::存在 || 请求.受话者.类别!=I::存在 || !有效(请求.说话者.节点)
        || !有效(请求.受话者.节点) || 请求.说话者.节点==请求.受话者.节点) return {S::范围未支持};
    if (!需求_) return {S::缺知识};

    std::vector<基础联合节点快照> 保护;
    std::map<稳定编码,std::size_t> 已读;
    S 失败=S::范围未支持;
    const auto 拒绝=[&](S 状态) {
        if (失败!=S::前提已变化 && (状态==S::前提已变化 || 失败!=S::多义)) 失败=状态;
        return false;
    };
    const auto 并入=[&](const std::vector<基础联合节点快照>& 组) {
        for (const auto& 项:组) {
            const auto [it,新增]=已读.try_emplace(项.结构.节点.编码,保护.size());
            if (新增) 保护.push_back(项);
            else if (!语言场景转换内部::依据快照相同(保护[it->second],项)) return 拒绝(S::前提已变化);
        }
        return true;
    };
    struct 本次取材 {
        稳定编码 主体,对象范围,类型范围;
        std::vector<正式选择模式> 模式组;
    };
    const auto 取材=[&](本次取材& 本次) {
        using T=正式结构操作状态;
        using F=正式信息参数读取状态;
        using V=正式内容值状态;
        using K=新语言知识状态;
        const auto 根=存在概念_.读取先天需求任务方法概念();
        if (开放) {
            if (根.状态==T::前提已变化) return 拒绝(S::前提已变化);
            if (根.状态!=T::已读取 || !根.信息) return 拒绝(S::缺知识);
            if (根.信息->需求!=开放->需求范围概念) return false;
            本次.主体=开放->服务对象;
        } else {
            const auto 补问=存在概念_.读取补问需求概念保护();
            for (auto 状态:{根.状态,补问.状态}) {
                if (状态==T::前提已变化) return 拒绝(S::前提已变化);
                if (状态==T::未找到 || 状态==T::依赖未就绪) return 拒绝(S::缺知识);
                if (状态!=T::已读取) throw std::logic_error("dual question definition unavailable");
            }
            if (!根.信息 || !补问.信息 || 补问.完整保护组.empty()) throw std::logic_error("missing question roots");
            if (字段->范围概念!=根.信息->需求 || !并入(补问.完整保护组)) return false;
            const auto Q=需求_->读取正式信息参数保护(*来源.触发需求节点,补问.信息->节点);
            const auto D=需求_->读取正式信息参数保护(字段->定位.信息节点,根.信息->需求);
            for (const auto* r:{&Q,&D}) {
                if (r->状态==F::资源失败) throw std::bad_alloc{};
                if (r->状态==F::依赖未就绪) return 拒绝(S::缺知识);
                if (r->状态==F::范围未支持) return false;
                if (r->状态==F::前提已变化 || r->状态==F::信息不存在) return 拒绝(S::前提已变化);
                if (r->状态!=F::已读取 || !r->信息 || r->完整保护组.empty())
                    throw std::logic_error("missing formal question material");
                if (!并入(r->完整保护组)) return false;
            }
            const auto q=需求_->读取需求治理信息(*来源.触发需求节点);
            const auto d=需求_->读取需求治理信息(字段->定位.信息节点);
            if (!q || q->补问答案 || !d || Q.信息->信息节点!=*来源.触发需求节点
                || Q.信息->类别概念!=补问.信息->节点 || !Q.信息->引用概念语义
                || Q.信息->引用概念语义->引用内容定位!=字段->定位
                || D.信息->信息节点!=字段->定位.信息节点 || D.信息->类别概念!=根.信息->需求)
                return 拒绝(S::前提已变化);
            if (d->执行域!=新需求执行域::被认知 || d->活动状态!=新需求活动状态::活动
                || d->信息完善阶段!=新需求信息完善阶段::待完善) return false;
            using namespace 先天特征类型槽;
            std::array<稳定编码,2> 两栏{};
            for (std::uint32_t 槽:std::array<std::uint32_t,7>{需求主体,需求目标存在,需求目标FT,
                需求目标形式,目标域,目标比较,目标方向}) {
                const auto 类=特征概念_.读取先天特征类型槽(槽);
                using P=特征概念规则状态;
                if (类.状态==P::资源失败) throw std::bad_alloc{};
                if (类.状态==P::前提已变化) return 拒绝(S::前提已变化);
                if (类.状态==P::值不存在 || 类.状态==P::读取接口未装配) return 拒绝(S::缺知识);
                if (类.状态!=P::已完成 || !类.类型根) throw std::logic_error("invalid demand field definition");
                if (!并入(类.完整保护组)) return false;
                const 正式内容值* 值=nullptr;
                for (const auto& i:D.信息->直接内容组) if (i.特征类型==*类.类型根) {
                    if (值) throw std::logic_error("duplicate formal demand field");
                    值=&i.内容;
                }
                if (!值) throw std::logic_error("formal demand field missing");
                if (槽==需求主体) {
                    if (值->状态!=V::已知 || !值->值) return false;
                    const auto* H=std::get_if<稳定编码>(&*值->值);
                    if (!H || !有效(*H) || 值->种类!=正式内容值种类::存在引用)
                        throw std::logic_error("invalid demand holder");
                    本次.主体=*H;
                } else if (槽==需求目标存在 || 槽==需求目标FT) {
                    const bool 对象=槽==需求目标存在;
                    if (值->状态!=V::当前未知 || 值->值 || 值->种类!=(对象
                        ? 正式内容值种类::存在引用 : 正式内容值种类::概念引用)) return false;
                    两栏[对象 ? 0 : 1]=*类.类型根;
                } else if (值->值 || (值->状态!=V::当前未知 && 值->状态!=V::不适用)) return false;
            }
            if (两栏[0]==两栏[1]) throw std::logic_error("dual question fields alias");
            if (std::ranges::find(两栏,字段->定位.正式内容路径.front())==两栏.end()) return false;
            for (auto 栏:两栏) {
                const auto r=读取正式字段询问范围(D,栏,存在概念_,特征概念_);
                using R=结构项概念保护状态;
                if (r.状态==R::前提已变化) return 拒绝(S::前提已变化);
                if (r.状态!=R::已读取) return 拒绝(S::缺知识);
                if (!r.内容概念 || !有效(*r.内容概念) || r.完整保护组.empty())
                    throw std::logic_error("dual question domain missing");
                if (!并入(r.完整保护组)) return false;
                (栏==两栏.front() ? 本次.对象范围 : 本次.类型范围)=*r.内容概念;
            }
            if (需求_->读取需求治理信息(字段->定位.信息节点)!=d
                || 需求_->读取需求治理信息(*来源.触发需求节点)!=q) return 拒绝(S::前提已变化);
        }

        const auto 核知识=[&](K 状态) {
            if (状态==K::额度不足) throw std::bad_alloc{};
            if (状态==K::读取漂移) return 拒绝(S::前提已变化);
            if (状态==K::未找到 || 状态==K::尚未初始化) return 拒绝(S::缺知识);
            if (状态!=K::已完成) throw std::logic_error("dual question knowledge unreadable");
            return true;
        };
        std::vector<基础联合节点快照> 全集;
        const auto 列表=语言_.枚举全部表达模式(语种,词_,true,&全集);
        if (列表.状态==K::工程未完成) throw std::bad_alloc{};
        if (!核知识(列表.状态) || !并入(全集)) return false;
        for (const auto& m:列表.信息组) {
            const auto 结构=语言_.获取结构概念(m.结构概念节点);
            if (!核知识(结构.状态)) return false;
            if (!结构.信息) throw std::logic_error("missing expression structure");
            if (!是需求原问模式(结构.信息->定义,m,开放!=nullptr)) continue;
            const auto 模式=语言_.获取表达模式(m.节点,词_);
            if (!核知识(模式.状态)) return false;
            if (!模式.信息 || 模式.完整保护.empty() || 结构.完整保护.empty() || 全集.empty())
                throw std::logic_error("unprotected dual question pattern");
            if (模式.信息->定义!=m.定义 || 模式.信息->结构概念节点!=m.结构概念节点
                || 模式.信息->固定词条节点组!=m.固定词条节点组 || 模式.信息->可执行语法!=m.可执行语法)
                return 拒绝(S::前提已变化);
            if (!并入(模式.完整保护) || !并入(结构.完整保护)) return false;
            本次.模式组.push_back({*模式.信息,结构.信息->定义});
        }
        return !本次.模式组.empty() || 拒绝(S::缺知识);
    };

    const auto 读主体=[&](std::string_view 字面,const 语言场景转换内部::普通名称材料* 核名)
        ->std::optional<稳定编码> {
        using W=新词条保护状态;
        using N=概念名称关系查询状态;
        const auto 词=词_.按规范化词面查询保护(语种,严格UTF8字节精确规范化合同节点,std::string(字面));
        if (词.状态==W::资源失败) throw std::bad_alloc{};
        if (词.状态==W::前提已变化 || !并入(词.完整保护)) {拒绝(S::前提已变化);return {};}
        if (词.状态==W::未找到) {拒绝(S::缺名称);return {};}
        if (词.状态!=W::已读取 || !词.信息) throw std::logic_error("dual question word unavailable");
        const auto 关系=名称_.读取词条名称候选保护(词.信息->节点);
        if (关系.状态==N::资源失败) throw std::bad_alloc{};
        if (关系.状态==N::读取漂移 || 关系.状态==N::依赖已变化 || !并入(关系.完整保护)) {
            拒绝(S::前提已变化);return {};
        }
        if (关系.状态!=N::已找到 && 关系.状态!=N::未找到)
            throw std::logic_error("dual question names unreadable");
        bool 核同=false;
        std::set<稳定编码> 候选;
        for (const auto& 项:关系.候选组) {
            const auto* 名=std::get_if<概念名称关系信息>(&项);
            if (!名) continue;
            const auto 定义=存在概念_.读取普通存在概念定义保护(名->概念节点);
            if (定义.状态==正式概念读取状态::依赖未就绪) {拒绝(S::缺知识);return {};}
            if (定义.状态==正式概念读取状态::前提已变化 || !并入(定义.完整保护组)) {
                拒绝(S::前提已变化);return {};
            }
            if (定义.状态==正式概念读取状态::非本提供者概念) continue;
            if (!定义.信息) throw std::logic_error("missing name definition");
            if (定义.信息->种类!=存在概念种类::专属) continue;
            if (!定义.信息->对应存在节点) throw std::logic_error("missing individual");
            const auto 身份=存在_.读取存在身份保护(*定义.信息->对应存在节点);
            if (身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
            if (身份.前提已变化 || !并入(身份.预期节点组)) {拒绝(S::前提已变化);return {};}
            if (!身份.信息 || 身份.信息->专属存在概念节点!=名->概念节点)
                throw std::logic_error("inconsistent individual");
            候选.insert(身份.信息->存在节点);
            if (核名 && 核名->词条.节点==词.信息->节点 && 核名->名称关系==*名) 核同=true;
        }
        if (核名 && !核同) {拒绝(S::前提已变化);return {};}
        if (候选.size()!=1) {拒绝(候选.empty()?S::缺指称:S::多义);return {};}
        return *候选.begin();
    };

    const auto 绑定=[&](const 本次取材& 材料,角色 r,std::int64_t 问,稳定编码 主体)->正式强类型角色取材 {
        switch (r) {
        case 角色::询求者:return {C::存在,请求.说话者};
        case 角色::受询者:return {C::存在,请求.受话者};
        case 角色::主体:return {C::存在,新绑定指称{I::存在,主体,{}}};
        case 角色::目标内容:
            if (!开放) throw std::logic_error("missing open question source");
            return {C::正式信息节点,新疑问代词实例{0,开放->需求范围概念,问,{}}};
        case 角色::目标存在:return {C::查询存在,新疑问代词实例{0,材料.对象范围,问,{}}};
        case 角色::特征类型:return {C::正式特征类型,新疑问代词实例{1,材料.类型范围,问,{}}};
        default:throw std::logic_error("unexpected dual question role");
        }
    };
    const auto 核所求=[&](const 本次取材& 材料,const 新关系实例树& 网) {
        if (开放) return 服务需求原问核同(网,请求);
        const auto r=读取双栏原问所求(网);
        return r && r->询问者==请求.说话者.节点 && r->受询者==请求.受话者.节点
            && r->需求主体==材料.主体 && r->目标存在.待求类型概念==材料.对象范围
            && r->目标特征类型.待求类型概念==材料.类型范围;
    };

    本次取材 组织;
    if (!取材(组织)) return {失败};
    std::optional<新关系实例树> 原网;
    for (const auto& m:组织.模式组) {
        const auto& 模板=*m.结构.句型展开;
        正式模板角色取材组 角色组;
        for (const auto& r:m.结构.含义角色组)
            角色组.emplace(r.局部编号,绑定(组织,r.参数角色,模板.根.value().内容引用,组织.主体));
        auto 网=实例化表达关系实例树(模板,{}, {},{m.结构.含义角色组,std::move(角色组),{}});
        if (!网 || !核所求(组织,*网)) return {S::范围未支持};
        if (原网 && !正式含义语义等价(*原网,*网)) return {S::多义};
        if (!原网) 原网=std::move(网);
    }
    const auto 身份=存在_.读取存在身份保护(组织.主体);
    if (身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (身份.前提已变化 || !并入(身份.预期节点组)) return {S::前提已变化};
    if (!身份.信息) return {S::缺指称};
    const auto 取名=[&] {
        using R=语言场景转换内部::读取状态;
        auto 名称=语言场景转换内部::读取概念当前名称完整(身份.信息->专属存在概念节点,语种,
            词_,名称_,存在概念_,特征概念_);
        if (名称.状态==R::额度不足) throw std::bad_alloc{};
        if (名称.状态==R::读取漂移) 拒绝(S::前提已变化);
        else if (名称.状态==R::缺名称 || 名称.状态==R::未知词) 拒绝(S::缺名称);
        else if (名称.状态!=R::已完成) throw std::logic_error("question holder name lookup failed");
        else if (名称.完整普通名称材料组.size()!=1)
            拒绝(名称.完整普通名称材料组.empty()?S::缺名称:S::多义);
        else return std::optional{名称.完整普通名称材料组.front()};
        return std::optional<语言场景转换内部::普通名称材料>{};
    };
    const auto 名称=取名();
    if (!名称 || 读主体(名称->词条.规范化词面,&*名称)!=组织.主体) return {失败};
    const auto 出词=[&](const 新语言结构含义角色& 声明,const 正式成文角色材料& 值)
        ->std::optional<std::string> {
        const auto* 指称=std::get_if<新表达指称>(&值);
        const auto* H=指称 ? std::get_if<新绑定指称>(指称) : nullptr;
        if (声明.参数角色!=角色::主体 || !H || H->类别!=I::存在 || H->节点!=组织.主体) return {};
        return 名称->词条.规范化词面;
    };
    // 独读只从正文、正式请求和重新读取的知识出发。先独立解出专名，再核原需求主体。
    const auto 独读=[&](std::string_view 正文)->正式含义文本解释结果 {
        本次取材 复读;
        if (!取材(复读)) return {失败==S::前提已变化 ? M::前提变化 : M::含义未支持};
        正式含义文本解释结果 总;
        for (const auto& 视图:取选择模式视图(复读.模式组)) {
            const auto 读角色=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
                std::span<const 新含义原文范围> 区间)->std::optional<正式强类型角色取材> {
                const auto r=声明.参数角色;
                const auto 问=视图.模板.根.value().内容引用;
                if (r==角色::询求者 || r==角色::受询者) {
                    if (字面 || !区间.empty()) return {};
                    return 绑定(复读,r,问,{});
                }
                if (!字面 || 字面->empty() || 区间.size()!=1 || 区间.front().长度<=0) return {};
                if (r==角色::主体) {
                    const auto H=读主体(*字面,nullptr);
                    if (!H) return {};
                    return 绑定(复读,r,问,*H);
                }
                const auto& d=视图.模式.定义;
                const auto slot=std::ranges::find(d.映射组,声明.局部编号,&新语言槽位含义映射::含义角色局部编号);
                if (slot==d.映射组.end() || !std::ranges::any_of(d.组成项组,[&](const auto& x) {
                    return x.种类==组成::词条约束槽位 && x.槽位字母==slot->槽位字母 && x.词面==*字面;
                })) return {};
                return 绑定(复读,r,问,{});
            };
            auto 解=解释正式关系实例树文本(正文,std::span{&视图,1},读角色,{},nullptr);
            if (解.状态==M::前提变化 || 解.状态==M::额度不足 || 解.状态==M::停止) return 解;
            if (失败==S::前提已变化) return {M::前提变化};
            if (解.状态!=M::已完成) return {解.状态};
            for (auto& 项:解.候选组) 总.候选组.push_back(std::move(项));
        }
        // 竞争模式可以从同一正文取出另一个合法专名。原 D 不能消除此歧义。
        if (总.候选组.size()>1) 拒绝(S::多义);
        if (总.候选组.size()==1 && !核所求(复读,总.候选组.front().关系实例树)) return {M::含义未支持};
        return 总;
    };
    const auto 视图=取选择模式视图(组织.模式组);
    auto 成文=按正式含义模板成文并回读(*原网,视图,出词,独读,{});
    if (成文.状态==M::额度不足) throw std::bad_alloc{};
    if (成文.状态==M::停止 || 成文.状态==M::前提变化 || 失败==S::前提已变化) return {S::前提已变化};
    if (成文.状态!=M::已完成 || !成文.独立回读 || 失败==S::多义) return {失败};
    const auto 复名=取名();
    if (!复名 || 复名->名称关系!=名称->名称关系 || 复名->词条.节点!=名称->词条.节点
        || 复名->词条.规范化词面!=名称->词条.规范化词面 || !合并保护(保护)) return {S::前提已变化};
    const auto 最终=全局基础数据集.核验联合节点预期(保护);
    if (最终==基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (最终==基础节点组追加状态::预期不符) return {S::前提已变化};
    if (最终!=基础节点组追加状态::已完成) throw std::logic_error("dual question protection unreadable");
    return {S::已生成且唯一回读,std::move(成文.正文),{成文.独立回读->模式},
        std::move(*原网),{},std::move(保护),{}};
}

新字段询问文字结果 字段询问语言服务::生成字段询问(
    const 新正式字段询问目标& 目标,const 正式信息参数读取接口& 正式读取) const {
    if (目标.被询内容.正式内容路径.size()!=1) return {文字状态::范围未支持};
    return 生成候选话语(从字段询问目标形成表达需求(目标),正式读取);
}

新字段询问文字结果 字段询问语言服务::生成候选话语(
    const 正式表达需求&, const 正式信息参数读取接口&) const {
    return {文字状态::转换已停用};
}

新字段询问文字结果 字段询问语言服务::生成已组织字段询问(
    const 新正式字段询问目标& 目标, const 新表达结构组织结果& 已组织,
    const 正式信息参数读取接口& 正式读取) const {
    if (!需求_ || !外设_ || 已组织.状态 != 组织状态::已组织
        || 目标.被询内容.正式内容路径.size() != 1) return {文字状态::范围未支持};
    const auto 窗口 = 外设_->读取对话框来源(目标.交互窗口);
    if (!窗口 || 窗口->定位.场景节点 != 目标.交互作用域) return {文字状态::前提已变化};
    const auto 同窗 = [&](const 新外设消息信息& M) {
        return M.场景节点 == 窗口->定位.场景节点 && M.窗口节点 == 窗口->定位.窗口节点
            && M.来源.公开宿主会话 == 窗口->公开宿主会话 && M.来源.对话框标识 == 窗口->对话框标识
            && M.来源.方向 == 新外设消息方向::接收;
    };
    const auto 来源需求 = 需求_->读取需求治理信息(目标.被询内容.信息节点);
    if (!来源需求) return {文字状态::缺指称};
    const auto 形式类型=特征概念_.读取先天特征类型槽(先天特征类型槽::需求目标形式);
    if (形式类型.状态==特征概念规则状态::资源失败) throw std::bad_alloc{};
    if (形式类型.状态==特征概念规则状态::前提已变化) return {文字状态::前提已变化};
    const auto 被问字段=目标.被询内容.正式内容路径.front();
    const bool 形式问=形式类型.类型根==被问字段;
    const auto 所求=读期望取值问题(已组织.关系实例树);
    先天特征类型槽结果 方向类型;
    if (!形式问 && !所求) {
        方向类型=特征概念_.读取先天特征类型槽(先天特征类型槽::目标方向);
        if (方向类型.状态==特征概念规则状态::资源失败) throw std::bad_alloc{};
        if (方向类型.状态==特征概念规则状态::前提已变化) return {文字状态::前提已变化};
    }
    const bool 方向问=方向类型.类型根==被问字段;
    const bool 主动单选=(形式问 || 方向问) && 来源需求->执行域==新需求执行域::被认知
        && !来源需求->首次接收认知来源 && !来源需求->行动请求来源
        && !来源需求->场景后答首次来源 && !来源需求->现代场景后答首次来源;
    const auto& 首来源=来源需求->首次接收认知来源;
    std::optional<新外设消息信息> 原消息;
    std::optional<原问引用> 主动原据;
    基础只读预期 角色预期;
    if (主动单选) {
        if (!目标.触发需求) return {文字状态::缺指称};
        新正式消息角色材料 回;
        新接收统一含义 义;
        std::vector<基础联合节点快照> 保护;
        using S=新需求操作状态;
        const auto r=方向问
            ? 需求_->读取主动方向补问来源(*目标.触发需求,来源需求->节点,回,义,保护,角色预期)
            : 需求_->读取主动形式补问来源(*目标.触发需求,来源需求->节点,回,义,保护,角色预期);
        if (r==S::资源失败) throw std::bad_alloc{};
        if (r==S::尚未初始化) throw std::logic_error("active choice question reader unavailable");
        if (r==S::前提已变化) return {文字状态::前提已变化};
        if (r!=S::已找到 || !同窗(回.消息) || 义.节点!=来源需求->目标栏内容来源
            || 义.语言!=目标.语言节点 || 回.说话者!=目标.受询者 || 回.受话者!=目标.说话者)
            return {文字状态::缺指称};
        if (需求_->读取需求治理信息(来源需求->节点)!=来源需求) return {文字状态::前提已变化};
        主动原据=原问引用{std::move(回.消息),*来源需求,std::move(义),std::move(保护)};
    } else {
        if (!首来源) return {文字状态::缺指称};
        原消息 = 外设_->读取消息(首来源->键.接收消息节点);
        if (!原消息 || !同窗(*原消息) || 首来源->键.原文起点 != 0
            || 首来源->键.原文终点 != 标量长度(原消息->UTF8正文)
            || !首来源->键.根出现路径.empty()) return {文字状态::缺指称};
    }
    if (形式问 || 方向问) {
        using C=新语言知识角色类别;
        using I=新指称类别;
        using K=新语言知识角色种类;
        using M=表达模式匹配状态;
        using N=概念名称关系查询状态;
        const auto 来源=主动单选 ? std::move(主动原据)
            : 读同源需求(*原消息,目标.语言节点,*外设_,*需求_,语言_,特征_);
        if (!来源 || !来源->需求.已知目标 || 来源->需求.节点!=来源需求->节点 || 来源->含义.受话者!=目标.说话者
            || 来源->含义.说话者!=目标.受询者) return {文字状态::缺指称};
        const auto& 需求目标=*来源->需求.已知目标;
        if (!需求目标.目标存在节点 || !需求目标.目标特征类型概念节点)
            return {文字状态::范围未支持};
        if (形式问 && 需求目标.目标形式) return {文字状态::范围未支持};
        if (方向问 && (需求目标.目标形式!=新需求目标形式::变化方向 || 需求目标.目标变化方向))
            return {文字状态::范围未支持};
        const auto 域=std::ranges::find(已组织.取材材料组,新组织绑定角色::字段值域概念,&新表达取材材料::角色);
        if (域==已组织.取材材料组.end()) return {文字状态::范围未支持};
        auto 保护=已组织.完整保护;
        const auto& 字段保护=方向问 ? 方向类型.完整保护组 : 形式类型.完整保护组;
        if (!合并保护(保护,来源->保护) || !合并保护(保护,字段保护)) return {文字状态::前提已变化};
        if (方向问 || 主动单选) {
            if (!目标.触发需求) return {文字状态::范围未支持};
            const auto 补问概念=存在概念_.读取补问需求概念保护();
            if (补问概念.状态==正式结构操作状态::前提已变化) return {文字状态::前提已变化};
            if (补问概念.状态!=正式结构操作状态::已读取 || !补问概念.信息)
                return {文字状态::缺知识};
            const auto Q=需求_->读取正式信息参数保护(*目标.触发需求,补问概念.信息->节点);
            using Q状态=正式信息参数读取状态;
            if (Q.状态==Q状态::资源失败) throw std::bad_alloc{};
            if (Q.状态!=Q状态::已读取 || !Q.信息 || !Q.信息->引用概念语义 || Q.完整保护组.empty())
                return {文字状态::前提已变化};
            const auto 当前补问=需求_->读取需求治理信息(*目标.触发需求);
            if (Q.信息->信息节点!=*目标.触发需求 || Q.信息->类别概念!=补问概念.信息->节点
                || Q.信息->引用概念语义->引用内容定位!=目标.被询内容
                || !当前补问 || 当前补问->补问答案 || !合并保护(保护,Q.完整保护组))
                return {文字状态::前提已变化};

            const auto 定义=存在概念_.读取正式结构概念保护(域->值.节点);
            using D状态=正式结构操作状态;
            if (定义.状态==D状态::前提已变化) return {文字状态::前提已变化};
            if (定义.状态!=D状态::已读取 || !定义.信息) return {文字状态::缺知识};
            const auto* 枚举=std::get_if<基础范围概念定义>(&定义.信息->定义);
            constexpr std::array 方向成员{
                static_cast<std::int64_t>(新需求变化方向::增加),
                static_cast<std::int64_t>(新需求变化方向::减少)};
            constexpr std::array 形式成员{
                static_cast<std::int64_t>(新需求目标形式::值),
                static_cast<std::int64_t>(新需求目标形式::变化方向)};
            if (!枚举 || 枚举->原语!=基础概念原语::I64有限枚举
                || !std::ranges::is_permutation(枚举->整数参数,形式问 ? 形式成员 : 方向成员))
                return {文字状态::范围未支持};
            if (定义.完整保护组.empty() || !合并保护(保护,定义.完整保护组))
                return {文字状态::前提已变化};
        }
        bool 漂移=false;
        const auto 模式组=读正式选择模式(目标.语言节点,语言_,词_,保护,漂移);
        if (漂移) return {文字状态::前提已变化};
        if (模式组.empty()) return {文字状态::缺知识};
        const 关系概念类 登记;
        const 关系处理服务 关系(登记,存在_,特征_);
        std::optional<稳定编码> 取值身份;
        if (形式问) {
            const auto 取值关系=登记.读取首批特征取值身份();
            if (取值关系.状态==统一关系状态::资源失败) throw std::bad_alloc{};
            if (取值关系.状态==统一关系状态::前提已变化) return {文字状态::前提已变化};
            if (!取值关系.身份) return {文字状态::缺知识};
            取值身份=取值关系.身份;
        }
        const auto 本次参与方=[&](角色 名称)->std::optional<新绑定指称> {
            if (名称==角色::询求者) return 新绑定指称{I::存在,来源->含义.受话者,{}};
            if (名称==角色::受询者) return 新绑定指称{I::存在,来源->含义.说话者,{}};
            return {};
        };
        std::optional<新关系实例树> 网;
        std::vector<新提问单选绑定> 绑定组;
        for (const auto& 模式:模式组) {
            const auto& 声明=模式.结构.含义角色组;
            正式模板角色取材组 材料;
            for (const auto& 项:声明) {
                auto 指称=本次参与方(项.参数角色);
                if (项.参数角色==角色::主体) 指称=新绑定指称{I::存在,来源->需求.需求主体存在节点,{}};
                if (项.参数角色==角色::目标存在) 指称=新绑定指称{I::存在,*需求目标.目标存在节点,{}};
                if (项.参数角色==角色::特征类型) 指称=新绑定指称{I::特征类型,*需求目标.目标特征类型概念节点,{}};
                if (!指称) continue;
                const auto 类别=指称->类别==I::特征类型 ? C::正式特征类型 : C::存在;
                材料.emplace(项.局部编号,正式强类型角色取材{类别,*指称});
            }
            std::vector<基础联合节点快照> 关系读据;
            auto 候选=实例化表达关系实例树(*模式.结构.句型展开,{}, {},
                {声明,std::move(材料),{},&关系,&关系读据});
            if (!候选) continue;
            auto 选项=取期望字段选项(*候选,域->值.节点,取值身份,
                来源->需求.需求主体存在节点,*需求目标.目标存在节点,*需求目标.目标特征类型概念节点,
                主动单选 ? &目标 : nullptr);
            if (选项.empty()) continue;
            if (!合并保护(保护,关系读据)) return {文字状态::前提已变化};
            if (网 && !正式含义语义等价(*网,*候选)) return {文字状态::多义};
            if (!网) {网=std::move(候选);绑定组=std::move(选项);}
        }
        if (!网) return {文字状态::范围未支持};

        const auto 读词名=[&](std::string_view 文面)->概念名称候选保护结果 {
            using W=新词条查询状态;
            const auto 词=词_.按规范化词面查询(目标.语言节点,严格UTF8字节精确规范化合同节点,std::string(文面));
            if (词.状态==W::资源失败) throw std::bad_alloc{};
            if (词.状态==W::未找到) return {};
            if (词.状态!=W::已找到 || !词.信息) throw std::logic_error("choice word read incomplete");
            auto 名称=名称_.读取词条名称候选保护(词.信息->节点);
            if (名称.状态==N::资源失败 || 名称.状态==N::工程未完成 || 名称.状态==N::读取未完成) throw std::bad_alloc{};
            if (名称.状态==N::读取漂移 || 名称.状态==N::依赖已变化 || !合并保护(保护,名称.完整保护)) {
                漂移=true;return {};
            }
            if (名称.状态!=N::已找到 && 名称.状态!=N::未找到) throw std::logic_error("choice name evidence unreadable");
            return 名称;
        };
        const auto 角色成文=[&](const 新语言结构含义角色&,const 正式成文角色材料& 材料)->std::optional<std::string> {
            const auto* 指称=std::get_if<新表达指称>(&材料);
            const auto* 对象=指称 ? std::get_if<新绑定指称>(指称) : nullptr;
            if (!对象) return {};
            if (对象->类别==I::存在 && 对象->节点==目标.受询者) {
                const auto 定义=存在概念_.查询指代概念({指代目标范围::单个已登记强类型信息节点,
                    {{指代参数角色::目标,指代参数类型::强类型信息节点},{指代参数角色::作用域,指代参数类型::交互作用域}},
                    指代声明规则::作用域受话者,{}});
                if (定义.状态==指代概念查询状态::资源失败) throw std::bad_alloc{};
                if (!定义.信息) return {};
                const auto 名称=名称_.查询指代概念名称(定义.信息->节点);
                if (名称.状态==指代名称读取状态::资源失败) throw std::bad_alloc{};
                std::set<std::string> 词面;
                for (const auto& 项:名称.信息组)
                    if (项.词条.语言节点==目标.语言节点 && 项.角色==指代名称角色::首选名称)
                        词面.insert(项.词条.规范化词面);
                if (词面.size()!=1) return {};
                return *词面.begin();
            }
            auto 概念=对象->节点;
            if (对象->类别==I::存在) {
                const auto 身份=存在_.读取存在身份保护(对象->节点);
                if (身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
                if (身份.前提已变化 || !合并保护(保护,身份.预期节点组)) {漂移=true;return {};}
                if (!身份.信息) return {};
                概念=身份.信息->专属存在概念节点;
            } else if (对象->类别!=I::特征类型) return {};
            const auto 名称=语言场景转换内部::读取概念当前名称完整(概念,目标.语言节点,
                词_,名称_,存在概念_,特征概念_);
            using R=语言场景转换内部::读取状态;
            if (名称.状态==R::额度不足 || 名称.状态==R::工程未完成) throw std::bad_alloc{};
            if (名称.状态==R::读取漂移) {漂移=true;return {};}
            if (名称.状态!=R::已完成 || 名称.完整普通名称材料组.size()!=1) return {};
            return 名称.完整普通名称材料组.front().词条.规范化词面;
        };
        const auto 视图=取选择模式视图(模式组);
        auto 成文=按正式含义模板成文并回读(*网,视图,角色成文,[&](std::string_view 正文) {
            const auto 独立模式=读正式选择模式(目标.语言节点,语言_,词_,保护,漂移);
            if (漂移) return 正式含义文本解释结果{M::前提变化};
            const auto 独立视图=取选择模式视图(独立模式);
            const auto 读角色=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
                std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材> {
                if (!字面) {
                    if (const auto 角色=本次参与方(声明.参数角色)) return 正式强类型角色取材{C::存在,*角色};
                    return {};
                }
                const auto 名称=读词名(*字面);
                std::set<稳定编码> 候选;
                const auto 特征槽=声明.种类==K::特征类型引用;
                for (const auto& 材料:名称.候选组) {
                    if (const auto* 指代=std::get_if<指代名称关系信息>(&材料)) {
                        if (!特征槽 && 指代->概念.定义.规则==指代声明规则::作用域受话者)
                            候选.insert(来源->含义.说话者);
                        continue;
                    }
                    const auto& 概念=std::get<概念名称关系信息>(材料);
                    if (特征槽) {
                        const auto 类型=特征_.读取正式特征类型保护(概念.概念节点);
                        if (类型.状态==特征概念规则状态::资源失败) throw std::bad_alloc{};
                        if (类型.状态==特征概念规则状态::前提已变化 || !合并保护(保护,类型.保护)) 漂移=true;
                        if (类型.信息) 候选.insert(概念.概念节点);
                    } else {
                        const auto 定义=存在概念_.读取普通存在概念定义保护(概念.概念节点);
                        if (定义.状态==正式概念读取状态::依赖未就绪) throw std::bad_alloc{};
                        if (定义.状态==正式概念读取状态::前提已变化 || !合并保护(保护,定义.完整保护组)) 漂移=true;
                        if (!定义.信息 || 定义.信息->种类!=存在概念种类::专属 || !定义.信息->对应存在节点) continue;
                        const auto 身份=存在_.读取存在身份保护(*定义.信息->对应存在节点);
                        if (身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
                        if (身份.前提已变化 || !合并保护(保护,身份.预期节点组)) 漂移=true;
                        if (身份.信息 && 身份.信息->专属存在概念节点==概念.概念节点)
                            候选.insert(身份.信息->存在节点);
                    }
                }
                if (候选.size()!=1 || 漂移) return {};
                return 正式强类型角色取材{特征槽 ? C::正式特征类型 : C::存在,
                    新绑定指称{特征槽 ? I::特征类型 : I::存在,*候选.begin(),{}}};
            };
            auto 读回=解释正式关系实例树文本(正文,独立视图,读角色,{},&关系);
            return 漂移 ? 正式含义文本解释结果{M::前提变化} : std::move(读回);
        });
        if (成文.状态==M::额度不足) throw std::bad_alloc{};
        if (漂移 || 成文.状态==M::前提变化) return {文字状态::前提已变化};
        if (成文.状态!=M::已完成 || !成文.独立回读) return {文字状态::范围未支持};
        if (!合并保护(保护,成文.独立回读->关系读据)) return {文字状态::前提已变化};
        if (主动单选) {
            const auto& 反读=成文.独立回读->关系实例树;
            const auto 反读项=取期望字段选项(反读,域->值.节点,取值身份,来源->需求.需求主体存在节点,
                *需求目标.目标存在节点,*需求目标.目标特征类型概念节点,&目标);
            if (!正式含义语义等价(*网,反读) || !std::ranges::is_permutation(反读项,绑定组))
                return {文字状态::范围未支持};
            using P=基础节点组追加状态;
            for (auto r:{全局基础数据集.核验只读预期(角色预期),全局基础数据集.核验联合节点预期(保护)}) {
                if (r==P::资源失败) throw std::bad_alloc{};
                if (r==P::预期不符 || r==P::节点不存在 || r==P::引用不存在) return {文字状态::前提已变化};
                if (r!=P::已完成) throw std::logic_error("active choice question evidence invalid");
            }
        }
        return {文字状态::已生成且唯一回读,std::move(成文.正文),{成文.独立回读->模式},
            std::move(*网),已组织.所用组织知识节点,std::move(保护),std::move(绑定组)};
    }

    if (所求) {
        using I=新指称类别;
        using C=新语言知识角色类别;
        using T=特征概念规则状态;
        using N=概念名称关系查询状态;
        const auto 来源=读同源需求(*原消息,目标.语言节点,*外设_,*需求_,语言_,特征_);
        if (!来源 || 来源->需求.节点!=来源需求->节点 || 来源->含义.受话者!=目标.说话者
            || 来源->含义.说话者!=目标.受询者) return {文字状态::缺指称};
        const auto& 原目标=*来源->需求.已知目标;
        if (原目标.目标形式!=新需求目标形式::值 || 原目标.目标值域概念节点)
            return {文字状态::范围未支持};
        if (所求->持有者!=来源->需求.需求主体存在节点 || 所求->持有者!=来源->含义.说话者)
            return {文字状态::缺指称};
        auto 保护 = 已组织.完整保护;
        if (!合并保护(保护,来源->保护)) return {文字状态::前提已变化};
        const auto 模式组=读填项模式(目标.语言节点,语言_,词_,true);
        if (模式组.状态!=文字状态::已生成且唯一回读) return {模式组.状态};
        if (!合并保护(保护,模式组.完整保护)) return {文字状态::前提已变化};
        std::vector<正式含义模式视图> 成文视图;
        for (const auto& 模式 : 模式组.模式组) {
            if (!合并保护(保护,模式.保护)) return {文字状态::前提已变化};
            if(模式.结构!=已组织.目标句型)continue;
            const auto& 定义 = *模式.期望模板;
            成文视图.push_back({模式.正式,*定义.句型展开,定义.含义角色组,false,true});
        }
        if(成文视图.empty())return {文字状态::缺知识};
        const auto 对象身份=存在_.读取存在身份保护(所求->对象);
        if (对象身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (对象身份.前提已变化 || !合并保护(保护,对象身份.预期节点组)) return {文字状态::前提已变化};
        if (!对象身份.信息) return {文字状态::缺指称};
        using namespace 语言场景转换内部;
        const auto 取名=[&](稳定编码 概念) {
            return 读取概念当前名称完整(概念,目标.语言节点,词_,名称_,存在概念_,特征概念_);
        };
        const auto 对象名=取名(对象身份.信息->专属存在概念节点);
        const auto 类型名=取名(所求->类型);
        for (const auto* 名称 : {&对象名,&类型名}) {
            if (名称->状态==读取状态::额度不足 || 名称->状态==读取状态::工程未完成) throw std::bad_alloc{};
            if (名称->状态==读取状态::读取漂移) return {文字状态::前提已变化};
            if (名称->状态!=读取状态::已完成 || 名称->完整普通名称材料组.size()!=1) return {文字状态::缺名称};
        }
        bool 漂移=false;
        const auto 读名称=[&](std::string_view 字面,bool 特征槽)->std::optional<稳定编码> {
            const auto 词=词_.按规范化词面查询保护(目标.语言节点,严格UTF8字节精确规范化合同节点,std::string(字面));
            if (词.状态==新词条保护状态::资源失败) throw std::bad_alloc{};
            if (词.状态==新词条保护状态::前提已变化 || !合并保护(保护,词.完整保护)) {漂移=true;return {};}
            if (!词.信息) return {};
            const auto 名称=名称_.读取词条名称候选保护(词.信息->节点);
            if (名称.状态==N::资源失败 || 名称.状态==N::工程未完成 || 名称.状态==N::读取未完成) throw std::bad_alloc{};
            if (名称.状态==N::读取漂移 || 名称.状态==N::依赖已变化 || !合并保护(保护,名称.完整保护)) {
                漂移=true;return {};
            }
            std::set<稳定编码> 候选;
            for (const auto& 材料 : 名称.候选组) {
                const auto* 概念=std::get_if<概念名称关系信息>(&材料);
                if (!概念) continue;
                if (特征槽) {
                    const auto 类型=特征_.读取正式特征类型保护(概念->概念节点);
                    if (类型.状态==T::资源失败) throw std::bad_alloc{};
                    if (类型.状态==T::前提已变化 || !合并保护(保护,类型.保护)) {漂移=true;return {};}
                    if (类型.信息) 候选.insert(概念->概念节点);
                } else {
                    const auto 定义=存在概念_.读取普通存在概念定义保护(概念->概念节点);
                    if (定义.状态==正式概念读取状态::依赖未就绪) throw std::bad_alloc{};
                    if (定义.状态==正式概念读取状态::前提已变化 || !合并保护(保护,定义.完整保护组)) {
                        漂移=true;return {};
                    }
                    if (!定义.信息 || 定义.信息->种类!=存在概念种类::专属 || !定义.信息->对应存在节点) continue;
                    const auto 身份=存在_.读取存在身份保护(*定义.信息->对应存在节点);
                    if (身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
                    if (身份.前提已变化 || !合并保护(保护,身份.预期节点组)) {漂移=true;return {};}
                    if (身份.信息 && 身份.信息->专属存在概念节点==概念->概念节点)
                        候选.insert(身份.信息->存在节点);
                }
            }
            return 候选.size()==1 ? std::optional{*候选.begin()} : std::nullopt;
        };
        const auto 读角色 = [&](const 新语言结构含义角色& 声明, std::optional<std::string_view> 字面,
            std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
            if (!字面 && 范围.empty()) {
                if (声明.参数角色 == 角色::询求者)
                    return 正式强类型角色取材{C::存在,新绑定指称{I::存在,来源->含义.受话者,{}}};
                if (声明.参数角色 == 角色::受询者)
                    return 正式强类型角色取材{C::存在,新绑定指称{I::存在,来源->含义.说话者,{}}};
                return {};
            }
            if (!字面 || 范围.empty()) return {};
            const bool 特征槽 = 声明.参数角色 == 角色::特征类型;
            if (!特征槽 && 声明.参数角色 != 角色::主体) return {};
            const auto 对象 = 读名称(*字面, 特征槽);
            if (!对象) return {};
            return 正式强类型角色取材{特征槽 ? C::I64标量特征类型 : C::存在,
                新绑定指称{特征槽 ? I::特征类型 : I::存在,*对象,{}}};
        };
        const auto 角色成文 = [&](const 新语言结构含义角色& 声明,
            const 正式成文角色材料& 材料) -> std::optional<std::string> {
            const auto* 指称 = std::get_if<新表达指称>(&材料);
            const auto* 绑定 = 指称 ? std::get_if<新绑定指称>(指称) : nullptr;
            if (!绑定 || 有效(绑定->范围概念)) return {};
            if (声明.参数角色==角色::主体 && 绑定->类别==I::存在 && 绑定->节点==所求->对象)
                return 对象名.完整普通名称材料组.front().词条.规范化词面;
            if (声明.参数角色==角色::特征类型 && 绑定->类别==I::特征类型 && 绑定->节点==所求->类型)
                return 类型名.完整普通名称材料组.front().词条.规范化词面;
            return {};
        };
        using S = 表达模式匹配状态;
        const 关系概念类 登记;
        const 关系处理服务 关系(登记,存在_,特征_);
        bool 有多义正文 = false;
        auto 成文 = 按正式含义模板成文并回读(已组织.关系实例树,成文视图,角色成文,
            [&](std::string_view 正文) -> 正式含义文本解释结果 {
                const auto 独立模式 = 读填项模式(目标.语言节点,语言_,词_,true);
                if (独立模式.状态==文字状态::多义) {
                    有多义正文 = true;
                    return {S::含义未支持};
                }
                if (独立模式.状态!=文字状态::已生成且唯一回读 || !合并保护(保护,独立模式.完整保护))
                    return {S::前提变化};
                正式含义文本解释结果 结果;
                for (const auto& 模式 : 独立模式.模式组) {
                    if (!合并保护(保护,模式.保护)) return {S::前提变化};
                    const auto& 定义 = *模式.期望模板;
                    const 正式含义模式视图 视图{模式.正式,*定义.句型展开,定义.含义角色组,false,true};
                    auto 解释 = 解释正式特征取值填项(正文,视图,读角色,特征_,关系,{});
                    if (漂移 || 解释.状态==S::前提变化) return {S::前提变化};
                    if (解释.状态==S::停止 || 解释.状态==S::额度不足) return {解释.状态};
                    if (解释.状态!=S::已完成) continue;
                    for (auto& 候选 : 解释.候选组) {
                        auto& 关系实例树 = 候选.关系实例树;
                        const auto 根 = std::ranges::find(关系实例树.内容项组,
                            关系实例树.根.value().内容引用,&新关系出现::编号);
                        if (根==关系实例树.内容项组.end()) throw std::logic_error("formal expected value query root missing");
                        根->所用知识组 = {模式.节点,模式.结构};
                        结果.候选组.push_back(std::move(候选));
                    }
                }
                有多义正文 = 有多义正文 || 结果.候选组.size()>1;
                return 结果;
            });
        if (成文.状态==S::额度不足) throw std::bad_alloc{};
        if (成文.状态==S::前提变化) return {文字状态::前提已变化};
        if (成文.状态!=S::已完成 || !成文.独立回读)
            return {有多义正文 ? 文字状态::多义 : 文字状态::范围未支持};
        auto& 回读 = *成文.独立回读;
        if (!合并保护(保护,回读.关系读据)) return {文字状态::前提已变化};
        const auto 根 = std::ranges::find(回读.关系实例树.内容项组,
            回读.关系实例树.根.value().内容引用,&新关系出现::编号);
        if (根==回读.关系实例树.内容项组.end()) throw std::logic_error("readback query root missing");
        auto 知识 = 根->所用知识组;
        using P = 基础节点组追加状态;
        const auto 核验 = 全局基础数据集.核验联合节点预期(保护);
        if (核验 == P::资源失败) throw std::bad_alloc{};
        if (核验 == P::预期不符) return {文字状态::前提已变化};
        if (核验 != P::已完成) throw std::logic_error("expected value question evidence unavailable");
        return {文字状态::已生成且唯一回读,std::move(成文.正文),std::move(知识),
            std::move(回读.关系实例树),已组织.所用组织知识节点,std::move(保护)};
    }

    const auto 引文 = 可引用单句(原消息->UTF8正文);
    if (!引文) return {文字状态::缺指称};
    using N = 概念名称关系查询状态;
    using W = 新词条查询状态;
    const auto 字段 = 目标.被询内容.正式内容路径.front();
    const auto 名称组 = 名称_.查询概念名称(字段);
    if (名称组.状态 == N::资源失败) throw std::bad_alloc{};
    if (名称组.状态 == N::依赖已变化 || 名称组.状态 == N::读取漂移)
        return {文字状态::前提已变化};
    if (名称组.状态 == N::未找到) return {文字状态::缺名称};
    if (名称组.状态 != N::已找到) throw std::logic_error("formal field name read failed");
    std::optional<std::string> 字段名, 首选;
    bool 多名 = false;
    for (const auto 名称 : 名称组.名称关系节点组) {
        const auto 关系 = 名称_.获取名称关系(名称);
        if (关系.状态 == N::资源失败) throw std::bad_alloc{};
        if (关系.状态 != N::已找到 || !关系.信息) return {文字状态::前提已变化};
        const auto 词 = 词_.获取词条(关系.信息->词条节点);
        if (词.状态 == W::资源失败) throw std::bad_alloc{};
        if (词.状态 != W::已找到 || !词.信息) return {文字状态::前提已变化};
        if (词.信息->语言节点 != 目标.语言节点 || !可引用单句(词.信息->规范化词面)) continue;
        if (关系.信息->角色 == 概念名称角色::首选名称) 首选 = 词.信息->规范化词面;
        if (字段名 && *字段名 != 词.信息->规范化词面) 多名 = true;
        字段名 = 词.信息->规范化词面;
    }
    if (首选) 字段名 = 首选;
    else if (多名) return {文字状态::多义};
    if (!字段名) return {文字状态::缺名称};

    auto 成文模式 = 读填项模式(目标.语言节点, 语言_, 词_);
    if (成文模式.状态 != 文字状态::已生成且唯一回读) return {成文模式.状态};
    std::erase_if(成文模式.模式组,[&](const auto& m){return m.结构!=已组织.目标句型;});
    if (成文模式.模式组.empty()) return {文字状态::缺知识};
    if (成文模式.模式组.size() != 1) return {文字状态::多义};
    const auto& 选用 = 成文模式.模式组.front();
    const 模式材料 正向取材{{角色::主体, *引文}, {角色::特征类型, *字段名}};
    auto 正文 = 按模式成文(选用, 正向取材);

    // 独立解释重新读取所有适用的正式模式，仅使用实际正文、语种和当前窗口。
    const auto 读回模式 = 读填项模式(目标.语言节点, 语言_, 词_);
    if (读回模式.状态 != 文字状态::已生成且唯一回读) return {读回模式.状态};
    const std::array 会话{窗口->公开宿主会话};
    const auto 消息组 = 外设_->读取场景当前及指定接收记录(会话, {});
    if (消息组.状态 == 新外设事实状态::资源失败) throw std::bad_alloc{};
    if (消息组.状态 != 新外设事实状态::已完成) return {文字状态::前提已变化};
    const auto 先天 = 存在概念_.读取先天需求任务方法概念();
    if (先天.状态 != 正式结构操作状态::已读取 || !先天.信息)
        return {文字状态::前提已变化};
    std::optional<新表达结构组织结果> 反读;
    std::optional<原问引用> 原问;
    std::vector<稳定编码> 读回知识;
    bool 有匹配词面 = false;
    bool 有原句 = false;
    for (const auto& 模式 : 读回模式.模式组) {
        for (const auto& 匹配 : 解析完整模式(正文, 模式)) {
            if (!匹配.contains(角色::主体) || !匹配.contains(角色::特征类型)) continue;
            有匹配词面 = true;
            const auto 词 = 词_.按规范化词面查询(目标.语言节点, 严格UTF8字节精确规范化合同节点,
                std::string(匹配.at(角色::特征类型)));
            if (词.状态 == W::资源失败) throw std::bad_alloc{};
            if (词.状态 == W::未找到) continue;
            if (词.状态 != W::已找到 || !词.信息)
                throw std::logic_error("field question parsed word lookup failed");
            const auto 名称 = 名称_.读取词条名称候选保护(词.信息->节点);
            if (名称.状态 == N::资源失败) throw std::bad_alloc{};
            if (名称.状态 == N::依赖已变化 || 名称.状态 == N::读取漂移)
                return {文字状态::前提已变化};
            if (名称.状态 == N::未找到) continue;
            if (名称.状态 != N::已找到) throw std::logic_error("field question parsed names not completely read");
            std::optional<原问引用> 引用;
            for (const auto& M : 消息组.消息组) {
                if (!同窗(M) || 可引用单句(M.UTF8正文) != std::optional{匹配.at(角色::主体)}) continue;
                有原句 = true;
                auto 已取 = 读同源需求(M, 目标.语言节点, *外设_, *需求_, 语言_, 特征_);
                if (!已取) return {文字状态::缺指称};
                if (引用) return {文字状态::多义};
                引用 = std::move(已取);
            }
            if (!引用) continue;
            for (const auto& 候选 : 名称.候选组) {
                const auto* 正式名称 = std::get_if<概念名称关系信息>(&候选);
                if (!正式名称) continue;
                新正式字段询问目标 解释目标;
                解释目标.被询内容 = {引用->需求.节点, {正式名称->概念节点}};
                解释目标.需求范围概念 = 先天.信息->需求;
                解释目标.语言节点 = 目标.语言节点;
                解释目标.说话者 = 引用->含义.受话者;
                解释目标.受询者 = 引用->含义.说话者;
                auto 解释 = 组织枚举字段询问(解释目标, 正式读取);
                if (解释.状态 == 组织状态::前提已变化) return {文字状态::前提已变化};
                if (解释.状态 == 组织状态::多规则待选) return {文字状态::多义};
                if (解释.状态 != 组织状态::已组织) continue;
                if (反读) return {文字状态::多义};
                if (!合并保护(解释.完整保护, 名称.完整保护)) return {文字状态::前提已变化};
                反读 = std::move(解释);
                原问 = 引用;
                读回知识 = {模式.节点, 模式.结构};
            }
        }
    }
    if (!反读 || !原问) return {有原句 ? 文字状态::缺名称
        : 有匹配词面 ? 文字状态::缺指称 : 文字状态::缺知识};
    if (原问->消息.消息节点 != 原消息->消息节点 || 原问->需求.首次接收认知来源 != 首来源
        || 反读->关系实例树 != 已组织.关系实例树 || 反读->所用组织知识节点 != 已组织.所用组织知识节点)
        return {文字状态::前提已变化};
    auto 保护 = 已组织.完整保护;
    if (反读->目标句型!=已组织.目标句型 || 读回知识.back()!=反读->目标句型
        || !合并保护(保护, 成文模式.完整保护) || !合并保护(保护, 读回模式.完整保护)
        || !合并保护(保护, 反读->完整保护) || !合并保护(保护, 原问->保护))
        return {文字状态::前提已变化};
    using P = 基础节点组追加状态;
    const auto 完整 = 全局基础数据集.核验联合节点预期(保护);
    if (完整 == P::资源失败) throw std::bad_alloc{};
    if (完整 == P::预期不符) return {文字状态::前提已变化};
    if (完整 != P::已完成) throw std::logic_error("field question joint evidence not verifiable");
    return {文字状态::已生成且唯一回读, std::move(正文), std::move(读回知识),
        已组织.关系实例树, 已组织.所用组织知识节点, std::move(保护)};
}
} // namespace 海中鱼巣

#include "接收需求认知.服务.h"
#include "../装配.网页外设.h"
#include "../领域/结构.方法登记.h"
#include "../领域/结构.表达组织.h"
#include "../领域/结构.名称.h"
#include "../领域/结构.语言.h"
#include <algorithm>
#include "../领域/结构.自然句.h"
#include "../领域/结构.表达模式.h"

namespace 海中鱼巣 {
namespace {
using 引述码=基础数据::稳定码;
// 共同语境只交原窗可见、收件唯一的完整话语与当前交谈双方。
// 不接受已选模式、候选分段、D/E/Q、原关系实例或字段/答案。
struct 引述解 {
    引述码 句型{},模式{},基础疑问{},关系{},询问者{},受询者{},宿主域{},字段{},值域{},名称{};
    std::array<std::size_t,5> 止{};
    std::array<引述码,5> 词{};
};
bool 从正文解引述(新_基础数据集& 库,const 重构_表达模式类& 模式,const 重构_词条类& 词条,
    const 重构_名称类& 名称,const 重构_先天概念类& 图,重构_语言身份 语,重构_材料身份 合同,
    std::string_view 文,std::string_view 共同原句,引述码 说,引述码 听,
    基础数据::变化组& 联,引述解& 出,重构_结构回执& 回){
    using namespace 定键内部;
    using 码=引述码;
    auto 拒=[&](判 p){回.状态=p;return false;};
    auto 错=[&](答& r){回=std::move(r);if(回.状态==判::已读)回.状态=判::内部不一致;return false;};
    if(共同原句.empty() || 说==码{} || 听==码{} || 说==听)return 拒(判::材料缺失);
    // 整句引述必须原样出现。枚举所有可能开端，只逆查已登记的首词。
    std::vector<码> 首;
    for(auto p=文.find(共同原句);p!=文.npos;p=文.find(共同原句,p+1)){
        if(!p || p+共同原句.size()>=文.size())continue;
        auto w=词条.按片段查询(语,合同,文.substr(0,p));
        if(!w.信息){if(w.状态==判::未找到)continue;return 错(w);}
        首.push_back(w.信息->身份.编码);
    }
    if(首.empty())return 拒(判::未找到);
    auto 列=模式.按首词(库,语,首,联);
    if(!列.候选)return 错(列);
    auto 域=图.读取需求字段组();
    if(域.状态!=判::已读)return 错(域);
    std::optional<引述解> 唯一;
    for(const auto& 组:*列.候选){
        const auto& 型=*组.句型.信息;
        const auto& 片=组.模式.定义.组成;
        if(型.定义.标识!="SC-信息取值-填项")return 拒(判::范围未开放);
        if(型.基础疑问==码{} || 型.取值关系==码{} || 片.size()!=5 ||
           片[1].槽!="D" || 片[3].槽!="FT")return 拒(判::损坏);
        std::array<std::string,3> 固;
        for(std::size_t j=0;j<固.size();++j){
            auto w=词条.读取不可变键({片[2*j].词条});
            if(!w.键)return 错(w);
            if(w.键->语言!=语.编码 || w.键->合同!=合同.编码 ||
               w.键->原规范化词面.empty())return 拒(判::引用冲突);
            固[j]=std::move(w.键->原规范化词面);
        }
        const auto 左=固[0].size(),右=左+共同原句.size(),始=右+固[1].size();
        if(!文.starts_with(固[0]) || !文.substr(左).starts_with(共同原句) ||
           !文.substr(右).starts_with(固[1]) || !文.ends_with(固[2]))continue;
        const auto 止=文.size()-固[2].size();
        if(始>=止)continue;
        auto w=词条.按片段查询(语,合同,文.substr(始,止-始));
        if(!w.信息){if(w.状态==判::未找到)continue;return 错(w);}
        auto 名=名称.按词条(w.信息->身份);
        if(!名.项)return 错(名);
        for(const auto& n:*名.项){
            const auto* c=std::get_if<重构_概念身份>(&n.裁决.目标);
            if(!c || n.裁决.语言.编码!=语.编码)continue;
            auto 栏=域.定位需求栏(c->编码);
            if(!栏)continue;
            if(唯一)return 拒(判::重复);
            唯一.emplace(引述解{型.身份.编码,组.模式.身份.编码,型.基础疑问,型.取值关系,说,听,
                域.定义.at(栏->父).身份,c->编码,栏->范围,n.身份.编码,{左,右,始,止,文.size()},
                {片[0].词条,码{},片[2].词条,w.信息->身份.编码,片[4].词条}});
        }
    }
    if(!唯一)return 拒(判::未找到);
    for(auto& 条:域.保护.前提)联.前提.push_back(std::move(条));
    出=*唯一;return true;
}
}
重构_引述结果 字段询问语言服务::办理同窗引述(网页外设运行模块& 页,const 重构_承接输入& 入,
    const 重构_方法登记环境& 法,const 重构_原句环境& 环,const 重构_原句结果& 工,
    基础数据::稳定码 字段,const 重构_引述成文* 核读,基础数据::变化组* 联收,基础数据::稳定码 表达) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<重构_引述结果>([&](重构_引述结果& 回){
        auto 错=[&](答& r){
            if(r.状态==判::已读 || r.状态==判::新建 || r.状态==判::复用)回.状态=判::内部不一致;
            else static_cast<答&>(回)=std::move(r);
        };
        回.步骤=步::定位;
        if(字段==码{} || 工.来话==码{} || &法.图!=&环.图){回.状态=判::输入非法;return;}
        if(环.询问组织==码{} || 环.引述模式==码{} || 环.形式类型==码{} || 环.形式范围==码{}){
            回.状态=判::未初始化;return;
        }
                重构_原句结果 原;
        重构_交往内容 窗;
        基础数据::变化组 联;
        auto 收=页.重读新库来话(工.来话,入,环,原,法,&工,&联,&窗);
        if(收.状态!=判::已读)return 错(收);
        if(原.状态!=判::已读)return 错(原);
        const auto& 位=原.定位;
        回.状态=判::引用冲突;
        if(联.前提.empty() || !联.项.empty() || 原.待原问核验 || 原.需求==码{} ||
           原.需求!=原.缺项.原需求 || !原.缺项.三栏已定 || !原.缺项.许可取材() ||
           原.缺项.形式确定值特征==码{} || 字段==原.缺项.形式确定值特征 ||
           原.采用==码{} || 原.解析==码{} || 位.角色!=窗.原角色 || 位.主体!=窗.受话者 ||
           窗.说话者==码{} || 窗.受话者==码{} || 窗.说话者==窗.受话者)return;
        if(原.缺项.重述){
            const auto& D=*原.缺项.重述;
            if(!D.可询() || 字段!=D.当前询问().类型 ||
               D.主体!=窗.受话者 || D.原采用!=原.采用 || D.需求!=原.需求)return;
            auto 证=核原句重述(环,原,D,核读 ? &核读->正文 : nullptr);
            if(!证.读义 || !证.版本)return 错(证);
            const auto& 义=*证.读义;
            if(义.内场!=窗.内部场景 || 义.角色!=窗.原角色 || 义.发话者!=窗.说话者 ||
               义.主体!=窗.受话者 || 义.比较出处==码{} || 义.比较词!=环.相等词 ||
               义.目标域!=D.域 || 义.比较!=D.比较 || 义.固定算法!=D.固定算法)return;
            重构_引述成文 出;
            出.重述=证.版本;
            出.命题=重构_确认命题{义.主体,义.目标,义.类型,义.目标域,义.比较,义.固定算法,义.单位,
                义.比较词,义.比较出处,义.知识出处,义.名称,义.准确值};
            出.来源句=位.句.编码;出.组织=义.组织;出.句型=义.句型;
            出.逻辑[0].身份=窗.说话者;出.逻辑[1].身份=窗.受话者;
            出.逻辑[2].身份=D.需求;出.逻辑[3].身份=D.当前询问().类型;
            出.逻辑[4].查询范围=D.当前询问().域;
            出.原消息=原.来话;出.原文=位.原文.编码;出.解析=原.解析;出.采用=原.采用;
            出.态度=位.态度;出.内容=位.内容;出.指代=位.持有者指代;
            出.双方=位.角色;出.内窗=窗.内部场景;出.副本=窗.窗口副本;
            出.知识出处=义.知识出处;出.组织出处=义.比较出处;出.正文=义.正文;
            // 全部区间来自同一正文的独立求解。数量是准确数段，不能伪造一个词条或借原来话的范围。
            const auto& 止=义.止字节;
            if(止[6]>义.比较起字节 || 止[7]!=出.正文.size())return;
            auto 中=环.语言.按登记键查询("zh-CN");
            if(!中.信息)return 错(中);
            auto 合同=环.材料.读取规范化合同();
            if(!合同.信息)return 错(合同);
            constexpr std::array 标{"主体","","目标","","特征类型","","准确值","比较",""};
            std::size_t 起{};
            for(std::size_t i=0;i<标.size();++i){
                if(i==7 && 起<义.比较起字节){
                    auto 单位词=环.词条.按片段查询(中.信息->身份,合同.信息->字节精确.身份,
                        std::string_view(出.正文).substr(起,义.比较起字节-起));
                    if(!单位词.信息)return 错(单位词);
                    出.文面.push_back({起,义.比较起字节,单位词.信息->身份.编码,{},"单位"});
                    起=义.比较起字节;
                }
                const auto 末=i<7 ? 止[i] : i==7 ? 义.比较止字节 : 止[7];
                if(末<=起 || 末>出.正文.size())return;
                auto 段=std::string_view(出.正文).substr(起,末-起);
                码 W{};
                if(i==6){
                    if(段!=std::to_string(义.准确值))return;
                }else{
                    auto 词=环.词条.按片段查询(中.信息->身份,合同.信息->字节精确.身份,段);
                    if(!词.信息)return 错(词);
                    W=词.信息->身份.编码;
                    if(W==码{} || (i==7 && W!=义.比较词))return;
                }
                出.文面.push_back({起,末,W,{},标[i]});
                起=末;
            }
            出.原句起=位.界.起始;出.原句止=位.界.结束;
            auto 语=环.语言.按登记键查询("zh-CN");
            if(!语.信息)return 错(语);
            出.语种=语.信息->身份.编码;出.合同=原.原句取材->名称->合同.编码;
            auto 图=环.图.读取需求范围(重构_需求范围::被认知需求);
            if(图.状态!=判::已读)return 错(图);
            出.宿主范围=图.定义.at(208).身份;
            for(auto& 条:图.保护.前提)联.前提.push_back(std::move(条));
            if(表达!=码{}){
                重构_表达来源 载;
                if(!环.语言.按表达取源(表达,载,联,回))return;
                const auto* 问=std::get_if<重构_本问>(&载);
                if(!问 || 问->重述!=证.版本 || 问->补问==码{} || 问->原需求!=D.需求 ||
                   问->范围!=D.当前询问().域 || 问->字段!=字段 || 问->采用!=原.采用 ||
                   问->询问者!=窗.说话者 || 问->受询者!=窗.受话者 || 问->双方!=位.角色 ||
                   问->内场!=出.内窗 || 问->语言!=出.语种 || 问->宿主范围!=出.宿主范围)return;
                码 唯一{};
                if(!环.语言.查本问(*问,唯一,联,回))return;
                if(唯一!=表达){回.状态=判::前提变化;return;}
                出.问题=问->补问;出.表达=表达;
            }
            if(核读 && *核读!=出){回.状态=判::前提变化;return;}
            if(!同根复核(法.库,联,回))return;
            if(联收){
                if(!核读 || !联收->项.empty()){回.状态=判::输入非法;return;}
                for(auto& 条:联.前提)联收->前提.push_back(std::move(条));
            }
            回.候选.emplace(std::move(出));回.状态=判::已读;回.步骤=步::交付;
            return;
        }
        auto 域=环.图.读取需求字段组();
        if(域.状态!=判::已读)return 错(域);
        const auto 栏=域.定位需求栏(字段);
        if(!栏)return;
        const auto 范围=栏->范围;
        if(栏->父==1){
            if(字段!=环.形式类型 || 范围!=环.形式范围)return;
        }else{
            if(栏->父!=204 || 原.缺项.已取形式!=重构_目标形式::值 ||
               原.缺项.形式来源==码{} || std::count_if(环.补全载荷.begin(),环.补全载荷.end(),
               [&](const auto& x){return x.槽==static_cast<std::uint32_t>(栏->槽) && x.项目==字段 && x.范围==范围;})!=1)return;
        }
        for(auto& 条:域.保护.前提)联.前提.push_back(std::move(条));
        auto 组=环.组织.按码读取(环.询问组织);
        if(!组.信息)return 错(组);
        const auto& 规=*组.信息;
        if(组.身份!=环.询问组织 || 规.标识!="询问需求字段" || 规.用途!="疑问" ||
            规.条件!="需求字段内容状态" || 规.取材[2].参数!="需求字段值域概念" ||
            规.来源==码{} || 规.行<=0)return;
        auto 型=环.句型.处理({},{规.句型},nullptr,&联);
        if(!型.信息)return 错(型);
        auto 式=环.模式.按码读取({环.引述模式});
        if(!式.信息)return 错(式);
        const auto& 句=*型.信息;
        const auto& 锚=句.定义;
        const auto& 模=*式.信息;
        const auto& 定=模.定义;
        if(!锚.合法() || 锚.标识!="SC-信息取值-填项" || 锚.后续.size()!=3 ||
           句.身份.编码!=规.句型 || 定.句型!=规.句型 || 模.身份.编码!=环.引述模式 ||
           定.标识!="正式信息字段.同窗原句引述填项" || 模.行!=句.行 ||
           模.版本!=句.版本 || 模.原文.编码!=句.原文.编码 || 定.组成.size()!=5)return;
        auto 句源=环.句源.获取自然句(位.句);
        if(!句源.信息)return 错(句源);
        auto 文=环.材料.获取材料(位.原文);
        if(!文.信息)return 错(文);
        const auto& 引=文.信息->原文;
        if(句源.信息->语言.编码!=定.语种 || 句源.信息->身份.编码!=位.句.编码 ||
           句源.信息->范围!=位.界 || 句源.信息->原文.编码!=位.原文.编码 ||
           文.信息->用途!=重构_条款::接入原文 || 引.empty() || 位.界.起始!=0 ||
           位.界.结束!=std::count_if(引.begin(),引.end(),[](unsigned char c){return (c&0xc0)!=0x80;}))return;
        auto 合=环.材料.读取规范化合同();
        if(!合.信息)return 错(合);
        auto 列=环.字段名称.按概念({字段});
        if(!列.项)return 错(列);
        const 重构_名称信息* 名=nullptr;
        for(const auto& n:*列.项){
            if(n.裁决.语言.编码!=定.语种)continue;
            if(名){回.状态=判::重复;return;}
            名=&n;
        }
        if(!名){回.状态=判::材料缺失;return;}
        const auto* 类=std::get_if<重构_概念身份>(&名->裁决.目标);
        if(!类 || 类->编码!=字段 || 名->裁决.角色!=重构_名称角色::别名)return;
        重构_引述成文 出;
        if(句.基础疑问==码{} || 句.取值关系==码{} || 域.定义.at(栏->父).身份==码{})return;
        出.基础疑问=句.基础疑问;出.取值关系=句.取值关系;出.宿主范围=域.定义.at(栏->父).身份;
        if(表达!=码{}){
            // 以正式 E 独读原问题，不能仅由候选文面或反向的收件角色推出。
            重构_表达来源 实源;
            if(!环.语言.按表达取源(表达,实源,联,回))return;
            const auto* 问=std::get_if<重构_本问>(&实源);
            if(!问 || 问->原需求!=原.需求 || 问->宿主范围!=出.宿主范围 ||
               问->字段!=字段 || 问->范围!=范围 || 问->内场!=窗.内部场景 ||
               问->询问者!=窗.说话者 || 问->受询者!=窗.受话者 || 问->双方!=位.角色 ||
               问->采用!=原.采用 || 问->语言!=定.语种){回.状态=判::引用冲突;return;}
            码 唯一{};
            if(!环.语言.查本问(*问,唯一,联,回))return;
            if(唯一!=表达){回.状态=判::前提变化;return;}
            出.表达=表达;出.问题=问->补问;出.待求位=4;
        }
        出.原消息=原.来话;出.原文=位.原文.编码;出.解析=原.解析;出.采用=原.采用;
        出.态度=位.态度;出.内容=位.内容;出.指代=位.持有者指代;
        出.双方=位.角色;出.内窗=窗.内部场景;出.副本=窗.窗口副本;
        出.组织=组.身份;出.组织出处=规.来源;出.组织行=规.行;
        出.句型=定.句型;出.模式=模.身份.编码;出.语种=定.语种;
        出.合同=合.信息->字节精确.身份.编码;出.知识出处=模.原文.编码;
        出.名称=名->身份.编码;出.版本=模.版本;出.模式行=模.行;
        出.原句起=位.界.起始;出.原句止=位.界.结束;
        // 逻辑位由原组织与 SC 决定。X 是该处受约束的待求变量，无已知值身份。
        std::array<码,5> 实{窗.说话者,窗.受话者,原.需求,字段,码{}};
        for(std::size_t i=0;i<实.size();++i){
            const auto& 角=i<2 ? 锚.位置[i] : 锚.后续[i-2];
            出.逻辑[i]={角.局部,规.对应[i],实[i],i==4 ? 范围 : 码{}};
        }
        回.步骤=步::核验;
        // 正向组织不借用传入分段；正文反解完成后再比较原始工作材料。
        for(std::size_t i=0;i<定.组成.size();++i){
            const auto& 部=定.组成[i];
            码 W=部.词条,源句{};
            std::string 面;
            if(i==1){
                if(W!=码{} || 部.槽!="D" || 部.角色!=出.逻辑[2].局部)return;
                面=引;源句=位.句.编码;
            }else{
                if(i==3){
                    if(W!=码{} || 部.槽!="FT" || 部.角色!=出.逻辑[3].局部)return;
                    W=名->裁决.词条.编码;
                }else if(W==码{} || !部.槽.empty() || !部.角色.empty())return;
                auto 词=环.词条.读取不可变键({W});
                if(!词.键)return 错(词);
                if(词.键->合同!=出.合同 || 词.键->语言!=出.语种 || 词.键->原规范化词面.empty())return;
                面=std::move(词.键->原规范化词面);
            }
            const auto 起=出.正文.size();
            出.正文+=面;
            出.文面.push_back({起,出.正文.size(),W,源句,部.角色});
        }
        if(表达!=码{}){
            引述解 解{};
            if(!从正文解引述(法.库,环.模式,环.词条,环.字段名称,环.图,{句源.信息->语言.编码},
                合.信息->字节精确.身份,核读 ? 核读->正文 : 出.正文,原.唯一同窗引文,
                窗.说话者,窗.受话者,联,解,回))return;
            // 同一引文唯一定位原接收，沿独读的认知关系归到 D。E/Q 仅在此作结果比对。
            if(原.唯一同窗引文!=引 || 解.句型!=出.句型 || 解.模式!=出.模式 ||
               解.基础疑问!=出.基础疑问 || 解.关系!=出.取值关系 || 解.宿主域!=出.宿主范围 ||
               解.询问者!=出.逻辑[0].身份 || 解.受询者!=出.逻辑[1].身份 ||
               原.需求!=出.逻辑[2].身份 || 解.字段!=出.逻辑[3].身份 || 解.名称!=出.名称 ||
               解.值域!=出.逻辑[4].查询范围 || 出.逻辑[4].身份!=码{} || 出.待求位!=4)return;
            for(std::size_t i=0;i<解.止.size();++i)
                if(解.止[i]!=出.文面[i].止 || 解.词[i]!=出.文面[i].词)return;
        }
        if(核读 && *核读!=出){回.状态=判::前提变化;return;}
        if(!同根复核(法.库,联,回))return;
        if(联收){
            if(!核读 || !联收->项.empty()){回.状态=判::输入非法;return;}
            for(auto& 条:联.前提)联收->前提.push_back(std::move(条));
        }
        回.候选.emplace(std::move(出));
        回.状态=判::已读;回.步骤=步::交付;
    });
}

// 只在真实表达动作登记后调用。成文是本次 X 的交付材料，不能用生成成功代替入尾。
bool 字段询问语言服务::签发本问成文(网页外设运行模块& 页,const 重构_承接输入& 入,
    const 重构_方法登记环境& 法,const 重构_原句环境& 环,const 重构_原句结果& 工,
    const 重构_引述成文& 原,const 重构_外设窗口& 窗,基础数据::稳定码 X,
    const 基础数据::变化组& 前,重构_出站语言取材& 出,重构_结构回执& 回) {
    using namespace 定键内部;
    using namespace 基础数据;
    auto 拒=[&](判 p){失败(回,p);return false;};
    if(X==稳定码{} || 原.表达==稳定码{} || !原.原问用途齐() || (!原.重述 && 原.文面.size()<2) || 前.前提.empty() ||
       !前.项.empty() || 出.原库!=&法.库)return 拒(判::输入非法);
    auto 解=[&](const std::string& 正文,变化组& 联,重构_疑问材料& 果){
        auto 核读=原;
        核读.正文=正文;
        auto 读=办理同窗引述(页,入,法,环,工,原.逻辑[3].身份,&核读,&联,原.表达);
        if(!读.候选)return 拒(读.状态);
        const auto& a=*读.候选;
        果={X,a.组织,a.句型,a.模式,a.语种,a.双方,a.逻辑[0].身份,a.逻辑[1].身份,
            a.采用,a.重述 ? a.来源句 : a.文面.at(1).原句,a.名称,a.基础疑问,a.取值关系,a.逻辑[2].身份,
            a.宿主范围,a.逻辑[3].身份,a.逻辑[4].查询范围,a.待求位,a.正文,a.命题};
        return true;
    };
    auto 组=前;
    重构_疑问材料 材;
    重构_疑问出现 初;
    if(!解(原.正文,组,材) || !环.实例.本问出现(原.表达,&材,初,组,回))return false;
    if(初.材料!=材)return 拒(判::引用冲突);
    if(!组.项.empty()){
        if(!准备发表(组,回))return false;
        const auto 总=组.项.size();
        if(!核发表(法.库.发布({std::move(组)}),总,回))return false;
        初.表达=回.发表->映射.at(0).编码;
        初.内容=回.发表->映射.at(1).编码;
    }
    // 丢弃首次查无前提，按 E 重新取得实际字节和关系，不向反解器传入关系或分段。
    auto 联=前;
    重构_疑问出现 实;
    重构_疑问材料 还;
    if(!环.实例.本问出现(原.表达,nullptr,实,联,回) || !解(实.材料.正文,联,还))return false;
    if(实.表达!=初.表达 || 实.内容!=初.内容 || 实.场景!=初.场景 ||
       还!=实.材料 || 还!=材)return 拒(判::前提变化);
    读取结果 证;
    if(!取保护(法.库,读取请求{{读取项{宿主字段项{还.语种,环.语言.键_[3]}},
            读取项{按码项{种类::节点,还.组织}}}},证,联,回)
       || !同根复核(法.库,联,回))return false;
    出.语言={还.语种};出.语言场景=实.场景;出.来源=X;出.具体表达=实.表达;
    出.所用组织知识=还.组织;出.关系实例树=实.内容;出.正文字段=实.正文键;
    出.交互场景=窗.场景;出.窗口=窗.窗口;出.交互者=还.答方;出.表达需求=原.表达;
    出.候选话语原文=std::move(还.正文);出.原始读据=std::move(联.前提);
    return true;
}
} // namespace 海中鱼巣

#include "初始化.语法.h"
#include "取材.词序.h"
#include <charconv>

namespace 海中鱼巣 {
namespace {
using namespace 定键内部;
using 重述码=基础数据::稳定码;
struct 重述词义 {
    重述码 名{},所指{},单位{};
    std::string 面;
    std::int64_t 下{},上{};
    std::string 单位面{};
};
struct 重述词域 {
    std::array<std::vector<重述词义>,3> 组;
    重构_单值问式 式;
    const 重构_根目标类* 比较服务{};
};
bool 取重述词域(const 重构_原句环境& 环,const 重构_重述语境& 境,重述词域& 域,答& 回){
    using 码=重述码;
    auto 错=[&](答& r){回=std::move(r);if(回.状态==判::已读)回.状态=判::内部不一致;return false;};
    回.状态=判::材料缺失;
    if(境.角色==码{} || 境.内场==码{} || 境.发话者==码{} || 境.受话者==码{} ||
       境.发话者==境.受话者 || 境.受话规则==码{} || 环.引述模式==码{})return false;
    // 仅沿已有来源取同库原件。字段填项的角色、关系和模式不用于确认。
    auto 式=环.模式.按码读取({环.引述模式});
    if(!式.信息)return 错(式);
    auto 读=重构_语法初始化::取单值问式(环.语言,环.材料,环.词条,式.信息->原文,false);
    if(!读.问式)return 错(读);
    if(!环.比较服务){回.状态=判::未初始化;return false;}
    auto 核=重构_语法初始化::核显式比较(环.语言,环.材料,环.词条,环.相等词,false,*读.问式,环.组织);
    if(核.状态!=判::已读)return 错(核);
    域.式=std::move(*读.问式);
    域.比较服务=环.比较服务;
    const auto& 据=境.共同;
    auto 代=境.指代.获取定义({境.受话规则});
    if(!代.信息)return 错(代);
    回.状态=判::引用冲突;
    if(据.合同.编码!=域.式.合同 || 代.信息->声明.规格.规则!=指代声明规则::作用域受话者)return false;
    auto 组=环.名称.按指代(代.信息->身份);
    if(!组.项)return 错(组);
    auto 加=[&](const 重构_名称信息& 名,std::size_t i,重述词义 项){
        auto W=环.词条.读取不可变键(名.裁决.词条);
        if(!W.键)return 错(W);
        if(W.键->语言!=域.式.语种 || W.键->合同!=域.式.合同 || W.键->原规范化词面.empty())return false;
        项.名=名.身份.编码;项.面=W.键->原规范化词面;
        域.组[i].push_back(std::move(项));return true;
    };
    for(const auto& 名:*组.项){
        if(名.裁决.语言.编码!=域.式.语种 || 名.裁决.角色!=重构_名称角色::首选名称)continue;
        const auto* 规=std::get_if<重构_指代命名依据>(&名.裁决.目标);
        if(!规 || 规->定义!=代.信息->身份 || !加(名,0,{{},境.受话者}))return false;
    }
    for(const auto& [W,列]:据.名称){
        for(const auto& 名:列){
            const auto* C=std::get_if<重构_概念身份>(&名.裁决.目标);
            if(!C || 名.裁决.语言.编码!=域.式.语种)continue;
            if(名.裁决.词条.编码!=W)return false;
            auto e=据.投影.专属存在.find(C->编码);
            if(e!=据.投影.专属存在.end() && !加(名,1,{{},e->second}))return false;
            auto f=据.投影.标量.find(C->编码);
            if(f==据.投影.标量.end())continue;
            const auto& 型=f->second;
            if(型.材料!=重构_特征材料::I64标量 || !型.单位)continue;
            重述词义 量{{},C->编码,型.单位->编码,{},型.下界,型.上界};
            auto 单位组=环.名称.按概念(*型.单位);
            if(!单位组.项 && 单位组.状态!=判::未找到)return 错(单位组);
            std::string 别名;
            std::size_t 别名数{};
            if(单位组.项)for(const auto& 单:*单位组.项){
                if(单.裁决.语言.编码!=域.式.语种)continue;
                auto 指=std::get_if<重构_概念身份>(&单.裁决.目标);
                if(!指 || 指->编码!=量.单位)return false;
                auto 词=环.词条.读取不可变键(单.裁决.词条);
                if(!词.键)return 错(词);
                if(词.键->合同!=域.式.合同 || 词.键->语言!=域.式.语种 || 词.键->原规范化词面.empty())return false;
                if(单.裁决.角色==重构_名称角色::首选名称){
                    if(!量.单位面.empty())return false;
                    量.单位面=词.键->原规范化词面;
                }else if(单.裁决.角色==重构_名称角色::别名){
                    auto 反向=环.名称.按词条(单.裁决.词条);
                    if(!反向.项)return 错(反向);
                    if(反向.项->size()==1 && 反向.项->front().身份.编码==单.身份.编码){
                        别名=词.键->原规范化词面;++别名数;
                    }
                }
            }
            if(量.单位面.empty() && 别名数==1)量.单位面=别名;
            if(!加(名,2,std::move(量)))return false;
        }
    }
    for(auto& 组词:域.组)if(组词.empty()){回.状态=判::材料缺失;return false;}
    return true;
}

// 文面给出十进制整数。H-AGR-FTUNIT-01 只允许从同一 FT 恢复唯一正式单位。
void 解重述(const 重述词域& 域,const 重构_重述语境& 境,std::string_view 文,重构_重述候选& 回){
    const auto& 固=域.式.面;
    回.状态=判::未找到;
    if(!文.ends_with(固[3]))return;
    const auto 比较止=文.size()-固[3].size();
    if(域.式.比较面.empty() || 域.式.引介.empty() || !文.substr(0,比较止).ends_with(域.式.比较面))return;
    const auto 尾=比较止-域.式.比较面.size();
    std::optional<重构_重述读义> 实;
    for(const auto& h:域.组[0]){
        const bool 助=!域.式.求助引介.empty() && 文.starts_with(h.面+域.式.求助引介);
        const auto& 引=助 ? 域.式.求助引介 : 固[0];
        if(!文.starts_with(h.面+引))continue;
        auto a=h.面.size()+引.size();
        for(const auto& e:域.组[1]){
            if(!文.substr(a).starts_with(e.面+固[1]))continue;
            auto b=a+e.面.size()+固[1].size();
            for(const auto& c:域.组[2]){
                if(!文.substr(b).starts_with(c.面+域.式.引介))continue;
                auto p=b+c.面.size()+域.式.引介.size();
                if(p>=尾)continue;
                std::int64_t 量{};
                const auto [止,误]=std::from_chars(文.data()+p,文.data()+尾,量);
                if(误!=std::errc{} || 量<c.下 || 量>c.上)continue;
                const auto 数止=static_cast<std::size_t>(止-文.data());
                if(数止!=尾 && 文.substr(数止,尾-数止)!=c.单位面)continue;
                if(实){回.状态=判::重复;return;}
                实.emplace(重构_重述读义{境.角色,境.内场,境.发话者,h.所指,e.所指,c.所指,c.单位,域.式.出处,
                    量,{h.名,e.名,c.名},{h.面.size(),a,a+e.面.size(),b,b+c.面.size(),p,数止,文.size()},std::string(文)});
                实->求助问=助;
            }
        }
    }
    if(!实)return;
    auto 条=域.比较服务->按值核单点等义({实->类型},实->准确值,实->单位);
    if(!条.信息){static_cast<答&>(回)=std::move(条);return;}
    实->比较=条.信息->条件.编码;
    实->固定算法=条.信息->固定.身份.编码;
    实->目标域=条.信息->参照.身份.编码;
    实->组织=实->求助问 ? 域.式.求助组织 : 域.式.组织;实->句型=域.式.句型;
    实->比较出处=域.式.比较出处;
    实->比较词=域.式.相等词;
    实->比较起字节=尾;实->比较止字节=比较止;
    回.读义=std::move(实);回.状态=判::已读;
}
}
重构_重述候选 字段询问语言服务::解单值确认(const 重构_原句环境& 环,const 重构_重述语境& 境,std::string_view 文) noexcept {
    return 受理<重构_重述候选>([&](重构_重述候选& 回){
        重述词域 域;
        if(取重述词域(环,境,域,回))解重述(域,境,文,回);
    });
}
重构_重述候选 字段询问语言服务::拟单值确认(const 重构_原句环境& 环,const 重构_重述语境& 境,
    const 重构_单值重述材料& 源) noexcept {
    return 受理<重构_重述候选>([&](重构_重述候选& 回){
        using 码=重述码;
        回.状态=判::材料缺失;
        for(auto id:{源.需求,源.原采用,源.原场景,源.主体,源.目标,源.类型,源.单位,源.域,源.比较,
            源.固定算法,源.形式答据,源.域答据,源.比较答据,源.确认特征,源.求助特征,源.确认类型,源.求助类型})if(id==码{})return;
        if(!源.可询() || 源.主体!=境.受话者 || 源.原场景!=境.语言场景){回.状态=判::前提变化;return;}
        重述词域 域;
        if(!取重述词域(环,境,域,回))return;
        std::array<码,3> 目标{源.主体,源.目标,源.类型};
        std::string 文;
        for(std::size_t i=0;i<目标.size();++i){
            const 重述词义* 选=nullptr;
            for(const auto& 项:域.组[i])if(项.所指==目标[i]){
                if(选){回.状态=判::重复;return;}
                选=&项;
            }
            if(!选){回.状态=判::未找到;return;}
            if(i==2 && (选->单位!=源.单位 || 源.准确值<选->下 || 源.准确值>选->上)){
                回.状态=判::引用冲突;return;
            }
            文+=选->面;
            if(i==2)文+=域.式.引介+std::to_string(源.准确值)+选->单位面;
            else 文+=(i==0 && 源.下一项()==重构_反馈缺项::求助 ? 域.式.求助引介 : 域.式.面[i]);
        }
        文+=域.式.比较面;文+=域.式.面[3];
        解重述(域,境,文,回);
        if(!回.读义)return;
        const auto& 义=*回.读义;
        if(义.主体!=源.主体 || 义.目标!=源.目标 || 义.类型!=源.类型 || 义.单位!=源.单位 || 义.准确值!=源.准确值){
            回.读义.reset();回.状态=判::引用冲突;return;
        }
        // 仅比较正文独读所得结果，不从 D 回填条件。
        if(义.比较!=源.比较 || 义.固定算法!=源.固定算法 || 义.目标域!=源.域 || 义.比较词!=环.相等词){
            回.读义.reset();回.状态=判::范围未开放;
        }
    });
}
}

namespace 海中鱼巣 {
std::optional<重构_显式肯否> 字段询问语言服务::取显式肯否(
    const 重构_窗口消息结果& 收,const 重构_回复取材& 据) noexcept {
    using 码=基础数据::稳定码;
    using 向=重构_消息方向;
    if(!收.信息 || !收.回应)return {};
    const auto& M=*收.信息;
    const auto& O=收.回应->输出;
    const auto& S=收.回应->实发;
    if(M.方向!=向::接收 || O.方向!=向::输出 || S.方向!=向::发送 ||
       M.身份==O.身份 || S.身份==O.身份 || M.身份==S.身份 ||
       M.关联输出!=O.身份 || S.关联输出!=O.身份 || O.关联问题!=码{} ||
       O.答复原消息!=码{} || O.答复正式表达!=码{} || S.序号!=O.序号 ||
       O.原文!=S.原文 || M.原文!=据.来文 || O.原文!=据.出文 ||
       O.时间<=0 || O.时间>S.时间 || S.时间>M.时间 ||
       M.时间!=据.来话时间 || O.时间!=据.出站时间 || S.时间!=据.实发时间 ||
       据.发话人==据.受话人)return {};
    for(auto id:{据.原角色,据.内场,据.窗口副本,据.发话人,据.受话人,据.外场,据.窗口,
        据.来文,据.出文,M.身份,O.身份,S.身份,O.表达需求})if(id==码{})return {};
    for(auto 件:{&M,&O,&S})if(件->场景!=据.外场 || 件->窗口!=据.窗口)return {};
    // 不删改标点，不按子串、孤立“是”或最近问句推断。原命题及内容版本另核。
    const bool 助=M.正文=="需要帮助。" || M.正文=="不需要帮助。";
    if(!助 && M.正文!="确认。" && M.正文!="不确认。")return {};
    return 重构_显式肯否{M.身份,O.身份,S.身份,O.表达需求,据.原角色,据.内场,
        据.发话人,据.受话人,助 ? M.正文=="需要帮助。" : M.正文=="确认。",助};
}

重构_重述候选 字段询问语言服务::核原句重述(const 重构_原句环境& 环,const 重构_原句结果& 原,
    const 重构_单值重述材料& D,const std::string* 实文) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<重构_重述候选>([&](重构_重述候选& 回){
        回.状态=判::材料缺失;
        if(!环.指代 || !原.原句取材 || !原.原句取材->名称 || 原.来话==码{} || 原.待原问核验)return;
        const auto& 取=*原.原句取材;
        const auto& 证=*取.名称;
        回.状态=判::引用冲突;
        if(原.需求!=D.需求 || 原.采用!=D.原采用 || 原.语言场景!=D.原场景 ||
           原.定位.主体!=D.主体 || 原.定位.目标!=D.目标 || 原.定位.特征类型!=D.类型 ||
           原.定位.角色!=取.原角色 || 原.解析!=取.解析.编码 || 取.来源.接收消息节点!=原.来话 ||
           取.说话者!=D.主体 || 取.语境==码{} || 取.候选.size()!=1)return;
        const auto& 选=取.候选.front();
        if(!选.说话者规则 || 选.现实目标.size()!=1 || !选.现实目标.contains(D.目标) ||
           选.类型候选.size()!=1 || !选.类型候选.contains(D.类型))return;
        const auto i=证.指代目标.find(选.说话者规则->编码);
        if(i==证.指代目标.end() || i->second.声明.规格.规则!=指代声明规则::作用域说话者)return;
        auto 规=i->second.声明.规格;
        规.规则=指代声明规则::作用域受话者;
        auto 听=环.指代->按规格读取(规);
        if(!听.信息){static_cast<答&>(回)=std::move(听);return;}
        const 重构_重述语境 境{取.原角色,取.语境,取.受话者,取.说话者,原.语言场景,证,*环.指代,听.信息->身份.编码};
        回=实文 ? 解单值确认(环,境,*实文) : 拟单值确认(环,境,D);
        if(回.读义){
            const auto& H=*回.读义;
            if(!D.可询() || H.求助问!=(D.下一项()==重构_反馈缺项::求助) || H.主体!=D.主体 || H.目标!=D.目标 || H.类型!=D.类型 || H.单位!=D.单位 ||
               H.准确值!=D.准确值 || H.目标域!=D.域 || H.比较!=D.比较 || H.固定算法!=D.固定算法 ||
               H.比较词!=环.相等词 || H.组织==码{} || H.句型==码{}){
                回.读义.reset();回.状态=判::引用冲突;return;
            }
        }
        if(回.状态==判::已读 && 回.读义)回.版本.emplace(重构_本问::内容版本{D.主体,D.目标,D.类型,D.形式答据,D.域答据,
            D.比较答据,D.域,D.比较,D.固定算法,D.单位});
    });
}
}
