#include "新_外设世界树类.h"
#include "世界树.引用组合.h"
#include "../领域/结构.窗口消息.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/新_方法类.h"
#include "../领域/新_方法参数场景.h"
#include "../领域/结构键.绑定.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include "../核心/容错检查.h"
#include "../领域/世界挂接.全局根.h"
#include "../领域/数据服务.外设词典记录类.h"

#include <array>
#include <algorithm>
#include <chrono>
#include <cwchar>
#include <functional>
#include <limits>
#include <map>
#include <mutex>
#include <new>
#include <stdexcept>
#include <set>
#include <tuple>
#include <thread>

namespace 海中鱼巣 {
namespace {
稳定编码 外设根{};
std::set<稳定编码> 文件场景组;
// 历史窗口仍供原消息溯源，但进程重开后不拥有其传输权。
std::set<稳定编码> 本次窗口;
std::array<稳定编码, 6> 类型{};
std::array<稳定编码, 2> 消息类型{};
稳定编码 输出队列类型{};
稳定编码 词典批次类型{};
// 先分配记录再发表C；此映射只保存尚未完成的创建责任，不是场景类别事实。
std::map<std::string, 稳定编码, std::less<>> 待完成词典场景;
// 私有消息结构的字段键；消息不是普通存在，不能借用存在身份。
constexpr std::size_t 接收回应字段 = 12;
constexpr std::size_t 发送对应输出字段 = 13;
constexpr std::size_t 输出关联问题字段 = 14;
constexpr std::size_t 接纳会话绑定人字段 = 15;
constexpr std::size_t 本窗身份自述字段 = 16;
constexpr std::size_t 输出表达需求字段 = 17;
constexpr std::size_t 输出窗口收件时间字段 = 18;
constexpr std::size_t 输出答复原消息字段 = 19;
constexpr std::size_t 输出答复正式表达字段 = 20;
std::array<稳定编码, 21> 消息字段{};
稳定编码 消息根{};
constexpr std::string_view 消息根标记 = "HY-Ego/外设消息/登记根/v1";
enum class 文件键 : std::size_t { 记录类型, 消息, 全文, 交互者, 主体, 动作, 定位, 身份, 区间, 采用, 前置, 词序, 词条, 数量 };
std::array<稳定编码, static_cast<std::size_t>(文件键::数量)> 文件字段{};
稳定编码 件键(文件键 键) { return 文件字段[static_cast<std::size_t>(键)]; }
enum class 交互确认键 : std::size_t { 窗口确认, 场景, 窗口, 会话, 对话框, 时间, 数量 };
std::array<稳定编码, static_cast<std::size_t>(交互确认键::数量)> 交互确认字段{};
稳定编码 确认字段(交互确认键 键) { return 交互确认字段[static_cast<std::size_t>(键)]; }
const 新_特征值类* 消息值服务 = nullptr;
std::mutex 外设互斥;

constexpr std::array<const char*, 9> 外设窗口类型名称{
    "外设对话框公开会话", "外设对话框标识", "外设对话框接收数量", "外设对话框接收内容",
    "外设对话框发送数量", "外设对话框发送内容", "外设对话框接收消息", "外设对话框发送消息",
    "外设对话框输出队列"
};

std::array<稳定编码, 7> 窗口类型组(const std::array<稳定编码, 6>& 分类,
    const std::array<稳定编码, 2>& 消息分类, 稳定编码 队列) noexcept {
    return {分类[2], 分类[3], 分类[4], 分类[5], 消息分类[0], 消息分类[1], 队列};
}

enum class 外设窗口角色 { 窗口, 对端, 不完整 };
外设窗口角色 读取窗口角色(std::span<const 新外设顶层特征头> 特征组,
    const std::array<稳定编码, 7>& 分类) {
    if (std::ranges::any_of(特征组, [&](const auto& 项) { return 项.类型根 == 分类.front(); }))
        return 外设窗口角色::窗口;
    if (std::ranges::any_of(特征组, [&](const auto& 项) {
            return std::ranges::find(分类, 项.类型根) != 分类.end();
        })) return 外设窗口角色::不完整;
    return 外设窗口角色::对端;
}

std::optional<新外设对话框定位> 解码窗口特征定位(稳定编码 场景, 稳定编码 窗口,
    std::span<const 新外设顶层特征头> 特征组, const std::array<稳定编码, 7>& 分类) {
    std::array<std::optional<稳定编码>, 7> 特征{};
    for (const auto& 项 : 特征组) {
        const auto 类型位置 = std::ranges::find(分类, 项.类型根);
        if (类型位置 == 分类.end()) return {};
        auto& 槽 = 特征[类型位置 - 分类.begin()];
        if (槽) return {};
        槽 = 项.特征;
    }
    if (!特征[0] || !特征[1] || 特征[2].has_value() != 特征[3].has_value()) return {};
    return 新外设对话框定位{场景, 窗口, *特征[0], *特征[1], 特征[2], 特征[3],
        特征[4], 特征[5], 特征[6]};
}

特征概念定义 外设窗口类型定义(std::size_t 序号) {
    using M = 特征概念材料物理类型;
    using C = 特征概念比较规则;
    using A = 特征概念聚合规则;
    特征概念定义 定义;
    if (序号 == 2 || 序号 == 4) {
        定义.值域 = std::vector<特征概念I64闭区间>{{0, (std::numeric_limits<std::int64_t>::max)()}};
        定义.聚合规则 = A::I64连续值归组;
    } else {
        定义.材料类型 = 序号 < 6 ? M::UTF8字符串 : M::U64数组;
        定义.值域 = 特征概念全材料值域{};
        定义.比较规则 = 序号 == 6 || 序号 == 7 ? C::消息集合身份判等 : C::完整材料精确;
        定义.聚合规则 = A::完整材料精确集合;
    }
    return 定义;
}

// 诊断责任：向上送出资源错误，结构错误返回原状态供调用者收束。
基础结构操作状态 核验外设消息根字段(
    const 基础联合节点快照& 快照, 稳定编码 根, 稳定编码 成员键) {
    using S = 基础结构操作状态;
    if (!有效(根) || !有效(成员键) || 根 == 成员键 || 快照.结构.节点.编码 != 根)
        return S::内部不一致;
    std::set<稳定编码> 已见成员;
    bool 已见根键 = false;
    for (const auto& 字段 : 快照.结构.字段组) {
        if (字段.字段节点 == 根) {
            const auto* 值 = std::get_if<基础值>(&字段.内容);
            const auto* 名 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
            if (已见根键 || 字段.所属节点 != 根 || !名 || *名 != 消息根标记)
                return S::内部不一致;
            已见根键 = true;
            continue;
        }
        const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
        if (字段.所属节点 != 根 || 字段.字段节点 != 成员键
            || !节点 || !有效(*节点) || !已见成员.insert(*节点).second)
            return S::内部不一致;
    }
    return 已见根键 ? S::已完成 : S::内部不一致;
}

基础联合节点快照 读取消息快照(稳定编码 节点, const 基础数据集& 数据 = 全局基础数据集) {
    const auto 结果 = 数据.查询节点组完整结构({节点});
    if (结果.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (结果.状态 != 基础结构操作状态::已完成 || 结果.节点组.size() != 1 || !结果.节点组[0].快照)
        throw std::runtime_error("peripheral message snapshot unavailable");
    return *结果.节点组[0].快照;
}
bool 消息快照相同(const 基础联合节点快照& 左, const 基础联合节点快照& 右) {
    return 左.结构.节点 == 右.结构.节点 && 左.结构.字段组 == 右.结构.字段组
        && 左.入向字段组 == 右.入向字段组 && 左.入向外部关系组 == 右.入向外部关系组
        && 左.出向外部关系组 == 右.出向外部关系组;
}
const 基础字段内容* 查唯一外设字段(const 基础节点结构& 结构, 稳定编码 键) {
    const 基础字段内容* 命中 = nullptr;
    for (const auto& 字段 : 结构.字段组) {
        if (字段.字段节点 != 键) continue;
        if (命中) throw std::runtime_error("peripheral field duplicated");
        命中 = &字段.内容;
    }
    return 命中;
}

const 基础字段内容& 取外设字段(const 基础节点结构& 结构, 稳定编码 键) {
    if (const auto* 命中 = 查唯一外设字段(结构, 键)) return *命中;
    throw std::runtime_error("peripheral field missing");
}

新外设消息来源键 解码外设消息来源(const 基础节点结构& 消息, std::span<const 稳定编码> 字段键, 稳定编码 登记根) {
    if (std::get<稳定编码>(取外设字段(消息, 字段键[0])) != 字段键[11]
        || std::get<稳定编码>(取外设字段(消息, 字段键[1])) != 登记根)
        throw std::runtime_error("peripheral message identity corrupt");
    新外设消息来源键 来源;
    来源.公开宿主会话 = std::get<std::string>(std::get<基础值>(取外设字段(消息, 字段键[4])).材料);
    来源.对话框标识 = std::get<std::string>(std::get<基础值>(取外设字段(消息, 字段键[5])).材料);
    const auto 方向 = std::get<std::int64_t>(std::get<基础值>(取外设字段(消息, 字段键[6])).材料);
    const auto& 序号 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(取外设字段(消息, 字段键[7])).材料);
    if ((方向 != 1 && 方向 != 2 && 方向 != 3) || 序号.size() != 1 || !序号[0]
        || 来源.公开宿主会话.empty() || 来源.对话框标识.empty())
        throw std::runtime_error("peripheral message source invalid");
    来源.方向 = static_cast<新外设消息方向>(方向);
    来源.来源序号 = 序号[0];
    return 来源;
}

template<class 正文读取>
新外设消息信息 解码外设消息(const 基础节点结构& 消息, std::span<const 稳定编码> 字段键,
    稳定编码 登记根, 正文读取&& 读取正文) {
    const auto 节点 = 消息.节点.编码;
    const auto 查 = [&](std::size_t 位置) { return 查唯一外设字段(消息, 字段键[位置]); };
    const auto 取 = [&](std::size_t 位置) -> const 基础字段内容& { return 取外设字段(消息, 字段键[位置]); };
    新外设消息信息 结果;
    结果.消息节点 = 节点;
    结果.来源 = 解码外设消息来源(消息, 字段键, 登记根);
    结果.场景节点 = std::get<稳定编码>(取(2));
    结果.窗口节点 = std::get<稳定编码>(取(3));
    const auto* 回应 = 查(接收回应字段);
    const auto* 对应输出 = 查(发送对应输出字段);
    const auto* 问题 = 查(输出关联问题字段);
    const auto* 绑定人 = 查(接纳会话绑定人字段);
    const auto* 身份自述 = 查(本窗身份自述字段);
    const auto* 表达需求 = 查(输出表达需求字段);
    const auto* 收件时间 = 查(输出窗口收件时间字段);
    const auto* 答复原消息 = 查(输出答复原消息字段);
    const auto* 答复表达 = 查(输出答复正式表达字段);
    if (消息.字段组.size() != 10 + static_cast<std::size_t>(回应 != nullptr)
            + static_cast<std::size_t>(对应输出 != nullptr) + static_cast<std::size_t>(问题 != nullptr)
            + static_cast<std::size_t>(绑定人 != nullptr) + static_cast<std::size_t>(身份自述 != nullptr)
             + static_cast<std::size_t>(表达需求 != nullptr) + static_cast<std::size_t>(收件时间 != nullptr)
            + static_cast<std::size_t>(答复原消息 != nullptr) + static_cast<std::size_t>(答复表达 != nullptr)
        || ((回应 || 绑定人 || 身份自述) && 结果.来源.方向 != 新外设消息方向::接收)
        || (对应输出 && 结果.来源.方向 != 新外设消息方向::发送)
        || ((问题 || 表达需求 || 收件时间 || 答复原消息 || 答复表达) && 结果.来源.方向 != 新外设消息方向::输出)
        || ((答复原消息 != nullptr) != (答复表达 != nullptr))
        || (答复原消息 && (问题 || 表达需求)) || (收件时间 && !表达需求 && !答复原消息))
        throw std::runtime_error("peripheral reply field shape invalid");
    if (答复原消息) {
        const auto M=std::get<稳定编码>(*答复原消息), A=std::get<稳定编码>(*答复表达);
        if (!有效(M) || !有效(A) || M==A || M==节点 || A==节点)
            throw std::runtime_error("peripheral output reply endpoint invalid");
        结果.答复原消息=M; 结果.答复正式表达=A;
    }
    if (回应) {
        const auto 编码 = std::get<稳定编码>(*回应);
        if (!有效(编码) || 编码 == 节点) throw std::runtime_error("peripheral reply endpoint invalid");
        结果.回应消息节点 = 编码;
    }
    if (对应输出) {
        const auto 编码 = std::get<稳定编码>(*对应输出);
        if (!有效(编码) || 编码 == 节点) throw std::runtime_error("peripheral sent output endpoint invalid");
        结果.对应输出消息节点 = 编码;
    }
    if (问题) {
        const auto 编码 = std::get<稳定编码>(*问题);
        if (!有效(编码) || 编码 == 节点) throw std::runtime_error("peripheral question endpoint invalid");
        结果.关联问题 = 编码;
    }
    if (绑定人) {
        const auto 编码 = std::get<稳定编码>(*绑定人);
        if (!有效(编码) || 编码 == 节点) throw std::runtime_error("peripheral admission binding endpoint invalid");
        结果.接纳会话绑定人 = 编码;
    }
    if (身份自述) {
        const auto 定义 = std::get<稳定编码>(*身份自述);
        if (!有效(定义) || 定义 == 节点) throw std::runtime_error("peripheral identity claim source invalid");
        结果.本窗身份自述语言定义 = 定义;
    }
    if (表达需求) {
        const auto 编码=std::get<稳定编码>(*表达需求);
        if (!有效(编码) || 编码==节点) throw std::runtime_error("peripheral expression source invalid");
        结果.表达需求=编码;
    }
    if (收件时间) {
        const auto 纳秒=std::get<std::int64_t>(std::get<基础值>(*收件时间).材料);
        if (纳秒<=0) throw std::runtime_error("peripheral receipt timestamp invalid");
        结果.窗口收件时间=新状态强时间{新状态时间语义::实例绝对UTC,纳秒};
    }
    结果.正文材料节点 = std::get<稳定编码>(取(8));
    结果.正式记录时间 = {新状态时间语义::实例绝对UTC,
        std::get<std::int64_t>(std::get<基础值>(取(9)).材料)};
    const auto 正文 = 读取正文(结果.正文材料节点);
    const auto* 文本 = 正文 ? std::get_if<std::string>(&正文->材料) : nullptr;
    if (!文本 || 正文->物理类型 != 材料物理类型::UTF8字符串 || 文本->empty()
        || !新_语言类::严格UTF8字节串有效(*文本) || 结果.正式记录时间.纳秒 < 0)
        throw std::runtime_error("peripheral message body/time corrupt");
    结果.UTF8正文 = *文本;
    return 结果;
}

template<class 正文读取>
std::optional<新外设消息信息> 读取正式消息结构(稳定编码 节点, const 基础数据集& 数据,
    std::span<const 稳定编码> 字段键, 稳定编码 登记根, 正文读取&& 读取正文,
    std::vector<基础联合节点快照>* 保护, const std::set<稳定编码>* 已核验根成员 = nullptr) {
    const auto 结构 = 数据.查询完整节点结构(节点);
    if (结构.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (结构.状态 == 基础结构操作状态::节点不存在) return std::nullopt;
    if (结构.状态 != 基础结构操作状态::已完成 || !结构.结构)
        throw std::runtime_error("peripheral message node read failed");
    // 其它节点和私有空节点不是消息；有消息类型却结构不全是工程故障。
    const auto 类型字段 = std::find_if(结构.结构->字段组.begin(), 结构.结构->字段组.end(),
        [&](const auto& 字段) { return 字段.字段节点 == 字段键[0]; });
    if (类型字段 == 结构.结构->字段组.end() || 类型字段->内容 != 基础字段内容{字段键[11]})
        return std::nullopt;
    const auto 消息 = 读取消息快照(节点, 数据);
    if (已核验根成员) {
        if (!已核验根成员->contains(节点))
            throw std::runtime_error("peripheral message absent from the verified root");
    } else {
        const auto 根 = 读取消息快照(登记根, 数据);
        std::size_t 持有数 = 0;
        for (const auto& 字段 : 根.结构.字段组)
            if (字段.字段节点 == 字段键[10] && 字段.内容 == 基础字段内容{节点}) ++持有数;
        if (持有数 != 1) throw std::runtime_error("peripheral message source ownership corrupt");
    }
    auto 结果 = 解码外设消息(消息.结构, 字段键, 登记根, std::forward<正文读取>(读取正文));
    // 入口读取仅定位不可变端点；全部保护来自一次L1联合读取，不能把正常的
    // 其它消息追加导致的根变化当作消息损坏，也不跨批拼接保护快照。
    std::vector<稳定编码> 待核{节点, 结果.场景节点, 结果.窗口节点, 结果.正文材料节点};
    if (!已核验根成员) 待核.push_back(登记根);
    const auto 批 = 数据.查询节点组完整结构(待核);
    if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 待核.size())
        throw std::runtime_error("peripheral message joint identity read failed");
    std::vector<基础联合节点快照> 快照;
    for (const auto& 项 : 批.节点组) {
        if (!项.快照) throw std::runtime_error("peripheral message identity endpoint disappeared");
        if (项.查询节点 == 节点 && 项.快照->结构.字段组 != 消息.结构.字段组)
            throw std::runtime_error("peripheral immutable message content changed");
        if (保护) 快照.push_back(*项.快照);
    }
    if (保护) 保护->insert(保护->end(), 快照.begin(), 快照.end());
    return 结果;
}

std::optional<新外设消息信息> 读取正式消息(
    稳定编码 节点, std::vector<基础联合节点快照>* 保护 = nullptr) {
    return 读取正式消息结构(节点, 全局基础数据集, 消息字段, 消息根, [](稳定编码 正文) {
        return 消息值服务 ? 消息值服务->获取特征值(正文) : std::nullopt;
    }, 保护);
}
template<class 查挂接, class 查确认>
新外设网页交互确认结果 读取窗口确认结构(
    const 新外设对话框定位& 定位, std::string_view 会话, std::string_view 对话框,
    const 基础联合节点快照& 窗口, std::span<const 稳定编码> 字段键,
    查挂接&& 唯一挂接, 查确认&& 读取确认) {
    using S = 新外设事实状态;
    using K = 交互确认键;
    if (窗口.结构.节点.编码 != 定位.窗口节点)
        throw std::logic_error("peripheral confirmation window identity mismatch");
    const auto 挂接键 = 字段键[static_cast<std::size_t>(K::窗口确认)];
    const auto* 确认引用 = 查唯一外设字段(窗口.结构, 挂接键);
    if (!确认引用) return {S::未找到};
    const auto ID = std::get<稳定编码>(*确认引用);
    if (!唯一挂接(ID, 挂接键)) throw std::logic_error("peripheral confirmation attachment mismatch");
    const auto& 确认 = 读取确认(ID);
    const auto 取 = [&](K 键) -> const 基础字段内容& {
        return 取外设字段(确认.结构, 字段键[static_cast<std::size_t>(键)]);
    };
    const auto 时间 = std::get<std::int64_t>(std::get<基础值>(取(K::时间)).材料);
    if (确认.结构.字段组.size()!=5 || 时间<=0
        || std::get<稳定编码>(取(K::场景))!=定位.场景节点
        || std::get<稳定编码>(取(K::窗口))!=定位.窗口节点
        || std::get<std::string>(std::get<基础值>(取(K::会话)).材料)!=会话
        || std::get<std::string>(std::get<基础值>(取(K::对话框)).材料)!=对话框)
        throw std::logic_error("peripheral interaction confirmation source mismatch");
    return {S::已完成,ID,定位.场景节点,定位.窗口节点,时间};
}

bool 单一外设挂接(std::span<const 基础字段关系> 字段组, 稳定编码 宿主, 稳定编码 目标) {
    return 字段组.size() == 1 && 字段组.front().所属节点 == 宿主 && 字段组.front().内容 == 基础字段内容{目标};
}

新外设网页交互确认结果 读取窗口确认(
    const 新外设对话框定位& 定位, std::string_view 会话, std::string_view 对话框,
    const 基础联合节点快照& 窗口, std::span<const 稳定编码> 字段键 = 交互确认字段,
    const 基础数据集& 数据 = 全局基础数据集) {
    return 读取窗口确认结构(定位, 会话, 对话框, 窗口, 字段键, [&](稳定编码 确认, 稳定编码 挂接键) {
        return &数据 == &全局基础数据集 || 单一外设挂接(数据.查询目标字段(确认, 挂接键), 定位.窗口节点, 确认);
    }, [&](稳定编码 确认) { return 读取消息快照(确认, 数据); });
}

class 外设消息身份读取器 final : public 特征消息成员读取接口 {
public:
    特征消息成员读取结果 读取消息集合成员身份(稳定编码 节点) const noexcept override {
        try {
            const auto dictionary = 外设词典记录类::取得稳定消息身份读取接口().读取消息集合成员身份(节点);
            if (dictionary.状态 != 特征概念规则状态::入口拒绝) return dictionary;
            std::vector<基础联合节点快照> 保护;
            const auto 消息 = 读取正式消息(节点, &保护);
            if (!消息) return {特征概念规则状态::入口拒绝, {}, {}};
            return {特征概念规则状态::已完成, 节点, std::move(保护)};
        } catch (const std::bad_alloc&) { return {特征概念规则状态::资源失败, {}, {}}; }
        catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取外设消息身份", L"正式消息结构损坏，不作为普通非消息结果。");
        }
    }
};
外设消息身份读取器 消息读取器;

std::optional<新外设消息信息> 按来源查找消息(const 新外设消息来源键& 来源) {
    std::optional<新外设消息信息> 结果;
    const auto 根 = 读取消息快照(消息根);
    if (核验外设消息根字段(根, 消息根, 消息字段[10]) != 基础结构操作状态::已完成)
        throw std::runtime_error("peripheral message root corrupt");
    for (const auto& 字段 : 根.结构.字段组) {
        if (字段.字段节点 == 消息根) continue;
        const auto 消息 = 读取正式消息(std::get<稳定编码>(字段.内容));
        if (!消息) throw std::runtime_error("peripheral message root holds invalid message");
        if (消息->来源 != 来源) continue;
        if (结果) throw std::runtime_error("peripheral message source duplicated");
        结果 = 消息;
    }
    if (!消息快照相同(根, 读取消息快照(消息根)))
        throw std::runtime_error("peripheral message index changed while reading");
    return 结果;
}

新状态强时间 当前强时间() {
    return {新状态时间语义::实例绝对UTC,
        std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count()};
}
bool 更新完成(新外设事实状态 状态) {
    return 状态 == 新外设事实状态::已完成 || 状态 == 新外设事实状态::无变化;
}
稳定编码 确保具名类型(新世界事实服务引用& 服务, 稳定编码 语言,
    const char* 名称, const 特征概念定义& 定义) {
    const auto 词 = 服务.词服务.建立或取得词条({语言, 严格UTF8字节精确规范化合同节点, 名称, std::nullopt});
    if (!词.词条节点 || (词.状态 != 新词条建立状态::已建立 && 词.状态 != 新词条建立状态::已复用))
        throw std::runtime_error("peripheral type word unavailable");
    const auto 候选 = 服务.名称关系服务.查询词条候选概念(*词.词条节点);
    if (候选.状态 != 概念名称关系查询状态::已找到 && 候选.状态 != 概念名称关系查询状态::未找到)
        throw std::runtime_error("peripheral named type lookup failed");
    稳定编码 概念{};
    for (const auto 关系节点 : 候选.名称关系节点组) {
        if (有效(概念)) throw std::runtime_error("peripheral type name ambiguous");
        const auto 项 = 服务.名称关系服务.获取名称关系(关系节点);
        if (项.状态 != 概念名称关系查询状态::已找到 || !项.信息)
            throw std::runtime_error("peripheral type name relation unreadable");
        概念 = 项.信息->概念节点;
    }
    if (!有效(概念)) {
        概念 = 服务.特征概念服务.建立或取得特征概念(定义, 服务.特征值服务);
        const auto 名 = 服务.名称关系服务.建立或取得名称关系(概念, *词.词条节点);
        if (!有效(概念) || !名.名称关系节点
            || (名.状态 != 概念名称关系建立状态::已建立 && 名.状态 != 概念名称关系建立状态::已复用))
            throw std::runtime_error("peripheral named type publication failed");
    }
    const auto 已有 = 服务.特征概念服务.获取特征概念(概念);
    if (!已有 || 已有->材料类型 != 定义.材料类型 || 已有->值域 != 定义.值域
        || 已有->单位 != 定义.单位 || 已有->比较规则 != 定义.比较规则
        || 已有->聚合规则 != 定义.聚合规则
        || 服务.特征概念服务.比较单特征概念(概念, 概念).特征类型根 != 概念)
        throw std::runtime_error("peripheral named type definition mismatch");
    return 概念;
}
}

新_外设世界树类::新_外设世界树类(新_世界树类& 世界) noexcept
    : 世界_(世界), 服务_(世界.获取事实服务引用()),
      场景_(外设根, 服务_.存在服务, 服务_.状态服务, 服务_.动态服务) {}

