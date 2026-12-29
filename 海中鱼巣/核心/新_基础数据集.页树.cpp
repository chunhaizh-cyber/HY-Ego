#include "新_基础数据集.页树.h"

#include <algorithm>
#include <limits>
#include <set>
#include <type_traits>

namespace 海中鱼巣::基础数据 {
namespace {
constexpr std::size_t 页字节 = 页额::页字节;
constexpr std::size_t 每页项 = (页字节 - 128) / sizeof(页项);
static_assert(每页项 >= 4);

稳定码 数码(std::uint64_t 值) { return 编码器::扩展界({}, 值); }
const 稳定码& 取码(const 记录& 项) {
    return std::visit([](const auto& 值) -> const 稳定码& { return 值.编码; }, 项);
}
void 要码(const 稳定码& 码) { if (码 == 稳定码{}) throw 结论::空编码; }
void 要边类(边类 类) {
    if (类 != 边类::父子 && 类 != 边类::兄弟) throw 结论::关系类型不支持;
}
std::uint64_t 标记散列(const 直接值& 标记) {
    // 仅作候选定位。桶内必须回核类型和完整内容。
    std::uint64_t 数 = 14695981039346656037ull;
    std::visit([&](const auto& 值) {
        if constexpr (std::is_integral_v<std::decay_t<decltype(值)>>) 数 ^= static_cast<std::uint64_t>(值);
        else for (const auto 项 : 值) 数 = (数 ^ static_cast<std::uint64_t>(项)) * 1099511628211ull;
    }, 标记);
    return 数 ? 数 : 1;
}
std::uint64_t 内容大小(const 记录& 项) {
    if (const auto* 字段 = std::get_if<字段关系>(&项))
        if (const auto* 值 = std::get_if<直接值>(&字段->内容))
            return std::visit([](const auto& 量) -> std::uint64_t {
                if constexpr (std::is_integral_v<std::decay_t<decltype(量)>>) return 8;
                else return 量.size() * sizeof(量.front());
            }, *值);
    return 0;
}
键位 主键(const 稳定码& 码) { return {索引::主表, {}, {}, 码}; }

constexpr std::size_t 每值页项 = (页字节 - 128) / (sizeof(页项) + sizeof(值首) + 32);
static_assert(每值页项 >= 4);

值首 摘取(const 直接值& 内容) {
    值首 界{};
    // P2 物理标签与 C++ 变体声明顺序无关。
    std::size_t 位置{};
    auto 添字 = [&](auto 字) {
        auto 序 = static_cast<std::uint64_t>(字);
        if constexpr (std::is_signed_v<decltype(字)>) 序 ^= (std::uint64_t{1} << 63);
        for (int 位 = 56; 位 >= 0; 位 -= 8)
            界.首段[位置++] = static_cast<std::uint8_t>(序 >> 位);
    };
    std::visit([&](const auto& 值) {
        using 型 = std::decay_t<decltype(值)>;
        if constexpr (std::is_integral_v<型>) {
            static_assert(std::is_same_v<型, std::int64_t>);
            界.型 = 1;
            界.长 = 1;
            添字(值);
        } else {
            if constexpr (std::is_same_v<型, std::vector<std::int64_t>>) 界.型 = 2;
            else if constexpr (std::is_same_v<型, std::vector<std::uint64_t>>) 界.型 = 3;
            else { static_assert(std::is_same_v<型, std::string>); 界.型 = 4; }
            界.长 = 值.size();
            const auto 数 = (std::min)(值.size(), 界.首段.size() / sizeof(值.front()));
            if constexpr (std::is_same_v<型, std::string>)
                std::copy_n(reinterpret_cast<const std::uint8_t*>(值.data()), 数, 界.首段.begin());
            else for (std::size_t i = 0; i < 数; ++i) 添字(值[i]);
        }
    }, 内容);
    return 界;
}
键位 值键(const 稳定码& 键, const 直接值& 值, const 稳定码& 码 = {}) {
    return {索引::等值, 键, {}, 码, std::make_shared<值首>(摘取(值))};
}
const 直接值& 核原值(const 原件& 项, const 键位& 键) {
    const auto* 字 = 项 ? std::get_if<字段关系>(项.get()) : nullptr;
    const auto* 值 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
    if (!值 || 字->编码 != 键.码 || 字->键 != 键.首 || !键.值界 || 摘取(*值) != *键.值界)
        throw 结论::内部不一致;
    return *值;
}

// 同码改尾时，旧父界按旧根解释，新差量按本次不可变输入解释。借用关系不进入页。
using 借值表 = std::map<std::shared_ptr<const 值首>, const 直接值*, std::owner_less<>>;
struct 值序 {
    const 根引* 根{};
    用量* 计{};
    const 借值表* 借{};
    const 值首* 检索界{};
    const 直接值* 检索值{};
    const 直接值& 全值(const 键位& 键, 原件& 固定) const {
        if (检索值 && 键.值界.get() == 检索界) return *检索值;
        if (借) {
            const auto 现 = 借->find(键.值界);
            if (现 != 借->end()) return *现->second;
        }
        固定 = 页树::定位页(*根, 键.码, 计);
        return 核原值(固定, 键);
    }
    std::strong_ordering 比(const 键位& 甲, const 键位& 乙, bool 断同 = true) const {
        if (!根) return 甲 <=> 乙;
        if (!甲.值界 || !乙.值界) throw 结论::内部不一致;
        if (auto 序 = 甲.首 <=> 乙.首; 序 != 0) return 序;
        if (auto 序 = *甲.值界 <=> *乙.值界; 序 != 0) return 序;
        if (甲.值界->需原件() && 甲.值界 != 乙.值界) {
            原件 左, 右;
            const auto& A = 全值(甲, 左);
            const auto& B = 全值(乙, 右);
            if (auto 序 = A <=> B; 序 != 0) return 序;
        }
        return 断同 ? 甲.码 <=> 乙.码 : std::strong_ordering::equal;
    }
    bool operator()(const 键位& 甲, const 键位& 乙) const { return 比(甲,乙) < 0; }
};

// 队列中只有已刷稳且可重新读取的页。用短锁领取候选，释放后才检查页槽。
void 排候退(const 页引& 槽, bool 热 = false) {
    auto& 额 = *槽->预算;
    HY_L1_OBS(观测::门段 采门{观测::页额};)
    std::lock_guard 锁(额.队门);
    HY_L1_OBS(采门.取得();)
    auto& 队 = 热 ? 额.热队 : 额.冷队;
    // 不在队列锁内全扫失效的弱引用。每次入队只顺带回收队头。
    const auto 次数 = 队.size() > 2 * (额.限额 / 页字节) ? 4u : 1u;
    for (unsigned i = 0; i < 次数 && !队.empty(); ++i) {
        if (!队.front().expired()) {
            if (次数 == 1) break;
            队.emplace_back(队.front());
        }
        队.pop_front();
    }
    队.emplace_back(槽);
}
void 占用页(const std::shared_ptr<页额>& 额, 页& 块, std::uint64_t 量, const 用量* 计 = nullptr) {
    if (量 > 额->限额) throw 结论::资源失败;
    std::size_t 剩 = 0;
    bool 初 = true;
    for (;;) {
        auto 已 = 额->已用.load();
        if (已 <= 额->限额 - 量) {
            if (!额->已用.compare_exchange_weak(已, 已+量)) continue;
            块.预算 = 额;
            块.占额 = 量;
            return;
        }
        if (页额::限驻留 && 页额::限驻留 == 额.get()) throw 页额::需另备{};
        页引 槽;
        bool 热;
        {
            HY_L1_OBS(观测::门段 采门{观测::页额};)
            std::lock_guard 锁(额->队门);
            HY_L1_OBS(采门.取得();)
            if (初) { 剩 = (额->冷队.size() + 额->热队.size()) * 2; 初 = false; }
            if (!剩 || (额->冷队.empty() && 额->热队.empty())) {
                // 仅此处是附加比对的驻留压力。单页超限、介质异常等仍按原错误交付。
                if (计 && 计->可撤比对) throw 预算耗尽{};
                throw 结论::资源失败;
            }
            --剩;
            热 = 额->冷队.empty() || 额->热队.size() > (额->限额 / 页字节) * 3 / 4;
            auto& 队 = 热 ? 额->热队 : 额->冷队;
            槽 = 队.front().lock();
            队.pop_front();
        }
        if (!槽) continue;
        固定页 退;
        HY_L1_OBS(观测::门段 采门{观测::页门};)
        std::unique_lock 锁(槽->装载门, std::try_to_lock);
        HY_L1_OBS(if (锁) 采门.取得(); else 观测::加(观测::淘汰忙);)
        if (!锁 || 槽->再访) {
            if (锁) 槽->再访 = false;
            排候退(槽, 锁.owns_lock() || 热);
            continue;
        }
        if (槽->地址.族 != 文件族::页) throw 结论::内部不一致;
        退.swap(槽->驻留);
        HY_L1_OBS(if (退) 观测::加(观测::换出);)
    }
}
页引 冷槽(const std::shared_ptr<页额>& 额, const 帧位& 址) {
    if (址.族 != 文件族::页) throw 结论::恢复证据冲突;
    auto 槽 = std::make_shared<页槽>();
    槽->预算 = 额;
    槽->地址 = 址;
    return 槽;
}
字节串 读取页体(介质& 盘, const 帧位& 起, std::uint64_t 限, 用量* 计 = nullptr,
    介质::页核读* 本批 = nullptr) {
    帧位 位 = 起;
    字节串 出;
    稳定码 预期;
    do {
        if (位.组 != 起.组 || 位.帧序 != 预期) throw 结论::恢复证据冲突;
        if (计 && 预期 != 稳定码{}) 计->取();
        auto 数据 = 盘.读完整帧(位, 本批);
        字节段 段(数据);
        位 = 介质::读定位(段);
        if (位.族 != 文件族{} && 位.族 != 文件族::溢出) throw 结论::恢复证据冲突;
        if (段.empty() || 段.size() > 页字节 || 段.size() > 限 - 出.size()) throw 结论::资源失败;
        出.insert(出.end(), 段.begin(), 段.end());
        预期 = 编码器::扩展界(预期, 1);
    } while (位.族 != 文件族{});
    return 出;
}
// 额度随不可变原件的实际寿命归还，变化页共用未变记录时不重复扣费。
原件 计入原件(const std::shared_ptr<页额>& 预算, 原件 值, const 用量* 计 = nullptr) {
    struct 留存 { 原件 载荷; 页 费用; };
    auto 持有 = std::make_shared<留存>();
    占用页(预算, 持有->费用, sizeof(记录) + 内容大小(*值), 计);
    持有->载荷 = std::move(值);
    return 原件(持有, 持有->载荷.get());
}

固定页 解页(const 页引& 槽, 用量* 计) {
    // 恢复独占、普通遍历和无计量单页分别限定句柄寿命。逐帧核验和预算计费不变。
    介质::页核读 单页;
    auto& 恢复 = 槽->预算->恢复读口;
    auto 数据 = 读取页体(*槽->预算->盘, 槽->地址, 槽->预算->限额, 计, 恢复 ? &*恢复 : (计 ? &计->读口 : &单页));
    字节段 段(数据);
    const auto 数 = 编码器::编码读入计数(段);
    if (!数 || 数 > 每页项 || 段.empty() || 段.front() > 3) throw 结论::恢复证据冲突;
    const bool 分支 = (段.front() & 1) != 0;
    const bool 值页 = (段.front() & 2) != 0;
    if (值页 && 数 > 每值页项) throw 结论::恢复证据冲突;
    段 = 段.subspan(1);
    std::vector<稳定码> 段表;
    if (分支) {
        const auto 种数 = 编码器::编码读入计数(段);
        if (!种数 || 种数 > 数) throw 结论::恢复证据冲突;
        段表.reserve(种数);
        for (std::uint64_t i = 0; i < 种数; ++i) {
            auto 号 = 编码器::编码读入(段);
            if (号 == 稳定码{} || (i && 段表.back() >= 号)) throw 结论::恢复证据冲突;
            段表.push_back(号);
        }
    }
    auto 读四 = [&]() {
        if (段.size() < 4) throw 结论::材料不完整;
        std::uint32_t 字{};
        for (auto 值 : 段.first(4)) 字 = (字 << 8) | 值;
        段 = 段.subspan(4);
        return 字;
    };
    auto 块 = std::make_shared<页>();
    块->续帧 = (数据.size() - 1) / (页字节 - 384);
    块->项.reserve(数);
    std::uint64_t 量 = 页字节;
    for (std::uint64_t 次 = 0; 次 < 数; ++次) {
        if (段.empty() || (值页 ? 段.front() != static_cast<unsigned>(索引::等值) :
            段.front() > static_cast<unsigned>(索引::自键))) throw 结论::恢复证据冲突;
        页项 项;
        项.键.表 = static_cast<索引>(段.front());
        段 = 段.subspan(1);
        编码器::编码读入(段, 项.键.首, 项.键.次, 项.键.码);
        if (项.键.码 == 稳定码{}) throw 结论::恢复证据冲突;
        if (值页) {
            if (项.键.首 == 稳定码{} || 项.键.次 != 稳定码{} || 段.empty() ||
                段.front() < 1 || 段.front() > 4) throw 结论::恢复证据冲突;
            auto 界 = std::make_shared<值首>();
            界->型 = 段.front();
            段 = 段.subspan(1);
            界->长 = 编码器::编码读入计数(段);
            if ((界->型 == 1 && 界->长 != 1) || 段.size() < 界->首段.size()) throw 结论::恢复证据冲突;
            std::copy_n(段.begin(), 界->首段.size(), 界->首段.begin());
            段 = 段.subspan(界->首段.size());
            项.键.值界 = std::move(界);
        } else if (次 && 项.键 <= 块->项.back().键) throw 结论::恢复证据冲突;
        if (分支) {
            帧位 子{文件族::页};
            const auto 号 = 读四();
            if (号 >= 段表.size()) throw 结论::恢复证据冲突;
            子.段 = 段表[号];
            子.偏移 = 读四();
            子.组 = 编码器::编码读入(段);
            const auto 长 = 编码器::编码读入计数(段);
            if (子.组 > 槽->地址.组 || !长 || 长 > 页字节 || 子.偏移 > (1u << 30) - 长 ||
                (子.段 == 槽->地址.段 && 子.偏移 >= 槽->地址.偏移) || 段.size() < 子.校验.size())
                throw 结论::恢复证据冲突;
            子.长度 = static_cast<std::uint32_t>(长);
            std::copy_n(段.begin(), 子.校验.size(), 子.校验.begin());
            段 = 段.subspan(子.校验.size());
            项.子 = 冷槽(槽->预算, 子);
        } else if (项.键.表 == 索引::主表) {
            if (段.empty()) throw 结论::材料不完整;
            项.值 = std::make_shared<记录>(编码器::编码读入(段, static_cast<种类>(段.front())));
            if (主键(取码(*项.值)) != 项.键) throw 结论::恢复证据冲突;
            if (std::holds_alternative<节点>(*项.值)) {
                if (段.empty() || 段.front() > 1) throw 结论::恢复证据冲突;
                项.启用等值索引 = 段.front() != 0;
                段 = 段.subspan(1);
            }
            项.值 = 计入原件(槽->预算, std::move(项.值), 计);
        }
        块->项.push_back(std::move(项));
    }
    if (!段.empty()) throw 结论::恢复证据冲突;
    占用页(槽->预算, *块, 量, 计);
    return 块;
}
struct 页段已满 {};
帧位 写页(介质& 盘, const 页引& 槽, const 稳定码& 序,
    std::vector<std::pair<页引, 帧位>>& 待确认, std::size_t 限页) {
    if (!槽) return {};
    固定页 块;
    {
        HY_L1_OBS(观测::门段 采门{观测::页门};)
        std::lock_guard 锁(槽->装载门);
        HY_L1_OBS(采门.取得();)
        if (槽->地址.族 == 文件族::页) return 槽->地址;
        块 = 槽->驻留;
    }
    if (!块 || 块->项.empty()) throw 结论::内部不一致;
    if (待确认.size() >= 限页) throw 页段已满{};
    字节串 出;
    编码器::编码写出(出, 块->项.size());
    const bool 分支 = static_cast<bool>(块->项.front().子);
    const bool 值页 = 块->项.front().键.表 == 索引::等值;
    出.push_back(static_cast<std::uint8_t>((分支 ? 1 : 0) | (值页 ? 2 : 0)));
    std::vector<帧位> 子表;
    std::map<稳定码, std::uint32_t> 段表;
    if (分支) {
        子表.reserve(块->项.size());
        for (const auto& 项 : 块->项) {
            auto 地址 = 写页(盘, 项.子, 序, 待确认, 限页);
            if (地址.族 != 文件族::页 || 地址.帧序 != 稳定码{}) throw 结论::内部不一致;
            段表.try_emplace(地址.段);
            子表.push_back(std::move(地址));
        }
        编码器::编码写出(出, 段表.size());
        std::uint32_t 位{};
        for (auto& [段, 号] : 段表) { 号 = 位++; 编码器::编码写出(出, 段); }
    }
    auto 写四 = [&](std::uint32_t 值) {
        for (int 位 = 24; 位 >= 0; 位 -= 8) 出.push_back(static_cast<std::uint8_t>(值 >> 位));
    };
    std::size_t 次{};
    for (const auto& 项 : 块->项) {
        出.push_back(static_cast<std::uint8_t>(项.键.表));
        编码器::编码写出(出, 项.键.首, 项.键.次, 项.键.码);
        if (值页 != static_cast<bool>(项.键.值界)) throw 结论::内部不一致;
        if (值页) {
            const auto& 界 = *项.键.值界;
            出.push_back(界.型);
            编码器::编码写出(出, 界.长);
            出.insert(出.end(), 界.首段.begin(), 界.首段.end());
        }
        if (分支) {
            const auto& 子 = 子表[次++];
            写四(段表.at(子.段));
            写四(子.偏移);
            编码器::编码写出(出, 子.组);
            编码器::编码写出(出, 子.长度);
            出.insert(出.end(), 子.校验.begin(), 子.校验.end());
        } else if (项.值) {
            编码器::编码写出(出, *项.值);
            if (std::holds_alternative<节点>(*项.值)) 出.push_back(项.启用等值索引 ? 1 : 0);
        }
    }
    if (待确认.size() >= 限页) throw 页段已满{};
    帧位 后;
    constexpr std::size_t 切片 = 页字节 - 384;
    for (auto 余 = 1 + (出.size()-1) / 切片; 余; --余) {
        const auto 起 = (余-1) * 切片;
        字节串 帧;
        介质::写定位(帧, 后);
        帧.insert(帧.end(), 出.begin()+起, 出.begin()+(std::min)(起+切片, 出.size()));
        后 = 盘.写完整帧(余 == 1 ? 文件族::页 : 文件族::溢出, 序, 编码器::扩展界({}, 余-1), 帧);
        if (后.长度 > 页字节) throw 结论::资源失败;
    }
    待确认.emplace_back(槽, 后);
    HY_L1_OBS(观测::加(观测::写页);)
    return 后;
}

using 页列 = std::vector<页项>;
struct 槽变 { std::optional<原件> 后; bool 需旧{}, 启用等值索引{}; };
using 差量 = std::map<键位, 槽变, 值序>;
页列 装页(页列&& 材料, const std::shared_ptr<页额>& 额度) {
    页列 层;
    if (材料.empty()) return 层;
    const auto 容量 = 材料.front().键.值界 ? 每值页项 : 每页项;
    const auto 页数 = 1 + (材料.size() - 1) / 容量;
    const auto 宽 = 1 + (材料.size() - 1) / 页数;
    层.reserve(页数);
    for (std::size_t 首 = 0; 首 < 材料.size();) {
        auto 块 = std::make_shared<页>();
        const auto 候选末 = 首 + (std::min)(宽, 材料.size() - 首);
        占用页(额度, *块, 页字节);
        std::uint64_t 已装{};
        auto 末 = 首;
        for (; 末 < 候选末; ++末) {
            const auto& 项 = 材料[末];
            const auto& 键 = 项.键;
            const auto 量 = 2 + 编码器::编码长度(键.首, true) + 编码器::编码长度(键.次, true)
                + 编码器::编码长度(键.码, true) + (项.值 ? 编码器::编码长度(*项.值) : 0)
                + (键.值界 ? 43u : 0u) + (项.值 && std::holds_alternative<节点>(*项.值) ? 1u : 0u);
            // 长值单独成叶，避免相邻小项变更时反复重写整个长值组。
            if (!项.子 && 末 > 首 && 已装 + 量 + 4 > 页字节 - 384) break;
            已装 += 量;
        }
        块->续帧 = (已装 + (末 - 首 >= 128 ? 2 : 1)) / (页字节 - 384);
        块->项.assign(std::make_move_iterator(材料.begin() + 首), std::make_move_iterator(材料.begin() + 末));
        auto 槽 = std::make_shared<页槽>();
        槽->预算 = 额度;
        槽->驻留 = 块;
        if (额度->盘) {
            槽->待落 = 页字节 * (1 + 块->续帧);
            HY_L1_OBS(const auto 前量 = )
            额度->待落页量.fetch_add(槽->待落);
            HY_L1_OBS(观测::峰(观测::脏页预算, 前量 + 槽->待落);)
        }
        层.push_back({块->项.back().键, {}, std::move(槽)});
        HY_L1_OBS(观测::加(观测::新页); 观测::加(观测::新页项, 块->项.size());)
        首 = 末;
    }
    return 层;
}

// 一次按有序差量分派，每个受影响的父路径只复制一次。
页列 合页(const 页引& 旧槽, 差量::const_iterator 首, 差量::const_iterator 末,
    const std::shared_ptr<页额>& 额度, std::vector<页引>* 退出, const 值序& 次序) {
    const auto 旧 = 页树::定位页(旧槽);
    // 只记录实际替换的路径，不递归退役仍由新根共享的分支。
    if (旧槽 && 退出) 退出->push_back(旧槽);
    页列 结果;
    if (旧 && 旧->项.front().子) {
        for (const auto& 槽 : 旧->项) {
            auto 界 = 首;
            if (&槽 == &旧->项.back()) 界 = 末;
            else while (界 != 末 && 次序.比(界->first, 槽.键) <= 0) ++界;
            if (首 == 界) {
                结果.push_back(槽);
                HY_L1_OBS(观测::加(观测::复制旧项);)
            }
            else {
                auto 子层 = 合页(槽.子, 首, 界, 额度, 退出, 次序);
                结果.insert(结果.end(), std::make_move_iterator(子层.begin()), std::make_move_iterator(子层.end()));
            }
            首 = 界;
        }
    } else {
        std::size_t 位{};
        const auto 数 = 旧 ? 旧->项.size() : 0;
        auto 复用至 = [&](std::size_t 终) {
            if (终 > 位) {
                结果.insert(结果.end(), 旧->项.begin() + 位, 旧->项.begin() + 终);
                HY_L1_OBS(观测::加(观测::复制旧项, 终 - 位);)
                位 = 终;
            }
        };
        while (首 != 末) {
            // 长公共前缀可能需要按码取原件。窄写在旧叶中二分，避免逐个回取。
            if (位 < 数 && 首->first.值界 && 首->first.值界->需原件()) {
                auto 终 = std::lower_bound(旧->项.begin() + 位, 旧->项.end(), 首->first,
                    [&](const 页项& 项, const 键位& 键) { return 次序(项.键, 键); });
                复用至(终 - 旧->项.begin());
            } else {
                auto 终 = 位;
                while (终 < 数 && 次序(旧->项[终].键, 首->first)) ++终;
                复用至(终);
            }
            const bool 原有 = 位 < 数 && 次序.比(旧->项[位].键, 首->first) == 0;
            if (首->second.需旧 != 原有) throw 结论::内部不一致;
            if (原有) ++位;
            if (首->second.后) 结果.push_back({首->first, *首->second.后, {}, 首->second.启用等值索引});
            ++首;
        }
        复用至(数);
    }
    auto 层 = 装页(std::move(结果), 额度);
    HY_L1_OBS(if (旧 && 层.size() > 1) {
        观测::加(旧->项.front().子 ? 观测::分裂枝 : 观测::分裂叶);
        观测::加(观测::新兄弟, 层.size() - 1);
    })
    return 层;
}
}

页::~页() { if (预算) 预算->已用.fetch_sub(占额); }

页树::页树(std::uint64_t 字节) : 预算(std::make_shared<页额>()) {
    if (字节 < 8 * 页字节) throw 结论::资源失败;
    预算->限额 = (字节 / 页字节 - 字节 / 页字节 / 8) * 页字节;
}

根引 页树::固定当前根() const {
    HY_L1_OBS(观测::门段 采门{观测::取根};)
    std::shared_lock 取根(门);
    HY_L1_OBS(采门.取得();)
    return 当前;
}

固定页 页树::定位页(const 页引& 槽, 用量* 计, const 键位* 父界) {
    if (!槽) return {};
    if (计) 计->取();
    auto 核界 = [&](const 固定页& 块) {
        if (父界 && 块->项.back().键 != *父界) throw 结论::恢复证据冲突;
    };
    HY_L1_OBS(观测::门段 采门{观测::页门};)
    std::unique_lock 锁(槽->装载门, std::defer_lock);
    if (页额::限驻留 && 页额::限驻留 == 槽->预算.get()) {
        if (!锁.try_lock()) throw 页额::需另备{};
    } else 锁.lock();
    HY_L1_OBS(采门.取得();)
    if (槽->驻留) {
        HY_L1_OBS(观测::加(观测::页驻留);)
        if (槽->地址.族 == 文件族::页) 槽->再访 = true;
        if (计) 计->取(槽->驻留->续帧);
        核界(槽->驻留);
        return 槽->驻留;
    }
    auto 块 = 槽->在途.lock();
    HY_L1_OBS(if (块) 观测::加(观测::在途复用);)
    if (!块) {
        if (页额::限驻留 && 页额::限驻留 == 槽->预算.get()) throw 页额::需另备{};
        HY_L1_OBS(观测::加(观测::解页); 观测::分段 计解页{观测::解页时};)
        块 = 解页(槽, 计);
    }
    else if (计) 计->取(块->续帧);
    核界(块);
    排候退(槽);
    槽->在途 = 块;
    槽->驻留 = 块;
    return 块;
}

根引 页树::定位页(const 帧位& 地址, const 稳定码& 序, const 帧位& 值址) const {
    auto 根 = std::make_shared<树根>();
    if (地址.族 != 文件族{}) 根->顶 = 冷槽(预算, 地址);
    if (值址.族 != 文件族{}) 根->值顶 = 冷槽(预算, 值址);
    根->序 = 序;
    return 根;
}

void 用量::取(std::uint64_t 数) {
    if (数 > 上限 - 页数) throw 预算耗尽{};
    页数 += 数;
}

const 页项* 遍历::下项(const 页引& 顶, const 键位& 起, bool 跳过起) {
    if (!顶) return nullptr;
    if (路.empty()) {
        const 值序 次序{值根, 计, nullptr, 起.值界.get(), 查值};
        auto 块 = 页树::定位页(顶, 计);
        if (bool(块->项.front().键.值界) != bool(值根)) throw 结论::恢复证据冲突;
        while (块) {
            auto 位 = 跳过起 ? std::upper_bound(块->项.begin(), 块->项.end(), 起,
                [&](const 键位& 键, const 页项& 项) { return 次序(键, 项.键); }) :
                std::lower_bound(块->项.begin(), 块->项.end(), 起,
                [&](const 页项& 项, const 键位& 键) { return 次序(项.键, 键); });
            if (位 == 块->项.end()) { 路.clear(); return nullptr; }
            路.emplace_back(块, 位 - 块->项.begin());
            if (!位->子) return &*位;
            块 = 页树::定位页(位->子, 计, &位->键);
        }
    }
    while (!路.empty()) {
        auto& [块, 位] = 路.back();
        if (++位 == 块->项.size()) { 路.pop_back(); continue; }
        const auto* 槽 = &块->项[位];
        while (槽->子) {
            路.emplace_back(页树::定位页(槽->子, 计, &槽->键), 0);
            槽 = &路.back().first->项.front();
        }
        return 槽;
    }
    return nullptr;
}

namespace {
原件 定位主项(const 根引& 根, const 稳定码& 码, 用量* 页数, bool* 启用) {
    要码(码);
    auto 块 = 页树::定位页(根->顶, 页数);
    const auto 键 = 主键(码);
    while (块) {
        const auto 位 = std::lower_bound(块->项.begin(), 块->项.end(), 键,
            [](const 页项& 项, const 键位& 目标) { return 项.键 < 目标; });
        if (位 == 块->项.end()) break;
        if (位->子) { 块 = 页树::定位页(位->子, 页数, &位->键); continue; }
        if (位->键 != 键) break;
        if (!位->值 || 取码(*位->值) != 码) throw 结论::内部不一致;
        if (启用) *启用 = 位->启用等值索引;
        return 位->值;
    }
    return {};
}
}
原件 页树::定位页(const 根引& 根, const 稳定码& 码, 用量* 页数) {
    return 定位主项(根, 码, 页数, nullptr);
}
bool 页树::有序键(const 根引& 根, const 稳定码& 码, 用量* 计) {
    bool 启用{};
    const auto 主 = 定位主项(根, 码, 计, &启用);
    if (!主) throw 结论::对象未找到;
    if (!std::holds_alternative<节点>(*主)) throw 结论::对象类别不符;
    return 启用;
}

std::vector<键位> 页树::记录键(const 记录& 项) {
    std::vector<键位> 键;
    键.reserve(6);
    键.push_back(主键(取码(项)));
    if (auto 边 = std::get_if<外部关系>(&项)) {
        要边类(边->类型);
        const auto 类 = 数码(static_cast<std::uint8_t>(边->类型));
        键.push_back({索引::源边, 边->源, 类, 边->编码});
        键.push_back({索引::目标边, 边->目标, 类, 边->编码});
    } else if (auto 字段 = std::get_if<字段关系>(&项)) {
        键.push_back({索引::所属, 字段->宿主, 字段->键, 字段->编码});
        键.push_back({索引::键消费, 字段->键, {}, 字段->编码});
        if (auto 指向 = std::get_if<稳定码>(&字段->内容)) {
            键.push_back({索引::目标, 字段->键, *指向, 字段->编码});
            键.push_back({索引::入向, *指向, {}, 字段->编码});
        } else if (字段->宿主 == 字段->键) {
            const auto& 值 = std::get<直接值>(字段->内容);
            键.push_back({索引::自键, 数码(值.index()+1), 数码(标记散列(值)), 字段->编码});
        }
    }
    return 键;
}

namespace {
void 验限定(const 限定& 约束) {
    if (const auto* 位置 = std::get_if<字段内容>(&约束)) {
        if (auto 码 = std::get_if<稳定码>(位置)) 要码(*码);
    } else {
        auto& 段 = std::get<整数区间>(约束);
        if ((!段.下界 && !段.上界) || (段.下界 && 段.上界 && *段.下界 > *段.上界)) throw 结论::入口非法;
    }
}
const 直接值* 精确值(const 限定& 条) {
    const auto* 内容 = std::get_if<字段内容>(&条);
    return 内容 ? std::get_if<直接值>(内容) : nullptr;
}
bool 匹配(const 字段内容& 内容, const 限定& 约束) {
    if (const auto* 值 = std::get_if<字段内容>(&约束)) return 内容 == *值;
    const auto& 段 = std::get<整数区间>(约束);
    const auto* 原 = std::get_if<直接值>(&内容);
    const auto* 整数 = 原 ? std::get_if<std::int64_t>(原) : nullptr;
    return 整数 && (!段.下界 || *整数 > *段.下界 || (段.包含下界 && *整数 == *段.下界)) &&
        (!段.上界 || *整数 < *段.上界 || (段.包含上界 && *整数 == *段.上界));
}
原件 要记录(const 根引& 根, const 稳定码& 码, 种类 类, 用量& 页数) {
    if (类 != 种类::节点 && 类 != 种类::边 && 类 != 种类::字段) throw 结论::入口非法;
    auto 值 = 页树::定位页(根, 码, &页数);
    if (!值) throw 结论::对象未找到;
    if (值->index() + 1 != static_cast<std::size_t>(类)) throw 结论::对象类别不符;
    return 值;
}
bool 同域(const 键位& 键, const 前缀& 域) {
    return 键.表 == 域.表 && 键.首 == 域.首 && (域.次 == 稳定码{} || 键.次 == 域.次);
}
原件 回核(const 根引& 根, const 键位& 键, 用量& 页数) {
    auto 原 = 页树::定位页(根, 键.码, &页数);
    if (原) {
        if (const auto* 边 = std::get_if<外部关系>(原.get())) {
            if (键.次 == 数码(static_cast<unsigned>(边->类型)) &&
                ((键.表 == 索引::源边 && 键.首 == 边->源) || (键.表 == 索引::目标边 && 键.首 == 边->目标)))
                return 原;
        } else if (const auto* 字段 = std::get_if<字段关系>(原.get())) {
            const auto* 目标 = std::get_if<稳定码>(&字段->内容);
            switch (键.表) {
            case 索引::所属: if (键.首 == 字段->宿主 && 键.次 == 字段->键) return 原; break;
            case 索引::目标: if (目标 && 键.首 == 字段->键 && 键.次 == *目标) return 原; break;
            case 索引::入向: if (目标 && 键.首 == *目标 && 键.次 == 稳定码{}) return 原; break;
            case 索引::键消费: if (键.首 == 字段->键 && 键.次 == 稳定码{}) return 原; break;
            case 索引::自键: if (!目标 && 字段->宿主 == 字段->键 && 页树::记录键(*原).back() == 键) return 原; break;
            case 索引::等值: 核原值(原, 键); return 原;
            default: break;
            }
        }
    }
    throw 结论::内部不一致;
}
std::uint64_t 交付量(const 命中& 项) {
    auto 量 = 编码器::编码长度(项.编码) + 1;
    if (项.对应节点) 量 += 编码器::编码长度(*项.对应节点);
    if (项.全项) 量 += 编码器::编码长度(*项.全项);
    for (const auto& 值 : 项.条件项) 量 += 编码器::编码长度(值);
    for (const auto& 值 : 项.附带) 量 += 编码器::编码长度(值);
    return 量;
}
}

void 页树::扫描范围(const 读取项& 项) {
    for (auto& 条 : 项.同宿主) { 要码(条.键); 验限定(条.条件); }
    std::visit([](const auto& 值) {
        using 类 = std::decay_t<decltype(值)>;
        if constexpr (std::is_same_v<类, 邻接项>) {
            要码(值.起点);
            要边类(值.类型);
            if (值.朝向 != 方向::出向 && 值.朝向 != 方向::入向) throw 结论::入口非法;
            if (值.对端) 要码(*值.对端);
        } else if constexpr (std::is_same_v<类, 宿主字段项>) {
            要码(值.宿主); 要码(值.键);
            if (值.条件) 验限定(*值.条件);
        } else if constexpr (std::is_same_v<类, 目标引用项>) {
            要码(值.目标);
            if (值.键) 要码(*值.键);
        } else if constexpr (std::is_same_v<类, 闭包项>) 要码(值.目标);
        else if constexpr (std::is_same_v<类, 逆查项>) {
            要码(值.键); 验限定(值.条件);
            if (值.要求有序定位 && !精确值(值.条件)) throw 结论::入口非法;
        }
    }, 项.范围);
    if (std::holds_alternative<闭包项>(项.范围) && (!项.同宿主.empty() || !项.附带键.empty()))
        throw 结论::入口非法;
}

void 页树::流式核对(const 记录& 项) {
    要码(取码(项));
    if (auto* 边 = std::get_if<外部关系>(&项)) {
        要码(边->源); 要码(边->目标); 要边类(边->类型);
    } else if (auto* 字段 = std::get_if<字段关系>(&项)) {
        要码(字段->宿主); 要码(字段->键);
        if (auto* 引 = std::get_if<稳定码>(&字段->内容)) 要码(*引);
    }
}

// 在单根上逐项消费，一次只保留当前驱动项和必要投影。
struct 取项器 {
    const 根引& 根;
    const 读取项& 请求;
    const 窗口* 界;
    进度 统计;
    遍历 路;
    std::vector<前缀> 域;
    std::size_t 分支{};
    原件 单件;
    键位 起键;
    bool 排除起{};
    用量 附页;
    bool 仅判{};
    std::set<前缀>* 依赖{};
    std::uint64_t 待交字节{};
    bool 条件超额{};

