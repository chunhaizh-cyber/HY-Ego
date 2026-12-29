#include "结构.概念.h"
#include <algorithm>
#include <new>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using namespace 基础数据;
using 判 = 重构_概念结论;
using 步 = 重构_概念步骤;
using 概念 = 重构_概念类;
using 定义源 = 重构_治理类型来源;

constexpr std::array<const char*, 10> 字段标记{
    "HY-Ego/7160/特征概念类型/v1", "HY-Ego/7160/材料物理类型/v1",
    "HY-Ego/7160/闭区间下界/v1", "HY-Ego/7160/闭区间上界/v1",
    "HY-Ego/7160/比较规则/v1", "HY-Ego/7160/聚合规则/v1",
    "HY-Ego/7160/当前引用实例数量/v1", "HY-Ego/7140/概念生命周期/v1",
    "HY-Ego/7160/单位/v1", "HY-Ego/7160/名称关系/v1"
};
constexpr std::array<const char*, 2> 来源标记{
    "HY-Ego/8121/治理基础/安全值特征类型根/v1",
    "HY-Ego/8121/治理基础/服务值特征类型根/v1"
};

std::array<std::int64_t, 7> 正式定义(定义源 来源) noexcept {
    return {static_cast<std::int64_t>(重构_特征材料::I64标量),
        来源 == 定义源::安全值 ? 0 : INT64_MIN, INT64_MAX,
        static_cast<std::int64_t>(重构_特征比较::I64数值),
        static_cast<std::int64_t>(重构_特征聚合::I64连续值归组), 0,
        static_cast<std::int64_t>(重构_概念生命周期::活跃)};
}
} // namespace

