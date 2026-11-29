#include "新_外设世界树类.h"
#include "../核心/容错检查.h"
#include "../核心/基础数据集.持久运行包.h"
#include "../领域/世界挂接.全局根.h"
#include "../领域/数据服务.外设词典记录类.h"
#include "../领域/新_特征值.恢复.h"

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
std::array<稳定编码, 17> 消息字段{};
稳定编码 消息根{};
enum class 交互确认键 : std::size_t { 窗口确认, 场景, 窗口, 会话, 对话框, 时间, 数量 };
std::array<稳定编码, static_cast<std::size_t>(交互确认键::数量)> 交互确认字段{};
稳定编码 确认字段(交互确认键 键) { return 交互确认字段[static_cast<std::size_t>(键)]; }
const 新_特征值类* 消息值服务 = nullptr;
std::mutex 外设互斥;

constexpr std::array<std::string_view, 24> 外设消息结构标记{
    "HY-Ego/7241/peripheral-message-0/v1",
    "HY-Ego/7241/peripheral-message-1/v1",
    "HY-Ego/7241/peripheral-message-2/v1",
    "HY-Ego/7241/peripheral-message-3/v1",
    "HY-Ego/7241/peripheral-message-4/v1",
    "HY-Ego/7241/peripheral-message-5/v1",
    "HY-Ego/7241/peripheral-message-6/v1",
    "HY-Ego/7241/peripheral-message-7/v1",
    "HY-Ego/7241/peripheral-message-8/v1",
    "HY-Ego/7241/peripheral-message-9/v1",
    "HY-Ego/7241/peripheral-message-10/v1",
    "HY-Ego/7241/peripheral-message-11/v1",
    "HY-Ego/7241/peripheral-message-12/v1",
    "HY-Ego/7241/peripheral-message-13/v1",
    "HY-Ego/7241/peripheral-message-14/v1",
    "HY-Ego/7241/peripheral-message-15/v1",
    "HY-Ego/7241/peripheral-message-16/v1",
    "HY-Ego/6120/peripheral-confirm-0/v1",
    "HY-Ego/6120/peripheral-confirm-1/v1",
    "HY-Ego/6120/peripheral-confirm-2/v1",
    "HY-Ego/6120/peripheral-confirm-3/v1",
    "HY-Ego/6120/peripheral-confirm-4/v1",
    "HY-Ego/6120/peripheral-confirm-5/v1",
    "HY-Ego/7241/peripheral-message-root/v1"
};
static_assert(外设消息结构标记.size() == 消息字段.size() + 交互确认字段.size() + 1);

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
外设窗口角色 读取窗口角色(std::span<const 新持久外设特征头> 特征组,
    const std::array<稳定编码, 7>& 分类) {
    if (std::ranges::any_of(特征组, [&](const auto& 项) { return 项.类型根 == 分类.front(); }))
        return 外设窗口角色::窗口;
    if (std::ranges::any_of(特征组, [&](const auto& 项) {
            return std::ranges::find(分类, 项.类型根) != 分类.end();
        })) return 外设窗口角色::不完整;
    return 外设窗口角色::对端;
}

std::optional<新外设对话框定位> 解码窗口特征定位(稳定编码 场景, 稳定编码 窗口,
    std::span<const 新持久外设特征头> 特征组, const std::array<稳定编码, 7>& 分类) {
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

新外设事实状态 外设持久读取失败(基础持久状态 状态) noexcept {
    switch (状态) {
    case 基础持久状态::资源失败: return 新外设事实状态::资源失败;
    case 基础持久状态::前提已变化: return 新外设事实状态::未就绪;
    case 基础持久状态::入口拒绝: return 新外设事实状态::未初始化;
    default: return 新外设事实状态::结构不一致;
    }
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

// 调用者持外设互斥。使用已经初始化的结构身份。
std::array<稳定编码, 外设消息结构标记.size()> 读取当前外设消息结构编码已加锁() {
    std::array<稳定编码, 外设消息结构标记.size()> 编码{};
    const auto 确认起点 = std::copy(消息字段.begin(), 消息字段.end(), 编码.begin());
    const auto 根位置 = std::copy(交互确认字段.begin(), 交互确认字段.end(), 确认起点);
    *根位置 = 消息根;
    return 编码;
}

// 诊断责任：向上送出资源错误，结构错误返回原状态供调用者收束。
基础结构操作状态 核验外设消息根字段(
    const 基础联合节点快照& 快照, 稳定编码 根, 稳定编码 成员键, bool 要求自键,
    std::set<稳定编码>* 成员结果 = nullptr) {
    using S = 基础结构操作状态;
    if (!有效(根) || !有效(成员键) || 根 == 成员键 || 快照.结构.节点.编码 != 根)
        return S::内部不一致;
    bool 已见自键 = false;
    std::set<稳定编码> 已见成员;
    for (const auto& 字段 : 快照.结构.字段组) {
        if (字段.所属节点 != 根) return S::内部不一致;
        if (字段.字段节点 == 根) {
            const auto* 值 = std::get_if<基础值>(&字段.内容);
            const auto* 标记 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
            if (已见自键 || !标记 || *标记 != 外设消息结构标记.back()) return S::内部不一致;
            已见自键 = true;
        } else {
            const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
            if (字段.字段节点 != 成员键 || !节点 || !有效(*节点) || !已见成员.insert(*节点).second)
                return S::内部不一致;
        }
    }
    if (要求自键 && !已见自键) return S::节点不存在;
    if (成员结果) *成员结果 = std::move(已见成员);
    return S::已完成;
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
    if (消息.字段组.size() != 10 + static_cast<std::size_t>(回应 != nullptr)
            + static_cast<std::size_t>(对应输出 != nullptr) + static_cast<std::size_t>(问题 != nullptr)
            + static_cast<std::size_t>(绑定人 != nullptr) + static_cast<std::size_t>(身份自述 != nullptr)
        || ((回应 || 绑定人 || 身份自述) && 结果.来源.方向 != 新外设消息方向::接收)
        || (对应输出 && 结果.来源.方向 != 新外设消息方向::发送)
        || (问题 && 结果.来源.方向 != 新外设消息方向::输出))
        throw std::runtime_error("peripheral reply field shape invalid");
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
    std::vector<基础联合节点快照>* 保护) {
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
    const auto 根 = 读取消息快照(登记根, 数据);
    std::size_t 持有数 = 0;
    for (const auto& 字段 : 根.结构.字段组)
        if (字段.字段节点 == 字段键[10] && 字段.内容 == 基础字段内容{节点}) ++持有数;
    if (持有数 != 1) throw std::runtime_error("peripheral message source ownership corrupt");
    auto 结果 = 解码外设消息(消息.结构, 字段键, 登记根, std::forward<正文读取>(读取正文));
    // 入口读取仅定位不可变端点；全部保护来自一次L1联合读取，不能把正常的
    // 其它消息追加导致的根变化当作消息损坏，也不跨批拼接保护快照。
    const auto 批 = 数据.查询节点组完整结构(
        {节点, 登记根, 结果.场景节点, 结果.窗口节点, 结果.正文材料节点});
    if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 5)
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

std::vector<基础联合节点读取项> 读取外设候选节点组(const 基础持久运行包& 会话,
    const 基础持久追加候选& 候选, const std::vector<稳定编码>& 节点组, std::optional<稳定编码> 可缺节点 = {}) {
    auto [状态, 结果] = 会话.读取候选节点组(候选, 节点组);
    if (状态 == 基础持久状态::资源失败) throw std::bad_alloc{};
    if (状态 != 基础持久状态::已读取 || 结果.状态 != 基础结构操作状态::已完成
        || 结果.节点组.size() != 节点组.size()) throw std::logic_error("peripheral candidate snapshot unavailable");
    for (const auto& 项 : 结果.节点组) {
        if (!项.快照 && 项.查询节点 == 可缺节点) continue;
        if (!项.快照 || 项.快照->结构.节点.编码 != 项.查询节点)
            throw std::logic_error("peripheral candidate snapshot missing node");
    }
    return std::move(结果.节点组);
}

const 基础联合节点快照& 取外设候选快照(const std::vector<基础联合节点读取项>& 节点组, 稳定编码 节点) {
    const auto 项 = std::ranges::find(节点组, 节点, &基础联合节点读取项::查询节点);
    if (项 == 节点组.end() || !项->快照) throw std::logic_error("peripheral candidate snapshot identity mismatch");
    return *项->快照;
}

std::vector<基础字段关系> 读取外设候选挂接(const 基础持久运行包& 会话,
    const 基础持久追加候选& 候选, 稳定编码 目标, 稳定编码 键) {
    auto [状态, 字段] = 会话.读取候选目标字段(候选, 目标, 键);
    if (状态 == 基础持久状态::资源失败) throw std::bad_alloc{};
    if (状态 != 基础持久状态::已读取) throw std::logic_error("peripheral candidate attachment unavailable");
    return 字段;
}

std::optional<新特征值信息> 解码外设候选正文(const 基础节点结构& 结构, const 新特征值快照解码结构& 键) {
    if (结构.字段组.size() != 3) throw std::logic_error("peripheral candidate body shape invalid");
    auto 值 = 新_特征值类::解码特征值快照(结构, 键);
    if (值.状态 != 新特征值快照解码状态::已解码 || !值.信息 || 值.信息->节点 != 结构.节点.编码
        || 值.信息->物理类型 != 材料物理类型::UTF8字符串)
        throw std::logic_error("peripheral candidate body value invalid");
    return std::move(值.信息);
}

bool 合法候选接收输入(const 新外设对话框定位& 定位, const 新外设消息来源键& 来源,
    const std::string& 正文, const 新状态强时间& 时间,
    std::optional<稳定编码> 回应输出, std::optional<稳定编码> 接纳会话绑定人) noexcept {
    return 有效(定位.场景节点) && 有效(定位.窗口节点) && !来源.公开宿主会话.empty()
        && !来源.对话框标识.empty() && !正文.empty() && 来源.方向 == 新外设消息方向::接收 && 来源.来源序号
        && 时间.语义 == 新状态时间语义::实例绝对UTC && 时间.纳秒 >= 0 && !回应输出 && !接纳会话绑定人
        && 新_语言类::严格UTF8字节串有效(来源.公开宿主会话) && 新_语言类::严格UTF8字节串有效(来源.对话框标识)
        && 新_语言类::严格UTF8字节串有效(正文);
}

基础节点结构 读取外设基线节点(const 基础数据集& 数据, 稳定编码 节点) {
    auto 状态 = 数据.查询完整节点结构(节点);
    using B = 基础结构操作状态;
    if (状态.状态 == B::资源失败) throw std::bad_alloc{};
    if (状态.状态 != B::已完成 || !状态.结构 || 状态.结构->节点.编码 != 节点)
        throw std::logic_error("peripheral original snapshot unavailable");
    return std::move(*状态.结构);
}

using 外设候选值引用 = std::variant<稳定编码, 基础候选节点凭据>;

std::pair<新外设候选接收状态, std::optional<外设候选值引用>> 取得候选入站原始值(
    const 基础持久运行包& 会话, 基础持久追加候选& 候选, const 新候选原始值准备结果& 准备,
    std::optional<新候选保持节点来源>* 来源 = nullptr) {
    using S = 新外设候选接收状态;
    using V = 新候选原始值准备状态;
    using A = 基础节点组追加状态;
    switch (准备.状态) {
    case V::前提已变化: return {S::前提已变化, {}};
    case V::未绑定: return {S::未绑定, {}};
    case V::资源失败: return {S::资源失败, {}};
    case V::复用基线: {
        const auto* 基线 = std::get_if<新候选原始值基线引用>(&准备.载荷);
        if (!基线 || !有效(基线->节点身份.编码)) return {S::结构不一致, {}};
        return {S::已读取, 外设候选值引用{基线->节点身份.编码}};
    }
    case V::已封存新值: {
        const auto* 新值 = std::get_if<新候选原始值新建材料>(&准备.载荷);
        if (!新值 || 新值->局部槽 != 0) return {S::结构不一致, {}};
        const auto 追加 = 会话.追加候选阶段(候选, std::span{&新值->片段, 1});
        if (追加 == A::资源失败) return {S::资源失败, {}};
        if (追加 != A::已完成) return {S::结构不一致, {}};
        const auto [读取, 凭据] = 会话.读取候选新节点(候选, 新值->片段, 新值->局部槽);
        if (读取 == A::资源失败) return {S::资源失败, {}};
        if (读取 != A::已完成 || !凭据 || !有效(凭据->编码())) return {S::结构不一致, {}};
        if (来源) 来源->emplace(新候选保持节点来源{新值->片段, 新值->局部槽});
        return {S::已读取, 外设候选值引用{*凭据}};
    }
    default: return {S::结构不一致, {}};
    }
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
    if (核验外设消息根字段(根, 消息根, 消息字段[10], false) != 基础结构操作状态::已完成)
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

基础结构操作状态 新_外设世界树类::发表已初始化外设消息持久自键() {
    using S = 基础结构操作状态;
    std::lock_guard 锁(外设互斥);
    if (!有效(外设根) || !消息值服务) return S::入口拒绝;
    const auto 编码 = 读取当前外设消息结构编码已加锁();
    auto 排序编码 = 编码;
    std::sort(排序编码.begin(), 排序编码.end());
    if (!有效(排序编码.front())) return S::节点不存在;
    if (std::adjacent_find(排序编码.begin(), 排序编码.end()) != 排序编码.end())
        return S::内部不一致;
    std::array<基础自键定义, 外设消息结构标记.size()> 键组{};
    for (std::size_t i = 0; i < 键组.size(); ++i) 键组[i] = {外设消息结构标记[i], 编码[i]};
    return 发表基础结构自键(全局基础数据集, 键组);
}

namespace {
基础结构自键读回 读取外设消息持久键(const 基础持久视图& 视图) {
    using S = 基础结构操作状态;
    try {
        auto 带键 = 读取基础结构自键(视图, 外设消息结构标记);
        if (带键.状态 != S::已完成) return 带键;
        if (带键.节点组.size() != 外设消息结构标记.size()) return {S::内部不一致};
        const auto 根 = 带键.节点组.back();
        const auto 根批 = 视图.结构().查询节点组完整结构({根});
        if (根批.状态 != S::已完成) return {根批.状态};
        if (根批.节点组.size() != 1) return {S::内部不一致};
        if (!根批.节点组.front().快照) return {S::节点不存在};
        const auto 根状态 = 核验外设消息根字段(
            *根批.节点组.front().快照, 根, 带键.节点组[10], true);
        if (根状态 != S::已完成) return {根状态};
        return 带键;
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}
}

基础结构操作状态 新_外设世界树类::核验外设消息持久自键(
    const 基础持久视图& 视图, bool 与当前初始化登记核同) {
    using S = 基础结构操作状态;
    const auto 带键 = 读取外设消息持久键(视图);
    if (带键.状态 != S::已完成 || !与当前初始化登记核同) return 带键.状态;
    std::lock_guard 锁(外设互斥);
    if (!有效(外设根) || !消息值服务) return S::入口拒绝;
    const auto 当前 = 读取当前外设消息结构编码已加锁();
    return std::ranges::equal(带键.节点组, 当前) ? S::已完成 : S::内部不一致;
}

基础持久状态 新_外设世界树类::恢复当前权威只读(const 基础持久视图& 视图,
    稳定编码 原外设根, 稳定编码 词典批次类型根, 稳定编码 正式中文) noexcept {
    return 核验并装入持久只读结构(视图, 原外设根, 词典批次类型根, 正式中文, false);
}

基础持久状态 新_外设世界树类::装入已提交首份外设只读结构(const 基础持久视图& 视图,
    稳定编码 原外设根, 稳定编码 词典批次类型根, 稳定编码 正式中文) noexcept {
    return 核验并装入持久只读结构(视图, 原外设根, 词典批次类型根, 正式中文, true);
}

基础持久状态 新_外设世界树类::核验并装入持久只读结构(const 基础持久视图& 视图,
    稳定编码 原外设根, 稳定编码 词典批次类型根, 稳定编码 正式中文, bool 核同冷建实例) noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 核同 = [&](S 状态) {
        return 会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态;
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        if (会话->读取().get() != &视图) return S::前提已变化;
        if (!有效(原外设根) || !有效(词典批次类型根) || !有效(正式中文))
            return 核同(S::材料不完整);
        const auto 带键 = 读取外设消息持久键(视图);
        if (带键.状态 == B::资源失败) return 核同(S::资源失败);
        if (带键.状态 == B::节点不存在) return 核同(S::材料不完整);
        if (带键.状态 != B::已完成 || 原外设根 == 带键.节点组.back()) return 核同(S::结构冲突);
        外设持久只读结构 候选;
        候选.会话 = 会话.get();
        候选.根 = 原外设根;
        候选.词典分类根 = 词典批次类型根;
        std::ranges::copy(带键.节点组, 候选.键.begin());
        std::set<稳定编码> 已见{词典批次类型根};
        for (std::size_t i = 0; i < 外设窗口类型名称.size(); ++i) {
            const auto 词 = 服务_.词服务.按规范化词面查询(
                正式中文, 严格UTF8字节精确规范化合同节点, 外设窗口类型名称[i]);
            using W = 新词条查询状态;
            if (词.状态 == W::资源失败) return 核同(S::资源失败);
            if (词.状态 == W::未找到) return 核同(S::材料不完整);
            if (词.状态 != W::已找到 || !词.信息 || 词.信息->语言节点 != 正式中文
                || 词.信息->规范化词面 != 外设窗口类型名称[i]) return 核同(S::结构冲突);
            const auto [状态, 名称组] = 服务_.名称关系服务.读取当前权威普通名称候选(视图, 词.信息->节点);
            if (状态 != S::已读取) return 核同(状态);
            if (名称组.empty()) return 核同(S::材料不完整);
            if (名称组.size() != 1 || 名称组.front().存在种类) return 核同(S::结构冲突);
            const auto& 关系 = 名称组.front().关系;
            const auto FT = 关系.概念节点;
            const auto 定义 = 服务_.特征概念服务.读取特征概念定义保护(FT);
            if (定义.前提已变化) return S::前提已变化;
            if (定义.状态 == B::资源失败) return 核同(S::资源失败);
            if (定义.状态 != B::已完成 || !定义.信息 || 定义.预期节点组.empty()
                || 定义.信息->类型根 != FT || 定义.信息->定义.节点 != FT
                || !已见.insert(FT).second) return 核同(S::结构冲突);
            const auto 预期 = 外设窗口类型定义(i);
            const auto& 实际 = 定义.信息->定义;
            if (实际.材料类型 != 预期.材料类型 || 实际.值域 != 预期.值域 || 实际.单位 != 预期.单位
                || 实际.比较规则 != 预期.比较规则 || 实际.聚合规则 != 预期.聚合规则
                || std::ranges::count(实际.名称关系, 关系.节点) != 1) return 核同(S::结构冲突);
            if (i < 候选.类型.size()) 候选.类型[i] = FT;
            else if (i < 候选.类型.size() + 候选.消息类型.size()) 候选.消息类型[i - 候选.类型.size()] = FT;
            else 候选.输出队列类型 = FT;
        }
        std::lock_guard 锁(外设互斥);
        if (核同冷建实例) {
            if (!有效(外设根) || 消息值服务 != &服务_.特征值服务)
                return 核同(S::入口拒绝);
            if (候选.根 != 外设根 || 候选.词典分类根 != 词典批次类型
                || 候选.键 != 读取当前外设消息结构编码已加锁() || 候选.类型 != 类型
                || 候选.消息类型 != 消息类型 || 候选.输出队列类型 != 输出队列类型
                || (持久只读_ && *持久只读_ != 候选))
                return 核同(S::结构冲突);
        } else if (持久只读_ || 有效(外设根)) {
            return 核同(S::入口拒绝);
        }
        const auto [状态, 窗口组] = 读取当前权威外设窗口组已加锁(视图, 候选, {});
        if (状态 != S::已读取) return 核同(状态);
        const auto 确认键 = std::span<const 稳定编码>{候选.键}.subspan(消息字段.size(), 交互确认字段.size());
        for (const auto& 项 : 窗口组) {
            const auto& 来源 = 项.来源;
            const auto 窗口 = 读取消息快照(来源.定位.窗口节点, 视图.结构());
            (void)读取窗口确认(来源.定位, 来源.公开宿主会话, 来源.对话框标识, 窗口, 确认键, 视图.结构());
        }
        if (会话->读取().get() != &视图) return S::前提已变化;
        if (!持久只读_) 持久只读_ = 候选;
        return S::已读取;
    } catch (const std::bad_alloc&) { return 核同(S::资源失败); }
    catch (const std::length_error&) { return 核同(S::资源失败); }
    catch (...) { return 核同(S::结构冲突); }
}

特征消息成员读取结果 新_外设世界树类::读取当前权威网页消息成员(
    const 基础持久视图& 视图, 稳定编码 节点) const noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    if (!有效(节点)) return {S::入口拒绝};

    std::shared_ptr<基础持久运行包> 会话;
    const auto 核同 = [&](S 状态) -> 特征消息成员读取结果 {
        if (会话 && (会话->读取().get() != &视图
                || 基础持久运行包::读取已绑定会话(全局基础数据集) != 会话))
            return {S::前提已变化};
        return {状态};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::读取接口未装配};
        if (会话->读取().get() != &视图) return {S::前提已变化};
        外设持久只读结构 结构;
        {
            std::lock_guard 锁(外设互斥);
            if (!持久只读_) return 核同(S::读取接口未装配);
            if (持久只读_->会话 != 会话.get()) return {S::前提已变化};
            结构 = *持久只读_;
        }

        const auto& 数据 = 视图.结构();
        const auto 字段键 = std::span{结构.键}.first(消息字段.size());
        const auto 登记根 = 结构.键.back();
        std::vector<基础联合节点快照> 保护;
        const auto 消息 = 读取正式消息结构(节点, 数据, 字段键, 登记根,
            [&](稳定编码 正文) -> std::optional<新特征值信息> {
                using P = 新特征值保护读取状态;
                const auto 值键 = 读取恢复特征值结构(视图);
                if (值键.状态 == P::资源失败) throw std::bad_alloc{};
                if (值键.状态 != P::已读取) return std::nullopt;
                const auto 读回 = 数据.查询完整节点结构(正文);
                if (读回.状态 == B::资源失败) throw std::bad_alloc{};
                if (读回.状态 != B::已完成 || !读回.结构 || 读回.结构->节点.编码 != 正文)
                    return std::nullopt;
                auto 解码 = 新_特征值类::解码特征值快照(*读回.结构, 值键.解码结构());
                if (解码.状态 != 新特征值快照解码状态::已解码) return std::nullopt;
                return std::move(解码.信息);
            }, &保护);
        if (!消息) {
            if (!数据.查询节点(节点)) return 核同(S::值不存在);
            const auto 成员组 = 数据.查询目标字段(节点, 字段键[10]);
            const auto 类型组 = 数据.查询字段(节点, 字段键[0]);
            if (std::ranges::any_of(成员组, [&](const auto& 字段) { return 字段.所属节点 == 登记根; })
                || std::ranges::any_of(类型组, [&](const auto& 字段) {
                    return 字段.内容 == 基础字段内容{字段键[11]};
                })) return 核同(S::内部不一致);
            return 核同(S::读取接口未装配);
        }
        const auto 状态 = 核同(S::已完成).状态;
        if (状态 != S::已完成) return {状态};
        return {S::已完成, 消息->消息节点, std::move(保护)};
    } catch (const std::bad_alloc&) { return 核同(S::资源失败); }
    catch (const std::length_error&) { return 核同(S::资源失败); }
    catch (...) { return 核同(S::内部不一致); }
}

namespace {
class 当前视图成员读取器 final : public 特征消息成员读取接口 {
public:
    当前视图成员读取器(const 新_外设世界树类& 外设, const 基础持久视图& 视图) noexcept
        : 外设_(外设), 视图_(视图) {}

    特征消息成员读取结果 读取消息集合成员身份(稳定编码 节点) const noexcept override {
        auto 读回 = 外设_.读取当前权威网页消息成员(视图_, 节点);
        if (读回.状态 != 特征概念规则状态::读取接口未装配) return 读回;
        return 外设词典记录类::读取当前权威词典消息成员(视图_, 节点);
    }

private:
    const 新_外设世界树类& 外设_;
    const 基础持久视图& 视图_;
};
}

特征概念值域比较结果 新_外设世界树类::比较当前权威消息集合值域(const 基础持久视图& 视图,
    const 特征概念值域& 左, const 特征概念值域& 右) const noexcept {
    const 当前视图成员读取器 读取器(*this, 视图);
    return 概念_特征类::比较当前权威消息集合值域(视图, 左, 右, 读取器);
}

新开窗特征概念准备结果 新_外设世界树类::准备开窗首值所属概念(const 基础持久视图& 视图,
    const 新开窗值准备材料& 值, 基础节点组追加请求& 请求) const noexcept {
    using S = 新开窗特征概念准备状态;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未绑定};
        if (会话->读取().get() != &视图) return {S::前提已变化};
        std::array<稳定编码, 9> 类型{};
        {
            std::lock_guard 锁(外设互斥);
            if (!持久只读_) return {S::未绑定};
            if (持久只读_->会话 != 会话.get()) return {S::前提已变化};
            const auto& 结构 = *持久只读_;
            const auto 消息位置 = std::ranges::copy(结构.类型, 类型.begin()).out;
            std::ranges::copy(结构.消息类型, 消息位置);
            类型.back() = 结构.输出队列类型;
        }
        std::array<特征概念定义, 9> 预期;
        for (std::size_t i = 0; i < 预期.size(); ++i) 预期[i] = 外设窗口类型定义(i);
        const 当前视图成员读取器 读取器(*this, 视图);
        return 服务_.特征概念服务.准备开窗首值所属概念(视图, 类型, 预期, 值, 读取器, 请求);
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构不一致}; }
}

