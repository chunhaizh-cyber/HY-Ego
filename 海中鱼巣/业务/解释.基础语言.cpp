#include "解释.基础语言.h"
#include "转换.语言场景共同.h"

#include "新_世界树类.h"
#include "../领域/新_场景类.h"
#include "../领域/新_存在类.h"

#ifdef HY_EGO_DEBUG_LOG_LANGUAGE_INPUT_PHASE
#include "../核心/日志系统.h"
#include <atomic>
#include <chrono>
#include <exception>
#endif

#include <algorithm>
#include <array>
#include <charconv>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <new>
#include <set>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace 海中鱼巣 {
namespace {
#ifdef HY_EGO_DEBUG_LOG_LANGUAGE_INPUT_PHASE
std::atomic_uint64_t 含义图诊断序号{0};
class 含义图阶段观察 final {
public:
    explicit 含义图阶段观察(稳定编码 语言) noexcept
        : 序号_(含义图诊断序号.fetch_add(1, std::memory_order_relaxed) + 1),
          语言_(语言), 开始_(std::chrono::steady_clock::now()), 上次_(开始_) {}
    ~含义图阶段观察() noexcept { 记录(L"含义图入口离开", std::uncaught_exceptions()); }
    void 记录(const wchar_t* 阶段, int 状态 = -1, std::size_t 数量 = 0, 稳定编码 根知识 = {}) noexcept {
        if (序号_ > 64 || 条数_ >= 128) return;
        ++条数_;
        try {
            const auto 当前 = std::chrono::steady_clock::now();
            std::wostringstream 文本;
            文本 << L"图调用序号=" << 序号_ << L"；语言=" << 语言_.值
                << L"；阶段=" << 阶段 << L"；状态或离开时异常展开数=" << 状态
                << L"；数量=" << 数量 << L"；根知识=" << 根知识.值
                << L"；累计毫秒=" << std::chrono::duration_cast<std::chrono::milliseconds>(当前 - 开始_).count()
                << L"；阶段间隔毫秒=" << std::chrono::duration_cast<std::chrono::milliseconds>(当前 - 上次_).count();
            上次_ = 当前;
            (void)调试日志<调试切片::LANGUAGE_INPUT_PHASE>(L"含义图解释", L"解释单句含义图实现", 文本.str());
        } catch (...) {} // 只隔离诊断失败，不消费原解释异常。
    }
private:
    std::uint64_t 序号_;
    std::size_t 条数_ = 0;
    稳定编码 语言_;
    std::chrono::steady_clock::time_point 开始_, 上次_;
};
#endif
using 语言场景转换内部::解释读取依据;
using 采集状态=语言场景转换内部::读取状态;

新语言知识候选列表结果 读取解释知识(稳定编码 lang,std::size_t limit,
    const 新_语言类& service,const 新_词类& words,const 概念_存在类& es,语言解释读取模式 mode) {
    if(mode==语言解释读取模式::显式额度)return service.枚举语言知识候选(lang,limit,words,es);
    const auto p=service.读取解释资源保护(lang,words,es);
    if(p.状态==新语言解释资源保护状态::已读取)return {新语言知识状态::已完成,p.候选知识组};
    return {p.状态==新语言解释资源保护状态::前提已变化 ? 新语言知识状态::读取漂移:
        p.状态==新语言解释资源保护状态::资源失败 ? 新语言知识状态::工程未完成:新语言知识状态::引用不可读,{}};
}

struct 原文标量 final {
    std::vector<std::uint32_t> 码点;
    std::vector<std::size_t> 字节边界{0};
};

std::optional<原文标量> 解码标准UTF8(const std::string& 原文) {
    原文标量 结果;
    for (std::size_t i = 0; i < 原文.size();) {
        const auto 首 = static_cast<unsigned char>(原文[i]);
        std::size_t 长度 = 0;
        std::uint32_t 值 = 0, 最小值 = 0;
        if (首 < 0x80) { 长度 = 1; 值 = 首; }
        else if (首 >= 0xC2 && 首 <= 0xDF) { 长度 = 2; 值 = 首 & 0x1F; 最小值 = 0x80; }
        else if (首 >= 0xE0 && 首 <= 0xEF) { 长度 = 3; 值 = 首 & 0x0F; 最小值 = 0x800; }
        else if (首 >= 0xF0 && 首 <= 0xF4) { 长度 = 4; 值 = 首 & 0x07; 最小值 = 0x10000; }
        else return std::nullopt;
        if (长度 > 原文.size() - i) return std::nullopt;
        for (std::size_t j = 1; j < 长度; ++j) {
            const auto 后 = static_cast<unsigned char>(原文[i + j]);
            if ((后 & 0xC0) != 0x80) return std::nullopt;
            值 = (值 << 6) | (后 & 0x3F);
        }
        if ((长度 > 1 && 值 < 最小值) || 值 > 0x10FFFF
            || (值 >= 0xD800 && 值 <= 0xDFFF)) return std::nullopt;
        i += 长度;
        结果.码点.push_back(值);
        结果.字节边界.push_back(i);
    }
    return 结果;
}

bool 有效范围(解释原文范围 范围, std::size_t 总长) noexcept {
    return 范围.起始标量 < 范围.结束标量 && 范围.结束标量 <= 总长;
}

bool 不支持的句面(const 原文标量& 原文) {
    for (auto c : 原文.码点) {
        if (c <= 0x20 || c == 0x7F || c == 0xFEFF || c == 0xFFFD
            || c == 0x3002 || c == 0xFF01 || c == 0xFF1F
            || c == 0xFF0C || c == 0x3001 || c == 0xFF1B
            || c == 0xFF1A || c == 0x201C || c == 0x201D
            || c == 0x2018 || c == 0x2019 || c == 0x300A
            || c == 0x300B || c == 0x300C || c == 0x300D
            || c == '?' || c == '!' || c == ',' || c == ';'
            || c == ':' || c == '(' || c == ')'
            || c == '\'' || c == '"' || c == '[' || c == ']') return true;
    }
    return false;
}

bool 角色是(const 新语言知识角色定义& 角色, std::int64_t 编号,
    新语言知识角色种类 种类, 新语言知识角色类别 类别) {
    return 角色.局部编号 == 编号 && 角色.种类 == 种类
        && 角色.数量 == 新语言知识角色数量::单项
        && 角色.必要约束组.size() == 1
        && 角色.必要约束组.front().被约束角色 == 编号
        && 角色.必要约束组.front().允许类别组
            == std::vector<新语言知识角色类别>{类别};
}

using 语言场景转换内部::知识相同;
using 语言场景转换内部::知识列表相同;
using 语言场景转换内部::特征概念关系相同;

template<class 状态类型>
状态类型 映射语言状态(新语言查询状态 状态) {
    switch (状态) {
    case 新语言查询状态::未找到: return 状态类型::引用不可读;
    case 新语言查询状态::输入不合法: return 状态类型::输入拒绝;
    case 新语言查询状态::资源失败: return 状态类型::工程未完成;
    default: return 状态类型::内部不一致;
    }
}
基础语言输入状态 映射知识状态(新语言知识状态 状态) {
    switch (状态) {
    case 新语言知识状态::未找到: return 基础语言输入状态::缺规则;
    case 新语言知识状态::额度不足: return 基础语言输入状态::额度不足;
    case 新语言知识状态::工程未完成: return 基础语言输入状态::工程未完成;
    case 新语言知识状态::输入拒绝: return 基础语言输入状态::输入拒绝;
    case 新语言知识状态::内部不一致: return 基础语言输入状态::内部不一致;
    case 新语言知识状态::读取漂移: return 基础语言输入状态::读取漂移;
    default: return 基础语言输入状态::引用不可读;
    }
}
基础语言输入状态 映射名称状态(概念名称关系查询状态 状态) {
    switch (状态) {
    case 概念名称关系查询状态::未找到: return 基础语言输入状态::缺名称;
    case 概念名称关系查询状态::资源失败:
    case 概念名称关系查询状态::工程未完成: return 基础语言输入状态::工程未完成;
    case 概念名称关系查询状态::结构不一致: return 基础语言输入状态::内部不一致;
    case 概念名称关系查询状态::依赖已变化:
    case 概念名称关系查询状态::读取漂移: return 基础语言输入状态::读取漂移;
    default: return 基础语言输入状态::引用不可读;
    }
}

std::optional<语言名称候选读回> 读取强类型名称(稳定编码 节点,
    稳定编码 词条, const 概念_名称关系类& 名称服务,
    const 概念_存在类& 存在概念服务, const 概念_特征类& 特征概念服务,
    基础语言输入状态& 失败状态,解释读取依据* 依据=nullptr) {
    失败状态 = 基础语言输入状态::引用不可读;
    const 概念名称候选正式信息* 已读=nullptr;
    if(依据) {
        auto 组=std::find_if(依据->名称候选依据组.begin(),依据->名称候选依据组.end(),[&](const auto&x){return x.词条节点==词条;});
        if(组==依据->名称候选依据组.end()){(void)依据->读名称(词条);组=std::find_if(依据->名称候选依据组.begin(),依据->名称候选依据组.end(),[&](const auto&x){return x.词条节点==词条;});}
        if(组!=依据->名称候选依据组.end())for(const auto& x:组->完整候选组)
            if(std::visit([](const auto&v){return v.节点;},x)==节点){已读=&x;break;}
        if(!已读)return std::nullopt;
    }
    const auto 指代 = 依据 ? (std::holds_alternative<指代名称关系信息>(*已读)
        ? 指代名称读取结果{指代名称读取状态::已读取,std::get<指代名称关系信息>(*已读)}
        : 指代名称读取结果{指代名称读取状态::未找到,{}}):名称服务.获取指代名称关系(节点);
    if (指代.状态 == 指代名称读取状态::已读取) {
        if (!指代.信息
            || 指代.信息->词条.节点 != 词条
            || 指代.信息->词条.语言节点 != 指代.信息->语言.节点
            || 指代.信息->概念.节点 == 稳定编码{}) return std::nullopt;
        return 语言名称候选读回{*指代.信息};
    }
    if (指代.状态 != 指代名称读取状态::未找到) {
        if (指代.状态 == 指代名称读取状态::资源失败
            || 指代.状态 == 指代名称读取状态::工程未完成)
            失败状态 = 基础语言输入状态::工程未完成;
        else if (指代.状态 == 指代名称读取状态::结构不一致)
            失败状态 = 基础语言输入状态::内部不一致;
        else if (指代.状态 == 指代名称读取状态::读取漂移
            || 指代.状态 == 指代名称读取状态::依赖已变化)
            失败状态 = 基础语言输入状态::读取漂移;
        return std::nullopt;
    }
    const auto 关系 = 依据 ? 概念名称关系查询结果{概念名称关系查询状态::已找到,std::get<概念名称关系信息>(*已读)}:名称服务.获取名称关系(节点);
    if (关系.状态 != 概念名称关系查询状态::已找到 || !关系.信息
        || 关系.信息->词条节点 != 词条)
    {
        失败状态 = 映射名称状态(关系.状态);
        return std::nullopt;
    }
    const auto 存在 = 存在概念服务.获取存在概念(关系.信息->概念节点);
    const auto 特征 = 特征概念服务.获取特征概念(关系.信息->概念节点);
    if(特征&&依据)依据->核特征读取(关系.信息->概念节点,*特征);
    const auto 结构=存在概念服务.读取正式结构概念(关系.信息->概念节点);
    const bool 有结构=结构.状态==正式结构操作状态::已读取&&结构.信息.has_value();
    if (!存在 && !特征 && !有结构) {
        using S = 特征概念规则状态;
        const auto 待完善 = 特征概念服务.按节点读取待完善特征概念(关系.信息->概念节点);
        if (待完善.信息 && !待完善.信息->已完善)
            return 语言名称候选读回{普通名称候选读回{*关系.信息, 待完善特征名称目标{待完善.信息->节点}}};
        if (待完善.状态 == S::资源失败) 失败状态 = 基础语言输入状态::资源失败;
        if (待完善.状态 == S::前提已变化 || (待完善.信息 && 待完善.信息->已完善))
            失败状态 = 基础语言输入状态::读取漂移;
        if (待完善.状态 == S::内部不一致) 失败状态 = 基础语言输入状态::内部不一致;
        if (待完善.状态 == S::值不存在) {
            using E = 待完善存在概念状态;
            const auto 待完善存在 = 存在概念服务.读取待完善存在概念(关系.信息->概念节点);
            if (待完善存在.状态 == E::已读取 && 待完善存在.信息)
                return 语言名称候选读回{普通名称候选读回{*关系.信息,
                    待完善存在名称目标{待完善存在.信息->节点}}};
            if (待完善存在.状态 == E::资源失败) 失败状态 = 基础语言输入状态::资源失败;
            if (待完善存在.状态 == E::前提已变化) 失败状态 = 基础语言输入状态::读取漂移;
            if (待完善存在.状态 == E::结构不一致) 失败状态 = 基础语言输入状态::内部不一致;
        }
    }
    if (static_cast<int>(存在.has_value())+static_cast<int>(特征.has_value())+static_cast<int>(有结构)!=1) return std::nullopt;
    if (存在) return 语言名称候选读回{普通名称候选读回{*关系.信息, *存在}};
    if(有结构)return 语言名称候选读回{普通名称候选读回{*关系.信息,*结构.信息}};
    return 语言名称候选读回{普通名称候选读回{*关系.信息, *特征}};
}

bool 名称相同(const 语言名称候选读回& 左, const 语言名称候选读回& 右) {
    if (左.index() != 右.index()) return false;
    if (const auto* 普通左 = std::get_if<普通名称候选读回>(&左)) {
        const auto& 普通右 = std::get<普通名称候选读回>(右);
        return 普通左->名称关系 == 普通右.名称关系
            && 普通左->目标概念 == 普通右.目标概念;
    }
    return 语言场景转换内部::同一指代名称关系(std::get<指代名称关系信息>(左), std::get<指代名称关系信息>(右));
}

std::optional<新语言知识角色类别> 普通名称概念引用类别(
    const 普通名称候选读回& 名称, std::optional<新语言知识角色类别> 待完善类别 = {}) {
    using C = 新语言知识角色类别;
    if (std::holds_alternative<存在概念信息>(名称.目标概念)
        || (待完善类别 == C::存在概念 && std::holds_alternative<待完善存在名称目标>(名称.目标概念)))
        return C::存在概念;
    if (std::holds_alternative<特征概念信息>(名称.目标概念)
        || (待完善类别 == C::特征概念 && std::holds_alternative<待完善特征名称目标>(名称.目标概念)))
        return C::特征概念;
    return std::nullopt;
}

稳定编码 名称关系身份(const 语言名称候选读回& 候选) {
    if (const auto* 普通 = std::get_if<普通名称候选读回>(&候选))
        return 普通->名称关系.节点;
    return std::get<指代名称关系信息>(候选).节点;
}

bool 候选顺序(const 基础语言归类候选& 左, const 基础语言归类候选& 右) {
    return std::tie(左.归类概念节点, 左.名称关系节点, 左.所用知识节点)
        < std::tie(右.归类概念节点, 右.名称关系节点, 右.所用知识节点);
}

bool 候选相同(const 基础语言归类候选& 左, const 基础语言归类候选& 右) {
    return 左.归类概念节点 == 右.归类概念节点
        && 左.名称关系节点 == 右.名称关系节点
        && 左.所用知识节点 == 右.所用知识节点
        && 左.主体范围.起始标量 == 右.主体范围.起始标量
        && 左.主体范围.结束标量 == 右.主体范围.结束标量
        && 左.概念范围.起始标量 == 右.概念范围.起始标量
        && 左.概念范围.结束标量 == 右.概念范围.结束标量
        && 左.主体存在节点 == 右.主体存在节点;
}

enum class 对象类名语义 : std::uint8_t {
    单一抽象概念, 多抽象概念, 尚有其它存在路线, 结构不一致
};

对象类名语义 分析对象类名语义(const 基础现实对象短语候选结果& 候选) {
    if (候选.状态 != 基础现实对象短语候选状态::已形成完整评估
        || !候选.词条信息) return 对象类名语义::结构不一致;
    std::set<稳定编码> 抽象概念;
    bool 其它存在路线 = false;
    for (const auto& 名称 : 候选.未过滤名称候选组) {
        if (std::holds_alternative<指代名称关系信息>(名称)) {
            其它存在路线 = true;
            continue;
        }
        const auto& 普通 = std::get<普通名称候选读回>(名称);
        const auto* 存在 = std::get_if<存在概念信息>(&普通.目标概念);
        if (!存在) continue;
        if (存在->种类 == 存在概念种类::专属)
            其它存在路线 = true;
        else if (存在->种类 == 存在概念种类::抽象)
            抽象概念.insert(存在->节点);
        else return 对象类名语义::结构不一致;
    }
    if (抽象概念.empty()) return 对象类名语义::结构不一致;
    if (其它存在路线) return 对象类名语义::尚有其它存在路线;
    return 抽象概念.size() > 1 ? 对象类名语义::多抽象概念
        : 对象类名语义::单一抽象概念;
}

基础对象角色类名证据 读取对象角色类名证据(
    基础对象角色 角色, 解释原文范围 范围,
    const std::string& 原文, 稳定编码 语言节点,
    std::optional<稳定编码> 来源,
    std::optional<解释目标世界根> 显式根,
    const 新_世界树类& 世界树, const 新_场景类& 场景服务,
    const 新_存在类& 存在服务, const 新_语言类& 语言服务,
    const 新_词类& 词服务, const 概念_名称关系类& 名称服务,
    const 概念_存在类& 存在概念服务,
    const 概念_特征类& 特征概念服务) {
    return {角色, 范围, 枚举现实对象短语概念候选(
        {原文, 语言节点, 来源, 显式根, 范围},
        世界树, 场景服务, 存在服务, 语言服务, 词服务,
        名称服务, 存在概念服务, 特征概念服务)};
}

bool 对象证据技术未完成(基础现实对象短语候选状态 状态) noexcept {
    switch (状态) {
    case 基础现实对象短语候选状态::世界能力未支持:
    case 基础现实对象短语候选状态::世界根不可读:
    case 基础现实对象短语候选状态::输入拒绝:
    case 基础现实对象短语候选状态::格式失败:
    case 基础现实对象短语候选状态::引用不可读:
    case 基础现实对象短语候选状态::资源失败:
    case 基础现实对象短语候选状态::读取漂移:
    case 基础现实对象短语候选状态::内部不一致:
    case 基础现实对象短语候选状态::工程未完成:
        return true;
    default: return false;
    }
}

template<class 下游>
下游 映射对象短语状态(基础现实对象短语候选状态 状态, 下游 未知词结果, 下游 缺名称结果) noexcept {
    using 上游 = 基础现实对象短语候选状态;
    switch (状态) {
    case 上游::未知词: return 未知词结果;
    case 上游::缺名称: return 缺名称结果;
    case 上游::无抽象存在概念名称:
    case 上游::短语结构未支持: return 下游::对象短语未解;
    case 上游::世界能力未支持: return 下游::世界能力未支持;
    case 上游::世界根不可读: return 下游::世界根不可读;
    case 上游::输入拒绝: return 下游::输入拒绝;
    case 上游::格式失败: return 下游::格式失败;
    case 上游::引用不可读: return 下游::引用不可读;
    case 上游::资源失败: return 下游::资源失败;
    case 上游::读取漂移: return 下游::读取漂移;
    case 上游::内部不一致: return 下游::内部不一致;
    case 上游::工程未完成: return 下游::工程未完成;
    default: return 下游::内部不一致;
    }
}

} // namespace
void 合并词条类别共识(std::optional<std::vector<新语言词条类型依据>>& 共识,
    std::vector<新语言词条类型依据> 本候选) {
    const auto 同一词用=[](const auto& 左,const auto& 右) {
        return 左.起始标量==右.起始标量 && 左.结束标量==右.结束标量 && 左.词条==右.词条;
    };
    const auto 加构式=[](auto& 已有,const auto& 新组) {
        for (const auto 构式 : 新组)
            if (std::ranges::find(已有,构式)==已有.end()) 已有.push_back(构式);
    };
    std::vector<新语言词条类型依据> 一致项;
    for (const auto& 项 : 本候选) {
        if (std::ranges::any_of(本候选,[&](const auto& 其它) {
            return 同一词用(项,其它) && 项.所需类别!=其它.所需类别;
        })) continue;
        const auto 同项=std::ranges::find_if(一致项,[&](const auto& 其它) { return 同一词用(项,其它); });
        if (同项==一致项.end()) 一致项.push_back(项);
        else 加构式(同项->构式依据组,项.构式依据组);
    }
    if (!共识) {
        共识=std::move(一致项);
        return;
    }
    std::vector<新语言词条类型依据> 交集;
    for (auto& 项 : *共识) {
        const auto 同类=std::ranges::find_if(一致项,[&](const auto& 其它) {
            return 同一词用(项,其它) && 项.所需类别==其它.所需类别;
        });
        if (同类==一致项.end()) continue;
        加构式(项.构式依据组,同类->构式依据组);
        交集.push_back(std::move(项));
    }
    共识=std::move(交集);
}

