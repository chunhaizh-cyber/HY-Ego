#include "新_基础数据集.发布.h"
#include "新_基础数据集.存储.h"

#include <algorithm>

namespace 海中鱼巣::基础数据 {
struct 提交准备 {
    根引 前, 后;
    稳定码 始, 界;
    保护集 保护;
    std::map<稳定码, bool> 原键声明;
    std::set<稳定码> 新有序键;
    std::set<前缀> 附带依赖;
    std::vector<const 集合要求*> 唯一范围;
    std::vector<改动> 增量;
    std::vector<页引> 退出;
    发布结果 回;
};
struct 保护令 {
    发布器& 出具;
    const 保护集& 保护;
    bool 已得{};
    HY_L1_OBS(观测::数 取得时{};)
    ~保护令() {
        if (!已得) return;
        {
            HY_L1_OBS(观测::门段 采门{观测::登记};)
            std::lock_guard 锁(出具.登记门);
            HY_L1_OBS(采门.取得();)
            出具.办理中.remove(&保护);
            HY_L1_OBS(观测::加(观测::保护持有时, 观测::此刻() - 取得时);)
        }
        出具.可办.notify_all();
    }
};

namespace {
std::uint8_t 域序(索引 表) { return static_cast<std::uint8_t>(static_cast<unsigned>(表) + 2); }
}
// 首次碰撞已备齐页、范围和额度。先退出全部写锁，排到队首才在最新根上重建。
// 只保留排队资格，不沿用旧根、旧锁或判断。缺资源时先退出，再按原路径补齐。
struct 重办序 {
    发布器& 出具;
    bool 已排{};
    const 页额* 原限制{};
    稳定码 前始;
    保护集 前范围;