新开窗特征组准备结果 新_外设世界树类::准备开窗特征组(
    const std::shared_ptr<const 基础持久视图>& 视图, const std::array<std::string_view, 2>& 身份,
    基础组内节点引用 场景, 基础组内节点引用 窗口, 基础节点组追加请求& 请求) const noexcept {
    using S = 新开窗特征概念准备状态;
    using V = 新开窗值准备状态;
    if (!视图 || 场景.索引 == 窗口.索引 || 场景.索引 >= 请求.新节点组.size()
        || 窗口.索引 >= 请求.新节点组.size()) return {S::输入拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> 新开窗特征组准备结果 {
        return {会话 && 会话->读取() != 视图 ? S::前提已变化 : 状态};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未绑定};
        if (会话->读取() != 视图) return {S::前提已变化};
        auto 候选 = 请求;
        auto 值 = 服务_.特征值服务.准备开窗身份材料(视图, 身份, 候选);
        if (值.状态 == V::输入拒绝) return 失败(S::输入拒绝);
        if (值.状态 == V::未绑定) return 失败(S::未绑定);
        if (值.状态 == V::前提已变化) return 失败(S::前提已变化);
        if (值.状态 == V::资源失败) return 失败(S::资源失败);
        if (值.状态 != V::已准备 || !值.材料) return 失败(S::结构不一致);
        auto 概念 = 准备开窗首值所属概念(*视图, *值.材料, 候选);
        if (概念.状态 != S::已准备) return 失败(概念.状态);
        if (!概念.材料 || !概念.材料->既有计数) return 失败(S::结构不一致);
        新开窗特征组准备材料 材料{std::move(*值.材料), std::move(*概念.材料)};
        const auto 状态 = 服务_.特征服务.准备开窗实例特征(
            *视图, 场景, 窗口, 材料.值, 材料.概念, 候选, 材料.特征);
        if (状态 != S::已准备) return 失败(状态);
        if (会话->读取() != 视图) return {S::前提已变化};
        std::swap(请求, 候选);
        return {S::已准备, std::move(材料)};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构不一致); }
}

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
        for (auto& 字段 : 消息字段) {
            if (!有效(字段)) 字段 = 全局基础数据集.新建节点();
            if (!有效(字段)) throw std::runtime_error("peripheral message schema allocation failed");
        }
        for (auto& 字段 : 交互确认字段) {
            if (!有效(字段)) 字段 = 全局基础数据集.新建节点();
            if (!有效(字段)) return {新世界初始化状态::资源失败, {}, {}};
        }
        if (!有效(消息根)) 消息根 = 全局基础数据集.新建节点();
        if (!有效(消息根)) throw std::runtime_error("peripheral message root allocation failed");
        if (消息值服务 && 消息值服务 != &服务_.特征值服务)
            throw std::runtime_error("peripheral message value owner changed");
        消息值服务 = &服务_.特征值服务;
        外设词典记录类 词典记录(服务_.特征值服务);
        const auto 词典初始化 = 词典记录.初始化();
        if (词典初始化 != 新词典记录操作状态::已完成 && 词典初始化 != 新词典记录操作状态::已复用)
            throw std::runtime_error("dictionary message schema initialization failed");
        服务_.特征概念服务.装配消息成员读取接口(&消息读取器);
        const bool 已有 = 有效(外设根);
        if (!场景_.初始化()) throw std::runtime_error("peripheral scene initialization failed");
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
        return {已有 ? 新世界初始化状态::无变化 : 新世界初始化状态::已完成,
            根.场景节点, 根.专属存在概念节点};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"初始化外设世界", L"根或正式特征类型不完整。");
    }
}