bool 是单根普通静态陈述图知识(const 新语言知识定义& 定义) {
    if (定义.目标.目的 != 新语言知识表达目的::陈述 || !定义.目标.含义图
        || 定义.目标.含义图->节点组.size() != 1 || !定义.目标.适用条件组.empty()) return false;

    const auto& 根 = 定义.目标.含义图->节点组.front();
    return 根.局部编号 == 定义.目标.含义图->根含义编号
        && 根.作用域 == 新语言知识作用域::普通陈述
        && (根.操作 == 新语言知识含义操作::概念归类 || 根.操作 == 新语言知识含义操作::特征描述
            || 根.操作 == 新语言知识含义操作::特征子类型定义
            || 根.操作 == 新语言知识含义操作::特征有序大于 || 根.操作 == 新语言知识含义操作::身份自述);
}

const 新语言图含义节点* 当前特征值问图子节点(const 新语言知识定义& 定义) {
    using O = 新语言知识含义操作;
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    if (定义.目标.目的 != 新语言知识表达目的::提问 || !定义.目标.含义图
        || 定义.目标.含义图->节点组.size() != 2 || !定义.目标.适用条件组.empty()) return nullptr;
    const auto& 图 = *定义.目标.含义图;
    const auto 根 = std::ranges::find(图.节点组, 图.根含义编号, &新语言图含义节点::局部编号);
    if (根 == 图.节点组.end() || 根->操作 != O::信息请求 || 根->子含义组.size() != 1
        || 根->确认范围 != 新语言知识确认范围::填项内容) return nullptr;
    const auto 子 = std::ranges::find(图.节点组, 根->子含义组.front().子含义编号, &新语言图含义节点::局部编号);
    if (子 == 图.节点组.end() || 子->操作 != O::特征描述 || 子->特征值分支
        || 子->作用域 != 新语言知识作用域::提问范围) return nullptr;
    const auto 主体 = std::ranges::find(子->参数组, P::主体, &新语言知识角色参数::参数);
    if (主体 == 子->参数组.end()) return nullptr;
    const auto 角色 = std::ranges::find(子->角色组, 主体->规则角色, &新语言知识角色定义::局部编号);
    if (角色 == 子->角色组.end() || 角色->必要约束组.size() != 1
        || 角色->必要约束组.front().允许类别组 != std::vector{C::存在}) return nullptr;
    return &*子;
}