    取项器(const 根引& 本根, const 读取项& 项, const 窗口* 限额 = nullptr, bool 核验 = false)
        : 根(本根), 请求(项), 界(限额), 仅判(核验) {
        路.计 = &附页;
        页树::扫描范围(请求);
        if (界) {
            if (!界->检查项 || !界->检查页 || !界->读取字节 || !界->返回项 || !界->返回字节)
                throw 结论::入口非法;
            if (界->下界) 要码(*界->下界);
            if (界->上界) 要码(*界->上界);
            if (界->下界 && 界->上界 && *界->上界 < *界->下界) throw 结论::入口非法;
            附页.上限 = (std::min)(界->检查页, 界->读取字节 / 页字节);
        }
        auto 核节点 = [&](const 稳定码& 码) { 要记录(根, 码, 种类::节点, 附页); };
        for (auto& 附 : 请求.附带键) 核节点(附);
        for (auto& 附 : 请求.同宿主) 核节点(附.键);
        std::visit([&](const auto& 值) {
            using 类 = std::decay_t<decltype(值)>;
            if constexpr (std::is_same_v<类, 按码项>) {
                单件 = 要记录(根, 值.编码, 值.类别, 附页);
                if (值.类别 == 种类::边 && (!请求.同宿主.empty() || !请求.附带键.empty())) throw 结论::入口非法;
            } else if constexpr (std::is_same_v<类, 邻接项>) {
                核节点(值.起点);
                if (值.对端) 核节点(*值.对端);
                域.push_back({值.朝向 == 方向::出向 ? 索引::源边 : 索引::目标边, 值.起点, 数码(static_cast<unsigned>(值.类型))});
            } else if constexpr (std::is_same_v<类, 宿主字段项>) {
                核节点(值.宿主); 核节点(值.键);
                域.push_back({索引::所属, 值.宿主, 值.键});
            } else if constexpr (std::is_same_v<类, 目标引用项>) {
                核节点(值.目标);
                if (值.键) { 核节点(*值.键); 域.push_back({索引::目标, *值.键, 值.目标}); }
                else 域.push_back({索引::入向, 值.目标, {}});
            } else if constexpr (std::is_same_v<类, 闭包项>) {
                核节点(值.目标);
                for (auto 表 : {索引::所属, 索引::入向, 索引::键消费, 索引::源边, 索引::目标边})
                    域.push_back({表, 值.目标, {}});
            } else if constexpr (std::is_same_v<类, 自键项>) {
                域.push_back({索引::自键, 数码(值.标记.index()+1), 数码(标记散列(值.标记))});
            } else if constexpr (std::is_same_v<类, 逆查项>) {
                const bool 启用 = 页树::有序键(根, 值.键, &附页);
                if (!启用 && 值.要求有序定位) throw 结论::必要前提变化;
                if (const auto* 查 = 精确值(值.条件); 启用 && 查) {
                    路.值根 = &根;
                    路.查值 = 查;
                    域.push_back({索引::等值, 值.键, {}});
                } else 域.push_back({索引::键消费, 值.键, {}});
            } else throw 结论::入口非法;
        }, 项.范围);
        if (域.empty()) {
            if (界) throw 结论::入口非法;
            return;
        }
        if (路.查值) 起键 = 值键(域.front().首, *路.查值);
        else 起键 = {域.front().表, 域.front().首, 域.front().次, {}};
        if (!界) return;
        if (界->下界 && 域.size() == 1) 起键.码 = *界->下界;
        if (!界->上次) return;
        const auto& 续 = *界->上次;
        const auto& 键 = 续.最后完成键;
        if (续.原范围 != 项 || 续.下界 != 界->下界 || 续.上界 != 界->上界 || 键.empty() || 键.size() > 2)
            throw 结论::入口非法;
        const auto 序号 = 续.次序 & 15u;
        const auto 边种 = 续.次序 >> 4;
        while (分支 < 域.size() && static_cast<unsigned>(域[分支].表) != 序号) ++分支;
        if (分支 == 域.size()) throw 结论::入口非法;
        const auto& 本域 = 域[分支];
        const bool 复合 = 域.size() > 1 && 本域.表 == 索引::所属;
        const bool 跨边类 = 域.size() > 1 && (本域.表 == 索引::源边 || 本域.表 == 索引::目标边);
        if (跨边类 ? (边种 != 1 && 边种 != 2) : 边种 != 0) throw 结论::入口非法;
        if (键.size() != (复合 ? 2 : 1)) throw 结论::入口非法;
        for (auto& 码 : 键) 要码(码);
        if (域.size() == 1 && ((界->下界 && 键.back() < *界->下界) ||
            (界->上界 && 键.back() >= *界->上界))) throw 结论::入口非法;
        if (路.查值) 起键.码 = 键.back();
        else 起键 = {本域.表, 本域.首, 复合 ? 键.front() : 跨边类 ? 数码(边种) : 本域.次, 键.back()};
        排除起 = true;
    }