新世界初始化结果 新_外设世界树类::初始化() noexcept {
    try {
        std::unique_lock 锁(外设互斥);
        if (!世界_.已初始化()) return {新世界初始化状态::依赖初始化失败, {}, {}};
        特征概念定义 批次定义;
        批次定义.材料类型 = 特征概念材料物理类型::UTF8字符串;
        批次定义.值域 = 特征概念全材料值域{};
        批次定义.比较规则 = 特征概念比较规则::完整材料精确;
        批次定义.聚合规则 = 特征概念聚合规则::不自动聚合;
        for (;;) {
            const auto ft = 服务_.特征概念服务.建立或取得先天特征类型槽(
                {先天特征类型槽::词典来源批次, 批次定义}, 服务_.特征值服务, {});
            if (ft.状态 == 特征概念规则状态::前提已变化) {
                锁.unlock(); std::this_thread::yield(); 锁.lock(); continue;
            }
            if (ft.状态 == 特征概念规则状态::资源失败)
                return {新世界初始化状态::资源失败, {}, {}};
            if ((ft.状态 != 特征概念规则状态::已完成 && ft.状态 != 特征概念规则状态::无变化)
                || !ft.类型根) throw std::runtime_error("dictionary batch type initialization failed");
            词典批次类型 = *ft.类型根;
            break;
        }
        constexpr std::array<结构键内部::键定义, 消息字段.size() + 交互确认字段.size() + 文件字段.size() + 1> 定义{{
            {"HY-Ego/外设消息/类型字段/v1", &消息字段[0]},
            {"HY-Ego/外设消息/所属根/v1", &消息字段[1]},
            {"HY-Ego/外设消息/场景/v1", &消息字段[2]},
            {"HY-Ego/外设消息/窗口/v1", &消息字段[3]},
            {"HY-Ego/外设消息/公开会话/v1", &消息字段[4]},
            {"HY-Ego/外设消息/对话框/v1", &消息字段[5]},
            {"HY-Ego/外设消息/方向/v1", &消息字段[6]},
            {"HY-Ego/外设消息/来源序号/v1", &消息字段[7]},
            {"HY-Ego/外设消息/正文材料/v1", &消息字段[8]},
            {"HY-Ego/外设消息/记录时间/v1", &消息字段[9]},
            {"HY-Ego/外设消息/成员/v1", &消息字段[10]},
            {"HY-Ego/外设消息/消息类型/v1", &消息字段[11]},
            {"HY-Ego/外设消息/接收回应/v1", &消息字段[12]},
            {"HY-Ego/外设消息/发送对应输出/v1", &消息字段[13]},
            {"HY-Ego/外设消息/输出关联问题/v1", &消息字段[14]},
            {"HY-Ego/外设消息/接纳会话绑定人/v1", &消息字段[15]},
            {"HY-Ego/外设消息/本窗身份自述/v1", &消息字段[16]},
            {"HY-Ego/外设消息/输出表达需求/v1", &消息字段[17]},
            {"HY-Ego/外设消息/窗口收件时间/v1", &消息字段[18]},
            {"HY-Ego/外设消息/答复原消息/v1", &消息字段[19]},
            {"HY-Ego/外设消息/答复正式表达/v1", &消息字段[20]},
            {"HY-Ego/外设确认/窗口确认/v1", &交互确认字段[0]},
            {"HY-Ego/外设确认/场景/v1", &交互确认字段[1]},
            {"HY-Ego/外设确认/窗口/v1", &交互确认字段[2]},
            {"HY-Ego/外设确认/会话/v1", &交互确认字段[3]},
            {"HY-Ego/外设确认/对话框/v1", &交互确认字段[4]},
            {"HY-Ego/外设确认/时间/v1", &交互确认字段[5]},
            {"HY-Ego/外设文件/记录类型/v1", &文件字段[0]},
            {"HY-Ego/外设文件/消息/v1", &文件字段[1]},
            {"HY-Ego/外设文件/全文/v1", &文件字段[2]},
            {"HY-Ego/外设文件/交互者/v1", &文件字段[3]},
            {"HY-Ego/外设文件/主体/v1", &文件字段[4]},
            {"HY-Ego/外设文件/动作/v1", &文件字段[5]},
            {"HY-Ego/外设文件/定位/v1", &文件字段[6]},
            {"HY-Ego/外设文件/身份/v1", &文件字段[7]},
            {"HY-Ego/外设文件/区间/v1", &文件字段[8]},
            {"HY-Ego/外设文件/采用/v1", &文件字段[9]},
            {"HY-Ego/外设文件/前置/v1", &文件字段[10]},
            {"HY-Ego/外设文件/词序/v1", &文件字段[11]},
            {"HY-Ego/外设文件/词条/v1", &文件字段[12]},
            {消息根标记, &消息根, true}
        }};
        if (!结构键内部::绑定字段键(全局基础数据集, 定义))
            throw std::runtime_error("peripheral schema identity mismatch");
        if (消息值服务 && 消息值服务 != &服务_.特征值服务)
            throw std::runtime_error("peripheral message value owner changed");
        消息值服务 = &服务_.特征值服务;
        外设词典记录类 词典记录(服务_.特征值服务);
        const auto 词典初始化 = 词典记录.初始化();
        if (词典初始化 != 新词典记录操作状态::已完成 && 词典初始化 != 新词典记录操作状态::已复用)
            throw std::runtime_error("dictionary message schema initialization failed");
        服务_.特征概念服务.装配消息成员读取接口(&消息读取器);
        if (!场景_.初始化()) throw std::runtime_error("peripheral scene initialization failed");
        if (世界挂接内部::定位既有世界根(世界类型登记键::外设, 外设根) != 全局根操作状态::已完成)
            throw std::runtime_error("peripheral root binding failed");
        const bool 已有 = 有效(外设根);
        const auto 根 = 场景_.建立根场景();
        if (!根.场景节点 || !根.专属存在概念节点
            || (根.状态 != 新场景操作状态::已完成 && 根.状态 != 新场景操作状态::无变化)
            || 世界_.获取世界树根场景() == 根.场景节点)
            throw std::runtime_error("peripheral root invalid");
        const auto 挂接 = 新_全局根类::挂接世界根(世界类型登记键::外设, *根.场景节点);
        if (挂接 != 全局根操作状态::已完成 && 挂接 != 全局根操作状态::无变化)
            throw std::runtime_error("peripheral root global attachment failed");
        const auto 语言 = 服务_.语言服务.建立或取得语言({"zh-CN", std::nullopt});
        if (!语言.语言节点) throw std::runtime_error("peripheral language unavailable");
        for (std::size_t 序号 = 0; 序号 < 类型.size(); ++序号) {
            const auto 节点 = 确保具名类型(服务_, *语言.语言节点, 外设窗口类型名称[序号], 外设窗口类型定义(序号));
            if (有效(类型[序号]) && 类型[序号] != 节点) throw std::runtime_error("peripheral type identity changed");
            类型[序号] = 节点;
            for (std::size_t 前序号 = 0; 前序号 < 序号; ++前序号)
                if (类型[序号] == 类型[前序号]) throw std::runtime_error("peripheral distinct types collapsed");
        }
        for (std::size_t 序号 = 0; 序号 < 消息类型.size(); ++序号) {
            const auto 类型序号 = 类型.size() + 序号;
            const auto 节点 = 确保具名类型(服务_, *语言.语言节点,
                外设窗口类型名称[类型序号], 外设窗口类型定义(类型序号));
            if (有效(消息类型[序号]) && 消息类型[序号] != 节点)
                throw std::runtime_error("peripheral message feature type changed");
            消息类型[序号] = 节点;
        }
        const auto 队列序号 = 外设窗口类型名称.size() - 1;
        const auto 队列类型 = 确保具名类型(服务_, *语言.语言节点,
            外设窗口类型名称[队列序号], 外设窗口类型定义(队列序号));
        if (有效(输出队列类型) && 输出队列类型 != 队列类型)
            throw std::runtime_error("peripheral output queue type changed");
        输出队列类型 = 队列类型;
        const auto 登记 = 读取消息快照(消息根);
        if (核验外设消息根字段(登记,消息根,消息字段[10])!=基础结构操作状态::已完成)
            throw std::logic_error("peripheral message root invalid");
        std::set<稳定编码> 成员;
        for (const auto& 项 : 登记.结构.字段组)
            if (项.字段节点 == 消息字段[10]) 成员.insert(std::get<稳定编码>(项.内容));
        std::set<std::tuple<std::string,std::string,新外设消息方向,std::uint64_t>> 来源;
        for (const auto 节点 : 成员) {
            const auto m = 读取正式消息结构(节点,全局基础数据集,消息字段,消息根,
                [&](稳定编码 材料){return 服务_.特征值服务.获取特征值(材料);},nullptr,&成员);
            if (!m || !来源.emplace(m->来源.公开宿主会话,m->来源.对话框标识,
                    m->来源.方向,m->来源.来源序号).second)
                throw std::logic_error("peripheral message provenance invalid");
        }
        恢复文件来源();
        return {已有 ? 新世界初始化状态::无变化 : 新世界初始化状态::已完成,
            根.场景节点, 根.专属存在概念节点};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"初始化外设世界", L"根或正式特征类型不完整。");
    }
}

std::optional<稳定编码> 新_外设世界树类::获取输出队列特征类型() const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return std::nullopt;
        if (!有效(输出队列类型)) throw std::runtime_error("peripheral output queue type unavailable");
        const auto 读取 = 服务_.特征概念服务.读取特征概念定义保护(输出队列类型);
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.前提已变化
            || !读取.信息 || 读取.预期节点组.empty() || 读取.信息->类型根 != 输出队列类型)
            throw std::runtime_error("peripheral output queue definition unavailable");
        const auto& 定义 = 读取.信息->定义;
        if (定义.材料类型 != 特征概念材料物理类型::U64数组
            || !std::holds_alternative<特征概念全材料值域>(定义.值域)
            || 定义.比较规则 != 特征概念比较规则::完整材料精确
            || 定义.聚合规则 != 特征概念聚合规则::完整材料精确集合)
            throw std::runtime_error("peripheral output queue definition corrupt");
        return 输出队列类型;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取外设输出队列特征类型", L"已初始化的正式输出队列定义不完整。");
    }
}

std::optional<稳定编码> 新_外设世界树类::获取接收消息特征类型() const noexcept {
    std::lock_guard lock(外设互斥);
    if (!有效(外设根)) return std::nullopt;
    if (!有效(消息类型[0]))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取接收消息类型", L"外设根已初始化但接收消息类型缺失");
    return 消息类型[0];
}

struct 新_外设世界树类::场景来源身份 final {
    enum class 类别 { 非本树, 网页, 词典, 文件, 正在装配 } 种类 = 类别::非本树;
    std::optional<新场景信息> 场景;
    std::optional<稳定编码> 批次F, 接收F;
};

新_外设世界树类::场景来源身份 新_外设世界树类::读取场景来源身份(稳定编码 C) const {
    for (;;) {
        场景来源身份 out;
        out.场景 = 场景_.获取场景(C);
        if (!out.场景 || out.场景->父场景节点 != 外设根) return out;
        bool webpage = false, refresh = false;
        for (const auto f : out.场景->特征节点组) {
            const auto type = 服务_.特征服务.读取当前特征类型(f);
            if (type.状态 == 新特征类型读取状态::特征不存在) {
                const auto latest = 场景_.获取场景(C);
                if (latest && std::find(latest->特征节点组.begin(), latest->特征节点组.end(), f)
                    != latest->特征节点组.end())
                    throw std::runtime_error("peripheral scene still contains a missing feature");
                refresh = true; break;
            }
            if (type.状态 == 新特征类型读取状态::资源失败) throw std::bad_alloc{};
            if (type.状态 != 新特征类型读取状态::已读取 || !type.特征类型根)
                throw std::runtime_error("peripheral scene feature type unavailable");
            if (*type.特征类型根 == 类型[0] || *type.特征类型根 == 类型[1]) webpage = true;
            auto save = [&](std::optional<稳定编码>& target) {
                if (target) throw std::runtime_error("peripheral scene has duplicate source feature types");
                target = f;
            };
            if (*type.特征类型根 == 词典批次类型) save(out.批次F);
            if (*type.特征类型根 == 消息类型[0]) save(out.接收F);
        }
        if (refresh) continue;
        if (webpage && out.批次F) throw std::runtime_error("peripheral dictionary and web identities overlap");
        if (文件场景组.contains(C)) out.种类=场景来源身份::类别::文件;
        else if (webpage) out.种类 = 场景来源身份::类别::网页;
        else if (out.批次F) out.种类 = 场景来源身份::类别::词典;
        else if (std::any_of(待完成词典场景.begin(), 待完成词典场景.end(),
            [&](const auto& item) { return item.second == C; })) out.种类 = 场景来源身份::类别::正在装配;
        else throw std::runtime_error("peripheral child scene has no source identity");
        return out;
    }
}

新外设词典来源结果 新_外设世界树类::读取词典来源已加锁(稳定编码 C) const {
    using S = 新外设事实状态;
    for (;;) {
        auto source = 读取场景来源身份(C);
        if (source.种类 == 场景来源身份::类别::正在装配) return {S::未就绪, {}};
        if (source.种类 != 场景来源身份::类别::词典) return {S::未找到, {}};
        const auto batch = 服务_.特征服务.获取特征(*source.批次F);
        if (!batch) continue;
        if (!batch->当前值) return {S::未就绪, {}};
        const auto* V = std::get_if<稳定编码>(&*batch->当前值);
        if (!V) throw std::runtime_error("dictionary batch is not a text material reference");
        const auto value = 服务_.特征值服务.获取特征值(*V);
        if (!value) {
            const auto latest = 服务_.特征服务.获取特征(*source.批次F);
            if (!latest || latest->当前值 != batch->当前值) continue;
            throw std::runtime_error("dictionary batch still refers to missing material");
        }
        const auto* text = std::get_if<std::string>(&value->材料);
        if (!text || value->物理类型 != 材料物理类型::UTF8字符串 || text->empty())
            throw std::runtime_error("dictionary source batch material invalid");
        if (!source.场景->直接子场景组.empty() || source.场景->直接成员存在组.size() > 1)
            throw std::runtime_error("dictionary source scene has ambiguous speaker structure");
        if (!source.接收F || source.场景->直接成员存在组.empty()) return {S::未就绪, {}};
        const auto speaker = source.场景->直接成员存在组.front();
        // 唯一成员在本来源场景合同中明确承担词典说话者，不在多个候选中取首个。
        if (!服务_.存在服务.获取存在(speaker)) {
            const auto latest = 场景_.获取场景(C);
            if (!latest || latest->直接成员存在组 != source.场景->直接成员存在组) continue;
            throw std::runtime_error("dictionary source still contains a missing speaker");
        }
        return {S::已完成, 新外设词典来源定位{C, speaker, *source.接收F, *source.批次F, *text}};
    }
}

新外设词典来源结果 新_外设世界树类::按场景读取词典来源(稳定编码 C) const noexcept {
    try {
        std::lock_guard lock(外设互斥);
        if (!有效(外设根)) return {新外设事实状态::未初始化, {}};
        if (!有效(C)) return {新外设事实状态::入口拒绝, {}};
        return 读取词典来源已加锁(C);
    } catch (const std::bad_alloc&) { return {新外设事实状态::资源失败, {}}; }
    catch (const std::length_error&) { return {新外设事实状态::资源失败, {}}; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取词典来源场景", L"来源结构损坏，不伪装未配置或未命中。");
    }
}

新外设词典来源结果 新_外设世界树类::建立或取得词典来源场景(std::string_view batch) noexcept {
    using S = 新外设事实状态;
    try {
        if (batch.empty() || !新_语言类::严格UTF8字节串有效(std::string(batch))) return {S::入口拒绝, {}};
        std::unique_lock lock(外设互斥);
        if (!有效(外设根) || !有效(词典批次类型)) return {S::未初始化, {}};
        // map分配在任何C发表之前；后续记录C编码不分配，也不撤销既有事实。
        auto pending = 待完成词典场景.try_emplace(std::string(batch), 稳定编码{}).first;
        bool changed = false;
        const auto reread = [&] {
            lock.unlock(); std::this_thread::yield(); lock.lock();
            pending = 待完成词典场景.try_emplace(std::string(batch), 稳定编码{}).first;
        };
        for (;;) {
            const auto root = 场景_.获取场景(外设根);
            if (!root) throw std::runtime_error("dictionary peripheral root unavailable");
            std::optional<稳定编码> found;
            bool refresh = false;
            for (const auto C : root->直接子场景组) {
                const auto source = 读取场景来源身份(C);
                if (source.种类 != 场景来源身份::类别::词典) continue;
                const auto F = 服务_.特征服务.获取特征(*source.批次F);
                if (!F) { refresh = true; break; }
                if (!F->当前值) {
                    if (pending->second == C) continue;
                    throw std::runtime_error("dictionary source batch identity was lost");
                }
                if (读取文本特征(*source.批次F) != batch) continue;
                if (found && *found != C) throw std::runtime_error("dictionary batch has multiple source scenes");
                found = C;
            }
            if (refresh) {
                reread();
                continue;
            }
            if (found) {
                if (有效(pending->second) && pending->second != *found)
                    throw std::runtime_error("pending dictionary source conflicts with published batch");
                pending->second = *found;
            }
            if (!有效(pending->second)) {
                const auto made = 场景_.建立场景(外设根);
                if (made.场景节点) pending->second = *made.场景节点;
                if (made.状态 == 新场景操作状态::资源失败) return {S::资源失败, {}};
                if (made.状态 != 新场景操作状态::已完成 || !有效(pending->second))
                    throw std::runtime_error("dictionary source scene creation failed");
                changed = true;
            }
            const auto C = pending->second;
            auto source = 读取场景来源身份(C);
            if (!source.场景) throw std::runtime_error("pending dictionary source disappeared during assembly");
            const auto require = [](新场景操作状态 state) {
                if (state == 新场景操作状态::资源失败) throw std::bad_alloc{};
                if (state != 新场景操作状态::已完成 && state != 新场景操作状态::无变化)
                    throw std::runtime_error("dictionary source assembly step failed");
            };
            const auto featureAdded = [&](const 新场景特征添加结果& result) {
                // 场景层的存在建立失败会折叠底层原因；仅零发表的变化可以重读。
                if (result.存在结果 && !result.存在结果->特征节点 && !result.状态节点) {
                    const auto state = result.存在结果->状态;
                    if (state == 新存在操作状态::前提已变化
                        || state == 新存在操作状态::特征联合更新占用) return false;
                    if (state == 新存在操作状态::资源失败) throw std::bad_alloc{};
                }
                require(result.状态);
                return true;
            };
            if (!source.批次F) {
                const auto V = 服务_.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串, std::string(batch));
                if (!有效(V)) throw std::bad_alloc{};
                if (!featureAdded(场景_.添加场景特征(C, 词典批次类型, V, 当前强时间()))) {
                    reread(); continue;
                }
                changed = true;
            }
            source = 读取场景来源身份(C);
            if (!source.接收F) {
                if (!featureAdded(场景_.添加场景特征区间值(C, 消息类型[0], 特征概念全材料值域{}))) {
                    reread(); continue;
                }
                changed = true;
            }
            source = 读取场景来源身份(C);
            if (source.场景->直接成员存在组.empty()) {
                require(场景_.建立区间成员存在(C, {std::nullopt, {}}).状态);
                changed = true;
            }
            auto ready = 读取词典来源已加锁(C);
            if (ready.状态 != S::已完成 || !ready.定位)
                throw std::runtime_error("dictionary source assembly did not yield a complete location");
            待完成词典场景.erase(pending);
            if (!changed) ready.状态 = S::无变化;
            return ready;
        }
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (const std::exception& error) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立词典来源场景", L"来源装配未完成，保留已发表场景及待完成责任。", error.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立词典来源场景", L"来源装配工程异常，保留已发表事实。");
    }
}

稳定编码 新_外设世界树类::读取类型特征(const std::vector<稳定编码>& 特征组, 稳定编码 类型根) const {
    稳定编码 命中{};
    for (const auto 节点 : 特征组) {
        const auto 特征材料 = 服务_.特征服务.获取特征(节点);
        if (!特征材料) throw std::runtime_error("peripheral feature unreadable");
        const auto 操作结果 = 服务_.特征概念服务.比较单特征概念(特征材料->特征概念节点, 类型根);
        if (操作结果.状态 != 特征概念规则状态::已完成)
            throw std::runtime_error("peripheral feature type unreadable");
        if (操作结果.特征类型根 != 类型根) continue;
        if (有效(命中)) throw std::runtime_error("peripheral duplicate feature type");
        命中 = 节点;
    }
    if (!有效(命中)) throw std::runtime_error("peripheral required feature missing");
    return 命中;
}

std::string 新_外设世界树类::读取文本特征(稳定编码 特征) const {
    const auto 特征材料 = 服务_.特征服务.获取特征(特征);
    const auto* 节点 = 特征材料 && 特征材料->当前值 ? std::get_if<稳定编码>(&*特征材料->当前值) : nullptr;
    const auto 值材料 = 节点 ? 服务_.特征值服务.获取特征值(*节点) : std::nullopt;
    const auto* 文本 = 值材料 ? std::get_if<std::string>(&值材料->材料) : nullptr;
    if (!文本 || 值材料->物理类型 != 材料物理类型::UTF8字符串)
        throw std::runtime_error("peripheral text current value invalid");
    return *文本;
}

std::pair<稳定编码, std::optional<稳定编码>> 新_外设世界树类::区分窗口与交互者(
    const 新场景信息& 场景材料, 新外设对话框定位* 同次定位) const {
    if (同次定位) {
        if (场景材料.父场景节点 != 外设根 || !场景材料.直接子场景组.empty()
            || 场景材料.特征节点组.size() != 2)
            throw std::runtime_error("peripheral dialogue scene incomplete");
        (void)读取文本特征(读取类型特征(场景材料.特征节点组, 类型[0]));
        (void)读取文本特征(读取类型特征(场景材料.特征节点组, 类型[1]));
    }
    const auto& 成员 = 场景材料.直接成员存在组;
    if (成员.empty() || 成员.size() > 2) throw std::runtime_error("peripheral dialogue member count invalid");
    const auto 分类 = 窗口类型组(类型, 消息类型, 输出队列类型);
    std::optional<新外设对话框定位> 定位;
    const auto 读取成员角色 = [&](稳定编码 存在节点) {
        const auto 存在材料 = 服务_.存在服务.获取存在(存在节点);
        if (!存在材料) throw std::runtime_error("peripheral dialogue member unreadable");
        std::vector<新外设顶层特征头> 特征组;
        特征组.reserve(存在材料->特征节点组.size());
        for (const auto 特征节点 : 存在材料->特征节点组) {
            const auto 特征 = 服务_.特征服务.获取特征(特征节点);
            const auto 根 = 特征 ? 服务_.特征概念服务.比较单特征概念(
                特征->特征概念节点, 特征->特征概念节点).特征类型根 : std::nullopt;
            if (!根) throw std::runtime_error("peripheral dialogue member feature type unreadable");
            特征组.push_back({特征节点, *根});
        }
        const auto 角色 = 读取窗口角色(特征组, 分类);
        // 同一次外设持锁读取内，定位和角色使用同一成员及其完整特征头。
        if (同次定位 && 角色 == 外设窗口角色::窗口) {
            if (存在材料->父存在节点 || !存在材料->子存在节点组.empty()
                || 特征组.size() < 2 || 特征组.size() > 7)
                throw std::runtime_error("peripheral window structure incomplete");
            定位 = 解码窗口特征定位(场景材料.节点, 存在材料->节点, 特征组, 分类);
            if (!定位) throw std::runtime_error("peripheral window feature roles invalid");
        }
        return 角色;
    };
    std::optional<稳定编码> 窗口, 交互者;
    for (const auto 存在节点 : 成员) {
        const auto 角色 = 读取成员角色(存在节点);
        if (角色 == 外设窗口角色::窗口) {
            if (窗口) throw std::runtime_error("peripheral dialogue window duplicated");
            窗口 = 存在节点;
        } else {
            if (角色 != 外设窗口角色::对端 || 交互者) throw std::runtime_error("peripheral dialogue interactor invalid");
            交互者 = 存在节点;
        }
    }
    if (!窗口) throw std::runtime_error("peripheral dialogue window missing");
    if (同次定位) *同次定位 = 定位.value();
    return {*窗口, 交互者};
}

新外设对话框定位 新_外设世界树类::读取窗口定位(稳定编码 场景节点) const {
    const auto 场景材料 = 场景_.获取场景(场景节点);
    if (!场景材料) throw std::runtime_error("peripheral dialogue scene incomplete");
    新外设对话框定位 定位{};
    (void)区分窗口与交互者(*场景材料, &定位);
    return 定位;
}

新外设对话框定位 新_外设世界树类::补齐消息集合(const 新外设对话框定位& 定位) {
    const auto 空材料 = 服务_.特征值服务.保存或取得特征值(
        材料物理类型::U64数组, std::vector<std::uint64_t>{});
    if (!有效(空材料)) throw std::runtime_error("peripheral empty message material unavailable");
    for (std::size_t 序号 = 0; 序号 < 2; ++序号) {
        if (序号 == 0 ? 定位.接收消息特征.has_value() : 定位.发送消息特征.has_value()) continue;
        const auto 添加 = 场景_.添加场景内存在特征(定位.场景节点, 定位.窗口节点,
            消息类型[序号], 空材料, 当前强时间());
        if (添加.状态 != 新场景操作状态::已完成)
            throw std::runtime_error("peripheral message feature initialization failed");
    }
    if (!定位.输出队列特征) {
        const auto 添加 = 场景_.添加场景内存在特征(定位.场景节点, 定位.窗口节点,
            输出队列类型, 空材料, 当前强时间());
        if (添加.状态 != 新场景操作状态::已完成)
            throw std::runtime_error("peripheral output queue initialization failed");
    }
    return 读取窗口定位(定位.场景节点);
}

std::optional<新外设对话框定位> 新_外设世界树类::查找正式窗口(
    std::string_view 公开宿主会话, std::string_view 对话框标识) const {
    const auto 根 = 场景_.获取场景(外设根);
    if (!根) throw std::runtime_error("peripheral root unreadable");
    std::optional<新外设对话框定位> 命中;
    for (const auto 节点 : 根->直接子场景组) {
        const auto 来源 = 读取场景来源身份(节点);
        if (来源.种类 != 场景来源身份::类别::网页) continue;
        // 同次持外设锁，按来源已读的场景定位成员。随后独立重读会话和对话框标识。
        if (!来源.场景 || 来源.场景->节点 != 节点)
            throw std::runtime_error("peripheral dialogue scene incomplete");
        新外设对话框定位 定位{};
        (void)区分窗口与交互者(*来源.场景, &定位);
        const auto 场景材料 = 场景_.获取场景(节点);
        if (!场景材料) throw std::runtime_error("peripheral scene disappeared");
        if (读取文本特征(读取类型特征(场景材料->特征节点组, 类型[0])) != 公开宿主会话
            || 读取文本特征(读取类型特征(场景材料->特征节点组, 类型[1])) != 对话框标识) continue;
        if (命中) throw std::runtime_error("peripheral dialogue identity duplicated");
        命中 = 定位;
    }
    return 命中;
}

std::optional<新外设对话框来源> 新_外设世界树类::读取对话框来源(
    稳定编码 窗口节点) const noexcept {
    if (!有效(窗口节点)) return std::nullopt;
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return std::nullopt;
        const auto 根 = 场景_.获取场景(外设根);
        if (!根) throw std::runtime_error("peripheral root unreadable");
        std::optional<新外设对话框来源> 命中;
        for (const auto 场景节点 : 根->直接子场景组) {
            if (读取场景来源身份(场景节点).种类 != 场景来源身份::类别::网页) continue;
            const auto 定位 = 读取窗口定位(场景节点);
            if (定位.窗口节点 != 窗口节点) continue;
            const auto 场景材料 = 场景_.获取场景(场景节点);
            if (!场景材料) throw std::runtime_error("peripheral scene unreadable");
            if (命中) throw std::runtime_error("peripheral window identity duplicated");
            命中 = 新外设对话框来源{定位,
                读取文本特征(读取类型特征(场景材料->特征节点组, 类型[0])),
                读取文本特征(读取类型特征(场景材料->特征节点组, 类型[1]))};
        }
        return 命中;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取外设对话框来源", L"正式窗口定位结构不完整。");
    }
}

std::vector<稳定编码> 新_外设世界树类::列出交互场景() const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return {};
        const auto 根 = 场景_.获取场景(外设根);
        if (!根) throw std::runtime_error("peripheral root unreadable");
        std::vector<稳定编码> 结果;
        for (const auto 场景节点 : 根->直接子场景组) {
            if (读取场景来源身份(场景节点).种类 != 场景来源身份::类别::网页) continue;
            (void)读取窗口定位(场景节点);
            结果.push_back(场景节点);
        }
        return 结果;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"列出外设交互场景", L"正式窗口定位结构不完整。");
    }
}

std::optional<新外设交互场景读取> 新_外设世界树类::按场景读取交互场景(
    稳定编码 场景节点) const noexcept {
    if (!有效(场景节点)) return std::nullopt;
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return std::nullopt;
        const auto 根 = 场景_.获取场景(外设根);
        if (!根) throw std::runtime_error("peripheral root unreadable");
        if (std::find(根->直接子场景组.begin(), 根->直接子场景组.end(), 场景节点) == 根->直接子场景组.end())
            return std::nullopt;
        if (读取场景来源身份(场景节点).种类 != 场景来源身份::类别::网页) return std::nullopt;
        const auto 定位 = 读取窗口定位(场景节点);
        const auto 场景材料 = 场景_.获取场景(场景节点);
        if (!场景材料) throw std::runtime_error("peripheral scene unreadable");
        return 新外设交互场景读取{
            {定位, 读取文本特征(读取类型特征(场景材料->特征节点组, 类型[0])),
                读取文本特征(读取类型特征(场景材料->特征节点组, 类型[1]))},
            区分窗口与交互者(*场景材料).second};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按场景读取外设交互场景", L"正式窗口定位结构不完整。");
    }
}

新外设对话框建立结果 新_外设世界树类::查找对话框场景(
    std::string_view 公开宿主会话, std::string_view 对话框标识) const noexcept {
    if (公开宿主会话.empty() || 对话框标识.empty()) return {};
    try {
        if (!新_语言类::严格UTF8字节串有效(std::string(公开宿主会话))
            || !新_语言类::严格UTF8字节串有效(std::string(对话框标识))) return {};
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return {新外设事实状态::未初始化, {}};
        const auto 命中 = 查找正式窗口(公开宿主会话, 对话框标识);
        return {命中 ? 新外设事实状态::已完成 : 新外设事实状态::未找到, 命中};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询外设对话框", L"正式定位或窗口结构不完整，不伪装未找到。");
    }
}