重构_概念回执 重构_特征概念类::初始化(重构_引导方式 方式) noexcept {
    重构_概念回执 回;
    就绪_ = 允许建立_ = false;
    if (!所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    const bool 首建 = 方式 == 重构_引导方式::受控首建;
    if ((首建 && !所属_.首建_) || (!首建 && 方式 != 重构_引导方式::原库重开)) {
        回.状态 = 判::输入非法;
        return 回;
    }
    try {
        std::array<稳定码, 10> 新{};
        auto& 库 = 所属_.库_;
        if (!概念::定位(库, 字段标记, 新, 回)) return 回;
        const auto 缺 = std::count(新.begin(), 新.end(), 稳定码{});
        if (缺) {
            if (缺 != 新.size() || !首建 || 键_[0] != 稳定码{}) {
                回.状态 = 判::材料缺失;
                return 回;
            }
            变化组 组;
            for (auto 标 : 字段标记) 概念::加标记(组, 标);
            if (!概念::提交(库, std::move(组), 回)) return 回;
            if (!概念::定位(库, 字段标记, 新, 回)) { 概念::失败(回, 回.状态); return 回; }
            for (std::size_t i = 0; i < 新.size(); ++i) {
                if (新[i] == 稳定码{} || (回.发表->发表情况 == 确定性::已发表
                    && 新[i] != 回.发表->映射[2*i].编码)) {
                    概念::失败(回, 判::前提变化);
                    return 回;
                }
            }
        }
        if (键_[0] != 稳定码{} && 键_ != 新) { 回.状态 = 判::前提变化; return 回; }
        for (const auto& 码 : 新) for (const auto& 已有 : 所属_.键_)
            if (码 == 已有) { 概念::失败(回, 判::重复身份); return 回; }
        键_ = 新;
        就绪_ = true;
        允许建立_ = 首建;
        回.状态 = 判::就绪;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}

重构_先天类型结果 重构_特征概念类::取类型(定义源 来源, bool 新建) const noexcept {
    重构_先天类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    const auto 位 = static_cast<std::size_t>(来源);
    if (位 >= 来源标记.size()) { 回.状态 = 判::输入非法; return 回; }
    auto& 库 = 所属_.库_;
    const auto& 类型键 = 所属_.键_[0];
    const auto& 根 = 所属_.键_[6];
    const auto 定义 = 正式定义(来源);
    try {
        std::array<稳定码, 1> 位置{};
        auto 找 = [&] { return 概念::定位(库, std::span(来源标记).subspan(位, 1), 位置, 回); };
        if (!找()) return 回;
        auto& 本 = 位置[0];
        if (本 == 稳定码{}) {
            if (!新建 || !允许建立_) { 回.状态 = 判::未找到; return 回; }
            变化组 组;
            重构_四本体根 依据{};
            if (!所属_.核根(1, 2, 所属_.键_, 依据, 回, &组)) return 回;
            读取请求 求;
            for (auto 标 : 字段标记) 求.项.push_back(概念::标记项(标));
            读取结果 取;
            if (!概念::读(库, 求, 取, 回)) return 回;
            for (std::size_t i = 0; i < 键_.size(); ++i) {
                if (!概念::核标记(取.逐项[i], 字段标记[i], 键_[i], 回)) return 回;
                组.前提.emplace_back(集合要求{std::move(求.项[i]),
                    std::vector<记录>{*取.逐项[i].front().全项}, true});
            }
            概念::加标记(组, 来源标记[位], 端点{根});
            const 端点 新{本片位置{0}};
            组.项.push_back(变化项{新字段{新, 类型键, 端点{键_[0]}}});
            for (std::size_t i = 0; i < 定义.size(); ++i)
                组.项.push_back(变化项{新字段{新, 键_[i+1], 直接值{定义[i]}}});
            if (!概念::提交(库, std::move(组), 回)) return 回;
            if (回.发表->发表情况 == 确定性::已发表) 本 = 回.发表->映射.front().编码;
            else if (!找() || 本 == 稳定码{}) return 回;
        }
        auto 核定义 = [&]() -> 判 {
            回.步骤 = 步::独读;
            读取请求 求;
            求.项.push_back(概念::标记项(来源标记[位]));
            求.项.push_back(读取项{邻接项{本, 方向::入向, 边类::父子}});
            求.项.push_back(读取项{宿主字段项{根, 类型键}});
            求.项.push_back(读取项{宿主字段项{本, 类型键}});
            for (std::size_t i = 1; i < 键_.size(); ++i)
                求.项.push_back(读取项{宿主字段项{本, 键_[i]}});
            读取结果 取;
            if (!概念::读(库, 求, 取, 回) || !概念::核标记(取.逐项[0], 来源标记[位], 本, 回))
                return 回.状态;
            const auto& 组 = 取.逐项;
            for (std::size_t i = 1; i < 11; ++i) {
                if (组[i].empty()) return 判::材料缺失;
                if (组[i].size() != 1) return 判::重复身份;
                if (!组[i].front().全项) return 判::内部不一致;
            }
            if (!组[11].empty() || !组[12].empty()) return 判::结构损坏;
            auto* 边 = std::get_if<外部关系>(&*组[1].front().全项);
            if (!边 || 边->类型 != 边类::父子 || 边->源 != 根 || 边->目标 != 本 || 边->角色)
                return 判::结构损坏;
            if (回.发表 && 回.发表->发表情况 == 确定性::已发表 && 回.发表->映射[0].父边 != 边->编码)
                return 判::内部不一致;
            auto 当前 = 定义;
            for (std::size_t i = 2; i < 11; ++i) {
                auto* 字 = std::get_if<字段关系>(&*组[i].front().全项);
                if (!字 || 字->宿主 != (i == 2 ? 根 : 本)
                    || 字->键 != (i <= 3 ? 类型键 : 键_[i-3])) return 判::结构损坏;
                if (i <= 3) {
                    if (字->内容 != 字段内容{i == 2 ? 所属_.键_[2] : 键_[0]}) return 判::结构损坏;
                } else {
                    auto* 值 = std::get_if<直接值>(&字->内容);
                    auto* 数 = 值 ? std::get_if<std::int64_t>(值) : nullptr;
                    if (!数 || (i == 9 ? *数 < 0 : *数 != 定义[i-4])) return 判::结构损坏;
                    当前[i-4] = *数;
                }
            }
            回.信息.emplace(重构_先天类型信息{{本}, {根}, 来源, static_cast<重构_特征材料>(当前[0]),
                当前[1], 当前[2], static_cast<重构_特征比较>(当前[3]), static_cast<重构_特征聚合>(当前[4]),
                当前[5], static_cast<重构_概念生命周期>(当前[6]), std::nullopt});
            return 判::已读取;
        };
        auto 状态 = 核定义();
        if (状态 != 判::已读取) { 概念::失败(回, 状态); return 回; }
        回.状态 = !新建 ? 判::已读取 :
            回.发表 && 回.发表->发表情况 == 确定性::已发表 ? 判::已建立 : 判::已复用;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}

重构_先天类型结果 重构_特征概念类::读取先天类型(定义源 来源) const noexcept {
    return 取类型(来源, false);
}

重构_先天类型结果 重构_特征概念类::建立或取得先天类型(定义源 来源) noexcept {
    return 取类型(来源, true);
}

重构_先天类型结果 重构_特征概念类::获取先天类型(const 重构_概念身份& 身份) const noexcept {
    重构_先天类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return 回; }
    try {
        回.步骤 = 步::定位;
        读取请求 求;
        求.项.push_back(读取项{宿主字段项{身份.编码, 身份.编码}});
        读取结果 取;
        if (!概念::读(所属_.库_, 求, 取, 回)) return 回;
        const auto& 组 = 取.逐项.front();
        回.状态 = 判::非本类;
        if (组.empty()) return 回;
        if (组.size() != 1 || !组.front().全项) { 回.状态 = 判::结构损坏; return 回; }
        auto* 字 = std::get_if<字段关系>(&*组.front().全项);
        auto* 直 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
        auto* 文 = 直 ? std::get_if<std::string>(直) : nullptr;
        if (文) for (std::size_t i = 0; i < 来源标记.size(); ++i) if (*文 == 来源标记[i]) {
            auto 查 = 读取先天类型(static_cast<定义源>(i));
            if (查.信息 && 查.信息->身份 != 身份) {
                查.状态 = 判::前提变化;
                查.信息.reset();
            }
            return 查;
        }
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}
} // namespace 海中鱼巣