std::pair<基础持久状态, std::vector<新外设交互场景读取>>
新_外设世界树类::读取当前权威外设窗口组已加锁(const 基础持久视图& 视图,
    const 外设持久只读结构& 结构, std::optional<稳定编码> 指定场景) const {
    using S = 基础持久状态;
    if (指定场景 == 结构.根) return {S::已读取, {}};
    auto [起点状态, 起点] = 场景_.读取当前权威外设场景结构(视图, 结构.根, 指定场景.value_or(结构.根));
    if (起点状态 != S::已读取) return {起点状态, {}};
    if (!起点) return {指定场景 ? S::已读取 : S::结构冲突, {}};
    const auto 场景组 = 指定场景 ? std::vector{*指定场景} : std::move(起点->子场景);
    const auto 文本类型 = std::span<const 稳定编码>{结构.类型}.first(2);
    const auto 窗口分类 = 窗口类型组(结构.类型, 结构.消息类型, 结构.输出队列类型);
    const auto& 存在 = 服务_.存在服务;
    const auto& 特征 = 服务_.特征服务;
    std::set<std::pair<std::string, std::string>> 来源组;
    std::vector<新外设交互场景读取> 结果;
    for (const auto 场景编码 : 场景组) {
        auto [场景状态, 场景] = 指定场景 ? std::pair{S::已读取, std::move(起点)}
            : 场景_.读取当前权威外设场景结构(视图, 结构.根, 场景编码);
        if (场景状态 != S::已读取) return {场景状态, {}};
        if (!场景) return {S::结构冲突, {}};
        const auto [存在状态, 场景存在] = 存在.读取当前权威外设存在顶层(视图, 场景编码, false);
        if (存在状态 != S::已读取) return {存在状态, {}};
        if (!场景存在) return {S::结构冲突, {}};
        const auto [身份状态, 身份组] = 特征.读取当前权威外设顶层特征(
            视图, 场景编码, 场景存在->特征组, 文本类型);
        if (身份状态 != S::已读取) return {身份状态, {}};
        const auto 批次数 = std::ranges::count(身份组, 结构.词典分类根, &新持久外设特征头::类型根);
        const auto 会话 = std::ranges::find(身份组, 结构.类型[0], &新持久外设特征头::类型根);
        const auto 对话框 = std::ranges::find(身份组, 结构.类型[1], &新持久外设特征头::类型根);
        if (会话 == 身份组.end() && 对话框 == 身份组.end() && 批次数 == 1) continue;
        if (身份组.size() != 2 || 会话 == 身份组.end() || 对话框 == 身份组.end()
            || !会话->文本值 || !对话框->文本值 || !场景->子场景.empty()
            || 场景->成员存在.empty() || 场景->成员存在.size() > 2)
            return {S::结构冲突, {}};
        std::array<std::string, 2> 源键;
        const std::array 文本值组{*会话->文本值, *对话框->文本值};
        for (std::size_t i = 0; i < 文本值组.size(); ++i) {
            const auto 值 = 服务_.特征值服务.读取特征值保护(文本值组[i]);
            using V = 新特征值保护读取状态;
            if (值.状态 == V::资源失败) return {S::资源失败, {}};
            if (值.状态 != V::已读取 || !值.信息 || 值.信息->节点 != 文本值组[i]
                || 值.信息->物理类型 != 材料物理类型::UTF8字符串) return {S::结构冲突, {}};
            const auto* 文本 = std::get_if<std::string>(&值.信息->材料);
            if (!文本 || 文本->empty() || !新_语言类::严格UTF8字节串有效(*文本)) return {S::结构冲突, {}};
            源键[i] = *文本;
        }
        if (!来源组.emplace(源键[0], 源键[1]).second) return {S::结构冲突, {}};
        std::optional<新外设对话框定位> 定位;
        std::optional<稳定编码> 对端;
        for (const auto E : 场景->成员存在) {
            const auto [状态, 成员] = 存在.读取当前权威外设存在顶层(视图, E, true);
            if (状态 != S::已读取) return {状态, {}};
            if (!成员) return {S::结构冲突, {}};
            const auto [头状态, 头组] = 特征.读取当前权威外设顶层特征(视图, E, 成员->特征组, {});
            if (头状态 != S::已读取) return {头状态, {}};
            if (!头组.empty() && 成员->特征组.empty()) {
                const auto [专属状态, 专属] = 存在.读取当前权威外设存在顶层(视图, E, false);
                if (专属状态 != S::已读取) return {专属状态, {}};
                if (!专属) return {S::结构冲突, {}};
            }
            const auto 角色 = 读取窗口角色(头组, 窗口分类);
            if (角色 == 外设窗口角色::窗口) {
                if (定位 || 成员->有存在父子边) return {S::结构冲突, {}};
                if (头组.size() > 成员->特征组.size() && 头组.size() != 窗口分类.size())
                    return {S::结构冲突, {}};
                定位 = 解码窗口特征定位(场景编码, E, 头组, 窗口分类);
                if (!定位) return {S::结构冲突, {}};
            } else if (角色 == 外设窗口角色::对端 && !对端) {
                对端 = E;
            } else {
                return {S::结构冲突, {}};
            }
        }
        if (!定位) return {S::结构冲突, {}};
        结果.push_back({{*定位, std::move(源键[0]), std::move(源键[1])}, 对端});
    }
    std::ranges::sort(结果, std::less<稳定编码>{},
        [](const auto& 项) { return 项.来源.定位.场景节点; });
    return {S::已读取, std::move(结果)};
}

std::pair<基础持久状态, std::vector<新外设交互场景读取>>
新_外设世界树类::读取持久窗口组已加锁(std::optional<稳定编码> 指定场景) const {
    using S = 基础持久状态;
    const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
    if (!会话 || !持久只读_ || 持久只读_->会话 != 会话.get()) return {S::入口拒绝, {}};
    const auto 视图 = 会话->读取();
    if (!视图) return {S::入口拒绝, {}};
    try {
        auto 读回 = 读取当前权威外设窗口组已加锁(*视图, *持久只读_, 指定场景);
        if (会话->读取() != 视图) return {S::前提已变化, {}};
        return 读回;
    } catch (const std::bad_alloc&) {
        return {会话->读取() != 视图 ? S::前提已变化 : S::资源失败, {}};
    } catch (const std::length_error&) {
        return {会话->读取() != 视图 ? S::前提已变化 : S::资源失败, {}};
    } catch (...) {
        return {会话->读取() != 视图 ? S::前提已变化 : S::结构冲突, {}};
    }
}

新外设网页临时场景来源结果 新_外设世界树类::读取持久确认已加锁(
    std::string_view 会话键, std::string_view 对话框) const {
    using S = 新外设事实状态;
    const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
    if (!会话 || !持久只读_ || 持久只读_->会话 != 会话.get()) return {{S::未初始化}, {}};
    const auto 视图 = 会话->读取();
    if (!视图) return {{S::未初始化}, {}};
    const auto 核同 = [&](新外设网页临时场景来源结果 结果) {
        return 会话->读取() == 视图 ? 结果 : 新外设网页临时场景来源结果{{S::未就绪}, {}};
    };
    try {
        const auto [状态, 窗组] = 读取当前权威外设窗口组已加锁(*视图, *持久只读_, {});
        if (状态 != 基础持久状态::已读取) return 核同({{外设持久读取失败(状态)}, {}});
        const auto 匹配 = std::ranges::find_if(窗组, [&](const auto& 项) {
            return 项.来源.公开宿主会话 == 会话键 && 项.来源.对话框标识 == 对话框;
        });
        if (匹配 == 窗组.end())
            return 核同({{持久开窗发布未决_ ? S::发布结果未知 : S::未找到}, {}});
        const auto& 定位 = 匹配->来源.定位;
        const auto 窗口 = 读取消息快照(定位.窗口节点, 视图->结构());
        const auto 键 = std::span<const 稳定编码>{持久只读_->键}.subspan(消息字段.size(), 交互确认字段.size());
        auto 确认 = 读取窗口确认(定位, 会话键, 对话框, 窗口, 键, 视图->结构());
        if (确认.状态 == S::未找到) {
            if (持久开窗发布未决_) return 核同({{S::发布结果未知}, {}});
            确认.场景 = 定位.场景节点;
            确认.窗口 = 定位.窗口节点;
        }
        return 核同({确认, 确认.状态 == S::已完成 ? 匹配->交互者节点 : std::nullopt});
    } catch (const std::bad_alloc&) {
        return 核同({{S::资源失败}, {}});
    } catch (const std::length_error&) {
        return 核同({{S::资源失败}, {}});
    } catch (...) {
        return 核同({{S::结构不一致}, {}});
    }
}

新外设候选接收票据::新外设候选接收票据(const 新_外设世界树类* 所有者,
    std::shared_ptr<const 基础持久视图> 预期, 基础候选封存片段 片段, 新外设对话框定位 定位,
    新外设网页交互确认结果 确认, 新外设消息信息 预期消息)
    : 所有者_(所有者), 预期_(std::move(预期)), 片段_(std::move(片段)), 定位_(定位), 确认_(确认),
      预期消息_(std::move(预期消息)) {}

std::optional<新外设候选接收状态> 新_外设世界树类::核验候选接收上下文已加锁(
    const std::shared_ptr<基础持久运行包>& 会话, const std::shared_ptr<const 基础持久视图>& 预期,
    const 基础持久追加候选& 候选, const 外设持久只读结构* 已读结构) const {
    using S = 新外设候选接收状态;
    using P = 基础持久状态;
    if (!会话 || !持久只读_ || 持久只读_->会话 != 会话.get())
        return 已读结构 ? S::前提已变化 : S::未绑定;
    if ((已读结构 && *持久只读_ != *已读结构)
        || 基础持久运行包::读取已绑定会话(全局基础数据集) != 会话) return S::前提已变化;
    const auto 基线 = 会话->核验候选基线(候选, 预期);
    if (基线 == P::前提已变化) return S::前提已变化;
    if (基线 != P::已读取) return S::入口拒绝;
    if (持久开窗发布未决_) return S::发布结果未知;
    return std::nullopt;
}

新外设候选接收准备结果 新_外设世界树类::准备候选接收消息(
    const std::shared_ptr<const 基础持久视图>& 预期, const 基础持久追加候选& 候选,
    const 新外设候选接收请求& 请求) const noexcept {
    using S = 新外设候选接收状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    using P = 基础持久状态;
    using V = 新特征值保护读取状态;
    const auto& 来源 = 请求.来源;
    const auto& 定位 = 请求.定位;
    const auto& 时间 = 请求.接收时间;
    const auto* 正式正文 = std::get_if<稳定编码>(&请求.正文引用);
    const auto* 前段正文 = std::get_if<基础候选节点凭据>(&请求.正文引用);
    const auto 正文节点 = 正式正文 ? *正式正文 : 前段正文 ? 前段正文->编码() : 稳定编码{};
    if (!预期 || !有效(正文节点)
        || !合法候选接收输入(定位, 来源, 请求.UTF8正文, 时间, 请求.回应输出, 请求.接纳会话绑定人))
        return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    外设持久只读结构 结构;
    const auto 完成 = [&](新外设候选接收准备结果 结果) noexcept -> 新外设候选接收准备结果 {
        try {
            if (会话) {
                std::lock_guard 锁(外设互斥);
                if (const auto 失败 = 核验候选接收上下文已加锁(会话, 预期, 候选, 结构.会话 ? &结构 : nullptr))
                    return {*失败};
            }
            return 结果;
        } catch (...) { return {S::结构不一致}; }
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        const auto& 数据 = 预期->结构();
        基础联合节点快照 原窗口;
        新外设网页交互确认结果 确认;
        {
            std::lock_guard 锁(外设互斥);
            if (const auto 失败 = 核验候选接收上下文已加锁(会话, 预期, 候选)) return {*失败};
            结构 = *持久只读_;
            const auto [窗状态, 窗组] = 读取当前权威外设窗口组已加锁(*预期, 结构, 定位.场景节点);
            if (const auto 失败 = 核验候选接收上下文已加锁(会话, 预期, 候选, &结构)) return {*失败};
            if (窗状态 == P::前提已变化) return {S::前提已变化};
            if (窗状态 == P::资源失败) return {S::资源失败};
            if (窗状态 != P::已读取 || 窗组.size() > 1) return {S::结构不一致};
            if (窗组.empty()) return {S::窗口未找到};
            const auto& 窗来源 = 窗组.front().来源;
            if (窗来源.定位 != 定位 || 窗来源.公开宿主会话 != 来源.公开宿主会话
                || 窗来源.对话框标识 != 来源.对话框标识) return {S::入口拒绝};
            if (!定位.接收消息特征) return {S::结构不一致};
            原窗口 = 读取消息快照(定位.窗口节点, 数据);
            const auto 确认键 = std::span{结构.键}.subspan(消息字段.size(), 交互确认字段.size());
            确认 = 读取窗口确认(定位, 来源.公开宿主会话, 来源.对话框标识, 原窗口, 确认键, 数据);
            if (const auto 失败 = 核验候选接收上下文已加锁(会话, 预期, 候选, &结构)) return {*失败};
            if (确认.状态 == 新外设事实状态::未找到) return {S::未确认};
            if (确认.状态 != 新外设事实状态::已完成 || !确认.确认) return {S::结构不一致};
        }
        const auto 字段键 = std::span{结构.键}.first(消息字段.size());
        const auto 根节点 = 结构.键.back();
        const auto 原根 = 读取消息快照(根节点, 数据);
        std::set<稳定编码> 成员;
        if (核验外设消息根字段(原根, 根节点, 字段键[10], true, &成员) != B::已完成)
            return 完成({S::结构不一致});
        const auto 候选保护 = 读取外设候选节点组(*会话, 候选,
            {根节点, 定位.场景节点, 定位.窗口节点, *确认.确认, 正文节点}, 正文节点);
        const auto 正文项 = std::ranges::find(候选保护, 正文节点, &基础联合节点读取项::查询节点);
        if (正文项 == 候选保护.end()) return 完成({S::结构不一致});
        if (!正文项->快照) return 完成({S::入口拒绝});
        if (取外设候选快照(候选保护, 根节点).结构.字段组 != 原根.结构.字段组
            || !消息快照相同(取外设候选快照(候选保护, 定位.窗口节点), 原窗口)
            || !消息快照相同(取外设候选快照(候选保护, 定位.场景节点), 读取消息快照(定位.场景节点, 数据))
            || !消息快照相同(取外设候选快照(候选保护, *确认.确认), 读取消息快照(*确认.确认, 数据)))
            return 完成({S::结构不一致});

        const auto 值键 = 读取恢复特征值结构(*预期);
        if (值键.状态 != V::已读取)
            return 完成({值键.状态 == V::资源失败 ? S::资源失败 : S::结构不一致});
        const auto& 候选正文结构 = 正文项->快照->结构;
        const auto 正文 = 解码外设候选正文(候选正文结构, 值键.解码结构());
        if (正文->材料 != 新特征值材料{请求.UTF8正文}) return 完成({S::入口拒绝});
        const auto 基线正文 = 数据.查询完整节点结构(正文节点);
        if (基线正文.状态 == B::资源失败) return 完成({S::资源失败});
        if (正式正文) {
            if (基线正文.状态 != B::已完成 || !基线正文.结构 || 基线正文.结构->节点.编码 != 正文节点
                || 基线正文.结构->字段组 != 候选正文结构.字段组) return 完成({S::入口拒绝});
        } else if (基线正文.状态 != B::节点不存在 || 正文节点.值 < 预期->下一个编码()) {
            return 完成({S::入口拒绝});
        }

        std::optional<基础节点结构> 同源结构;
        for (const auto 节点 : 成员) {
            auto 读回 = 数据.查询完整节点结构(节点);
            if (读回.状态 == B::资源失败) return 完成({S::资源失败});
            if (读回.状态 != B::已完成 || !读回.结构 || 读回.结构->节点.编码 != 节点)
                return 完成({S::结构不一致});
            const auto 原来源 = 解码外设消息来源(*读回.结构, 字段键, 根节点);
            if (!新_语言类::严格UTF8字节串有效(原来源.公开宿主会话)
                || !新_语言类::严格UTF8字节串有效(原来源.对话框标识)) return 完成({S::结构不一致});
            if (原来源 != 来源) continue;
            if (同源结构) return 完成({S::结构不一致});
            同源结构 = std::move(读回.结构);
        }
        if (同源结构) {
            auto 同源消息 = 解码外设消息(*同源结构, 字段键, 根节点, [&](稳定编码 编码) {
                const auto 读回 = 数据.查询完整节点结构(编码);
                if (读回.状态 == B::资源失败) throw std::bad_alloc{};
                if (读回.状态 != B::已完成 || !读回.结构 || 读回.结构->节点.编码 != 编码)
                    throw std::logic_error("peripheral original body unavailable");
                return 解码外设候选正文(*读回.结构, 值键.解码结构());
            });
            if (前段正文 || 同源消息.场景节点 != 定位.场景节点 || 同源消息.窗口节点 != 定位.窗口节点
                || 同源消息.正文材料节点 != 正文节点 || 同源消息.UTF8正文 != 请求.UTF8正文
                || 同源消息.回应消息节点 || 同源消息.接纳会话绑定人) return 完成({S::来源冲突});
            const auto 消息组 = 读取外设候选节点组(*会话, 候选, {同源消息.消息节点});
            if (取外设候选快照(消息组, 同源消息.消息节点).结构.字段组 != 同源结构->字段组)
                return 完成({S::结构不一致});
            return 完成({S::复用原消息, {}, std::move(同源消息)});
        }

        基础节点组追加请求 写入;
        auto& 消息 = 写入.新节点组.emplace_back();
        消息.字段组 = {{字段键[0], 字段键[11]}, {字段键[1], 根节点}, {字段键[2], 定位.场景节点},
            {字段键[3], 定位.窗口节点}, {字段键[4], 基础值{来源.公开宿主会话}},
            {字段键[5], 基础值{来源.对话框标识}}, {字段键[6], 基础值{static_cast<std::int64_t>(来源.方向)}},
            {字段键[7], 基础值{std::vector<std::uint64_t>{来源.来源序号}}}, {字段键[8], 正文节点},
            {字段键[9], 基础值{时间.纳秒}}};
        写入.追加字段组.push_back({根节点, 字段键[10], 基础组内节点引用{0}});
        for (const auto& 项 : 候选保护) 写入.预期联合节点组.push_back(*项.快照);
        for (const auto 键 : 字段键.first(12)) 写入.只读预期.节点组.push_back({键});
        const auto 附加凭据 = 前段正文 ? std::span<const 基础候选节点凭据>{前段正文, 1}
            : std::span<const 基础候选节点凭据>{};
        auto [封存状态, 片段] = 会话->封存候选片段(候选, 写入, 附加凭据);
        if (封存状态 == A::入口拒绝) return 完成({S::入口拒绝});
        if (封存状态 == A::资源失败) return 完成({S::资源失败});
        if (封存状态 != A::已完成 || !片段) return 完成({S::结构不一致});
        新外设消息信息 预期消息{{}, 定位.场景节点, 定位.窗口节点, 正文节点, 来源, 请求.UTF8正文, 时间};
        return 完成({S::已封存, 新外设候选接收票据{this, 预期, std::move(*片段), 定位, 确认, std::move(预期消息)}});
    } catch (const std::bad_alloc&) { return 完成({S::资源失败}); }
    catch (const std::length_error&) { return 完成({S::资源失败}); }
    catch (...) { return 完成({S::结构不一致}); }
}