新外设网页交互确认结果 新_外设世界树类::读取本次网页交互确认(
    std::string_view 会话, std::string_view 对话框) const noexcept {
    using S = 新外设事实状态;
    if (会话.empty() || 对话框.empty()) return {S::入口拒绝};
    try {
        std::lock_guard 锁(外设互斥);
        return 读取本次网页交互确认已加锁(会话, 对话框);
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (...) {
        return {S::结构不一致};
    }
}

新外设网页交互确认结果 新_外设世界树类::读取本次网页交互确认已加锁(
    std::string_view 会话, std::string_view 对话框) const {
    using S = 新外设事实状态;
    if (!有效(外设根)) return {S::未初始化};
    const auto 定位 = 查找正式窗口(会话, 对话框);
    if (!定位 || !本次窗口.contains(定位->窗口节点)) return {S::未找到};
    return 读取窗口确认(*定位, 会话, 对话框, 读取消息快照(定位->窗口节点));
}

新外设网页临时场景来源结果 新_外设世界树类::读取已确认临时场景来源(
    std::string_view 会话, std::string_view 对话框, bool 读取本窗角色就绪) const noexcept {
    using S = 新外设事实状态;
    if (会话.empty() || 对话框.empty()) return {{S::入口拒绝}, {}};
    try {
        std::lock_guard 锁(外设互斥);
        const auto 确认 = 读取本次网页交互确认已加锁(会话, 对话框);
        if (确认.状态 != S::已完成) return {确认, {}};
        if (!确认.确认 || !确认.场景 || !确认.窗口) return {{S::结构不一致}, {}};

        const auto 场景材料 = 场景_.获取场景(*确认.场景);
        if (!场景材料) return {{S::结构不一致}, {}};
        const auto [窗口, 对端] = 区分窗口与交互者(*场景材料);
        if (窗口 != *确认.窗口) return {{S::结构不一致}, {}};
        if (!对端) return {{S::未就绪}, {}};
        if (场景_.查询所属场景(*对端) != 确认.场景) return {{S::结构不一致}, {}};
        if (!读取本窗角色就绪) return {确认, 对端};

        const 新临时交互场景来源 原窗{*确认.场景, *确认.窗口, *确认.确认, *对端};
        bool 就绪 = false;
        for (const auto& 场景 : 世界_.读取正式临时交互场景()) {
            if (场景.来源.外设场景 != 原窗.外设场景 && 场景.来源.外设窗口 != 原窗.外设窗口)
                continue;
            if (就绪 || 场景.来源 != 原窗 || !有效(场景.自我) || !有效(场景.本窗对端)
                || 场景.自我 == 场景.本窗对端)
                return {{S::结构不一致}, {}};
            就绪 = true;
        }
        return {确认, 对端, 就绪};
    } catch (const std::bad_alloc&) {
        return {{S::资源失败}, {}};
    } catch (...) {
        return {{S::结构不一致}, {}};
    }
}

void 新_外设世界树类::绑定交互变化通知(
    std::function<void(const 新外设变化通知&)> 端口) noexcept {
    std::lock_guard 锁(交互通知互斥);
    交互通知端口 = std::move(端口);
}

void 新_外设世界树类::投递交互变化(新外设通知类型 类型值, const 新外设对话框定位& 定位) noexcept {
    // 外设事实锁已释放。端口仅转交给管理邮箱，解绑与在途投递互斥。
    std::lock_guard 锁(交互通知互斥);
    if (交互通知端口) 交互通知端口({类型值, 定位.场景节点, 定位.窗口节点});
}

新外设网页交互确认结果 新_外设世界树类::明确确认本次网页交互(
    std::string_view 会话, std::string_view 对话框) noexcept {
    using S = 新外设事实状态;
    using B = 基础节点组追加状态;
    using K = 交互确认键;
    if (会话.empty() || 对话框.empty()) return {S::入口拒绝};
    try {
        std::unique_lock 锁(外设互斥);
        if (!有效(外设根)) return {S::未初始化};
        const auto 定位 = 查找正式窗口(会话,对话框);
        if (!定位 || !本次窗口.contains(定位->窗口节点)) return {S::未找到};
        const auto 窗口 = 读取消息快照(定位->窗口节点);
        auto 已有 = 读取窗口确认(*定位,会话,对话框,窗口);
        if (已有.状态 == S::已完成) {
            已有.状态 = S::无变化;
            return 已有;
        }
        const auto 时间 = 当前强时间();
        基础节点组追加请求 请求;
        请求.预期联合节点组 = {窗口,读取消息快照(定位->场景节点)};
        for (const auto 字段 : 交互确认字段) 请求.只读预期.节点组.push_back({字段});
        请求.新节点组.push_back({{
            {确认字段(K::场景),定位->场景节点},
            {确认字段(K::窗口),定位->窗口节点},
            {确认字段(K::会话),基础值{std::string(会话)}},
            {确认字段(K::对话框),基础值{std::string(对话框)}},
            {确认字段(K::时间),基础值{时间.纳秒}}
        }});
        请求.追加字段组.push_back({定位->窗口节点,确认字段(K::窗口确认),基础组内节点引用{0}});
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        if (发布.状态 == B::资源失败) return {S::资源失败};
        if (发布.状态 == B::预期不符 || 发布.状态 == B::节点不存在 || 发布.状态 == B::引用不存在)
            return {S::未就绪};
        if (发布.状态 != B::已完成 || 发布.新节点组.size()!=1) return {S::结构不一致};
        const auto 回读 = 读取窗口确认(*定位,会话,对话框,读取消息快照(定位->窗口节点));
        if (回读.状态!=S::已完成 || 回读.确认!=发布.新节点组.front() || 回读.确认UTC纳秒!=时间.纳秒)
            return {S::结构不一致};
        锁.unlock();
        投递交互变化(新外设通知类型::交互确认, *定位);
        return 回读;
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (...) {
        return {S::结构不一致};
    }
}

新外设对话框建立结果 新_外设世界树类::建立或取得对话框场景(
    std::string_view 公开宿主会话, std::string_view 对话框标识) noexcept {
    if (公开宿主会话.empty() || 对话框标识.empty()) return {};
    try {
        std::unique_lock 锁(外设互斥);
        if (!有效(外设根)) return {新外设事实状态::未初始化, {}};
        const auto 命中 = 查找正式窗口(公开宿主会话, 对话框标识);
        if (命中 && !本次窗口.contains(命中->窗口节点)) return {新外设事实状态::入口拒绝, {}};
        if (命中) return {新外设事实状态::无变化, 补齐消息集合(*命中)};
        const auto 场景材料 = 场景_.建立场景(外设根);
        if (场景材料.状态 != 新场景操作状态::已完成 || !场景材料.场景节点)
            throw std::runtime_error("peripheral dialogue creation failed");
        const auto 时间 = 当前强时间();
        const std::array<std::string_view, 2> 值{公开宿主会话, 对话框标识};
        for (std::size_t 序号 = 0; 序号 < 值.size(); ++序号) {
            const auto 值材料 = 服务_.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串, std::string(值[序号]));
            if (!有效(值材料) || 场景_.添加场景特征(*场景材料.场景节点, 类型[序号], 值材料, 时间).状态 != 新场景操作状态::已完成)
                throw std::runtime_error("peripheral scene identity publication failed");
        }
        新存在建立请求 请求;
        请求.初始特征组.push_back({类型[2], std::int64_t{0}});
        请求.初始特征组.push_back({类型[4], std::int64_t{0}});
        const auto 存在材料 = 场景_.建立成员存在(*场景材料.场景节点, 请求, 时间);
        if (存在材料.状态 != 新场景操作状态::已完成 || !存在材料.存在节点)
            throw std::runtime_error("peripheral window creation failed");
        const auto 特征材料 = 场景_.添加场景内存在特征区间值(*场景材料.场景节点, *存在材料.存在节点, 类型[3], 特征概念全材料值域{});
        if (特征材料.状态 != 新场景操作状态::已完成)
            throw std::runtime_error("peripheral unknown text feature creation failed");
        const auto 发送内容 = 场景_.添加场景内存在特征区间值(*场景材料.场景节点,
            *存在材料.存在节点, 类型[5], 特征概念全材料值域{});
        if (发送内容.状态 != 新场景操作状态::已完成)
            throw std::runtime_error("peripheral unknown outbound text feature creation failed");
        // INTERACT-SCENE-INSTINCT（2026-11-09用户裁决）：对方打开窗口即进入交互状态——窗口建立时同时派生
        // 交互者（存在根零特征，与窗口并列），不再等首条消息。接收路径的派生保留为补齐旧场景。
        const auto 交互者 = 场景_.建立区间成员存在(*场景材料.场景节点, {std::nullopt, {}});
        if (交互者.状态 != 新场景操作状态::已完成 || !交互者.存在节点)
            throw std::runtime_error("peripheral interactor derivation at window open failed");
        const auto 新窗 = 补齐消息集合(读取窗口定位(*场景材料.场景节点));
        本次窗口.insert(新窗.窗口节点);
        锁.unlock();
        投递交互变化(新外设通知类型::窗口建立, 新窗);
        return {新外设事实状态::已完成, 新窗};
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"取得外设对话框", L"定位或场景成员不完整，保留现场。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"取得外设对话框", L"定位或场景成员不完整，保留现场。");
    }
}

std::optional<新状态信息> 新_外设世界树类::读取最近特征状态(
    稳定编码 场景节点, 稳定编码 存在节点, 稳定编码 特征节点) const {
    const auto 特征 = 服务_.特征服务.获取特征(特征节点);
    if (!特征) throw std::runtime_error("peripheral previous feature missing");
    const auto 类型定位 = 服务_.特征概念服务.比较单特征概念(特征->特征概念节点, 特征->特征概念节点);
    if (类型定位.状态 != 特征概念规则状态::已完成 || !类型定位.特征类型根)
        throw std::runtime_error("peripheral previous feature root invalid");
    std::optional<新状态信息> 最近;
    for (const auto 节点 : 场景_.查询状态列表(场景节点)) {
        const auto 状态 = 服务_.状态服务.获取状态(节点);
        if (!状态) throw std::runtime_error("peripheral scene state unreadable");
        if (状态->被描述存在节点 != 存在节点 || 状态->来源实例特征节点 != 特征节点) continue;
        const auto 状态类型 = 服务_.特征概念服务.比较单特征概念(状态->特征类型概念节点, 状态->特征类型概念节点);
        if (状态类型.状态 != 特征概念规则状态::已完成 || 状态类型.特征类型根 != 类型定位.特征类型根
            || 状态->强时间.语义 != 新状态时间语义::实例绝对UTC || 状态->强时间.纳秒 < 0)
            throw std::runtime_error("peripheral previous state invalid");
        if (最近 && 最近->强时间.纳秒 == 状态->强时间.纳秒 && 最近->节点 != 状态->节点)
            throw std::runtime_error("peripheral previous state ambiguous");
        if (!最近 || 最近->强时间.纳秒 < 状态->强时间.纳秒) 最近 = 状态;
    }
    return 最近;
}

void 新_外设世界树类::核验并处理已发布动态(稳定编码 场景节点, 稳定编码 动态节点) {
    const auto 前 = 服务_.动态服务.获取动态(动态节点);
    const auto 列表 = 场景_.查询动态列表(场景节点);
    if (!前 || 前->种类 != 新动态种类::原子 || !前->动态概念节点
        || !服务_.动态概念服务.获取动态概念(*前->动态概念节点)
        || std::count(列表.begin(), 列表.end(), 动态节点) != 1)
        throw std::runtime_error("peripheral published dynamic invalid");
    const auto 处理 = 世界_.处理已登记动态概念(场景_, 场景节点, 动态节点);
    if (处理.状态 != 新动态概念自动抽象状态::已采用已有概念
        && 处理.状态 != 新动态概念自动抽象状态::已形成并采用上位概念
        && 处理.状态 != 新动态概念自动抽象状态::已是聚合概念
        && 处理.状态 != 新动态概念自动抽象状态::无同结构候选)
        throw std::runtime_error("peripheral dynamic abstraction incomplete; status="
            + std::to_string(static_cast<unsigned>(处理.状态)));
    const auto 后 = 服务_.动态服务.获取动态(动态节点);
    const auto 后列表 = 场景_.查询动态列表(场景节点);
    if (!后 || 后->种类 != 前->种类 || 后->主题存在节点 != 前->主题存在节点
        || 后->状态节点组 != 前->状态节点组 || !后->动态概念节点
        || !服务_.动态概念服务.获取动态概念(*后->动态概念节点)
        || std::count(后列表.begin(), 后列表.end(), 动态节点) != 1)
        throw std::runtime_error("peripheral dynamic abstraction readback invalid");
}

新_外设世界树类::特征变化读回 新_外设世界树类::更新窗口特征并形成动态(
    const 新外设对话框定位& 定位, 稳定编码 特征节点,
    const 新特征准确值& 新值, const 新状态强时间& 时间, std::optional<稳定编码> 来源动作) {
    if (!场景_.是场景节点(定位.场景节点) || 读取窗口定位(定位.场景节点) != 定位
        || (特征节点 != 定位.接收内容特征 && 特征节点 != 定位.接收数量特征
            && 定位.发送数量特征 != 特征节点 && 定位.发送内容特征 != 特征节点
            && 定位.输出队列特征 != 特征节点)
        || 时间.语义 != 新状态时间语义::实例绝对UTC || 时间.纳秒 < 0)
        throw std::runtime_error("peripheral feature publication input invalid");
    const auto 特征 = 服务_.特征服务.获取特征(特征节点);
    if (!特征) throw std::runtime_error("peripheral feature publication missing feature");
    const bool 同值 = 特征->当前值 && *特征->当前值 == 新值;
    const auto 前 = 读取最近特征状态(定位.场景节点, 定位.窗口节点, 特征节点);
    if ((前 && (!特征->当前值 || 前->固定准确值 != 特征->当前值))
        || (!前 && 特征->当前值) || (!同值 && 前 && 时间.纳秒 <= 前->强时间.纳秒))
        throw std::runtime_error("peripheral state/current value or time mismatch");
    const auto 更新 = 场景_.更新场景内存在特征值(定位.场景节点, 定位.窗口节点, 特征节点, 新值, 时间);
    if (同值) {
        if (更新.状态 != 新场景操作状态::无变化 || 更新.状态节点)
            throw std::runtime_error("peripheral unchanged value unexpectedly published state");
        return {新外设事实状态::无变化,{},{}};
    }
    if (更新.状态 != 新场景操作状态::已完成 || !更新.状态节点) {
        std::string 原因 = "peripheral feature update incomplete; scene="
            + std::to_string(static_cast<unsigned>(更新.状态));
        if (更新.存在结果) {
            原因 += "; existence=" + std::to_string(static_cast<unsigned>(更新.存在结果->状态));
            if (更新.存在结果->特征结果)
                原因 += "; feature=" + std::to_string(static_cast<unsigned>(更新.存在结果->特征结果->状态));
            if (更新.存在结果->状态结果)
                原因 += "; state=" + std::to_string(static_cast<unsigned>(更新.存在结果->状态结果->状态));
            if (更新.存在结果->专属概念结果)
                原因 += "; concept=" + std::to_string(static_cast<unsigned>(*更新.存在结果->专属概念结果));
        }
        throw std::runtime_error(原因);
    }
    const auto 后 = 服务_.状态服务.获取状态(*更新.状态节点);
    const auto 列表 = 场景_.查询状态列表(定位.场景节点);
    const auto 类型定位 = 服务_.特征概念服务.比较单特征概念(特征->特征概念节点, 特征->特征概念节点);
    const auto 后类型 = 后 ? 服务_.特征概念服务.比较单特征概念(后->特征类型概念节点, 后->特征类型概念节点)
        : 单特征概念关系结果{};
    if (!后 || 后->被描述存在节点 != 定位.窗口节点 || 后->来源实例特征节点 != 特征节点
        || 后->固定准确值 != 新值 || 后->强时间.语义 != 时间.语义 || 后->强时间.纳秒 != 时间.纳秒
        || 后类型.状态 != 特征概念规则状态::已完成 || 后类型.特征类型根 != 类型定位.特征类型根
        || std::count(列表.begin(), 列表.end(), 后->节点) != 1)
        throw std::runtime_error("peripheral new state readback invalid");
    if (!前) return {新外设事实状态::已完成,后->节点,{}};
    const auto 动态 = 服务_.动态服务.建立原子动态(定位.窗口节点, 前->节点, 后->节点);
    if (动态.状态 != 新动态操作状态::已完成 || !动态.动态节点
        || 场景_.添加动态(定位.场景节点, *动态.动态节点) != 新场景操作状态::已完成)
        throw std::runtime_error("peripheral dynamic publication incomplete");
    // 三场景分工（7240 §1）：来源动作作用于内部的交互窗口副本时，外设只记录执行事实（消息本体已保留来源动作），
    // 不跨场景建立“导致变化”关联；输出队列新增问话属顺带、不入结果组（5380 §3.6）。只有动作直接作用于外设窗口时关联。
    const auto 来源动作本体 = 来源动作 ? 服务_.动态服务.获取动态(*来源动作) : std::nullopt;
    if (来源动作 && 来源动作本体 && 来源动作本体->动作目标存在节点 == 定位.窗口节点) {
        if (服务_.动态服务.关联动作结果(*来源动作,*动态.动态节点,新动作结果关系类型::导致变化)!=新动态操作状态::已完成)
            throw std::runtime_error("peripheral explicit output action association failed");
        const auto a=服务_.动态服务.获取动态(*来源动作);
        if (!a || std::count(a->动作结果组.begin(),a->动作结果组.end(),
            新动作结果关联{新动作结果关系类型::导致变化,*动态.动态节点})!=1)
            throw std::runtime_error("peripheral explicit output action association readback failed");
    }
    核验并处理已发布动态(定位.场景节点, *动态.动态节点);
    return {新外设事实状态::已完成,后->节点,*动态.动态节点};
}

std::vector<稳定编码> 新_外设世界树类::读取消息成员(稳定编码 特征节点) const {
    const auto 特征 = 服务_.特征服务.获取特征(特征节点);
    if (!特征 || !特征->当前值) throw std::runtime_error("peripheral message feature lacks current value");
    std::vector<稳定编码> 成员;
    if (服务_.特征概念服务.读取消息集合成员(*特征->当前值, 服务_.特征值服务, 成员)
        != 特征概念规则状态::已完成)
        throw std::runtime_error("peripheral message collection invalid");
    return 成员;
}

void 新_外设世界树类::完成消息集合变化(const 新外设对话框定位& 定位,
    稳定编码 特征节点, 稳定编码 新材料, const 新特征值添加结果& 特征结果,
    const std::optional<新状态信息>& 前, const 新状态强时间& 时间) {
    const auto 特征 = 服务_.特征服务.获取特征(特征节点);
    const auto 根 = 特征 ? 服务_.特征概念服务.比较单特征概念(
        特征->特征概念节点, 特征->特征概念节点).特征类型根 : std::nullopt;
    if (!根 || !前 || 时间.语义 != 新状态时间语义::实例绝对UTC
        || 时间.纳秒 <= 前->强时间.纳秒)
        throw std::runtime_error("peripheral message state predecessor/time invalid");
    const auto 更新 = 服务_.存在服务.完成已提交引用集合特征变化(
        定位.窗口节点, 特征节点, 特征结果, *根, 新材料, 时间);
    if (更新.状态 != 新存在操作状态::已完成 || !更新.状态结果 || !更新.状态结果->状态节点)
        throw std::runtime_error("peripheral message existence/state completion failed");
    const auto 后节点 = *更新.状态结果->状态节点;
    if (场景_.添加状态(定位.场景节点, 后节点) != 新场景操作状态::已完成)
        throw std::runtime_error("peripheral message state attachment failed");
    const auto 后 = 服务_.状态服务.获取状态(后节点);
    if (!后 || 后->被描述存在节点 != 定位.窗口节点 || 后->来源实例特征节点 != 特征节点
        || 后->固定准确值 != 新特征准确值{新材料} || 后->强时间 != 时间)
        throw std::runtime_error("peripheral message state readback failed");
    const auto 动态 = 服务_.动态服务.建立原子动态(定位.窗口节点, 前->节点, 后节点);
    if (动态.状态 != 新动态操作状态::已完成 || !动态.动态节点
        || 场景_.添加动态(定位.场景节点, *动态.动态节点) != 新场景操作状态::已完成)
        throw std::runtime_error("peripheral message dynamic completion failed");
    核验并处理已发布动态(定位.场景节点, *动态.动态节点);
}

新外设事实状态 新_外设世界树类::记录消息(const 新外设对话框定位& 定位,
    新外设消息方向 方向, std::uint64_t 来源序号, std::string_view 正文, const 新状态强时间& 时间,
    std::optional<稳定编码> 关联输出, std::optional<稳定编码> 接纳会话绑定人) {
    if (!来源序号 || 时间.语义 != 新状态时间语义::实例绝对UTC || 时间.纳秒 < 0
        || (方向 != 新外设消息方向::接收 && 方向 != 新外设消息方向::发送)
        || (接纳会话绑定人 && (方向 != 新外设消息方向::接收 || !有效(*接纳会话绑定人)))
        || !新_语言类::严格UTF8字节串有效(std::string(正文)))
        throw std::runtime_error("peripheral message source/time invalid");
    if (读取窗口定位(定位.场景节点) != 定位 || !定位.接收消息特征 || !定位.发送消息特征)
        throw std::runtime_error("peripheral message location changed/incomplete");
    const auto 场景 = 场景_.获取场景(定位.场景节点);
    if (!场景) throw std::runtime_error("peripheral message scene disappeared");
    新外设消息来源键 来源{读取文本特征(读取类型特征(场景->特征节点组, 类型[0])),
        读取文本特征(读取类型特征(场景->特征节点组, 类型[1])), 方向, 来源序号};
    const auto 同关联 = [&](const 新外设消息信息& 信息) {
        return (方向 == 新外设消息方向::接收 ? 信息.回应消息节点 : 信息.对应输出消息节点) == 关联输出
            && 信息.接纳会话绑定人 == 接纳会话绑定人;
    };
    if (const auto 旧 = 按来源查找消息(来源)) {
        if (旧->场景节点 != 定位.场景节点 || 旧->窗口节点 != 定位.窗口节点
            || 旧->UTF8正文 != 正文 || !同关联(*旧))
            throw std::runtime_error("peripheral repeated message source has conflicting material");
        return 新外设事实状态::无变化;
    }
    if (关联输出 && 方向 == 新外设消息方向::发送) {
        const auto 输出 = 读取正式消息(*关联输出);
        auto 输出来源 = 来源;
        输出来源.方向 = 新外设消息方向::输出;
        if (!输出 || 输出->来源 != 输出来源 || 输出->场景节点 != 定位.场景节点
            || 输出->窗口节点 != 定位.窗口节点 || 输出->UTF8正文 != 正文)
            throw std::runtime_error("complete send does not match its formal output");
    }
    const auto 特征节点 = 方向 == 新外设消息方向::接收 ? *定位.接收消息特征 : *定位.发送消息特征;
    const auto 前 = 读取最近特征状态(定位.场景节点, 定位.窗口节点, 特征节点);
    const auto 原特征 = 服务_.特征服务.获取特征(特征节点);
    if (!前 || !前->固定准确值 || !原特征 || 原特征->当前值 != 前->固定准确值
        || 时间.纳秒 <= 前->强时间.纳秒)
        throw std::runtime_error("peripheral message predecessor invalid");
    auto 成员 = 读取消息成员(特征节点);
    const auto 正文材料 = 服务_.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串, std::string(正文));
    const auto 裸节点 = 全局基础数据集.新建节点();
    if (!有效(正文材料) || !有效(裸节点)) throw std::runtime_error("peripheral message allocation failed");
    const 新原消息角色来源 角色来源{裸节点, 定位.场景节点, 定位.窗口节点, 正文材料, 方向};
    const auto 角色 = 世界_.准备原消息场景角色事实(角色来源);
    using 角色状态 = 新原消息角色状态;
    if (角色.状态 != 角色状态::已完成 && 角色.状态 != 角色状态::未找到 && 角色.状态 != 角色状态::未配置)
        throw std::runtime_error("peripheral original message role preparation failed");
    if ((角色.状态 == 角色状态::已完成) != (角色.事实.has_value() && 角色.片段.has_value()))
        throw std::runtime_error("peripheral original message role preparation inconsistent");
    std::vector<基础封存追加片段> 角色片段;
    if (角色.片段) 角色片段.push_back(*角色.片段);
    成员.push_back(裸节点);
    std::sort(成员.begin(), 成员.end());
    std::vector<std::uint64_t> 编码组;
    for (const auto 编码 : 成员) 编码组.push_back(编码.值);
    const auto 集合材料 = 服务_.特征值服务.保存或取得特征值(材料物理类型::U64数组, 编码组);
    if (!有效(集合材料)) throw std::runtime_error("peripheral message collection allocation failed");
    基础节点组追加请求 请求;
    for (const auto 节点 : {消息根, 裸节点, 定位.场景节点, 定位.窗口节点, 正文材料, 集合材料})
        请求.预期联合节点组.push_back(读取消息快照(节点));
    for (const auto 身份特征 : 场景->特征节点组) {
        请求.预期联合节点组.push_back(读取消息快照(身份特征));
        const auto 信息 = 服务_.特征服务.获取特征(身份特征);
        const auto* 当前材料 = 信息 && 信息->当前值 ? std::get_if<稳定编码>(&*信息->当前值) : nullptr;
        if (!当前材料) throw std::runtime_error("peripheral source identity feature changed");
        请求.预期联合节点组.push_back(读取消息快照(*当前材料));
    }
    if (读取文本特征(读取类型特征(场景->特征节点组, 类型[0])) != 来源.公开宿主会话
        || 读取文本特征(读取类型特征(场景->特征节点组, 类型[1])) != 来源.对话框标识)
        throw std::runtime_error("peripheral source identity changed before sealing");
    const auto& 裸 = 请求.预期联合节点组[1];
    if (!裸.结构.字段组.empty() || !裸.入向字段组.empty()
        || !裸.入向外部关系组.empty() || !裸.出向外部关系组.empty())
        throw std::runtime_error("peripheral private message node unexpectedly visible");
    const std::array<基础组内字段内容, 10> 值{消息字段[11], 消息根, 定位.场景节点, 定位.窗口节点,
        基础值{基础原始值{来源.公开宿主会话}}, 基础值{基础原始值{来源.对话框标识}},
        基础值{基础原始值{static_cast<std::int64_t>(方向)}},
        基础值{基础原始值{std::vector<std::uint64_t>{来源序号}}}, 正文材料,
        基础值{基础原始值{时间.纳秒}}};
    for (std::size_t 序号 = 0; 序号 < 值.size(); ++序号)
        请求.追加字段组.push_back({裸节点, 消息字段[序号], 值[序号]});
    请求.追加字段组.push_back({消息根, 消息字段[10], 裸节点});
    if (关联输出) {
        const auto 字段 = 方向 == 新外设消息方向::接收 ? 接收回应字段 : 发送对应输出字段;
        请求.追加字段组.push_back({裸节点, 消息字段[字段], *关联输出});
    }
    if (接纳会话绑定人)
        请求.追加字段组.push_back({裸节点, 消息字段[接纳会话绑定人字段], *接纳会话绑定人});
    const auto 保护字段 = 服务_.特征概念服务.消息集合成员保护字段();
    if (!有效(保护字段)) throw std::runtime_error("peripheral message protection key unavailable");
    for (const auto 编码 : 成员) 请求.追加字段组.push_back({集合材料, 保护字段, 编码});
    // 封存要求每个既有引用目标都有完整预期或只读身份保护。
    // 消息类型和旧消息成员只被引用，不应为补保护而取得它们的写资格。
    std::set<稳定编码> 只读目标(成员.begin(), 成员.end());
    只读目标.insert(消息字段[11]);
    if (关联输出) 只读目标.insert(*关联输出);
    if (接纳会话绑定人) 只读目标.insert(*接纳会话绑定人);
    for (const auto 编码 : 只读目标) {
        const auto 节点 = 全局基础数据集.查询节点(编码);
        if (!节点) throw std::runtime_error("peripheral message referenced identity unavailable");
        请求.只读预期.节点组.push_back(*节点);
    }
    const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
    if (封存.状态 != 基础节点组追加状态::已完成 || !封存.片段)
        throw std::runtime_error("peripheral message identity seal failed; status="
            + std::to_string(static_cast<unsigned>(封存.状态)));
    新消息待发表凭据 凭据{{裸节点}, 请求.预期联合节点组, *封存.片段};
    auto 准备 = 服务_.特征服务.准备顶层消息集合更新(特征节点, 集合材料, std::move(凭据));
    if (准备.状态 != 新特征I64准备状态::已准备 || !准备.准备)
        throw std::runtime_error("peripheral message feature preparation failed");
    // 从取得F占用到完成S/D不重新读取/调用宿主；定位及来源快照也参与唯一CAS。
    const auto 提交 = 服务_.特征服务.提交顶层引用集合更新(*准备.准备, 角色片段);
    if (提交.状态 != 基础节点组追加状态::已完成) {
        服务_.特征服务.取消顶层引用集合更新(*准备.准备);
        // 零发布已证明，仍只按原来源读回；不重新发送或分配第二业务事件。
        if (const auto 已有 = 按来源查找消息(来源);
            已有 && 已有->消息节点 == 裸节点 && 已有->UTF8正文 == 正文)
            throw std::runtime_error("peripheral message receipt contradicts formal publication");
        if (!全局基础数据集.删除节点(裸节点))
            throw std::runtime_error("peripheral unpublished message cleanup failed");
        throw std::runtime_error("peripheral message atomic publication rejected");
    }
    const auto 特征结果 = 服务_.特征服务.完成顶层引用集合更新(*准备.准备);
    if (特征结果.状态 != 新特征写入状态::已完成 || !特征结果.当前值已改变)
        throw std::runtime_error("peripheral message feature completion failed");
    完成消息集合变化(定位, 特征节点, 集合材料, 特征结果, 前, 时间);
    const auto 正式 = 读取正式消息(裸节点);
    if (!正式 || 正式->来源 != 来源 || 正式->UTF8正文 != 正文 || 正式->正式记录时间 != 时间
        || 正式->场景节点 != 定位.场景节点 || 正式->窗口节点 != 定位.窗口节点
        || !同关联(*正式) || 读取消息成员(特征节点) != 成员)
        throw std::runtime_error("peripheral message publication readback failed");
    服务_.特征服务.结束顶层引用集合更新(*准备.准备);
    if (角色.片段) {
        const auto 回执 = std::ranges::find_if(提交.附加片段回执组, [&](const auto& item) {
            return item.对应片段(*角色.片段);
        });
        if (回执 == 提交.附加片段回执组.end() || 回执->新节点组().size() != 1)
            throw std::runtime_error("peripheral original message role receipt missing");
        const auto 回读 = 世界_.读取原消息场景角色事实(角色来源);
        if (回读.状态 != 角色状态::已完成 || !回读.事实 || 回读.事实->事实节点 != 回执->新节点组().front()
            || 回读.事实->场景 != 角色.事实->场景 || 回读.事实->窗口副本 != 角色.事实->窗口副本
            || 回读.事实->说话者 != 角色.事实->说话者 || 回读.事实->受话者 != 角色.事实->受话者)
            throw std::runtime_error("peripheral original message role readback inconsistent");
    }
    return 新外设事实状态::已完成;
}