const 新语言图含义节点* 部分特征需求目标图(const 新语言知识定义& 定义) {
    using O = 新语言知识含义操作;
    using W = 新语言知识表达方式;
    using P = 新语言知识参数角色;
    if (定义.目标.目的 != 新语言知识表达目的::陈述 || !定义.目标.含义图
        || 定义.目标.含义图->节点组.size() != 2 || !定义.目标.适用条件组.empty()) return nullptr;
    const auto& 图 = *定义.目标.含义图;
    const auto 根 = std::ranges::find(图.节点组,图.根含义编号,&新语言图含义节点::局部编号);
    if (根 == 图.节点组.end() || 根->操作 != O::需求描述 || 根->子含义组.size() != 1
        || 根->子含义组.front().用途 != 新语言子含义用途::需求目标
        || 根->作用域 != 新语言知识作用域::普通陈述) return nullptr;
    const auto 子 = std::ranges::find(图.节点组,根->子含义组.front().子含义编号,&新语言图含义节点::局部编号);
    if (子 == 图.节点组.end() || 子->操作 != O::特征描述 || 子->作用域 != 新语言知识作用域::需求目标范围
        || (子->特征值分支 && 子->特征值分支 != 新语言知识特征值分支::准确值)) return nullptr;
    const auto 主体 = std::ranges::find(根->参数组,P::主体,&新语言知识角色参数::参数);
    if (主体 == 根->参数组.end()) return nullptr;
    bool 有主体指代 = false;
    for (const auto& 项 : 定义.结构.有序项组) {
        if (std::holds_alternative<新语言知识固定词项>(项.载荷)) continue;
        const auto* 角色 = std::get_if<新语言知识图角色表达项>(&项.载荷);
        if (!角色) return nullptr;
        有主体指代 |= 角色->角色.含义编号 == 根->局部编号
            && 角色->角色.角色编号 == 主体->规则角色 && 角色->方式 == W::已消解指代;
    }
    return 有主体指代 ? &*子 : nullptr;
}

