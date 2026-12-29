#include "结构.自然句.h"
#include <algorithm>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*,4> 标记{类型标记, "HY-Ego/4240/18/自然句类型/v1",
    "HY-Ego/2320/起始标量/v1", "HY-Ego/2320/结束标量/v1"};
读取项 句项(稳定码 段, std::optional<std::int64_t> 序 = {}) {
    return 读取项{邻接项{段, 方向::出向, 边类::父子, 序}};
}
bool 合界(const 重构_句界& 界, std::int64_t 下限, std::int64_t 上限) {
    return 下限 <= 界.起始 && 界.起始 < 界.结束 && 界.结束 <= 上限;
}
}
重构_自然句类::重构_自然句类(重构_文章类& 文) noexcept : 文章_(文), 库_(文.库_) {}

答 重构_自然句类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (!文章_.就绪_) { 回.状态 = 判::未初始化; return; }
        就绪_ = 初始化键(库_, 方式, 标记, 键_, 回);
    });
}

bool 重构_自然句类::读句(const 重构_段落信息& 段, std::optional<std::int64_t> 序,
    std::vector<重构_自然句信息>& 出, 答& 回) const {
    读取请求 求;
    求.项.push_back(句项(段.身份.编码, 序));
    读取结果 读;
    回.步骤 = 步::定位;
    if (!取(库_, 求, 读, 回)) return false;
    if (读.逐项[0].empty()) return true;
    std::vector<外部关系> 列;
    for (const auto& 项 : 读.逐项[0]) {
        auto 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
        if (!边 || 边->编码 != 项.编码 || 边->角色 <= 0 || 边->源 != 段.身份.编码 ||
            边->类型 != 边类::父子 || (序 && 边->角色 != *序)) { 回.状态 = 判::损坏; return false; }
        列.push_back(*边);
    }
    std::sort(列.begin(), 列.end(), [](auto& a, auto& b) { return a.角色 < b.角色; });
    for (const auto& 边 : 列) {
        求.项.push_back(读取项{邻接项{边.目标, 方向::入向, 边类::父子}});
        for (auto j : {0,2,3}) 求.项.push_back(读取项{宿主字段项{边.目标, 键_[j]}});
    }
    if (!取(库_, 求, 读, 回)) return false;
    回.步骤 = 步::核验;
    const auto& 行 = 读.逐项;
    if (行[0].size() != 列.size()) { 回.状态 = 判::前提变化; return false; }
    if (序 && 列.size() != 1) { 回.状态 = 判::重复; return false; }
    std::vector<bool> 已见(列.size());
    for (const auto& 项 : 行[0]) {
        auto 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
        if (!边 || 边->角色 <= 0) { 回.状态 = 判::损坏; return false; }
        auto i = 序 ? 0 : static_cast<std::size_t>(边->角色 - 1);
        if (i >= 列.size() || 已见[i] || *边 != 列[i]) { 回.状态 = 判::损坏; return false; }
        已见[i] = true;
    }
    auto 下限 = 段.起始;
    std::size_t 位 = 1;
    for (const auto& 边 : 列) {
        auto 入 = 条文内部::取边(行[位], 回);
        if (!入 || !核引用(行[位+1], 边.目标, 键_[0], 键_[1], 回)) return false;
        if (*入 != 边) { 回.状态 = 判::损坏; return false; }
        auto 起 = 条文内部::取值(行[位+2], 边.目标, 键_[2], 回);
        if (!起) return false;
        auto 止 = 条文内部::取值(行[位+3], 边.目标, 键_[3], 回);
        if (!止) return false;
        auto a = std::get_if<std::int64_t>(起);
        auto b = std::get_if<std::int64_t>(止);
        if (!a || !b || !合界({*a,*b}, 下限, 段.结束)) { 回.状态 = 判::损坏; return false; }
        出.push_back({{边.目标}, 段.身份, 段.原文, 段.语言, 边.编码, 边.角色, {*a,*b}});
        下限 = *b;
        位 += 4;
    }
    return true;
}

