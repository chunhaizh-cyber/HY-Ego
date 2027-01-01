#include "结构.存在集合.h"
#include "结构.存在.h"
#include "结构.概念.h"
#include "结构.词条.h"
#include "结构.不可变材料.h"
#include <algorithm>
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array 集合名{
    "HY-Ego/7160/存在集合快照类型/v1", "HY-Ego/7160/非空快照所属类型/v1",
    "HY-Ego/7160/已知空快照所属类型/v1", "HY-Ego/7160/快照存在成员/v1",
    "HY-Ego/7160/完整快照域项/v1", "HY-Ego/7160/约束实例成员/v1",
    "HY-Ego/7160/约束概念成员/v1", "HY-Ego/7160/约束概念子集/v1",
    "HY-Ego/7160/约束至少一个成员/v1", "HY-Ego/7160/完整集合项数/v1"
};
using 项集 = std::set<std::pair<std::size_t, 稳定码>>;
项集 归一(const 重构_集合内容& 原, 稳定码 类型) {
    项集 项;
    if (auto* 快 = std::get_if<重构_存在快照>(&原)) {
        for (auto 成员 : 快->成员) 项.emplace(3, 成员.编码);
    } else if (auto* 域 = std::get_if<重构_快照有限域>(&原)) {
        for (auto 码 : 域->快照) 项.emplace(4, 码);
    } else {
        const auto& 规 = std::get<重构_成员约束域>(原);
        for (auto 成员 : 规.必含) 项.emplace(5, 成员.编码);
        for (auto 类 : 规.至少一个属于) 项.emplace(6, 类);
        for (auto 类 : 规.全部属于) 项.emplace(7, 类);
        if (规.非空) 项.emplace(8, 类型);
    }
    return 项;
}
}

bool 重构_存在类::核集合目标(稳定码 点, bool 为概念, 稳定码& 类, 变化组& 组, 答& 回) const {
    if (!可用() || !组成就绪_) { 回.状态 = 判::未初始化; return false; }
    if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return false; }
    读取请求 求;
    概念_.取证(求, {});
    const auto 起 = 求.项.size();
    if (!为概念) 取证(求, 点, true);
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回) || !概念_.核验(读, 0, {}, 回)) return false;
    if (为概念) 类 = 点;
    else {
        // 类型、概念引用和持有范围已在同组保护。按码项不能作为 L1 的集合前提。
        if (读.逐项[起].empty()) {
            读取请求 查;
            查.项 = {读取项{按码项{种类::节点, 点}}};
            读取结果 节;
            if (!取(库_, 查, 节, 回)) return false;
            回.状态 = 节.逐项[0].empty() ? 判::未找到 : 判::非本类;
            return false;
        }
        auto* 型 = 定键内部::单字段(读.逐项[起], 点, 键_[0], 回);
        if (!型) return false;
        if (型->内容 != 字段内容{键_[1]}) { 回.状态 = 判::非本类; return false; }
        if (!核子身份(读, 起, 点, 类, 回)) return false;
    }
    if (类 == 概念_.根_) return true;
    return 概念_.核专属目标(类, 组成键_[0], 组, 回);
}

答 重构_特征概念类::初始化存在集合(const 重构_存在类& 存在, 重构_引导方式 方式) noexcept {
    成员服务_ = nullptr;
    return 受理<答>([&](答& 回) {
        if (!就绪_ || !所属_.就绪_ || !存在.可用() || !存在.组成就绪_) { 回.状态 = 判::未初始化; return; }
        if (&存在.库_ != &所属_.库_ || &存在.概念_ != &所属_.存在引用() ||
            允许建立_ != (方式 == 重构_引导方式::受控首建)) { 回.状态 = 判::输入非法; return; }
        if (初始化键(所属_.库_, 方式, 集合名, 集合键_, 回)) 成员服务_ = &存在;
    });
}