namespace {
std::mutex 外设事实变化端口互斥;
std::function<void(稳定编码, bool)> 外设事实变化端口;
// 调用者已释放外设互斥；端口调用期间持端口互斥，解除绑定等待在途投递结束。
void 投递外设事实变化(const std::vector<稳定编码>& 状态组, bool 外设接收 = false) {
    std::lock_guard 锁(外设事实变化端口互斥);
    if (!外设事实变化端口) return;
    for (const auto 节点 : 状态组) 外设事实变化端口(节点, 外设接收);
}
}

// DEP-READY-WAKE B（设计4.3②）：外设接收形成状态后投递“事实变化”的端口。装配阶段在治理线程
// 启动前绑定，上下文回收前以空函数解除；端口只转交状态身份，不携带结论。
void 绑定外设世界树事实变化端口(std::function<void(稳定编码, bool)> 端口) noexcept {
    try {
        std::lock_guard 锁(外设事实变化端口互斥);
        外设事实变化端口 = std::move(端口);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"绑定外设事实变化端口", L"端口互斥或函数交换失败。");
    }
}

新外设事实状态 新_外设世界树类::更新接收(const 新外设对话框定位& 定位,
    std::uint64_t 来源序号, std::string_view 实际UTF8正文, const 新状态强时间& 接收时间,
    std::optional<稳定编码> 回应输出, std::optional<稳定编码> 接纳会话绑定人) noexcept {
    if (实际UTF8正文.empty() || (回应输出 && !有效(*回应输出))
        || (接纳会话绑定人 && !有效(*接纳会话绑定人))) return 新外设事实状态::入口拒绝;
    try {
        std::vector<稳定编码> 新状态组;
        {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return 新外设事实状态::未初始化;
        if (!本次窗口.contains(定位.窗口节点)) return 新外设事实状态::入口拒绝;
        if (读取窗口定位(定位.场景节点) != 定位)
            throw std::runtime_error("peripheral receive location changed");
        if (回应输出) {
            const auto 输出 = 读取正式消息(*回应输出);
            if (!输出 || 输出->来源.方向 != 新外设消息方向::输出
                || 输出->场景节点 != 定位.场景节点 || 输出->窗口节点 != 定位.窗口节点)
                return 新外设事实状态::入口拒绝;
            auto 发送来源 = 输出->来源;
            发送来源.方向 = 新外设消息方向::发送;
            const auto 发送 = 按来源查找消息(发送来源);
            if (!发送 || 发送->对应输出消息节点 != 回应输出 || 发送->场景节点 != 定位.场景节点
                || 发送->窗口节点 != 定位.窗口节点)
                return 新外设事实状态::入口拒绝;
        }
        // 首次收到消息时派生交互者：以存在根零特征建立，与窗口并列（6120 §11.1，Q2=A）。
        if (const auto 场景材料 = 场景_.获取场景(定位.场景节点);
            !场景材料 || !区分窗口与交互者(*场景材料).second) {
            if (!场景材料) throw std::runtime_error("peripheral receive scene unreadable");
            const auto 交互者 = 场景_.建立区间成员存在(定位.场景节点, {std::nullopt, {}});
            if (交互者.状态 != 新场景操作状态::已完成 || !交互者.存在节点)
                throw std::runtime_error("peripheral interactor derivation failed");
        }
        const auto 消息结果 = 记录消息(定位, 新外设消息方向::接收, 来源序号,
            实际UTF8正文, 接收时间, 回应输出, 接纳会话绑定人);
        if (消息结果 == 新外设事实状态::无变化) return 消息结果;
        const auto 特征材料 = 服务_.特征服务.获取特征(定位.接收数量特征);
        const auto* 数量 = 特征材料 && 特征材料->当前值 ? std::get_if<std::int64_t>(&*特征材料->当前值) : nullptr;
        if (!数量 || *数量 < 0 || *数量 == (std::numeric_limits<std::int64_t>::max)())
            throw std::runtime_error("peripheral receive count invalid");
        const auto 值材料 = 服务_.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串, std::string(实际UTF8正文));
        if (!有效(值材料)) throw std::runtime_error("peripheral receive publication incomplete");
        const auto 内容变化 = 更新窗口特征并形成动态(定位, 定位.接收内容特征, 值材料, 接收时间);
        if (!更新完成(内容变化)) throw std::runtime_error("peripheral receive publication incomplete");
        const auto 数量变化 = 更新窗口特征并形成动态(定位, 定位.接收数量特征, *数量 + 1, 接收时间);
        if (!更新完成(数量变化)) throw std::runtime_error("peripheral receive publication incomplete");
        if (内容变化.状态节点) 新状态组.push_back(*内容变化.状态节点);
        if (数量变化.状态节点) 新状态组.push_back(*数量变化.状态节点);
        const auto 后 = 服务_.特征服务.获取特征(定位.接收数量特征);
        const auto 当前内容 = 读取文本特征(定位.接收内容特征);
        if (!后 || !后->当前值 || *后->当前值 != 新特征准确值{*数量 + 1}
            || 当前内容 != 实际UTF8正文)
            throw std::runtime_error("peripheral receive readback failed");
        }
        投递交互变化(新外设通知类型::接收信息, 定位);
        投递外设事实变化(新状态组, true);
        return 新外设事实状态::已完成;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录外设接收",
            L"实际接收后特征发布或读回失败，保留已发生事实，不作为可重发否定。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录外设接收",
            L"实际接收后特征发布或读回失败，保留已发生事实，不作为可重发否定。");
    }
}
新外设事实状态 新_外设世界树类::更新发送(const 新外设对话框定位& 定位,
    std::uint64_t 来源序号, std::string_view 实际UTF8正文, const 新状态强时间& 发布时间,
    std::optional<稳定编码> 对应输出) noexcept {
    if (实际UTF8正文.empty() || (对应输出 && !有效(*对应输出))) return 新外设事实状态::入口拒绝;
    try {
        if (!新_语言类::严格UTF8字节串有效(std::string(实际UTF8正文)))
            return 新外设事实状态::入口拒绝;
        std::unique_lock 锁(外设互斥);
        if (!有效(外设根)) return 新外设事实状态::未初始化;
        if (!本次窗口.contains(定位.窗口节点)) return 新外设事实状态::入口拒绝;
        if (读取窗口定位(定位.场景节点) != 定位 || !定位.发送数量特征 || !定位.发送内容特征)
            throw std::runtime_error("outbound current page missing formal send features");
        const auto 消息结果 = 记录消息(定位, 新外设消息方向::发送, 来源序号, 实际UTF8正文, 发布时间, 对应输出);
        if (消息结果 == 新外设事实状态::无变化) return 消息结果;
        const auto 特征 = 服务_.特征服务.获取特征(*定位.发送数量特征);
        const auto* 数量 = 特征 && 特征->当前值 ? std::get_if<std::int64_t>(&*特征->当前值) : nullptr;
        if (!数量 || *数量 < 0 || *数量 == (std::numeric_limits<std::int64_t>::max)())
            throw std::runtime_error("outbound send count invalid");
        const auto 值 = 服务_.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串, std::string(实际UTF8正文));
        if (!有效(值) || !更新完成(更新窗口特征并形成动态(定位, *定位.发送内容特征, 值, 发布时间))
            || !更新完成(更新窗口特征并形成动态(定位, *定位.发送数量特征, *数量 + 1, 发布时间)))
            throw std::runtime_error("outbound formal publication incomplete");
        const auto 后 = 服务_.特征服务.获取特征(*定位.发送数量特征);
        if (!后 || !后->当前值 || *后->当前值 != 新特征准确值{*数量 + 1}
            || 读取文本特征(*定位.发送内容特征) != 实际UTF8正文)
            throw std::runtime_error("outbound formal publication readback failed");
        锁.unlock();
        投递交互变化(新外设通知类型::发送信息, 定位);
        return 新外设事实状态::已完成;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录外设发送",
            L"完整写出已发生，正式发送事实发布失败，保留现场，不重发补记录。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录外设发送",
            L"完整写出已发生，正式发送事实发布失败，保留现场，不重发补记录。");
    }
}

std::optional<新外设消息信息> 新_外设世界树类::读取表达输出(稳定编码 表达需求) const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根) || !有效(表达需求)) return {};
        std::optional<新外设消息信息> 输出;
        for (const auto& 项 : 全局基础数据集.查询目标字段(表达需求,消息字段[输出表达需求字段])) {
            auto 候选=读取正式消息(项.所属节点);
            if (输出 || !候选 || 候选->来源.方向!=新外设消息方向::输出 || 候选->表达需求!=表达需求)
                throw std::logic_error("expression output relation invalid");
            输出=std::move(候选);
        }
        return 输出;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取表达输出",L"正式表达需求与外设输出对应关系不完整。");
    }
}

新外设消息保护结果 新_外设世界树类::读取关联问题输出保护(稳定编码 Q) const noexcept {
    using S = 新外设事实状态;
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return {S::未初始化};
        if (!有效(Q)) return {S::入口拒绝};
        const auto 匹配 = 全局基础数据集.查询目标字段(Q,消息字段[输出关联问题字段]);
        if (匹配.empty()) return {S::未找到};
        if (匹配.size() != 1 || 匹配.front().字段节点 != 消息字段[输出关联问题字段]
            || 匹配.front().内容 != 基础字段内容{Q})
            throw std::logic_error("scene question output relation is not unique");
        新外设消息保护结果 结果;
        结果.消息 = 读取正式消息(匹配.front().所属节点,&结果.完整保护);
        if (!结果.消息 || 结果.消息->来源.方向 != 新外设消息方向::输出 || 结果.消息->关联问题 != Q
            || 结果.完整保护.empty())
            throw std::logic_error("scene question output does not match registered transport fact");
        结果.状态 = S::已完成;
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取关联问题输出保护",L"原问题的正式外设输出关系异常。",异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取关联问题输出保护",L"读取原问题的正式外设输出发生未知异常。");
    }
}

std::optional<新外设消息信息> 新_外设世界树类::读取消息(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根) || !有效(节点)) return std::nullopt;
        return 读取正式消息(节点);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取外设消息", L"消息读取失败，不作为未找到处理。");
    }
}

新外设接收记录完整结果 新_外设世界树类::读取场景当前及指定接收记录(
    std::span<const std::string> 活跃会话, std::span<const 稳定编码> 续办消息) const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return {};
        const auto 根 = 场景_.获取场景(外设根);
        if (!根) throw std::logic_error("peripheral scene root unavailable during inbound read");
        新外设接收记录完整结果 结果;
        std::set<稳定编码> 已读;
        std::set<std::tuple<std::string, std::string, std::uint64_t>> 来源组;
        const auto 添加 = [&](新外设消息信息 消息) {
            if (!已读.insert(消息.消息节点).second
                || !来源组.emplace(消息.来源.公开宿主会话, 消息.来源.对话框标识, 消息.来源.来源序号).second)
                throw std::logic_error("scene inbound message source duplicated");
            结果.消息组.push_back(std::move(消息));
        };
        for (const auto 场景 : 根->直接子场景组) {
            const auto 身份 = 读取场景来源身份(场景);
            if (身份.种类 != 场景来源身份::类别::网页) continue;
            if (!身份.场景 || 身份.场景->节点 != 场景)
                throw std::runtime_error("peripheral dialogue scene incomplete");
            auto 会话 = 读取文本特征(读取类型特征(身份.场景->特征节点组, 类型[0]));
            if (std::ranges::find(活跃会话, 会话) == 活跃会话.end()) continue;
            // 同次持外设锁，复用来源场景，仍逐项核验窗口标识和成员角色。
            新外设对话框定位 定位{};
            (void)区分窗口与交互者(*身份.场景, &定位);
            if (!定位.接收消息特征) continue;
            auto 对话框 = 读取文本特征(读取类型特征(身份.场景->特征节点组, 类型[1]));
            for (auto& 消息 : 读取窗口消息_已加锁({定位, std::move(会话), std::move(对话框)}, 新外设消息方向::接收))
                添加(std::move(消息));
        }
        for (const auto M : 续办消息) {
            if (已读.contains(M)) continue;
            auto 消息 = 读取正式消息(M);
            if (!消息 || 消息->来源.方向 != 新外设消息方向::接收
                || std::ranges::find(活跃会话, 消息->来源.公开宿主会话) == 活跃会话.end()) continue;
            添加(std::move(*消息));
        }
        std::sort(结果.消息组.begin(), 结果.消息组.end(), [](const auto& 左, const auto& 右) {
            return std::tie(左.来源.公开宿主会话, 左.来源.对话框标识,
                       左.来源.来源序号, 左.消息节点)
                < std::tie(右.来源.公开宿主会话, 右.来源.对话框标识,
                       右.来源.来源序号, 右.消息节点);
        });
        结果.状态 = 新外设事实状态::已完成;
        return 结果;
    } catch (const std::bad_alloc&) {
        return {新外设事实状态::资源失败, {}};
    } catch (const std::length_error&) {
        return {新外设事实状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取场景当前及指定接收记录",
            L"正式窗口集合或消息内容读取失败。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取场景当前及指定接收记录",
            L"正式窗口集合或消息内容读取发生未知工程异常。");
    }
}

新外设接收数量变化读取结果 新_外设世界树类::读取接收数量变化(
    const 新外设消息来源键& 来源, 稳定编码 消息节点) const noexcept {
    using R = 新外设事实状态;
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return {R::未初始化};
        if (!有效(消息节点) || 来源.方向 != 新外设消息方向::接收) return {R::入口拒绝};
        const auto 消息 = 读取正式消息(消息节点);
        if (!消息 || 消息->来源 != 来源) return {R::未找到};
        const auto 定位 = 读取窗口定位(消息->场景节点);
        if (定位.窗口节点 != 消息->窗口节点
            || 消息->正式记录时间.语义 != 新状态时间语义::实例绝对UTC
            || 消息->正式记录时间.纳秒 < 0) return {R::结构不一致};

        const auto I64状态 = [&](const 新状态信息& 状态) {
            return 状态.被描述存在节点 == 定位.窗口节点
                && 状态.来源实例特征节点 == 定位.接收数量特征
                && 状态.强时间.语义 == 新状态时间语义::实例绝对UTC
                && 状态.强时间.纳秒 >= 0 && 状态.固定准确值
                ? std::get_if<std::int64_t>(&*状态.固定准确值) : nullptr;
        };

        const auto 状态列表 = 场景_.查询状态列表(定位.场景节点);
        std::optional<新状态信息> 后;
        for (const auto 节点 : 服务_.状态服务.按实例特征查询状态(定位.接收数量特征)) {
            const auto 候选 = 服务_.状态服务.获取状态(节点);
            if (!候选) return {R::结构不一致};
            if (候选->强时间 != 消息->正式记录时间) continue;
            if (后 || !I64状态(*候选) || std::count(状态列表.begin(),状态列表.end(),节点) != 1)
                return {R::结构不一致};
            后 = 候选;
        }
        if (!后) return {R::未找到};
        const auto 后值 = *I64状态(*后);
        if (后值 <= 0) return {R::结构不一致};

        const auto 动态列表 = 场景_.查询动态列表(定位.场景节点);
        std::optional<新外设接收数量变化> 变化;
        for (const auto 节点 : 服务_.动态服务.按状态查询动态(后->节点)) {
            const auto 动态 = 服务_.动态服务.获取动态(节点);
            if (!动态) return {R::结构不一致};
            if (动态->种类 != 新动态种类::原子 || 动态->状态节点组.size() != 2
                || 动态->状态节点组.back() != 后->节点) continue;
            if (变化 || 动态->主题存在节点 != 定位.窗口节点
                || std::count(动态列表.begin(),动态列表.end(),节点) != 1)
                return {R::结构不一致};
            const auto 前 = 服务_.状态服务.获取状态(动态->状态节点组.front());
            const auto* 前值 = 前 ? I64状态(*前) : nullptr;
            if (!前值 || *前值 != 后值 - 1 || 前->强时间.纳秒 >= 后->强时间.纳秒
                || std::count(状态列表.begin(),状态列表.end(),前->节点) != 1)
                return {R::结构不一致};
            变化 = 新外设接收数量变化{定位.场景节点, 定位.窗口节点, 定位.接收数量特征, 节点,
                {前->节点, *前值, 前->强时间.纳秒}, {后->节点, 后值, 后->强时间.纳秒}};
        }
        return 变化 ? 新外设接收数量变化读取结果{R::已完成, 变化} : 新外设接收数量变化读取结果{R::未找到};
    } catch (const std::bad_alloc&) {
        return {R::资源失败};
    } catch (const std::length_error&) {
        return {R::资源失败};
    } catch (...) {
        return {R::结构不一致};
    }
}

新外设事实状态 新_外设世界树类::关联源窗身份自述定义(const 新外设消息信息& 预期,
    稳定编码 确认, 稳定编码 定义, std::vector<基础联合节点快照> 定义保护) {
    using S = 新外设事实状态;
    using A = 基础节点组追加状态;
    if (!有效(定义) || 预期.来源.方向 != 新外设消息方向::接收
        || !std::ranges::any_of(定义保护,[&](const auto& 项) { return 项.结构.节点.编码 == 定义; }))
        return S::入口拒绝;
    const auto 本窗 = 读取本次网页交互确认(预期.来源.公开宿主会话,预期.来源.对话框标识);
    if (本窗.状态 != S::已完成) return 本窗.状态;
    if (本窗.确认 != 确认 || 本窗.窗口 != 预期.窗口节点 || 本窗.场景 != 预期.场景节点
        || 本窗.确认UTC纳秒 > 预期.正式记录时间.纳秒) return S::入口拒绝;
    std::lock_guard 锁(外设互斥);
    std::vector<基础联合节点快照> 源;
    const auto 消息 = 读取正式消息(预期.消息节点,&源);
    if (!消息 || 消息->来源 != 预期.来源 || 消息->正文材料节点 != 预期.正文材料节点
        || 消息->窗口节点 != 预期.窗口节点 || 消息->场景节点 != 预期.场景节点) return S::未就绪;
    if (消息->本窗身份自述语言定义)
        return *消息->本窗身份自述语言定义 == 定义 ? S::已完成 : S::入口拒绝;
    基础节点组追加请求 请求;
    请求.追加字段组.push_back({消息->消息节点,消息字段[本窗身份自述字段],定义});
    请求.预期联合节点组 = std::move(定义保护);
    请求.预期联合节点组.insert(请求.预期联合节点组.end(),源.begin(),源.end());
    请求.只读预期.节点组.push_back({消息字段[本窗身份自述字段]});
    const auto 写 = 全局基础数据集.原子追加节点组(请求);
    if (写.状态 == A::已完成) return S::已完成;
    if (写.状态 == A::预期不符 || 写.状态 == A::节点不存在 || 写.状态 == A::引用不存在) return S::未就绪;
    return 写.状态 == A::资源失败 ? S::资源失败 : S::结构不一致;
}

新外设消息保护结果 新_外设世界树类::读取消息保护(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return {};
        if (!有效(节点)) return {新外设事实状态::入口拒绝, {}, {}};
        新外设消息保护结果 结果;
        结果.消息 = 读取正式消息(节点, &结果.完整保护);
        if (!结果.消息) return {新外设事实状态::未找到, {}, {}};
        结果.状态 = 新外设事实状态::已完成;
        return 结果;
    } catch (const std::bad_alloc&) {
        return {新外设事实状态::资源失败, {}, {}};
    } catch (const std::length_error&) {
        return {新外设事实状态::资源失败, {}, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取外设消息保护",
            L"正式消息保护读取失败，不作为未找到处理。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取外设消息保护",
            L"消息保护读取发生未知工程异常。");
    }
}