    bool 取字段(const 稳定码& 宿主, const 稳定码& 键, const 限定* 条件, std::vector<字段关系>& 输出) {
        遍历 游;
        游.计 = &附页;
        const auto 初数 = 输出.size();
        const 键位 首{索引::所属, 宿主, 键, {}};
        while (auto* 槽 = 游.下项(根->顶, 首, false)) {
            if (!同域(槽->键, {索引::所属, 宿主, 键})) break;
            auto 项 = 回核(根, 槽->键, 附页);
            const auto& 字段 = std::get<字段关系>(*项);
            if (!条件 || 匹配(字段.内容, *条件)) {
                if (仅判 || 条件超额) return true;
                if (界) {
                    const auto 带 = 编码器::编码长度(字段);
                    if (带 > 界->返回字节 - 统计.交付字节 - 待交字节) {
                        if (!条件) throw 预算耗尽{};
                        // 后续条件可能排除本项，先判完再决定是否真的需要交付。
                        条件超额 = true;
                        return true;
                    }
                    待交字节 += 带;
                }
                输出.push_back(字段);
            }
        }
        return 输出.size() > 初数;
    }

    bool 选取(const 原件& 原, 索引 表, 命中& 交) {
        交.编码 = 取码(*原);
        if (auto* 边 = std::get_if<外部关系>(原.get())) {
            if (表 != 索引::主表) {
                交.依据 = 表 == 索引::源边 ? 来源::源 : 来源::目标;
                交.对应节点 = 表 == 索引::源边 ? 边->目标 : 边->源;
            }
            if (auto* 约 = std::get_if<邻接项>(&请求.范围))
                if ((约->角色 && *约->角色 != 边->角色) || (约->对端 && 约->对端 != 交.对应节点)) return false;
        } else if (auto* 字段 = std::get_if<字段关系>(原.get())) {
            交.对应节点 = 字段->宿主;
            交.依据 = (表 == 索引::键消费 || 表 == 索引::等值) ? 来源::字段键 :
                (表 == 索引::入向 || 表 == 索引::目标 ? 来源::引用 : 来源::宿主);
            if (auto* 约 = std::get_if<宿主字段项>(&请求.范围))
                if (约->条件 && !匹配(字段->内容, *约->条件)) return false;
            if (auto* 约 = std::get_if<逆查项>(&请求.范围))
                if (表 != 索引::等值 && !匹配(字段->内容, 约->条件)) return false;
            if (auto* 约 = std::get_if<自键项>(&请求.范围))
                if (std::get<直接值>(字段->内容) != 约->标记) return false;
        } else 交.对应节点 = 交.编码;
        for (const auto& 条 : 请求.同宿主) {
            // 在测试值之前记下已访问的宿主和键，空槽或不命中也影响前提。
            if (依赖) 依赖->insert({索引::所属, *交.对应节点, 条.键});
            if (!取字段(*交.对应节点, 条.键, &条.条件, 交.条件项)) return false;
        }
        if (条件超额) throw 预算耗尽{};
        if (!仅判) for (const auto& 键 : 请求.附带键) 取字段(*交.对应节点, 键, nullptr, 交.附带);
        if (!请求.只取身份) {
            if (界 && 内容大小(*原) > 界->返回字节 - 统计.交付字节 - 待交字节) throw 预算耗尽{};
            交.全项 = *原;
        }
        return true;
    }