新外设候选接收读回结果 新_外设世界树类::读取候选接收消息(
    const std::shared_ptr<const 基础持久视图>& 预期, const 基础持久追加候选& 候选,
    const 新外设候选接收票据& 票据) const noexcept {
    using S = 新外设候选接收状态;
    using A = 基础节点组追加状态;
    using V = 新特征值保护读取状态;
    if (!预期 || 票据.所有者_ != this || 票据.预期_ != 预期) return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    外设持久只读结构 结构;
    const auto 完成 = [&](新外设候选接收读回结果 结果) noexcept -> 新外设候选接收读回结果 {
        try {
            if (会话) {
                std::lock_guard 锁(外设互斥);
                if (const auto 失败 = 核验候选接收上下文已加锁(会话, 预期, 候选, 结构.会话 ? &结构 : nullptr))
                    return {*失败};
            }
            return 结果;
        } catch (...) { return {S::结构不一致}; }
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        {
            std::lock_guard 锁(外设互斥);
            if (const auto 失败 = 核验候选接收上下文已加锁(会话, 预期, 候选)) return {*失败};
            结构 = *持久只读_;
        }
        const auto [凭据状态, 凭据] = 会话->读取候选新节点(候选, 票据.片段(), 0);
        if (凭据状态 == A::资源失败) return 完成({S::资源失败});
        if (凭据状态 == A::入口拒绝) return 完成({S::入口拒绝});
        if (凭据状态 != A::已完成 || !凭据 || !有效(凭据->编码())) return 完成({S::结构不一致});
        const auto 节点 = 凭据->编码();
        const auto 字段键 = std::span{结构.键}.first(消息字段.size());
        const auto 确认键 = std::span{结构.键}.subspan(消息字段.size(), 交互确认字段.size());
        const auto 根节点 = 结构.键.back();
        const auto 第一次 = 读取外设候选节点组(*会话, 候选, {节点});
        const auto& 消息结构 = 取外设候选快照(第一次, 节点).结构;
        const auto 场景 = std::get<稳定编码>(取外设字段(消息结构, 字段键[2]));
        const auto 窗口 = std::get<稳定编码>(取外设字段(消息结构, 字段键[3]));
        const auto 正文 = std::get<稳定编码>(取外设字段(消息结构, 字段键[8]));
        const auto& 原 = 票据.预期消息_;
        if (场景 != 原.场景节点 || 窗口 != 原.窗口节点 || 正文 != 原.正文材料节点 || !票据.确认_.确认)
            return 完成({S::结构不一致});
        const auto 批 = 读取外设候选节点组(*会话, 候选, {节点, 场景, 窗口, 正文, *票据.确认_.确认});
        if (取外设候选快照(批, 节点).结构.字段组 != 消息结构.字段组) return 完成({S::结构不一致});
        const auto 定位结构未变 = [&](稳定编码 编码) {
            const auto 基线 = 读取消息快照(编码, 预期->结构());
            const auto& 实际 = 取外设候选快照(批, 编码);
            // 新消息会取得场景和窗口的入向字段引用，归属边和原字段仍保持一致。
            return 实际.结构.字段组 == 基线.结构.字段组 && 实际.入向外部关系组 == 基线.入向外部关系组
                && 实际.出向外部关系组 == 基线.出向外部关系组;
        };
        if (!定位结构未变(场景) || !定位结构未变(窗口)) return 完成({S::结构不一致});
        if (!单一外设挂接(读取外设候选挂接(*会话, 候选, 节点, 字段键[10]), 根节点, 节点))
            return 完成({S::结构不一致});

        const auto 值键 = 读取恢复特征值结构(*预期);
        if (值键.状态 != V::已读取)
            return 完成({值键.状态 == V::资源失败 ? S::资源失败 : S::结构不一致});
        auto 消息 = 解码外设消息(消息结构, 字段键, 根节点, [&](稳定编码 编码) {
            return 解码外设候选正文(取外设候选快照(批, 编码).结构, 值键.解码结构());
        });
        if (消息.来源 != 原.来源 || 消息.UTF8正文 != 原.UTF8正文 || 消息.正式记录时间 != 原.正式记录时间
            || 消息.回应消息节点 || 消息.对应输出消息节点 || 消息.关联问题
            || 消息.接纳会话绑定人 || 消息.本窗身份自述语言定义) return 完成({S::结构不一致});
        const auto& 定位 = 票据.定位_;
        const auto 确认 = 读取窗口确认结构(定位, 原.来源.公开宿主会话, 原.来源.对话框标识,
            取外设候选快照(批, 窗口), 确认键,
            [&](稳定编码 确认节点, 稳定编码 挂接键) {
                return 单一外设挂接(读取外设候选挂接(*会话, 候选, 确认节点, 挂接键), 窗口, 确认节点);
            }, [&](稳定编码 确认节点) -> const 基础联合节点快照& { return 取外设候选快照(批, 确认节点); });
        if (确认.状态 != 新外设事实状态::已完成 || 确认.确认 != 票据.确认_.确认
            || 确认.场景 != 票据.确认_.场景 || 确认.窗口 != 票据.确认_.窗口
            || 确认.确认UTC纳秒 != 票据.确认_.确认UTC纳秒) return 完成({S::结构不一致});
        return 完成({S::已读取, 新外设候选接收读回材料{std::move(消息), 定位, 确认, *凭据}});
    } catch (const std::bad_alloc&) { return 完成({S::资源失败}); }
    catch (const std::length_error&) { return 完成({S::资源失败}); }
    catch (...) { return 完成({S::结构不一致}); }
}