namespace {
bool 是特征新增请求图(const 新语言知识定义& 定义) {
    return 定义.目标.含义图 && 定义.目标.含义图->节点组.size() == 1
        && 定义.目标.含义图->节点组.front().操作 == 新语言知识含义操作::特征新增请求;
}

bool 是未分解具名特征图(const 新语言知识定义& 定义) {
    return 定义.目标.含义图 && 定义.目标.含义图->节点组.size() == 1
        && 定义.目标.含义图->节点组.front().操作 == 新语言知识含义操作::未分解具名特征声明;
}

bool 是近期完成上升图(const 新语言知识定义& 定义) {
    return 定义.目标.含义图 && 定义.目标.含义图->节点组.size() == 1
        && 定义.目标.含义图->节点组.front().操作 == 新语言知识含义操作::近期完成上升描述;
}

bool 是部分任务描述图(const 新语言知识定义& 定义) {
    using O = 新语言知识含义操作;
    if (!定义.目标.含义图) return false;
    const auto& 图 = *定义.目标.含义图;
    const auto 根 = std::ranges::find(图.节点组,图.根含义编号,&新语言图含义节点::局部编号);
    return 根 != 图.节点组.end()
        && (根->操作 == O::任务当前等待描述 || 根->操作 == O::任务用途描述);
}

std::uint32_t 引号闭合符(std::uint32_t 字) {
    switch (字) {
    case 0x201C: return 0x201D;
    case 0x2018: return 0x2019;
    case 0x300C: return 0x300D;
    case 0x300E: return 0x300F;
    case 0x3008: return 0x3009;
    case 0x300A: return 0x300B;
    case 0x22: case 0x27: return 字;
    default: return 0;
    }
}
bool 独立闭合引号(std::uint32_t 字) {
    return 字 == 0x201D || 字 == 0x2019 || 字 == 0x300D
        || 字 == 0x300F || 字 == 0x3009 || 字 == 0x300B;
}
bool 是英文词内撇号(const std::vector<std::uint32_t>& 码点, std::size_t i) {
    const auto 词内字符 = [](std::uint32_t 字) {
        return (字 >= U'a' && 字 <= U'z') || (字 >= U'A' && 字 <= U'Z') || (字 >= U'0' && 字 <= U'9');
    };
    return 码点[i] == 0x27 && i > 0 && i + 1 < 码点.size()
        && 词内字符(码点[i - 1]) && 词内字符(码点[i + 1]);
}
bool 潜在转述标记(const std::vector<std::uint32_t>& 文本, std::size_t i) {
    const auto 字 = 文本[i];
    return (字 == U'说' || 字 == U'问' || 字 == U'称')
        && (i == 0 || (文本[i - 1] != U'请' && 文本[i - 1] != U'询'));
}
std::vector<新接收指代作用域段> 本次人称作用域(
    const std::vector<std::uint32_t>& 文本, std::size_t 首, std::size_t 末) {
    std::vector<std::pair<std::size_t, std::uint32_t>> 栈;
    std::vector<新接收指代作用域段> 路径;
    bool 转述边界不明 = false;
    for (std::size_t i = 0; i < 文本.size(); ++i) {
        const auto 字 = 文本[i];
        if (是英文词内撇号(文本, i)) continue;
        if (!栈.empty() && 栈.back().second == 字) {
            const auto 起 = 栈.back().first;
            栈.pop_back();
            if (起 < 首 && 末 <= i) 路径.push_back({起, i + 1});
            if (栈.empty() && i < 首) 转述边界不明 = false;
        } else if (const auto 终止 = 引号闭合符(字)) {
            栈.emplace_back(i, 终止);
        } else if (独立闭合引号(字)) {
            return {{0, 文本.size()}};
        } else if (栈.empty() && i < 首 && 潜在转述标记(文本, i)) {
            转述边界不明 = true;
        }
    }
    if (!栈.empty()) return {{0, 文本.size()}};
    std::ranges::reverse(路径);
    if (转述边界不明 && 路径.empty()) 路径.push_back({0, 文本.size()});
    return 路径;
}
}

bool 可读取无上下文外层共指(const std::string& 固定原文) {
    const auto 原文 = 解码标准UTF8(固定原文);
    if (!原文 || 原文->码点.empty()) return false;
    const auto& 文本 = 原文->码点;
    for (std::size_t i = 0; i < 文本.size(); ++i) {
        if (是英文词内撇号(文本, i)) continue;
        if (引号闭合符(文本[i]) || 独立闭合引号(文本[i]) || 潜在转述标记(文本, i))
            return false;
    }
    return true;
}