    std::optional<命中> 下一() {
        if (单件) {
            命中 交;
            auto 值 = std::move(单件);
            if (选取(值, 索引::主表, 交)) return 交;
        }
        while (分支 < 域.size()) {
            if (界 && (统计.已查 >= 界->检查项 || 统计.已交 >= 界->返回项)) return {};
            const auto* 槽 = 路.下项(路.值根 ? 根->值顶 : 根->顶, 起键, 排除起);
            if (!槽 || !同域(槽->键, 域[分支])) {
                ++分支;
                if (分支 < 域.size()) {
                    路.路.clear();
                    起键 = {域[分支].表, 域[分支].首, 域[分支].次, {}};
                    排除起 = false;
                }
                continue;
            }
            const auto& 键 = 槽->键;
            if (路.查值 && (!键.值界 || *键.值界 != *起键.值界)) {
                if (!键.值界) throw 结论::内部不一致;
                break;
            }
            // 已从（键、全值、下界码）定位。码退回下界前只可能已进入下一值域。
            if (路.查值 && 界 && 界->下界 && 键.码 < *界->下界) break;
            if (界 && 域.size() == 1 && 界->上界 && 键.码 >= *界->上界) break;
            命中 交;
            待交字节 = 0;
            条件超额 = false;
            const bool 区间内 = !界 || ((!界->下界 || 键.码 >= *界->下界) && (!界->上界 || 键.码 < *界->上界));
            bool 取 = false;
            if (区间内) {
                auto 原 = 回核(根, 键, 附页);
                // 首段相同的相邻长值只能终止定位，不计入同值候选。
                if (路.查值 && std::get<直接值>(std::get<字段关系>(*原).内容) != *路.查值) break;
                取 = 选取(原, 键.表, 交);
            }
            if (界) {
                const auto 页量 = 附页.页数;
                auto 输出量 = 取 ? 交付量(交) : 0;
                if (页量 > 界->检查页 || 页量 > 界->读取字节 / 页字节 || 输出量 > 界->返回字节 - 统计.交付字节) {
                    if (!统计.已查) throw 结论::资源失败;
                    return {};
                }
                统计.页数 = 页量;
                统计.读字节 = 页量 * 页字节;
                统计.交付字节 += 输出量;
                if (!统计.末键) 统计.末键 = 续键{请求, 界->下界, 界->上界};
                auto& 续 = *统计.末键;
                续.次序 = static_cast<std::uint8_t>(键.表);
                续.最后完成键.clear();
                if (域.size() > 1 && 键.表 == 索引::所属) 续.最后完成键.push_back(键.次);
                if (域.size() > 1 && (键.表 == 索引::源边 || 键.表 == 索引::目标边))
                    续.次序 |= 键.次 == 数码(1) ? 16 : 32;
                续.最后完成键.push_back(键.码);
                ++统计.已查;
                if (取) ++统计.已交;
            }
            if (取) return 交;
        }
        统计.到末端 = true;
        return {};
    }
};

namespace {
std::vector<命中> 联合投影(const 根引& 根, const 固定投影项& 投影) {
    if (投影.必须节点.empty() || 投影.首跳起点.empty()) throw 结论::入口非法;
    要边类(投影.类型);
    用量 页数;
    std::map<稳定码, 命中> 汇;
    auto 收 = [&](原件 值, 来源 源) {
        const auto& 码 = 取码(*值);
        auto [位, 新] = 汇.try_emplace(码);
        if (新) 位->second = 命中{码, 源, {}, *值};
        else if (位->second.全项 != *值) throw 结论::内部不一致;
    };
    要记录(根, 投影.目标键, 种类::节点, 页数);
    auto 必须 = 投影.必须节点;
    std::sort(必须.begin(), 必须.end());
    for (const auto& 码 : 必须) 收(要记录(根, 码, 种类::节点, 页数), 来源::本项);
    std::set<稳定码> 中间, 端;
    auto 收边 = [&](const 稳定码& 起, bool 首跳) {
        读取项 项{邻接项{起, 方向::出向, 投影.类型, {}, {}}};
        取项器 遍(根, 项);
        while (auto 命 = 遍.下一()) {
            const auto& 边 = std::get<外部关系>(*命->全项);
            if (首跳 && 边.角色 != 投影.角色) continue;
            (首跳 ? 中间 : 端).insert(边.目标);
            命->依据 = 首跳 ? 来源::首跳 : 来源::中间;
            汇.try_emplace(边.编码, std::move(*命));
        }
    };
    for (const auto& 起 : 投影.首跳起点) {
        if (!汇.contains(起) || !std::holds_alternative<节点>(*汇.at(起).全项)) throw 结论::入口非法;
        收边(起, true);
    }
    try {
        for (const auto& 码 : 中间) 收边(码, false);
        for (const auto& 码 : 端) {
            读取项 项{宿主字段项{码, 投影.目标键, {}}};
            取项器 遍(根, 项);
            while (auto 命 = 遍.下一()) {
                命->依据 = 来源::投影;
                汇.try_emplace(命->编码, std::move(*命));
            }
        }
    } catch (结论 错) {
        if (错 == 结论::对象未找到 || 错 == 结论::对象类别不符) throw 结论::内部不一致;
        throw;
    }
    std::vector<命中> 输出;
    输出.reserve(汇.size());
    for (auto& [码, 项] : 汇) 输出.push_back(std::move(项));
    return 输出;
}
}

读取结果 页树::扫描范围(const 根引& 根, const 读取请求& 输入) {
    if (输入.项.empty() || (输入.分批 && 输入.项.size() != 1)) throw 结论::入口非法;
    读取结果 输出;
    输出.结果状态 = 结论::完整已读;
    for (const auto& 项 : 输入.项) {
        try {
            if (auto* 投影 = std::get_if<固定投影项>(&项.范围)) {
                if (输入.分批 || 项.只取身份 || !项.附带键.empty() || !项.同宿主.empty()) throw 结论::入口非法;
                输出.逐项.push_back(联合投影(根, *投影));
                continue;
            }
            取项器 遍(根, 项, 输入.分批 ? &*输入.分批 : nullptr);
            std::vector<命中> 组;
            try {
                while (auto 值 = 遍.下一()) 组.push_back(std::move(*值));
            } catch (预算耗尽&) {
                if (!遍.统计.已查) throw 结论::资源失败;
            }
            遍.统计.页数 = 遍.附页.页数;
            遍.统计.读字节 = 遍.统计.页数 * 页字节;
            输出.逐项.push_back(std::move(组));
            if (输入.分批) {
                输出.批 = std::move(遍.统计);
                输出.结果状态 = 输出.批->到末端 ? 结论::批已到末端 : 结论::批已推进;
            }
        } catch (预算耗尽&) { throw 结论::资源失败; }
        catch (结论 错) {
            读取结果 失败;
            失败.结果状态 = 错;
            失败.失败阶段 = 阶段::取材;
            失败.位置 = 输出.逐项.size();
            return 失败;
        }
    }
    return 输出;
}

核对结果 页树::流式核对(const 根引& 根, const 核对请求& 输入, std::set<前缀>* 依赖) {
    核对结果 输出;
    auto 判 = [&](bool 同) { 输出.结果状态 = 同 ? 结论::核对成立 : 结论::核对不成立; };
    if (auto* 数 = std::get_if<计数项>(&输入.项)) {
        if (数->相邻去重 && !std::holds_alternative<宿主字段项>(数->目标.范围)) {
            auto* 点 = std::get_if<按码项>(&数->目标.范围);
            if (!点 || 点->类别 != 种类::节点) throw 结论::入口非法;
        }
        auto 项 = 数->目标;
        项.只取身份 = true;
        取项器 遍(根, 项, nullptr, true);
        遍.依赖 = 依赖;
        auto& 量 = 输出.数量高字在前;
        稳定码 上项;
        while (auto 当前项 = 遍.下一()) {
            if (数->相邻去重 && 当前项->对应节点 == 上项) continue;
            if (数->相邻去重) {
                if (!当前项->对应节点) throw 结论::入口非法;
                上项 = *当前项->对应节点;
            }
            auto 位 = 量.rbegin();
            while (位 != 量.rend() && ++*位 == 0) ++位;
            if (位 == 量.rend()) 量.insert(量.begin(), 1);
        }
        输出.结果状态 = 结论::已计数;
    } else if (auto* 引用 = std::get_if<被引用项>(&输入.项)) {
        读取项 项{闭包项{引用->目标}};
        取项器 遍(根, 项);
        输出.见证 = 遍.下一();
        判(输出.见证.has_value());
    } else {
        const auto& 对 = std::get<相等项>(输入.项);
        auto 左 = 对.左;
        左.只取身份 = 对.口径 == 比较口径::身份;
        if (对.口径 != 比较口径::身份 && 对.口径 != 比较口径::完整记录 && 对.口径 != 比较口径::内容)
            throw 结论::入口非法;
        if ((对.右.index() == 1 && 对.口径 != 比较口径::完整记录) ||
            (对.右.index() == 2 && 对.口径 != 比较口径::身份) ||
            (对.右.index() == 3 && 对.口径 != 比较口径::内容)) throw 结论::入口非法;
        if (对.口径 == 比较口径::内容 && !std::holds_alternative<宿主字段项>(左.范围) &&
            !std::holds_alternative<逆查项>(左.范围) && !std::holds_alternative<目标引用项>(左.范围) &&
            !std::holds_alternative<自键项>(左.范围)) throw 结论::入口非法;
        if (auto* 码列 = std::get_if<std::vector<稳定码>>(&对.右))
            for (auto& 码 : *码列) 要码(码);
        if (auto* 列 = std::get_if<std::vector<记录>>(&对.右))
            for (const auto& 项 : *列) 流式核对(项);
        if (auto* 列 = std::get_if<std::vector<字段内容>>(&对.右))
            for (const auto& 项 : *列) if (auto* 码 = std::get_if<稳定码>(&项)) 要码(*码);
        取项器 左游(根, 左, nullptr, true);
        左游.依赖 = 依赖;
        读取项 右;
        std::optional<取项器> 右游;
        if (const auto* 右域 = std::get_if<读取项>(&对.右)) {
            右 = *右域;
            右.只取身份 = 左.只取身份;
            右游.emplace(根, 右, nullptr, true);
            if (左游.域.size() != 右游->域.size() || 左游.域.size() > 1 || 对.口径 == 比较口径::内容)
                throw 结论::入口非法;
        }
        auto 列长 = std::visit([](const auto& 列) -> std::size_t {
            if constexpr (std::is_same_v<std::decay_t<decltype(列)>, 读取项>) return 0;
            else return 列.size();
        }, 对.右);
        for (std::size_t 位 = 0;; ++位) {
            auto 甲 = 左游.下一();
            auto 乙 = 右游 ? 右游->下一() : std::optional<命中>{};
            const bool 右末 = 右游 ? !乙 : 位 == 列长;
            if (!甲 || 右末) { 判(!甲 && 右末); break; }
            bool 同{};
            if (对.口径 == 比较口径::身份)
                同 = 甲->编码 == (乙 ? 乙->编码 : std::get<std::vector<稳定码>>(对.右)[位]);
            else if (对.口径 == 比较口径::完整记录)
                同 = *甲->全项 == (乙 ? *乙->全项 : std::get<std::vector<记录>>(对.右)[位]);
            else {
                auto* 字段 = std::get_if<字段关系>(&*甲->全项);
                if (!字段) throw 结论::入口非法;
                同 = 字段->内容 == std::get<std::vector<字段内容>>(对.右)[位];
            }
            if (!同) { 判(false); break; }
        }
    }
    return 输出;
}

bool 页树::流式核对(const 根引& 根, const 集合要求& 约, std::set<前缀>& 依赖) {
    // 封存或直接发布时已核形态。借用本次输入，避免复制整个预期列。
    取项器 游(根, 约.范围, nullptr, true);
    游.依赖 = &依赖;
    if (const auto* 列 = std::get_if<std::vector<记录>>(&约.预期)) {
        if (约.范围.只取身份) throw 结论::入口非法;
        for (const auto& 原 : *列) {
            auto 项 = 游.下一();
            if (!项 || *项->全项 != 原) return false;
        }
    } else {
        if (!约.范围.只取身份) throw 结论::入口非法;
        for (const auto& 码 : std::get<std::vector<稳定码>>(约.预期)) {
            auto 项 = 游.下一();
            if (!项 || 项->编码 != 码) return false;
        }
    }
    return !游.下一();
}

bool 页树::流式核对(const 根引& 根, const 稳定码& 已删) {
    用量 计;
    for (auto 表 : {索引::所属, 索引::入向, 索引::键消费, 索引::源边, 索引::目标边}) {
        遍历 游;
        auto* 槽 = 游.下项(根->顶, {表, 已删, {}, {}}, false);
        if (槽 && 同域(槽->键, {表, 已删, {}})) {
            回核(根, 槽->键, 计);
            return true;
        }
    }
    return false;
}

// 从最左叶开始核派生顶。每项为启用键的合法原件且严格递增，
// 与主表同遍取得的应有数量相等，故既不缺项也不重复。
void 页树::核值索引(const 根引& 根, const 稳定码& 应有值项) {
    try {
        遍历 游;
        游.值根 = &根;
        const 键位 起{索引::等值, {}, {}, {}, std::make_shared<值首>()};
        const 值序 次序{&根};
        std::optional<键位> 上;
        稳定码 实;
        while (const auto* 项 = 游.下项(根->值顶, 起, false)) {
            const auto& 键 = 项->键;
            if (键.表 != 索引::等值 || 键.次 != 稳定码{} || !键.值界 ||
                (上 && !次序(*上, 键)) ||
                ((!上 || 上->首 != 键.首) && !有序键(根, 键.首))) throw 结论::恢复证据冲突;
            核原值(定位页(根, 键.码), 键);
            上 = 键;
            实 = 编码器::扩展界(实, 1);
        }
        if (实 != 应有值项) throw 结论::恢复证据冲突;
    } catch (结论 错) {
        if (错 == 结论::内部不一致 || 错 == 结论::对象未找到 || 错 == 结论::对象类别不符)
            throw 结论::恢复证据冲突;
        throw;
    }
}

根引 页树::构造变化页(const 根引& 根, std::span<const 改动> 增量, std::vector<页引>* 退出) const {
    if (增量.empty()) return 根;
    差量 变;
    借值表 暂;
    差量 值变(值序{&根, nullptr, &暂});
    // 日志重放从本组全部新键（含向后引用）及原根取声明，普通发布沿用准备结果。
    std::map<稳定码, bool> 声明;
    for (const auto& 项 : 增量) if (项.新 && std::holds_alternative<节点>(*项.新))
        声明.emplace(取码(*项.新), 项.启用等值索引);
    auto 登值 = [&](const 稳定码& 键, const 稳定码& 码, const 直接值* 值, bool 撤) {
        if (!值) return;
        auto 位 = 值键(键, *值, 码);
        if (位.值界->需原件()) 暂.emplace(位.值界, 值);
        if (!值变.emplace(std::move(位), 撤 ? 槽变{std::nullopt, true} : 槽变{原件{}, false}).second)
            throw 结论::内部不一致;
    };
    for (auto& 项 : 增量) {
        if (!项.旧 && !项.新) throw 结论::内部不一致;
        const auto& 码 = 取码(项.旧 ? *项.旧 : *项.新);
        if (变.contains(主键(码)) || (项.新 && 取码(*项.新) != 码)) throw 结论::内部不一致;
        if (项.旧) {
            auto 当前项 = 定位页(根, 码);
            if (!当前项 || (当前项 != 项.旧 && *当前项 != *项.旧)) throw 结论::内部不一致;
        }
        if (const auto* 字 = std::get_if<字段关系>((项.新 ? 项.新 : 项.旧).get())) {
            const auto* 前 = 项.旧 ? std::get_if<直接值>(&std::get<字段关系>(*项.旧).内容) : nullptr;
            const auto* 后 = 项.新 ? std::get_if<直接值>(&字->内容) : nullptr;
            if ((前 || 后) && !(前 && 后 && *前 == *后)) {
                auto 用 = 项.字段键声明;
                if (!用) {
                    auto [位, 新建] = 声明.try_emplace(字->键);
                    if (新建) 位->second = 有序键(根, 字->键);
                    用 = 位->second;
                }
                if (*用) {
                    登值(字->键, 码, 前, true);
                    登值(字->键, 码, 后, false);
                }
            }
        }
        if (项.旧) for (const auto& 键 : 记录键(*项.旧)) 变[键] = {std::nullopt, true};
        if (项.新) for (const auto& 键 : 记录键(*项.新)) {
            if (键.表 == 索引::主表) 变[键] = {计入原件(预算, 项.新), static_cast<bool>(项.旧), 项.启用等值索引};
            else if (auto 位 = 变.find(键); 位 != 变.end() && !位->second.后) 变.erase(位);
            else 变[键] = {原件{}, false};
        }
    }
    auto 构顶 = [&](const 页引& 旧顶, const 差量& 列) -> 页引 {
        if (列.empty()) return 旧顶;
        auto 层 = 合页(旧顶, 列.begin(), 列.end(), 预算, 退出, 列.key_comp());
        while (层.size() > 1) {
            层 = 装页(std::move(层), 预算);
            HY_L1_OBS(观测::加(观测::增层);)
        }
        if (层.empty()) return {};
        auto 顶 = 层.front().子;
        while (顶) {
            auto 块 = 定位页(顶);
            if (块->项.size() != 1 || !块->项.front().子) break;
            if (退出) 退出->push_back(顶);
            顶 = 块->项.front().子;
        }
        return 顶;
    };
    auto 新 = std::make_shared<树根>();
    新->顶 = 构顶(根->顶, 变);
    新->值顶 = 构顶(根->值顶, 值变);
    新->序 = 编码器::扩展界(根->序, 1);
    return 新;
}

std::optional<帧位> 页树::构造变化页(const 根引& 根, std::size_t 限页, 帧位* 值址) const {
    std::vector<std::pair<页引, 帧位>> 待确认;
    auto& 盘 = *预算->盘;
    std::optional<帧位> 顶;
    try {
        const auto 主 = 写页(盘, 根->顶, 根->序, 待确认, 限页);
        const auto 辅 = 写页(盘, 根->值顶, 根->序, 待确认, 限页);
        if (值址) *值址 = 辅;
        顶 = 主;
    }
    catch (页段已满&) { if (待确认.empty()) throw 结论::内部不一致; }
    盘.刷新并核实();
    介质::页核读 本批;
    for (auto& [槽, 位] : 待确认) {
        读取页体(盘, 位, 预算->限额, nullptr, &本批);
        稳定码 已退;
        {
            HY_L1_OBS(观测::门段 采门{观测::页门};)
            std::lock_guard 锁(槽->装载门);
            HY_L1_OBS(采门.取得();)
            if (槽->地址.族 != 文件族{}) throw 结论::内部不一致;
            槽->地址 = 位;
            HY_L1_OBS(观测::加(观测::落位页);)
            预算->待落页量.fetch_sub(槽->待落);
            槽->待落 = 0;
            槽->在途 = 槽->驻留;
            已退 = 槽->替换序;
            排候退(槽);
        }
        if (已退 != 稳定码{}) 盘.回收页(位, 已退);
    }
    return 顶;
}

void 页树::回收页(根引& 旧根) noexcept { 旧根.reset(); }

void 页树::回收页(std::vector<页引>& 已退出, const 稳定码& 替换序) const {
    for (const auto& 槽 : 已退出) {
        帧位 已写;
        {
            HY_L1_OBS(观测::门段 采门{观测::页门};)
            std::lock_guard 锁(槽->装载门);
            HY_L1_OBS(采门.取得();)
            if (槽->替换序 != 稳定码{}) throw 结论::内部不一致;
            槽->替换序 = 替换序;
            已写 = 槽->地址;
        }
        // 未落位时不猜测地址。若被排队的旧检查点写出，由落位方交接。
        if (已写.族 != 文件族{}) 预算->盘->回收页(已写, 替换序);
    }
    已退出.clear();
}
}
