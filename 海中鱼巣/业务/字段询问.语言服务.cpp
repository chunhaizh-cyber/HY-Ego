#include "字段询问.语言服务.h"
#include "表达.基础语言.h"
#include "表达.组织.h"
#include "新_外设世界树类.h"
#include "../领域/接收认知来源.数据.h"
#include "../领域/新_需求类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_存在类.h"
#include "../领域/新_词类.h"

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

struct 填项模式 final {
    稳定编码 节点, 结构;
    新语言表达模式定义 定义;
    std::map<std::string, 角色> 槽角色;
};
struct 填项模式读取 final {
    文字状态 状态 = 文字状态::缺知识;
    std::vector<填项模式> 模式组;
};
填项模式读取 读填项模式(稳定编码 语种, const 新_语言类& 语言, const 新_词类& 词) {
    const auto 模式组 = 语言.枚举全部表达模式(语种, 词);
    if (模式组.状态 == 新语言知识状态::读取漂移) return {文字状态::前提已变化};
    if (模式组.状态 == 新语言知识状态::未找到) return {};
    if (模式组.状态 != 新语言知识状态::已完成)
        throw std::logic_error("field question expression modes not completely read");
    填项模式读取 结果;
    for (const auto& 模式 : 模式组.信息组) {
        const auto 结构 = 语言.获取结构概念(模式.结构概念节点);
        if (结构.状态 == 新语言知识状态::读取漂移) return {文字状态::前提已变化};
        if (结构.状态 != 新语言知识状态::已完成 || !结构.信息)
            throw std::logic_error("field question mode structure unavailable");
        const auto& 定义 = 结构.信息->定义;
        if (定义.细目 != 新语言结构目的细目::填项问
            || 定义.操作 != 新语言知识含义操作::特征描述
            || 定义.含义角色组.size() != 3 || 模式.定义.实现知识节点) continue;
        const auto 有角色 = [&](角色 参数, 新语言知识角色种类 种类, 新语言知识角色类别 类别) {
            return std::ranges::any_of(定义.含义角色组, [&](const auto& 项) {
                return 项.参数角色 == 参数 && 项.种类 == 种类
                    && 项.允许类别组 == std::vector{类别};
            });
        };
        using K = 新语言知识角色种类;
        using C = 新语言知识角色类别;
        if (!有角色(角色::主体, K::领域对象引用, C::正式信息节点)
            || !有角色(角色::特征类型, K::特征类型引用, C::正式特征类型)
            || !有角色(角色::特征值, K::查询变量, C::查询特征值)) continue;
        填项模式 项{模式.节点, 模式.结构概念节点, 模式.定义};
        for (const auto& 映射 : 模式.定义.映射组) {
            const auto 语义 = std::ranges::find(定义.含义角色组, 映射.含义角色局部编号,
                &新语言结构含义角色::局部编号);
            if (语义 == 定义.含义角色组.end()) throw std::logic_error("field question mode mapping is not closed");
            项.槽角色.emplace(映射.槽位字母, 语义->参数角色);
        }
        // 本批只消费两个文面槽。待求角色由正式填项结构及字段范围表达。
        if (项.槽角色.size() != 2
            || !std::ranges::any_of(项.槽角色, [](const auto& 槽) { return 槽.second == 角色::主体; })
            || !std::ranges::any_of(项.槽角色, [](const auto& 槽) { return 槽.second == 角色::特征类型; })) continue;
        结果.模式组.push_back(std::move(项));
    }
    if (!结果.模式组.empty()) 结果.状态 = 文字状态::已生成且唯一回读;
    return 结果;
}