新外设候选入站准备结果 新_外设世界树类::准备候选入站材料(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 新外设候选入站请求& 请求) const noexcept {
    using S = 新外设候选接收状态;
    using P = 基础持久状态;
    using A = 基础节点组追加状态;
    using V = 新特征值保护读取状态;
    using D = 新特征值快照解码状态;
    if (!原视图 || !合法候选接收输入(请求.定位, 请求.来源, 请求.UTF8正文, 请求.接收时间,
            请求.回应输出, 请求.接纳会话绑定人)) return {S::入口拒绝};

    std::shared_ptr<基础持久运行包> 会话;
    std::unique_ptr<基础持久追加候选> 候选;
    外设持久只读结构 结构;
    const auto 已失效 = [&]() noexcept -> std::optional<S> {
        if (!会话) return std::nullopt;
        try {
            std::lock_guard 锁(外设互斥);
            if (会话->读取() != 原视图 || 基础持久运行包::读取已绑定会话(全局基础数据集) != 会话
                || (结构.会话 && (!持久只读_ || *持久只读_ != 结构))) return S::前提已变化;
            if (持久开窗发布未决_) return S::发布结果未知;
            if (候选) return 核验候选接收上下文已加锁(会话, 原视图, *候选, &结构);
        } catch (...) { return S::结构不一致; }
        return std::nullopt;
    };
    const auto 失败 = [&](S 状态) -> 新外设候选入站准备结果 {
        // 阶段追加失败会关闭候选，保留该阶段实际返回的资源或结构错误。
        const auto 错误 = 已失效();
        return {错误 && *错误 != S::入口拒绝 ? *错误 : 状态};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        {
            std::lock_guard 锁(外设互斥);
            if (!会话 || !持久只读_ || 持久只读_->会话 != 会话.get()) return {S::未绑定};
            if (会话->读取() != 原视图) return {S::前提已变化};
            if (持久开窗发布未决_) return {S::发布结果未知};
            结构 = *持久只读_;
        }
        auto [开始状态, 新候选] = 会话->开始追加候选(原视图);
        if (开始状态 == P::资源失败) return 失败(S::资源失败);
        if (开始状态 == P::前提已变化) return 失败(S::前提已变化);
        if (开始状态 != P::已读取 || !新候选) return 失败(S::结构不一致);
        候选 = std::move(新候选);
        if (const auto 错误 = 已失效()) return {*错误};

        const auto& 值服务 = 服务_.特征值服务;
        const auto [正文状态, 正文引用] = 取得候选入站原始值(*会话, *候选,
            值服务.准备候选原始值(原视图, *候选, 材料物理类型::UTF8字符串, 新特征值材料{请求.UTF8正文}));
        if (正文状态 != S::已读取) return 失败(正文状态);
        if (!正文引用) return 失败(S::结构不一致);

        auto 消息准备 = 准备候选接收消息(原视图, *候选,
            {请求.定位, 请求.来源, 请求.UTF8正文, 请求.接收时间, *正文引用, 请求.回应输出, 请求.接纳会话绑定人});
        if (消息准备.状态 == S::复用原消息) {
            if (!消息准备.原消息 || 消息准备.票据) return 失败(S::结构不一致);
            if (const auto 错误 = 已失效()) return {*错误};
            return {S::复用原消息, {}, std::move(消息准备.原消息)};
        }
        if (消息准备.状态 != S::已封存)
            return 失败(消息准备.状态 == S::已读取 ? S::结构不一致 : 消息准备.状态);
        if (!消息准备.票据 || 消息准备.原消息) return 失败(S::结构不一致);
        const auto 追加消息 = 会话->追加候选阶段(*候选, std::span{&消息准备.票据->片段(), 1});
        if (追加消息 == A::资源失败) return 失败(S::资源失败);
        if (追加消息 != A::已完成) return 失败(S::结构不一致);
        auto 消息读回 = 读取候选接收消息(原视图, *候选, *消息准备.票据);
        if (消息读回.状态 != S::已读取)
            return 失败(消息读回.状态 == S::已封存 || 消息读回.状态 == S::复用原消息 || 消息读回.状态 == S::入口拒绝
                ? S::结构不一致 : 消息读回.状态);
        if (!消息读回.材料 || !消息读回.材料->定位.接收消息特征
            || 消息读回.材料->凭据.编码() != 消息读回.材料->消息.消息节点) return 失败(S::结构不一致);

        const auto& 新消息 = 消息读回.材料->消息;
        const auto 接收集合特征 = *消息读回.材料->定位.接收消息特征;
        新持久状态来源特征 F;
        const auto 读取F = 服务_.特征服务.读取持久状态来源特征(*原视图, 接收集合特征, F);
        if (读取F == P::资源失败) return 失败(S::资源失败);
        if (读取F == P::前提已变化) return 失败(S::前提已变化);
        if (读取F != P::已读取 || F.存在 != 新消息.窗口节点 || F.类型根 != 结构.消息类型[0]
            || F.材料类型 != 特征概念材料物理类型::U64数组 || !F.当前值) return 失败(S::结构不一致);
        const auto* 旧集合值 = std::get_if<稳定编码>(&*F.当前值);
        if (!旧集合值 || !有效(*旧集合值)) return 失败(S::结构不一致);

        const auto 值键 = 读取恢复特征值结构(*原视图);
        if (值键.状态 == V::资源失败) return 失败(S::资源失败);
        if (值键.状态 != V::已读取) return 失败(S::结构不一致);
        const auto 解码键 = 值键.解码结构();
        const auto& 数据 = 原视图->结构();
        const auto 旧值结构 = 读取外设基线节点(数据, *旧集合值);
        if (旧值结构.字段组.size() != 3) return 失败(S::结构不一致);
        const auto 旧值 = 新_特征值类::解码特征值快照(旧值结构, 解码键);
        if (旧值.状态 != D::已解码 || !旧值.信息 || 旧值.信息->节点 != *旧集合值
            || 旧值.信息->物理类型 != 材料物理类型::U64数组) return 失败(S::结构不一致);
        const auto* 旧数组 = std::get_if<std::vector<std::uint64_t>>(&旧值.信息->材料);
        if (!旧数组 || !std::is_sorted(旧数组->begin(), 旧数组->end())
            || std::adjacent_find(旧数组->begin(), 旧数组->end()) != 旧数组->end()) return 失败(S::结构不一致);

        const bool 首收集合 = 旧数组->empty();
        const auto 字段键 = std::span{结构.键}.first(消息字段.size());
        const auto 根 = 结构.键.back();
        std::set<std::uint64_t> 旧来源序号;
        for (const auto 码 : *旧数组) {
            const 稳定编码 节点{码};
            if (!有效(节点) || !单一外设挂接(数据.查询目标字段(节点, 字段键[10]), 根, 节点))
                return 失败(S::结构不一致);
            const auto 成员 = 解码外设消息(读取外设基线节点(数据, 节点), 字段键, 根, [&](稳定编码 正文) {
                return 解码外设候选正文(读取外设基线节点(数据, 正文), 解码键);
            });
            if (成员.来源.方向 != 新外设消息方向::接收 || 成员.来源.公开宿主会话 != 新消息.来源.公开宿主会话
                || 成员.来源.对话框标识 != 新消息.来源.对话框标识 || 成员.场景节点 != 新消息.场景节点
                || 成员.窗口节点 != 新消息.窗口节点 || !旧来源序号.insert(成员.来源.来源序号).second)
                return 失败(S::结构不一致);
        }
        auto 编码组 = *旧数组;
        const auto 新码 = 新消息.消息节点.值;
        const auto 插入点 = std::lower_bound(编码组.begin(), 编码组.end(), 新码);
        if (!新码 || (插入点 != 编码组.end() && *插入点 == 新码)) return 失败(S::结构不一致);
        编码组.insert(插入点, 新码);
        const 新特征值材料 集合原值{std::move(编码组)};
        std::optional<新候选保持节点来源> 集合来源;
        auto [集合状态, 集合引用] = 取得候选入站原始值(*会话, *候选,
            值服务.准备候选原始值(原视图, *候选, 材料物理类型::U64数组, 集合原值), &集合来源);
        if (集合状态 != S::已读取) return 失败(集合状态);
        if (!集合引用) return 失败(S::结构不一致);
        const auto 集合节点 = std::holds_alternative<稳定编码>(*集合引用)
            ? std::get<稳定编码>(*集合引用) : std::get<基础候选节点凭据>(*集合引用).编码();
        const auto 批 = 读取外设候选节点组(*会话, *候选, {集合节点, 接收集合特征});
        const auto& 新值结构 = 取外设候选快照(批, 集合节点).结构;
        const auto 新值 = 新_特征值类::解码特征值快照(新值结构, 解码键);
        if (新值结构.字段组.size() != 3 || 新值.状态 != D::已解码 || !新值.信息 || 新值.信息->节点 != 集合节点
            || 新值.信息->物理类型 != 材料物理类型::U64数组 || 新值.信息->材料 != 集合原值
            || !消息快照相同(取外设候选快照(批, 接收集合特征), 读取消息快照(接收集合特征, 数据)))
            return 失败(S::结构不一致);
        std::vector<稳定编码> 完整成员;
        const auto& 完整数组 = std::get<std::vector<std::uint64_t>>(集合原值);
        完整成员.reserve(完整数组.size());
        for (const auto 码 : 完整数组) 完整成员.push_back({码});

        using H = 新候选消息集合保持状态;
        const auto 映射保持失败 = [](H 状态) {
            switch (状态) {
            case H::未安装: return S::保持未安装;
            case H::前提已变化: return S::前提已变化;
            case H::资源失败: return S::资源失败;
            default: return S::结构不一致;
            }
        };
        const auto& 概念 = 服务_.特征概念服务;
        const auto 保持准备 = 概念.准备候选消息集合保持(原视图, *候选,
            {*旧集合值, 集合节点, 新消息.消息节点, 完整成员, {消息准备.票据->片段(), 0}, 集合来源});
        外设候选值引用 保持记录;
        if (保持准备.状态 == H::已复用基线) {
            if (首收集合 || !保持准备.既有记录 || !有效(*保持准备.既有记录) || 保持准备.新记录片段)
                return 失败(S::结构不一致);
            保持记录 = *保持准备.既有记录;
        } else if (保持准备.状态 == H::已封存) {
            if (!保持准备.新记录片段 || 保持准备.既有记录) return 失败(S::结构不一致);
            const auto 追加 = 会话->追加候选阶段(*候选, std::span{&*保持准备.新记录片段, 1});
            if (追加 == A::资源失败) return 失败(S::资源失败);
            if (追加 != A::已完成) return 失败(S::结构不一致);
            const auto 读保持 = 概念.读取候选消息集合保持(原视图, *候选,
                集合节点, 完整成员, *保持准备.新记录片段);
            if (读保持.状态 != H::已读取) return 失败(映射保持失败(读保持.状态));
            if (!读保持.凭据 || !有效(读保持.凭据->编码())) return 失败(S::结构不一致);
            保持记录 = *读保持.凭据;
        } else {
            return 失败(映射保持失败(保持准备.状态));
        }
        if (const auto 错误 = 已失效()) return {*错误};
        const auto* 前段正文 = std::get_if<基础候选节点凭据>(&*正文引用);
        const auto 正文节点 = 前段正文 ? 前段正文->编码() : std::get<稳定编码>(*正文引用);
        const auto& 定位 = 消息读回.材料->定位;
        if (正文节点 != 新消息.正文材料节点 || 定位.窗口节点 != 新消息.窗口节点)
            return 失败(S::结构不一致);
        auto 顶层特征 = 服务_.特征服务.采用候选接收顶层特征(原视图, *候选, {
            新消息.窗口节点, 新消息.消息节点,
            {{{定位.接收数量特征, 结构.类型[2]}, {定位.接收内容特征, 结构.类型[3]},
                {接收集合特征, 结构.消息类型[0]}}},
            *正文引用, *集合引用, *旧集合值, 请求.UTF8正文, 完整成员});
        if (顶层特征.状态 == P::资源失败) return 失败(S::资源失败);
        if (顶层特征.状态 == P::前提已变化) return 失败(S::前提已变化);
        if (顶层特征.状态 == P::入口拒绝) return 失败(S::入口拒绝);
        if (顶层特征.状态 != P::已读取 || !顶层特征.材料) return 失败(S::结构不一致);
        auto 归组 = 服务_.特征服务.准备候选接收特征归组(原视图, *候选, *顶层特征.材料);
        if (归组.状态 == P::资源失败) return 失败(S::资源失败);
        if (归组.状态 == P::前提已变化) return 失败(S::前提已变化);
        if (归组.状态 == P::入口拒绝) return 失败(S::入口拒绝);
        if (归组.状态 != P::已读取 || !归组.材料) return 失败(S::结构不一致);
        const auto 映射候选状态 = [](P 状态) {
            switch (状态) {
            case P::资源失败: return S::资源失败;
            case P::前提已变化: return S::前提已变化;
            case P::入口拒绝: return S::入口拒绝;
            default: return S::结构不一致;
            }
        };
        std::optional<新候选首次正文具体概念材料> 首次正文概念;
        const auto& 正文特征 = 顶层特征.材料->特征组[1];
        if (!正文特征.原当前值) {
            const auto& 正文组 = 归组.材料->父项[1];
            const 特征概念值域 正文域{std::vector<稳定编码>{正文节点}};
            if (正文特征.原特征概念 != 正文特征.类型根 || 正文特征.当前值 != 新特征准确值{正文节点}
                || 正文特征.历史聚合 != 正文域 || 正文组.父聚合 != 正文域
                || 正文组.父特征 != 正文特征.特征 || 正文组.类型根 != 正文特征.类型根
                || 正文组.原特征概念 != 正文特征.原特征概念
                || 正文组.状态 != 新候选接收归组状态::保持父实例 || !正文组.子项.empty() || 正文组.本次接收子项
                || 顶层特征.材料->原消息 != 新消息.消息节点 || 归组.材料->原消息 != 新消息.消息节点
                || 顶层特征.材料->窗口 != 新消息.窗口节点 || 归组.材料->窗口 != 新消息.窗口节点)
                return 失败(S::结构不一致);
            auto 具体 = 概念.采用候选首次正文具体概念(原视图, *候选, 正文特征.类型根, *正文引用);
            if (具体.状态 != P::已读取 || !具体.材料) return 失败(映射候选状态(具体.状态));
            auto 绑定 = 服务_.特征服务.封存候选首次正文特征概念绑定(原视图, *候选, *顶层特征.材料, *具体.材料);
            if (绑定.状态 != P::已读取 || !绑定.片段) return 失败(映射候选状态(绑定.状态));
            auto 减少 = 概念.封存候选首次正文类型引用减少(原视图, *候选, *具体.材料);
            if (减少.状态 != P::已读取 || !减少.片段) return 失败(映射候选状态(减少.状态));
            const std::array 片段{std::move(*绑定.片段), std::move(*减少.片段)};
            const auto 追加 = 会话->追加候选阶段(*候选, 片段);
            if (追加 == A::资源失败) return 失败(S::资源失败);
            if (追加 != A::已完成) return 失败(S::结构不一致);
            const auto 特征读回 = 服务_.特征服务.读取候选首次正文特征概念绑定(
                原视图, *候选, *顶层特征.材料, *具体.材料);
            if (特征读回 != P::已读取) return 失败(映射候选状态(特征读回));
            const auto 计数读回 = 概念.读取候选首次正文概念绑定计数(原视图, *候选, *具体.材料);
            if (计数读回 != P::已读取) return 失败(映射候选状态(计数读回));
            const auto 正文读回组 = 读取外设候选节点组(*会话, *候选, {正文节点});
            const auto 正文读回 = 解码外设候选正文(取外设候选快照(正文读回组, 正文节点).结构, 解码键);
            if (!正文读回 || 正文读回->材料 != 新特征值材料{请求.UTF8正文}) return 失败(S::结构不一致);
            首次正文概念 = std::move(具体.材料);
        }
        bool 首次数量布局待接续 = false;
        std::optional<新候选首次数量概念材料> 首次数量概念;
        std::optional<新候选首次数量子特征材料> 首次数量子特征;
        std::optional<新候选首次数量EC项待同步> 首次数量EC项待同步;
        std::optional<新候选首次数量EC项保护> 首次数量原项;
        std::optional<稳定编码> 窗口专属概念;
        const auto 读取窗口专属概念 = [&]() -> S {
            const auto 身份 = 服务_.存在服务.读取存在身份保护(新消息.窗口节点);
            using B = 基础结构操作状态;
            if (身份.前提已变化) return S::前提已变化;
            if (身份.状态 == B::资源失败) return S::资源失败;
            if (身份.状态 == B::节点不存在) return S::窗口未找到;
            if (身份.状态 != B::已完成 || !身份.信息 || 身份.信息->存在节点 != 新消息.窗口节点
                || 身份.预期节点组.empty()) return S::结构不一致;
            for (const auto& 保护 : 身份.预期节点组)
                if (!消息快照相同(保护, 读取消息快照(保护.结构.节点.编码, 数据)))
                    return S::前提已变化;
            窗口专属概念 = 身份.信息->专属存在概念节点;
            return S::已读取;
        };
        const auto& 数量 = 顶层特征.材料->特征组[0];
        if (数量.原当前值 == 新特征准确值{std::int64_t{0}}) {
            const auto [关系状态, 原关系] = 服务_.特征服务.读取候选首次接收数量原概念关系(
                原视图, *候选, *顶层特征.材料, *归组.材料);
            if (关系状态 != P::已读取 || !原关系) return 失败(映射候选状态(关系状态));
            const auto 身份状态 = 读取窗口专属概念();
            if (身份状态 != S::已读取) return 失败(身份状态);
            const auto [项状态, 原项] = 服务_.存在概念服务.读取候选首次接收数量EC项(
                原视图, *候选, 新消息.窗口节点, *窗口专属概念, 数量.类型根, 数量.原特征概念);
            if (项状态 != P::已读取 || !原项) return 失败(映射候选状态(项状态));
            首次数量原项 = *原项;
            const 新候选首次数量概念输入 输入{新消息.窗口节点, 数量.特征, 数量.类型根,
                数量.原特征概念, *原关系, 原项->具体概念关系};
            auto 采用 = 概念.采用候选首次接收数量概念(原视图, *候选, 输入);
            if (采用.状态 != P::已读取) return 失败(映射候选状态(采用.状态));
            if (采用.布局待接续) {
                if (采用.材料) return 失败(S::结构不一致);
                首次数量布局待接续 = true;
            } else {
                if (!采用.材料) return 失败(S::结构不一致);
                auto 子特征 = 服务_.特征服务.采用候选首次接收数量子特征(
                    原视图, *候选, *顶层特征.材料, *归组.材料, *采用.材料);
                if (子特征.状态 != P::已读取 || !子特征.材料) return 失败(映射候选状态(子特征.状态));
                const auto 读回 = 概念.读取候选首次接收数量概念(原视图, *候选, 输入, *采用.材料);
                if (读回 != P::已读取) return 失败(映射候选状态(读回));
                if (!采用.材料->原位扩大)
                    首次数量EC项待同步 = 新候选首次数量EC项待同步{
                        *原项, 数量.原特征概念, 采用.材料->具体概念组[0].节点};
                首次数量概念 = std::move(采用.材料);
                首次数量子特征 = std::move(子特征.材料);
            }
        }
        std::optional<新候选窗EC映射材料> 首收窗EC映射;
        auto 实际集合特征概念 = F.当前概念;
        if (首次正文概念 || 首次数量概念 || 首收集合) {
            if (!窗口专属概念) {
                const auto 身份状态 = 读取窗口专属概念();
                if (身份状态 != S::已读取) return 失败(身份状态);
            }
            const auto 类型组 = 窗口类型组(结构.类型, 结构.消息类型, 结构.输出队列类型);
            const std::array<std::optional<稳定编码>, 7> 特征组{定位.接收数量特征, 定位.接收内容特征,
                定位.发送数量特征, 定位.发送内容特征, 定位.接收消息特征, 定位.发送消息特征, 定位.输出队列特征};
            std::array<新候选接收顶层特征项, 7> 角色组{};
            for (std::size_t i = 0; i < 类型组.size(); ++i) {
                if (!特征组[i]) return 失败(S::结构不一致);
                角色组[i] = {*特征组[i], 类型组[i]};
            }
            const auto [投影状态, 投影] = 服务_.特征服务.读取候选窗EC顶层投影(
                原视图, *候选, 新消息.窗口节点, 角色组);
            if (投影状态 != P::已读取 || !投影) return 失败(映射候选状态(投影状态));
            std::optional<新候选窗EC项更新依据> 正文依据, 数量依据;
            if (首次正文概念)
                正文依据 = 新候选窗EC项更新依据{正文特征.类型根, 正文特征.原特征概念,
                    首次正文概念->具体概念, {}, 首次正文概念->新概念凭据};
            if (首次数量概念) {
                if (!首次数量原项) return 失败(S::结构不一致);
                if (首次数量EC项待同步) {
                    const auto& 待同步 = *首次数量EC项待同步;
                    数量依据 = 新候选窗EC项更新依据{数量.类型根, 待同步.原具体概念,
                        待同步.最终具体概念, 待同步.原项, {}};
                } else {
                    数量依据 = 新候选窗EC项更新依据{数量.类型根, 数量.原特征概念,
                        数量.原特征概念, 首次数量原项, {}};
                }
            }
            新候选窗EC映射结果 同步{};
            if (首收集合) {
                using U = 新候选首收集合未闭合原因;
                const auto 待闭合 = [&](U 原因) -> 新外设候选入站准备结果 {
                    if (const auto 状态 = 已失效()) return {*状态};
                    return {S::首收集合待闭合, {}, {}, 原因};
                };
                const auto* 保持凭据 = std::get_if<基础候选节点凭据>(&保持记录);
                if (!保持凭据 || !保持准备.新记录片段) return 失败(S::结构不一致);
                const 新候选首收集合事实 事实{新消息.窗口节点, 新消息.场景节点, 新消息.消息节点,
                    *旧集合值, 集合节点, 保持凭据->编码(), {消息准备.票据->片段(), 0},
                    {*保持准备.新记录片段, 0}, 集合来源};
                const auto [F状态, 集合F] = 服务_.特征服务.读取候选首收集合F(原视图, *候选, 事实, *顶层特征.材料);
                if (F状态 != P::已读取 || !集合F) return 失败(映射候选状态(F状态));
                const auto [EC状态, 原EC项] = 服务_.存在概念服务.读取候选首收集合EC项(
                    原视图, *候选, 事实.窗口, *窗口专属概念, 集合F->类型根, 集合F->原概念);
                if (EC状态 != P::已读取 || !原EC项) return 失败(映射候选状态(EC状态));
                const auto 层级 = 概念.准备候选首收集合FC层级(原视图, *候选, 事实, *集合F, *原EC项);
                if (层级.状态 == P::材料不完整 && 层级.未闭合 != U::无 && !层级.材料)
                    return 待闭合(层级.未闭合);
                if (层级.状态 != P::已读取 || !层级.材料 || 层级.未闭合 != U::无)
                    return 失败(映射候选状态(层级.状态));
                const auto& 集合FC = *层级.材料;
                基础节点组追加请求 合组;
                std::vector<基础候选节点凭据> 凭据;
                auto 状态 = 概念.准备候选首收集合FC定稿(原视图, *候选, 事实, *集合F, *原EC项, 集合FC, 合组, 凭据);
                if (状态 != P::已读取) return 失败(映射候选状态(状态));
                状态 = 服务_.特征服务.准备候选首收集合F改挂(原视图, *候选, 事实, *集合F, 集合FC, 合组);
                if (状态 != P::已读取) return 失败(映射候选状态(状态));
                auto [准备状态, 准备] = 服务_.存在概念服务.准备候选首收窗EC映射(
                    原视图, *候选, *窗口专属概念, *投影, 正文依据, 数量依据, &*集合F, &集合FC, &*原EC项, 合组, 凭据);
                if (准备状态 != P::已读取 || !准备) return 失败(映射候选状态(准备状态));
                if (!准备->预期结果.待解除语义上位.empty()) return 待闭合(U::存在概念语义上位待解除);

                std::map<稳定编码, 基础联合节点快照> 保护;
                for (const auto& 快照 : 合组.预期联合节点组) {
                    const auto [项, 新增] = 保护.emplace(快照.结构.节点.编码, 快照);
                    if (!新增 && !消息快照相同(项->second, 快照)) return 失败(S::结构不一致);
                }
                std::set<稳定编码> 需凭据;
                const auto 持有 = [&](稳定编码 节点) {
                    if (!数据.查询节点(节点)) 需凭据.insert(节点);
                };
                const auto 持有内容 = [&](const auto& 内容) {
                    if (const auto* 节点 = std::get_if<稳定编码>(&内容)) 持有(*节点);
                };
                合组.预期联合节点组.clear();
                for (const auto& [节点, 快照] : 保护) {
                    持有(节点);
                    合组.预期联合节点组.push_back(快照);
                }
                for (const auto& 项 : 合组.只读预期.节点组) 持有(项.编码);
                for (const auto& 项 : 合组.追加字段组) {
                    持有(项.所属节点);
                    持有(项.字段节点);
                    持有内容(项.内容);
                }
                std::map<稳定编码, const 基础字段关系*> 原字段组;
                for (const auto& [节点, 快照] : 保护)
                    for (const auto& 字段 : 快照.结构.字段组) 原字段组.emplace(字段.编码, &字段);
                for (const auto& 项 : 合组.替换字段组) {
                    const auto 字段 = 原字段组.find(项.字段关系);
                    if (字段 == 原字段组.end()) return 失败(S::结构不一致);
                    持有(字段->second->字段节点);
                    持有内容(字段->second->内容);
                    持有内容(项.新内容);
                }
                if (!合组.新节点组.empty() || !合组.追加外部关系组.empty()) return 失败(S::结构不一致);
                std::vector<基础候选节点凭据> 实际凭据;
                for (const auto& 项 : 凭据)
                    if (需凭据.erase(项.编码())) 实际凭据.push_back(项);
                if (!需凭据.empty()) return 失败(S::结构不一致);
                if (const auto 错误 = 已失效()) return {*错误};
                const auto [封存, 片段] = 会话->封存候选片段(*候选, 合组, 实际凭据);
                if (封存 == A::资源失败) return 失败(S::资源失败);
                if (封存 != A::已完成 || !片段) return 失败(S::结构不一致);
                const auto 应用 = 会话->追加候选阶段(*候选, std::span{&*片段, 1});
                if (应用 == A::资源失败) return 失败(S::资源失败);
                if (应用 != A::已完成) return 失败(S::结构不一致);
                状态 = 服务_.特征服务.读取候选首收集合F改挂(原视图, *候选, 事实, *集合F, 集合FC);
                if (状态 != P::已读取) return 失败(映射候选状态(状态));
                状态 = 概念.读取候选首收集合FC定稿(原视图, *候选, 事实, *集合F, *原EC项, 集合FC);
                if (状态 != P::已读取) return 失败(映射候选状态(状态));
                同步 = 服务_.存在概念服务.读取候选首收窗EC映射(原视图, *候选, *准备);
                if (同步.状态 == P::已读取 && (!同步.材料 || !同步.材料->集合项已同步))
                    return 失败(S::结构不一致);
                实际集合特征概念 = 集合FC.最终概念;
            } else {
                同步 = 服务_.存在概念服务.同步候选首次接收窗EC映射(
                    原视图, *候选, *窗口专属概念, *投影, 正文依据, 数量依据);
            }
            if (同步.状态 != P::已读取 || !同步.材料) return 失败(映射候选状态(同步.状态));
            if (同步.材料->数量项已同步) 首次数量EC项待同步.reset();
            首收窗EC映射 = std::move(同步.材料);
        }
        std::optional<新候选首次正文状态材料> 首次正文状态;
        std::optional<新候选正文已核未知前态> 正文已核未知前态;
        std::optional<新候选首次正文状态输入> 正文状态输入;
        if (首次正文概念 && 首收窗EC映射 && 首收窗EC映射->正文项已同步) {
            if (正文特征.原当前值 || !窗口专属概念 || 首收窗EC映射->窗口 != 新消息.窗口节点
                || 首收窗EC映射->专属存在概念 != *窗口专属概念 || !首收窗EC映射->待解除语义上位.empty()
                || 新消息.场景节点 != 定位.场景节点 || 正文节点 != 新消息.正文材料节点
                || 首次正文概念->正文值 != 正文节点) return 失败(S::结构不一致);
            正文状态输入 = 新候选首次正文状态输入{
                新消息.窗口节点, 新消息.场景节点, 新消息.消息节点, 新消息.正式记录时间, *正文引用};
        }
        const bool 数量可采用 = 首次数量概念 && 首次数量子特征 && 首收窗EC映射 && 首收窗EC映射->数量项已同步
            && !首次数量布局待接续 && !首次数量EC项待同步;
        if (数量可采用 && (!窗口专属概念 || 首收窗EC映射->窗口 != 新消息.窗口节点
            || 首收窗EC映射->专属存在概念 != *窗口专属概念 || !首收窗EC映射->待解除语义上位.empty()
            || 数量.原当前值 != 新特征准确值{std::int64_t{0}} || 数量.当前值 != 新特征准确值{std::int64_t{1}}
            || 首次数量子特征->父特征 != 数量.特征
            || 首次数量子特征->最终父概念 != 首次数量概念->具体概念组[0].节点))
            return 失败(S::结构不一致);
        P 数量动态状态 = P::无变化;
        std::optional<新候选首次数量动态材料> 数量动态;
        if (正文状态输入 || 数量可采用) {
            auto 状态 = 场景_.采用候选首次接收状态与数量动态(原视图, *候选, 结构.根,
                {新消息.窗口节点, 新消息.场景节点, 新消息.消息节点, 新消息.正式记录时间},
                *顶层特征.材料, 正文状态输入 ? &*正文状态输入 : nullptr,
                正文状态输入 ? &*首次正文概念 : nullptr, 数量可采用 ? &*首次数量子特征 : nullptr);
            if (状态.状态 != P::已读取) return 失败(映射候选状态(状态.状态));
            if ((状态.正文.has_value() && 状态.正文已核未知前态.has_value())
                || (状态.正文.has_value() || 状态.正文已核未知前态.has_value()) != 正文状态输入.has_value()
                || 状态.数量动态.has_value() != (状态.数量动态状态 == P::已读取)
                || (状态.数量动态状态 != P::无变化) != 数量可采用)
                return 失败(S::结构不一致);
            首次正文状态 = std::move(状态.正文);
            正文已核未知前态 = std::move(状态.正文已核未知前态);
            数量动态状态 = 状态.数量动态状态;
            数量动态 = std::move(状态.数量动态);
        }
        if (const auto 错误 = 已失效()) return {*错误};
        return {S::已读取, 新外设候选入站材料{原视图, std::move(候选), std::move(*消息读回.材料),
            接收集合特征, 实际集合特征概念, F.类型根, *旧集合值, std::move(完整成员), std::move(*集合引用),
            std::move(保持记录), *正文引用, std::move(*顶层特征.材料), std::move(*归组.材料),
            std::move(首次正文概念), 首次数量布局待接续, std::move(首次数量概念),
            std::move(首次数量子特征), std::move(首次数量EC项待同步), std::move(首收窗EC映射),
            std::move(首次正文状态), std::move(正文已核未知前态), 数量动态状态, std::move(数量动态)}};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构不一致); }
}