重构_集合结果 重构_特征概念类::取集合(稳定码 指定, const 重构_集合内容* 入, 变化组* 联) const noexcept {
    return 受理<重构_集合结果>([&](重构_集合结果& 回) {
        auto 拒 = [&](判 因 = 判::损坏) { 回.状态 = 因; return false; };
        if (!就绪_ || !成员服务_) { 拒(判::未初始化); return; }
        if ((入 && (联 || 指定 != 稳定码{})) || (!入 && 指定 == 稳定码{})) { 拒(判::输入非法); return; }
        if (入 && !允许建立_) { 拒(判::范围未开放); return; }
        变化组 局;
        auto& 组 = 联 ? *联 : 局;
        auto& 库 = 所属_.库_;
        auto& 键 = 集合键_;
        回.步骤 = 步::定位;
        auto 类 = 取非标量(重构_非标量来源::交互对象, false, &组);
        if (!类.信息) { 词条内部::交付概念失败(类, 回); return; }
        const auto 类型 = 类.信息->身份.编码;
        const auto 类键 = 所属_.取本体标识().类型字段;
        读取请求 求;
        for (auto 文 : 集合名) 求.项.push_back(标记项(文));
        读取结果 读;
        if (!取保护(库, 求, 读, 组, 回)) return;
        for (std::size_t i = 0; i < 键.size(); ++i)
            if (!正确标记(读.逐项[i], 集合名[i], 键[i], 回)) return;
        // 一份物理载体只有一种形状。快照不挂接成员，域只挂在该 FT 下。
        auto 取一 = [&](稳定码 点, 重构_集合材料& 实, 项集& 项) {
            读取请求 查;
            查.项 = {读取项{宿主字段项{点, 键_[8]}}, 读取项{宿主字段项{点, 类键}},
                读取项{邻接项{点, 方向::入向, 边类::父子}}, 读取项{宿主字段项{点, 键_[6]}},
                读取项{宿主字段项{点, 键_[7]}}};
            for (std::size_t i = 1; i < 键.size(); ++i) 查.项.emplace_back(读取项{宿主字段项{点, 键[i]}});
            读取结果 见;
            if (!取保护(库, 查, 见, 组, 回)) return false;
            auto& 行 = 见.逐项;
            if (行[1].empty()) {
                读取请求 定;
                定.项 = {读取项{按码项{种类::节点, 点}}};
                读取结果 节;
                if (!取(库, 定, 节, 回)) return false;
                return 拒(节.逐项[0].empty() ? 判::未找到 : 判::材料缺失);
            }
            if (!行[0].empty()) return 拒(判::非本类);
            const auto* 栏 = 定键内部::单字段(行[1], 点, 类键, 回);
            if (!栏) return false;
            const bool 快照 = 栏->内容 == 字段内容{键[0]};
            if (!快照 && 栏->内容 != 字段内容{键_[0]}) return 拒(判::非本类);
            实.身份 = 点;
            实.类型 = 类型;
            if (快照) {
                if (!行[2].empty() || !行[3].empty() || !行[4].empty()) return 拒();
                if (行[5].empty() == 行[6].empty()) return 拒();
                auto 位 = 行[5].empty() ? 2u : 1u;
                if (!核引用(行[4+位], 点, 键[位], 类型, 回)) return false;
                if (行[7].empty() != (位 == 2)) return 拒();
            } else {
                const auto* 边 = 条文内部::取边(行[2], 回);
                if (!边) return false;
                if (边->源 != 类型 || 边->目标 != 点 || 边->角色 || 边->类型 != 边类::父子)
                    return 拒(判::非本类);
                for (std::size_t j = 5; j <= 7; ++j) if (!行[j].empty()) return 拒();
                const auto* 次 = 条文内部::取值(行[3], 点, 键_[6], 回);
                if (!次) return false;
                const auto* 数 = std::get_if<std::int64_t>(次);
                if (!数 || *数 < 0) return 拒();
                实.引用实例数 = *数;
                const auto* 生 = 条文内部::取值(行[4], 点, 键_[7], 回);
                if (!生) return false;
                if (*生 != 直接值{std::int64_t{1}}) return 拒(判::引用冲突);
            }
            const bool 有限 = !行[8].empty();
            for (std::size_t i = 3; i <= 8; ++i) for (const auto& 命 : 行[4+i]) {
                if (快照 ? i != 3 : 有限 ? i != 4 : i < 5) return 拒();
                const auto* 字 = std::get_if<字段关系>(&*命.全项);
                const auto* 引 = 字 ? std::get_if<稳定码>(&字->内容) : nullptr;
                if (!引 || *引 == 稳定码{} || *引 == 点 || 字->编码 != 命.编码 ||
                    字->宿主 != 点 || 字->键 != 键[i] || (i == 8 && *引 != 类型)) return 拒();
                if (!项.emplace(i, *引).second) return 拒(判::重复);
            }
            auto* 数量 = 条文内部::取值(行[13], 点, 键[9], 回);
            if (!数量) return false;
            if ((!快照 && 项.empty()) || *数量 != 直接值{static_cast<std::int64_t>(项.size())}) return 拒();
            if (快照) {
                auto& 出 = 实.内容.emplace<重构_存在快照>();
                for (auto& 项目 : 项) 出.成员.push_back({项目.second});
            } else if (有限) {
                auto& 出 = 实.内容.emplace<重构_快照有限域>();
                for (auto& 项目 : 项) 出.快照.push_back(项目.second);
            } else {
                auto& 出 = 实.内容.emplace<重构_成员约束域>();
                for (auto& [位, 码] : 项) {
                    if (位 == 5) 出.必含.push_back({码});
                    if (位 == 6) 出.至少一个属于.push_back(码);
                    if (位 == 7) 出.全部属于.push_back(码);
                    if (位 == 8) 出.非空 = true;
                }
            }
            return true;
        };
        auto 核项 = [&](const 项集& 项) {
            for (auto& [位, 码] : 项) {
                if (码 == 稳定码{}) return 拒(判::输入非法);
                稳定码 属{};
                if (位 == 4) {
                    重构_集合材料 快{};
                    项集 内;
                    if (!取一(码, 快, 内)) return false;
                    if (!std::holds_alternative<重构_存在快照>(快.内容)) return 拒(判::非本类);
                    for (auto& 成 : 内) if (!成员服务_->核集合目标(成.second, false, 属, 组, 回)) return false;
                } else if (位 != 8 && !成员服务_->核集合目标(码, 位 == 6 || 位 == 7, 属, 组, 回)) return false;
            }
            return true;
        };
        重构_集合材料 实{};
        回.步骤 = 步::核验;
        if (!入) {
            项集 项;
            if (!取一(指定, 实, 项) || !核项(项)) return;
        } else {
            const bool 快 = std::holds_alternative<重构_存在快照>(*入);
            const auto 项 = 归一(*入, 类型);
            if (!快 && 项.empty()) { 拒(判::输入非法); return; }
            if (!核项(项)) return;
            const auto [位, 引] = 项.empty() ? std::pair<std::size_t,稳定码>{2, 类型} : *项.begin();
            求.项 = {读取项{目标引用项{引, 键[位]}}};
            if (!取保护(库, 求, 读, 组, 回)) return;
            const auto 前 = 组.前提.size() - 1;
            for (const auto& 命 : 读.逐项[0]) {
                const auto* 字 = std::get_if<字段关系>(&*命.全项);
                if (!字 || 字->编码 != 命.编码 || 字->键 != 键[位] ||
                    字->内容 != 字段内容{引} || 字->宿主 == 稳定码{}) { 拒(); return; }
                重构_集合材料 候{};
                项集 所见;
                if (!取一(字->宿主, 候, 所见)) return;
                if (项 != 所见 || 候.内容.index() != 入->index()) continue;
                if (实.身份 != 稳定码{}) { 拒(判::重复); return; }
                实 = std::move(候);
            }
            if (实.身份 == 稳定码{}) {
                // 仅空值独占 FT 空集位。非空集合允许共享成员，以完整候选前提防并发重建。
                if (项.empty()) std::get<集合要求>(组.前提.at(前)).最终唯一 = true;
                const 本片位置 点{0};
                组.项.emplace_back(变化项{快 ? 新节点{} : 新节点{端点{类型}, 0}});
                auto 写 = [&](稳定码 栏, 写入内容 内容) {
                    组.项.emplace_back(变化项{新字段{点, 栏, std::move(内容)}});
                };
                写(类键, 端点{快 ? 键[0] : 键_[0]});
                if (快) 写(键[项.empty() ? 2 : 1], 端点{类型});
                else {
                    写(键_[6], 直接值{std::int64_t{0}});
                    写(键_[7], 直接值{std::int64_t{1}});
                }
                写(键[9], 直接值{static_cast<std::int64_t>(项.size())});
                for (auto& [序, 码] : 项) 写(键[序], 端点{码});
                回.步骤 = 步::发布;
                const auto 数 = 组.项.size();
                if (!核发表(库.发布({std::move(组)}), 数, 回)) return;
                auto 后 = 取集合(回.发表->映射.at(0).编码, nullptr, nullptr);
                回.底座 = std::move(后.底座);
                if (!后.信息) { 失败(回, 后.状态); return; }
                if (后.信息->类型 != 类型 || 后.信息->内容.index() != 入->index() ||
                    归一(后.信息->内容, 类型) != 项) { 失败(回, 判::前提变化); return; }
                回.信息 = std::move(后.信息);
                回.状态 = 判::新建;
                回.步骤 = 步::交付;
                return;
            }
        }
        if (!联 && !同根复核(库, 组, 回)) return;
        回.信息.emplace(std::move(实));
        回.状态 = 入 ? 判::复用 : 判::已读;
        回.步骤 = 步::交付;
    });
}