std::vector<接收篇章句段候选> 投影接收篇章句界(const std::string& 固定原文) {
    const auto 原文 = 解码标准UTF8(固定原文);
    if (!原文) return {};

    const auto& 码点 = 原文->码点;
    const auto 是终止符 = [](std::uint32_t 字) {
        return 字 == 0x3002 || 字 == 0xFF01 || 字 == 0xFF1F || 字 == U'!' || 字 == U'?';
    };
    const auto 是空白 = [](std::uint32_t 字) {
        return 字 == U' ' || 字 == U'\t' || 字 == U'\r' || 字 == U'\n' || 字 == 0x3000;
    };

    std::vector<接收篇章句段候选> 结果;
    std::vector<std::uint32_t> 待闭合引号;
    std::size_t 段起点 = 0;
    const auto 加入句段 = [&](std::size_t 段终点) {
        auto 起点 = 段起点;
        auto 终点 = 段终点;
        段起点 = 段终点;
        while (起点 < 终点 && 是空白(码点[起点])) ++起点;
        while (终点 > 起点 && 是空白(码点[终点 - 1])) --终点;
        const auto 首 = 码点.begin() + 起点;
        const auto 尾 = 码点.begin() + 终点;
        if (std::all_of(首, 尾, 是终止符)) return;

        const auto 首字节 = 原文->字节边界[起点];
        const auto 尾字节 = 原文->字节边界[终点];
        结果.push_back({{起点, 终点}, 固定原文.substr(首字节, 尾字节 - 首字节)});
    };

    for (std::size_t i = 0; i < 码点.size(); ++i) {
        const auto 字 = 码点[i];
        if (是英文词内撇号(码点, i)) continue;
        if (!待闭合引号.empty() && 待闭合引号.back() == 字) {
            待闭合引号.pop_back();
            continue;
        }
        if (const auto 结束符 = 引号闭合符(字)) {
            待闭合引号.push_back(结束符);
            continue;
        }
        if (独立闭合引号(字)) return {};
        if (!待闭合引号.empty()) continue;

        if (是终止符(字)) {
            while (i + 1 < 码点.size() && 是终止符(码点[i + 1])) ++i;
            加入句段(i + 1);
        } else if (字 == U'\n' || (字 == U'\r' && (i + 1 == 码点.size() || 码点[i + 1] != U'\n'))) {
            加入句段(i + 1);
        }
    }
    if (!待闭合引号.empty()) return {};
    加入句段(码点.size());
    if (结果.size() < 2) 结果.clear();
    return 结果;
}

std::vector<解释原文范围> 核对接收篇章句间分隔(const std::string& 固定原文,
    const std::vector<接收篇章句段候选>& 句段组, const 新语言词条准入定义& 准入) {
    std::vector<解释原文范围> 冲突组;
    const auto 原文 = 解码标准UTF8(固定原文);
    if (!原文 || 句段组.empty()) return 冲突组;
    auto 段 = 准入.词段组.begin();
    const auto 核对 = [&](std::size_t 起点, std::size_t 终点) {
        if (起点 >= 终点) return;
        auto 游标 = 起点;
        while (段 != 准入.词段组.end() && 段->结束标量 <= 游标) ++段;
        while (段 != 准入.词段组.end() && 游标 < 终点) {
            if (段->起始标量 != 游标 || 段->结束标量 <= 游标 || 段->结束标量 > 终点
                || 段->用途 != 新语言分界段用途::分隔 || 段->词条) break;
            游标 = static_cast<std::size_t>(段->结束标量);
            ++段;
        }
        const auto& 码点 = 原文->码点;
        if (游标 != 终点 || !std::all_of(码点.begin()+起点, 码点.begin()+终点, [](auto 字) {
                return 字 == U' ' || 字 == U'\t' || 字 == U'\r' || 字 == U'\n' || 字 == 0x3000;
            })) 冲突组.push_back({起点, 终点});
    };
    std::size_t 上句结束 = 0;
    for (const auto& 句 : 句段组) {
        核对(上句结束, 句.全文范围.起始标量);
        上句结束 = 句.全文范围.结束标量;
    }
    核对(上句结束, 原文->码点.size());
    return 冲突组;
}