namespace {
std::optional<统一关系参数值> 投影外设消息关系字段(const 新外设消息信息& m, 外设消息关系字段 f) {
    switch (f) {
    case 外设消息关系字段::窗口: return 统一关系外设窗口{m.窗口节点};
    case 外设消息关系字段::正文: return 统一关系外设正文{m.正文材料节点};
    case 外设消息关系字段::场景: return 统一关系外设场景{m.场景节点};
    case 外设消息关系字段::回应输出:
        if (m.回应消息节点) return 统一关系外设消息{*m.回应消息节点};
        return {};
    case 外设消息关系字段::发送对应输出:
        if (m.对应输出消息节点) return 统一关系外设消息{*m.对应输出消息节点};
        return {};
    case 外设消息关系字段::来源:
        return 统一关系外设消息来源{m.来源.公开宿主会话,m.来源.对话框标识,
            static_cast<std::int64_t>(m.来源.方向),m.来源.来源序号};
    case 外设消息关系字段::同窗说话者:
    case 外设消息关系字段::同窗受话者: break; // 这两类走原消息角色保护，不从普通消息猜测。
    }
    throw std::logic_error("unknown formal message role");
}
}
外设消息关系投影 新_外设世界树类::读取正式消息关系字段(
    稳定编码 id, 外设消息关系字段 f) const noexcept {
    using R = 统一关系状态;
    try {
        auto r = 读取消息保护(id);
        switch (r.状态) {
        case 新外设事实状态::已完成: break;
        case 新外设事实状态::未找到: return {R::身份不存在};
        case 新外设事实状态::入口拒绝: return {R::输入不合法};
        case 新外设事实状态::未初始化: return {R::依赖未就绪};
        case 新外设事实状态::资源失败: return {R::资源失败};
        default: return {R::结构不一致};
        }
        if (!r.消息 || r.消息->消息节点 != id || r.完整保护.empty()) return {R::范围未完成};
        if (f == 外设消息关系字段::同窗说话者 || f == 外设消息关系字段::同窗受话者) {
            const auto& m = *r.消息;
            if (m.来源.方向 != 新外设消息方向::接收 && m.来源.方向 != 新外设消息方向::发送)
                return {R::类型不适用};
            std::vector<基础联合节点快照> proof;
            const auto 结果 = 世界_.读取原消息场景角色事实({
                m.消息节点,m.场景节点,m.窗口节点,m.正文材料节点,m.来源.方向},&proof);
            using S = 新原消息角色状态;
            switch (结果.状态) {
            case S::已完成: case S::未找到: break;
            case S::未配置: return {R::依赖未就绪};
            case S::前提已变化: return {R::前提已变化};
            case S::资源失败: return {R::资源失败};
            default: return {R::结构不一致};
            }
            if (proof.empty() || (结果.状态 == S::已完成 && !结果.事实)) return {R::范围未完成};
            r.完整保护.insert(r.完整保护.end(),proof.begin(),proof.end());
            if (!结果.事实) return {R::已读取,{},std::move(r.完整保护)};
            const auto E = f == 外设消息关系字段::同窗说话者 ? 结果.事实->说话者 : 结果.事实->受话者;
            if (!E) return {R::已读取,{},std::move(r.完整保护)};
            return {R::已读取,统一关系参数值{*E},std::move(r.完整保护)};
        }
        const auto 是回应 = f == 外设消息关系字段::回应输出;
        const auto 是发送 = f == 外设消息关系字段::发送对应输出;
        if ((是回应 && r.消息->来源.方向 != 新外设消息方向::接收)
            || (是发送 && r.消息->来源.方向 != 新外设消息方向::发送)) return {R::类型不适用};
        auto 材料 = 投影外设消息关系字段(*r.消息,f);
        if ((是回应 || 是发送) && 材料) {
            const auto o = std::get<统一关系外设消息>(*材料).身份;
            auto 输出 = 读取消息保护(o);
            if (输出.状态 == 新外设事实状态::资源失败) return {R::资源失败};
            if (输出.状态 != 新外设事实状态::已完成 || !输出.消息 || 输出.完整保护.empty())
                return {R::范围未完成};
            if (输出.消息->来源.方向 != 新外设消息方向::输出
                || 输出.消息->窗口节点 != r.消息->窗口节点
                || 输出.消息->场景节点 != r.消息->场景节点) return {R::结构不一致};
            r.完整保护.insert(r.完整保护.end(),输出.完整保护.begin(),输出.完整保护.end());
        }
        return {R::已读取,std::move(材料),std::move(r.完整保护)};
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (const std::length_error&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}
外设消息关系投影 新_外设世界树类::核消息字段角色材料(
    外设消息关系字段 f,稳定编码 id) const noexcept {
    using R = 统一关系状态;
    using B = 基础结构操作状态;
    try {
        if (f == 外设消息关系字段::回应输出 || f == 外设消息关系字段::发送对应输出) {
            auto r = 读取消息保护(id);
            if (r.状态 == 新外设事实状态::资源失败) return {R::资源失败};
            if (r.状态 == 新外设事实状态::未初始化) return {R::依赖未就绪};
            if (r.状态 != 新外设事实状态::已完成 || !r.消息 || r.完整保护.empty()) return {R::范围未完成};
            if (r.消息->来源.方向 != 新外设消息方向::输出) return {R::类型不适用};
            return {R::已读取,统一关系外设消息{id},std::move(r.完整保护)};
        }
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return {R::依赖未就绪};
        if (!有效(id) || f == 外设消息关系字段::来源 || f == 外设消息关系字段::同窗说话者
            || f == 外设消息关系字段::同窗受话者) return {R::输入不合法};
        const auto 字段 = 消息字段[f == 外设消息关系字段::窗口 ? 3 : f == 外设消息关系字段::正文 ? 8 : 2];
        const auto 批 = 全局基础数据集.查询节点组完整结构({id});
        if (批.状态 == B::资源失败) return {R::资源失败};
        if (批.状态 == B::节点不存在 || (批.状态 == B::已完成 && 批.节点组.size() == 1
                && !批.节点组.front().快照)) return {R::身份不存在};
        if (批.状态 != B::已完成 || 批.节点组.size() != 1 || 批.节点组.front().查询节点 != id)
            return {R::结构不一致};
        const auto& 端点 = *批.节点组.front().快照;
        for (const auto& 反向 : 端点.入向字段组) {
            if (反向.字段节点 != 字段 || 反向.内容 != 基础字段内容{id}) continue;
            std::vector<基础联合节点快照> 保护;
            const auto m = 读取正式消息(反向.所属节点,&保护);
            if (!m) continue;
            const auto 真实 = f == 外设消息关系字段::窗口 ? m->窗口节点
                : f == 外设消息关系字段::正文 ? m->正文材料节点 : m->场景节点;
            if (真实 != id) return {R::前提已变化};
            if (保护.empty()) return {R::范围未完成};
            return {R::已读取,投影外设消息关系字段(*m,f),std::move(保护)};
        }
        // 没有消息可证明该端点承担此角色，不是对象不存在，也不是当前关系已证伪。
        return {R::范围未完成};
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (const std::length_error&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}

外设正式窗口关系投影 新_外设世界树类::读取正式网页确认原窗保护(稳定编码 id) const noexcept {
    using R = 统一关系状态;
    using B = 基础结构操作状态;
    using K = 交互确认键;
    try {
        if (!有效(id)) return {R::输入不合法};
        // 锁内只取现有确认字段身份，不带外设锁调用独立的窗口保护读口。
        std::array<稳定编码, static_cast<std::size_t>(K::数量)> 字段;
        {
            std::lock_guard lock(外设互斥);
            字段 = 交互确认字段;
        }
        for (const auto key : 字段) if (!有效(key)) return {R::依赖未就绪};
        const auto 挂接键 = 字段[static_cast<std::size_t>(K::窗口确认)];
        std::set<稳定编码> ids{id};
        ids.insert(字段.begin(),字段.end());
        auto captured = 全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
        if (captured.状态 == B::资源失败) return {R::资源失败};
        if (captured.状态 != B::已完成 || captured.节点组.size() != ids.size()) return {R::结构不一致};
        const 基础联合节点快照* C = nullptr;
        for (const auto& x : captured.节点组) {
            if (!x.快照) return {x.查询节点 == id ? R::身份不存在 : R::前提已变化};
            if (x.查询节点 == id) C = &*x.快照;
        }
        if (!C) return {R::结构不一致};
        std::vector<基础字段关系> 挂接;
        for (const auto& x : C->入向字段组) if (x.字段节点 == 挂接键) 挂接.push_back(x);
        if (挂接.empty()) return {R::类型不适用};
        if (挂接.size() != 1) return {R::结构不一致};
        const auto window = 挂接.front().所属节点;
        auto W = 读取正式窗口关系保护(window,false);
        if (W.状态 != R::已读取) return W;
        const auto 预期窗 = std::ranges::find_if(W.保护,[&](const auto& x) { return x.结构.节点.编码 == window; });
        if (预期窗 == W.保护.end()) return {R::结构不一致};
        新外设对话框定位 定位{};
        定位.场景节点 = W.场景;
        定位.窗口节点 = W.窗口;
        const auto read = 读取窗口确认结构(定位,W.键.公开宿主会话,W.键.对话框标识,*预期窗,字段,
            [&](稳定编码 目标,稳定编码 键) {
                return 目标 == id && 键 == 挂接键 && 单一外设挂接(挂接,window,id);
            },[&](稳定编码) -> const 基础联合节点快照& { return *C; });
        if (read.状态 != 新外设事实状态::已完成 || read.确认 != id
            || read.窗口 != W.窗口 || read.场景 != W.场景) return {R::前提已变化};
        for (auto& x : captured.节点组) {
            const auto existing = std::ranges::find_if(W.保护,[&](const auto& p) {
                return p.结构.节点.编码 == x.查询节点;
            });
            if (existing == W.保护.end()) W.保护.push_back(std::move(*x.快照));
            else if (!消息快照相同(*existing,*x.快照)) return {R::前提已变化};
        }
        const auto check = 全局基础数据集.核验联合节点预期(W.保护);
        if (check == 基础节点组追加状态::资源失败) return {R::资源失败};
        if (check != 基础节点组追加状态::已完成) return {R::前提已变化};
        return W;
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}

外设正式窗口关系投影 新_外设世界树类::读取正式窗口关系保护(
    稳定编码 id,bool 按场景) const noexcept {
    using R = 统一关系状态;
    using B = 基础结构操作状态;
    using H = 新特征头保护状态;
    try {
        if (!有效(id)) return {R::输入不合法};
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return {R::依赖未就绪};
        const auto scene = 按场景 ? std::optional{id} : 场景_.查询所属场景(id);
        if (!scene) return {R::类型不适用};
        const auto 场 = 场景_.获取场景(*scene);
        if (!场 || 场->父场景节点 != 外设根
            || 读取场景来源身份(*scene).种类 != 场景来源身份::类别::网页) return {R::类型不适用};
        const auto 定位 = 读取窗口定位(*scene);
        const auto 初角色 = 区分窗口与交互者(*场);
        if (初角色.first != 定位.窗口节点) return {R::前提已变化};
        if (!按场景 && 定位.窗口节点 != id) return {R::类型不适用};
        std::set<稳定编码> ids{外设根,*scene,定位.窗口节点,类型[0],类型[1]};
        std::map<稳定编码,基础联合节点快照> 预期;
        const auto 合并 = [&](const 基础联合节点快照& x) {
            const auto [p, newOne] = 预期.try_emplace(x.结构.节点.编码,x);
            if (newOne) return;
            const auto& q = p->second;
            if (q.结构.节点 != x.结构.节点 || q.结构.字段组 != x.结构.字段组
                || q.入向字段组 != x.入向字段组 || q.入向外部关系组 != x.入向外部关系组
                || q.出向外部关系组 != x.出向外部关系组) throw R::前提已变化;
        };
        const auto 保护头 = [&](稳定编码 node) {
            const auto head = 服务_.特征服务.读取特征头保护(node);
            if (head.状态 == H::资源失败) throw R::资源失败;
            if (head.状态 == H::依赖未就绪) throw R::依赖未就绪;
            if (head.状态 != H::已读取 || !head.信息 || head.完整保护.empty()) throw R::前提已变化;
            for (const auto& x : head.完整保护) 合并(x);
        };
        for (const auto member : 场->直接成员存在组) {
            const auto E = 服务_.存在服务.获取存在(member);
            if (!E) return {R::前提已变化};
            ids.insert(member);
            for (const auto F : E->特征节点组) 保护头(F);
        }
        const auto 取键 = [&](稳定编码 FT) {
            const auto F = 读取类型特征(场->特征节点组,FT);
            保护头(F);
            const auto feature = 服务_.特征服务.获取特征(F);
            const auto* value = feature && feature->当前值 ? std::get_if<稳定编码>(&*feature->当前值) : nullptr;
            if (!value || !有效(*value)) throw R::结构不一致;
            ids.insert(*value);
            return std::pair{F,读取文本特征(F)};
        };
        const auto 会话 = 取键(类型[0]), 对话框 = 取键(类型[1]);
        const auto 格式 = 服务_.特征值服务.读取快照解码结构();
        if (!格式) return {R::依赖未就绪};
        ids.insert(格式->特征值类型节点);
        auto batch = 全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
        if (batch.状态 == B::资源失败) return {R::资源失败};
        if (batch.状态 != B::已完成 || batch.节点组.size() != ids.size()) return {R::结构不一致};
        for (const auto& p : batch.节点组) {
            if (!p.快照) return {R::前提已变化};
            合并(*p.快照);
        }
        // 从同一份值节点快照再次解码，不只保护特征的引用身份。
        const auto 确认值 = [&](const auto& key) {
            const auto now = 服务_.特征服务.获取特征(key.first);
            const auto* value = now && now->当前值 ? std::get_if<稳定编码>(&*now->当前值) : nullptr;
            if (!value || !预期.contains(*value)) return false;
            const auto read = 新_特征值类::解码特征值快照(预期.at(*value).结构,*格式);
            const auto* text = read.信息 ? std::get_if<std::string>(&read.信息->材料) : nullptr;
            return text && read.信息->物理类型 == 材料物理类型::UTF8字符串 && *text == key.second;
        };
        const auto 新场 = 场景_.获取场景(*scene);
        if (!新场 || 区分窗口与交互者(*新场) != 初角色
            || 读取窗口定位(*scene) != 定位 || (!按场景 && 场景_.查询所属场景(id) != scene)
            || !确认值(会话) || !确认值(对话框)) return {R::前提已变化};
        std::vector<基础联合节点快照> proof;
        for (auto& [_,p] : 预期) proof.push_back(std::move(p));
        const auto check = 全局基础数据集.核验联合节点预期(proof);
        if (check == 基础节点组追加状态::资源失败) return {R::资源失败};
        if (check != 基础节点组追加状态::已完成) return {R::前提已变化};
        return {R::已读取,定位.窗口节点,*scene,{会话.second,对话框.second},std::move(proof),定位.接收数量特征,初角色.second};
    } catch (R state) { return {state}; }
    catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}

外设正式临时场景关系投影 新_外设世界树类::读取确认临时场景关系保护(
    稳定编码 确认,std::optional<稳定编码> 候选场景) const noexcept {
    using R = 统一关系状态;
    using S = 新场景范围成员读取状态;
    try {
        auto 原窗 = 读取正式网页确认原窗保护(确认);
        if (原窗.状态 != R::已读取) return {原窗.状态};
        if (原窗.保护.empty()) return {R::范围未完成};
        const auto fail = [](S s) {
            switch (s) {
            case S::根不可读: return R::依赖未就绪;
            case S::读取已变化: return R::前提已变化;
            case S::起点不可读: case S::不属本树: return R::类型不适用;
            case S::资源失败: return R::资源失败;
            default: return R::结构不一致;
            }
        };
        if (!原窗.外设对端) return {R::目标未知,{},{},{},std::move(原窗.保护)};
        const 新临时交互场景来源 来源{原窗.场景,原窗.窗口,确认,*原窗.外设对端};
        auto 临时 = 世界_.读取正式临时交互场景来源保护(原窗.窗口,true);
        if (临时.状态 != S::已完成) return {fail(临时.状态)};
        if (临时.保护.empty()) return {R::范围未完成};
        原窗.保护.insert(原窗.保护.end(),临时.保护.begin(),临时.保护.end());
        if (!临时.信息) return {R::目标未知,{},{},{},std::move(原窗.保护)};
        if (临时.信息->来源 != 来源) return {R::结构不一致};
        if (候选场景 && *候选场景 != 临时.信息->场景) {
            auto 候选 = 世界_.读取正式临时交互场景来源保护(*候选场景,false);
            if (候选.状态 != S::已完成) return {fail(候选.状态)};
            if (!候选.信息 || 候选.保护.empty()) return {R::类型不适用};
            原窗.保护.insert(原窗.保护.end(),候选.保护.begin(),候选.保护.end());
        }
        return {R::已读取,临时.信息->场景,临时.信息->自我,临时.信息->本窗对端,std::move(原窗.保护)};
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}

外设消息关系投影 新_外设世界树类::判断正式窗口接收数量状态(
    稳定编码 窗口,稳定编码 状态) const noexcept {
    using R = 统一关系状态;
    using B = 基础结构操作状态;
    try {
        if (!有效(窗口) || !有效(状态)) return {R::输入不合法};
        auto w = 读取正式窗口关系保护(窗口,false);
        if (w.状态 != R::已读取) return {w.状态};
        if (w.窗口 != 窗口 || !有效(w.场景) || !w.接收数量特征
            || std::ranges::none_of(w.保护,[&](const auto& p){ return p.结构.节点.编码 == *w.接收数量特征; }))
            return {R::范围未完成};
        auto s = 服务_.状态服务.读取状态关系字段保护(状态);
        if (s.状态 == B::资源失败) return {R::资源失败};
        if (s.状态 == B::节点不存在) return {R::身份不存在};
        if (s.状态 == B::入口拒绝) return {R::类型不适用};
        if (s.状态 != B::已完成) return {R::结构不一致};
        if (!s.信息 || s.信息->节点 != 状态 || s.保护.empty()) return {R::范围未完成};
        bool 在列 = false;
        std::vector<基础联合节点快照> 场景保护;
        using S = 新场景范围成员读取状态;
        // 外设场景独立于普通世界场景根；列表完整性仅由本外设 owner 核验。
        switch (场景_.判断场景正式引用组保护(w.场景,新场景引用组种类::状态,状态,在列,场景保护)) {
        case S::已完成: break;
        case S::根不可读: return {R::依赖未就绪};
        case S::读取已变化: return {R::前提已变化};
        case S::资源失败: return {R::资源失败};
        case S::起点不可读: return {R::身份不存在};
        case S::不属本树: return {R::类型不适用};
        default: return {R::结构不一致};
        }
        if (场景保护.empty()) return {R::范围未完成};
        const auto 合 = [&](std::vector<基础联合节点快照>& src) {
            for (auto& 项 : src) {
                const auto 同 = std::ranges::find_if(w.保护,[&](const auto& p){
                    return p.结构.节点.编码 == 项.结构.节点.编码;
                });
                if (同 == w.保护.end()) w.保护.push_back(std::move(项));
                else if (!消息快照相同(*同,项)) return false;
            }
            return true;
        };
        if (!合(s.保护) || !合(场景保护)) return {R::前提已变化};
        const auto check = 全局基础数据集.核验联合节点预期(w.保护);
        if (check == 基础节点组追加状态::资源失败) return {R::资源失败};
        if (check != 基础节点组追加状态::已完成) return {R::前提已变化};
        const auto& d = *s.信息;
        if (!在列 || d.被描述存在节点 != 窗口 || d.来源实例特征节点 != *w.接收数量特征)
            return {R::不成立,{},std::move(w.保护)};
        if (!d.固定准确值) return {R::当前值未知,{},std::move(w.保护)};
        const auto* n = std::get_if<std::int64_t>(&*d.固定准确值);
        if (!n || *n < 0 || d.强时间.语义 != 新状态时间语义::实例绝对UTC) return {R::结构不一致};
        return {R::成立,{},std::move(w.保护)};
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (const std::length_error&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}

外设正式窗口关系投影 新_外设世界树类::读取正式接收数量变化窗口保护(
    稳定编码 原消息,稳定编码 指定变化) const noexcept {
    using R = 统一关系状态;
    using B = 基础结构操作状态;
    using S = 新外设事实状态;
    try {
        if (!有效(原消息) || !有效(指定变化)) return {R::输入不合法};
        const auto 映射 = [](S 状态) {
            switch (状态) {
            case S::资源失败: return R::资源失败;
            case S::未初始化: return R::依赖未就绪;
            case S::入口拒绝: return R::类型不适用;
            case S::未找到: case S::未就绪: return R::范围未完成;
            default: return R::结构不一致;
            }
        };
        auto 消息 = 读取消息保护(原消息);
        if (消息.状态 != S::已完成) return {映射(消息.状态)};
        if (!消息.消息 || 消息.消息->消息节点 != 原消息 || 消息.完整保护.empty())
            return {R::范围未完成};
        if (消息.消息->来源.方向 != 新外设消息方向::接收) return {R::类型不适用};
        auto w = 读取正式窗口关系保护(消息.消息->窗口节点,false);
        if (w.状态 != R::已读取) return w;
        if (w.保护.empty() || !w.接收数量特征 || w.场景 != 消息.消息->场景节点
            || w.窗口 != 消息.消息->窗口节点) return {R::前提已变化};
        const auto 归 = 读取接收数量变化(消息.消息->来源,原消息);
        if (归.状态 != S::已完成) return {映射(归.状态)};
        if (!归.变化) return {R::范围未完成};
        const auto& v = *归.变化;
        if (v.动态 != 指定变化) return {R::类型不适用};
        if (v.窗口 != w.窗口 || v.场景 != w.场景 || v.特征 != *w.接收数量特征)
            return {R::前提已变化};
        auto delta = 服务_.动态服务.读取原子动态关系保护(指定变化);
        if (delta.前提已变化) return {R::前提已变化};
        if (delta.状态 == B::资源失败) return {R::资源失败};
        if (delta.状态 != B::已完成 || !delta.信息 || delta.保护.empty()) return {R::范围未完成};
        const auto& D = *delta.信息;
        if (D.节点 != 指定变化 || D.主题存在节点 != w.窗口
            || D.状态节点组 != std::vector<稳定编码>{v.前.节点,v.后.节点})
            return {R::前提已变化};
        std::vector<基础联合节点快照> 场景保护;
        bool 在列 = false;
        using F = 新场景范围成员读取状态;
        switch (场景_.判断场景正式引用组保护(w.场景,新场景引用组种类::动态,指定变化,在列,场景保护)) {
        case F::已完成: break;
        case F::读取已变化: return {R::前提已变化};
        case F::资源失败: return {R::资源失败};
        case F::根不可读: return {R::依赖未就绪};
        default: return {R::范围未完成};
        }
        if (!在列 || 场景保护.empty()) return {R::前提已变化};
        const auto 合 = [&](std::vector<基础联合节点快照>& src) {
            for (auto& 项 : src) {
                const auto 同 = std::ranges::find_if(w.保护,[&](const auto& p){
                    return p.结构.节点.编码 == 项.结构.节点.编码;
                });
                if (同 == w.保护.end()) w.保护.push_back(std::move(项));
                else if (!消息快照相同(*同,项)) return false;
            }
            return true;
        };
        if (!合(消息.完整保护) || !合(delta.保护) || !合(场景保护)) return {R::前提已变化};
        for (const auto* it : {&v.前,&v.后}) {
            auto s = 服务_.状态服务.读取状态关系字段保护(it->节点);
            if (s.状态 == B::资源失败) return {R::资源失败};
            if (s.状态 != B::已完成 || !s.信息 || s.保护.empty()) return {R::范围未完成};
            const auto& raw = *s.信息;
            const auto* 数量 = raw.固定准确值 ? std::get_if<std::int64_t>(&*raw.固定准确值) : nullptr;
            if (raw.节点 != it->节点 || raw.被描述存在节点 != w.窗口 || raw.来源实例特征节点 != v.特征
                || raw.强时间.语义 != 新状态时间语义::实例绝对UTC || raw.强时间.纳秒 != it->UTC纳秒
                || !数量 || *数量 != it->数量 || !合(s.保护)) return {R::前提已变化};
        }
        const auto check = 全局基础数据集.核验联合节点预期(w.保护);
        if (check == 基础节点组追加状态::资源失败) return {R::资源失败};
        if (check != 基础节点组追加状态::已完成) return {R::前提已变化};
        return w;
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (const std::length_error&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}

外设消息关系投影 新_外设世界树类::判断正式窗口当前消息(
    稳定编码 窗口, 统一关系当前消息方向 范围, 稳定编码 指定,
    std::optional<稳定编码> 指定集合材料) const noexcept {
    using R = 统一关系状态;
    using B = 基础结构操作状态;
    using F = 新特征引用集合保护状态;
    try {
        if (!有效(窗口) || !有效(指定) || (指定集合材料 && !有效(*指定集合材料))) return {R::输入不合法};
        if (范围 != 统一关系当前消息方向::接收 && 范围 != 统一关系当前消息方向::发送)
            return {R::类型不适用};
        const auto 来源 = 读取对话框来源(窗口);
        if (!来源) return {R::范围未完成};
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根) || !有效(外设根)) return {R::依赖未就绪};
        const auto& 定位 = 来源->定位;
        const auto 端点 = 全局基础数据集.查询节点组完整结构({外设根,定位.场景节点,窗口});
        if (端点.状态 == B::资源失败) return {R::资源失败};
        if (端点.状态 != B::已完成 || 端点.节点组.size() != 3) return {R::范围未完成};
        std::vector<基础联合节点快照> 保护;
        for (const auto& q : 端点.节点组) {
            if (!q.快照) return {R::前提已变化};
            保护.push_back(*q.快照);
        }
        auto 场景 = 场景_.获取场景(定位.场景节点);
        if (!场景 || 场景->父场景节点 != 外设根 || 读取窗口定位(定位.场景节点) != 定位
            || 读取文本特征(读取类型特征(场景->特征节点组,类型[0])) != 来源->公开宿主会话
            || 读取文本特征(读取类型特征(场景->特征节点组,类型[1])) != 来源->对话框标识)
            return {R::前提已变化};
        const bool 接收 = 范围 == 统一关系当前消息方向::接收;
        const auto 方向 = 接收 ? 新外设消息方向::接收 : 新外设消息方向::发送;
        const auto 特征 = 接收 ? 定位.接收消息特征 : 定位.发送消息特征;
        if (!特征) return {R::范围未完成};
        auto 成员读 = 服务_.特征服务.捕获引用集合更新保护(*特征);
        if (成员读.状态 == F::资源失败) return {R::资源失败};
        if (成员读.状态 == F::前提已变化) return {R::前提已变化};
        if (成员读.状态 != F::已读取 || !成员读.信息 || 成员读.信息->完整保护组.empty())
            return {R::范围未完成};
        const auto& 成员 = *成员读.信息;
        if (成员.顶层特征.节点 != *特征 || 成员.特征类型根 != 消息类型[接收 ? 0 : 1]
            || !有效(成员.当前准确材料节点)) return {R::结构不一致};
        // 句型可显式约束值载体；不得用已换入的当前材料回答原载体的问题。
        if (指定集合材料 && 成员.当前准确材料节点 != *指定集合材料) return {R::前提已变化};
        保护.insert(保护.end(),成员.完整保护组.begin(),成员.完整保护组.end());
        std::vector<稳定编码> 成员组;
        std::vector<基础联合节点快照> 读据;
        const auto 解码 = 服务_.特征概念服务.读取消息集合成员(
            新特征准确值{成员.当前准确材料节点},服务_.特征值服务,成员组,&读据);
        if (解码 == 特征概念规则状态::资源失败) return {R::资源失败};
        if (解码 == 特征概念规则状态::前提已变化) return {R::前提已变化};
        if (解码 != 特征概念规则状态::已完成
            || (读据.empty() && (!指定集合材料 || !成员组.empty()))) return {R::范围未完成};
        保护.insert(保护.end(),读据.begin(),读据.end());
        if (!读取正式消息(指定,&保护)) return {R::身份不存在};
        for (auto id : 成员组) {
            const auto m = 读取正式消息(id,&保护);
            if (!m || m->窗口节点 != 窗口 || m->场景节点 != 定位.场景节点 || m->来源.方向 != 方向
                || m->来源.公开宿主会话 != 来源->公开宿主会话 || m->来源.对话框标识 != 来源->对话框标识)
                return {R::结构不一致};
        }
        const auto 命中 = std::ranges::find(成员组,指定) != 成员组.end();
        return {命中 ? R::成立 : R::不成立,{},std::move(保护)};
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
    catch (const std::length_error&) { return {R::资源失败}; }
    catch (...) { return {R::结构不一致}; }
}

新外设回复前先发候选结果 新_外设世界树类::读取回复前同窗实发候选(稳定编码 接收消息节点) const noexcept {
    using S = 新外设事实状态;
    using A = 基础节点组追加状态;
    if (!有效(接收消息节点)) return {S::入口拒绝};

    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根) || !消息值服务) return {S::未初始化};
        const auto 根 = 读取消息快照(消息根);
        if (核验外设消息根字段(根, 消息根, 消息字段[10]) != 基础结构操作状态::已完成)
            throw std::logic_error("peripheral message root invalid");
        std::set<稳定编码> 根成员;
        for (const auto& 字段 : 根.结构.字段组)
            if (字段.字段节点 == 消息字段[10]) 根成员.insert(std::get<稳定编码>(字段.内容));

        新外设回复前先发候选结果 结果;
        auto& 预期 = 结果.证据预期;
        预期.字段集合组.push_back({消息根, std::nullopt, {}, 根.结构.字段组});
        std::map<稳定编码, 基础节点> 节点预期{{消息根, 根.结构.节点}};
        const std::array 排除字段{消息字段[本窗身份自述字段], 消息字段[输出窗口收件时间字段]};
        for (const auto 键 : 排除字段) 节点预期.emplace(键, 读取消息快照(键).结构.节点);
        std::map<稳定编码, 基础只读字段集合预期> 字段预期;
        const auto 读正式材料 = [&](稳定编码 节点) {
            std::vector<基础联合节点快照> 快照组;
            auto 消息 = 读取正式消息结构(节点, 全局基础数据集, 消息字段, 消息根,
                [&](稳定编码 正文节点) {
                    using V = 新特征值保护读取状态;
                    auto 正文 = 消息值服务->读取特征值保护(正文节点);
                    if (正文.状态 == V::资源失败) throw std::bad_alloc{};
                    if (正文.状态 != V::已读取 || !正文.信息 || 正文.窄预期.字段集合组.empty())
                        throw std::logic_error("peripheral message text evidence unavailable");
                    预期.节点组.insert(预期.节点组.end(), 正文.窄预期.节点组.begin(), 正文.窄预期.节点组.end());
                    for (auto& 项 : 正文.窄预期.字段集合组)
                        预期.字段集合组.push_back(std::move(项));
                    return std::move(正文.信息);
                }, &快照组, &根成员);
            if (!消息) {
                if (根成员.contains(节点)) throw std::logic_error("peripheral member lost message identity");
                return 消息;
            }
            for (const auto& 快照 : 快照组) {
                const auto& 身份 = 快照.结构.节点;
                const auto [已有, 新增] = 节点预期.try_emplace(身份.编码, 身份);
                if (!新增 && 已有->second != 身份)
                    throw std::logic_error("peripheral message endpoint identity conflicts");
                if (身份.编码 != 节点) continue;
                基础只读字段集合预期 字段{身份.编码, std::nullopt,
                    {排除字段.begin(), 排除字段.end()}, 快照.结构.字段组};
                std::erase_if(字段.字段组, [&](const auto& 项) {
                    return std::ranges::find(排除字段, 项.字段节点) != 排除字段.end();
                });
                const auto [原字段, 新字段] = 字段预期.try_emplace(身份.编码, std::move(字段));
                if (!新字段 && (原字段->second.字段组 != 字段.字段组
                    || 原字段->second.排除字段键组 != 字段.排除字段键组))
                    throw std::logic_error("peripheral message protected fields conflict");
            }
            return 消息;
        };
        结果.接收 = 读正式材料(接收消息节点);
        if (!结果.接收) return {S::未找到};
        const auto& 接收 = *结果.接收;
        if (接收.来源.方向 != 新外设消息方向::接收) return {S::入口拒绝};

        const auto 同来源窗 = [&](const 新外设消息来源键& 来源) {
            return 来源.公开宿主会话 == 接收.来源.公开宿主会话
                && 来源.对话框标识 == 接收.来源.对话框标识;
        };
        const auto 读输出 = [&](稳定编码 节点) {
            auto 输出 = 读正式材料(节点);
            if (!输出 || 输出->来源.方向 != 新外设消息方向::输出 || !同来源窗(输出->来源)
                || 输出->场景节点 != 接收.场景节点 || 输出->窗口节点 != 接收.窗口节点)
                throw std::logic_error("peripheral reply output has incompatible window source");
            return std::move(*输出);
        };
        std::optional<新外设消息信息> 标记输出;
        if (接收.回应消息节点) 标记输出 = 读输出(*接收.回应消息节点);

        using 来源键 = std::tuple<std::string, std::string, 新外设消息方向, std::uint64_t>;
        std::set<来源键> 已读来源;
        std::set<稳定编码> 已关联输出;
        for (const auto& 成员 : 根.结构.字段组) {
            if (成员.字段节点 == 消息根) continue;
            const auto 节点 = std::get<稳定编码>(成员.内容);
            const auto 读取 = 全局基础数据集.查询完整节点结构(节点);
            if (读取.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
            if (读取.状态 != 基础结构操作状态::已完成 || !读取.结构)
                throw std::logic_error("peripheral root member structure unavailable");
            const auto& 结构 = *读取.结构;
            const auto 来源 = 解码外设消息来源(结构, 消息字段, 消息根);
            if (!已读来源.emplace(来源.公开宿主会话, 来源.对话框标识, 来源.方向, 来源.来源序号).second)
                throw std::logic_error("peripheral message source repeated in root");
            if (来源.方向 != 新外设消息方向::发送 || !同来源窗(来源)) continue;

            const auto 场景 = std::get<稳定编码>(取外设字段(结构, 消息字段[2]));
            const auto 窗口 = std::get<稳定编码>(取外设字段(结构, 消息字段[3]));
            const auto UTC = std::get<std::int64_t>(std::get<基础值>(取外设字段(结构, 消息字段[9])).材料);
            if (场景 != 接收.场景节点 || 窗口 != 接收.窗口节点 || UTC < 0)
                throw std::logic_error("peripheral send has incompatible source identity");
            if (UTC >= 接收.正式记录时间.纳秒) continue;
            const auto* 对应 = 查唯一外设字段(结构, 消息字段[发送对应输出字段]);
            if (!对应) continue;
            const auto 输出节点 = std::get<稳定编码>(*对应);
            if (!有效(输出节点) || 输出节点 == 节点)
                throw std::logic_error("peripheral send output identity invalid");
            if (标记输出 && 标记输出->消息节点 != 输出节点) continue;

            auto 实发 = 读正式材料(节点);
            if (!实发 || 实发->来源 != 来源 || 实发->场景节点 != 场景 || 实发->窗口节点 != 窗口
                || 实发->正式记录时间.纳秒 != UTC || 实发->对应输出消息节点 != 输出节点)
                throw std::logic_error("peripheral send material differs from source identity");
            auto 输出 = 标记输出 ? *标记输出 : 读输出(输出节点);
            if (输出.来源.来源序号 != 来源.来源序号 || 输出.UTF8正文 != 实发->UTF8正文
                || !已关联输出.insert(输出节点).second)
                throw std::logic_error("peripheral actual send has conflicting output");
            if (输出.关联问题 || 输出.表达需求)
                结果.候选组.push_back({std::move(*实发), std::move(输出)});
        }

        std::ranges::sort(结果.候选组, [](const auto& 左, const auto& 右) {
            const auto& a = 左.实际发送;
            const auto& b = 右.实际发送;
            return std::tie(a.正式记录时间.纳秒, a.来源.来源序号, a.消息节点)
                < std::tie(b.正式记录时间.纳秒, b.来源.来源序号, b.消息节点);
        });
        for (const auto& [_, 身份] : 节点预期) 预期.节点组.push_back(身份);
        for (auto& [_, 字段] : 字段预期) 预期.字段集合组.push_back(std::move(字段));
        switch (全局基础数据集.核验只读预期(预期)) {
        case A::已完成: 结果.状态 = S::已完成; return 结果;
        case A::预期不符:
        case A::引用不存在:
        case A::节点不存在: return {S::未就绪};
        case A::资源失败: return {S::资源失败};
        default: throw std::logic_error("peripheral prior send evidence cannot be verified");
        }
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (const std::exception& 异常) {
        wchar_t 原因[128]{};
        (void)swprintf_s(原因, L"正式接收或实发来源读取失败，接收消息=%llu。",
            static_cast<unsigned long long>(接收消息节点.值));
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取回复前同窗实发候选", 原因, 异常.what());
    } catch (...) {
        wchar_t 原因[128]{};
        (void)swprintf_s(原因, L"正式接收或实发来源读取发生未知工程异常，接收消息=%llu。",
            static_cast<unsigned long long>(接收消息节点.值));
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取回复前同窗实发候选", 原因);
    }
}

namespace {
// 文件交互的消息身份仍是窗口/段落特征。此处只登记该次读取的来源和原文范围。
using 文件序号 = std::array<std::uint64_t,2>;
文件序号 读文件原文(const std::filesystem::path& path, std::string& text) {
    struct 关闭文件 {
        HANDLE h;
        ~关闭文件() { if (h != INVALID_HANDLE_VALUE) ::CloseHandle(h); }
    } file{::CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
        FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_SEQUENTIAL_SCAN,nullptr)};
    BY_HANDLE_FILE_INFORMATION info{};
    if (file.h==INVALID_HANDLE_VALUE || ::GetFileType(file.h)!=FILE_TYPE_DISK
        || !::GetFileInformationByHandle(file.h,&info) || info.nNumberOfLinks!=1
        || (info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)))
        throw std::runtime_error("file unavailable or linked");
    std::array<char,8192> buf{};
    for (;;) {
        DWORD n{};
        if (!::ReadFile(file.h,buf.data(),static_cast<DWORD>(buf.size()),&n,nullptr))
            throw std::runtime_error("file read failed");
        if (!n) break;
        text.append(buf.data(),n);
    }
    const auto id=(std::uint64_t{info.nFileIndexHigh}<<32)|info.nFileIndexLow;
    if (!id || text.size()!=((std::uint64_t{info.nFileSizeHigh}<<32)|info.nFileSizeLow))
        throw std::runtime_error("file identity or length unavailable");
    return {info.dwVolumeSerialNumber,id};
}

template<class F>
void 遍历文件原段(const std::string& text,F&& 访问) {
    std::size_t pos=text.starts_with("\xEF\xBB\xBF")?3:0;
    while (pos<text.size()) {
        const auto begin=pos;
        const auto end=std::min(text.find_first_of("\r\n",pos),text.size());
        pos=end+(end<text.size());
        if (text.find_first_not_of(" \t",begin)<end) 访问(begin,end);
    }
}

void 发表文件来源(const std::map<稳定编码,新外设消息信息>& batch,文件序号 id) {
    using K=文件键;
    基础节点组追加请求 q;
    for (const auto& [M,m]:batch) {
        auto& fields=q.新节点组.emplace_back().字段组;
        fields={{消息字段[0],件键(K::记录类型)}, {件键(K::消息),M}, {消息字段[8],m.正文材料节点}};
        if (有效(m.文件全文消息)) {
            fields.push_back({件键(K::全文),m.文件全文消息});
            fields.push_back({件键(K::区间),基础值{std::vector<std::uint64_t>{m.文件起字节,m.文件止字节}}});
        } else {
            fields.insert(fields.end(),{
                {消息字段[2],m.场景节点}, {消息字段[3],m.窗口节点},
                {消息字段[9],基础值{m.正式记录时间.纳秒}},
                {件键(K::交互者),m.文件交互者}, {件键(K::主体),m.读取主体},
                {件键(K::动作),m.读取动作}, {件键(K::定位),m.文件定位材料},
                {件键(K::身份),基础值{std::vector<std::uint64_t>{m.来源.来源序号,id[0],id[1]}}}
            });
        }
    }
    const auto r=全局基础数据集.原子追加节点组(q);
    if (r.状态==基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (r.状态!=基础节点组追加状态::已完成 || r.新节点组.size()!=batch.size())
        throw std::logic_error("file source publication failed");
}

新_外设世界树类::文件段进度 解码段进度(const 基础节点结构& s) {
    using K=文件键;
    新_外设世界树类::文件段进度 p;
    const auto get=[&](K k) {
        const auto* f=查唯一外设字段(s,件键(k));
        if (!f) return 稳定编码{};
        const auto n=std::get<稳定编码>(*f);
        if (!有效(n)) throw std::logic_error("invalid file progress reference");
        return n;
    };
    p.采用=get(K::采用);
    p.前置=get(K::前置);
    p.词条=get(K::词条);
    p.词序=get(K::词序);
    if (有效(p.词序)!=有效(p.词条) || 有效(p.词条)!=有效(p.前置)
        || s.字段组.size()!=5u+3u*有效(p.前置)+有效(p.采用))
        throw std::logic_error("invalid file paragraph progress");
    return p;
}

struct 文件调用现场 {
    新_外设世界树类& 外设;
    const 方法参数场景* 参数;
    const std::filesystem::path& 路径;
    稳定编码 自我,现实,类型,调用;
    std::uint64_t 顺序;
    新外设消息信息 消息{};
    std::exception_ptr 故障{};
    文件序号 标识{};
    std::map<稳定编码,新外设消息信息> 待登记{};
};
thread_local 文件调用现场* 当次读件=nullptr;
}

void 新_外设世界树类::恢复文件来源() {
    using K=文件键;
    const auto rows=全局基础数据集.查询字段引用节点结构(件键(K::记录类型),消息字段[0]);
    if (rows.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (rows.状态!=基础结构操作状态::已完成 || rows.来源节点组.size()!=rows.引用字段组.size())
        throw std::logic_error("file provenance index invalid");
    decltype(文件缓冲_) cache;
    decltype(文件记录_) records;
    decltype(文件标识_) ids;
    std::set<稳定编码> scenes,paths,actions;
    std::map<稳定编码,std::map<std::uint64_t,稳定编码>> segments;
    std::map<稳定编码,std::set<稳定编码>> members;
    const auto ref=[](const 基础节点结构& s,稳定编码 k) {
        const auto n=std::get<稳定编码>(取外设字段(s,k));
        if (!有效(n)) throw std::logic_error("invalid file source reference");
        return n;
    };
    const auto array=[](const 基础节点结构& s,K k)->const std::vector<std::uint64_t>& {
        return std::get<std::vector<std::uint64_t>>(std::get<基础值>(取外设字段(s,件键(k))).材料);
    };
    // 先核对全文，段落只从原全文取得身份与角色，不依赖编码的分配次序。
    for (bool line : {false,true}) for (const auto& s : rows.来源节点组) {
        if ((查唯一外设字段(s,件键(K::全文))!=nullptr)!=line) continue;
        const auto M=ref(s,件键(K::消息));
        const auto V=ref(s,消息字段[8]);
        if (ref(s,消息字段[0])!=件键(K::记录类型) || !records.emplace(M,s.节点.编码).second
            || 服务_.特征服务.获取特征(M).value().当前值!=新特征准确值{V})
            throw std::logic_error("file message source mismatch");
        auto& m=cache[M];
        m.消息节点=M;
        m.正文材料节点=V;
        m.UTF8正文=读取文本特征(M);
        if (line) {
            (void)解码段进度(s);
            m.文件全文消息=ref(s,件键(K::全文));
            const auto& full=cache.at(m.文件全文消息);
            const auto& range=array(s,K::区间);
            if (!ids.contains(m.文件全文消息) || range.size()!=2 || range[0]>=range[1]
                || range[1]>full.UTF8正文.size() || full.UTF8正文.compare(range[0],range[1]-range[0],m.UTF8正文)
                || !segments[m.文件全文消息].emplace(range[0],M).second)
                throw std::logic_error("file paragraph range mismatch");
            m.文件起字节=range[0]; m.文件止字节=range[1];
            m.来源=full.来源; m.窗口节点=full.窗口节点; m.场景节点=full.场景节点;
            m.文件交互者=full.文件交互者; m.读取主体=full.读取主体;
            m.读取动作=full.读取动作; m.文件定位材料=full.文件定位材料;
            m.正式记录时间=full.正式记录时间;
            if (!members.at(m.场景节点).erase(M)) throw std::logic_error("file paragraph not in source scene");
            continue;
        }
        const auto& source=array(s,K::身份);
        if (s.字段组.size()!=11 || source.size()!=3 || !source[0] || !source[2])
            throw std::logic_error("file identity missing");
        ids[M]={source[1],source[2]};
        m.来源.方向=新外设消息方向::文件读取;
        m.来源.来源序号=source[0];
        m.正式记录时间={新状态时间语义::实例绝对UTC,
            std::get<std::int64_t>(std::get<基础值>(取外设字段(s,消息字段[9])).材料)};
        m.场景节点=ref(s,消息字段[2]); m.窗口节点=ref(s,消息字段[3]);
        m.文件交互者=ref(s,件键(K::交互者)); m.读取主体=ref(s,件键(K::主体));
        m.读取动作=ref(s,件键(K::动作)); m.文件定位材料=ref(s,件键(K::定位));
        const auto scene=场景_.获取场景(m.场景节点).value();
        const auto action=服务_.动态服务.获取动态(m.读取动作).value();
        if (scene.父场景节点!=外设根 || !scene.特征节点组.empty() || !scene.直接子场景组.empty()
            || m.正式记录时间.纳秒<0 || !scenes.insert(m.场景节点).second
            || !paths.insert(m.文件定位材料).second || !actions.insert(m.读取动作).second
            || action.种类!=新动态种类::动作 || action.主题存在节点!=m.读取主体
            || !action.动作定义节点 || !action.动作来源节点 || action.动作目标存在节点!=m.文件交互者
            || !action.动作目标特征节点 || m.窗口节点==m.文件交互者 || m.文件交互者==m.读取主体
            || !新_语言类::严格UTF8字节串有效(m.UTF8正文))
            throw std::logic_error("file read action or scene mismatch");
        bool hasFile=false,hasWindow=false;
        auto& remaining=members[m.场景节点];
        for (const auto n : scene.直接成员存在组) {
            const auto obj=服务_.存在服务.获取存在(n).value();
            if (obj.特征节点组.size()!=1) throw std::logic_error("file member shape mismatch");
            const auto f=obj.特征节点组.front();
            if (n==m.文件交互者) {
                if (hasFile || f!=action.动作目标特征节点
                    || 服务_.特征服务.获取特征(f).value().当前值!=新特征准确值{m.文件定位材料})
                    throw std::logic_error("file locator mismatch");
                hasFile=true;
            } else if (n==m.窗口节点) {
                if (hasWindow || f!=M) throw std::logic_error("file window mismatch");
                hasWindow=true;
            } else if (!remaining.insert(f).second) throw std::logic_error("duplicate file paragraph");
        }
        if (!hasWindow || !hasFile) throw std::logic_error("file participants missing");
    }
    for (const auto& [M,id]:ids) {
        const auto& full=cache.at(M);
        auto& ranges=segments.at(M);
        if (!members.at(full.场景节点).empty()) throw std::logic_error("file paragraphs missing");
        遍历文件原段(full.UTF8正文,[&](std::size_t begin,std::size_t end) {
            if (cache.at(ranges.at(begin)).文件止字节!=end) throw std::logic_error("file range changed");
            ranges.erase(begin);
        });
        if (!ranges.empty()) throw std::logic_error("unexpected file range");
    }
    文件场景组.swap(scenes);
    文件缓冲_.swap(cache);
    文件记录_.swap(records);
    文件标识_.swap(ids);
}

新_外设世界树类::文件段进度 新_外设世界树类::读取文件段进度(稳定编码 M) const {
    std::lock_guard lock(外设互斥);
    if (!有效(文件缓冲_.at(M).文件全文消息)) throw std::logic_error("expected file paragraph");
    return 解码段进度(读取消息快照(文件记录_.at(M)).结构);
}

void 新_外设世界树类::确认文件段进度(稳定编码 M,文件段进度 p) {
    using K=文件键;
    std::lock_guard lock(外设互斥);
    if (!有效(文件缓冲_.at(M).文件全文消息)) throw std::logic_error("expected file paragraph");
    const auto row=文件记录_.at(M);
    基础节点组追加请求 q;
    q.预期联合节点组.push_back(读取消息快照(row));
    const auto prior=解码段进度(q.预期联合节点组.front().结构);
    if (有效(p.采用)) {
        if (prior.采用==p.采用) return;
        if (有效(prior.采用)) throw std::logic_error("file adoption changed");
        q.追加字段组.push_back({row,件键(K::采用),p.采用});
    } else {
        if (!有效(p.前置) || !有效(p.词序) || !有效(p.词条) || 有效(prior.采用))
            throw std::logic_error("invalid file blocking source");
        if (有效(prior.前置)) {
            if (prior.前置==p.前置 && prior.词序==p.词序 && prior.词条==p.词条) return;
            throw std::logic_error("file blocking source changed");
        }
        q.追加字段组={{row,件键(K::前置),p.前置},{row,件键(K::词序),p.词序},{row,件键(K::词条),p.词条}};
    }
    const auto r=全局基础数据集.原子追加节点组(q);
    if (r.状态==基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (r.状态!=基础节点组追加状态::已完成) throw std::logic_error("file progress publish failed");
    const auto saved=解码段进度(读取消息快照(row).结构);
    if (saved.采用!=p.采用 || (!有效(p.采用)
        && (saved.前置!=p.前置 || saved.词序!=p.词序 || saved.词条!=p.词条)))
        throw std::logic_error("file progress readback mismatch");
}


新本能函数本次条件结果对 新_本能函数集::读取文件(const 方法参数场景& s) noexcept {
    新本能函数本次条件结果对 r;
    auto& res=r.结果;
    auto* c=当次读件;
    if(!c||c->参数!=&s||s.用途()!=新方法参数场景用途::执行||s.全部角色绑定().size()!=1
        ||s.查询参数(1)->信息节点!=c->自我)return r;
    try {
        auto& port=c->外设;
        auto& env=port.服务_;
        r.条件.执行分支节点=s.执行分支节点();
        auto& role=r.条件.参数角色组.emplace_back();
        role.有序引用=s.全部角色绑定().front().有序引用;
        role.世界场景节点=s.全部角色绑定().front().世界场景节点;
        auto& msg=c->消息;
        const auto full=c->路径.u8string();
        const std::string name(full.begin(),full.end());
        const auto pathV=env.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串,name);
        if(!有效(pathV))throw std::runtime_error("file locator");
        const auto ts=当前强时间();
        文件序号 原标识{};
        {
            std::lock_guard l(外设互斥);
            for(const auto& [id,x]:port.文件缓冲_)if(!有效(x.文件全文消息) && x.文件定位材料==pathV) {
                if(x.读取主体!=c->自我||x.来源.来源序号!=c->顺序)throw std::logic_error("file identity conflict");
                msg=x;
                原标识=port.文件标识_.at(id);
                break;
            }
        }
        if (有效(msg.消息节点)) {
            std::string text;
            const auto actual=读文件原文(c->路径,text);
            const auto action=env.动态服务.获取动态(msg.读取动作).value();
            if (actual!=原标识 || text!=msg.UTF8正文 || action.动作定义节点!=s.方法节点())
                throw std::logic_error("original file identity, text or read method changed");
            res.状态=新本能函数执行状态::已按合同返回;
            return r;
        }
        {
            std::lock_guard l(外设互斥);
            // 每个文件一个来源场景。文件存在持有路径，独立窗口持有本次完整正文。
            msg.场景节点=port.场景_.建立场景(外设根).场景节点.value();
            文件场景组.insert(msg.场景节点);
            msg.文件定位材料=pathV;
            msg.读取主体=c->自我;
            msg.来源.方向=新外设消息方向::文件读取;
            msg.来源.来源序号=c->顺序;
            msg.文件交互者=port.场景_.建立成员存在(msg.场景节点,{{},{{c->类型,pathV}}},ts).存在节点.value();
        }
        const auto target=env.存在服务.获取存在(msg.文件交互者).value().特征节点组.at(0);
        res.动作阶段=新本能函数动作阶段::已进入动作;
        const auto a=env.动态服务.建立动作动态({c->自我,s.方法节点(),c->调用,msg.文件交互者,target,当前强时间()});
        if(!a.动态节点||env.场景服务.添加动态(c->现实,*a.动态节点)!=新场景操作状态::已完成)
            throw std::logic_error("file action "+std::to_string(int(a.状态)));
        res.动作动态节点=a.动态节点;
        msg.读取动作=*a.动态节点;
        c->标识=读文件原文(c->路径,msg.UTF8正文);
        if(msg.UTF8正文.find_first_not_of(" \r\n\t")==std::string::npos
            ||msg.UTF8正文.find('\0')!=std::string::npos||!新_语言类::严格UTF8字节串有效(msg.UTF8正文))
            throw std::runtime_error("invalid file text");
        msg.正文材料节点=env.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串,msg.UTF8正文);
        if(!有效(msg.正文材料节点))throw std::runtime_error("file buffer unavailable");
        msg.正式记录时间=当前强时间();
        {
            std::lock_guard l(外设互斥);
            msg.窗口节点=port.场景_.建立成员存在(msg.场景节点,{{},{{c->类型,msg.正文材料节点}}},msg.正式记录时间).存在节点.value();
            msg.消息节点=env.存在服务.获取存在(msg.窗口节点).value().特征节点组.at(0);
            // 一次读取只建一个窗口，段是带全文范围的正文材料，绝不投递网页消息。
            auto& batch=c->待登记;
            batch.emplace(msg.消息节点,msg);
            const auto& text=msg.UTF8正文;
            遍历文件原段(text,[&](std::size_t begin,std::size_t end) {
                新外设消息信息 line{};
                line.来源=msg.来源; line.窗口节点=msg.窗口节点; line.场景节点=msg.场景节点;
                line.文件交互者=msg.文件交互者; line.读取主体=msg.读取主体;
                line.读取动作=msg.读取动作; line.文件定位材料=pathV;
                line.正式记录时间=msg.正式记录时间;
                line.文件全文消息=msg.消息节点; line.文件起字节=begin; line.文件止字节=end;
                line.UTF8正文=text.substr(begin,end-begin);
                line.正文材料节点=env.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串,line.UTF8正文);
                if (!有效(line.正文材料节点)) throw std::runtime_error("file paragraph material missing");
                const auto segment=port.场景_.建立成员存在(msg.场景节点,{{},{{c->类型,line.正文材料节点}}},msg.正式记录时间);
                line.消息节点=env.存在服务.获取存在(segment.存在节点.value()).value().特征节点组.at(0);
                if (!batch.emplace(line.消息节点,std::move(line)).second) throw std::logic_error("duplicate file paragraph");
            });
            if (batch.size()==1) throw std::runtime_error("file has no content");
        }
        res.状态=新本能函数执行状态::已按合同返回;
        res.动作阶段=新本能函数动作阶段::已按函数合同返回;
        res.结果取得状态=新本能函数结果取得状态::已取得;
        res.建议观察特征节点组={msg.消息节点};
    } catch(...) {
        c->故障=std::current_exception();
        res.状态=新本能函数执行状态::内部错误;
    }
    return r;
}

新外设消息信息 新_外设世界树类::调用读取文件(新_方法类& methods,稳定编码 self,稳定编码 real,
    const std::filesystem::path& path,std::uint64_t order) {
    namespace fs=std::filesystem;
    const auto name=path.filename().wstring();
    std::wstring exe(32768,L'\0');
    const auto size=::GetModuleFileNameW(nullptr,exe.data(),static_cast<DWORD>(exe.size()));
    if(!size||size>=exe.size())throw std::runtime_error("file application directory");
    exe.resize(size);
    const auto root=fs::path(exe).parent_path()/L"初始化材料";
    if(当次读件||!order||root/name!=path||(!name.starts_with(L"数学教材_") && name!=L"自然语言教学.txt"
        && !(name.starts_with(L"学习资料_") && name.size()>std::wstring_view(L"学习资料_.txt").size()))||!name.ends_with(L".txt")
        ||name.find(L':')!=name.npos||!fs::is_regular_file(fs::symlink_status(path))
        ||(::GetFileAttributesW(root.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)
        ||(::GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_REPARSE_POINT))
        throw std::invalid_argument("unapproved file");
    const auto E=服务_.存在概念服务.读取存在根概念保护().信息.value().节点;
    特征概念定义 def;
    def.材料类型=特征概念材料物理类型::UTF8字符串;
    def.值域=特征概念全材料值域{};
    def.比较规则=特征概念比较规则::完整材料精确;
    def.聚合规则=特征概念聚合规则::不自动聚合;
    const std::string key(新本能函数登记名_读取文件);
    auto reg=methods.查询本能登记(key);
    稳定编码 F{};
    if(reg.状态==新方法操作状态::方法不存在) {
        F=服务_.特征概念服务.建立或取得特征概念(def,服务_.特征值服务);
    } else {
        if(!reg.方法节点)throw std::logic_error("file method unavailable");
        const auto known=methods.获取方法(*reg.方法节点);
        if(!known||known->登记结果组.size()!=1)throw std::logic_error("file output definition");
        F=known->登记结果组.front().特征类型概念节点;
    }
    const auto proof=服务_.特征概念服务.读取特征概念定义保护(F);
    if(!proof.信息||proof.前提已变化)throw std::logic_error("file type unavailable");
    const auto& type=proof.信息->定义;
    if(type.节点!=F||type.材料类型!=def.材料类型||type.单位!=def.单位||
        !std::holds_alternative<特征概念全材料值域>(type.值域)||
        type.比较规则!=def.比较规则||type.聚合规则!=def.聚合规则)
        throw std::logic_error("file type mismatch");
    新方法知识建立请求 q;
    q.行为=新方法行为::读取;
    q.方法头.作用存在概念组={E};
    // 唯一输入是读取者。正文是新窗口的结果，不能要求读取者提前持有正文。
    q.方法头.可能结果概念组={F};
    q.登记结果组={{0,E,F}};
    q.参数规格组.emplace_back().有序规格=新方法有序参数规格{1,新方法参数信息类型::存在,E,{},0};
    if(reg.状态==新方法操作状态::方法不存在)reg=methods.确保本能方法登记(key,q);
    // 原登记未发表且尚未创建执行场景，向开卷工作交还原状态，保留原文件次序。
    if(reg.状态==新方法操作状态::定义前提已变化 && !reg.方法节点)throw reg;
    if(!reg.方法节点)throw std::logic_error("file registration "+std::to_string(int(reg.状态)));
    const auto M=*reg.方法节点;
    const auto graph=methods.读取方法执行结构闭包({M});
    if(graph.状态!=新_方法类::执行结构读取状态::已读取||graph.完整保护组.empty()||graph.方法组.size()!=1)
        throw std::logic_error("file method closure");
    const auto& m=graph.方法组.front();
    if(m.节点!=M||m.行为!=q.行为||m.方法头!=q.方法头||m.参数规格组!=q.参数规格组
        ||m.登记结果组!=q.登记结果组||m.本能函数登记名!=新本能函数登记名_读取文件)
        throw std::logic_error("file method changed");
    std::vector<新方法参数角色绑定> bindings(1);
    bindings.front().有序引用=新方法有序参数引用{1,新方法参数信息类型::存在,self};
    const auto ctx=methods.建立参数场景(M,bindings);
    if(!ctx.参数场景)throw std::logic_error("file parameter scene");
    const auto id=methods.建立直接调用身份(M,bindings,real,外设根);
    文件调用现场 frame{*this,ctx.参数场景.get(),path,self,real,F,id.节点,order};
    struct 释放 {~释放(){当次读件=nullptr;}} done;
    当次读件=&frame;
    新_本能函数管理类::本能直接调用守卫 守卫(*ctx.参数场景,id.节点);
    auto r=methods.调用本能函数(M,*ctx.参数场景);
    if (r.状态==新方法本能调用状态::入口拒绝 && !r.本次条件结果对) {
        methods.收束直接调用身份(id.节点);
        return {};
    }
    if(frame.故障) {
        if (r.本次条件结果对 && r.本次条件结果对->结果.动作动态节点)
            methods.绑定直接调用动作(id.节点,*r.本次条件结果对->结果.动作动态节点);
        methods.收束直接调用身份(id.节点);
        std::rethrow_exception(frame.故障);
    }
    if(!r.本次条件结果对||r.本次条件结果对->结果.状态!=新本能函数执行状态::已按合同返回||
        !有效(frame.消息.消息节点))throw std::logic_error("file call failed");
    if(auto a=r.本次条件结果对->结果.动作动态节点)methods.绑定直接调用动作(id.节点,*a);
    methods.收束直接调用身份(id.节点);
    // 续读核的仍是原读取动作与原直接调用。当前核对文件身份的调用不重绑旧动作。
    const auto action=服务_.动态服务.获取动态(frame.消息.读取动作).value();
    std::vector<基础联合节点快照> 保护;
    const auto original=methods.读取直接调用身份(action.动作来源节点.value(),&保护);
    if (!original || !original->已收束 || original->方法节点!=M || original->现实场景!=real
        || original->外设场景!=外设根 || original->动作节点!=frame.消息.读取动作
        || original->参数引用组.size()!=1 || original->参数引用组.front().信息节点!=self
        || original->参数引用组.front().信息类型!=新方法参数信息类型::存在
        || original->参数引用组.front().序号!=1 || 保护.empty())
        throw std::logic_error("file direct invocation mismatch");
    if (!frame.待登记.empty()) {
        if (original->节点!=id.节点) throw std::logic_error("file invocation source changed");
        std::lock_guard lock(外设互斥);
        发表文件来源(frame.待登记,frame.标识);
        恢复文件来源();
        frame.消息=文件缓冲_.at(frame.消息.消息节点);
    }
    return frame.消息;
}

bool 新_外设世界树类::属于文件缓冲(稳定编码 M) const {
    std::lock_guard lock(外设互斥);
    return 文件缓冲_.contains(M);
}

std::vector<稳定编码> 新_外设世界树类::文件段序(稳定编码 全文) const {
    std::lock_guard lock(外设互斥);
    std::vector<稳定编码> out;
    if (有效(全文)) for (const auto& [id,m]:文件缓冲_)
        if (m.文件全文消息==全文) out.push_back(id);
    std::ranges::sort(out,{},[&](稳定编码 id){return 文件缓冲_.at(id).文件起字节;});
    return out;
}

新分界消息读取结果 新_外设世界树类::读取分界消息正文(稳定编码 节点) const {
    using 状态 = 新语言分界工程状态;
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return {状态::未初始化, {}, {}};
        if (!有效(节点)) return {状态::输入拒绝, {}, {}};
        std::vector<基础联合节点快照> 快照组;
        if(auto it=文件缓冲_.find(节点);it!=文件缓冲_.end()){
            const auto& m=it->second;
            const auto window=服务_.存在服务.获取存在(m.窗口节点).value();
            const auto file=服务_.存在服务.获取存在(m.文件交互者).value();
            const auto path=file.特征节点组.at(0);
            const auto& full=有效(m.文件全文消息)?文件缓冲_.at(m.文件全文消息):m;
            if (有效(m.文件全文消息) && (full.读取动作!=m.读取动作 || full.读取主体!=m.读取主体
                || full.文件交互者!=m.文件交互者 || full.文件定位材料!=m.文件定位材料
                || full.场景节点!=m.场景节点 || full.窗口节点!=m.窗口节点 || full.来源!=m.来源
                || m.文件起字节>=m.文件止字节 || m.文件止字节>full.UTF8正文.size()
                || full.UTF8正文.compare(m.文件起字节,m.文件止字节-m.文件起字节,m.UTF8正文)!=0))
                throw std::logic_error("file paragraph source drift");
            if(window.特征节点组.at(0)!=full.消息节点||读取文本特征(full.消息节点)!=full.UTF8正文
                ||读取文本特征(节点)!=m.UTF8正文||
                服务_.特征服务.获取特征(path).value().当前值!=新特征准确值{m.文件定位材料})
                throw std::logic_error("file source changed");
            新分界消息读取结果 out{状态::已完成,m,{}};
            for(auto n:std::set<稳定编码>{节点,m.窗口节点,m.场景节点,m.正文材料节点,m.文件交互者,
                    m.读取主体,m.读取动作,m.文件定位材料,path,full.消息节点,full.正文材料节点}){
                auto snap=读取消息快照(n);
                out.发布前提.节点组.push_back(snap.结构.节点);
                out.发布前提.字段集合组.push_back({n,std::nullopt,{},snap.结构.字段组});
            }
            return out;
        }
        auto 消息 = 读取正式消息(节点, &快照组);
        if (!消息) return {状态::未找到, {}, {}};
        if (消息->来源.方向 != 新外设消息方向::接收) return {状态::未支持, {}, {}};
        新分界消息读取结果 结果{状态::已完成, std::move(消息), {}};
        for (const auto& 快照 : 快照组) {
            const auto 节点值 = 快照.结构.节点;
            if (std::find(结果.发布前提.节点组.begin(), 结果.发布前提.节点组.end(), 节点值)
                == 结果.发布前提.节点组.end()) 结果.发布前提.节点组.push_back(节点值);
            if (节点值.编码 == 节点)
                结果.发布前提.字段集合组.push_back({节点, std::nullopt, {}, 快照.结构.字段组});
        }
        if (结果.发布前提.字段集合组.size() != 1
            || 结果.发布前提.字段集合组.front().字段组.size()
                != 10 + static_cast<std::size_t>(结果.消息->回应消息节点.has_value())
                    + static_cast<std::size_t>(结果.消息->接纳会话绑定人.has_value())
                    + static_cast<std::size_t>(结果.消息->本窗身份自述语言定义.has_value()))
            throw std::logic_error("boundary message final projection missing");
        return 结果;
    } catch (const std::bad_alloc&) {
        return {状态::资源失败, {}, {}};
    } catch (const std::length_error&) {
        return {状态::资源失败, {}, {}};
    } catch (const std::exception& 异常) {
        wchar_t 原因[160]{};
        (void)swprintf_s(原因, L"正式接收消息窄投影读取失败；M=%llu。",
            static_cast<unsigned long long>(节点.值));
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取分界消息正文",
            原因, 异常.what());
    } catch (...) {
        wchar_t 原因[160]{};
        (void)swprintf_s(原因, L"正式接收消息窄投影发生未知工程异常；M=%llu。",
            static_cast<unsigned long long>(节点.值));
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取分界消息正文",
            原因);
    }
}

std::optional<新外设消息信息> 新_外设世界树类::查找消息(const 新外设消息来源键& 来源) const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根) || !来源.来源序号 || 来源.公开宿主会话.empty() || 来源.对话框标识.empty())
            return std::nullopt;
        if (来源.方向 != 新外设消息方向::接收 && 来源.方向 != 新外设消息方向::发送
            && 来源.方向 != 新外设消息方向::输出)
            throw std::runtime_error("peripheral message query direction invalid");
        return 按来源查找消息(来源);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查找外设消息", L"来源索引读取失败，不作为未找到处理。");
    }
}