重构_集合比较结果 重构_特征概念类::比较存在集合(稳定码 快照, 稳定码 参照) const noexcept {
    return 受理<重构_集合比较结果>([&](重构_集合比较结果& 回) {
        变化组 组;
        auto 甲 = 取集合(快照, nullptr, &组);
        if (!甲.信息) { static_cast<答&>(回) = std::move(甲); return; }
        const auto* 值 = std::get_if<重构_存在快照>(&甲.信息->内容);
        if (!值) { 回.状态 = 判::非本类; return; }
        auto 乙 = 取集合(参照, nullptr, &组);
        if (!乙.信息) { static_cast<答&>(回) = std::move(乙); return; }
        if (乙.信息->类型 != 甲.信息->类型) { 回.状态 = 判::引用冲突; return; }
        回.步骤 = 步::核验;
        std::int64_t 果{};
        if (auto* 另 = std::get_if<重构_存在快照>(&乙.信息->内容)) {
            auto 定 = 取二次定义(重构_二次算法::存在集合判等, {}, false, &组);
            if (!定.信息) { static_cast<答&>(回) = std::move(定); return; }
            if (定.信息->输入类型 != 甲.信息->类型) { 回.状态 = 判::引用冲突; return; }
            果 = *值 == *另 ? 10000 : 0;
        } else if (auto* 域 = std::get_if<重构_快照有限域>(&乙.信息->内容)) {
            for (auto 点 : 域->快照) {
                auto 项 = 取集合(点, nullptr, &组);
                if (!项.信息) { static_cast<答&>(回) = std::move(项); return; }
                if (项.信息->内容 == 甲.信息->内容) 果 = 1;
            }
        } else {
            const auto& 限 = std::get<重构_成员约束域>(乙.信息->内容);
            bool 合 = !限.非空 || !值->成员.empty();
            std::set<稳定码> 身份, 类别;
            for (auto 成 : 值->成员) {
                稳定码 类{};
                if (!成员服务_->核集合目标(成.编码, false, 类, 组, 回)) return;
                身份.insert(成.编码);
                类别.insert(类);
            }
            const auto 根 = 所属_.存在引用().根_;
            for (auto 点 : 限.必含) 合 &= 身份.contains(点.编码);
            for (auto 类 : 限.至少一个属于) 合 &= 类 == 根 ? !身份.empty() : 类别.contains(类);
            for (auto 类 : 限.全部属于) 合 &= 类 == 根 || 类别.empty() || (类别.size() == 1 && 类别.contains(类));
            果 = 合 ? 1 : 0;
        }
        if (!同根复核(所属_.库_, 组, 回)) return;
        回.结果 = 果;
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_特征概念类::核集合史(重构_值史投影& 实, 变化组& 组, 答& 回) const {
    if (!成员服务_) { 回.状态 = 判::未初始化; return false; }
    std::set<稳定码> 历;
    for (const auto& 命 : 实.历史) {
        const auto* 码 = std::get_if<稳定码>(&命.值);
        if (!码) { 回.状态 = 判::损坏; return false; }
        auto 快 = 取集合(*码, nullptr, &组);
        if (!快.信息) { 回 = std::move(static_cast<答&>(快)); return false; }
        auto* 值 = std::get_if<重构_存在快照>(&快.信息->内容);
        if (!值 || 快.信息->类型 != 实.类型根) { 回.状态 = 判::引用冲突; return false; }
        历.insert(*码);
        if (命.值 == 实.当前.当前值) 实.当前集合 = std::move(*值);
    }
    if (历.empty() && 实.当前.所属特征概念 == 实.类型根) return true;
    auto 域 = 取集合(实.当前.所属特征概念, nullptr, &组);
    if (!域.信息) { 回 = std::move(static_cast<答&>(域)); return false; }
    auto* 值 = std::get_if<重构_快照有限域>(&域.信息->内容);
    if (!值 || 域.信息->类型 != 实.类型根 || 域.信息->引用实例数 <= 0 ||
        !std::ranges::equal(值->快照, 历)) { 回.状态 = 判::引用冲突; return false; }
    return true;
}
} // namespace 海中鱼巣