namespace {

using 对象状态 = 基础现实对象短语候选状态;

对象状态 对象语言状态(新语言查询状态 状态) {
    switch (状态) {
    case 新语言查询状态::输入不合法: return 对象状态::输入拒绝;
    case 新语言查询状态::结构不一致: return 对象状态::内部不一致;
    case 新语言查询状态::资源失败: return 对象状态::资源失败;
    default: return 对象状态::引用不可读;
    }
}
对象状态 对象词状态(新词条查询状态 状态) {
    switch (状态) {
    case 新词条查询状态::资源失败: return 对象状态::资源失败;
    case 新词条查询状态::结构不一致: return 对象状态::内部不一致;
    case 新词条查询状态::输入不合法: return 对象状态::输入拒绝;
    default: return 对象状态::引用不可读;
    }
}
对象状态 对象名称状态(概念名称关系查询状态 状态) {
    switch (状态) {
    case 概念名称关系查询状态::资源失败: return 对象状态::资源失败;
    case 概念名称关系查询状态::工程未完成:
    case 概念名称关系查询状态::读取未完成: return 对象状态::工程未完成;
    case 概念名称关系查询状态::读取漂移:
    case 概念名称关系查询状态::依赖已变化: return 对象状态::读取漂移;
    case 概念名称关系查询状态::输入不合法: return 对象状态::输入拒绝;
    case 概念名称关系查询状态::依赖不存在:
    case 概念名称关系查询状态::结构不一致: return 对象状态::内部不一致;
    default: return 对象状态::引用不可读;
    }
}
对象状态 对象指代状态(指代名称读取状态 状态) {
    switch (状态) {
    case 指代名称读取状态::资源失败: return 对象状态::资源失败;
    case 指代名称读取状态::工程未完成:
    case 指代名称读取状态::读取未完成: return 对象状态::工程未完成;
    case 指代名称读取状态::依赖已变化:
    case 指代名称读取状态::读取漂移: return 对象状态::读取漂移;
    case 指代名称读取状态::输入拒绝:
    case 指代名称读取状态::依赖缺失:
    case 指代名称读取状态::结构不一致: return 对象状态::内部不一致;
    default: return 对象状态::引用不可读;
    }
}
对象状态 对象成员状态(新场景范围成员读取状态 状态) {
    switch (状态) {
    case 新场景范围成员读取状态::根不可读: return 对象状态::世界根不可读;
    case 新场景范围成员读取状态::读取已变化: return 对象状态::读取漂移;
    case 新场景范围成员读取状态::结构不一致: return 对象状态::内部不一致;
    default: return 对象状态::资源失败;
    }
}
bool 对象短语禁用标量(const 原文标量& 原文, 解释原文范围 范围) {
    原文标量 局部;
    局部.码点.assign(原文.码点.begin() + 范围.起始标量,
        原文.码点.begin() + 范围.结束标量);
    if (不支持的句面(局部)) return true;
    return std::any_of(局部.码点.begin(), 局部.码点.end(),
        [](std::uint32_t c) {
            return (c >= 0x80 && c <= 0x9F) || c == '.';
        });
}

struct 对象名称读回记录 final {
    指代名称读取结果 指代;
    std::optional<概念名称关系查询结果> 普通;
    std::optional<存在概念信息> 存在概念;
    std::optional<特征概念信息> 特征概念;
};

对象状态 读取对象精确名称(稳定编码 关系节点,
    const 新词条信息& 词, const 新语言信息& 语言,
    const 概念_名称关系类& 名称服务,
    const 概念_存在类& 存在概念服务,
    const 概念_特征类& 特征概念服务,
    语言名称候选读回& 输出, 对象名称读回记录& 读回) {
    const auto 指代 = 名称服务.获取指代名称关系(关系节点);
    读回.指代 = 指代;
    if (指代.状态 == 指代名称读取状态::已读取) {
        if (!指代.信息
            || 指代.信息->词条 != 词 || 指代.信息->语言 != 语言
            || !有效(指代.信息->概念.节点)) return 对象状态::内部不一致;
        输出 = *指代.信息;
        return 对象状态::已形成完整评估;
    }
    if (指代.状态 != 指代名称读取状态::未找到)
        return 对象指代状态(指代.状态);
    const auto 普通 = 名称服务.获取名称关系(关系节点);
    读回.普通 = 普通;
    if (普通.状态 != 概念名称关系查询状态::已找到)
        return 普通.状态 == 概念名称关系查询状态::未找到
            || 普通.状态 == 概念名称关系查询状态::依赖不存在
            || 普通.状态 == 概念名称关系查询状态::输入不合法
                ? 对象状态::内部不一致 : 对象名称状态(普通.状态);
    if (!普通.信息
        || 普通.信息->词条节点 != 词.节点
        || !有效(普通.信息->概念节点)) return 对象状态::内部不一致;
    const auto E概念 = 存在概念服务.获取存在概念(普通.信息->概念节点);
    const auto F概念 = 特征概念服务.获取特征概念(普通.信息->概念节点);
    读回.存在概念 = E概念;
    读回.特征概念 = F概念;
    if (E概念.has_value() == F概念.has_value())
        return 对象状态::内部不一致;
    输出 = E概念
        ? 语言名称候选读回{普通名称候选读回{*普通.信息, *E概念}}
        : 语言名称候选读回{普通名称候选读回{*普通.信息, *F概念}};
    return 对象状态::已形成完整评估;
}

bool 对象成员自证(const 新场景范围成员读取结果& 成员,
    稳定编码 根) {
    if (成员.状态 != 新场景范围成员读取状态::已完成
        || 成员.根场景节点 != 根 || 成员.场景成员组.empty())
        return false;
    std::set<稳定编码> 场景组, 实际成员;
    for (const auto& 场景 : 成员.场景成员组) {
        if (!有效(场景.场景节点) || !场景组.insert(场景.场景节点).second
            || !std::is_sorted(场景.直接成员存在组.begin(),
                场景.直接成员存在组.end())
            || std::adjacent_find(场景.直接成员存在组.begin(),
                场景.直接成员存在组.end()) != 场景.直接成员存在组.end())
            return false;
        for (auto E : 场景.直接成员存在组)
            if (!有效(E) || !实际成员.insert(E).second) return false;
    }
    return 场景组.contains(根)
        && std::is_sorted(成员.范围成员存在组.begin(),
            成员.范围成员存在组.end())
        && std::adjacent_find(成员.范围成员存在组.begin(),
            成员.范围成员存在组.end()) == 成员.范围成员存在组.end()
        && std::vector<稳定编码>(实际成员.begin(), 实际成员.end())
            == 成员.范围成员存在组;
}

bool 对象采集自证(const 新存在概念匹配采集结果& 采集,
    const 新存在信息& E, const 存在概念信息& C) {
    if (采集.采集期间材料变化 || !采集.材料
        || 采集.材料->存在节点 != E.节点
        || 采集.材料->专属存在概念节点 != E.专属存在概念节点
        || 采集.材料->目标存在概念节点 != C.节点)
        return false;
    std::vector<存在概念特征项> 必需;
    for (const auto& 项 : 采集.材料->必需特征组) {
        if (项.定义.概念节点 != 项.来源.具体特征概念
            || 项.定义.特征类型根 != 项.来源.特征类型概念)
            return false;
        必需.push_back(项.来源);
    }
    auto 排序 = [](const auto& a, const auto& b) {
        return std::tie(a.特征类型概念, a.具体特征概念)
            < std::tie(b.特征类型概念, b.具体特征概念);
    };
    auto 定义必需 = C.特征组;
    std::sort(必需.begin(), 必需.end(), 排序);
    std::sort(定义必需.begin(), 定义必需.end(), 排序);
    if (必需 != 定义必需) return false;
    std::vector<稳定编码> 实际;
    for (const auto& 项 : 采集.材料->实际特征组) 实际.push_back(项.特征节点);
    std::sort(实际.begin(), 实际.end());
    return 实际 == E.特征节点组
        && (采集.匹配.状态 == 新存在概念匹配状态::匹配
            || 采集.匹配.状态 == 新存在概念匹配状态::不符合
            || 采集.匹配.状态 == 新存在概念匹配状态::材料不足);
}

struct 对象读取快照 final {
    基础现实对象短语候选结果 结果;
    std::optional<新语言查询结果> 语言读回;
    std::optional<新语言词条匹配结果> 匹配读回;
    std::optional<新词条查询结果> 词读回;
    std::optional<概念名称关系列表查询结果> 名称列表读回;
    std::vector<对象名称读回记录> 名称读回组;
    std::optional<稳定编码> 根;
    std::optional<稳定编码> 场景根;
    std::optional<新场景范围成员读取结果> 成员;
    std::vector<std::optional<新存在信息>> 存在读回组;
    std::vector<std::optional<存在概念信息>> 概念读回组;
    std::vector<新存在概念匹配采集结果> 采集组;
};

对象读取快照 读取对象一次(const 基础现实对象短语候选请求& 请求,
    const 新_世界树类& 世界树, const 新_场景类& 场景服务,
    const 新_存在类& 存在服务, const 新_语言类& 语言服务,
    const 新_词类& 词服务, const 概念_名称关系类& 名称服务,
    const 概念_存在类& 存在概念服务,
    const 概念_特征类& 特征概念服务) {
    对象读取快照 快照{{对象状态::输入拒绝, 请求.固定原文,
        请求.语言节点, 请求.未核验来源语言记录节点, {},
        请求.短语范围, {}, {}, {}, {}}};
    auto& 结果 = 快照.结果;
    const auto 标量 = 解码标准UTF8(请求.固定原文);
    if (!标量) { 结果.状态 = 对象状态::格式失败; return 快照; }
    if (标量->码点.empty() || !有效(请求.语言节点)
        || !有效范围(请求.短语范围, 标量->码点.size())) return 快照;
    if (对象短语禁用标量(*标量, 请求.短语范围)) {
        结果.状态 = 对象状态::短语结构未支持; return 快照;
    }
    const auto 语言 = 语言服务.获取语言(请求.语言节点);
    快照.语言读回 = 语言;
    if (语言.状态 != 新语言查询状态::已找到) {
        结果.状态 = 对象语言状态(语言.状态); return 快照;
    }
    if (!语言.信息) {
        结果.状态 = 对象状态::内部不一致; return 快照;
    }
    结果.语言信息 = *语言.信息;
    const auto 匹配 = 语言服务.按已登记词条最长匹配(
        请求.语言节点, 请求.固定原文, 词服务);
    快照.匹配读回 = 匹配;
    if (匹配.状态 != 新语言查询状态::已找到) {
        结果.状态 = 对象语言状态(匹配.状态); return 快照;
    }
    const 新语言词条匹配片段* 片段 = nullptr;
    for (const auto& 项 : 匹配.片段组)
        if (项.原文码点起点 == 请求.短语范围.起始标量
            && 项.原文码点数量
                == 请求.短语范围.结束标量 - 请求.短语范围.起始标量) {
            if (片段) {
                结果.状态 = 对象状态::内部不一致; return 快照;
            }
            片段 = &项;
        }
    if (!片段) {
        结果.状态 = 对象状态::短语结构未支持; return 快照;
    }
    if (!片段->词条节点) {
        结果.状态 = 对象状态::未知词; return 快照;
    }
    const auto 词 = 词服务.获取词条(*片段->词条节点);
    快照.词读回 = 词;
    if (词.状态 != 新词条查询状态::已找到) {
        结果.状态 = 词.状态 == 新词条查询状态::未找到
            ? 对象状态::内部不一致 : 对象词状态(词.状态);
        return 快照;
    }
    const auto 字节始 = 标量->字节边界[请求.短语范围.起始标量];
    const auto 字节末 = 标量->字节边界[请求.短语范围.结束标量];
    if (!词.信息
        || 词.信息->语言节点 != 请求.语言节点
        || 词.信息->规范化词面 != 片段->原文
        || 片段->原文字节起点 != 字节始
        || 片段->原文字节长度 != 字节末 - 字节始
        || 片段->原文 != 请求.固定原文.substr(字节始, 字节末 - 字节始)) {
        结果.状态 = 对象状态::内部不一致; return 快照;
    }
    结果.词条信息 = *词.信息;
    const auto 根 = 世界树.获取世界树根场景();
    快照.根 = 根;
    if (!根 || !有效(*根)) {
        结果.状态 = 对象状态::世界根不可读; return 快照;
    }
    if (请求.显式所述世界根
        && 请求.显式所述世界根->场景根 != *根) {
        结果.状态 = 对象状态::世界能力未支持; return 快照;
    }
    快照.场景根 = 场景服务.获取根场景();
    if (快照.场景根 != 根) {
        结果.状态 = 对象状态::内部不一致; return 快照;
    }
    快照.成员 = 场景服务.读取本树范围成员完整();
    if (快照.成员->状态 != 新场景范围成员读取状态::已完成) {
        结果.状态 = 对象成员状态(快照.成员->状态); return 快照;
    }
    if (!对象成员自证(*快照.成员, *根)) {
        结果.状态 = 对象状态::内部不一致; return 快照;
    }
    结果.实际所述世界根 = 解释目标世界根{*根};
    const auto 列表 = 名称服务.查询词条候选概念(词.信息->节点);
    快照.名称列表读回 = 列表;
    if (列表.状态 == 概念名称关系查询状态::未找到) {
        结果.状态 = 对象状态::缺名称; return 快照;
    }
    if (列表.状态 != 概念名称关系查询状态::已找到) {
        结果.状态 = 对象名称状态(列表.状态); return 快照;
    }
    if (列表.名称关系节点组.empty()
        || !std::is_sorted(列表.名称关系节点组.begin(),
            列表.名称关系节点组.end())) {
        结果.状态 = 对象状态::内部不一致; return 快照;
    }
    std::set<稳定编码> 已见名称;
    struct 抽象名称 final { 稳定编码 关系; 存在概念信息 概念; };
    std::vector<抽象名称> 抽象组;
    for (const auto 关系节点 : 列表.名称关系节点组) {
        if (!有效(关系节点) || !已见名称.insert(关系节点).second) {
            结果.状态 = 对象状态::内部不一致; return 快照;
        }
        语言名称候选读回 名称;
        对象名称读回记录 名称读回;
        const auto 读状态 = 读取对象精确名称(关系节点, *词.信息,
            *语言.信息, 名称服务, 存在概念服务, 特征概念服务,
            名称, 名称读回);
        快照.名称读回组.push_back(std::move(名称读回));
        if (读状态 != 对象状态::已形成完整评估) {
            结果.状态 = 读状态; return 快照;
        }
        结果.未过滤名称候选组.push_back(名称);
        const auto* 普通 = std::get_if<普通名称候选读回>(&名称);
        const auto* E概念 = 普通
            ? std::get_if<存在概念信息>(&普通->目标概念) : nullptr;
        if (!E概念) continue;
        if (E概念->种类 == 存在概念种类::专属) {
            if (!E概念->对应存在节点) {
                结果.状态 = 对象状态::内部不一致; return 快照;
            }
            continue;
        }
        if (E概念->种类 != 存在概念种类::抽象
            || E概念->对应存在节点) {
            结果.状态 = 对象状态::内部不一致; return 快照;
        }
        抽象组.push_back({关系节点, *E概念});
    }
    if (抽象组.empty()) {
        结果.状态 = 对象状态::无抽象存在概念名称; return 快照;
    }
    std::map<稳定编码, 新存在信息> E组;
    for (const auto E节点 : 快照.成员->范围成员存在组) {
        const auto E = 存在服务.获取存在(E节点);
        快照.存在读回组.push_back(E);
        if (!E || !E组.emplace(E节点, *E).second) {
            结果.状态 = 对象状态::内部不一致; return 快照;
        }
    }
    std::map<稳定编码, 存在概念信息> C组;
    for (const auto& 名称 : 抽象组) {
        if (C组.contains(名称.概念.节点)) continue;
        const auto C = 存在概念服务.获取存在概念(名称.概念.节点);
        快照.概念读回组.push_back(C);
        if (!C || *C != 名称.概念) {
            结果.状态 = 对象状态::内部不一致; return 快照;
        }
        C组.emplace(C->节点, *C);
    }
    const auto E数 = E组.size(), 名称数 = 抽象组.size();
    if (名称数 > 0
        && E数 > std::numeric_limits<std::size_t>::max() / 名称数) {
        结果.状态 = 对象状态::资源失败; return 快照;
    }
    const auto 项数 = E数 * 名称数;
    if (项数 > 结果.评估组.max_size()) {
        结果.状态 = 对象状态::资源失败; return 快照;
    }
    结果.评估组.reserve(项数);
    快照.采集组.reserve(项数);
    for (const auto& 名称 : 抽象组) {
        const auto& C = C组.at(名称.概念.节点);
        for (const auto& [E节点, E] : E组) {
            const auto 采集 = 存在服务.采集存在概念匹配材料(E节点, C.节点);
            if (采集.采集期间材料变化) {
                结果.状态 = 对象状态::读取漂移; return 快照;
            }
            快照.采集组.push_back(采集);
            if (!对象采集自证(采集, E, C)) {
                结果.状态 = 对象状态::内部不一致; return 快照;
            }
            结果.评估组.push_back({词.信息->节点, 名称.关系, C.节点,
                E节点, 采集.匹配, *采集.材料,
                采集.尚缺固定比较依据特征组});
        }
    }
    auto 排序 = [](const auto& a, const auto& b) {
        return std::tie(a.名称关系节点, a.存在概念节点, a.存在节点)
            < std::tie(b.名称关系节点, b.存在概念节点, b.存在节点);
    };
    std::sort(结果.评估组.begin(), 结果.评估组.end(), 排序);
    结果.状态 = 对象状态::已形成完整评估;
    return 快照;
}

bool 对象名称读回相同(const 对象名称读回记录& a,
    const 对象名称读回记录& b) {
    if (a.指代.状态 != b.指代.状态
        || a.指代.信息.has_value() != b.指代.信息.has_value()
        || (a.指代.信息 && !名称相同(
            语言名称候选读回{*a.指代.信息},
            语言名称候选读回{*b.指代.信息}))
        || a.普通.has_value() != b.普通.has_value()
        || (a.普通 && (a.普通->状态 != b.普通->状态
            || a.普通->信息 != b.普通->信息))
        || a.存在概念 != b.存在概念
        || a.特征概念 != b.特征概念)
        return false;
    return true;
}

bool 场景成员读回相同(const 新场景范围成员读取结果& 左, const 新场景范围成员读取结果& 右) {
    return 左.根场景节点 == 右.根场景节点
        && 左.范围成员存在组 == 右.范围成员存在组
        && 左.场景成员组.size() == 右.场景成员组.size()
        && std::equal(左.场景成员组.begin(), 左.场景成员组.end(), 右.场景成员组.begin(),
            [](const auto& a, const auto& b) {
                return a.场景节点 == b.场景节点 && a.直接成员存在组 == b.直接成员存在组;
            });
}

bool 对象快照相同(const 对象读取快照& a, const 对象读取快照& b) {
    if (a.结果.状态 != b.结果.状态
        || a.结果.语言信息 != b.结果.语言信息
        || a.结果.词条信息 != b.结果.词条信息
        || a.语言读回.has_value() != b.语言读回.has_value()
        || (a.语言读回 && (a.语言读回->状态 != b.语言读回->状态
            || a.语言读回->信息 != b.语言读回->信息))
        || a.匹配读回.has_value() != b.匹配读回.has_value()
        || (a.匹配读回 && (a.匹配读回->状态 != b.匹配读回->状态
            || a.匹配读回->片段组 != b.匹配读回->片段组))
        || a.词读回.has_value() != b.词读回.has_value()
        || (a.词读回 && (a.词读回->状态 != b.词读回->状态
            || a.词读回->信息 != b.词读回->信息))
        || a.名称列表读回.has_value() != b.名称列表读回.has_value()
        || (a.名称列表读回
            && (a.名称列表读回->状态 != b.名称列表读回->状态
                || a.名称列表读回->名称关系节点组
                    != b.名称列表读回->名称关系节点组))
        || a.名称读回组.size() != b.名称读回组.size()
        || a.根 != b.根
        || a.场景根 != b.场景根
        || a.成员.has_value() != b.成员.has_value()
        || (a.成员 && (a.成员->状态 != b.成员->状态
            || !场景成员读回相同(*a.成员, *b.成员)))
        || a.存在读回组 != b.存在读回组
        || a.概念读回组 != b.概念读回组
        || a.采集组 != b.采集组
        || a.结果.未过滤名称候选组.size() != b.结果.未过滤名称候选组.size()
        || a.结果.评估组.size() != b.结果.评估组.size())
        return false;
    for (std::size_t i = 0; i != a.名称读回组.size(); ++i)
        if (!对象名称读回相同(a.名称读回组[i], b.名称读回组[i]))
            return false;
    for (std::size_t i = 0; i != a.结果.未过滤名称候选组.size(); ++i)
        if (!名称相同(a.结果.未过滤名称候选组[i],
            b.结果.未过滤名称候选组[i])) return false;
    for (std::size_t i = 0; i != a.结果.评估组.size(); ++i) {
        const auto& x = a.结果.评估组[i], &y = b.结果.评估组[i];
        if (std::tie(x.词条节点, x.名称关系节点, x.存在概念节点, x.存在节点)
                != std::tie(y.词条节点, y.名称关系节点, y.存在概念节点, y.存在节点)
            || x.匹配 != y.匹配 || x.匹配材料 != y.匹配材料
            || x.尚缺固定比较依据特征组 != y.尚缺固定比较依据特征组)
            return false;
    }
    return true;
}
} // namespace

