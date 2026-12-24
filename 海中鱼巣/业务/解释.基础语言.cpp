#include "解释.基础语言.h"
#include "../领域/关系概念类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_存在类.h"
#include "../领域/概念_二次特征类.h"
#include "../领域/新_任务类.h"
#include "../领域/任务.学习来源.h"
#include "../领域/学习.需求治理.h"
#include "转换.语言场景共同.h"
#include "表达.组织.h"
#include "../领域/新_自然语言世界树类.h"

#include "../领域/关系处理服务.h"

#include "新_世界树类.h"
#include "../领域/新_场景类.h"
#include "../领域/新_存在类.h"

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
using 语言场景转换内部::解释读取依据;
using 采集状态=语言场景转换内部::读取状态;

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


} // namespace

namespace {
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

语言图限定主体定位结果 定位语言图限定主体(稳定编码 E, 稳定编码 A,
    const 新_存在类& 存在, bool 需要保护) {
    using S = 基础语言输入状态;
    using S1 = 基础结构操作状态;
    using M = 特征成员概念归属;
    using R = 特征概念规则状态;

    try {
        if (!A.值) return {S::主体待绑定};
        语言图限定主体定位结果 结果{S::主体待绑定, A};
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
        for (const auto& 边 : 组成.组成边组) {
            const auto 子 = 边.目标节点;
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



namespace {
using 入站关系状态 = 统一关系状态;

const 新关系出现* 定位入站句型内容(
    const 新关系实例树& 网, const 正式句式句型对应项& 对应, bool 只读取) {
    const auto& 路径=对应.有序路径;
    if (路径.empty() || 路径.front()!=0 || !网.根) return nullptr;
    const auto& 顶层=网.根.value();
    if (顶层.表达用途!=对应.用途) return nullptr;
    const auto* 项=读取认知内容项(网,顶层.内容引用);
    bool 有询问作用域=false;
    for (std::size_t i=1; 项 && i<路径.size(); ++i) {
        const auto 顺位=路径[i];
        if (const auto* 组合=std::get_if<新篇章组合>(&项->内容)) {
            if (顺位>=组合->有序子项组.size()) return nullptr;
            // 证据读取不替代因果、目的、时间顺序或其他组合的整体求值。
            if (只读取 && 组合->种类!=新篇章组合种类::文本顺序
                && 组合->种类!=新篇章组合种类::并列) return nullptr;
            项=读取认知内容项(网,组合->有序子项组[顺位]);
        } else if (const auto* 算子=std::get_if<新内容算子>(&项->内容)) {
            if (顺位>=算子->内容引用组.size()) return nullptr;
            if (只读取) {
                const bool 真实询问=算子->种类==新内容算子种类::态度
                    && 算子->态度种类==新态度种类::询问
                    && (算子->确认范围==新确认范围::真值
                        || 算子->确认范围==新确认范围::填项内容)
                    && 算子->内容引用组.size()==1;
                if (!真实询问 || 有询问作用域) return nullptr;
                有询问作用域=true;
            }
            项=读取认知内容项(网,算子->内容引用组[顺位]);
        } else return nullptr;
    }
    return 只读取 && !有询问作用域 ? nullptr : 项;
}

入站关系状态 核验入站联合读据(const std::vector<基础联合节点快照>& 读据) {
    using A=基础节点组追加状态;
    if (读据.empty()) return 入站关系状态::范围未完成;
    switch (全局基础数据集.核验联合节点预期(读据)) {
    case A::已完成: return 入站关系状态::已读取;
    case A::资源失败: return 入站关系状态::资源失败;
    case A::预期不符: case A::节点不存在: return 入站关系状态::前提已变化;
    default: return 入站关系状态::结构不一致;
    }
}

void 并入入站关系读据(std::vector<基础联合节点快照>& 目标,
    std::vector<基础联合节点快照> 来源) {
    for (auto& 项:来源) {
        const auto 现=std::ranges::find_if(目标,[&](const auto& x) {
            return x.结构.节点.编码==项.结构.节点.编码;
        });
        if (现==目标.end()) {
            目标.push_back(std::move(项));
        } else if (现->结构.节点!=项.结构.节点 || 现->结构.字段组!=项.结构.字段组
            || 现->入向字段组!=项.入向字段组 || 现->入向外部关系组!=项.入向外部关系组
            || 现->出向外部关系组!=项.出向外部关系组) {
            throw 入站关系状态::前提已变化;
        }
    }
}
} // namespace

// 只组合已由本次语言知识选中的陈述。路径以顶层次序开始，按引用边追加，
// 不依赖内容数组位置。进入子句时开启新的局部角色范围，不复制关系实例树。
正式句式句型对应结果 投影当次组合关系(const 新关系实例树& 网,稳定编码 根模式,
    std::span<const 正式含义模式视图> 模式组,
    const std::map<稳定编码,正式句式句型对应结果>& 局部组,std::stop_token 停止) {
    using S=统一关系状态;
    try {
        if (停止.stop_requested()) return {S::前提已变化};
        if (!有效(根模式) || 网.根.has_value()==false) return {S::输入不合法};
        const auto& 顶=网.根.value();
        if (顶.表达用途!=新表达用途::陈述) return {S::未支持};
        核验关系实例树结构(网);
        std::map<稳定编码,const 正式含义模式视图*> 索引;
        for (const auto& v:模式组)
            if (!索引.emplace(v.模式.节点,&v).second) return {S::定义冲突};
        const auto 主=索引.find(根模式);
        if (主==索引.end()) return {S::范围未完成};
        const auto* 首=读取认知内容项(网,顶.内容引用);
        if (!首 || std::ranges::find(首->所用知识组,根模式)==首->所用知识组.end()) return {S::范围未完成};
        const auto 语种=主->second->模式.语言节点;
        using 路径组=std::vector<std::size_t>;
        struct 位置 {
            const 正式含义模式视图* 依据;
            std::int64_t 模板号,当次号;
            路径组 路径;
            std::size_t 局部起点;
        };
        std::vector<位置> 待查;
        const auto 入层=[&](const 正式含义模式视图& v,std::int64_t 号,路径组 路径) {
            if (v.模式.语言节点!=语种 || v.模板.根.has_value()==false
                || v.模板.根.value().表达用途!=顶.表达用途) throw S::类型不适用;
            const auto 起点=路径.size();
            待查.push_back({&v,v.模板.根.value().内容引用,号,std::move(路径),起点});
        };
        入层(*主->second,顶.内容引用,{0});
        正式句式句型对应结果 总{S::已读取};
        std::set<稳定编码> 已取证;
        std::set<std::int64_t> 已展开;
        while (!待查.empty()) {
            if (停止.stop_requested()) return {S::前提已变化};
            auto 位=std::move(待查.back()); 待查.pop_back();
            const auto& 例=位.依据->模板;
            const auto t=std::ranges::find(例.内容项组,位.模板号,&新关系出现::编号);
            const auto x=std::ranges::find(网.内容项组,位.当次号,&新关系出现::编号);
            if (t==例.内容项组.end() || x==网.内容项组.end()) return {S::结构不一致};
            if (std::holds_alternative<新模板子含义槽>(t->内容)) {
                if (位.路径.size()==位.局部起点) return {S::未支持};
                const 正式含义模式视图* 子=nullptr;
                for (const auto id:x->所用知识组) {
                    const auto p=索引.find(id);
                    if (p==索引.end()) continue;
                    if (子) return {S::候选多义};
                    子=p->second;
                }
                if (!子 || x->原文范围组.empty()) return {S::范围未完成};
                if (子->仅全文) return {S::类型不适用};
                入层(*子,x->编号,std::move(位.路径));
                continue;
            }
            if (t->内容.index()!=x->内容.index()) return {S::类型不适用};
            if (!已展开.insert(x->编号).second) return {S::未支持};
            const auto 子项=[&](const auto& 原,const auto& 实) {
                if (原.size()!=实.size()) throw S::结构不一致;
                for (auto i=实.size();i>0;--i) {
                    auto 路径=位.路径;
                    路径.push_back(i-1);
                    待查.push_back({位.依据,原[i-1],实[i-1],std::move(路径),位.局部起点});
                }
            };
            if (const auto* g=std::get_if<新篇章组合>(&t->内容)) {
                const auto& a=std::get<新篇章组合>(x->内容);
                if (g->种类!=a.种类) return {S::类型不适用};
                子项(g->有序子项组,a.有序子项组);
            } else if (const auto* op=std::get_if<新内容算子>(&t->内容)) {
                const auto& a=std::get<新内容算子>(x->内容);
                if (op->种类!=a.种类 || op->态度种类!=a.态度种类 || op->确认范围!=a.确认范围
                    || op->量化方式!=a.量化方式) return {S::类型不适用};
                子项(op->内容引用组,a.内容引用组);
            } else if (const auto* r=std::get_if<新定义关系实例>(&t->内容)) {
                const auto m=位.依据->模式.节点;
                const auto i=局部组.find(m);
                if (i==局部组.end()) return {S::未支持};
                const auto& 读=i->second;
                if (读.状态!=S::已读取) return {读.状态};
                if (读.句型读据.empty()) return {S::范围未完成};
                路径组 局部{0};
                局部.insert(局部.end(),位.路径.begin()+位.局部起点,位.路径.end());
                const auto p=std::ranges::find(读.项组,局部,&正式句式句型对应项::有序路径);
                if (p==读.项组.end() || p->模式!=m || p->内容编号!=t->编号 || p->用途!=顶.表达用途
                    || p->关系!=r->定义 || p->关系!=std::get<新定义关系实例>(x->内容).定义)
                    return {S::定义冲突};
                if (已取证.insert(m).second) {
                    if (总.句型读据.empty()) 总.句型读据=读.句型读据;
                    else 并入入站关系读据(总.句型读据,读.句型读据);
                }
                auto& 项=总.项组.emplace_back(*p);
                项.模式=根模式;
                项.内容编号=x->编号;
                std::string 域;
                for (std::size_t j=0;j<位.局部起点;++j) 域+=std::to_string(位.路径[j])+"/";
                for (auto& 槽:项.局部槽位) 槽.second=域+":"+槽.second;
                项.有序路径=std::move(位.路径);
            }
        }
        if (总.项组.empty()) return {S::未支持};
        return 总;
    } catch (S s) { return {s}; }
      catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
}

正式句式句型对应结果 核对正式入站句型组合(
    const 新关系实例树& 网, 正式句式句型对应结果 对应, std::stop_token 停止) {
    using S=入站关系状态;
    if (对应.状态!=S::已读取) return 对应;
    try {
        if (对应.项组.empty() || 对应.句型读据.empty()) return {S::范围未完成};
        核验关系实例树结构(网);
        std::vector<std::size_t> 前项路径;
        std::set<std::int64_t> 已覆盖;
        std::map<std::string,const 新关系实例参数*> 共享槽;
        const auto 模式=对应.项组.front().模式;
        for (auto& 记录:对应.项组) {
            if (停止.stop_requested()) return {S::前提已变化};
            if (!有效(记录.模式) || 记录.模式!=模式 || !有效(记录.关系) || !有效(记录.句型)
                || 记录.有序路径.empty() || (!前项路径.empty() && !(前项路径<记录.有序路径)))
                return {S::结构不一致};
            前项路径=记录.有序路径;
            const auto* 项=定位入站句型内容(网,记录,false);
            const auto* 关系=项 ? std::get_if<新定义关系实例>(&项->内容) : nullptr;
            if (!关系 || 关系->定义!=记录.关系 || 关系->参数组.size()!=记录.局部槽位.size()+记录.明确未知位.size()+记录.限域位.size()) return {S::类型不适用};
            记录.内容编号=项->编号;
            已覆盖.insert(项->编号);
            std::set<std::int64_t> 已验位置;
            for (const auto 位:记录.限域位) {
                const auto p=std::ranges::find(关系->参数组,位,&新关系实例参数::逻辑位置);
                if (!已验位置.insert(位).second || p==关系->参数组.end() || 有效(p->待求单位)) return {S::类型不适用};
                const auto* q=std::get_if<新限域变量>(&p->取值);
                if (!q || q->绑定算子!=网.根.value().内容引用 || !有效(q->限域概念)) return {S::类型不适用};
            }
            for (const auto 位:记录.明确未知位) {
                const auto p=std::ranges::find(关系->参数组,位,&新关系实例参数::逻辑位置);
                if (!已验位置.insert(位).second || p==关系->参数组.end()
                    || !std::holds_alternative<新明确未知>(p->取值) || 有效(p->待求单位)) return {S::类型不适用};
            }
            for (const auto& [位置,局部]:记录.局部槽位) {
                if (局部.empty() || !已验位置.insert(位置).second) return {S::结构不一致};
                const auto 参数=std::ranges::find(关系->参数组,位置,&新关系实例参数::逻辑位置);
                if (参数==关系->参数组.end()
                    || std::holds_alternative<新模板局部指称>(参数->取值)) return {S::未绑定};
                const auto [原,新增]=共享槽.try_emplace(局部,&*参数);
                if (!新增 && (原->second->取值!=参数->取值 || 原->second->待求单位!=参数->待求单位))
                    return {S::定义冲突};
            }
        }
        // 映射不能只证实部分已实例化关系，遗漏的关系项保留为未决。
        if (std::ranges::any_of(网.内容项组,[&](const auto& 项) {
            return std::holds_alternative<新定义关系实例>(项.内容) && !已覆盖.contains(项.编号);
        })) return {S::未支持};
        const auto 核=核验入站联合读据(对应.句型读据);
        if (核!=S::已读取) return {核};
        return 对应;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
}

多例关系对齐结果 对齐接收关系组合(std::span<const 稳定编码> 消息组,稳定编码 语种,稳定编码 结构,
    const 新_语言类& 语言,const 新_词类& 词,const 新_自然语言世界树类& 世界,const 外设消息关系读取接口& 外设,
    const 关系处理服务& 关系,const 组合样本取材& 取材,std::stop_token 停止) {
    using S=统一关系状态;
    using K=新语言知识状态;
    using M=表达模式匹配状态;
    try {
        if (停止.stop_requested()) return {S::前提已变化};
        if (!有效(语种) || !有效(结构) || !取材) return {S::输入不合法};
        if (消息组.size()<2) return {S::范围未完成};
        多例关系对齐结果 结果{S::已读取};
        const auto 并入=[&](std::vector<基础联合节点快照> 读据) {
            if (读据.empty()) throw S::范围未完成;
            并入入站关系读据(结果.保护,std::move(读据));
        };
        const auto 核知识=[](K k) {
            if (k==K::额度不足 || k==K::工程未完成) throw S::资源失败;
            if (k==K::读取漂移) throw S::前提已变化;
            if (k==K::内部不一致) throw S::结构不一致;
            if (k!=K::已完成) throw S::范围未完成;
        };
        const auto sc=语言.获取结构概念(结构);
        核知识(sc.状态);
        if (!sc.信息 || sc.信息->节点!=结构) return {S::结构不一致};
        const auto& d=sc.信息->定义;
        if (!d.组合 || !d.句型展开 || d.组合->子项组.size()<2) return {S::未支持};
        const auto& g=*d.句型展开;
        if (g.根.has_value()==false || g.根.value().表达用途!=新表达用途::陈述) return {S::未支持};
        const auto* 根=读取认知内容项(g,g.根.value().内容引用);
        const auto* 篇=根 ? std::get_if<新篇章组合>(&根->内容) : nullptr;
        if (!篇 || (篇->种类!=新篇章组合种类::文本顺序 && 篇->种类!=新篇章组合种类::并列)
            || 篇->有序子项组.size()!=d.组合->子项组.size()) return {S::未支持};
        // 比较域由结构身份确定。不得挑一个句式或在待核样本之间互借参数。
        std::vector<基础联合节点快照> 目录保护;
        const auto 目录=语言.枚举全部表达模式(语种,词,true,&目录保护);
        核知识(目录.状态);
        if (!目录.受阻节点组.empty()) return {S::范围未完成};
        结果.保护=std::move(目录保护);
        if (结果.保护.empty()) return {S::范围未完成};
        std::vector<正式含义模式视图> 模式;
        for (const auto& m:目录.信息组)
            if (m.结构概念节点==结构) 模式.push_back({m,g,d.含义角色组,false,true});
        if (模式.empty()) return {S::定义未登记};
        std::set<稳定编码> 来源;
        for (const auto id:消息组) {
            if (停止.stop_requested()) return {S::前提已变化};
            if (!有效(id) || !来源.insert(id).second) return {S::输入不合法};
            auto msg=外设.读取消息保护(id);
            if (msg.状态==新外设事实状态::资源失败) return {S::资源失败};
            if (msg.状态==新外设事实状态::结构不一致) return {S::结构不一致};
            if (msg.状态!=新外设事实状态::已完成 || !msg.消息) return {S::范围未完成};
            if (msg.消息->来源.方向!=新外设消息方向::接收 || msg.消息->消息节点!=id
                || !有效(msg.消息->正文材料节点)) return {S::输入不合法};
            并入(std::move(msg.完整保护));
            auto 场景=世界.读取接收来源场景(id);
            using C=新来源子场景状态;
            if (场景.状态==C::资源失败) return {S::资源失败};
            if (场景.状态==C::前提已变化) return {S::前提已变化};
            if (场景.状态==C::结构不一致) return {S::结构不一致};
            if (场景.状态!=C::已存在 || !场景.信息 || 场景.信息->来源节点!=id) return {S::范围未完成};
            并入(std::move(场景.完整保护));
            关系组合样本 样本{id,msg.消息->正文材料节点,场景.信息->场景节点};
            std::vector<基础联合节点快照> 取材保护;
            const auto 读=取材(id,取材保护);
            if (!读) return {S::依赖未就绪};
            std::map<std::string,std::vector<新含义原文范围>> 出现;
            bool 分界多解=false;
            const auto 读位=[&](const 新语言结构含义角色& r,std::optional<std::string_view> 文,
                std::span<const 新含义原文范围> 区间) {
                auto x=读(r,文,区间);
                if (x) {
                    const auto [i,n]=出现.try_emplace(r.局部编号,区间.begin(),区间.end());
                    if (!n && !std::ranges::equal(i->second,区间)) 分界多解=true;
                }
                return x;
            };
            const auto 解=解释正式关系实例树文本(msg.消息->UTF8正文,模式,读位,样本.场景,&关系,停止);
            if (解.状态==M::额度不足) return {S::资源失败};
            if (解.状态==M::停止 || 解.状态==M::前提变化) return {S::前提已变化};
            if (解.状态!=M::已完成) return {解.状态==M::输入不合法 ? S::输入不合法 : S::未支持};
            if (解.候选组.empty()) return {S::未绑定};
            if (分界多解 || 解.候选组.size()!=1) return {S::候选多义};
            const auto& 当前=解.候选组.front();
            样本.模式=当前.模式;
            const auto v=std::ranges::find_if(模式,[&](const auto& x){return x.模式.节点==当前.模式;});
            if (v==模式.end()) return {S::结构不一致};
            并入(std::move(取材保护));
            并入(当前.关系读据);
            auto 对=核对正式入站句型组合(当前.关系实例树,读取组合句型对应(v->模式,sc),停止);
            if (对.状态!=S::已读取) return {对.状态};
            if (对.项组.size()!=篇->有序子项组.size()) return {S::未支持};
            并入(std::move(对.句型读据));
            std::map<std::string,新表达指称> 本例;
            for (const auto& 项:对.项组) {
                if (项.有序路径.size()!=2 || !项.限域位.empty() || !项.明确未知位.empty()) return {S::未支持};
                auto 用=处理已匹配入站句型(当前.关系实例树,项,关系,停止);
                if (用.状态!=S::已读取) return {用.状态};
                并入(std::move(用.正式读据));
                const auto* 叶=定位入站句型内容(当前.关系实例树,项,false);
                const auto* 子=叶 ? std::get_if<新定义关系实例>(&叶->内容) : nullptr;
                if (!子) return {S::结构不一致};
                for (const auto& [位,槽]:项.局部槽位) {
                    const auto p=std::ranges::find(子->参数组,位,&新关系实例参数::逻辑位置);
                    if (p==子->参数组.end()) return {S::结构不一致};
                    if (!std::holds_alternative<新绑定指称>(p->取值) &&
                        !std::holds_alternative<新类型化表达值>(p->取值)) return {S::未支持};
                    const auto [旧,新]=本例.emplace(槽,p->取值);
                    if (!新 && 旧->second!=p->取值) return {S::定义冲突};
                }
            }
            if (结果.样本.empty()) {
                结果.子项=对.项组;
                for (const auto& r:d.含义角色组) 结果.局部角色.push_back(r.局部编号);
                结果.观察到变化.resize(结果.局部角色.size());
            }
            if (本例.size()!=结果.局部角色.size()) return {S::范围未完成};
            for (const auto& 槽:结果.局部角色) {
                const auto p=本例.find(槽);
                const auto q=出现.find(槽);
                if (p==本例.end() || q==出现.end() || q->second.empty()) return {S::范围未完成};
                const auto j=样本.绑定.size();
                if (!结果.样本.empty() && p->second!=结果.样本.front().绑定[j]) 结果.观察到变化[j]=true;
                样本.绑定.push_back(p->second);
                样本.角色出现.push_back(q->second);
            }
            // 只沿首例的参数映射逐项代回，复核后例的关系、方向、出现路径与实际绑定。
            for (std::size_t j=0;j<结果.子项.size();++j) {
                const auto& x=结果.子项[j];
                const auto& y=对.项组[j];
                if (x.关系!=y.关系 || x.句型!=y.句型 || x.有序路径!=y.有序路径 || x.局部槽位!=y.局部槽位)
                    return {S::定义冲突};
                const auto* 叶=定位入站句型内容(当前.关系实例树,x,false);
                if (!叶) return {S::结构不一致};
                const auto& 参=std::get<新定义关系实例>(叶->内容).参数组;
                for (const auto& [位,槽]:x.局部槽位) {
                    const auto p=std::ranges::find(参,位,&新关系实例参数::逻辑位置);
                    const auto i=std::ranges::find(结果.局部角色,槽);
                    if (p==参.end() || i==结果.局部角色.end()
                        || p->取值!=样本.绑定[static_cast<std::size_t>(i-结果.局部角色.begin())]) return {S::定义冲突};
                }
            }
            结果.样本.push_back(std::move(样本));
        }
        if (停止.stop_requested()) return {S::前提已变化};
        const auto 核=核验入站联合读据(结果.保护);
        if (核!=S::已读取) return {核};
        return 结果;
    } catch (S s) { return {s}; }
      catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
}

统一关系处理结果 处理已匹配入站句型(
    const 新关系实例树& 网, const 正式句式句型对应项& 对应,
    const 关系处理服务& 服务, std::stop_token 停止) {
    using S=入站关系状态;
    try {
        if (停止.stop_requested()) return {S::前提已变化};
        const bool 陈述=对应.用途==新表达用途::陈述;
        if (!陈述 && 对应.用途!=新表达用途::疑问 && 对应.用途!=新表达用途::祈使) return {S::未支持};
        const auto* 项=定位入站句型内容(网,对应,!陈述);
        const auto* 关系=项 ? std::get_if<新定义关系实例>(&项->内容) : nullptr;
        if (!关系 || 项->编号!=对应.内容编号 || 关系->定义!=对应.关系) return {S::未支持};
        if (对应.用途==新表达用途::祈使) {
            // 目前只有正式语义结构明确准入的只读祈使可以执行，不能把一般祈使当读请求。
            const auto 只读=读取直接只读祈使取值形状(网);
            if (!只读 || 只读->取值!=项) return {S::未支持};
        }
        auto 外参=绑定正式关系含义(*关系,服务);
        if (外参.状态!=S::已读取) return {外参.状态};
        if (!外参.使用 || 外参.使用->定义!=对应.关系 || 外参.正式读据.empty()) return {S::范围未完成};
        if (停止.stop_requested()) return {S::前提已变化};
        统一关系处理结果 结果;
        if (陈述) {
            // 陈述仅核验句型资格及已绑定角色，不读取陈述关系真值，也不采用事实。
            auto 资格=服务.核验已登记陈述外参(对应.关系,对应.句型,std::move(外参.使用->外参));
            结果={资格.状态,{},{},std::move(资格.正式读据),std::move(资格.使用)};
        } else {
            结果=服务.按已登记句型读取(对应.关系,对应.句型,std::move(外参.使用->外参));
        }
        if (停止.stop_requested()) return {S::前提已变化};
        if (!结果.已核使用) return 结果;
        if (结果.已核使用->定义!=对应.关系 || 结果.正式读据.empty()) return {S::范围未完成};
        并入入站关系读据(结果.正式读据,std::move(外参.正式读据));
        const auto 核=核验入站联合读据(结果.正式读据);
        if (核!=S::已读取) return {核};
        // 只核返回材料；缺值或否定不回头影响已经独选的含义。
        for (const auto& 参数:关系->参数组) {
            if (!std::holds_alternative<新疑问代词实例>(参数.取值) || !有效(参数.待求单位)) continue;
            for (const auto& 候选:结果.候选) {
                const auto* 数值=std::get_if<统一关系带单位I64>(&候选);
                if (!数值 || 数值->单位!=参数.待求单位) return {S::结构不一致};
            }
        }
        return 结果;
    } catch (S s) { return {s}; }
      catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
}

组合样本取材 组合专名取材(新世界事实服务引用& f,稳定编码 语种) {
    return [&f,语种](稳定编码,std::vector<基础联合节点快照>& 保护)->正式文本角色读取 {
        return [&f,语种,&保护](const 新语言结构含义角色&,std::optional<std::string_view> 文,
            std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
            if (!文) return {};
            using S=统一关系状态;
            using N=概念名称关系查询状态;
            const auto t=f.词服务.按规范化词面查询保护(语种,严格UTF8字节精确规范化合同节点,std::string(*文));
            if (t.状态==新词条保护状态::资源失败) throw S::资源失败;
            if (t.状态==新词条保护状态::前提已变化) throw S::前提已变化;
            if (!t.信息 || t.完整保护.empty()) return {};
            const auto n=f.名称关系服务.读取词条名称候选保护(t.信息->节点);
            if (n.状态==N::资源失败) throw S::资源失败;
            if (n.状态==N::结构不一致) throw S::结构不一致;
            if (n.状态==N::读取漂移 || n.状态==N::依赖已变化) throw S::前提已变化;
            if (n.状态==N::未找到) return {};
            if (n.状态!=N::已找到 || n.完整保护.empty()) throw S::范围未完成;
            if (n.候选组.size()!=1) throw S::候选多义;
            const auto* p=std::get_if<概念名称关系信息>(&n.候选组.front());
            if (!p) return {};
            const auto ec=f.存在概念服务.获取存在概念(p->概念节点);
            if (!ec || ec->种类!=存在概念种类::专属 || !ec->对应存在节点) return {};
            const auto 身份=f.存在服务.读取存在身份保护(*ec->对应存在节点);
            if (身份.前提已变化) throw S::前提已变化;
            if (身份.状态==基础结构操作状态::资源失败) throw S::资源失败;
            if (!身份.信息 || 身份.信息->专属存在概念节点!=p->概念节点 || 身份.预期节点组.empty())
                throw S::结构不一致;
            并入入站关系读据(保护,身份.预期节点组);
            并入入站关系读据(保护,t.完整保护);
            并入入站关系读据(保护,n.完整保护);
            return 正式强类型角色取材{新语言知识角色类别::存在,新绑定指称{新指称类别::存在,*ec->对应存在节点}};
        };
    };
}

关系学习结果 复合关系学习入口::取得可复用定义(std::span<const 稳定编码> 消息组,
    稳定编码 语种,稳定编码 结构,std::string_view 给定,std::string_view 待求,新世界事实服务引用& f,
    const 新_自然语言世界树类& 世界,const 外设消息关系读取接口& 外设,const 关系处理服务& 关系,
    const 关系概念类& 所有者,新_学习类& 学习,新_任务类& 任务,std::stop_token 停止) {
    return 采用对齐(语种,结构,给定,待求,f,所有者,学习,任务,[&] {
        return 对齐接收关系组合(消息组,语种,结构,f.语言服务,f.词服务,世界,外设,关系,
            组合专名取材(f,语种),停止);
    },停止);
}

关系学习结果 复合关系学习入口::采用对齐(稳定编码 语种,稳定编码 结构,
    std::string_view 给定,std::string_view 待求,新世界事实服务引用& f,
    const 关系概念类& 所有者,新_学习类& 学习,新_任务类& 任务,
    const std::function<多例关系对齐结果()>& 对齐,std::stop_token 停止) {
    using S=统一关系状态;
    using L=新学习治理状态;
    using I=统一关系信息类型;
    using V=统一关系可见性;
    关系学习结果 果{S::未绑定};
    try {
        if (给定.empty() || 待求.empty() || 给定==待求) return {S::输入不合法};
        const auto 查停=[&]{if (停止.stop_requested()) throw S::前提已变化;};
        const auto 核学=[](L s) {
            if (s==L::资源失败 || s==L::编号耗尽) throw S::资源失败;
            if (s==L::前提已变化 || s==L::已停止) throw S::前提已变化;
            if (s==L::未就绪 || s==L::未找到) throw S::依赖未就绪;
            if (s==L::输入不合法) throw S::输入不合法;
            if (s==L::结果待核) throw S::范围未完成;
            if (s==L::结构不一致) throw S::结构不一致;
        };
        auto 对=对齐();
        if (对.状态!=S::已读取) return {对.状态};
        const auto 基础=所有者.按底册编号读取关系定义("B001-1");
        if (基础.状态!=S::已读取) return {基础.状态};
        if (基础.闭包.size()!=1) return {S::结构不一致};
        const auto& 子=基础.闭包.front();
        // 本片只交给已有的单入单出存在链。映射依真实局部角色，决不按出现顺序或实体相等连接。
        std::map<std::string,std::string> 后继;
        std::set<std::string> 尾;
        for (const auto& x:对.子项) {
            if (x.关系!=子.身份 || x.局部槽位.size()!=2) return {S::未支持};
            const auto 槽=[&](std::int64_t 位) {
                for (const auto& [n,k]:x.局部槽位) if (n==位) return k;
                throw S::未绑定;
            };
            const auto u=槽(子.输入位),v=槽(子.输出位);
            if (u==v || !后继.emplace(u,v).second || !尾.insert(v).second) return {S::定义冲突};
        }
        std::string 现(给定);
        std::vector<统一关系子项> 链;
        统一关系定义 定义{};
        if (尾.contains(现) || 后继.contains(std::string(待求))) return {S::输入不合法};
        while (现!=待求) {
            const auto it=后继.find(现);
            if (it==后继.end()) return {S::未绑定};
            const auto n=static_cast<std::int64_t>(链.size());
            定义.角色.push_back({n,I::存在,n ? V::内部 : V::对外,1,1});
            链.push_back({子.身份,{{子.输入位,n},{子.输出位,n+1}}});
            现=it->second;
            后继.erase(it);
        }
        if (!后继.empty() || 链.size()+1!=对.局部角色.size()) return {S::定义冲突};
        定义.角色.push_back({static_cast<std::int64_t>(链.size()),I::存在,V::对外,0,-1});
        定义.体=std::move(链);
        // 原消息角色由语言所有者独读。消息端点、角色事实与原始材料随最终发表共同保护。
        稳定编码 自我{};
        const auto 取来源=[&](多例关系对齐结果& a) {
            std::vector<新学习来源> 组;
            if(a.样本.size()<2)throw S::范围未完成;
            if(a.用途来源.has_value()!=对.用途来源.has_value())throw S::前提已变化;
            if(a.用途来源 && (a.用途来源->绑定.empty() || a.用途来源->绑定!=对.用途来源->绑定
                || a.用途来源->消息!=对.用途来源->消息 || a.用途来源->模式!=对.用途来源->模式))
                throw S::前提已变化;
            for (std::size_t i=0;i<a.样本.size()+a.用途来源.has_value();++i) {
                const auto& x=i<a.样本.size()?a.样本[i]:*a.用途来源;
                查停();
                const auto r=f.语言服务.读取正式消息角色(x.消息,新外设消息方向::接收);
                using M=新接收指代调用状态;
                if (r.状态==M::资源失败) throw S::资源失败;
                if (r.状态==M::结构不一致) throw S::结构不一致;
                if (r.状态!=M::已完成 || !r.信息 || !r.信息->说话者 || !r.信息->受话者 || !r.信息->事实)
                    throw S::未绑定;
                const auto& m=*r.信息;
                if ((有效(自我) && 自我!=*m.受话者) || m.受话者==m.说话者
                    || m.消息.正文材料节点!=x.原文材料) throw S::定义冲突;
                自我=*m.受话者;
                const auto 文=解码标准UTF8(m.消息.UTF8正文);
                if (!文 || 文->码点.empty()) throw S::输入不合法;
                组.push_back({x.原文材料,x.消息,m.消息.窗口节点,*m.说话者,自我,x.场景,0,文->码点.size(),
                    {结构,x.模式,*m.事实,语种,子.身份}});
                auto& 据=组.back().查验依据;
                据.insert(据.end(),x.子模式.begin(),x.子模式.end());
                std::set<稳定编码> 节点{*m.事实,x.模式,结构,自我,*m.说话者};
                for (const auto& n:m.证据预期.节点组) 节点.insert(n.编码);
                for (const auto& n:m.证据预期.字段集合组) 节点.insert(n.节点);
                for (const auto& n:m.证据预期.外部关系集合组) 节点.insert(n.节点);
                const auto b=全局基础数据集.查询节点组完整结构(std::vector<稳定编码>(节点.begin(),节点.end()));
                if (b.状态==基础结构操作状态::资源失败) throw S::资源失败;
                if (b.节点组.size()!=节点.size()) throw S::范围未完成;
                for (const auto& n:b.节点组) {
                    if (!n.快照) throw S::前提已变化;
                    并入入站关系读据(a.保护,{*n.快照});
                }
                const auto 核=全局基础数据集.核验只读预期(m.证据预期);
                if (核==基础节点组追加状态::资源失败) throw S::资源失败;
                if (核!=基础节点组追加状态::已完成) throw S::前提已变化;
            }
            if (a.用途来源) {
                // 问句仅证明方向和用途，不参加陈述归纳。保留首次用途原消息作为查验依据。
                const auto 问=std::move(组.back());
                组.pop_back();
                for (auto& x:组) {
                    if (x.原窗!=问.原窗 || x.说话者!=问.说话者 || x.原消息==问.原消息) throw S::定义冲突;
                    x.查验依据.push_back(问.原消息);
                }
            }
            const auto 核=核验入站联合读据(a.保护);
            if (核!=S::已读取) throw 核;
            return 组;
        };
        const auto 来源=取来源(对);
        const auto q=学习.读取自我学习队列(f.存在服务,自我);
        核学(q.状态);
        const auto 类型=f.特征概念服务.读取当前先天特征类型槽(先天特征类型槽::复合关系定义引用);
        if (类型.状态==特征概念规则状态::资源失败) return {S::资源失败};
        if (类型.状态==特征概念规则状态::前提已变化) return {S::前提已变化};
        if (!类型.类型根) return {S::依赖未就绪};
        const auto ft=*类型.类型根;
        const auto cmp=f.二次特征概念服务.建立或取得默认二次特征概念(二次特征算法::特征材料相似度,
            {{0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,ft},
             {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,ft}},ft);
        if (cmp.状态==二次特征概念操作状态::资源失败) return {S::资源失败};
        if (!cmp.概念节点) return {S::依赖未就绪};
        const auto 域=f.二次特征概念服务.建立或取得参照结果域概念(*cmp.概念节点,二次特征结果域种类::包含于参照值域);
        if (域.状态==二次特征概念操作状态::资源失败) return {S::资源失败};
        if (!域.概念节点) return {S::依赖未就绪};
        新需求目标定义 目标{ft,新需求目标形式::值,ft,域.概念节点};
        目标.取值位置=特征取值位置::历史不同值;
        const 新学习读据服务 读据{f.存在服务,f.词服务,f.名称关系服务,f.特征服务,f.特征概念服务,f.二次特征概念服务,任务};
        const 新学习所求 求{新学习缺口::复合关系,结构,ft,语种,std::string(给定),std::string(待求)};
        const auto 登记=学习.补齐关系来源(q,求,来源,停止);
        核学(登记.状态);
        const auto id=登记.记录;
        果.记录号=id.号;
        const auto 读取=[&](){
            auto 读=学习.读取(id);
            核学(读.状态);
            if (!读.记录 || 读.记录->所求!=求) throw S::结构不一致;
            return std::move(*读.记录);
        };
        const auto 核全组=[&](const 新学习记录& 记) {
            if (记.来源组.size()!=来源.size()) throw S::范围未完成;
            for (const auto& x:记.来源组)
                if (std::ranges::find(来源,x.来源)==来源.end()) throw S::前提已变化;
        };
        const auto 原=读取();
        核全组(原);
        果.来源数=来源.size();
        for (std::size_t i=0;i<来源.size();++i) {
            查停();
            const auto 记=读取();
            const auto& x=记.来源组.at(i);
            if (x.进度==新学习进度::已解决 || x.进度==新学习进度::已承接) {
                果.需求=x.需求;
                果.任务=x.任务;
                continue;
            }
            auto h=x.交接号,rev=记.修订;
            if (x.进度==新学习进度::未决) {
                if (++h==0) throw S::资源失败;
                const auto 领=学习.核对并更新({id,i+1,rev,h,新学习操作::认领,x.步骤});
                核学(领.状态);
                rev=领.修订;
            }
            const auto d=学习.建立或取得正式学习需求(读据,{id,i+1,rev,x.步骤,h,目标});
            核学(d.状态);
            if (!d.信息 || d.信息->结构概念!=结构 || !d.信息->活动) throw S::写入拒绝;
            果.需求=d.信息->需求;
            const auto t=承接独立学习需求(任务,果.需求);
            if (t.状态==新任务治理承接状态::资源失败) throw S::资源失败;
            if (t.状态!=新任务治理承接状态::已读回 || !t.任务) throw S::范围未完成;
            果.任务=t.任务->节点;
            核学(学习.核对并更新({id,i+1,rev,h,新学习操作::承接,x.步骤,果.需求,果.任务}).状态);
        }
        // 任务建立会改变来源相关读集。沿原文重新取得完整绑定，禁止沿用旧快照。
        auto 再=对齐();
        if (再.状态!=S::已读取) throw 再.状态;
        if (再.局部角色!=对.局部角色 || 再.子项.size()!=对.子项.size() || 取来源(再)!=来源) throw S::前提已变化;
        for (std::size_t i=0;i<对.子项.size();++i) {
            const auto& p=对.子项[i];
            const auto& r=再.子项[i];
            if (p.关系!=r.关系 || p.句型!=r.句型 || p.有序路径!=r.有序路径 || p.局部槽位!=r.局部槽位)
                throw S::前提已变化;
        }
        for (std::size_t i=0;i<来源.size();++i)
            if (再.样本[i].绑定!=对.样本[i].绑定 || 再.样本[i].角色出现!=对.样本[i].角色出现) throw S::前提已变化;
        const auto 记=读取();
        核全组(记);
        if (!std::ranges::all_of(记.来源组,[](const auto& x){return x.进度==新学习进度::已解决;})) {
            const auto 准=任务.读取学习激活资格(果.需求,果.任务,停止);
            if (准.状态==新学习激活读取状态::资源失败) throw S::资源失败;
            if (!准.信息 || 准.信息->所求!=求 || 准.信息->记录修订!=记.修订) throw S::写入拒绝;
            并入入站关系读据(再.保护,准.信息->保护);
            const auto 建=学习.采用复合关系(*准.信息,定义,所有者,再.保护,停止);
            if (!建.身份) throw 建.状态;
            果.状态=建.状态;
            果.定义=*建.身份;
        } else {
            果.状态=S::已复用;
            果.定义=记.来源组.front().解决依据;
        }
        const auto 终=读取();
        核全组(终);
        for (const auto& x:终.来源组)
            if (x.进度!=新学习进度::已解决 || x.需求!=果.需求 || x.任务!=果.任务 || x.解决依据!=果.定义)
                throw S::结构不一致;
        const auto 实=所有者.读取关系定义(果.定义);
        if (实.状态!=S::已读取) throw 实.状态;
        const auto it=std::ranges::find(实.闭包,果.定义,&统一关系定义项::身份);
        if (it==实.闭包.end()) throw S::结构不一致;
        果.输入位=it->输入位;
        果.输出位=it->输出位;
        return 果;
    } catch (S s) {果.状态=s;}
      catch (const std::bad_alloc&) {果.状态=S::资源失败;}
      catch (const std::length_error&) {果.状态=S::资源失败;}
      catch (const std::logic_error&) {果.状态=S::结构不一致;}
    return 果;
}

} // namespace 海中鱼巣