std::optional<稳定编码> 新_外设世界树类::获取输出队列特征类型() const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (持久只读_) {
            const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
            if (!会话 || 会话.get() != 持久只读_->会话 || !会话->读取()) return {};
            return 持久只读_->输出队列类型;
        }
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
    if (持久只读_) {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || 会话.get() != 持久只读_->会话 || !会话->读取()) return {};
        return 持久只读_->消息类型[0];
    }
    if (!有效(外设根)) return std::nullopt;
    if (!有效(消息类型[0]))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取接收消息类型", L"外设根已初始化但接收消息类型缺失");
    return 消息类型[0];
}

struct 新_外设世界树类::场景来源身份 final {
    enum class 类别 { 非本树, 网页, 词典, 正在装配 } 种类 = 类别::非本树;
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
        if (webpage) out.种类 = 场景来源身份::类别::网页;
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
    const 新场景信息& 场景材料) const {
    const auto& 成员 = 场景材料.直接成员存在组;
    if (成员.empty() || 成员.size() > 2) throw std::runtime_error("peripheral dialogue member count invalid");
    const auto 分类 = 窗口类型组(类型, 消息类型, 输出队列类型);
    const auto 读取成员角色 = [&](稳定编码 存在节点) {
        const auto 存在材料 = 服务_.存在服务.获取存在(存在节点);
        if (!存在材料) throw std::runtime_error("peripheral dialogue member unreadable");
        std::vector<新持久外设特征头> 特征组;
        特征组.reserve(存在材料->特征节点组.size());
        for (const auto 特征节点 : 存在材料->特征节点组) {
            const auto 特征 = 服务_.特征服务.获取特征(特征节点);
            const auto 根 = 特征 ? 服务_.特征概念服务.比较单特征概念(
                特征->特征概念节点, 特征->特征概念节点).特征类型根 : std::nullopt;
            if (!根) throw std::runtime_error("peripheral dialogue member feature type unreadable");
            特征组.push_back({特征节点, *根});
        }
        return 读取窗口角色(特征组, 分类);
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
    return {*窗口, 交互者};
}

新外设对话框定位 新_外设世界树类::读取窗口定位(稳定编码 场景节点) const {
    const auto 场景材料 = 场景_.获取场景(场景节点);
    if (!场景材料 || 场景材料->父场景节点 != 外设根
        || !场景材料->直接子场景组.empty() || 场景材料->特征节点组.size() != 2)
        throw std::runtime_error("peripheral dialogue scene incomplete");
    (void)读取文本特征(读取类型特征(场景材料->特征节点组, 类型[0]));
    (void)读取文本特征(读取类型特征(场景材料->特征节点组, 类型[1]));
    const auto 存在材料 = 服务_.存在服务.获取存在(区分窗口与交互者(*场景材料).first);
    if (!存在材料 || 存在材料->父存在节点
        || 存在材料->特征节点组.size() < 2 || 存在材料->特征节点组.size() > 7
        || !存在材料->子存在节点组.empty())
        throw std::runtime_error("peripheral window structure incomplete");
    std::vector<新持久外设特征头> 特征组;
    特征组.reserve(存在材料->特征节点组.size());
    for (const auto 特征节点 : 存在材料->特征节点组) {
        const auto 特征 = 服务_.特征服务.获取特征(特征节点);
        const auto 根 = 特征 ? 服务_.特征概念服务.比较单特征概念(
            特征->特征概念节点, 特征->特征概念节点).特征类型根 : std::nullopt;
        if (!根) throw std::runtime_error("peripheral window feature type unreadable");
        特征组.push_back({特征节点, *根});
    }
    const auto 结果 = 解码窗口特征定位(场景节点, 存在材料->节点,
        特征组, 窗口类型组(类型, 消息类型, 输出队列类型));
    if (!结果) throw std::runtime_error("peripheral window feature roles invalid");
    return *结果;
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
        if (读取场景来源身份(节点).种类 != 场景来源身份::类别::网页) continue;
        const auto 定位 = 读取窗口定位(节点);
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
        if (持久只读_) {
            auto [状态, 窗口组] = 读取持久窗口组已加锁();
            if (状态 != 基础持久状态::已读取) throw std::runtime_error("persistent peripheral source read failed");
            for (auto& 项 : 窗口组)
                if (项.来源.定位.窗口节点 == 窗口节点) return std::move(项.来源);
            return {};
        }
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
        if (持久只读_) {
            const auto [状态, 窗口组] = 读取持久窗口组已加锁();
            if (状态 != 基础持久状态::已读取) throw std::runtime_error("persistent peripheral scene list failed");
            std::vector<稳定编码> 场景组;
            场景组.reserve(窗口组.size());
            for (const auto& 项 : 窗口组) 场景组.push_back(项.来源.定位.场景节点);
            return 场景组;
        }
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
        if (持久只读_) {
            auto [状态, 窗口组] = 读取持久窗口组已加锁(场景节点);
            if (状态 != 基础持久状态::已读取 || 窗口组.size() > 1)
                throw std::runtime_error("persistent peripheral scene read failed");
            if (窗口组.empty()) return {};
            return std::move(窗口组.front());
        }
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
        if (持久只读_) {
            const auto [状态, 窗口组] = 读取持久窗口组已加锁();
            if (状态 != 基础持久状态::已读取) return {外设持久读取失败(状态), {}};
            for (const auto& 项 : 窗口组)
                if (项.来源.公开宿主会话 == 公开宿主会话 && 项.来源.对话框标识 == 对话框标识)
                    return {新外设事实状态::已完成, 项.来源.定位};
            return {新外设事实状态::未找到, {}};
        }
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
    if (持久只读_) return 读取持久确认已加锁(会话, 对话框).确认;
    if (!有效(外设根)) return {S::未初始化};
    const auto 定位 = 查找正式窗口(会话, 对话框);
    if (!定位) return {S::未找到};
    return 读取窗口确认(*定位, 会话, 对话框, 读取消息快照(定位->窗口节点));
}

新外设网页临时场景来源结果 新_外设世界树类::读取已确认临时场景来源(
    std::string_view 会话, std::string_view 对话框) const noexcept {
    using S = 新外设事实状态;
    if (会话.empty() || 对话框.empty()) return {{S::入口拒绝}, {}};
    try {
        std::lock_guard 锁(外设互斥);
        if (持久只读_) {
            auto 结果 = 读取持久确认已加锁(会话, 对话框);
            if (结果.确认.状态 == S::已完成 && !结果.本窗外设对端) return {{S::未就绪}, {}};
            return 结果;
        }
        const auto 确认 = 读取本次网页交互确认已加锁(会话, 对话框);
        if (确认.状态 != S::已完成) return {确认, {}};
        if (!确认.确认 || !确认.场景 || !确认.窗口) return {{S::结构不一致}, {}};

        const auto 场景材料 = 场景_.获取场景(*确认.场景);
        if (!场景材料) return {{S::结构不一致}, {}};
        const auto [窗口, 对端] = 区分窗口与交互者(*场景材料);
        if (窗口 != *确认.窗口) return {{S::结构不一致}, {}};
        if (!对端) return {{S::未就绪}, {}};
        if (场景_.查询所属场景(*对端) != 确认.场景) return {{S::结构不一致}, {}};
        return {确认, 对端};
    } catch (const std::bad_alloc&) {
        return {{S::资源失败}, {}};
    } catch (...) {
        return {{S::结构不一致}, {}};
    }
}

bool 新_外设世界树类::已绑定持久开窗确认() const noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        return 会话 && 会话->读取() && 持久只读_ && 持久只读_->会话 == 会话.get() && 有效(持久只读_->根);
    } catch (...) { return false; }
}

