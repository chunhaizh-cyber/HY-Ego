#include "解释.词典释义.h"

#include <algorithm>
#include <array>
#include <stdexcept>
#include <string_view>

namespace 海中鱼巣 {
namespace {

// 逐标量切分 UTF-8 文本，返回各标量起始字节位置（末尾追加总长度）；非法返回空。
std::optional<std::vector<std::size_t>> 标量边界(std::string_view 文本) {
    std::vector<std::size_t> 边界{0};
    std::size_t 位置 = 0;
    while (位置 < 文本.size()) {
        const auto 首 = static_cast<unsigned char>(文本[位置]);
        std::size_t 长度 = 首 < 0x80 ? 1 : (首 >> 5) == 0x6 ? 2 : (首 >> 4) == 0xE ? 3 : (首 >> 3) == 0x1E ? 4 : 0;
        if (长度 == 0 || 位置 + 长度 > 文本.size()) return std::nullopt;
        for (std::size_t i = 1; i < 长度; ++i)
            if ((static_cast<unsigned char>(文本[位置 + i]) & 0xC0) != 0x80) return std::nullopt;
        位置 += 长度;
        边界.push_back(位置);
    }
    return 边界;
}

bool 包含(std::string_view 文本, std::string_view 片段) noexcept {
    return 文本.find(片段) != std::string_view::npos;
}

template<std::size_t 数>
bool 属于(std::string_view 词, const std::array<std::string_view, 数>& 组) noexcept {
    return std::find(组.begin(), 组.end(), 词) != 组.end();
}

// 结构外的标点：含这些标点的释义不是单个名词短语，本批不读（7250 §2.6）。
constexpr std::array<std::string_view, 26> 结构外标点{
    "。", "，", ",", "；", ";", "：", ":", "（", "(", "）", ")", "「", "」",
    "“", "”", "《", "》", "、", "！", "？", "!", "?", "/", "【", "】", "…"};
// 另行裁决句型的起始词（指、形容、比喻、姓氏地名人名、同／见／通“X”），遇到返回缺规则。
constexpr std::array<std::string_view, 13> 另裁起始{
    "指", "泛指", "专指", "特指", "形容", "比喻", "姓", "地名", "人名", "同", "见", "通", "即"};
// 字词说明：释义说的是词形、读法、称谓等字词信息，不是X的类别（7250 §2.6另行裁决）。
constexpr std::array<std::string_view, 38> 字词说明中心词{
    "写法", "拼写法", "读法", "简称", "别称", "俗称", "旧称", "尊称", "敬称", "美称", "蔑称", "总称", "统称",
    "合称", "通称", "称呼", "称谓", "名称", "形式", "样子", "状态", "声音", "部分", "一部分",
    "异体", "异体字", "简体", "繁体", "转写", "本字", "俗字", "古字", "缩写", "音译", "译名",
    "意译", "略称", "省称"};
constexpr std::array<std::string_view, 4> 字词说明片段{"异体", "简化字", "繁体", "不确定"};
// 中心词前直接是连词时为并列（A或B），中心词不唯一，本批不读。
constexpr std::array<std::string_view, 6> 并列连词{"或", "和", "及", "与", "或者", "以及"};
// 可读释义的原始词性：名词与词典未标词性；其余词性（动词、形容词、成语等）的释义不是名词短语。
constexpr std::array<std::string_view, 2> 可读词性{"noun", "unknown"};

词典释义解读结果 缺规则(词典释义解读结果 结果, std::string_view 诊断) {
    结果.状态 = 词典释义解读状态::缺规则;
    结果.诊断.assign(诊断);
    return 结果;
}

// 只接受归类陈述中的概念上下位关系。词典场景提供省略的主体，文面提供上位槽。
std::optional<词典归类模式> 读取上下位角色(const 新语言结构概念定义& d) {
    using K = 新语言知识角色种类;
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    if (d.种类 != 新语言结构信息种类::上下位 || d.细目 != 新语言结构目的细目::陈述
        || !d.含义网模板) return {};
    const auto& 网 = *d.含义网模板;
    if (网.顶层项组.size() != 1 || 网.内容项组.size() != 1
        || 网.顶层项组.front().表达用途 != 新表达用途::陈述
        || 网.顶层项组.front().内容引用 != 网.内容项组.front().编号
        || !网.内容项组.front().角色映射.empty()) return {};
    const auto* 陈述 = std::get_if<新静态含义单元>(&网.内容项组.front().内容);
    if (!陈述 || 陈述->时间 || 陈述->范围) return {};
    const auto* 归属 = std::get_if<新概念归属谓项>(&陈述->谓项);
    if (!归属) return {};
    const auto* 主体 = std::get_if<新模板局部指称>(&陈述->主体);
    const auto* 上位 = std::get_if<新模板局部指称>(&归属->概念);
    if (!主体 || !上位 || 主体->局部角色 == 上位->局部角色) return {};
    词典归类模式 结果;
    结果.上位角色 = 上位->局部角色;
    for (const auto& r : d.含义角色组) {
        if (r.局部编号 == 主体->局部角色 || r.局部编号 == 上位->局部角色) {
            const bool 省略主体 = r.局部编号 == 主体->局部角色;
            if (r.种类 != K::概念引用 || r.可选 != 省略主体
                || r.参数角色 != (省略主体 ? P::主体 : P::归类概念)
                || r.允许类别组 != std::vector{C::存在概念}) return {};
        } else {
            if (结果.修饰角色 || r.可选 || r.种类 != K::子含义引用 || r.参数角色 != P::目标内容
                || r.允许类别组 != std::vector{C::子含义}) return {};
            结果.修饰角色 = r.局部编号;
        }
    }
    return 结果;
}

} // namespace

std::optional<std::vector<词典归类模式>> 读取词典归类模式(
    const 新_语言类& 语言, const 新_词类& 词, 稳定编码 释义语言) {
    using S = 新语言知识状态;
    const auto 核读 = [](S 状态) {
        if (状态 == S::读取漂移) return false;
        if (状态 == S::额度不足) throw std::bad_alloc{};
        if (状态 != S::已完成) throw std::logic_error("dictionary expression knowledge unreadable");
        return true;
    };
    const auto 结构 = 语言.枚举全部结构概念();
    if (!核读(结构.状态)) return {};
    std::map<稳定编码,词典归类模式> 角色;
    for (const auto& 项 : 结构.信息组)
        if (auto r = 读取上下位角色(项.定义)) 角色.emplace(项.节点,std::move(*r));
    std::vector<词典归类模式> 结果;
    if (角色.empty()) return 结果;
    auto 列表 = 语言.枚举全部表达模式(释义语言,词,true);
    if (!核读(列表.状态)) return {};
    for (auto& m : 列表.信息组) {
        const auto it = 角色.find(m.结构概念节点);
        if (it == 角色.end() || 有子项语法条件(m) || !m.定义.短语约束组.empty()) continue;
        auto r = it->second;
        const auto& 映射 = m.定义.映射组;
        if (映射.size() != (r.修饰角色 ? 2u : 1u)
            || std::ranges::count(映射,r.上位角色,&新语言槽位含义映射::含义角色局部编号) != 1
            || (r.修饰角色 && std::ranges::count(映射,*r.修饰角色,&新语言槽位含义映射::含义角色局部编号) != 1))
            continue;
        r.模式 = std::move(m);
        结果.push_back(std::move(r));
    }
    return 结果;
}

词典释义解读结果 解读词典释义行(const 离线词典数据源& 数据源, std::string_view 被释词面,
    std::string_view 释义行, const std::optional<std::string>& 记录词性,
    std::span<const 词典归类模式> 模式组) {
    词典释义解读结果 结果;
    结果.释义原文.assign(释义行);
    if (!数据源.释义辅助表就绪()) {
        结果.状态 = 词典释义解读状态::辅助表未配置;
        结果.诊断 = 数据源.释义辅助表诊断();
        return 结果;
    }
    std::string_view 文本 = 释义行;
    std::size_t 原文前导标量 = 0;
    while (!文本.empty() && (文本.front() == ' ' || 文本.front() == '\t')) {
        文本.remove_prefix(1);
        ++原文前导标量;
    }
    while (!文本.empty() && (文本.back() == ' ' || 文本.back() == '\t' || 文本.back() == '\r')) 文本.remove_suffix(1);
    constexpr std::string_view 句号 = "。";
    if (文本.size() >= 句号.size() && 文本.substr(文本.size() - 句号.size()) == 句号)
        文本.remove_suffix(句号.size());
    if (文本.empty()) { 结果.诊断 = "释义为空"; return 结果; }
    const auto 规范 = 数据源.繁简规范化(文本);
    const auto 被释规范 = 数据源.繁简规范化(被释词面);
    if (!规范 || !被释规范) { 结果.诊断 = "释义或被释词面不是合法 UTF-8"; return 结果; }
    // 解析正文仍忽略前导空白，保存的规范化文本保留它，使词段与原文共用坐标。
    结果.规范化释义.assign(释义行.substr(0, 原文前导标量));
    结果.规范化释义 += *规范;
    const auto 边界 = 标量边界(*规范);
    if (!边界) { 结果.诊断 = "规范化释义不是合法 UTF-8"; return 结果; }

    // 以词典词头表正向最长匹配切分；未匹配的单个标量成段且标为非词头。
    const auto& 位 = *边界;
    const auto 标量总数 = 位.size() - 1;
    const auto 最长 = std::max<std::size_t>(1, 数据源.最长词头标量数());
    for (std::size_t 起 = 0; 起 < 标量总数;) {
        std::size_t 止 = 起 + 1;
        bool 词头 = false;
        for (std::size_t 长 = std::min(最长, 标量总数 - 起); 长 >= 1; --长) {
            const auto 候选 = std::string_view(*规范).substr(位[起], 位[起 + 长] - 位[起]);
            if (数据源.是规范化词头(候选)) { 止 = 起 + 长; 词头 = true; break; }
            if (长 == 1) break;
        }
        结果.词段组.push_back({起 + 原文前导标量, 止 + 原文前导标量,
            规范->substr(位[起], 位[止] - 位[起]), 词头});
        起 = 止;
    }
    // 词头表也包含注音符号和标点。行首连续的括注保留在原文内，
    // 不作为正文依赖。未闭合的标注不猜边界，正文内部的括号不删除。
    std::size_t 正文起=0;
    while (正文起<标量总数) {
        const auto 首=std::string_view(*规范).substr(位[正文起],位[正文起+1]-位[正文起]);
        if (首==" " || 首=="\t" || 首=="　") { ++正文起; continue; }
        const auto 闭=首=="（" ? "）" : 首=="(" ? ")" : 首=="【" ? "】" : 首=="［" ? "］" : "";
        if (!*闭) break;
        const auto 末=规范->find(闭,位[正文起+1]);
        if (末==std::string::npos) { 正文起=标量总数; break; }
        正文起=static_cast<std::size_t>(std::lower_bound(位.begin(),位.end(),末)-位.begin())+1;
    }
    for (auto& 片:结果.词段组)
        片.可作正文取材=片.是词头 && 片.起始标量>=原文前导标量+正文起
            && !属于(片.规范化词面,结构外标点);

    if (记录词性 && !属于(*记录词性, 可读词性)) return 缺规则(std::move(结果), "词性不适用：" + *记录词性);
    if (正文起 == 标量总数) return 缺规则(std::move(结果), "未取得释义正文");
    const auto 正文 = std::string_view(*规范).substr(位[正文起]);
    for (const auto 标点 : 结构外标点)
        if (包含(正文, 标点)) return 缺规则(std::move(结果), "含结构外标点");
    for (const auto 片段 : 字词说明片段)
        if (包含(正文, 片段)) return 缺规则(std::move(结果), "字词说明");
    for (const auto 起始 : 另裁起始)
        if (正文.starts_with(起始)) return 缺规则(std::move(结果), "另行裁决句型");

    // 槽匹配可以枚举多种切分。固定词、短语和中心都必须落在本行的真实词界。
    const auto& 段 = 结果.词段组;
    const auto 段界 = [&](std::size_t i) {
        return i == 段.size() ? 正文.size() : 位[段[i].起始标量 - 原文前导标量] - 位[正文起];
    };
    const auto 首段 = std::ranges::lower_bound(段,正文起 + 原文前导标量,{},&词典释义词段::起始标量);
    if (首段 == 段.end() || 首段->起始标量 != 正文起 + 原文前导标量)
        return 缺规则(std::move(结果), "释义正文未对齐词界");
    const auto 首序 = static_cast<std::size_t>(首段 - 段.begin());
    const auto 取段界 = [&](std::size_t 字节) {
        auto i = 首序;
        while (i < 段.size() && 段界(i) < 字节) ++i;
        return 段界(i) == 字节 ? i : 段.size() + 1;
    };
    std::optional<std::size_t> 中心;
    std::size_t 修饰起 = 0;
    for (const auto& 项 : 模式组) {
        const auto 匹配 = 匹配正式表达模式(正文,项.模式);
        if (匹配.状态 == 表达模式匹配状态::额度不足) throw std::bad_alloc{};
        if (匹配.状态 != 表达模式匹配状态::已完成)
            throw std::logic_error("dictionary expression match failed");
        for (const auto& 候选 : 匹配.候选组) {
            const auto 角色 = 绑定正式模式局部角色(项.模式.定义,候选.材料);
            if (!角色 || !角色->contains(项.上位角色) || 候选.出现组.size() != 角色->size()) continue;
            const auto 短语 = 角色->at(项.上位角色);
            const auto 起点 = static_cast<std::size_t>(短语.data() - 正文.data());
            auto 起 = 取段界(起点);
            const auto 止 = 取段界(起点 + 短语.size());
            if (止 > 段.size() || 起 >= 止) continue;
            if (项.修饰角色) {
                const auto 修饰 = 角色->find(*项.修饰角色);
                if (修饰 == 角色->end() || 修饰->second.empty()) continue;
                const auto 前 = static_cast<std::size_t>(修饰->second.data() - 正文.data());
                const auto 后 = 前 + 修饰->second.size();
                if (后 > 起点 || 取段界(后) > 段.size()) continue;
                起 = 取段界(前);
                if (起 >= 止) continue;
            }
            const auto i = 止 - 1;
            const auto& 名 = 段[i].规范化词面;
            if (!段[i].可作正文取材 || 名 == *被释规范 || 属于(名,字词说明中心词)
                || (i > 首序 && 属于(段[i-1].规范化词面,并列连词))) continue;
            // 同一批句式里的固定虚词不能反过来充当上位词。
            if (std::ranges::any_of(模式组,[&](const auto& m) {
                return std::ranges::any_of(m.模式.定义.组成项组,[&](const auto& x) {
                    return x.种类 == 新语言表达组成种类::固定词面 && x.词面 == 名;
                });
            })) continue;
            if (中心 && *中心 != i) return 缺规则(std::move(结果), "上位中心有歧义");
            // 同中心多种合法切分只保留共同修饰范围，不把结构固定词算作修饰。
            中心 = i;
            修饰起 = std::max(修饰起,起);
        }
    }
    if (!中心) return 缺规则(std::move(结果), "无明确的上下位句式");
    结果.状态 = 词典释义解读状态::已解读;
    结果.结构 = 词典上下位结构;
    结果.中心词 = 段[*中心];
    if (修饰起 < *中心) {
        结果.修饰起始标量 = 段[修饰起].起始标量;
        结果.修饰结束标量 = 段[*中心].起始标量;
    }
    return 结果;
}

} // namespace 海中鱼巣