基础现实对象短语候选结果 枚举现实对象短语概念候选(
    const 基础现实对象短语候选请求& 请求, const 新_世界树类& 世界树,
    const 新_场景类& 场景服务, const 新_存在类& 存在服务,
    const 新_语言类& 语言服务, const 新_词类& 词服务,
    const 概念_名称关系类& 名称服务,
    const 概念_存在类& 存在概念服务,
    const 概念_特征类& 特征概念服务) {
    try {
        auto 首读 = 读取对象一次(请求, 世界树, 场景服务, 存在服务,
            语言服务, 词服务, 名称服务, 存在概念服务, 特征概念服务);
        switch (首读.结果.状态) {
        case 对象状态::已形成完整评估:
        case 对象状态::无抽象存在概念名称:
        case 对象状态::缺名称:
        case 对象状态::内部不一致:
        case 对象状态::引用不可读:
            break;
        default:
            首读.结果.评估组.clear();
            首读.结果.未过滤名称候选组.clear();
            return 首读.结果;
        }
        const auto 复读 = 读取对象一次(请求, 世界树, 场景服务, 存在服务,
            语言服务, 词服务, 名称服务, 存在概念服务, 特征概念服务);
        if (!对象快照相同(首读, 复读)) {
            switch (复读.结果.状态) {
            case 对象状态::资源失败:
            case 对象状态::工程未完成:
                首读.结果.状态 = 复读.结果.状态; break;
            default: 首读.结果.状态 = 对象状态::读取漂移;
            }
            首读.结果.评估组.clear();
            首读.结果.未过滤名称候选组.clear();
            首读.结果.实际所述世界根.reset();
        }
        if (首读.结果.状态 != 对象状态::已形成完整评估
            && 首读.结果.状态 != 对象状态::无抽象存在概念名称)
            首读.结果.未过滤名称候选组.clear();
        if (首读.结果.状态 != 对象状态::已形成完整评估)
            首读.结果.评估组.clear();
        return 首读.结果;
    } catch (const std::bad_alloc&) {
        return {对象状态::资源失败, {},
            请求.语言节点, 请求.未核验来源语言记录节点,
            {}, 请求.短语范围, {}, {}, {}, {}};
    } catch (const std::length_error&) {
        return {对象状态::资源失败, {},
            请求.语言节点, 请求.未核验来源语言记录节点,
            {}, 请求.短语范围, {}, {}, {}, {}};
    }
}