新外设网页交互确认结果 新_外设世界树类::明确确认持久本次网页交互(
    std::string_view 会话键, std::string_view 对话框) noexcept {
    using S = 新外设事实状态;
    using P = 基础持久状态;
    using A = 基础节点组追加状态;
    using K = 交互确认键;
    bool 已提交 = false;
    try {
        if (会话键.empty() || 对话框.empty() || !新_语言类::严格UTF8字节串有效(std::string(会话键))
            || !新_语言类::严格UTF8字节串有效(std::string(对话框))) return {S::入口拒绝};
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未就绪};
        std::unique_lock 锁(外设互斥);
        if (!持久只读_ || 持久只读_->会话 != 会话.get()) return {S::未就绪};
        if (持久开窗发布未决_) return {S::发布结果未知};
        const auto 原视图 = 会话->读取();
        if (!原视图) return {S::未就绪};
        const auto 结构 = *持久只读_;
        const auto 同源 = [&](const 新外设交互场景读取& 项) {
            return 项.来源.公开宿主会话 == 会话键 && 项.来源.对话框标识 == 对话框;
        };
        const auto [窗状态, 窗组] = 读取当前权威外设窗口组已加锁(*原视图, 结构, {});
        if (会话->读取() != 原视图) return {S::未就绪};
        if (窗状态 != P::已读取) return {外设持久读取失败(窗状态)};
        const auto 窗项 = std::ranges::find_if(窗组, 同源);
        if (窗项 == 窗组.end()) return {S::未找到};
        const auto& 定位 = 窗项->来源.定位;
        const auto& 数据 = 原视图->结构();
        const auto 窗口 = 读取消息快照(定位.窗口节点, 数据);
        const auto 键 = std::span<const 稳定编码>{结构.键}.subspan(消息字段.size(), 交互确认字段.size());
        auto 已有 = 读取窗口确认(定位, 会话键, 对话框, 窗口, 键, 数据);
        if (会话->读取() != 原视图) return {S::未就绪};
        if (已有.状态 == S::已完成) {
            已有.状态 = S::无变化;
            return 已有;
        }
        if (已有.状态 != S::未找到) return 已有;
        const auto 字段 = [&](K 项) { return 键[static_cast<std::size_t>(项)]; };
        const auto 时间 = 当前强时间().纳秒;
        if (时间 <= 0) return {S::结构不一致};
        基础节点组追加请求 请求;
        请求.预期联合节点组 = {窗口, 读取消息快照(定位.场景节点, 数据)};
        for (const auto 项 : 键) 请求.只读预期.节点组.push_back({项});
        请求.新节点组.push_back({{{字段(K::场景), 定位.场景节点}, {字段(K::窗口), 定位.窗口节点},
            {字段(K::会话), 基础值{std::string(会话键)}}, {字段(K::对话框), 基础值{std::string(对话框)}},
            {字段(K::时间), 基础值{时间}}}});
        请求.追加字段组.push_back({定位.窗口节点, 字段(K::窗口确认), 基础组内节点引用{0}});
        const auto 封存 = 会话->封存追加(请求);
        if (封存.状态 == A::资源失败) return {S::资源失败};
        if (封存.状态 != A::已完成 || !封存.片段) return {S::结构不一致};
        锁.unlock();
        const auto 提交 = 会话->提交追加(原视图, {*封存.片段});
        if (提交.持久状态 == P::发布结果未知) {
            锁.lock();
            持久开窗发布未决_ = true;
            return {S::发布结果未知};
        }
        if (提交.持久状态 == P::前提已变化 || 提交.持久状态 == P::提交占用) return {S::未就绪};
        if (提交.持久状态 == P::资源失败) return {S::资源失败};
        if (提交.持久状态 != P::已提交) return {S::结构不一致};
        已提交 = true;
        constexpr 新外设网页交互确认结果 读回失败{S::发布后内部不一致};
        if (提交.回执组.size() != 1) return 读回失败;
        const auto& 回执 = 提交.回执组.front();
        const auto& 初始 = 回执.新节点初始字段关系组();
        if (!回执.对应片段(*封存.片段) || 回执.新节点组().size() != 1
            || 初始.size() != 1 || 初始.front().size() != 5 || 回执.追加字段关系组().size() != 1)
            return 读回失败;
        锁.lock();
        const auto 后视图 = 会话->读取();
        if (!后视图 || 后视图 == 原视图 || !持久只读_ || 持久只读_->会话 != 会话.get()) return 读回失败;
        const auto [返回状态, 实际窗] = 读取当前权威外设窗口组已加锁(*后视图, 结构, 定位.场景节点);
        if (返回状态 != P::已读取 || 实际窗.size() != 1 || !同源(实际窗.front())
            || 实际窗.front().来源.定位 != 定位) return 读回失败;
        const auto& 后数据 = 后视图->结构();
        const auto 回读 = 读取窗口确认(定位, 会话键, 对话框, 读取消息快照(定位.窗口节点, 后数据), 键, 后数据);
        const auto 边 = 后数据.查询字段关系(回执.追加字段关系组().front());
        if (回读.状态 != S::已完成 || 回读.确认 != 回执.新节点组().front() || 回读.确认UTC纳秒 != 时间
            || !边 || 边->所属节点 != 定位.窗口节点 || 边->字段节点 != 字段(K::窗口确认)
            || 边->内容 != 基础字段内容{*回读.确认} || 会话->读取() != 后视图
            || 基础持久运行包::读取已绑定会话(全局基础数据集) != 会话) return 读回失败;
        return 回读;
    } catch (const std::bad_alloc&) {
        return {已提交 ? S::发布后内部不一致 : S::资源失败};
    } catch (const std::length_error&) {
        return {已提交 ? S::发布后内部不一致 : S::资源失败};
    } catch (...) {
        return {已提交 ? S::发布后内部不一致 : S::结构不一致};
    }
}

新外设网页交互确认结果 新_外设世界树类::明确确认本次网页交互(
    std::string_view 会话, std::string_view 对话框) noexcept {
    using S = 新外设事实状态;
    using B = 基础节点组追加状态;
    using K = 交互确认键;
    if (会话.empty() || 对话框.empty()) return {S::入口拒绝};
    try {
        std::unique_lock 锁(外设互斥);
        if (持久只读_ || 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            锁.unlock();
            return 明确确认持久本次网页交互(会话, 对话框);
        }
        if (!有效(外设根)) return {S::未初始化};
        const auto 定位 = 查找正式窗口(会话,对话框);
        if (!定位) return {S::未找到};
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
        return 回读;
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (...) {
        return {S::结构不一致};
    }
}

新外设对话框建立结果 新_外设世界树类::建立或取得持久对话框场景(
    std::string_view 公开宿主会话, std::string_view 对话框标识) noexcept {
    using S = 新外设事实状态;
    using P = 基础持久状态;
    using A = 基础节点组追加状态;
    using F = 新开窗特征概念准备状态;
    const std::array 身份{公开宿主会话, 对话框标识};

    bool 已提交 = false;
    try {
        if (std::ranges::any_of(身份, [](std::string_view 文本) {
            return 文本.empty() || !新_语言类::严格UTF8字节串有效(std::string(文本));
        })) return {S::入口拒绝};
        auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未就绪};
        基础持久运行包::视图 原视图;
        外设持久只读结构 结构;
        const auto 同源 = [&](const 新外设交互场景读取& 项) {
            return 项.来源.公开宿主会话 == 公开宿主会话 && 项.来源.对话框标识 == 对话框标识;
        };
        const auto 准备失败 = [](P 状态) {
            if (状态 == P::入口拒绝) return S::未就绪;
            return 外设持久读取失败(状态);
        };
        {
            std::lock_guard 锁(外设互斥);
            if (!持久只读_ || 持久只读_->会话 != 会话.get()) return {S::未就绪};
            if (持久开窗发布未决_) return {S::发布结果未知};
            原视图 = 会话->读取();
            if (!原视图) return {S::未就绪};
            结构 = *持久只读_;
            const auto [状态, 窗组] = 读取当前权威外设窗口组已加锁(*原视图, 结构, {});
            if (会话->读取() != 原视图) return {S::未就绪};
            if (状态 != P::已读取) return {准备失败(状态)};
            const auto 原窗 = std::ranges::find_if(窗组, 同源);
            if (原窗 != 窗组.end()) return {S::无变化, 原窗->来源.定位};
        }

        using K = 新_状态类::首次形成UTC键登记状态;
        const auto 键 = 服务_.状态服务.确认或登记持久状态首次形成UTC键();
        switch (键.状态) {
        case K::已存在:
        case K::已登记: break;
        case K::发布结果未知: {
            std::lock_guard 锁(外设互斥);
            持久开窗发布未决_ = true;
            return {S::发布结果未知};
        }
        case K::发布后内部不一致: return {S::发布后内部不一致};
        case K::入口拒绝:
        case K::前提已变化:
        case K::提交占用: return {S::未就绪};
        case K::资源失败: return {S::资源失败};
        case K::结构冲突: return {S::结构不一致};
        }
        if (!键.视图 || !有效(键.键)) return {S::结构不一致};
        {
            std::lock_guard 锁(外设互斥);
            if (持久开窗发布未决_) return {S::发布结果未知};
            if (会话->读取() != 键.视图 || !持久只读_ || 持久只读_->会话 != 会话.get()) return {S::未就绪};
            if (键.视图 != 原视图) {
                const auto [状态, 窗组] = 读取当前权威外设窗口组已加锁(*键.视图, 结构, {});
                if (会话->读取() != 键.视图) return {S::未就绪};
                if (状态 != P::已读取) return {准备失败(状态)};
                const auto 原窗 = std::ranges::find_if(窗组, 同源);
                if (原窗 != 窗组.end()) return {S::无变化, 原窗->来源.定位};
            }
            原视图 = 键.视图;
        }

        基础节点组追加请求 请求;
        请求.新节点组.resize(3);
        const std::array<基础组内节点引用, 3> 存在{{{0}, {1}, {2}}};
        const std::array 主体{存在[0], 存在[1]};
        const auto 时间 = 当前强时间();
        const auto 特征 = 准备开窗特征组(原视图, 身份, 存在[0], 存在[1], 请求);
        if (特征.状态 == F::输入拒绝) return {S::入口拒绝};
        if (特征.状态 == F::未绑定 || 特征.状态 == F::前提已变化) return {S::未就绪};
        if (特征.状态 == F::资源失败) return {S::资源失败};
        if (特征.状态 != F::已准备 || !特征.材料 || !特征.材料->概念.既有计数)
            return {S::结构不一致};
        const auto& 材料 = *特征.材料;
        const std::array 类型{结构.类型[0], 结构.类型[1], 结构.类型[2], 结构.类型[3],
            结构.类型[4], 结构.类型[5], 结构.消息类型[0], 结构.消息类型[1], 结构.输出队列类型};
        std::array<基础组内节点引用, 2> 专属{};
        auto 状态 = 服务_.存在概念服务.准备开窗专属概念(
            *原视图, 请求, 主体, 类型, 材料.概念.最终概念, 专属);
        if (状态 != P::已读取) return {准备失败(状态)};
        状态 = 服务_.存在服务.准备开窗存在(*原视图, 请求, 存在, 专属);
        if (状态 != P::已读取) return {准备失败(状态)};
        std::array<基础组内节点引用, 7> 首状态{};
        const std::array 取时{时间, 当前强时间(), 当前强时间(), 当前强时间()};
        std::int64_t 首次形成UTC = 0;
        状态 = 场景_.准备开窗场景(*原视图, 结构.根, 请求, 存在, 材料.特征, 取时, 首状态, 首次形成UTC);
        if (状态 != P::已读取) return {准备失败(状态)};

        const auto 封存 = 会话->封存追加(请求);
        if (封存.状态 == A::资源失败) return {S::资源失败};
        if (封存.状态 != A::已完成 || !封存.片段) return {S::结构不一致};
        const std::vector 片段组{*封存.片段, *材料.概念.既有计数};
        const auto 提交 = 会话->提交追加(原视图, 片段组);
        if (提交.持久状态 == P::发布结果未知) {
            std::lock_guard 锁(外设互斥);
            持久开窗发布未决_ = true;
            return {S::发布结果未知};
        }
        if (提交.持久状态 == P::资源失败) return {S::资源失败};
        if (提交.持久状态 == P::前提已变化 || 提交.持久状态 == P::提交占用
            || (提交.持久状态 == P::结构拒绝 && 会话->读取() != 原视图
                && (提交.结构状态 == A::预期不符 || 提交.结构状态 == A::节点不存在
                    || 提交.结构状态 == A::引用不存在))) return {S::未就绪};
        if (提交.持久状态 != P::已提交) return {S::结构不一致};
        已提交 = true;
        constexpr 新外设对话框建立结果 读回失败{S::发布后内部不一致};
        const auto& 回执 = 提交.回执组;
        if (回执.size() != 2 || !回执[0].对应片段(片段组[0]) || !回执[1].对应片段(片段组[1])
            || 回执[0].新节点组().size() != 请求.新节点组.size() || !回执[1].新节点组().empty())
            return 读回失败;
        const auto& 节点 = 回执[0].新节点组();
        const auto 场景 = 节点[存在[0].索引];
        const auto 窗口 = 节点[存在[1].索引];
        const auto 对端 = 节点[存在[2].索引];
        const auto 特征节点 = [&](std::size_t i) { return 节点[材料.特征[i].索引]; };
        const 新外设对话框定位 预期{场景, 窗口, 特征节点(2), 特征节点(3),
            特征节点(4), 特征节点(5), 特征节点(6), 特征节点(7), 特征节点(8)};

        std::lock_guard 锁(外设互斥);
        const auto 后视图 = 会话->读取();
        if (!后视图 || 后视图 == 原视图 || !持久只读_ || 持久只读_->会话 != 会话.get())
            return 读回失败;
        const auto [读状态, 窗组] = 读取当前权威外设窗口组已加锁(*后视图, 结构, 场景);
        if (读状态 != P::已读取 || 窗组.size() != 1 || !同源(窗组.front())
            || 窗组.front().来源.定位 != 预期 || 窗组.front().交互者节点 != 对端) return 读回失败;
        const auto [存在状态, 场景存在] = 服务_.存在服务.读取当前权威外设存在顶层(*后视图, 场景, false);
        if (存在状态 != P::已读取 || !场景存在) return 读回失败;
        const auto [身份状态, 身份组] = 服务_.特征服务.读取当前权威外设顶层特征(
            *后视图, 场景, 场景存在->特征组, std::span<const 稳定编码>{类型}.first(2));
        if (身份状态 != P::已读取 || 身份组.size() != 2) return 读回失败;
        for (std::size_t i = 0; i < 身份.size(); ++i) {
            const auto 项 = std::ranges::find(身份组, 类型[i], &新持久外设特征头::类型根);
            if (项 == 身份组.end() || 项->特征 != 特征节点(i)) return 读回失败;
        }
        const auto 解析引用 = [&](const auto& 引用) {
            if (const auto* 已有 = std::get_if<稳定编码>(&引用)) return *已有;
            return 节点[std::get<基础组内节点引用>(引用).索引];
        };
        const auto 空值 = 服务_.特征值服务.读取特征值保护(材料.值.空U64);
        if (空值.状态 != 新特征值保护读取状态::已读取 || !空值.信息
            || 空值.信息->物理类型 != 材料物理类型::U64数组
            || 空值.信息->材料 != 新特征值材料{std::vector<std::uint64_t>{}}) return 读回失败;
        constexpr std::array<std::size_t, 7> 首态特征顺序{0, 1, 2, 4, 6, 7, 8};
        std::array<稳定编码, 7> 首态节点{};
        for (std::size_t i = 0; i < 首状态.size(); ++i) {
            const auto j = 首态特征顺序[i];
            const auto F节点 = 特征节点(j);
            const auto E = i < 2 ? 场景 : 窗口;
            const auto FC = 解析引用(材料.概念.最终概念[j]);
            首态节点[i] = 节点[首状态[i].索引];
            const auto 态 = 服务_.状态服务.读取当前权威状态(*后视图, 首态节点[i]);
            if (态.状态 != 新状态持久读取状态::已读取 || !态.信息 || !态.信息->持久派生) return 读回失败;
            const auto& 信息 = *态.信息;
            const auto& 派生 = *信息.持久派生;
            if (信息.来源实例特征节点 != F节点 || 信息.被描述存在节点 != E || 信息.特征类型概念节点 != FC
                || 信息.强时间 != 取时[i < 4 ? 0 : i - 3] || 信息.被引用次数 != 1
                || 派生.特征类型根 != 类型[j] || 派生.发生场景 != 场景 || 派生.首次形成UTC != 首次形成UTC)
                return 读回失败;
            新持久状态来源特征 当前;
            if (服务_.特征服务.读取持久状态来源特征(*后视图, F节点, 当前) != P::已读取
                || 当前.当前值 != 信息.固定准确值) return 读回失败;
            const 新特征准确值 预期值 = i < 2 ? 新特征准确值{解析引用(材料.值.身份值[i])}
                : i < 4 ? 新特征准确值{std::int64_t{0}} : 新特征准确值{材料.值.空U64};
            if (信息.固定准确值 != 预期值) return 读回失败;
        }
        if (!场景_.核验开窗首状态列表(*后视图, 结构.根, 场景, 首态节点)) return 读回失败;
        if (会话->读取() != 后视图 || 基础持久运行包::读取已绑定会话(全局基础数据集) != 会话)
            return 读回失败;
        return {S::已完成, 窗组.front().来源.定位};
    } catch (const std::bad_alloc&) {
        return {已提交 ? S::发布后内部不一致 : S::资源失败};
    } catch (const std::length_error&) {
        return {已提交 ? S::发布后内部不一致 : S::资源失败};
    } catch (...) {
        return {已提交 ? S::发布后内部不一致 : S::结构不一致};
    }
}