std::vector<新外设消息信息> 新_外设世界树类::读取窗口消息_已加锁(
    const 新外设对话框来源& 来源, 新外设消息方向 方向) const {
    const auto& 定位 = 来源.定位;
    const auto 特征 = 方向 == 新外设消息方向::接收 ? 定位.接收消息特征 : 定位.发送消息特征;
    if (!特征) throw std::runtime_error("peripheral message feature not initialized");
    std::vector<新外设消息信息> 结果;
    for (const auto 成员 : 读取消息成员(*特征)) {
        auto 消息 = 读取正式消息(成员);
        if (!消息 || 消息->窗口节点 != 定位.窗口节点 || 消息->场景节点 != 定位.场景节点
            || 消息->来源.方向 != 方向 || 消息->来源.公开宿主会话 != 来源.公开宿主会话
            || 消息->来源.对话框标识 != 来源.对话框标识)
            throw std::runtime_error("peripheral message collection crosses source");
        结果.push_back(std::move(*消息));
    }
    return 结果;
}

std::vector<新外设消息信息> 新_外设世界树类::读取当前消息(
    稳定编码 窗口, 新外设消息方向 方向) const noexcept {
    try {
        const auto 来源 = 读取对话框来源(窗口);
        if (!来源) throw std::runtime_error("peripheral message query window missing");
        std::lock_guard 锁(外设互斥);
        const auto 定位 = 读取窗口定位(来源->定位.场景节点);
        if (定位 != 来源->定位 || (方向 != 新外设消息方向::接收 && 方向 != 新外设消息方向::发送))
            throw std::runtime_error("peripheral message query location/direction invalid");
        return 读取窗口消息_已加锁(*来源, 方向);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取当前外设消息", L"当前集合不完整，不返回部分或伪空集合。");
    }
}