std::vector<模式材料> 解析完整模式(std::string_view 正文, const 填项模式& 模式) {
    const auto& 组成项 = 模式.定义.组成项组;
    std::vector<模式材料> 结果;
    模式材料 当前;
    const auto 递进 = [&](const auto& self, std::size_t 位置, std::string_view 剩余) -> void {
        if (结果.size() > 1) return;
        if (位置 == 组成项.size()) {
            if (剩余.empty()) 结果.push_back(当前);
            return;
        }
        const auto& 项 = 组成项[位置];
        if (项.种类 == 组成::固定词面) {
            if (剩余.starts_with(项.词面)) self(self, 位置 + 1, 剩余.substr(项.词面.size()));
            return;
        }
        const auto 语义 = 模式.槽角色.at(项.槽位字母);
        const auto 试槽 = [&](std::size_t 末尾) {
            if (末尾 == 0 || !当前.emplace(语义, 剩余.substr(0, 末尾)).second) return;
            self(self, 位置 + 1, 剩余.substr(末尾));
            当前.erase(语义);
        };
        if (位置 + 1 == 组成项.size()) {
            试槽(剩余.size());
        } else if (组成项[位置 + 1].种类 == 组成::固定词面) {
            const auto& 边界 = 组成项[位置 + 1].词面;
            for (auto 末尾 = 剩余.find(边界); 末尾 != std::string_view::npos && 结果.size() < 2;
                末尾 = 剩余.find(边界, 末尾 + 边界.size())) 试槽(末尾);
        }
    };
    递进(递进, 0, 正文);
    return 结果;
}

struct 原问引用 final {
    新外设消息信息 消息;
    新需求治理信息 需求;
    新接收统一含义 含义;
    std::vector<基础联合节点快照> 保护;
};
std::optional<原问引用> 读同源需求(const 新外设消息信息& 消息, 稳定编码 语种,
    const 新_外设世界树类& 外设, const 新_需求类& 需求, const 新_语言类& 语言,
    const 新_特征类& 特征) {
    const 新接收认知来源键 键{消息.消息节点, 0, 标量长度(消息.UTF8正文), {}};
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
} // namespace

void 登记枚举字段询问表达模式(新_语言类& 语言, 新_词类& 词, 稳定编码 语种) {
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    constexpr auto 前引 = "关于您说的“";
    constexpr auto 后引 = "”，";
    constexpr auto 问词 = "是什么？";
    const std::string 版本 = "统一关系正式字段填项-v1";
    for (const auto* 固定词 : {前引, 后引, 问词}) {
        if (!词.建立或取得词条({语种, 严格UTF8字节精确规范化合同节点, 固定词, {}}).词条节点)
            throw std::logic_error("formal field question fixed word unavailable");
    }
    const 新语言结构概念定义 结构{"SC-正式字段-同窗引用填项问", 新语言结构信息种类::特征值,
        新语言结构目的细目::填项问, 新语言知识含义操作::特征描述,
        {{"D", K::领域对象引用, 角色::主体, {C::正式信息节点}},
         {"FT", K::特征类型引用, 角色::特征类型, {C::正式特征类型}},
         {"V", K::查询变量, 角色::特征值, {C::查询特征值}, true}}};
    const auto 已登记 = 语言.建立或取得结构概念(结构, 版本);
    if (已登记.状态 != 新语言知识状态::已完成 || !已登记.信息)
        throw std::logic_error("formal field question structure unavailable");
    新语言表达模式定义 模式;
    模式.模式标识 = "正式信息字段.同窗原句引述填项";
    模式.槽位表 = {{"D"}, {"FT"}};
    模式.组成项组 = {{组成::固定词面, 前引, {}}, {组成::模式槽位, {}, "D"},
        {组成::固定词面, 后引, {}}, {组成::模式槽位, {}, "FT"}, {组成::固定词面, 问词, {}}};
    模式.映射组 = {{"D", "D"}, {"FT", "FT"}};
    const auto 结果 = 语言.建立或取得表达模式(语种, 已登记.信息->节点, 模式, 版本, 词);
    if (结果.状态 != 新语言知识状态::已完成 || !结果.信息)
        throw std::logic_error("formal field question expression mode unavailable");
}