重构_句组结果 重构_自然句类::读取组成(重构_段落身份 父) const noexcept {
    return 受理<重构_句组结果>([&](重构_句组结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        auto 段 = 文章_.获取段落(父);
        if (!段.信息) { static_cast<答&>(回) = std::move(static_cast<答&>(段)); return; }
        std::vector<重构_自然句信息> 出;
        if (!读句(*段.信息, {}, 出, 回)) return;
        回.组成 = std::move(出);
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

重构_自然句结果 重构_自然句类::获取自然句(重构_自然句身份 句) const noexcept {
    return 受理<重构_自然句结果>([&](重构_自然句结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (句.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        读取请求 求;
        求.项 = {读取项{邻接项{句.编码, 方向::入向, 边类::父子}}, 读取项{宿主字段项{句.编码, 键_[0]}}};
        读取结果 读;
        回.步骤 = 步::定位;
        if (!取(库_, 求, 读, 回)) return;
        if (读.逐项[0].empty()) { 回.状态 = 判::未找到; return; }
        auto 边 = 条文内部::取边(读.逐项[0], 回);
        if (!边 || !核引用(读.逐项[1], 句.编码, 键_[0], 键_[1], 回)) return;
        auto 段 = 文章_.获取段落({边->源});
        if (!段.信息) { static_cast<答&>(回) = std::move(static_cast<答&>(段)); return; }
        std::vector<重构_自然句信息> 出;
        if (!读句(*段.信息, 边->角色, 出, 回)) return;
        if (出.size() != 1 || 出[0].身份.编码 != 句.编码 || 出[0].组成边 != 边->编码) {
            回.状态 = 判::损坏; return;
        }
        回.信息 = 出[0];
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

重构_句组结果 重构_自然句类::保存组成(重构_段落身份 父, 重构_材料身份 文,
    std::span<const 重构_句界> 界) const noexcept {
    return 受理<重构_句组结果>([&](重构_句组结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (界.empty() || 文.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        auto 段 = 文章_.获取段落(父);
        if (!段.信息) { static_cast<答&>(回) = std::move(static_cast<答&>(段)); return; }
        if (段.信息->原文.编码 != 文.编码) { 回.状态 = 判::引用冲突; return; }
        auto 下限 = 段.信息->起始;
        for (auto 项 : 界) {
            if (!合界(项, 下限, 段.信息->结束)) { 回.状态 = 判::输入非法; return; }
            下限 = 项.结束;
        }
        std::vector<重构_自然句信息> 出;
        if (!读句(*段.信息, {}, 出, 回)) return;
        const bool 新 = 出.empty();
        if (新) {
            变化组 组;
            组.前提.emplace_back(集合要求{句项(父.编码), std::vector<记录>{}, false});
            std::int64_t 序 = 0;
            for (const auto& 项 : 界) {
                本片位置 本{组.项.size()};
                组.项.push_back(变化项{新节点{端点{父.编码}, ++序}});
                组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
                组.项.push_back(变化项{新字段{本, 键_[2], 直接值{项.起始}}});
                组.项.push_back(变化项{新字段{本, 键_[3], 直接值{项.结束}}});
            }
            回.步骤 = 步::发布;
            const auto 数 = 组.项.size();
            if (!核发表(库_.发布({std::move(组)}), 数, 回)) return;
            auto 独 = 读取组成(父);
            回.步骤 = 步::独读;
            if (!独.组成) { 失败(回, 独.状态); return; }
            出 = std::move(*独.组成);
        }
        if (界.size() != 出.size()) { 失败(回, 新 ? 判::损坏 : 判::引用冲突); return; }
        for (std::size_t i = 0; i < 出.size(); ++i) {
            if (出[i].范围 != 界[i]) { 失败(回, 新 ? 判::损坏 : 判::引用冲突); return; }
            if (新 && (出[i].身份.编码 != 回.发表->映射.at(i*4).编码 ||
                出[i].组成边 != 回.发表->映射.at(i*4).父边)) { 失败(回, 判::损坏); return; }
        }
        回.组成 = std::move(出);
        回.步骤 = 步::交付;
        回.状态 = 新 ? 判::新建 : 判::复用;
    });
}
} // namespace 海中鱼巣