新外设事实状态 新_外设世界树类::移除当前消息引用(
    稳定编码 窗口, 新外设消息方向 方向, 稳定编码 消息节点, const 新状态强时间& 时间) noexcept {
    try {
        const auto 来源 = 读取对话框来源(窗口);
        if (!来源) return 新外设事实状态::未找到;
        std::lock_guard 锁(外设互斥);
        const auto 定位 = 读取窗口定位(来源->定位.场景节点);
        if (定位 != 来源->定位 || (方向 != 新外设消息方向::接收 && 方向 != 新外设消息方向::发送)
            || 时间.语义 != 新状态时间语义::实例绝对UTC || 时间.纳秒 < 0)
            return 新外设事实状态::入口拒绝;
        const auto 特征节点 = 方向 == 新外设消息方向::接收 ? 定位.接收消息特征 : 定位.发送消息特征;
        if (!特征节点) throw std::runtime_error("peripheral message remove feature missing");
        auto 成员 = 读取消息成员(*特征节点);
        const auto 位置 = std::find(成员.begin(), 成员.end(), 消息节点);
        if (位置 == 成员.end()) return 新外设事实状态::无变化;
        const auto 消息 = 读取正式消息(消息节点);
        if (!消息 || 消息->窗口节点 != 窗口 || 消息->来源.方向 != 方向)
            throw std::runtime_error("peripheral message removal source mismatch");
        const auto 前 = 读取最近特征状态(定位.场景节点, 窗口, *特征节点);
        const auto 特征 = 服务_.特征服务.获取特征(*特征节点);
        if (!前 || !前->固定准确值 || !特征 || 特征->当前值 != 前->固定准确值
            || 时间.纳秒 <= 前->强时间.纳秒)
            throw std::runtime_error("peripheral message removal predecessor invalid");
        成员.erase(位置);
        std::vector<std::uint64_t> 编码组;
        for (const auto 编码 : 成员) 编码组.push_back(编码.值);
        const auto 材料 = 服务_.特征值服务.保存或取得特征值(材料物理类型::U64数组, 编码组);
        if (!有效(材料)) throw std::runtime_error("peripheral message removal material failed");
        基础节点组追加请求 请求;
        请求.预期联合节点组.push_back(读取消息快照(材料));
        请求.预期联合节点组.push_back(读取消息快照(消息根));
        const auto 保护字段 = 服务_.特征概念服务.消息集合成员保护字段();
        const auto 材料快照 = 请求.预期联合节点组.front();
        for (const auto 编码 : 成员) {
            const auto 已保护 = std::any_of(材料快照.结构.字段组.begin(), 材料快照.结构.字段组.end(),
                [&](const auto& 字段) { return 字段.字段节点 == 保护字段 && 字段.内容 == 基础字段内容{编码}; });
            if (!已保护) 请求.追加字段组.push_back({材料, 保护字段, 编码});
        }
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 != 基础节点组追加状态::已完成 || !封存.片段)
            throw std::runtime_error("peripheral message removal protection seal failed");
        auto 准备 = 服务_.特征服务.准备顶层引用集合更新(*特征节点, 材料);
        if (准备.状态 != 新特征I64准备状态::已准备 || !准备.准备)
            throw std::runtime_error("peripheral message removal preparation failed");
        const auto 提交 = 服务_.特征服务.提交顶层引用集合更新(*准备.准备, {*封存.片段});
        if (提交.状态 != 基础节点组追加状态::已完成) {
            服务_.特征服务.取消顶层引用集合更新(*准备.准备);
            throw std::runtime_error("peripheral message removal commit failed");
        }
        if (提交.附加片段回执组.size() != 1 || !提交.附加片段回执组[0].对应片段(*封存.片段))
            throw std::runtime_error("peripheral message removal protection receipt invalid");
        const auto 结果 = 服务_.特征服务.完成顶层引用集合更新(*准备.准备);
        完成消息集合变化(定位, *特征节点, 材料, 结果, 前, 时间);
        if (读取消息成员(*特征节点) != 成员 || !读取正式消息(消息节点))
            throw std::runtime_error("peripheral message removal readback failed");
        服务_.特征服务.结束顶层引用集合更新(*准备.准备);
        return 新外设事实状态::已完成;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"移除当前外设消息引用", L"引用更新失败，保留消息本体及历史。");
    }
}

namespace {
稳定编码 读取输出队列材料节点(
    const 新_特征类& 特征服务, const 新外设对话框定位& 定位) {
    if (!定位.输出队列特征)
        throw std::runtime_error("peripheral output queue location invalid");
    const auto 特征 = 特征服务.获取特征(*定位.输出队列特征);
    const auto* 材料节点 = 特征 && 特征->当前值
        ? std::get_if<稳定编码>(&*特征->当前值) : nullptr;
    if (!材料节点 || !有效(*材料节点))
        throw std::runtime_error("peripheral output queue current material unavailable");
    return *材料节点;
}
}

std::vector<新外设消息信息> 新_外设世界树类::读取输出队列成员(
    const 新外设对话框定位& 定位) const {
    if (!定位.输出队列特征 || 读取窗口定位(定位.场景节点) != 定位)
        throw std::runtime_error("peripheral output queue location invalid");
    return 读取输出队列材料成员(定位, 读取输出队列材料节点(服务_.特征服务, 定位));
}

std::vector<新外设消息信息> 新_外设世界树类::读取输出队列材料成员(
    const 新外设对话框定位& 定位, 稳定编码 材料节点) const {
    const auto 材料 = 服务_.特征值服务.获取特征值(材料节点);
    const auto* 编码组 = 材料 ? std::get_if<std::vector<std::uint64_t>>(&材料->材料) : nullptr;
    if (!编码组 || 材料->物理类型 != 材料物理类型::U64数组)
        throw std::runtime_error("peripheral output queue current material invalid");
    const auto 场景 = 场景_.获取场景(定位.场景节点);
    if (!场景) throw std::runtime_error("peripheral output queue scene unavailable");
    const auto 会话 = 读取文本特征(读取类型特征(场景->特征节点组, 类型[0]));
    const auto 页面 = 读取文本特征(读取类型特征(场景->特征节点组, 类型[1]));
    const auto 保护字段 = 服务_.特征概念服务.消息集合成员保护字段();
    if (!有效(保护字段)) throw std::runtime_error("peripheral message protection key unavailable");
    const auto 材料快照 = 读取消息快照(材料节点);
    std::set<std::uint64_t> 去重;
    std::vector<新外设消息信息> 结果;
    结果.reserve(编码组->size());
    for (const auto 编码 : *编码组) {
        if (!编码 || !去重.insert(编码).second)
            throw std::runtime_error("peripheral output queue member invalid or repeated");
        const auto 消息 = 读取正式消息(稳定编码{编码});
        if (!消息 || 消息->来源.方向 != 新外设消息方向::输出
            || 消息->场景节点 != 定位.场景节点 || 消息->窗口节点 != 定位.窗口节点
            || 消息->来源.公开宿主会话 != 会话 || 消息->来源.对话框标识 != 页面)
            throw std::runtime_error("peripheral output queue member crosses source");
        const auto 保护数 = std::count_if(材料快照.结构.字段组.begin(),
            材料快照.结构.字段组.end(), [&](const auto& 字段) {
                return 字段.字段节点 == 保护字段
                    && 字段.内容 == 基础字段内容{消息->消息节点};
            });
        if (保护数 != 1)
            throw std::runtime_error("peripheral output queue member lacks unique protection");
        结果.push_back(*消息);
    }
    return 结果;
}

新_外设世界树类::特征变化读回 新_外设世界树类::更新输出队列(const 新外设对话框定位& 定位,
    const std::vector<新外设消息信息>& 消息组, std::optional<稳定编码> 来源动作) {
    if (!定位.输出队列特征) throw std::runtime_error("peripheral output queue feature missing");
    const auto 场景 = 场景_.获取场景(定位.场景节点);
    if (!场景 || 读取窗口定位(定位.场景节点) != 定位)
        throw std::runtime_error("peripheral output queue location changed");
    const auto 会话 = 读取文本特征(读取类型特征(场景->特征节点组, 类型[0]));
    const auto 页面 = 读取文本特征(读取类型特征(场景->特征节点组, 类型[1]));
    std::vector<std::uint64_t> 编码组;
    编码组.reserve(消息组.size());
    std::set<稳定编码> 去重;
    for (const auto& 消息 : 消息组) {
        if (!有效(消息.消息节点) || !去重.insert(消息.消息节点).second)
            throw std::runtime_error("peripheral output queue member repeated");
        const auto 正式 = 读取正式消息(消息.消息节点);
        if (!正式 || 正式->来源 != 消息.来源 || 正式->UTF8正文 != 消息.UTF8正文
            || 正式->来源.方向 != 新外设消息方向::输出
            || 正式->场景节点 != 定位.场景节点 || 正式->窗口节点 != 定位.窗口节点
            || 正式->来源.公开宿主会话 != 会话 || 正式->来源.对话框标识 != 页面)
            throw std::runtime_error("peripheral output queue member source invalid");
        编码组.push_back(消息.消息节点.值);
    }
    const auto 材料节点 = 服务_.特征值服务.保存或取得特征值(
        材料物理类型::U64数组, 编码组);
    if (!有效(材料节点)) throw std::runtime_error("peripheral output queue material unavailable");
    const auto 保护字段 = 服务_.特征概念服务.消息集合成员保护字段();
    if (!有效(保护字段)) throw std::runtime_error("peripheral message protection key unavailable");
    const auto 快照 = 读取消息快照(材料节点);
    基础节点组追加请求 保护请求;
    保护请求.预期联合节点组.push_back(快照);
    for (const auto& 消息 : 消息组) {
        const auto 数量 = std::count_if(快照.结构.字段组.begin(), 快照.结构.字段组.end(),
            [&](const auto& 字段) {
                return 字段.字段节点 == 保护字段
                    && 字段.内容 == 基础字段内容{消息.消息节点};
            });
        if (数量 > 1) throw std::runtime_error("peripheral output queue protection duplicated");
        if (!数量) 保护请求.追加字段组.push_back({材料节点, 保护字段, 消息.消息节点});
    }
    if (!保护请求.追加字段组.empty()) {
        const auto 发布 = 全局基础数据集.原子追加节点组(保护请求);
        if (发布.状态 != 基础节点组追加状态::已完成)
            throw std::runtime_error("peripheral output queue member protection failed; status="
                + std::to_string(static_cast<unsigned>(发布.状态)));
    }
    const auto 时间 = 当前强时间();
    const auto change=更新窗口特征并形成动态(定位, *定位.输出队列特征,
            新特征准确值{材料节点}, 时间,来源动作);
    if (!更新完成(change))
        throw std::runtime_error("peripheral output queue update failed");
    const auto 读回 = 读取输出队列成员(定位);
    if (读回.size() != 消息组.size()
        || !std::equal(读回.begin(), 读回.end(), 消息组.begin(),
            [](const auto& 左, const auto& 右) { return 左.消息节点 == 右.消息节点; }))
        throw std::runtime_error("peripheral output queue readback mismatch");
    return change;
}

新外设消息信息 新_外设世界树类::建立输出消息(const 新外设对话框定位& 定位,
    const 新外设消息来源键& 来源, std::string_view 正文, std::optional<稳定编码> 关联问题,
    std::optional<稳定编码> 表达需求, const 新外设输出提交请求* 答复) {
    const auto 正文材料 = 服务_.特征值服务.保存或取得特征值(
        材料物理类型::UTF8字符串, std::string(正文));
    const auto 裸节点 = 全局基础数据集.新建节点();
    if (!有效(正文材料) || !有效(裸节点))
        throw std::runtime_error("peripheral output message allocation failed");
    const auto 场景 = 场景_.获取场景(定位.场景节点);
    if (!场景) throw std::runtime_error("peripheral output message scene unavailable");
    if (读取文本特征(读取类型特征(场景->特征节点组, 类型[0])) != 来源.公开宿主会话
        || 读取文本特征(读取类型特征(场景->特征节点组, 类型[1])) != 来源.对话框标识)
        throw std::runtime_error("peripheral output source identity changed");
    基础节点组追加请求 请求;
    std::set<稳定编码> 已保护;
    const auto 加入预期 = [&](稳定编码 节点) {
        if (已保护.insert(节点).second)
            请求.预期联合节点组.push_back(读取消息快照(节点));
    };
    for (const auto 节点 : {消息根, 裸节点, 定位.场景节点, 定位.窗口节点, 正文材料})
        加入预期(节点);
    for (const auto 身份特征 : 场景->特征节点组) {
        加入预期(身份特征);
        const auto 信息 = 服务_.特征服务.获取特征(身份特征);
        const auto* 当前材料 = 信息 && 信息->当前值
            ? std::get_if<稳定编码>(&*信息->当前值) : nullptr;
        if (当前材料) 加入预期(*当前材料);
    }
    if (关联问题) 加入预期(*关联问题);
    if (表达需求) 加入预期(*表达需求);
    if (答复) for (const auto& 快照 : 答复->答复读据) {
        const auto ID=快照.结构.节点.编码;
        if (已保护.insert(ID).second) 请求.预期联合节点组.push_back(快照);
        else {
            const auto 现=std::ranges::find_if(请求.预期联合节点组,[&](const auto& p){
                return p.结构.节点.编码==ID;
            });
            if (现==请求.预期联合节点组.end() || !消息快照相同(*现,快照))
                throw 新外设输出队列状态::目标不符;
        }
    }
    const auto& 裸 = 请求.预期联合节点组[1];
    if (!裸.结构.字段组.empty() || !裸.入向字段组.empty()
        || !裸.入向外部关系组.empty() || !裸.出向外部关系组.empty())
        throw std::runtime_error("peripheral private output message unexpectedly visible");
    const auto 时间 = 当前强时间();
    const std::array<基础组内字段内容, 10> 值{消息字段[11], 消息根,
        定位.场景节点, 定位.窗口节点,
        基础值{基础原始值{来源.公开宿主会话}},
        基础值{基础原始值{来源.对话框标识}},
        基础值{基础原始值{std::int64_t{3}}},
        基础值{基础原始值{std::vector<std::uint64_t>{来源.来源序号}}}, 正文材料,
        基础值{基础原始值{时间.纳秒}}};
    for (std::size_t 序号 = 0; 序号 < 值.size(); ++序号)
        请求.追加字段组.push_back({裸节点, 消息字段[序号], 值[序号]});
    if (关联问题) 请求.追加字段组.push_back({裸节点, 消息字段[输出关联问题字段], *关联问题});
    if (表达需求) 请求.追加字段组.push_back({裸节点, 消息字段[输出表达需求字段], *表达需求});
    if (答复) {
        请求.追加字段组.push_back({裸节点,消息字段[输出答复原消息字段],*答复->答复原消息});
        请求.追加字段组.push_back({裸节点,消息字段[输出答复正式表达字段],*答复->答复正式表达});
    }
    请求.追加字段组.push_back({消息根, 消息字段[10], 裸节点});
    const auto 发布 = 全局基础数据集.原子追加节点组(请求);
    if ((关联问题 || 表达需求 || 答复) && 发布.状态 == 基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (答复 && (发布.状态==基础节点组追加状态::预期不符 || 发布.状态==基础节点组追加状态::节点不存在))
        throw 新外设输出队列状态::目标不符;
    if (发布.状态 != 基础节点组追加状态::已完成)
        throw std::runtime_error("peripheral output message publication failed; status="
            + std::to_string(static_cast<unsigned>(发布.状态)));
    const auto 消息 = 读取正式消息(裸节点);
    if (!消息 || 消息->来源 != 来源 || 消息->场景节点 != 定位.场景节点
        || 消息->窗口节点 != 定位.窗口节点 || 消息->UTF8正文 != 正文 || 消息->关联问题 != 关联问题
        || 消息->表达需求 != 表达需求 || 消息->窗口收件时间
        || 消息->答复原消息 != (答复 ? 答复->答复原消息 : std::nullopt)
        || 消息->答复正式表达 != (答复 ? 答复->答复正式表达 : std::nullopt))
        throw std::runtime_error("peripheral output message readback failed");
    return *消息;
}

新外设输出队列结果 新_外设世界树类::输出入列(
    const 新外设输出入列请求& 请求) noexcept {
    if (!请求.提交序号 || 请求.UTF8正文.empty())
        return {新外设输出队列状态::目标不符, {}};
    try {
        if (!新_语言类::严格UTF8字节串有效(请求.UTF8正文))
            return {新外设输出队列状态::目标不符, {}};
        std::unique_lock 锁(外设互斥);
        auto 结果 = 输出入列_已加锁(请求);
        锁.unlock();
        if (结果.状态 == 新外设输出队列状态::已入列) 投递交互变化(新外设通知类型::输出队列变化, 请求.定位);
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"外设输出入列",
            L"正式消息或输出队列发布失败，保留已发生事实，不伪称发送或重试。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"外设输出入列",
            L"正式消息或输出队列发布失败，保留已发生事实，不伪称发送或重试。");
    }
}

新外设输出队列结果 新_外设世界树类::提交输出(
    const 新外设输出提交请求& 请求) noexcept {
    const bool 回答=请求.答复原消息.has_value();
    if (回答!=请求.答复正式表达.has_value() || (!回答 && !请求.答复读据.empty()) ||
        (回答 && (!有效(*请求.答复原消息) || !有效(*请求.答复正式表达) ||
            *请求.答复原消息==*请求.答复正式表达 || 请求.答复读据.empty() ||
            请求.关联问题 || 请求.表达需求 || 请求.来源动作 || 请求.来源动作窗口副本)))
        return {新外设输出队列状态::目标不符, {}};
    if (请求.UTF8正文.empty() || (请求.关联问题 && !有效(*请求.关联问题))
        || (请求.表达需求 && (!有效(*请求.表达需求) || 请求.来源动作 || 请求.来源动作窗口副本)))
        return {新外设输出队列状态::目标不符, {}};
    const wchar_t* 阶段 = L"正式输出输入、依赖及窗口定位核验失败；保留已发生事实，不重试。";
    try {
        if (!新_语言类::严格UTF8字节串有效(请求.UTF8正文))
            return {新外设输出队列状态::目标不符, {}};
        std::unique_lock 锁(外设互斥);
        if (!有效(外设根) || !有效(消息根))
            return {新外设输出队列状态::未初始化, {}};
        if (!本次窗口.contains(请求.定位.窗口节点) || !场景_.是场景节点(请求.定位.场景节点))
            return {新外设输出队列状态::来源不存在, {}};
        if (读取窗口定位(请求.定位.场景节点) != 请求.定位
            || !请求.定位.输出队列特征)
            return {新外设输出队列状态::目标不符, {}};
        阶段 = L"正式输出动作来源核验失败；保留已发生事实，不重试。";
        if (请求.来源动作) {
            const auto a=服务_.动态服务.获取动态(*请求.来源动作);
            const bool 直接作用窗口 = a && a->动作目标存在节点==请求.定位.窗口节点
                && a->动作目标特征节点==请求.定位.输出队列特征;
            bool 作用对应副本 = false;
            if (a && 请求.来源动作窗口副本 && a->动作目标存在节点==请求.来源动作窗口副本 && a->动作目标特征节点) {
                const auto 副本 = 服务_.存在服务.获取存在(*请求.来源动作窗口副本);
                作用对应副本 = 副本 && std::count(副本->特征节点组.begin(), 副本->特征节点组.end(), *a->动作目标特征节点) == 1;
            }
            if (!a || a->种类!=新动态种类::动作 || (!直接作用窗口 && !作用对应副本))
                throw std::runtime_error("peripheral output source action does not match queue target");
        }
        阶段 = L"正式输出的场景、会话及页面来源读取失败；保留已发生事实，不重试。";
        const auto 场景 = 场景_.获取场景(请求.定位.场景节点);
        if (!场景) throw std::runtime_error("peripheral output scene unavailable");
        const auto 会话 = 读取文本特征(读取类型特征(场景->特征节点组, 类型[0]));
        const auto 页面 = 读取文本特征(读取类型特征(场景->特征节点组, 类型[1]));
        if (回答) {
            const auto 原=读取正式消息(*请求.答复原消息);
            const auto 保含=[&](稳定编码 ID) {
                return std::ranges::count_if(请求.答复读据,[&](const auto& p) {
                    return p.结构.节点.编码==ID;
                })==1;
            };
            if (!原 || 原->来源.方向!=新外设消息方向::接收 ||
                原->场景节点!=请求.定位.场景节点 || 原->窗口节点!=请求.定位.窗口节点 ||
                原->来源.公开宿主会话!=会话 || 原->来源.对话框标识!=页面 ||
                !保含(*请求.答复原消息) || !保含(*请求.答复正式表达))
                return {新外设输出队列状态::目标不符, {}};
        }
        // 消息本体保留来源身份；已领取、取消或清空的记录仍占用序号。
        // 高水位只从正式记录重建，与入列共用外设锁，不维护第二计数权威。
        std::uint64_t 最大序号 = 0;
        std::set<std::uint64_t> 已有序号;
        std::optional<新外设消息信息> 同题输出;
        阶段 = L"正式输出既有消息身份与来源序号扫描失败；保留已发生事实，不重试。";
        const auto 根 = 读取消息快照(消息根);
        if (核验外设消息根字段(根, 消息根, 消息字段[10]) != 基础结构操作状态::已完成)
            throw std::runtime_error("peripheral message root corrupt");
        for (const auto& 字段 : 根.结构.字段组) {
            if (字段.字段节点 == 消息根) continue;
            const auto 消息 = 读取正式消息(std::get<稳定编码>(字段.内容));
            if (!消息) throw std::runtime_error("peripheral message root holds invalid message");
            if ((请求.关联问题 && 消息->关联问题 == 请求.关联问题)
                || (请求.表达需求 && 消息->表达需求 == 请求.表达需求)
                || (回答 && 消息->答复原消息 == 请求.答复原消息)) {
                if (同题输出 || 消息->场景节点 != 请求.定位.场景节点
                    || 消息->窗口节点 != 请求.定位.窗口节点 || 消息->UTF8正文 != 请求.UTF8正文
                    || 消息->关联问题 != 请求.关联问题 || 消息->表达需求 != 请求.表达需求
                    || 消息->答复原消息 != 请求.答复原消息 || 消息->答复正式表达 != 请求.答复正式表达)
                    return {新外设输出队列状态::目标不符, {}};
                同题输出 = *消息;
            }
            if (消息->来源.方向 != 新外设消息方向::输出
                || 消息->来源.公开宿主会话 != 会话 || 消息->来源.对话框标识 != 页面)
                continue;
            if (消息->场景节点 != 请求.定位.场景节点 || 消息->窗口节点 != 请求.定位.窗口节点
                || !已有序号.insert(消息->来源.来源序号).second)
                throw std::runtime_error("peripheral output source identity conflicts");
            最大序号 = (std::max)(最大序号, 消息->来源.来源序号);
        }
        阶段 = L"正式输出来源序号发布前复核失败；保留已发生事实，不重试。";
        if (!消息快照相同(根, 读取消息快照(消息根)))
            throw std::runtime_error("peripheral message index changed while allocating output source");
        if (同题输出) {
            const auto 是否包含 = [&](const 新特征准确值& 值) {
                const auto* 材料 = std::get_if<稳定编码>(&值);
                if (!材料 || !有效(*材料)) throw std::runtime_error("question queue material invalid");
                const auto 成员 = 读取输出队列材料成员(请求.定位, *材料);
                return std::any_of(成员.begin(), 成员.end(), [&](const auto& 项) {
                    return 项.消息节点 == 同题输出->消息节点;
                });
            };
            const auto 特征 = 服务_.特征服务.获取特征(*请求.定位.输出队列特征);
            if (!特征 || !特征->当前值) throw std::runtime_error("question queue feature unavailable");
            if (是否包含(*特征->当前值) || std::any_of(特征->历史不同值.begin(), 特征->历史不同值.end(), 是否包含))
                return {新外设输出队列状态::已复用, std::move(同题输出)};
            auto 成员 = 读取输出队列成员(请求.定位);
            成员.push_back(*同题输出);
            const auto 更新 = 更新输出队列(请求.定位, 成员, 请求.来源动作);
            锁.unlock();
            投递交互变化(新外设通知类型::输出队列变化, 请求.定位);
            return {新外设输出队列状态::已入列, std::move(同题输出), 更新.状态节点, 更新.动态节点};
        }
        if (最大序号 == (std::numeric_limits<std::uint64_t>::max)())
            throw std::runtime_error("peripheral output source sequence exhausted");
        阶段 = L"正式输出消息建立、队列更新或状态动态读回失败；保留已发生事实，不重试。";
        if (回答) {
            using S=基础节点组追加状态;
            const std::vector<基础联合节点快照> 读据(请求.答复读据.begin(),请求.答复读据.end());
            const auto 核=全局基础数据集.核验联合节点预期(读据);
            if (核!=S::已完成) return {核==S::资源失败 ? 新外设输出队列状态::资源失败 :
                新外设输出队列状态::目标不符,{}};
        }
        auto 结果 = 输出入列_已加锁({请求.定位, 最大序号 + 1, 请求.UTF8正文},请求.来源动作,请求.关联问题,
            请求.表达需求,回答 ? &请求 : nullptr);
        锁.unlock();
        if (结果.状态 == 新外设输出队列状态::已入列) 投递交互变化(新外设通知类型::输出队列变化, 请求.定位);
        return 结果;
    } catch (新外设输出队列状态 状态) {
        return {状态,{}};
    } catch (const std::bad_alloc&) {
        if (请求.关联问题 || 请求.表达需求 || 回答) return {新外设输出队列状态::资源失败, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段);
    } catch (const std::length_error&) {
        if (请求.关联问题 || 请求.表达需求 || 回答) return {新外设输出队列状态::资源失败, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段);
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段, 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段);
    }
}

新外设输出队列结果 新_外设世界树类::输出入列_已加锁(
    const 新外设输出入列请求& 请求, std::optional<稳定编码> 来源动作, std::optional<稳定编码> 关联问题,
    std::optional<稳定编码> 表达需求, const 新外设输出提交请求* 答复) {
    // 两个公开入口均已核验正文并持有外设互斥，此处不得再次获取同锁。
    if (!有效(外设根) || !有效(消息根))
        return {新外设输出队列状态::未初始化, {}};
    if (!本次窗口.contains(请求.定位.窗口节点) || !场景_.是场景节点(请求.定位.场景节点))
        return {新外设输出队列状态::来源不存在, {}};
    if (读取窗口定位(请求.定位.场景节点) != 请求.定位
        || !请求.定位.输出队列特征)
        return {新外设输出队列状态::目标不符, {}};
    const auto 场景 = 场景_.获取场景(请求.定位.场景节点);
    if (!场景) throw std::runtime_error("peripheral output scene unavailable");
    const 新外设消息来源键 来源{
        读取文本特征(读取类型特征(场景->特征节点组, 类型[0])),
        读取文本特征(读取类型特征(场景->特征节点组, 类型[1])),
        新外设消息方向::输出, 请求.提交序号};
    auto 成员 = 读取输出队列成员(请求.定位);
    if (auto 旧 = 按来源查找消息(来源)) {
        if (旧->场景节点 != 请求.定位.场景节点
            || 旧->窗口节点 != 请求.定位.窗口节点
            || 旧->UTF8正文 != 请求.UTF8正文 || 旧->关联问题 != 关联问题 || 旧->表达需求 != 表达需求
            || 旧->答复原消息 != (答复 ? 答复->答复原消息 : std::nullopt)
            || 旧->答复正式表达 != (答复 ? 答复->答复正式表达 : std::nullopt))
            return {新外设输出队列状态::目标不符, {}};
        const auto 在列 = std::find_if(成员.begin(), 成员.end(),
            [&](const auto& 项) { return 项.消息节点 == 旧->消息节点; });
        return {在列 == 成员.end() ? 新外设输出队列状态::不在队列
            : 新外设输出队列状态::已复用, std::move(*旧)};
    }
    auto 消息 = 建立输出消息(请求.定位, 来源, 请求.UTF8正文, 关联问题, 表达需求,答复);
    成员.push_back(消息);
    const auto change=更新输出队列(请求.定位, 成员,来源动作);
    return {新外设输出队列状态::已入列, std::move(消息),change.状态节点,change.动态节点};
}