新外设对话框建立结果 新_外设世界树类::建立或取得对话框场景(
    std::string_view 公开宿主会话, std::string_view 对话框标识) noexcept {
    if (公开宿主会话.empty() || 对话框标识.empty()) return {};
    try {
        std::unique_lock 锁(外设互斥);
        if (持久只读_ || 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            锁.unlock();
            return 建立或取得持久对话框场景(公开宿主会话, 对话框标识);
        }
        if (!有效(外设根)) return {新外设事实状态::未初始化, {}};
        const auto 命中 = 查找正式窗口(公开宿主会话, 对话框标识);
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
        return {新外设事实状态::已完成, 补齐消息集合(读取窗口定位(*场景材料.场景节点))};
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
std::function<void(稳定编码)> 外设事实变化端口;
// 调用者已释放外设互斥；端口调用期间持端口互斥，解除绑定等待在途投递结束。
void 投递外设事实变化(const std::vector<稳定编码>& 状态组) {
    std::lock_guard 锁(外设事实变化端口互斥);
    if (!外设事实变化端口) return;
    for (const auto 节点 : 状态组) 外设事实变化端口(节点);
}
}

// DEP-READY-WAKE B（设计4.3②）：外设接收形成状态后投递“事实变化”的端口。装配阶段在治理线程
// 启动前绑定，上下文回收前以空函数解除；端口只转交状态身份，不携带结论。
void 绑定外设世界树事实变化端口(std::function<void(稳定编码)> 端口) noexcept {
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
        投递外设事实变化(新状态组);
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
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return 新外设事实状态::未初始化;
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
        return 新外设事实状态::已完成;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录外设发送",
            L"完整写出已发生，正式发送事实发布失败，保留现场，不重发补记录。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录外设发送",
            L"完整写出已发生，正式发送事实发布失败，保留现场，不重发补记录。");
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
            auto 会话 = 读取文本特征(读取类型特征(身份.场景->特征节点组, 类型[0]));
            if (std::ranges::find(活跃会话, 会话) == 活跃会话.end()) continue;
            const auto 定位 = 读取窗口定位(场景);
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

新分界消息读取结果 新_外设世界树类::读取分界消息正文(稳定编码 节点) const {
    using 状态 = 新语言分界工程状态;
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(消息根)) return {状态::未初始化, {}, {}};
        if (!有效(节点)) return {状态::输入拒绝, {}, {}};
        std::vector<基础联合节点快照> 快照组;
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

std::vector<新外设消息信息> 新_外设世界树类::读取输出队列成员(
    const 新外设对话框定位& 定位) const {
    if (!定位.输出队列特征 || 读取窗口定位(定位.场景节点) != 定位)
        throw std::runtime_error("peripheral output queue location invalid");
    const auto 特征 = 服务_.特征服务.获取特征(*定位.输出队列特征);
    const auto* 材料节点 = 特征 && 特征->当前值
        ? std::get_if<稳定编码>(&*特征->当前值) : nullptr;
    if (!材料节点) throw std::runtime_error("peripheral output queue current material unavailable");
    return 读取输出队列材料成员(定位, *材料节点);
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
    const 新外设消息来源键& 来源, std::string_view 正文, std::optional<稳定编码> 关联问题) {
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
    请求.追加字段组.push_back({消息根, 消息字段[10], 裸节点});
    const auto 发布 = 全局基础数据集.原子追加节点组(请求);
    if (关联问题 && 发布.状态 == 基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (发布.状态 != 基础节点组追加状态::已完成)
        throw std::runtime_error("peripheral output message publication failed; status="
            + std::to_string(static_cast<unsigned>(发布.状态)));
    const auto 消息 = 读取正式消息(裸节点);
    if (!消息 || 消息->来源 != 来源 || 消息->场景节点 != 定位.场景节点
        || 消息->窗口节点 != 定位.窗口节点 || 消息->UTF8正文 != 正文 || 消息->关联问题 != 关联问题)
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
        std::lock_guard 锁(外设互斥);
        return 输出入列_已加锁(请求);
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
    if (请求.UTF8正文.empty() || (请求.关联问题 && !有效(*请求.关联问题)))
        return {新外设输出队列状态::目标不符, {}};
    const wchar_t* 阶段 = L"正式输出输入、依赖及窗口定位核验失败；保留已发生事实，不重试。";
    try {
        if (!新_语言类::严格UTF8字节串有效(请求.UTF8正文))
            return {新外设输出队列状态::目标不符, {}};
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根) || !有效(消息根))
            return {新外设输出队列状态::未初始化, {}};
        if (!场景_.是场景节点(请求.定位.场景节点))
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
        // 消息本体保留来源身份；已领取、取消或清空的记录仍占用序号。
        // 高水位只从正式记录重建，与入列共用外设锁，不维护第二计数权威。
        std::uint64_t 最大序号 = 0;
        std::set<std::uint64_t> 已有序号;
        std::optional<新外设消息信息> 同题输出;
        阶段 = L"正式输出既有消息身份与来源序号扫描失败；保留已发生事实，不重试。";
        const auto 根 = 读取消息快照(消息根);
        if (核验外设消息根字段(根, 消息根, 消息字段[10], false) != 基础结构操作状态::已完成)
            throw std::runtime_error("peripheral message root corrupt");
        for (const auto& 字段 : 根.结构.字段组) {
            if (字段.字段节点 == 消息根) continue;
            const auto 消息 = 读取正式消息(std::get<稳定编码>(字段.内容));
            if (!消息) throw std::runtime_error("peripheral message root holds invalid message");
            if (请求.关联问题 && 消息->关联问题 == 请求.关联问题) {
                if (同题输出 || 消息->场景节点 != 请求.定位.场景节点
                    || 消息->窗口节点 != 请求.定位.窗口节点 || 消息->UTF8正文 != 请求.UTF8正文)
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
            return {新外设输出队列状态::已入列, std::move(同题输出), 更新.状态节点, 更新.动态节点};
        }
        if (最大序号 == (std::numeric_limits<std::uint64_t>::max)())
            throw std::runtime_error("peripheral output source sequence exhausted");
        阶段 = L"正式输出消息建立、队列更新或状态动态读回失败；保留已发生事实，不重试。";
        return 输出入列_已加锁({请求.定位, 最大序号 + 1, 请求.UTF8正文},请求.来源动作,请求.关联问题);
    } catch (const std::bad_alloc&) {
        if (请求.关联问题) return {新外设输出队列状态::资源失败, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段);
    } catch (const std::length_error&) {
        if (请求.关联问题) return {新外设输出队列状态::资源失败, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段);
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段, 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设输出", 阶段);
    }
}

新外设输出队列结果 新_外设世界树类::输出入列_已加锁(
    const 新外设输出入列请求& 请求, std::optional<稳定编码> 来源动作, std::optional<稳定编码> 关联问题) {
    // 两个公开入口均已核验正文并持有外设互斥，此处不得再次获取同锁。
    if (!有效(外设根) || !有效(消息根))
        return {新外设输出队列状态::未初始化, {}};
    if (!场景_.是场景节点(请求.定位.场景节点))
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
            || 旧->UTF8正文 != 请求.UTF8正文 || 旧->关联问题 != 关联问题)
            return {新外设输出队列状态::目标不符, {}};
        const auto 在列 = std::find_if(成员.begin(), 成员.end(),
            [&](const auto& 项) { return 项.消息节点 == 旧->消息节点; });
        return {在列 == 成员.end() ? 新外设输出队列状态::不在队列
            : 新外设输出队列状态::已复用, std::move(*旧)};
    }
    auto 消息 = 建立输出消息(请求.定位, 来源, 请求.UTF8正文, 关联问题);
    成员.push_back(消息);
    const auto change=更新输出队列(请求.定位, 成员,来源动作);
    return {新外设输出队列状态::已入列, std::move(消息),change.状态节点,change.动态节点};
}

新外设输出队列结果 新_外设世界树类::领取输出队首(
    const 新外设对话框定位& 定位) noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return {新外设输出队列状态::未初始化, {}};
        if (!场景_.是场景节点(定位.场景节点))
            return {新外设输出队列状态::来源不存在, {}};
        if (读取窗口定位(定位.场景节点) != 定位)
            return {新外设输出队列状态::目标不符, {}};
        auto 成员 = 读取输出队列成员(定位);
        if (成员.empty()) return {新外设输出队列状态::队列为空, {}};
        auto 消息 = std::move(成员.front());
        成员.erase(成员.begin());
        更新输出队列(定位, 成员);
        return {新外设输出队列状态::已领取, std::move(消息)};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"领取外设输出队首",
            L"正式输出队列出列或读回失败，保留已发生事实，不伪称空队列。");
    }
}

新外设输出队列结果 新_外设世界树类::移除待发输出(
    const 新外设对话框定位& 定位, std::uint64_t 提交序号) noexcept {
    if (!提交序号) return {新外设输出队列状态::目标不符, {}};
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return {新外设输出队列状态::未初始化, {}};
        if (!场景_.是场景节点(定位.场景节点))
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
        return {新外设输出队列状态::已移除, std::move(消息)};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"移除待发外设输出",
            L"正式输出队列取消或读回失败，保留已发生事实。");
    }
}

新外设输出队列结果 新_外设世界树类::清空待发输出(
    const 新外设对话框定位& 定位) noexcept {
    try {
        std::lock_guard 锁(外设互斥);
        if (!有效(外设根)) return {新外设输出队列状态::未初始化, {}};
        if (!场景_.是场景节点(定位.场景节点))
            return {新外设输出队列状态::来源不存在, {}};
        if (读取窗口定位(定位.场景节点) != 定位)
            return {新外设输出队列状态::目标不符, {}};
        const auto 成员 = 读取输出队列成员(定位);
        if (!成员.empty()) 更新输出队列(定位, {});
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