语言图限定主体定位结果 定位语言图限定主体(稳定编码 E, 稳定编码 FT,
    const 新_存在类& 存在, const 概念_特征类& 特征概念, bool 需要保护) {
    using S = 基础语言输入状态;
    using S1 = 基础结构操作状态;
    using M = 特征成员概念归属;
    using R = 特征概念规则状态;

    try {
        const auto 限定 = 特征概念.读取适用范围I64子类型(FT);
        if (!限定) return {S::读取漂移};
        const auto A = 限定->适用存在概念;
        语言图限定主体定位结果 结果{S::主体待绑定, A};
        if (需要保护) {
            auto 定义 = 特征概念.读取特征概念定义保护(FT);
            if (定义.状态 == S1::资源失败) return {S::资源失败};
            if (定义.前提已变化 || 定义.状态 == S1::节点不存在 || 定义.状态 == S1::引用不存在)
                return {S::读取漂移};
            if (定义.状态 != S1::已完成 || !定义.信息 || 定义.预期节点组.empty())
                return {S::内部不一致};
            结果.保护 = std::move(定义.预期节点组);
        }
        const auto 读归属 = [&](稳定编码 对象) {
            auto r = 存在.比较存在与概念信息(对象, A, 需要保护);
            if (r.状态 == R::资源失败) throw S::资源失败;
            if (r.状态 == R::前提已变化 || r.状态 == R::入口拒绝) throw S::读取漂移;
            if (r.状态 != R::已完成) throw S::内部不一致;
            if (需要保护)
                结果.保护.insert(结果.保护.end(), std::make_move_iterator(r.依据保护.begin()),
                    std::make_move_iterator(r.依据保护.end()));
            if (r.归属 != M::属于 || r.路径 != 存在概念归属路径::定义匹配)
                return r.归属;
            // 只接受该次正式比较实际使用的非空定义，避免把稍后读到的定义当作本次依据。
            const auto* 材料 = r.采集 && r.采集->材料 ? &*r.采集->材料 : nullptr;
            return 材料 && !材料->必需特征组.empty() ? M::属于 : M::未知;
        };
        if (读归属(E) == M::属于) {
            结果.实际主体 = E;
            结果.状态 = S::已形成唯一含义;
            return 结果;
        }

        auto 组成 = 存在.读取存在直接组成保护(E);
        if (组成.状态 == S1::资源失败) return {S::资源失败};
        if (组成.前提已变化 || 组成.状态 == S1::节点不存在) return {S::读取漂移};
        if (组成.状态 != S1::已完成) return {S::内部不一致};
        if (需要保护)
            结果.保护.insert(结果.保护.end(), std::make_move_iterator(组成.预期节点组.begin()),
                std::make_move_iterator(组成.预期节点组.end()));
        std::optional<稳定编码> 候选;
        bool 尚有未定 = false;
        for (const auto 子 : 组成.子存在组) {
            const auto 归属 = 读归属(子);
            if (归属 == M::未知) 尚有未定 = true;
            if (归属 != M::属于) continue;
            if (候选) {
                结果.状态 = S::概念多义待解;
                return 结果;
            }
            候选 = 子;
        }
        if (候选 && !尚有未定) {
            结果.实际主体 = 候选;
            结果.状态 = S::已形成唯一含义;
        }
        return 结果;
    } catch (S 状态) { return {状态}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
}


} // namespace 海中鱼巣