新外设事实状态 新_外设世界树类::确认输出窗口收件(const 新外设对话框定位& 定位,
    稳定编码 输出节点,std::uint64_t 提交序号,std::string_view 正文,const 新状态强时间& 时间) noexcept {
    using S=新外设事实状态;
    if (!有效(输出节点) || !提交序号 || 时间.语义!=新状态时间语义::实例绝对UTC
        || 时间.纳秒<=0 || 正文.empty()) return S::入口拒绝;
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return S::未初始化;
        if (!本次窗口.contains(定位.窗口节点)) return S::入口拒绝;
        const auto 输出=读取正式消息(输出节点);
        if (!输出 || 输出->来源.方向!=新外设消息方向::输出 || (!输出->表达需求 && !输出->答复原消息)
            || 输出->来源.来源序号!=提交序号 || 输出->场景节点!=定位.场景节点
            || 输出->窗口节点!=定位.窗口节点 || 输出->UTF8正文!=正文) return S::入口拒绝;
        auto 发送来源=输出->来源;
        发送来源.方向=新外设消息方向::发送;
        const auto 发送=按来源查找消息(发送来源);
        if (!发送 || 发送->对应输出消息节点!=输出节点 || 发送->UTF8正文!=正文
            || 发送->场景节点!=定位.场景节点 || 发送->窗口节点!=定位.窗口节点
            || 时间.纳秒<发送->正式记录时间.纳秒) return S::入口拒绝;
        if (输出->窗口收件时间) return S::无变化;
        基础节点组追加请求 请求;
        请求.预期联合节点组={读取消息快照(输出节点),读取消息快照(发送->消息节点)};
        请求.追加字段组.push_back({输出节点,消息字段[输出窗口收件时间字段],基础值{时间.纳秒}});
        const auto 发表=全局基础数据集.原子追加节点组(请求);
        using P=基础节点组追加状态;
        if (发表.状态==P::预期不符) return S::未就绪;
        if (发表.状态==P::资源失败) return S::资源失败;
        const auto 读回=读取正式消息(输出节点);
        if (发表.状态!=P::已完成 || !读回 || 读回->窗口收件时间!=时间)
            throw std::runtime_error("peripheral receipt publication incomplete");
        return S::已完成;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认网页输出收件",L"本次输出及反馈读回异常。",异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认网页输出收件",L"本次输出及反馈读回异常。");
    }
}

新外设输出队列结果 新_外设世界树类::领取输出队首(
    const 新外设对话框定位& 定位) noexcept {
    try {
        std::unique_lock 锁(外设互斥);
        if (!有效(外设根)) return {新外设输出队列状态::未初始化, {}};
        if (!本次窗口.contains(定位.窗口节点) || !场景_.是场景节点(定位.场景节点))
            return {新外设输出队列状态::来源不存在, {}};
        const auto 当前 = 读取窗口定位(定位.场景节点);
        if (当前 != 定位)
            return {新外设输出队列状态::目标不符, {}};
        // 同一把外设锁内复用刚核过的定位，非空出列仍由更新输出队列重新核对。
        const auto 材料节点 = 读取输出队列材料节点(服务_.特征服务, 当前);
        auto 成员 = 读取输出队列材料成员(当前, 材料节点);
        if (成员.empty()) return {新外设输出队列状态::队列为空, {}};
        auto 消息 = std::move(成员.front());
        成员.erase(成员.begin());
        更新输出队列(定位, 成员);
        锁.unlock();
        投递交互变化(新外设通知类型::输出队列变化, 定位);
        return {新外设输出队列状态::已领取, std::move(消息)};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"领取外设输出队首",
            L"正式输出队列出列或读回失败，保留已发生事实，不伪称空队列。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"领取外设输出队首",
            L"正式输出队列出列或读回失败，保留已发生事实，不伪称空队列。");
    }
}

新外设输出队列结果 新_外设世界树类::移除待发输出(
    const 新外设对话框定位& 定位, std::uint64_t 提交序号) noexcept {
    if (!提交序号) return {新外设输出队列状态::目标不符, {}};
    try {
        std::unique_lock 锁(外设互斥);
        if (!有效(外设根)) return {新外设输出队列状态::未初始化, {}};
        if (!本次窗口.contains(定位.窗口节点) || !场景_.是场景节点(定位.场景节点))
            return {新外设输出队列状态::来源不存在, {}};
        if (读取窗口定位(定位.场景节点) != 定位)
            return {新外设输出队列状态::目标不符, {}};
        const auto 场景 = 场景_.获取场景(定位.场景节点);
        if (!场景) throw std::runtime_error("peripheral output scene unavailable");
        const 新外设消息来源键 来源{
            读取文本特征(读取类型特征(场景->特征节点组, 类型[0])),
            读取文本特征(读取类型特征(场景->特征节点组, 类型[1])),
            新外设消息方向::输出, 提交序号};
        auto 消息 = 按来源查找消息(来源);
        if (!消息) return {新外设输出队列状态::来源不存在, {}};
        if (消息->场景节点 != 定位.场景节点 || 消息->窗口节点 != 定位.窗口节点)
            throw std::runtime_error("peripheral output source location conflict");
        auto 成员 = 读取输出队列成员(定位);
        const auto 位置 = std::find_if(成员.begin(), 成员.end(),
            [&](const auto& 项) { return 项.消息节点 == 消息->消息节点; });
        if (位置 == 成员.end())
            return {新外设输出队列状态::不在队列, std::move(消息)};
        成员.erase(位置);
        更新输出队列(定位, 成员);
        锁.unlock();
        投递交互变化(新外设通知类型::输出队列变化, 定位);
        return {新外设输出队列状态::已移除, std::move(消息)};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"移除待发外设输出",
            L"正式输出队列取消或读回失败，保留已发生事实。");
    }
}

新外设输出队列结果 新_外设世界树类::清空待发输出(
    const 新外设对话框定位& 定位) noexcept {
    try {
        std::unique_lock 锁(外设互斥);
        if (!有效(外设根)) return {新外设输出队列状态::未初始化, {}};
        if (!本次窗口.contains(定位.窗口节点) || !场景_.是场景节点(定位.场景节点))
            return {新外设输出队列状态::来源不存在, {}};
        if (读取窗口定位(定位.场景节点) != 定位)
            return {新外设输出队列状态::目标不符, {}};
        const auto 成员 = 读取输出队列成员(定位);
        if (!成员.empty()) {
            更新输出队列(定位, {});
            锁.unlock();
            投递交互变化(新外设通知类型::输出队列变化, 定位);
        }
        return {新外设输出队列状态::已清空, {}};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"清空待发外设输出",
            L"正式输出队列清空或读回失败，保留已发生事实。");
    }
}

新外设输出队列读取结果 新_外设世界树类::读取输出队列(
    const 新外设对话框定位& 定位) const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return {新外设输出队列状态::未初始化, {}, {}};
        if (!场景_.是场景节点(定位.场景节点))
            return {新外设输出队列状态::来源不存在, {}, {}};
        if (读取窗口定位(定位.场景节点) != 定位)
            return {新外设输出队列状态::目标不符, {}, {}};
        return {新外设输出队列状态::已读取, 定位.输出队列特征,
            读取输出队列成员(定位)};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取外设输出队列",
            L"有序队列材料损坏，不返回部分或伪空队列。");
    }
}
namespace {
using 词典记录状态 = 新词典记录操作状态;
using 词典提交状态 = 基础节点组追加状态;
[[noreturn]] void 词典接收故障(const wchar_t* why) noexcept {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"词典场景接收", why);
}
词典提交状态 词典特征准备结局(新特征I64准备状态 s) {
    switch (s) {
    case 新特征I64准备状态::资源失败: return 词典提交状态::资源失败;
    case 新特征I64准备状态::预期已变化:
    case 新特征I64准备状态::特征不存在: return 词典提交状态::预期不符;
    case 新特征I64准备状态::联合更新占用:
        std::this_thread::yield(); return 词典提交状态::预期不符;
    default: 词典接收故障(L"接收消息F准备遇到非正常变化故障");
    }
}

class 真实词典接收准备 final : public 新词典接收参与准备 {
public:
    真实词典接收准备(新世界事实服务引用 s, 新_场景类& scene, 稳定编码 C,
        新词典接收准备投影 v, std::optional<新特征准确值> old,
        新特征状态构造绑定 stateBinding, 新场景状态参与绑定 sceneBinding,
        新消息集合保持材料 retention)
        : 服务(s), 场景(scene), 场景节点(C), 投影(v), 原当前值(std::move(old)),
          状态绑定(std::move(stateBinding)), 场景绑定(std::move(sceneBinding)), 保持(std::move(retention)) {}
    ~真实词典接收准备() override { 取消未发表准备(); }
    新词典接收准备投影 读取接收投影() const override { return 投影; }
    新词典接收提交结果 提交接收(新消息待发表凭据&& pending,
        新状态结果引用参与接口& participant) noexcept override {
        try {
            if (已使用 || 已结束) 词典接收故障(L"同一词典接收准备不得重复提交");
            已使用 = true;
            // 凭据必须尚未被F消费；保持请求与新S同一片段，不单独发表。
            auto extra = 服务.特征概念服务.构造消息集合成员保持(std::move(保持), pending);
            if (投影.前状态) {
                auto count = 服务.状态服务.准备引用计数参与({{*投影.前状态, 1}});
                if (count.状态 == 新状态操作状态::状态不存在) return {词典提交状态::预期不符, {}, {}};
                if (count.状态 == 新状态操作状态::资源失败) return {词典提交状态::资源失败, {}, {}};
                if (count.状态 != 新状态操作状态::已完成 || !count.准备)
                    词典接收故障(L"接收前态保持准备不合法");
                前态保持 = std::move(count.准备);
            }
            auto f = 服务.特征服务.准备顶层消息集合更新(投影.接收特征, 投影.新消息集合值, std::move(pending));
            if (f.状态 != 新特征I64准备状态::已准备) return {词典特征准备结局(f.状态), {}, {}};
            if (!f.准备) 词典接收故障(L"接收F准备成功但缺少句柄");
            特征准备 = std::move(f.准备);
            if (服务.特征服务.读取准备原当前值(*特征准备) != 原当前值)
                return {词典提交状态::预期不符, {}, {}};
            const auto candidate = 服务.特征服务.读取准备当前值候选(*特征准备);
            auto state = 服务.状态服务.准备特征状态(状态绑定, candidate, 场景节点, 投影.本轮状态时间, std::move(extra));
            服务.状态服务.合并结果引用(state, participant);
            const auto sealed = 场景.封存场景状态挂接(场景绑定, std::move(state));
            if (sealed.封存.状态 != 词典提交状态::已完成) return {sealed.封存.状态, {}, {}};
            if (!sealed.封存.片段) 词典接收故障(L"接收状态共同封存缺片段");
            std::vector<基础封存追加片段> fragments{*sealed.封存.片段};
            if (前态保持) fragments.push_back(服务.状态服务.封存计数参与(*前态保持));
            auto published = 服务.特征服务.提交顶层引用集合更新(*特征准备, fragments);
            if (published.状态 != 词典提交状态::已完成) return {published.状态, {}, {}};
            if (published.附加片段回执组.size() != fragments.size()) 词典接收故障(L"词典接收缺共同回执");
            const auto& receipt = published.附加片段回执组.front();
            if (!receipt.对应片段(fragments.front()) || sealed.状态槽 >= receipt.新节点组().size())
                词典接收故障(L"词典接收回执未覆盖确切S/B片段");
            const auto newState = receipt.新节点组()[sealed.状态槽];
            // F已登记自身及R/M必需片段成功；此处先无抛登记B及前S，再做任何收尾。
            participant.登记共同发表回执(receipt);
            if (前态保持) 服务.状态服务.登记计数发表(*前态保持, published.附加片段回执组[1]);
            已发表 = true;
            const auto completed = 服务.特征服务.完成顶层引用集合更新(*特征准备);
            if (completed.状态 != 新特征写入状态::已完成 || !completed.当前值已改变)
                词典接收故障(L"已发表词典接收F收尾失败，保留事实");
            服务.特征服务.结束顶层引用集合更新(*特征准备);
            if (前态保持) 服务.状态服务.完成计数参与(*前态保持);
            已结束 = true;
            // 所有owner准备已结束，才投递实际状态变化。
            投递外设事实变化({newState});
            return {词典提交状态::已完成, std::move(published.附加片段回执组), newState};
        } catch (词典提交状态 s) { return {s, {}, {}}; }
        catch (const std::bad_alloc&) {
            if (已发表) 词典接收故障(L"词典接收已发表后的资源故障，保留事实");
            return {词典提交状态::资源失败, {}, {}};
        } catch (const std::length_error&) {
            if (已发表) 词典接收故障(L"词典接收已发表后的容量故障，保留事实");
            return {词典提交状态::资源失败, {}, {}};
        } catch (...) { 词典接收故障(L"词典接收共同发表工程异常"); }
    }
    void 取消未发表准备() noexcept override {
        if (已结束 || 已发表) return;
        if (特征准备) 服务.特征服务.取消顶层引用集合更新(*特征准备);
        if (前态保持) 服务.状态服务.取消计数参与(*前态保持);
        已结束 = true;
    }
private:
    新世界事实服务引用 服务;
    新_场景类& 场景;
    稳定编码 场景节点;
    新词典接收准备投影 投影;
    std::optional<新特征准确值> 原当前值;
    新特征状态构造绑定 状态绑定;
    新场景状态参与绑定 场景绑定;
    新消息集合保持材料 保持;
    std::optional<新状态计数准备> 前态保持;
    std::optional<新特征引用集合更新准备> 特征准备;
    bool 已使用 = false, 已发表 = false, 已结束 = false;
};

class 真实词典接收提供者 final : public 新词典接收场景提供接口 {
public:
    真实词典接收提供者(新世界事实服务引用 s, 新_场景类& scene, 稳定编码 ft)
        : 服务(s), 场景(scene), 接收FT(ft) {}
    新词典接收准备结果 准备接收(稳定编码 C, const std::vector<稳定编码>& messages) noexcept override {
        using S = 词典记录状态;
        try {
            if (!有效(C) || messages.empty()) return {S::输入拒绝, {}};
            std::set<稳定编码> batch;
            for (const auto m : messages) if (!有效(m) || !batch.insert(m).second) return {S::输入拒绝, {}};
            for (;;) {
                // 先捕获C依据，再读取C中的F/状态；其后任何组织变化均由L1零发表处理。
                const auto sceneBinding = 场景.取得场景状态参与绑定(C);
                const auto currentScene = 场景.获取场景(C);
                if (!currentScene) return {S::未找到, {}};
                std::optional<稳定编码> F;
                bool refresh = false;
                for (const auto f : currentScene->特征节点组) {
                    const auto type = 服务.特征服务.读取当前特征类型(f);
                    if (type.状态 == 新特征类型读取状态::特征不存在) { refresh = true; break; }
                    if (type.状态 == 新特征类型读取状态::资源失败) return {S::资源失败, {}};
                    if (type.状态 != 新特征类型读取状态::已读取 || !type.特征类型根) return {S::未装配, {}};
                    if (*type.特征类型根 == 接收FT) {
                        if (F) 词典接收故障(L"词典场景存在重复接收消息F");
                        F = f;
                    }
                }
                if (refresh) continue;
                if (!F) return {S::未装配, {}};
                const auto feature = 服务.特征服务.获取特征(*F);
                if (!feature) continue;
                std::vector<std::uint64_t> members;
                if (feature->当前值) {
                    const auto* V = std::get_if<稳定编码>(&*feature->当前值);
                    if (!V) 词典接收故障(L"接收消息当前值不是集合材料");
                    const auto value = 服务.特征值服务.获取特征值(*V);
                    if (!value) {
                        const auto latest = 服务.特征服务.获取特征(*F);
                        if (!latest || latest->当前值 != feature->当前值) continue;
                        词典接收故障(L"当前接收F仍引用不存在的集合材料");
                    }
                    const auto* ids = std::get_if<std::vector<std::uint64_t>>(&value->材料);
                    if (!ids || value->物理类型 != 材料物理类型::U64数组)
                        词典接收故障(L"接收消息集合物理类型不合法");
                    members = *ids;
                }
                for (const auto m : messages) members.push_back(m.值);
                std::sort(members.begin(), members.end());
                members.erase(std::unique(members.begin(), members.end()), members.end());
                const auto V = 服务.特征值服务.保存或取得特征值(材料物理类型::U64数组, members);
                if (!有效(V)) return {S::资源失败, {}};
                auto retention = 服务.特征概念服务.读取消息集合保持材料(V, 服务.特征值服务);
                if (retention.状态 == 特征概念规则状态::值不存在) {
                    const auto latest = 服务.特征服务.获取特征(*F);
                    if (!latest || latest->当前值 != feature->当前值) continue;
                    词典接收故障(L"最新集合仍包含不存在的接收消息或私有身份");
                }
                if (retention.状态 == 特征概念规则状态::资源失败) return {S::资源失败, {}};
                if (retention.状态 == 特征概念规则状态::读取接口未装配) return {S::未装配, {}};
                if (retention.状态 != 特征概念规则状态::已完成 || !retention.材料)
                    词典接收故障(L"接收集合保持材料不合法");
                std::optional<新状态信息> before;
                for (const auto id : currentScene->状态节点组) {
                    const auto state = 服务.状态服务.获取状态(id);
                    if (!state) { refresh = true; break; }
                    if (state->被描述存在节点 != C || state->来源实例特征节点 != *F
                        || state->固定准确值 != feature->当前值) continue;
                    if (state->强时间.语义 != 新状态时间语义::实例绝对UTC)
                        词典接收故障(L"真实词典场景含非绝对时间接收状态");
                    if (!before || state->强时间.纳秒 > before->强时间.纳秒) before = state;
                    else if (state->强时间.纳秒 == before->强时间.纳秒 && state->节点 != before->节点)
                        词典接收故障(L"接收F最新前态时间无法唯一确定");
                }
                if (refresh) continue;
                新词典接收准备投影 projection{*F, V, before ? std::optional<稳定编码>{before->节点} : std::nullopt, 当前强时间()};
                const auto stateBinding = 服务.状态服务.取得特征状态构造绑定();
                return {S::已完成, std::make_unique<真实词典接收准备>(服务, 场景, C, projection,
                    feature->当前值, stateBinding, sceneBinding, std::move(*retention.材料))};
            }
        } catch (词典提交状态 s) {
            if (s == 词典提交状态::节点不存在) return {S::未找到, {}};
            if (s == 词典提交状态::资源失败) return {S::资源失败, {}};
            词典接收故障(L"接收场景准备技术结局无法解释");
        } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
        catch (const std::length_error&) { return {S::资源失败, {}}; }
        catch (...) { 词典接收故障(L"准备词典场景接收发生工程异常"); }
    }

    新词典接收提交结果 续接变化(稳定编码 C, 新词典处理阶段参与接口& participant) noexcept override {
        try {
            const auto info = participant.读取本轮处理材料();
            if (info.阶段 == 新词典接收处理阶段::接收已发表) {
                if (!info.后状态) 词典接收故障(L"已接收B没有后状态");
                const auto after = 服务.状态服务.获取状态(*info.后状态);
                if (!after || after->被描述存在节点 != C) 词典接收故障(L"B保持的后态缺失或主体不符");
                if (!info.前状态) return 收束(participant, info, 新词典接收处理阶段::无需动态, 新词条动态记录原因::无前态);
                const auto before = 服务.状态服务.获取状态(*info.前状态);
                if (!before || before->被描述存在节点 != C || before->来源实例特征节点 != after->来源实例特征节点)
                    词典接收故障(L"B保持的前后状态不属于同一接收F");
                if (before->固定准确值 == after->固定准确值)
                    return 收束(participant, info, 新词典接收处理阶段::无需动态, 新词条动态记录原因::无值变化);
                if (before->强时间.语义 != 新状态时间语义::实例绝对UTC || after->强时间.语义 != 新状态时间语义::实例绝对UTC)
                    词典接收故障(L"真实接收两态时间语义不符");
                if (after->强时间.纳秒 <= before->强时间.纳秒)
                    return 收束(participant, info, 新词典接收处理阶段::无需动态, 新词条动态记录原因::时间不递增);
                const std::vector<稳定编码> states{*info.前状态, *info.后状态};
                std::optional<稳定编码> D;
                for (const auto id : 服务.动态服务.按状态查询动态(*info.后状态)) {
                    const auto dynamic = 服务.动态服务.获取动态(id);
                    if (!dynamic) return {词典提交状态::预期不符, {}, {}};
                    if (dynamic->种类 != 新动态种类::原子 || dynamic->主题存在节点 != C || dynamic->状态节点组 != states) continue;
                    if (D) 词典接收故障(L"同一词典接收状态对存在多个原子动态");
                    D = id;
                }
                if (!D) {
                    const auto made = 服务.动态服务.建立原子动态(C, *info.前状态, *info.后状态);
                    if (made.状态 == 新动态操作状态::资源失败) return {词典提交状态::资源失败, {}, {}};
                    if (made.状态 != 新动态操作状态::已完成 || !made.动态节点)
                        词典接收故障(L"词典接收两态动态建立失败，保留B");
                    D = made.动态节点;
                }
                auto count = 服务.动态服务.准备引用计数参与({{*D, 1}});
                if (count.状态 == 新动态操作状态::动态不存在) return {词典提交状态::预期不符, {}, {}};
                if (count.状态 == 新动态操作状态::资源失败) return {词典提交状态::资源失败, {}, {}};
                if (count.状态 != 新动态操作状态::已完成 || !count.准备) 词典接收故障(L"B动态保持准备失败");
                const auto dPart = 服务.动态服务.封存计数参与(*count.准备);
                const auto bPart = participant.构造动态已建立(*D);
                auto done = 全局基础数据集.原子追加封存片段组({dPart, bPart});
                if (done.状态 != 词典提交状态::已完成) {
                    服务.动态服务.取消计数参与(*count.准备);
                    return {done.状态, {}, {}};
                }
                if (done.片段回执组.size() != 2) 词典接收故障(L"动态阶段缺共同回执");
                participant.登记共同发表回执(done.片段回执组[1]);
                服务.动态服务.登记计数发表(*count.准备, done.片段回执组[0]);
                服务.动态服务.完成计数参与(*count.准备);
                return {词典提交状态::已完成, std::move(done.片段回执组), {}};
            }
            if (info.阶段 != 新词典接收处理阶段::动态已建立 || !info.动态)
                词典接收故障(L"词典变化续接收到非在途阶段");
            // 已挂场景的Δ保留，零发表再次到来只复用同Δ，不回滚或另造。
            const auto attached = 场景.添加动态(C, *info.动态);
            if (attached == 新场景操作状态::资源失败) return {词典提交状态::资源失败, {}, {}};
            if (attached != 新场景操作状态::已完成 && attached != 新场景操作状态::无变化)
                词典接收故障(L"接收动态场景挂接失败，保留B及动态");
            return 收束(participant, info, 新词典接收处理阶段::场景已挂接, {});
        } catch (词典提交状态 s) { return {s, {}, {}}; }
        catch (词典记录状态 s) {
            if (s == 词典记录状态::资源失败) return {词典提交状态::资源失败, {}, {}};
            词典接收故障(L"接收阶段参与者返回非法技术状态");
        } catch (const std::bad_alloc&) { return {词典提交状态::资源失败, {}, {}}; }
        catch (const std::length_error&) { return {词典提交状态::资源失败, {}, {}}; }
        catch (...) { 词典接收故障(L"词典变化续接工程异常，保留已发表事实"); }
    }
private:
    新词典接收提交结果 收束(新词典处理阶段参与接口& participant,
        const 新词典接收处理信息& info, 新词典接收处理阶段 stage,
        std::optional<新词条动态记录原因> reason) {
        std::optional<新动态计数准备> dynamicCount;
        if (info.动态) {
            auto count = 服务.动态服务.准备引用计数参与({{*info.动态, -1}});
            if (count.状态 == 新动态操作状态::资源失败) return {词典提交状态::资源失败, {}, {}};
            if (count.状态 != 新动态操作状态::已完成 || !count.准备) 词典接收故障(L"收束动态保持准备失败");
            dynamicCount = std::move(count.准备);
        }
        std::vector<新引用计数变化> states;
        if (info.前状态) states.push_back({*info.前状态, -1});
        if (info.后状态) states.push_back({*info.后状态, -1});
        std::optional<新状态计数准备> stateCount;
        if (!states.empty()) {
            auto count = 服务.状态服务.准备引用计数参与(states);
            if (count.状态 == 新状态操作状态::资源失败) return {词典提交状态::资源失败, {}, {}};
            if (count.状态 != 新状态操作状态::已完成 || !count.准备) 词典接收故障(L"收束状态保持准备失败");
            stateCount = std::move(count.准备);
        }
        std::vector<基础封存追加片段> parts;
        if (dynamicCount) parts.push_back(服务.动态服务.封存计数参与(*dynamicCount));
        if (stateCount) parts.push_back(服务.状态服务.封存计数参与(*stateCount));
        parts.push_back(participant.构造处理收束(stage, reason));
        auto done = 全局基础数据集.原子追加封存片段组(parts);
        if (done.状态 != 词典提交状态::已完成) {
            if (stateCount) 服务.状态服务.取消计数参与(*stateCount);
            if (dynamicCount) 服务.动态服务.取消计数参与(*dynamicCount);
            return {done.状态, {}, {}};
        }
        if (done.片段回执组.size() != parts.size()) 词典接收故障(L"收束缺共同回执");
        participant.登记共同发表回执(done.片段回执组.back());
        std::size_t i = 0;
        if (dynamicCount) 服务.动态服务.登记计数发表(*dynamicCount, done.片段回执组[i++]);
        if (stateCount) 服务.状态服务.登记计数发表(*stateCount, done.片段回执组[i]);
        if (stateCount) 服务.状态服务.完成计数参与(*stateCount);
        if (dynamicCount) 服务.动态服务.完成计数参与(*dynamicCount);
        return {词典提交状态::已完成, std::move(done.片段回执组), {}};
    }
    新世界事实服务引用 服务;
    新_场景类& 场景;
    稳定编码 接收FT;
};
} // namespace

std::shared_ptr<新词典接收场景提供接口> 新_外设世界树类::创建词典接收场景提供者() {
    const auto type = 获取接收消息特征类型();
    if (!type) throw std::logic_error("dictionary receiver requires initialized peripheral world");
    return std::make_shared<真实词典接收提供者>(服务_, 场景_, *type);
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
重构_外设窗口结果 新_外设世界树类::核交网页窗口(const 重构_存在类& 存在,const 重构_组成服务& 服务,
    重构_特征值类& 值,const std::string& 会话,const std::string& 键,const 重构_外设窗口结果* 原) noexcept {
    return 定键内部::受理<重构_外设窗口结果>([&](重构_外设窗口结果& 回){
        const std::array 来源{会话,键};
        if(!原){回=重构_世界树引用组合::建立外设窗口(存在,服务,值,来源);return;}
        if(!原->信息 || 原->信息->来源!=来源){回.状态=重构_结构结论::引用冲突;return;}
        auto 查=重构_世界树引用组合::按场景读取外设窗口(存在,服务,值,原->信息->场景);
        if(!查.信息){回=std::move(查);return;}
        if(查.信息->来源!=来源 || 查.信息->窗口!=原->信息->窗口 || 查.信息->本窗对端!=原->信息->本窗对端){
            回.状态=重构_结构结论::引用冲突;return;
        }
        for(std::size_t i=0;i<查.信息->特征.size();++i)
            if(查.信息->特征[i].值史.当前.特征.编码!=原->信息->特征[i].值史.当前.特征.编码){
                回.状态=重构_结构结论::引用冲突;return;
            }
        回=std::move(查);
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
重构_窗口消息结果 新_外设世界树类::核交窗口传输(const 重构_窗口消息类& 消息,
    const 重构_存在类& 存在,const 重构_组成服务& 服务,重构_特征值类& 值,const 重构_加工服务& 动服,
    const 重构_外设窗口& 页,const 重构_传输凭据& 入) noexcept {
    return 定键内部::受理<重构_窗口消息结果>([&](重构_窗口消息结果& 回){
        if(入.时间<=0 || 入.正文.empty() || !新_语言类::严格UTF8字节串有效(入.正文)){
            回.状态=重构_结构结论::输入非法;return;
        }
        回=重构_世界树引用组合::签发(消息,存在,服务,值,动服,页,入);
        if(回.信息)回.已核阶段=入.阶段;
    });
}
}

namespace 海中鱼巣 {
重构_交互确认结果 新_外设世界树类::核交本窗确认(const 重构_窗口消息类& 消息,const 重构_存在类& 存在,
    const 重构_组成服务& 服务,const 重构_特征值类& 值,const 重构_外设窗口& 页,bool 提交) noexcept {
    return 定键内部::受理<重构_交互确认结果>([&](重构_交互确认结果& 回){
        std::optional<std::int64_t> 时;
        if(提交)时=当前强时间().纳秒;
        回=重构_世界树引用组合::办理交互确认(消息,存在,服务,值,页,时);
    });
}
}