    // 只比较准备范围。新建记录预测码随起号改变，按同一输入中相同位置比对。
    // 始终用本轮实际保护集办理登记，绝不将预测码当成已发表身份。
    bool 范围不变(const 提交准备& 组) const {
        if (前始 == 组.始 || 组.始 == 组.界) return 前范围 == 组.保护;
        if (前范围.size() != 组.保护.size()) return false;
        std::map<稳定码, 稳定码> 对照;
        auto 旧 = 前始;
        for (auto 码 = 组.始; 码 < 组.界; 码 = 编码器::扩展界(码, 1)) {
            对照.emplace_hint(对照.end(), 码, 旧);
            旧 = 编码器::扩展界(旧, 1);
        }
        auto 同槽 = [&](稳定码& 码) {
            if (码 < 前始) return true;
            auto 位 = 对照.find(码);
            if (位 == 对照.end()) return false; // 其他写者取得的号不能冒充原槽
            码 = 位->second;
            return true;
        };
        for (const auto& [键, 写] : 组.保护) {
            auto 比 = 键;
            // 等值桶原样比较，只映射其实际键节点。自键的类型和散列、边类也不映射。
            if (键.序 != 域序(索引::自键) && !同槽(比.首)) return false;
            if ((键.序 == 域序(索引::所属) || 键.序 == 域序(索引::目标)) && !同槽(比.次)) return false;
            if (!同槽(比.码)) return false;
            auto 位 = 前范围.find(比);
            if (位 == 前范围.end() || 位->second != 写) return false;
        }
        return true;
    }
    void 等候(const 页额* 额度) {
        HY_L1_OBS(观测::分段 计等候{观测::重办排队时};)
        HY_L1_OBS(观测::门段 采门{观测::登记};)
        std::unique_lock 锁(出具.登记门);
        HY_L1_OBS(采门.取得();)
        出具.排队.push_back(this);
        已排 = true;
        原限制 = 页额::限驻留;
        出具.可办.notify_all();
        HY_L1_OBS(采门.暂停();)
        出具.可办.wait(锁, [&] {
            return 出具.排队.front() == this && 出具.办理中.empty();
        });
        HY_L1_OBS(采门.恢复();)
        页额::限驻留 = 额度;
    }
    void 退队() noexcept {
        if (!已排) return;
        页额::限驻留 = 原限制;
        {
            HY_L1_OBS(观测::门段 采门{观测::登记};)
            std::lock_guard 锁(出具.登记门);
            HY_L1_OBS(采门.取得();)
            if (出具.排队.front() == this) 出具.排队.pop_front();
            else 出具.排队.remove(this);
            已排 = false;
        }
        出具.可办.notify_all();
    }
    ~重办序() { 退队(); }
};

namespace {
void 要求正码(const 稳定码& 码) {
    if (码 == 稳定码{}) throw 结论::空编码;
}
void 校验形态(const 变化组& 组) {
    if (组.项.empty()) throw 结论::入口非法;
    auto 核引用 = [&](const 端点& 点) {
        if (auto* 码 = std::get_if<稳定码>(&点)) 要求正码(*码);
        else {
            auto 序 = std::get<本片位置>(点).序位;
            if (序 >= 组.项.size() || !std::holds_alternative<新节点>(组.项[序].操作))
                throw 结论::入口非法;
        }
    };
    auto 核边 = [&](const 新边& 边) {
        核引用(边.源); 核引用(边.目标);
        if (边.类型 != 边类::父子 && 边.类型 != 边类::兄弟) throw 结论::关系类型不支持;
    };
    auto 核内容 = [&](const 写入内容& 值) {
        if (auto 指 = std::get_if<端点>(&值)) 核引用(*指);
    };
    std::set<稳定码> 改码;
    auto 核旧 = [&](const 稳定码& 码) {
        要求正码(码);
        if (!改码.insert(码).second) throw 结论::重复或基数冲突;
    };
    auto 核种类 = [](种类 值) {
        if (值 != 种类::节点 && 值 != 种类::边 && 值 != 种类::字段) throw 结论::入口非法;
    };
    for (const auto& 条 : 组.前提) {
        if (auto* 点 = std::get_if<按码项>(&条)) {
            核种类(点->类别);
            要求正码(点->编码);
        } else if (auto* 原 = std::get_if<记录>(&条)) {
            页树::流式核对(*原);
        } else {
            const auto& 要 = std::get<集合要求>(条);
            if (!要.范围.附带键.empty() || std::holds_alternative<固定投影项>(要.范围.范围) ||
                std::holds_alternative<按码项>(要.范围.范围)) throw 结论::入口非法;
            页树::扫描范围(要.范围);
            if (auto* 数 = std::get_if<std::vector<std::uint64_t>>(&要.预期)) {
                if (!数->empty() && 数->front() == 0) throw 结论::入口非法;
                if (要.最终唯一 && (数->size() > 1 || (!数->empty() && 数->front() > 1)))
                    throw 结论::重复或基数冲突;
            } else if (auto* 列 = std::get_if<std::vector<记录>>(&要.预期)) {
                for (auto& 对象 : *列) 页树::流式核对(对象);
                if (要.范围.只取身份) throw 结论::入口非法;
                if (要.最终唯一 && 列->size() > 1) throw 结论::重复或基数冲突;
            } else {
                auto& 码列 = std::get<std::vector<稳定码>>(要.预期);
                if (!要.范围.只取身份) throw 结论::入口非法;
                if (要.最终唯一 && 码列.size() > 1) throw 结论::重复或基数冲突;
                for (auto& 码 : 码列) 要求正码(码);
            }
        }
    }
    for (const auto& 项 : 组.项) std::visit([&](const auto& 指令) {
        using 类 = std::decay_t<decltype(指令)>;
        if constexpr (std::is_same_v<类, 新节点>) {
            if (指令.父) 核引用(*指令.父);
            else if (指令.角色) throw 结论::入口非法;
        } else if constexpr (std::is_same_v<类, 新边>) 核边(指令);
        else if constexpr (std::is_same_v<类, 改边>) { 核旧(指令.原码); 核边(指令.新值); }
        else if constexpr (std::is_same_v<类, 新字段>) {
            核引用(指令.宿主); 核引用(指令.键); 核内容(指令.内容);
        } else if constexpr (std::is_same_v<类, 改字段>) { 核旧(指令.原码); 核内容(指令.内容); }
        else { 核种类(指令.原项.类别); 核旧(指令.原项.编码); }
    }, 项.操作);
}
void 加保护(保护集& 集, const 资源& 键, bool 写) {
    auto [位, 新] = 集.try_emplace(键, 写);
    if (!新 && 写) 位->second = true;
}
void 端点保护(保护集& 集, const 稳定码& 码, bool 写 = false) {
    加保护(集, {1, 码}, 写);
}
void 记录保护(保护集& 集, const 稳定码& 码, bool 写) {
    加保护(集, {2, 码}, 写);
}
// 只在同次前根内复用。显式传来的端点不能碰巧命中未发表的预测码。
bool 核原键(提交准备& 组, const 稳定码& 键) {
    auto [位, 新] = 组.原键声明.try_emplace(键);
    if (新) 位->second = 页树::有序键(组.前, 键);
    return 位->second;
}

// K 全码独立参与比较。分支、逻辑长度、完整内容只生成一个定长竞争桶。
// 不带宿主或字段码，查无也覆盖将来的插入。碰撞只多同步，不能据此判等。
资源 等值范围(const 稳定码& 键, const 直接值& 值) {
    std::uint64_t 桶 = 14695981039346656037ull;
    auto 混入 = [&](std::uint64_t 字) { 桶 = (桶 ^ 字) * 1099511628211ull; };
    auto 有符号 = [&](std::int64_t 字) { 混入(static_cast<std::uint64_t>(字) ^ (1ull << 63)); };
    std::visit([&](const auto& 项) {
        using 类 = std::decay_t<decltype(项)>;
        if constexpr (std::is_same_v<类, std::int64_t>) {
            混入(1); 混入(1); 有符号(项);
        } else if constexpr (std::is_same_v<类, std::vector<std::int64_t>>) {
            混入(2); 混入(项.size());
            for (auto 字 : 项) 有符号(字);
        } else if constexpr (std::is_same_v<类, std::vector<std::uint64_t>>) {
            混入(3); 混入(项.size());
            for (auto 字 : 项) 混入(字);
        } else {
            混入(4); 混入(项.size());
            for (auto 字 : 项) 混入(static_cast<unsigned char>(字));
        }
    }, 值);
    return {域序(索引::等值), 键, {}, {}, 桶};
}

void 保护范围(提交准备& 组, 保护集& 集, const 读取项& 项) {
    if (!项.附带键.empty()) throw 结论::入口非法;
    for (const auto& 条 : 项.同宿主) 端点保护(集, 条.键);
    std::visit([&](const auto& 查) {
        using 类 = std::decay_t<decltype(查)>;
        auto 前缀锁 = [&](索引 表, const 稳定码& 首, const 稳定码& 次 = {}) {
            加保护(集, {域序(表), 首, 次}, false);
        };
        if constexpr (std::is_same_v<类, 邻接项>) {
            端点保护(集, 查.起点);
            if (查.对端) 端点保护(集, *查.对端);
            前缀锁(查.朝向 == 方向::出向 ? 索引::源边 : 索引::目标边, 查.起点, 编码器::扩展界({}, static_cast<unsigned>(查.类型)));
        } else if constexpr (std::is_same_v<类, 宿主字段项>) {
            端点保护(集, 查.宿主); 端点保护(集, 查.键);
            前缀锁(索引::所属, 查.宿主, 查.键);
        } else if constexpr (std::is_same_v<类, 目标引用项>) {
            端点保护(集, 查.目标);
            if (查.键) { 端点保护(集, *查.键); 前缀锁(索引::目标, *查.键, 查.目标); }
            else 前缀锁(索引::入向, 查.目标);
        } else if constexpr (std::is_same_v<类, 闭包项>) {
            端点保护(集, 查.目标);
            for (auto 表 : {索引::所属, 索引::键消费, 索引::入向, 索引::源边, 索引::目标边})
                前缀锁(表, 查.目标);
        } else if constexpr (std::is_same_v<类, 逆查项>) {
            端点保护(集, 查.键);
            auto* 内容 = std::get_if<字段内容>(&查.条件);
            auto* 值 = 内容 ? std::get_if<直接值>(内容) : nullptr;
            if (值 && 核原键(组, 查.键)) 加保护(集, 等值范围(查.键, *值), false);
            else 前缀锁(索引::键消费, 查.键);
        } else if constexpr (std::is_same_v<类, 自键项>) {
            auto 键 = 页树::记录键(字段关系{{}, {}, {}, 查.标记}).back();
            前缀锁(键.表, 键.首, 键.次);
        } else throw 结论::入口非法;
    }, 项.范围);
}
bool 重叠(const 保护集& 甲, const 保护集& 乙) {
    if (甲.size() > 乙.size()) return 重叠(乙, 甲);
    for (const auto& [键, 写] : 甲) {
        auto 冲突 = [&](const 资源& 点) {
            auto 位 = 乙.find(点);
            return 位 != 乙.end() && (写 || 位->second);
        };
        if (冲突(键)) return true;
        // 等值域没有以字段码结尾的子资源，桶也没有通配值。
        if (键.序 <= 2 || 键.序 == 域序(索引::等值)) continue;
        if (键.码 != 稳定码{} && 冲突({键.序, 键.首, 键.次})) return true;
        if (键.次 != 稳定码{} && 冲突({键.序, 键.首})) return true;
        if (键.码 == 稳定码{}) {
            for (auto 位 = 乙.lower_bound(键); 位 != 乙.end(); ++位) {
                const auto& 比 = 位->first;
                if (比.序 != 键.序 || 比.首 != 键.首 || (键.次 != 稳定码{} && 键.次 != 比.次)) break;
                if (写 || 位->second) return true;
            }
        }
    }
    return false;
}
const 稳定码& 对象码(const 记录& 项) {
    return std::visit([](const auto& 值) -> const 稳定码& { return 值.编码; }, 项);
}
void 校验前提(提交准备& 组, const 必要前提& 前提) {
    bool 符合{};
    if (const auto* 身份 = std::get_if<按码项>(&前提)) {
        记录保护(组.保护, 身份->编码, false);
        auto 值 = 页树::定位页(组.前, 身份->编码);
        符合 = 值 && 值->index() + 1 == static_cast<unsigned>(身份->类别);
    } else if (const auto* 原 = std::get_if<记录>(&前提)) {
        记录保护(组.保护, 对象码(*原), false);
        auto 值 = 页树::定位页(组.前, 对象码(*原));
        符合 = 值 && *值 == *原;
    } else {
        const auto& 约 = std::get<集合要求>(前提);
        if (const auto* 数 = std::get_if<std::vector<std::uint64_t>>(&约.预期)) {
            if (!数->empty() && !数->front()) throw 结论::入口非法;
            符合 = 页树::流式核对(组.前, {计数项{约.范围}}, &组.附带依赖).数量高字在前 == *数;
        } else {
            符合 = 页树::流式核对(组.前, 约, 组.附带依赖);
        }
    }
    if (!符合) throw 结论::必要前提变化;
}
}

发布器::发布器(页树& 基底, 存储器* 存储端, 稳定码 起点, std::atomic_bool& 停)
    : 树(基底), 存储(存储端), 下号(起点), 停门(停) {}

片段 发布器::校验片段(const 变化组& 输入) const {
    校验形态(输入);
    片段 结果;
    结果.归属 = 归属;
    结果.内容 = std::make_shared<const 变化组>(输入);
    return 结果;
}

void 发布器::计划资源(提交准备& 组) {
    auto 加入 = [&](const 原件& 项, 改动& 变) {
        if (!项) return;
        for (const auto& 键 : 页树::记录键(*项)) {
            if (键.表 == 索引::主表) continue;
            加保护(组.保护, {域序(键.表), 键.首, 键.次, 键.码}, true);
        }
        if (auto* 边 = std::get_if<外部关系>(项.get())) {
            端点保护(组.保护, 边->源); 端点保护(组.保护, 边->目标);
        } else if (auto* 字段 = std::get_if<字段关系>(项.get())) {
            端点保护(组.保护, 字段->宿主); 端点保护(组.保护, 字段->键);
            if (auto* 目标 = std::get_if<稳定码>(&字段->内容)) 端点保护(组.保护, *目标);
            else {
                // 同码修改不改变字段键。两侧各取自己的值域，声明只在本轮与构页共用。
                if (!变.字段键声明.has_value()) {
                    变.字段键声明 = 字段->键 >= 组.始 ? 组.新有序键.contains(字段->键) : 核原键(组, 字段->键);
                }
                if (*变.字段键声明)
                    加保护(组.保护, 等值范围(字段->键, std::get<直接值>(字段->内容)), true);
            }
        }
    };
    for (auto& 变 : 组.增量) {
        if (变.旧) {
            记录保护(组.保护, 对象码(*变.旧), true);
            if (auto* 点 = std::get_if<节点>(变.旧.get())) 端点保护(组.保护, 点->编码, true);
        }
        加入(变.旧, 变);
        加入(变.新, 变);
    }
}

// 完整有序集合一次登记。没有持部分资源排队、逆序加锁或锁升级。
bool 发布器::取得保护(保护令& 令, const 重办序& 序) {
    HY_L1_OBS(观测::分段 计申请{观测::保护申请时};)
    HY_L1_OBS(观测::门段 采门{观测::登记};)
    std::unique_lock 锁(登记门);
    HY_L1_OBS(采门.取得();)
    const auto* 申请 = &令.保护;
    auto 退让 = [&] { return !排队.empty() && 排队.front() != &序; };
    HY_L1_OBS(采门.暂停();)
    可办.wait(锁, [&] {
        return 退让() || std::none_of(办理中.begin(), 办理中.end(), [&](auto* 占用) { return 重叠(*占用, *申请); });
    });
    HY_L1_OBS(采门.恢复();)
    if (退让()) return false;
    办理中.push_back(申请);
    令.已得 = true;
    HY_L1_OBS(令.取得时 = 观测::此刻(); 观测::加(观测::保护次数);)
    return true;
}

// 所有前提均已在不可变前根上验证。重取仍是同一根，才允许领取经耐久预留的号码。
bool 发布器::复核及发号(const 提交准备& 组) {
    HY_L1_OBS(观测::分段 计复核{观测::复核时};)
    if (停门.load()) throw 结论::未开放或已停门;
    if (树.固定当前根() != 组.前) { HY_L1_OBS(观测::加(观测::根漂移);) return false; }
    if (组.始 == 组.界) return true;
    HY_L1_OBS(观测::门段 采门{观测::号段};)
    std::lock_guard 锁(号锁);
    HY_L1_OBS(采门.取得();)
    if (下号 != 组.始) { HY_L1_OBS(观测::加(观测::号漂移);) return false; }
    下号 = 组.界;
    return true;
}

提交准备 发布器::准备变化组(const 根引& 根, const 片列& 片, const 稳定码& 始) {
    提交准备 组;
    组.前 = 根;
    组.始 = 组.界 = 始;
    std::set<稳定码> 已改;
    auto 预测码 = [&] {
        auto 码 = 组.界;
        组.界 = 编码器::扩展界(码, 1);
        return 码;
    };
    std::map<稳定码, const 按码项*> 身份;
    std::map<稳定码, const 记录*> 原件表;
    std::multimap<资源, const 集合要求*> 范围表;
    for (const auto* 段 : 片) for (const auto& 条 : 段->前提) {
        if (auto* 点 = std::get_if<按码项>(&条)) {
            auto [位, 新] = 身份.try_emplace(点->编码, 点);
            if (!新 && *位->second == *点) continue;
        } else if (auto* 原 = std::get_if<记录>(&条)) {
            auto [位, 新] = 原件表.try_emplace(对象码(*原), 原);
            if (!新 && *位->second == *原) continue;
        } else {
            const auto& 约 = std::get<集合要求>(条);
            保护集 首段;
            保护范围(组, 首段, 约.范围);
            if (首段.empty()) throw 结论::入口非法;
            const auto& 候选 = 首段.rbegin()->first;
            auto [始, 末] = 范围表.equal_range(候选);
            bool 相同{}, 已核唯一{};
            for (; 始 != 末; ++始) {
                const auto& 前 = *始->second;
                if (前.范围 != 约.范围) continue;
                已核唯一 |= 前.最终唯一;
                相同 |= 前.预期 == 约.预期;
            }
            if (约.最终唯一 && !已核唯一) 组.唯一范围.push_back(&约);
            if (!相同 || (约.最终唯一 && !已核唯一)) 范围表.emplace(候选, &约);
            if (相同) continue;
            for (const auto& [键, 写] : 首段) 加保护(组.保护, 键, 写);
        }
        校验前提(组, 条);
    }
    // 先解析全组新节点及其声明，再构造字段。每片的位置仍仅能引用本片。
    auto& 回表 = 组.回.映射;
    for (std::size_t 片号 = 0; 片号 < 片.size(); ++片号) {
        const auto& 列 = 片[片号]->项;
        for (std::size_t 位 = 0; 位 < 列.size(); ++位) {
            回填 回{片号, 位};
            std::visit([&](const auto& 指令) {
                using 类 = std::decay_t<decltype(指令)>;
                if constexpr (std::is_same_v<类, 改字段> || std::is_same_v<类, 改边>) 回.编码 = 指令.原码;
                else if constexpr (std::is_same_v<类, 删除项>) 回.编码 = 指令.原项.编码;
                else {
                    回.编码 = 预测码();
                    if constexpr (std::is_same_v<类, 新节点>) {
                        if (指令.启用等值索引) 组.新有序键.insert(回.编码);
                        if (指令.父) 回.父边 = 预测码();
                    }
                }
            }, 列[位].操作);
            if (!已改.insert(回.编码).second) throw 结论::重复或基数冲突;
            回表.push_back(std::move(回));
        }
    }
    std::size_t 基{};
    for (const auto* 段 : 片) {
        const auto& 列 = 段->项;
        auto 解析 = [&](const 端点& 指, bool 字段键 = false) -> 稳定码 {
            if (auto* 码 = std::get_if<稳定码>(&指)) {
                if (字段键) {
                    try { 核原键(组, *码); }
                    catch (结论 错) {
                        if (错 == 结论::对象未找到) throw 结论::引用目标未找到;
                        throw;
                    }
                    return *码;
                }
                auto 点 = 页树::定位页(根, *码);
                if (!点) throw 结论::引用目标未找到;
                if (!std::holds_alternative<节点>(*点)) throw 结论::对象类别不符;
                return *码;
            }
            return 回表[基 + std::get<本片位置>(指).序位].编码;
        };
        auto 内容 = [&](const 写入内容& 值) -> 字段内容 {
            if (auto* 直 = std::get_if<直接值>(&值)) return *直;
            return 解析(std::get<端点>(值));
        };
        for (std::size_t 位 = 0; 位 < 列.size(); ++位) {
            const auto& 项 = 列[位];
            auto& 回 = 回表[基 + 位];
            auto 旧项 = [&](种类 类) {
                auto 原 = 页树::定位页(根, 回.编码);
                if (!原) throw 结论::对象未找到;
                if (原->index() + 1 != static_cast<unsigned>(类)) throw 结论::对象类别不符;
                return 原;
            };
            改动 变;
            std::visit([&](const auto& 指令) {
                using 类 = std::decay_t<decltype(指令)>;
                auto 写边 = [&](const 新边& 边) {
                    变.新 = std::make_shared<记录>(外部关系{回.编码, 解析(边.源), 解析(边.目标), 边.类型, 边.角色});
                };
                if constexpr (std::is_same_v<类, 新节点>) {
                    变.新 = std::make_shared<记录>(节点{回.编码});
                    变.启用等值索引 = 指令.启用等值索引;
                    if (指令.父) 组.增量.push_back({{}, std::make_shared<记录>(外部关系{
                        *回.父边, 解析(*指令.父), 回.编码, 边类::父子, 指令.角色})});
                } else if constexpr (std::is_same_v<类, 新边>) 写边(指令);
                else if constexpr (std::is_same_v<类, 改边>) { 变.旧 = 旧项(种类::边); 写边(指令.新值); }
                else if constexpr (std::is_same_v<类, 新字段>) {
                    变.新 = std::make_shared<记录>(字段关系{回.编码, 解析(指令.宿主), 解析(指令.键, true), 内容(指令.内容)});
                } else if constexpr (std::is_same_v<类, 改字段>) {
                    变.旧 = 旧项(种类::字段);
                    const auto& 旧 = std::get<字段关系>(*变.旧);
                    变.新 = std::make_shared<记录>(字段关系{回.编码, 旧.宿主, 旧.键, 内容(指令.内容)});
                } else 变.旧 = 旧项(指令.原项.类别);
            }, 项.操作);
            回.有变化 = !变.旧 || !变.新 || *变.旧 != *变.新;
            if (变.旧 && 项.取前值) 回.前值 = *变.旧;
            if (变.新 && (项.取后值 || !变.旧)) 回.后值 = *变.新;
            if (回.有变化) 组.增量.push_back(std::move(变));
        }
        基 += 列.size();
    }
    计划资源(组);
    return 组;
}

bool 发布器::切换当前根已加锁(提交准备& 组, 占额* 额度) {
    if (树.当前 != 组.前) { HY_L1_OBS(观测::加(观测::换根冲突);) return false; }
    if (停门.load()) throw 结论::未开放或已停门;
    if (额度) {
        // 进入发布门前已取得队门，链接及换根不再等待。
        if (存储->故障 != 结论{}) throw 存储->故障;
        存储->待写.splice(存储->待写.end(), 额度->暂放);
        HY_L1_OBS(存储->记入列();)
        额度->已交 = true;
        树.当前.swap(组.后);
    } else 树.当前.swap(组.后);
    HY_L1_OBS(观测::置(观测::换根时, 观测::此刻());)
    return true;
}

发布结果 发布器::办理发布(const 发布请求& 输入, bool 引导, const 稳定码& 入口) {
    阶段 本段 = 阶段::预检;
    bool 引导已写{};
    try {
        片列 片;
        if (auto* 直接 = std::get_if<变化组>(&输入.输入)) {
            校验形态(*直接);
            片.push_back(直接);
        } else {
            std::set<const 变化组*> 独立;
            for (auto& 项 : std::get<std::vector<片段>>(输入.输入)) {
                if (!项.内容 || 项.归属.lock() != 归属) throw 结论::入口非法;
                if (!独立.insert(项.内容.get()).second) throw 结论::重复或基数冲突;
                片.push_back(项.内容.get());
            }
            if (片.empty()) throw 结论::入口非法;
        }
        // 技术绑定独立于五类结构引用。直接组和封存组合均以发表时的绑定为准。
        if (入口 != 稳定码{}) for (const auto* 段 : 片) for (const auto& 项 : 段->项) {
            auto* 删 = std::get_if<删除项>(&项.操作);
            if (删 && 删->原项.类别 == 种类::节点 && 删->原项.编码 == 入口) {
                发布结果 拒绝;
                拒绝.结果状态 = 结论::仍被引用;
                拒绝.失败阶段 = 阶段::重验;
                拒绝.诊断 = "入口技术绑定";
                return 拒绝;
            }
        }
        重办序 序{*this};
        bool 重办 = false, 补后排队 = false;
        占额 额度;
        for (;;) try {
            HY_L1_OBS(观测::加(观测::尝试);)
            // 本次重办先清除旧候选，仅沿用有界额度和余等。
            if (额度.所属) {
                auto& 旧 = 额度.暂放.front();
                旧.根.reset();
                字节串{}.swap(旧.变化);
                std::vector<页引>{}.swap(旧.退出);
            }
            if (重办) 序.等候(树.预算.get());
            本段 = 阶段::重验;
            if (停门.load()) throw 结论::未开放或已停门;
            auto 根 = 树.固定当前根();
            稳定码 起点;
            {
                HY_L1_OBS(观测::门段 采号{观测::号段};)
                std::lock_guard 锁(号锁);
                HY_L1_OBS(采号.取得();)
                起点 = 下号;
            }
            auto 组 = [&] {
                HY_L1_OBS(观测::分段 计准备{观测::准备时};)
                return 准备变化组(根, 片, 起点);
            }();
            本段 = 阶段::构页;
            {
                HY_L1_OBS(观测::分段 计页{观测::构页时};)
                组.后 = 组.增量.empty() ? 根 : 树.构造变化页(根, 组.增量, 存储 ? &组.退出 : nullptr);
            }
            for (const auto& 项 : 组.增量) {
                if (!项.新 && std::holds_alternative<节点>(*项.旧) &&
                    页树::流式核对(组.后, 对象码(*项.旧))) throw 结论::仍被引用;
            }
            for (const auto* 约 : 组.唯一范围) {
                const auto 数 = 页树::流式核对(组.后, 核对请求{计数项{约->范围}}, &组.附带依赖).数量高字在前;
                if (数.size() > 1 || (!数.empty() && 数[0] > 1)) throw 结论::重复或基数冲突;
            }
            for (const auto& 依赖 : 组.附带依赖) {
                端点保护(组.保护, 依赖.首);
                加保护(组.保护, {域序(依赖.表), 依赖.首, 依赖.次}, false);
            }
            if (组.增量.empty()) {
                // 零变化以本次取根为观察点，不消耗组序。
                组.回.结果状态 = 结论::零变化;
                return std::move(组.回);
            }
            if (序.已排 && !序.范围不变(组)) {
                序.退队();
                HY_L1_OBS(观测::加(观测::退让);)
                补后排队 = true;
            }
            本段 = 阶段::预留;
            if (存储) {
                HY_L1_OBS(观测::分段 计预留{观测::预留时};)
                if (组.始 != 组.界) 存储->预留号段(组.界);
                存储->保留队列额度(额度, 组.后, 组.增量);
                额度.暂放.front().退出.swap(组.退出);
            }
            // 缺页、扩号或范围变化均须退队。补齐后重新排队并核同当前根。
            if (补后排队) {
                序.等候(树.预算.get());
                补后排队 = false;
            }
            // 所有门和保护令均在离开本段时释放，此后才能移动保护集并排队。
            auto 提交 = [&] {
                // 引导期由实例独占入口串行，不能在持逻辑资源时等待落盘。
                本段 = 阶段::加锁;
                保护令 令{*this, 组.保护};
                if (!取得保护(令, 序)) { HY_L1_OBS(观测::加(观测::退让);) return false; }
                本段 = 阶段::分配;
                if (!复核及发号(组)) return false;
                if (!引导) {
                    本段 = 阶段::发表;
                    HY_L1_OBS(观测::门段 采队{观测::队门};)
                    std::unique_lock<std::mutex> 队锁;
                    if (存储) {
                        队锁 = std::unique_lock(存储->队门);
                        HY_L1_OBS(采队.取得();)
                    }
                    HY_L1_OBS(观测::门段 采门{观测::发布};)
                    std::unique_lock 锁(树.门);
                    HY_L1_OBS(采门.取得();)
                    if (!切换当前根已加锁(组, 存储 ? &额度 : nullptr)) return false;
                }
                return true;
            };
            if (!提交()) {
                序.退队();
                序.前始 = std::move(组.始);
                序.前范围 = std::move(组.保护);
                重办 = true;
                continue;
            }
            序.退队();
            if (引导) {
                本段 = 阶段::增量;
                存储->推进存储(额度);
                引导已写 = true;
                本段 = 阶段::发表;
                HY_L1_OBS(观测::门段 采门{观测::发布};)
                std::unique_lock 锁(树.门);
                HY_L1_OBS(采门.取得();)
                if (!切换当前根已加锁(组, nullptr)) throw 结论::内部不一致;
            } else if (存储) 存储->通知.notify_one();
            // 发布门和资源保护均已释放，旧根最后一个读者退场后再归还页框。
            页树::回收页(组.后);
            组.回.结果状态 = 结论::已发表;
            组.回.发表情况 = 确定性::已发表;
            组.回.保存情况 = !存储 ? 保存结论::不适用 : 引导 ? 保存结论::已确认 : 保存结论::尚未确认;
            return std::move(组.回);
        } catch (const 页额::需另备&) {
            序.退队();
            重办 = false;
            补后排队 = true;
            HY_L1_OBS(观测::加(观测::退让);)
        }
    } catch (结论 错) {
        发布结果 失败;
        失败.结果状态 = 错;
        失败.失败阶段 = 本段;
        if (错 == 结论::内部不一致 || 错 == 结论::提交未定 || 引导已写 ||
            错 == 结论::恢复证据冲突 || 错 == 结论::材料不完整 || 错 == 结论::库身份不符 ||
            错 == 结论::格式不支持 || 错 == 结论::保存故障) 停门 = true;
        if (引导已写 || (引导 && 错 == 结论::提交未定)) 失败.发表情况 = 确定性::未定;
        return 失败;
    }
}
}