字段询问语言服务::字段询问语言服务(const 新_语言类& 语言,const 新_词类& 词,
    const 概念_名称关系类& 名称,const 概念_存在类& 存在概念,const 概念_特征类& 特征概念,
    const 新_存在类& 存在,const 新_自然语言世界树类& 语言世界,const 新_特征类& 特征,
    const 新_需求类* 需求,const 新_外设世界树类* 外设) noexcept
    :语言_(语言),词_(词),名称_(名称),存在概念_(存在概念),特征概念_(特征概念),存在_(存在),
     语言世界_(语言世界),特征_(特征),需求_(需求),外设_(外设) {}

新表达结构组织结果 字段询问语言服务::组织字段询问(
    const 新正式字段询问目标& 目标,const 正式信息参数读取结果& D,const 正式信息参数读取结果& Q) const {
    return 组织具体表达结构(从字段询问目标形成表达需求(目标),语言_,D,Q,特征概念_,存在_,特征_);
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
    if (!来源需求 || !来源需求->首次接收认知来源) return {文字状态::缺指称};
    const auto& 首来源 = *来源需求->首次接收认知来源;
    const auto 原消息 = 外设_->读取消息(首来源.键.接收消息节点);
    if (!原消息 || !同窗(*原消息) || 首来源.键.原文起点 != 0
        || 首来源.键.原文终点 != 标量长度(原消息->UTF8正文)
        || !首来源.键.根出现路径.empty()) return {文字状态::缺指称};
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
    std::optional<std::string> 字段名;
    for (const auto 名称 : 名称组.名称关系节点组) {
        const auto 关系 = 名称_.获取名称关系(名称);
        if (关系.状态 == N::资源失败) throw std::bad_alloc{};
        if (关系.状态 != N::已找到 || !关系.信息) return {文字状态::前提已变化};
        const auto 词 = 词_.获取词条(关系.信息->词条节点);
        if (词.状态 == W::资源失败) throw std::bad_alloc{};
        if (词.状态 != W::已找到 || !词.信息) return {文字状态::前提已变化};
        if (词.信息->语言节点 != 目标.语言节点 || !可引用单句(词.信息->规范化词面)) continue;
        if (字段名 && *字段名 != 词.信息->规范化词面) return {文字状态::多义};
        字段名 = 词.信息->规范化词面;
    }
    if (!字段名) return {文字状态::缺名称};

    const auto 成文模式 = 读填项模式(目标.语言节点, 语言_, 词_);
    if (成文模式.状态 != 文字状态::已生成且唯一回读) return {成文模式.状态};
    if (成文模式.模式组.size() != 1) return {文字状态::多义};
    const auto& 选用 = 成文模式.模式组.front();
    const 模式材料 正向取材{{角色::主体, *引文}, {角色::特征类型, *字段名}};
    std::string 正文;
    for (const auto& 项 : 选用.定义.组成项组) {
        if (项.种类 == 组成::固定词面) 正文.append(项.词面);
        else 正文.append(正向取材.at(选用.槽角色.at(项.槽位字母)));
    }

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
        || 反读->含义网 != 已组织.含义网 || 反读->所用组织知识节点 != 已组织.所用组织知识节点)
        return {文字状态::前提已变化};
    auto 保护 = 已组织.完整保护;
    if (!合并保护(保护, 反读->完整保护) || !合并保护(保护, 原问->保护))
        return {文字状态::前提已变化};
    using P = 基础节点组追加状态;
    const auto 完整 = 全局基础数据集.核验联合节点预期(保护);
    if (完整 == P::资源失败) throw std::bad_alloc{};
    if (完整 == P::预期不符) return {文字状态::前提已变化};
    if (完整 != P::已完成) throw std::logic_error("field question joint evidence not verifiable");
    return {文字状态::已生成且唯一回读, std::move(正文), std::move(读回知识),
        已组织.含义网, 已组织.所用组织知识节点, std::move(保护)};
}
} // namespace 海中鱼巣