#include "结构.复合参与.h"
#include "结构.方法登记.h"
#include "结构.概念.h"
#include <algorithm>
#include <set>
#include <new>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using namespace 基础数据;
using 判 = 重构_概念结论;
using 步 = 重构_概念步骤;
using 概念 = 重构_概念类;
using 定义源 = 重构_治理类型来源;

constexpr std::array<const char*, 17> 字段标记{
    "HY-Ego/7160/特征概念类型/v1", "HY-Ego/7160/材料物理类型/v1",
    "HY-Ego/7160/闭区间下界/v1", "HY-Ego/7160/闭区间上界/v1",
    "HY-Ego/7160/比较规则/v1", "HY-Ego/7160/聚合规则/v1",
    "HY-Ego/7160/当前引用实例数量/v1", "HY-Ego/7140/概念生命周期/v1",
    "HY-Ego/7160/单位/v1", "HY-Ego/7160/名称关系/v1",
    "HY-Ego/7160/引用语义字段/v1", "HY-Ego/7160/概念定义引用域/v1",
    "HY-Ego/7160/I64分量节点类型/v1", "HY-Ego/7160/分量角色字段/v1",
    "HY-Ego/7160/红分量/v1", "HY-Ego/7160/绿分量/v1", "HY-Ego/7160/蓝分量/v1"
};
constexpr std::array<const char*,6> 非标量标记{
    "HY-Ego/7160/5.5/概念名称挂接/v1", "HY-Ego/7160/先天/RGB颜色/v1", "HY-Ego/7150/先天/所属整体/v1",
    "HY-Ego/5380/先天/交互者/v1", "HY-Ego/5380/先天/所在场景/v1", "HY-Ego/5380/先天/参与交互者/v1"
};
struct 标量合同 {
    定义源 来源;
    const char* 自键;
    std::int64_t 下界,上界;
};
constexpr 标量合同 标量表[]{
    {定义源::安全值,"HY-Ego/8121/治理基础/安全值特征类型根/v1",0,INT64_MAX},
    {定义源::服务值,"HY-Ego/8121/治理基础/服务值特征类型根/v1",INT64_MIN,INT64_MAX},
    {定义源::方法启用,"HY-Ego/5350/方法启用特征类型根/v1",0,1},
    {定义源::条件结果配对数,"HY-Ego/5350/条件结果配对数特征类型根/v1",0,INT64_MAX},
    {定义源::已知结果配对数,"HY-Ego/5350/已知结果配对数特征类型根/v1",0,INT64_MAX},
    {定义源::任务状态,"HY-Ego/5260/任务状态特征类型根/v1",1,15},
    {定义源::任务服务值,"HY-Ego/5260/任务服务值特征类型根/v1",INT64_MIN,INT64_MAX},
    {定义源::任务承接依据,"HY-Ego/5260/任务承接依据特征类型根/v1",1,8},
    {定义源::任务候选结论,"HY-Ego/5260/任务候选结论特征类型根/v1",1,2},
    {定义源::任务条件结论,"HY-Ego/5260/任务条件结论特征类型根/v1",1,3},
    {定义源::任务执行进入结论,"HY-Ego/5260/任务执行进入结论特征类型根/v1",1,2},
    {定义源::任务影响评估结论,"HY-Ego/5260/任务影响评估结论特征类型根/v1",1,21},
    {定义源::任务后继决议,"HY-Ego/5260/任务后继决议特征类型根/v1",1,5},
    {定义源::方法运行次数,"HY-Ego/5350/方法运行次数特征类型根/v1",0,INT64_MAX},
    {定义源::方法成功次数,"HY-Ego/5350/方法成功次数特征类型根/v1",0,INT64_MAX},
    {定义源::方法可靠度,"HY-Ego/5350/方法可靠度特征类型根/v1",0,10000}
};
static_assert([] {
    for (size_t i=0;i<std::size(标量表);++i) {
        if (static_cast<size_t>(标量表[i].来源)!=i || 标量表[i].下界>标量表[i].上界) return false;
        for (size_t j=0;j<i;++j) if (std::string_view(标量表[i].自键)==标量表[j].自键) return false;
    }
    return true;
}());

std::array<std::int64_t, 7> 正式定义(const 标量合同& 定) noexcept {
    return {static_cast<std::int64_t>(重构_特征材料::I64标量),定.下界,定.上界,
        static_cast<std::int64_t>(重构_特征比较::I64数值),
        static_cast<std::int64_t>(定.来源 == 定义源::安全值 || 定.来源 == 定义源::服务值
            ? 重构_特征聚合::I64连续值归组 : 重构_特征聚合::不自动聚合), 0,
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
        std::array<稳定码, 17> 新{};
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

重构_先天类型结果 重构_特征概念类::取类型(定义源 来源, bool 新建, 变化组* 保护) const noexcept {
    重构_先天类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    const auto 位 = static_cast<std::size_t>(来源);
    if (位 >= std::size(标量表)) { 回.状态 = 判::输入非法; return 回; }
    auto& 库 = 所属_.库_;
    const auto& 类型键 = 所属_.键_[0];
    const auto& 根 = 所属_.键_[6];
    const auto 定义 = 正式定义(标量表[位]);
    try {
        std::array<稳定码, 1> 位置{};
        auto 找 = [&] { return 概念::定位(库, std::span(&标量表[位].自键,1), 位置, 回); };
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
            概念::加标记(组, 标量表[位].自键, 端点{根});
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
            求.项.push_back(概念::标记项(标量表[位].自键));
            求.项.push_back(读取项{邻接项{本, 方向::入向, 边类::父子}});
            求.项.push_back(读取项{宿主字段项{根, 类型键}});
            求.项.push_back(读取项{宿主字段项{本, 类型键}});
            for (std::size_t i = 1; i <= 10; ++i)
                求.项.push_back(读取项{宿主字段项{本, 键_[i]}});
            读取结果 取;
            if (!概念::读(库, 求, 取, 回) || !概念::核标记(取.逐项[0], 标量表[位].自键, 本, 回))
                return 回.状态;
            if (保护) {
                for (std::size_t i = 0; i < 求.项.size(); ++i) {
                    std::vector<记录> 原;
                    for (const auto& 项 : 取.逐项.at(i)) {
                        if (!项.全项) return 判::内部不一致;
                        原.push_back(*项.全项);
                    }
                    保护->前提.emplace_back(集合要求{求.项[i], std::move(原), false});
                }
            }
            const auto& 组 = 取.逐项;
            for (std::size_t i = 1; i < 11; ++i) {
                if (组[i].empty()) return 判::材料缺失;
                if (组[i].size() != 1) return 判::重复身份;
                if (!组[i].front().全项) return 判::内部不一致;
            }
            if (!组[11].empty() || !组[12].empty() || !组[13].empty()) return 判::结构损坏;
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

bool 重构_特征概念类::核方法规格(新_基础数据集& 库, 定义源 源, 变化组& 组, 稳定码& 出, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (&库 != &所属_.库_) { 回.状态 = 结::输入非法; return false; }
    auto 取 = 取类型(源, false, &组);
    if (取.信息) { 出 = 取.信息->身份.编码; return true; }
    回.底座 = std::move(取.底座);
    switch (取.状态) {
    case 判::未初始化: 回.状态 = 结::未初始化; break;
    case 判::输入非法: 回.状态 = 结::输入非法; break;
    case 判::未找到: case 判::材料缺失: 回.状态 = 结::材料缺失; break;
    case 判::已停门: 回.状态 = 结::停门; break;
    case 判::前提变化: 回.状态 = 结::前提变化; break;
    case 判::重复身份: 回.状态 = 结::重复; break;
    case 判::资源失败: 回.状态 = 结::资源失败; break;
    case 判::内部不一致: 回.状态 = 结::内部不一致; break;
    default: 回.状态 = 结::损坏;
    }
    return false;
}

重构_先天类型结果 重构_特征概念类::读取先天类型(定义源 来源) const noexcept {
    return 取类型(来源, false);
}

重构_先天类型结果 重构_特征概念类::建立或取得先天类型(定义源 来源) noexcept {
    return 取类型(来源, true);
}

重构_先天类型结果 重构_特征概念类::获取先天类型(const 重构_概念身份& 身份) const noexcept {
    return 按码取标量(身份, nullptr);
}

重构_先天类型结果 重构_特征概念类::按码取标量(重构_概念身份 身份, 变化组* 保护) const noexcept {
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
        if (文) for (std::size_t i = 0; i < std::size(标量表); ++i) if (*文 == 标量表[i].自键) {
            auto 查 = 取类型(static_cast<定义源>(i), false, 保护);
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
重构_非标量类型结果 重构_特征概念类::取非标量(重构_非标量来源 来源, bool 建立, 变化组* 保护) const noexcept {
    重构_非标量类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    const auto 序 = static_cast<std::size_t>(来源);
    if (序 >= 非标量标记.size()) { 回.状态 = 判::输入非法; return 回; }
    const bool 色 = 来源 == 重构_非标量来源::RGB颜色;
    using 域源 = 重构_非标量来源;
    const bool 引用存在 = 来源 == 域源::所属整体 || 来源 == 域源::交互者 ||
        来源 == 域源::所在场景 || 来源 == 域源::参与交互者;
    const auto 域根 = 引用存在 ? 所属_.键_[5] : 键_[11];
    const auto 材料 = 引用存在 ? 重构_特征材料::存在节点引用 : 色 ? 重构_特征材料::I64数组 : 重构_特征材料::信息节点引用;
    const auto 比较 = 引用存在 ? 重构_特征比较::存在身份精确 : 色 ? 重构_特征比较::完整材料精确 : 重构_特征比较::信息引用身份精确;
    const auto 聚合 = 色 ? 重构_特征聚合::完整材料精确集合 : 重构_特征聚合::不自动聚合;
    constexpr auto 活跃 = 重构_概念生命周期::活跃;
    constexpr std::int64_t 首分量 = 9300;
    auto& 库 = 所属_.库_;
    const auto& 类键 = 所属_.键_[0];
    const auto& 根 = 所属_.键_[6];
    const auto 标 = 非标量标记[序];
    try {
        std::array<稳定码,1> 码{};
        auto 找 = [&] { return 概念::定位(库, std::span(非标量标记).subspan(序, 1), 码, 回); };
        if (!找()) return 回;
        auto& 本 = 码[0];
        bool 新 = false;
        std::array<std::size_t,3> 分量位{};
        if (本 == 稳定码{}) {
            if (!建立 || !允许建立_) { 回.状态 = 判::未找到; return 回; }
            变化组 组;
            重构_四本体根 依据{};
            if (!所属_.核根(引用存在 ? 0 : 1, 2, 所属_.键_, 依据, 回, &组)) return 回;
            读取请求 求;
            for (auto 名 : 字段标记) 求.项.push_back(概念::标记项(名));
            读取结果 读;
            if (!概念::读(库, 求, 读, 回)) return 回;
            for (std::size_t i = 0; i < 键_.size(); ++i) {
                if (!概念::核标记(读.逐项[i], 字段标记[i], 键_[i], 回)) return 回;
                组.前提.emplace_back(集合要求{std::move(求.项[i]), std::vector<记录>{*读.逐项[i][0].全项}, true});
            }
            概念::加标记(组, 标, 端点{根});
            const 本片位置 主{0};
            auto 写数 = [&](本片位置 点, std::size_t i, std::int64_t 值) {
                组.项.push_back(变化项{新字段{点, 键_[i], 直接值{值}}});
            };
            组.项.push_back(变化项{新字段{主, 类键, 端点{键_[0]}}});
            写数(主, 1, static_cast<std::int64_t>(材料));
            写数(主, 4, static_cast<std::int64_t>(比较));
            写数(主, 5, static_cast<std::int64_t>(聚合));
            写数(主, 6, 0);
            写数(主, 7, static_cast<std::int64_t>(活跃));
            if (!色) 组.项.push_back(变化项{新字段{主, 键_[10], 端点{域根}}});
            else for (std::size_t i = 0; i < 3; ++i) {
                分量位[i] = 组.项.size();
                const 本片位置 子{分量位[i]};
                组.项.push_back(变化项{新节点{端点{主}, 首分量+static_cast<std::int64_t>(i)}});
                组.项.push_back(变化项{新字段{子, 类键, 端点{键_[12]}}});
                组.项.push_back(变化项{新字段{子, 键_[13], 端点{键_[14+i]}}});
                写数(子, 2, 0);
                写数(子, 3, 255);
            }
            if (!概念::提交(库, std::move(组), 回)) return 回;
            新 = 回.发表->发表情况 == 确定性::已发表;
            if (新) 本 = 回.发表->映射[0].编码;
            else if (!找() || 本 == 稳定码{}) return 回;
        }
        重构_非标量类型信息 实{{本},{根},来源,材料,重构_概念定义引用域{键_[11]},比较,聚合,0,活跃,{}};
        auto 核 = [&]() -> 判 {
            回.步骤 = 步::独读;
            读取请求 求;
            for (std::int64_t i = 0; i < 3; ++i)
                求.项.push_back(读取项{邻接项{本, 方向::出向, 边类::父子, 首分量+i}});
            读取结果 读;
            重构_颜色域 域{};
            std::array<外部关系,3> 边{};
            if (色) {
                if (!概念::读(库, 求, 读, 回)) return 回.状态;
                for (std::size_t i = 0; i < 3; ++i) {
                    const auto& 组 = 读.逐项[i];
                    if (组.size() != 1) return 组.empty() ? 判::材料缺失 : 判::重复身份;
                    auto* 链 = 组[0].全项 ? std::get_if<外部关系>(&*组[0].全项) : nullptr;
                    if (!链 || 链->源 != 本 || 链->类型 != 边类::父子 || 链->角色 != 首分量+static_cast<std::int64_t>(i)
                        || 链->编码 != 组[0].编码 || 链->目标 == 本 || 链->目标 == 稳定码{}) return 判::结构损坏;
                    if (新) {
                        const auto& 映 = 回.发表->映射.at(分量位[i]);
                        if (映.编码 != 链->目标 || 映.父边 != 链->编码) return 判::内部不一致;
                    }
                    边[i] = *链;
                    域[i] = {链->目标, 键_[14+i], 0, 255};
                }
            }
            求.项.push_back(概念::标记项(标));
            求.项.push_back(读取项{邻接项{本, 方向::入向, 边类::父子}});
            auto 加 = [&](const 稳定码& 点, const 稳定码& 键) {
                求.项.push_back(读取项{宿主字段项{点, 键}});
            };
            加(根, 类键);
            加(本, 类键);
            for (std::size_t i = 1; i <= 8; ++i) 加(本, 键_[i]);
            加(本, 键_[10]);
            if (引用存在) 加(域根, 类键);
            if (色) for (const auto& 项 : 域) {
                const auto& 点 = 项.节点;
                求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
                加(点, 类键);
                for (std::size_t j : std::array<std::size_t,4>{13,2,3,8}) 加(点, 键_[j]);
            }
            if (!概念::读(库, 求, 读, 回)) return 回.状态;
            if (保护) {
                for (std::size_t i = 0; i < 求.项.size(); ++i) {
                    std::vector<记录> 原;
                    for (auto& 项 : 读.逐项.at(i)) {
                        if (!项.全项) return 判::内部不一致;
                        原.push_back(*项.全项);
                    }
                    保护->前提.emplace_back(集合要求{求.项[i], std::move(原), true});
                }
            }
            const auto& 组 = 读.逐项;
            if (!概念::核标记(组[3], 标, 本, 回)) return 回.状态;
            auto 单 = [&](std::size_t i) -> const 记录* {
                const auto& 见 = 组.at(i);
                if (见.size() != 1 || !见[0].全项) return nullptr;
                return &*见[0].全项;
            };
            auto 核边 = [&](std::size_t i, const 外部关系& 期望) {
                auto* 项 = 单(i);
                return 项 && std::get_if<外部关系>(项) && std::get<外部关系>(*项) == 期望
                    && 组[i][0].编码 == 期望.编码;
            };
            auto 字 = [&](std::size_t i, const 稳定码& 点, const 稳定码& 键) -> const 字段内容* {
                auto* 项 = 单(i);
                auto* 值 = 项 ? std::get_if<字段关系>(项) : nullptr;
                return 值 && 值->宿主 == 点 && 值->键 == 键 && 组[i][0].编码 == 值->编码 ? &值->内容 : nullptr;
            };
            auto 合 = [&](std::size_t i, const 稳定码& 点, const 稳定码& 键, 字段内容 期望) {
                auto* 值 = 字(i, 点, 键);
                return 值 && *值 == 期望;
            };
            for (std::size_t i = 0; i < 组.size(); ++i) {
                const bool 空 = (i < 3 && !色) || i == 8 || i == 9 || i == 14 || (i == 15 && 色)
                    || (i >= 16 && (i-16)%6 == 5);
                if (空 && !组[i].empty()) return 判::结构损坏;
                if (!空 && 组[i].size() != 1) return 组[i].empty() ? 判::材料缺失 : 判::重复身份;
            }
            if (!核边(4, {组[4][0].编码, 根, 本, 边类::父子, 0}) ||
                (新 && 回.发表->映射[0].父边 != 组[4][0].编码)) return 判::结构损坏;
            if (!合(5, 根, 类键, 所属_.键_[2]) || !合(6, 本, 类键, 键_[0])
                || !合(7, 本, 键_[1], 直接值{static_cast<std::int64_t>(材料)})
                || !合(10, 本, 键_[4], 直接值{static_cast<std::int64_t>(比较)})
                || !合(11, 本, 键_[5], 直接值{static_cast<std::int64_t>(聚合)})
                || !合(13, 本, 键_[7], 直接值{static_cast<std::int64_t>(活跃)})) return 判::结构损坏;
            auto* 数 = 字(12, 本, 键_[6]);
            auto* 直 = 数 ? std::get_if<直接值>(数) : nullptr;
            auto* 次 = 直 ? std::get_if<std::int64_t>(直) : nullptr;
            if (!次 || *次 < 0) return 判::结构损坏;
            实.引用实例数 = *次;
            if (!色 && !合(15, 本, 键_[10], 域根)) return 判::结构损坏;
            if (引用存在) {
                if (!合(16, 域根, 类键, 所属_.键_[1])) return 判::结构损坏;
                实.值域 = 重构_存在引用域{域根};
            }
            if (色) {
                for (std::size_t i = 0; i < 3; ++i) {
                    const auto 起 = 16+i*6;
                    const auto& 点 = 域[i].节点;
                    if (!核边(i, 边[i]) || !核边(起, 边[i])
                        || !合(起+1, 点, 类键, 键_[12]) || !合(起+2, 点, 键_[13], 域[i].角色)
                        || !合(起+3, 点, 键_[2], 直接值{域[i].下界})
                        || !合(起+4, 点, 键_[3], 直接值{域[i].上界})) return 判::结构损坏;
                }
                实.值域 = 域;
            }
            return 判::已读取;
        };
        const auto 结 = 核();
        if (结 != 判::已读取) { 概念::失败(回, 结); return 回; }
        回.信息 = 实;
        回.状态 = 建立 ? (新 ? 判::已建立 : 判::已复用) : 判::已读取;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}

bool 重构_特征概念类::同库(const 新_基础数据集& 库) const noexcept { return &所属_.库_==&库; }

重构_非标量类型结果 重构_特征概念类::读取非标量类型(重构_非标量来源 来源) const noexcept {
    return 取非标量(来源, false);
}

重构_非标量类型结果 重构_特征概念类::建立或取得非标量类型(重构_非标量来源 来源) noexcept {
    return 取非标量(来源, true);
}

重构_非标量类型结果 重构_特征概念类::获取非标量类型(const 重构_概念身份& 身份) const noexcept {
    return 按码取非标量(身份,nullptr);
}

重构_非标量类型结果 重构_特征概念类::按码取非标量(const 重构_概念身份& 身份,变化组* 保护) const noexcept {
    重构_非标量类型结果 回;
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
        if (文) for (std::size_t i = 0; i < 非标量标记.size(); ++i) if (*文 == 非标量标记[i]) {
            // 自键只决定到哪一条定义核验。正式取型会重核自键并保护完整定义。
            auto 查 = 取非标量(static_cast<重构_非标量来源>(i),false,保护);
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

bool 重构_特征概念类::参加计数(新_基础数据集& 库, const 重构_非标量类型信息& 类,
    变化组& 组, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (&所属_.库_ != &库 || 类.引用实例数 == INT64_MAX) { 回.状态 = 结::输入非法; return false; }
    读取请求 求;
    求.项.push_back(读取项{宿主字段项{类.身份.编码, 键_[6]}});
    读取结果 读;
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    const auto& 项 = 读.逐项.front();
    auto* 字 = 项.size() == 1 && 项[0].全项 ? std::get_if<字段关系>(&*项[0].全项) : nullptr;
    if (!字 || 字->内容 != 字段内容{直接值{类.引用实例数}}) { 回.状态 = 结::前提变化; return false; }
    组.项.push_back(变化项{改字段{字->编码, 直接值{类.引用实例数+1}}});
    return true;
}
bool 重构_特征概念类::参加解除反向(稳定码 点,稳定码 名,稳定码& 字段,变化组& 组,重构_结构回执& 回) const {
    读取请求 求;
    求.项.push_back(读取项{目标引用项{名,键_[9]}});
    读取结果 读;
    if(!定键内部::取保护(所属_.库_,求,读,组,回) || !定键内部::核引用(读.逐项[0],点,键_[9],名,回))return false;
    字段=读.逐项[0].front().编码;
    组.项.push_back(变化项{删除项{按码项{种类::字段,字段}}});
    return true;
}
void 重构_特征概念类::参加反向(稳定码 点, 本片位置 名, 变化组& 组) const {
    组.项.push_back(变化项{新字段{点, 键_[9], 端点{名}}});
}
namespace {
using 问题 = 重构_颜色问题;
using 颜色码 = 重构_颜色材料身份;
using 色值 = 重构_颜色准确值;

template<class 结果, class 操作>
结果 颜色计算(操作 执行) noexcept {
    结果 回;
    try {
        if (执行(回)) {
            回.状态 = 判::已读取;
            回.步骤 = 步::交付;
            回.失败项.reset();
        }
    } catch (const std::bad_alloc&) { 回.状态 = 判::资源失败; }
    catch (const std::length_error&) { 回.状态 = 判::资源失败; }
    catch (...) { 回.状态 = 判::内部不一致; }
    return 回;
}

bool 取颜色(const 重构_特征值类& 服务, const 重构_颜色域& 域, 颜色码 码, std::size_t 序,
    色值& 实, 重构_颜色回执& 回) {
    回.失败项 = 序;
    回.步骤 = 步::定位;
    if (码.编码 == 稳定码{}) { 回.状态 = 判::输入非法; 回.问题 = 问题::空码; return false; }
    auto 取 = 服务.获取特征值(码.编码);
    if (!取.信息) {
        回.问题 = 问题::取材;
        回.取材结论 = 取.状态;
        回.底座 = std::move(取.底座);
        using 材 = 重构_特征值结论;
        switch (取.状态) {
        case 材::未初始化: 回.状态 = 判::未初始化; break;
        case 材::输入非法: 回.状态 = 判::输入非法; break;
        case 材::未找到: 回.状态 = 判::未找到; break;
        case 材::类别不符: case 材::非本类: 回.状态 = 判::非本类; break;
        case 材::材料缺失: 回.状态 = 判::材料缺失; break;
        case 材::资源失败: 回.状态 = 判::资源失败; break;
        case 材::未开放或已停门: 回.状态 = 判::已停门; break;
        case 材::前提变化: 回.状态 = 判::前提变化; break;
        case 材::并发冲突: 回.状态 = 判::并发冲突; break;
        case 材::重复身份: 回.状态 = 判::重复身份; break;
        case 材::结构损坏: case 材::关系损坏: 回.状态 = 判::结构损坏; break;
        default: 回.状态 = 判::内部不一致;
        }
        return false;
    }
    回.步骤 = 步::复核;
    const auto& 文 = 取.信息->内容;
    auto* 数组 = std::get_if<std::vector<std::int64_t>>(&文.材料);
    if (文.类型 != 重构_材料类型::I64数组 || !数组) {
        回.问题 = 问题::物理类型; 回.状态 = 判::输入非法; return false;
    }
    if (数组->size() != 域.size()) { 回.问题 = 问题::分量数; 回.状态 = 判::输入非法; return false; }
    for (std::size_t i = 0; i < 域.size(); ++i) {
        auto 分量 = 数组->at(i);
        if (分量 < 域[i].下界 || 分量 > 域[i].上界) {
            回.问题 = 问题::越域; 回.状态 = 判::输入非法; return false;
        }
        实[i] = 分量;
    }
    return true;
}
} // namespace

bool 重构_特征概念类::核颜色规则(const 重构_特征值类& 服务, 重构_颜色域& 域, 重构_颜色回执& 回) const {
    if (&服务.数据集_ != &所属_.库_) { 回.状态 = 判::输入非法; 回.问题 = 问题::跨库; return false; }
    if (!服务.就绪_) { 回.状态 = 判::未初始化; return false; }
    auto 定 = 读取非标量类型(重构_非标量来源::RGB颜色);
    if (!定.信息) {
        static_cast<重构_概念回执&>(回) = std::move(static_cast<重构_概念回执&>(定));
        回.问题 = 问题::类型定义;
        return false;
    }
    auto* 项 = std::get_if<重构_颜色域>(&定.信息->值域);
    if (!项 || 定.信息->材料 != 重构_特征材料::I64数组 ||
        定.信息->比较 != 重构_特征比较::完整材料精确 || 定.信息->聚合 != 重构_特征聚合::完整材料精确集合) {
        回.状态 = 判::结构损坏; 回.问题 = 问题::类型定义; return false;
    }
    域 = *项;
    return true;
}

重构_颜色结果 重构_特征概念类::核颜色材料(const 重构_特征值类& 服务, 颜色码 码) const noexcept {
    return 颜色计算<重构_颜色结果>([&](重构_颜色结果& 回) {
        重构_颜色域 域{};
        色值 实{};
        if (!核颜色规则(服务, 域, 回) || !取颜色(服务, 域, 码, 0, 实, 回)) return false;
        回.值 = 实;
        return true;
    });
}

重构_颜色比较结果 重构_特征概念类::比较颜色材料(const 重构_特征值类& 服务, 颜色码 左, 颜色码 右) const noexcept {
    return 颜色计算<重构_颜色比较结果>([&](重构_颜色比较结果& 回) {
        重构_颜色域 域{};
        色值 甲{}, 乙{};
        if (!核颜色规则(服务, 域, 回) || !取颜色(服务, 域, 左, 0, 甲, 回)) return false;
        if (左 == 右) 乙 = 甲;
        else if (!取颜色(服务, 域, 右, 1, 乙, 回)) return false;
        if (甲 == 乙 && 左 != 右) { 回.问题 = 问题::同值异码; 回.状态 = 判::重复身份; return false; }
        回.相等 = 甲 == 乙;
        return true;
    });
}

重构_颜色聚合结果 重构_特征概念类::聚合颜色材料(const 重构_特征值类& 服务,
    std::span<const 颜色码> 组) const noexcept {
    return 颜色计算<重构_颜色聚合结果>([&](重构_颜色聚合结果& 回) {
        重构_颜色域 域{};
        if (!核颜色规则(服务, 域, 回)) return false;
        std::set<颜色码> 身份;
        std::set<色值> 已核;
        for (std::size_t i = 0; i < 组.size(); ++i) {
            if (!身份.insert(组[i]).second) continue;
            色值 实{};
            if (!取颜色(服务, 域, 组[i], i, 实, 回)) return false;
            if (!已核.insert(实).second) {
                回.问题 = 问题::同值异码; 回.状态 = 判::重复身份; return false;
            }
        }
        回.失败项.reset();
        回.有序域.emplace(身份.begin(), 身份.end());
        return true;
    });
}
bool 重构_特征概念类::核标量层(const 重构_先天类型信息& 型, std::span<标量层> 层,
    变化组& 组, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (层.empty()) return true;
    auto 拒 = [&](结 因 = 结::损坏) { 回.状态 = 因; return false; };
    const auto 类键 = 所属_.键_[0];
    读取请求 求;
    for (const auto& 行 : 层) {
        求.项.push_back(读取项{邻接项{行.点, 方向::入向, 边类::父子}});
        求.项.push_back(读取项{宿主字段项{行.点, 类键}});
        for (auto i : {1,2,3,4,5,6,7,8,10}) 求.项.push_back(读取项{宿主字段项{行.点, 键_[i]}});
    }
    读取结果 读;
    if (!定键内部::取保护(所属_.库_, 求, 读, 组, 回)) return false;
    std::size_t 位 = 0;
    for (auto& 行 : 层) {
        const auto 点 = 行.点;
        const auto* 项 = 读.逐项.data()+位;
        位 += 11;
        if (项[1].empty() && 项[0].empty()) return 拒(结::未找到);
        auto* 字 = 特征结构内部::单字段(项[1], 点, 类键, 回);
        if (!字) return false;
        if (字->内容 != 字段内容{键_[0]}) return 拒(结::非本类);
        auto* 边 = 条文内部::取边(项[0], 回);
        if (!边) return false;
        if (边->角色 || 边->类型 != 边类::父子 || 边->目标 != 点 || 边->源 == 稳定码{}
            || 边->编码 == 稳定码{} || 边->编码 != 项[0][0].编码 || 边->源 == 点) return 拒();
        if (边->源 == 所属_.键_[6]) return 拒(结::非本类);
        if (行.父边 != 稳定码{} && (行.父边 != 边->编码 || 行.父 != 边->源)) return 拒(结::前提变化);
        行.父 = 边->源;
        行.父边 = 边->编码;
        if (!项[9].empty() || !项[10].empty()) return 拒(结::范围未开放);
        std::array<std::int64_t,7> 数{};
        for (std::size_t j = 0; j < 数.size(); ++j) {
            auto* 值 = 条文内部::取值(项[j+2], 点, 键_[j+1], 回);
            if (!值) return false;
            auto* 实 = std::get_if<std::int64_t>(值);
            if (!实) return 拒();
            数[j] = *实;
        }
        if (数[0] != static_cast<std::int64_t>(型.材料) || 数[1] > 数[2]
            || 数[1] < 型.下界 || 数[2] > 型.上界 || 数[3] != static_cast<std::int64_t>(型.比较)
            || 数[4] != static_cast<std::int64_t>(型.聚合) || 数[5] < 0
            || 数[6] != static_cast<std::int64_t>(重构_概念生命周期::活跃)) return 拒();
        行.下界 = 数[1]; 行.上界 = 数[2]; 行.引用实例数 = 数[5];
    }
    return true;
}

重构_标量单点结果 重构_特征概念类::按码读取标量单点(重构_概念身份 根, 重构_概念身份 子域) const noexcept {
    using 结 = 重构_结构结论;
    using 阶 = 重构_结构步骤;
    return 定键内部::受理<重构_标量单点结果>([&](重构_标量单点结果& 回) {
        if (子域.编码 == 稳定码{} || 子域 == 根) { 回.状态 = 结::输入非法; return; }
        变化组 组;
        回.步骤 = 阶::定位;
        auto 定 = 按码取标量(根, &组);
        if (!定.信息) { 词条内部::交付概念失败(定, 回); return; }
        const auto& 型 = *定.信息;
        std::set<稳定码> 路;
        标量层 行{}, 首{};
        auto 点 = 子域.编码;
        回.步骤 = 阶::核验;
        for (;;) {
            if (!路.insert(点).second) { 回.状态 = 结::损坏; return; }
            const auto 下 = 行;
            行 = 标量层{点};
            if (!核标量层(型, {&行,1}, 组, 回)) return;
            if (行.点 == 子域.编码) {
                if (行.下界 != 行.上界) { 回.状态 = 结::非本类; return; }
                首 = 行;
            } else if (行.下界 > 下.下界 || 行.上界 < 下.上界
                || (行.下界 == 下.下界 && 行.上界 == 下.上界)) { 回.状态 = 结::损坏; return; }
            if (行.父 == 根.编码) break;
            点 = 行.父;
        }
        if (行.下界 == 型.下界 && 行.上界 == 型.上界) { 回.状态 = 结::损坏; return; }
        if (!定键内部::同根复核(所属_.库_, 组, 回)) return;
        回.信息 = 重构_标量单点信息{子域, {首.父}, 型, 首.下界, 首.引用实例数};
        回.状态 = 结::已读;
        回.步骤 = 阶::交付;
    });
}

重构_标量单点结果 重构_特征概念类::取单点(重构_概念身份 根, std::int64_t 值, bool 建立) const noexcept {
    using 结 = 重构_结构结论;
    using 阶 = 重构_结构步骤;
    return 定键内部::受理<重构_标量单点结果>([&](重构_标量单点结果& 回) {
        变化组 组;
        回.步骤 = 阶::定位;
        auto 定 = 按码取标量(根, &组);
        if (!定.信息) { 词条内部::交付概念失败(定, 回); return; }
        const auto& 型 = *定.信息;
        if (值 < 型.下界 || 值 > 型.上界 || 型.下界 == 型.上界) { 回.状态 = 结::输入非法; return; }
        auto& 库 = 所属_.库_;
        标量层 父{根.编码, {}, {}, 型.下界, 型.上界};
        std::set<稳定码> 已见{根.编码};
        // 只查当前父的直接值域。用完整兄弟范围保护查无，防止另一发布同时插入。
        for (;;) {
            读取请求 求;
            求.项.push_back(读取项{邻接项{父.点, 方向::出向, 边类::父子, 0}});
            读取结果 读;
            if (!定键内部::取保护(库, 求, 读, 组, 回)) return;
            std::vector<标量层> 层;
            for (const auto& 项 : 读.逐项.front()) {
                auto* 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
                if (!边 || 边->类型 != 边类::父子 || 边->角色 || 边->源 != 父.点
                    || 边->目标 == 稳定码{} || 边->编码 == 稳定码{} || 边->编码 != 项.编码
                    || !已见.insert(边->目标).second) { 回.状态 = 结::损坏; return; }
                层.push_back({边->目标, 父.点, 边->编码});
            }
            if (!核标量层(型, 层, 组, 回)) return;
            std::optional<标量层> 下;
            for (const auto& 行 : 层) {
                if (行.下界 < 父.下界 || 行.上界 > 父.上界 ||
                    (行.下界 == 父.下界 && 行.上界 == 父.上界)) { 回.状态 = 结::损坏; return; }
                if (值 < 行.下界 || 值 > 行.上界) continue;
                if (下) { 回.状态 = 结::重复; return; }
                下 = 行;
            }
            if (!下) break;
            if (下->下界 == 下->上界) {
                if (!定键内部::同根复核(库, 组, 回)) return;
                回.信息 = 重构_标量单点信息{{下->点}, {父.点}, 型, 值, 下->引用实例数};
                回.状态 = 建立 ? 结::复用 : 结::已读;
                回.步骤 = 阶::交付;
                return;
            }
            父 = *下;
        }
        if (!建立 || !允许建立_) {
            if (定键内部::同根复核(库, 组, 回)) 回.状态 = 结::未找到;
            return;
        }
        const 本片位置 本{0};
        组.项.push_back(变化项{新节点{端点{父.点}, 0}});
        组.项.push_back(变化项{新字段{本, 所属_.键_[0], 端点{键_[0]}}});
        auto 数 = 正式定义(标量表[static_cast<std::size_t>(型.来源)]);
        数[1] = 数[2] = 值;
        for (std::size_t i = 0; i < 数.size(); ++i)
            组.项.push_back(变化项{新字段{本, 键_[i+1], 直接值{数[i]}}});
        回.步骤 = 阶::发布;
        const auto 数量 = 组.项.size();
        if (!定键内部::核发表(库.发布({std::move(组)}), 数量, 回)) return;
        const auto& 映 = 回.发表->映射.front();
        if (!映.父边) { 定键内部::失败(回, 结::内部不一致); return; }
        auto 查 = 按码读取标量单点(根, {映.编码});
        回.底座 = std::move(查.底座);
        if (!查.信息) { 定键内部::失败(回, 查.状态); return; }
        if (查.信息->值 != 值 || 查.信息->直接上位.编码 != 父.点) { 定键内部::失败(回, 结::前提变化); return; }
        回.信息 = std::move(查.信息);
        回.状态 = 结::新建;
        回.步骤 = 阶::交付;
    });
}

重构_标量单点结果 重构_特征概念类::建立或取得标量单点(重构_概念身份 根, std::int64_t 值) const noexcept {
    return 取单点(根, 值, true);
}
重构_标量单点结果 重构_特征概念类::按值读取标量单点(重构_概念身份 根, std::int64_t 值) const noexcept {
    return 取单点(根, 值, false);
}

bool 重构_特征概念类::追溯所属(稳定码 点, 稳定码& 根, 变化组& 组, 重构_结构回执& 回) const {
    auto 拒 = [&] { 回.状态 = 重构_结构结论::损坏; return false; };
    auto& 库 = 所属_.库_;
    const auto 类键 = 所属_.键_[0];
    std::set<稳定码> 路;
    // 精确概念只沿唯一父边回到 FT。无需读取同域的其它概念和实例。
    for (;;) {
        if (!路.insert(点).second) return 拒();
        读取请求 求;
        求.项 = {读取项{宿主字段项{点, 类键}}, 读取项{邻接项{点, 方向::入向, 边类::父子}},
            读取项{宿主字段项{点, 键_[7]}}};
        读取结果 读;
        if (!定键内部::取保护(库, 求, 读, 组, 回)
            || !定键内部::核引用(读.逐项[0], 点, 类键, 键_[0], 回)) return false;
        auto* 边 = 条文内部::取边(读.逐项[1], 回);
        if (!边) return false;
        if (边->目标 != 点 || 边->类型 != 边类::父子 || 边->角色 || 边->源 == 稳定码{}) return 拒();
        auto* 生 = 条文内部::取值(读.逐项[2], 点, 键_[7], 回);
        if (!生) return false;
        if (*生 != 直接值{static_cast<std::int64_t>(重构_概念生命周期::活跃)}) return 拒();
        if (边->源 == 所属_.键_[6]) break;
        点 = 边->源;
    }
    根 = 点;
    return true;
}

bool 重构_特征概念类::核值史服务(新_基础数据集& 库, const 重构_特征值类& 材料, 重构_结构回执& 回) const {
    if (!同库(库) || &材料.数据集_ != &库) { 回.状态 = 重构_结构结论::输入非法; return false; }
    if (!就绪_ || !所属_.就绪_ || !材料.就绪_) { 回.状态 = 重构_结构结论::未初始化; return false; }
    return true;
}

bool 重构_特征概念类::核值史类型(新_基础数据集& 库, const 重构_特征值类& 材料, 重构_值史投影& 实,
    变化组& 组, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    auto 拒 = [&](结 因 = 结::损坏) { 回.状态 = 因; return false; };
    const auto 类键 = 所属_.键_[0];
    if (!追溯所属(实.当前.所属特征概念, 实.类型根, 组, 回)) return false;
    const auto 点 = 实.类型根;
    auto 定 = 按码取非标量({点}, &组);
    if (!定.信息) {
        if (定.状态 != 判::非本类) { 词条内部::交付概念失败(定, 回); return false; }
        auto 标 = 按码取标量({点}, &组);
        if (!标.信息) {
            if (标.状态 == 判::非本类) return 拒(结::范围未开放);
            词条内部::交付概念失败(标, 回); return false;
        }
        实.材料 = 标.信息->材料;
        if (实.材料 != 重构_特征材料::I64标量) return 拒(结::范围未开放);
        for (const auto& 命 : 实.历史) {
            auto* 数 = std::get_if<std::int64_t>(&命.值);
            if (!数 || *数 < 标.信息->下界 || *数 > 标.信息->上界) return 拒();
        }
        return true;
    }
    实.材料 = 定.信息->材料;
    std::vector<重构_颜色材料身份> 色;
    读取请求 求;
    for (const auto& 命 : 实.历史) {
        auto* 引 = std::get_if<稳定码>(&命.值);
        if (!引) return 拒();
        if (定.信息->来源 == 重构_非标量来源::RGB颜色) 色.push_back({*引});
        else 求.项.push_back(读取项{宿主字段项{*引, 类键}});
    }
    if (!色.empty()) {
        auto 聚 = 聚合颜色材料(材料, 色);
        if (!聚.有序域) { 词条内部::交付概念失败(聚, 回); return false; }
        return 聚.有序域->size() == 色.size() || 拒();
    }
    if (求.项.empty()) return true;
    const bool 存在 = 实.材料 == 重构_特征材料::存在节点引用;
    if (!存在 && 定.信息->来源 != 重构_非标量来源::概念名称挂接) return 拒(结::范围未开放);
    读取结果 读;
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    std::optional<稳定码> 类型码;
    for (std::size_t i = 0; i < 实.历史.size(); ++i) {
        const auto 引 = std::get<稳定码>(实.历史[i].值);
        auto* 字 = 特征结构内部::单字段(读.逐项[i], 引, 类键, 回);
        if (!字) return false;
        auto* 类 = std::get_if<稳定码>(&字->内容);
        if (!类 || *类 == 稳定码{}) return 拒();
        if (!存在 && *类 == 键_[0]) {
            auto 目标 = 按码取非标量({引}, &组);
            if (!目标.信息) {
                if (目标.状态 == 判::非本类) return 拒(结::范围未开放);
                词条内部::交付概念失败(目标, 回); return false;
            }
            continue;
        }
        if (类型码 && *类型码 != *类) return 拒();
        类型码 = *类;
    }
    if (!类型码) return true;
    const char* 名 = 存在 ? "HY-Ego/1140/存在节点类型/v1" : "HY-Ego/1110/代词定义类型/v1";
    求.项 = {定键内部::标记项(名)};
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    return 定键内部::正确标记(读.逐项.front(), 名, *类型码, 回);
}

bool 重构_特征概念类::参加颜色(重构_颜色参与& 事) const {
    using 结 = 重构_结构结论;
    if (&所属_.库_ != &事.库 || !就绪_) return 事.拒(结::未初始化);
    auto& 旧 = 事.旧;
    std::vector<重构_颜色材料身份> 材;
    for (auto& 项 : 旧.历史) 材.push_back(项.值);
    if (事.输入) 材.push_back(*事.输入);
    auto 聚 = 聚合颜色材料(事.服务.材料, 材);
    if (!聚.有序域) {
        事.回.底座 = std::move(聚.底座);
        if (聚.状态 == 判::资源失败) return 事.拒(结::资源失败);
        if (聚.状态 == 判::已停门) return 事.拒(结::停门);
        if (聚.状态 == 判::未找到) return 事.拒(结::未找到);
        return 事.拒(聚.失败项 && *聚.失败项 == 旧.历史.size() ? 结::输入非法 : 结::损坏);
    }
    事.新域 = std::move(*聚.有序域);
    if (事.新建 && !事.输入) return true;
    读取请求 求;
    读取结果 读;
    // 只取命中本次材料的有限域。范围空集也参加最终发布前提。
    for (auto 值 : 事.新域) 求.项.push_back(读取项{目标引用项{值.编码, 事.键[2]}});
    if (!事.读(求, 读)) return false;
    std::set<稳定码> 候选;
    for (std::size_t i=0; i<事.新域.size(); ++i) {
        for (const auto& 项 : 读.逐项[i]) {
            auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (!字 || 字->编码 != 项.编码 || 字->键 != 事.键[2] ||
                字->内容 != 字段内容{事.新域[i].编码}) return 事.拒();
            候选.insert(字->宿主);
        }
    }
    constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
    constexpr std::array<std::int64_t,5> 数{static_cast<std::int64_t>(重构_特征材料::I64数组),
        static_cast<std::int64_t>(重构_特征比较::完整材料精确),
        static_cast<std::int64_t>(重构_特征聚合::完整材料精确集合), 1, 1};
    auto 建域 = [&](稳定码 上) {
        事.准确 = 事.建(上, 0);
        事.加(事.准确, 事.类型键, 键_[0]);
        for (std::size_t i = 0; i < 位.size(); ++i) 事.记(事.准确, 键_[位[i]], 数[i]);
        for (auto 值 : 事.新域) 事.加(事.准确, 事.键[2], 值.编码);
        return true;
    };
    if (候选.empty()) return 事.新建 ? 建域(事.类型) : 事.拒();
    struct 域项 {
        稳定码 点{}, 父{}, 入边{}, 计数字{};
        std::int64_t 数量{};
        std::vector<重构_颜色材料身份> 值;
        std::vector<稳定码> 自有;
        std::vector<命中> 下位;
    };
    auto 取域 = [&](稳定码 点, 域项& 域) {
        域.点 = 点;
        读取请求 核;
        核.项 = {读取项{宿主字段项{点, 事.类型键}}, 读取项{宿主字段项{点, 事.键[2]}},
            读取项{邻接项{点, 方向::出向, 边类::父子, 0}}};
        for (auto i : 位) 核.项.push_back(读取项{宿主字段项{点, 键_[i]}});
        核.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
        核.项.push_back(读取项{目标引用项{点, 事.所属键}});
        读取结果 验;
        if (!事.读(核, 验) || !事.核(验, 0, 点, 事.类型键, 键_[0])) return false;
        auto& 行 = 验.逐项;
        auto* 边 = 条文内部::取边(行[3+位.size()], 事.回);
        if (!边) return false;
        if (边->目标 != 点 || 边->角色) return 事.拒();
        域.父 = 边->源;
        域.入边 = 边->编码;
        域.自有.push_back(行[0][0].编码);
        for (std::size_t i = 0; i < 位.size(); ++i) {
            if (位[i] == 6) {
                if (!事.数(验, i+3, 点, 键_[6], 域.数量)) return false;
                域.计数字 = 行[i+3][0].编码;
            } else if (!事.等(验, i+3, 点, 键_[位[i]], 数[i])) return false;
            域.自有.push_back(行[i+3][0].编码);
        }
        if (域.数量 < 0 || static_cast<std::size_t>(域.数量) != 行.back().size()) return 事.拒();
        bool 当前 = false;
        for (const auto& 项 : 行.back()) {
            auto 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (!字 || 字->编码 != 项.编码 || 字->键 != 事.所属键 || 字->内容 != 字段内容{点}) return 事.拒();
            if (字->编码 == 事.所属字段 && 字->宿主 == 旧.特征.编码) 当前 = true;
        }
        if (当前 != (点 == 旧.准确.编码)) return 事.拒();
        for (auto& 项 : 行[1]) {
            auto 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            auto 码 = 字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if (!码 || 字->编码 != 项.编码 || 字->宿主 != 点 || 字->键 != 事.键[2]) return 事.拒();
            域.值.push_back({*码});
            域.自有.push_back(项.编码);
        }
        if (域.值.empty()) return 事.拒();
        std::sort(域.值.begin(), 域.值.end());
        auto 实 = 聚合颜色材料(事.服务.材料, 域.值);
        if (!实.有序域) {
            事.回.底座 = std::move(实.底座);
            if (实.状态 == 判::资源失败) return 事.拒(结::资源失败);
            if (实.状态 == 判::已停门) return 事.拒(结::停门);
            return 事.拒();
        }
        if (*实.有序域 != 域.值) return 事.拒();
        域.下位 = std::move(行[2]);
        return true;
    };
    std::vector<域项> 域组;
    域组.reserve(候选.size());
    for (auto 点 : 候选) if (!取域(点, 域组.emplace_back())) return false;
    域项* 原 = nullptr;
    域项* 准 = nullptr;
    域项* 容 = nullptr;
    std::vector<域项*> 上界;
    std::set<std::vector<重构_颜色材料身份>> 签;
    for (auto& 域 : 域组) {
        if (!签.insert(域.值).second) return 事.拒(结::重复);
        if (域.值.size() == 1 && !域.下位.empty()) return 事.拒();
        if (域.父 != 事.类型) {
            auto 上 = std::find_if(域组.begin(), 域组.end(), [&](const auto& 项){ return 项.点 == 域.父; });
            if (上 == 域组.end() || 上->值.size() <= 域.值.size() ||
                !std::includes(上->值.begin(), 上->值.end(), 域.值.begin(), 域.值.end()) ||
                std::none_of(上->下位.begin(), 上->下位.end(), [&](const auto& 边){ return 边.编码 == 域.入边; }))
                return 事.拒();
        }
        if (域.点 == 旧.准确.编码) 原 = &域;
        if (域.值 == 事.新域) 准 = &域;
        else if (std::includes(域.值.begin(), 域.值.end(), 事.新域.begin(), 事.新域.end()))
            上界.push_back(&域);
    }
    if (!准) {
        for (auto* 甲 : 上界) {
            if (std::any_of(上界.begin(), 上界.end(), [&](auto* 乙) {
                return 甲->值.size() > 乙->值.size() &&
                    std::includes(甲->值.begin(),甲->值.end(),乙->值.begin(),乙->值.end());
            })) continue;
            if (容) return 事.拒(结::引用冲突);
            容=甲;
        }
    }
    auto 增加 = [&](const 域项& 域) {
        if (域.数量 == INT64_MAX) return 事.拒(结::范围未开放);
        事.准确 = 域.点;
        事.改(域.计数字, 直接值{域.数量+1});
        return true;
    };
    if (事.新建) {
        if (准) return 增加(*准);
        return 建域(容 ? 容->点 : 事.类型);
    }
    材.resize(旧.历史.size());
    std::sort(材.begin(), 材.end());
    if (!原 || 原->值 != 材 || 原->数量 <= 0) return 事.拒();
    旧.聚合 = 原->值;
    事.准确 = 原->点;
    if (!事.改变 || 准 == 原) return true;
    if (事.新域.size() != 原->值.size()+1) return 事.拒();

    // 仍有下位或被其他定义引用的域保留原义。
    auto& 下 = *原;
    bool 保护 = !下.下位.empty();
    if (下.数量 == 1 && !保护) {
        读取请求 闭;
        闭.项.push_back(读取项{闭包项{下.点}});
        if (!事.读(闭, 读)) return false;
        std::set<稳定码> 必有(下.自有.begin(), 下.自有.end());
        必有.insert(下.入边);
        必有.insert(事.所属字段);
        for (auto& 项 : 读.逐项[0]) {
            if (必有.erase(项.编码)) continue;
            auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (!字 || 字->内容 != 字段内容{下.点} || 字->键 == 事.所属键)
                return 事.拒(结::引用冲突);
            保护 = true;
        }
        if (!必有.empty()) return 事.拒();
    }
    const bool 可删 = 下.数量 == 1 && !保护;
    const auto 新父 = 容 ? 容->点 : 事.类型;
    const bool 原位 = !准 && 可删 && 下.父 == 新父;
    if (准) {
        if (!增加(*准)) return false;
    } else {
        if (原位) 事.加(事.准确, 事.键[2], 事.输入->编码);
        else if (!建域(新父)) return false;
        // 仅迁移同父且被新域严格包含的直接子域。交叠不推包含。
        for (const auto& 叶 : 域组) {
            if (叶.父 != 新父 || (叶.点 == 下.点 && 可删) || 叶.值.size() >= 事.新域.size() ||
                !std::includes(事.新域.begin(),事.新域.end(),叶.值.begin(),叶.值.end())) continue;
            事.组.项.push_back(变化项{改边{叶.入边, 新边{事.准确, 叶.点, 边类::父子, 0}}});
        }
        if (原位) return true;
    }
    事.改(事.所属字段, 事.准确);
    if (!可删) {
        事.改(下.计数字, 直接值{下.数量-1});
        return true;
    }
    auto 解除 = [&](种类 类, 稳定码 码) {
        事.组.项.push_back(变化项{删除项{按码项{类, 码}}});
    };
    for (auto 码 : 下.自有) 解除(种类::字段, 码);
    解除(种类::边, 下.入边);
    解除(种类::节点, 下.点);
    return true;
}

bool 重构_特征概念类::参加单点约束(稳定码 父, 稳定码 类型键, 稳定码 成员键,
    const std::array<稳定码,2>& 值, bool 建, 变化组& 组, std::array<端点,2>& 出, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    读取请求 求;
    // 调用者已在同组核实父域及命中实际两值的所有同类型域。
    // 相交二值域共享单点身份，不按每个父另造一份定义。
    for (auto 码 : 值) 求.项.push_back(读取项{目标引用项{码, 成员键}});
    读取结果 读;
    if (!定键内部::取保护(所属_.库_, 求, 读, 组, 回)) return false;
    for (std::size_t i = 0; i < 2; ++i) {
        稳定码 单{};
        bool 见父 = false;
        std::size_t 上位数{};
        for (const auto& 项 : 读.逐项[i]) {
            auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (!字 || 字->内容 != 字段内容{值[i]} || 字->键 != 成员键) { 回.状态 = 结::损坏; return false; }
            读取请求 找;
            找.项 = {读取项{宿主字段项{字->宿主, 成员键}}};
            读取结果 见;
            if (!定键内部::取保护(所属_.库_, 找, 见, 组, 回)) return false;
            if (见.逐项[0].size() == 2) {
                if (字->宿主 == 父) 见父 = true;
                ++上位数;
            } else if (见.逐项[0].size() == 1 && 单 == 稳定码{}) 单 = 字->宿主;
            else { 回.状态 = 结::损坏; return false; }
        }
        if (!见父) { 回.状态 = 结::前提变化; return false; }
        if (单 != 稳定码{}) { 出[i] = 单; continue; }
        if (!建) { 回.状态 = 结::损坏; return false; }
        if (上位数 > 1) { 回.状态 = 结::引用冲突; return false; }
        本片位置 点{组.项.size()};
        出[i] = 点;
        组.项.push_back(变化项{新节点{端点{父}, 0}});
        组.项.push_back(变化项{新字段{点, 类型键, 端点{键_[0]}}});
        auto 记 = [&](int j, std::int64_t 数) {
            组.项.push_back(变化项{新字段{点, 键_[j], 直接值{数}}});
        };
        记(1, static_cast<std::int64_t>(重构_特征材料::I64数组));
        记(4, static_cast<std::int64_t>(重构_特征比较::完整材料精确));
        记(5, static_cast<std::int64_t>(重构_特征聚合::完整材料精确集合));
        记(6, 0);
        记(7, 1);
        组.项.push_back(变化项{新字段{点, 成员键, 端点{值[i]}}});

    }
    return true;
}

bool 重构_特征概念类::扩整体(重构_颜色参与& 事, 稳定码 点, 稳定码 原, 稳定码 新, 稳定码 单键) const {
    using 结 = 重构_结构结论;
    const auto 域键 = 事.键[2];
    读取请求 求;
    求.项 = {读取项{目标引用项{新, 单键}}, 读取项{目标引用项{新, 域键}},
        读取项{宿主字段项{点, 单键}}, 读取项{宿主字段项{点, 键_[6]}},
        读取项{邻接项{点, 方向::出向, 边类::父子}}, 读取项{宿主字段项{点, 域键}}};
    读取结果 读;
    if (!事.读(求, 读) || !事.核(读, 2, 点, 单键, 原)) return false;
    std::int64_t 数{};
    if (!事.数(读, 3, 点, 键_[6], 数)) return false;
    if (数 != 1 || !读.逐项[0].empty() || !读.逐项[1].empty() ||
        !读.逐项[4].empty() || !读.逐项[5].empty()) return 事.拒(结::范围未开放);
    事.组.项.push_back(变化项{删除项{按码项{种类::字段, 读.逐项[2][0].编码}}});
    事.加(点, 域键, 原);
    事.加(点, 域键, 新);
    return true;
}

bool 重构_特征概念类::整体单点(新_基础数据集& 库, 稳定码 父, 稳定码 成员键, 稳定码 域键, 稳定码& 另一, bool 建,
    变化组& 组, 端点& 出, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (&库 != &所属_.库_) { 回.状态 = 结::输入非法; return false; }
    auto 定 = 取非标量(重构_非标量来源::所属整体, false, &组);
    if (!定.信息) {
        回.底座 = std::move(定.底座);
        switch (定.状态) {
        case 判::未初始化: 回.状态 = 结::未初始化; break;
        case 判::未找到: case 判::材料缺失: 回.状态 = 结::材料缺失; break;
        case 判::资源失败: 回.状态 = 结::资源失败; break;
        case 判::已停门: 回.状态 = 结::停门; break;
        case 判::前提变化: 回.状态 = 结::前提变化; break;
        case 判::重复身份: 回.状态 = 结::重复; break;
        default: 回.状态 = 结::损坏;
        }
        return false;
    }
    const auto 根 = 定.信息->身份.编码;
    const auto 类键 = 所属_.键_[0];
    读取请求 求;
    求.项.push_back(读取项{目标引用项{父, 域键}});
    求.项.push_back(读取项{目标引用项{父, 成员键}});
    读取结果 读;
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    const bool 双 = !读.逐项[0].empty();
    if (双 && (建 || !读.逐项[1].empty())) { 回.状态 = 结::范围未开放; return false; }
    if (双) 成员键 = 域键;
    const auto& 项 = 读.逐项.at(双 ? 0 : 1);
    std::get<集合要求>(组.前提.back()).最终唯一 = true;
    constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
    const std::array<std::int64_t,5> 数{static_cast<std::int64_t>(定.信息->材料),
        static_cast<std::int64_t>(定.信息->比较), static_cast<std::int64_t>(定.信息->聚合), 1, 1};
    if (项.empty()) {
        if (!建) { 回.状态 = 结::材料缺失; return false; }
        出 = 本片位置{组.项.size()};
        组.项.push_back(变化项{新节点{端点{根}, 0}});
        组.项.push_back(变化项{新字段{出, 类键, 端点{键_[0]}}});
        for (std::size_t i = 0; i < 位.size(); ++i)
            组.项.push_back(变化项{新字段{出, 键_[位[i]], 直接值{数[i]}}});
        组.项.push_back(变化项{新字段{出, 成员键, 端点{父}}});
        return true;
    }
    if (项.size() != 1) { 回.状态 = 结::重复; return false; }
    auto* 引 = 项[0].全项 ? std::get_if<字段关系>(&*项[0].全项) : nullptr;
    if (!引 || 引->内容 != 字段内容{父} || 引->键 != 成员键) { 回.状态 = 结::损坏; return false; }
    const auto 点 = 引->宿主;
    出 = 点;
    求.项 = {读取项{邻接项{点, 方向::入向, 边类::父子}}, 读取项{宿主字段项{点, 类键}},
        读取项{宿主字段项{点, 成员键}}, 读取项{宿主字段项{点, 键_[8]}}};
    for (auto i : 位) 求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    auto* 边 = 条文内部::取边(读.逐项[0], 回);
    if (!边) return false;
    if (边->源 != 根 || 边->目标 != 点 || 边->角色 || !读.逐项[3].empty()) {
        回.状态 = 结::损坏; return false;
    }
    if (!定键内部::核引用(读.逐项[1], 点, 类键, 键_[0], 回)) return false;
    if (双) {
        auto& 列 = 读.逐项[2];
        if (列.size() != 2) { 回.状态 = 结::损坏; return false; }
        bool 命中父 = false;
        for (const auto& 行 : 列) {
            auto* 字 = 行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
            auto* 值 = 字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if (!值 || *值 == 稳定码{}) { 回.状态 = 结::损坏; return false; }
            if (*值 == 父) 命中父 = true;
            else 另一 = *值;
        }
        if (!命中父 || 另一 == 稳定码{}) { 回.状态 = 结::损坏; return false; }
    } else if (!定键内部::核引用(读.逐项[2], 点, 成员键, 父, 回)) return false;
    for (std::size_t i = 0; i < 位.size(); ++i) {
        auto* 字 = 特征结构内部::单字段(读.逐项[4+i], 点, 键_[位[i]], 回);
        if (!字) return false;
        if (位[i] != 6) {
            if (字->内容 != 字段内容{直接值{数[i]}}) { 回.状态 = 结::损坏; return false; }
            continue;
        }
        auto* 值 = std::get_if<直接值>(&字->内容);
        auto* 次 = 值 ? std::get_if<std::int64_t>(值) : nullptr;
        if (!次 || *次 < 1) { 回.状态 = 结::损坏; return false; }
        if (建) {
            if (*次 == INT64_MAX) { 回.状态 = 结::范围未开放; return false; }
            组.项.push_back(变化项{改字段{字->编码, 直接值{*次+1}}});
        }
    }
    return true;
}
bool 重构_特征概念类::参加复合(重构_复合参与& 事) const {
    using namespace 基础数据;
    using 结=重构_结构结论;
    using 端=端点;
    auto& 值=事.服务.材料;
    if (&事.库!=&所属_.库_ || &值.数据集_!=&事.库 || (事.写 && 事.保存!=&值)) return 事.拒(结::输入非法);
    if (!就绪_ || !值.就绪_) return 事.拒(结::未初始化);
    auto& k=事.键;
    const auto 根=所属_.键_[6],存在根=所属_.键_[5],类=事.动键[13];
    auto 物=[&](端 点,重构_特征材料 材,重构_特征比较 比,重构_特征聚合 聚) {
        return 事.引(点,类,键_[0]) && 事.记(点,键_[1],static_cast<std::int64_t>(材))
            && 事.记(点,键_[4],static_cast<std::int64_t>(比)) && 事.记(点,键_[5],static_cast<std::int64_t>(聚))
            && 事.记(点,键_[7],1);
    };
    // 原计量概念的两个定义属性。仅在正式计时口径内复用。
    const std::array<std::string,2> 属性{"计量对象=时间间隔","计量口径=治理时刻差与窗口余量按纳秒计"};
    std::array<端,2> 依据{};
    for (std::size_t i=0;i<属性.size();++i) {
        重构_材料输入 入{重构_材料类型::UTF8字符串,属性[i]};
        auto 失败值=[&](auto& 项) {
            using 码=重构_特征值结论;
            事.回.底座=std::move(项.底座);
            switch (项.状态) {
            case 码::未找到: case 码::材料缺失: return 事.拒(结::材料缺失);
            case 码::资源失败: return 事.拒(结::资源失败);
            case 码::未开放或已停门: return 事.拒(结::停门);
            case 码::前提变化: return 事.拒(结::前提变化);
            case 码::并发冲突: return 事.拒(结::并发冲突);
            case 码::保存故障: return 事.拒(结::保存故障);
            case 码::发布未定: return 事.拒(结::发布未定);
            case 码::已发表读回失败: return 事.拒(结::已发表读回失败);
            default: return 事.拒();
            }
        };
        稳定码 原{};
        if (事.写) {
            auto 存=事.保存->保存或取得特征值(入);
            if (!存.节点) return 失败值(存);
            原=*存.节点;
        } else {
            auto 查=值.查询特征值(入);
            if (!查.信息) return 失败值(查);
            原=查.信息->节点;
        }
        if (!事.字(原,值.键_[5],直接值{属性[i]}) || !事.子(根,7161001+static_cast<std::int64_t>(i),依据[i],true)
            || !物(依据[i],重构_特征材料::UTF8字符串,重构_特征比较::完整材料精确,重构_特征聚合::完整材料精确集合)
            || !事.记(依据[i],键_[6],0) || !事.引(依据[i],k[9],原)) return false;
    }
    if (!事.子(存在根,7161001,事.单位,true) || !事.引(事.单位,类,k[10]) || !事.记(事.单位,键_[7],1)
        || !事.字(事.单位,k[12],直接值{std::string("4212/实例绝对UTC纳秒；4211/状态出现时间间隔")})) return false;
    if (事.写 && std::holds_alternative<本片位置>(事.单位)) {
        for (auto& 项:依据) if (!事.引(事.单位,k[11],项)) return false;
    } else {
        const auto 本=std::get<稳定码>(事.单位);
        事.实.计量=本;
        读取结果 见;
        if (!事.读(读取项{宿主字段项{本,k[11]}},见)) return false;
        std::set<稳定码> 余;
        for (auto& 项:依据) {
            auto* 码=std::get_if<稳定码>(&项);
            if (!码 || !余.insert(*码).second) return 事.拒();
        }
        for (auto& 行:见.逐项[0]) {
            auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
            auto* 指=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if (!指 || !余.erase(*指)) return 事.拒();
        }
        if (!余.empty()) return 事.拒(结::材料缺失);
    }
    std::map<std::pair<稳定码,稳定码>,端> 已定;
    auto 标量=[&](端 点,std::int64_t 下,std::int64_t 上) {
        return 物(点,重构_特征材料::I64标量,重构_特征比较::I64数值,重构_特征聚合::I64连续值归组)
            && 事.记(点,键_[2],下) && 事.记(点,键_[3],上) && 事.引(点,键_[8],事.单位);
    };
    for (auto& 对:事.实.期间.时间对) {
        auto 左=对.前.特征类型,右=对.后.特征类型;
        auto [位,初]=已定.try_emplace({左,右});
        auto& 型=位->second;
        if (初) {
            读取结果 见;
            if (!事.读(读取项{逆查项{k[1],字段内容{左}},{{k[2],字段内容{右}}}},见)) return false;
            if (见.逐项[0].empty()) {
                if (!事.写) return 事.拒(结::材料缺失);
                std::get<集合要求>(事.组.前提.back()).最终唯一=true;
                型=事.建(根,0);
            } else {
                if (见.逐项[0].size()!=1) return 事.拒(结::重复);
                auto& 行=见.逐项[0].front();
                auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
                if (!字 || !事.父核(字->宿主,根,0)) return 事.拒();
                型=字->宿主;
            }
            if (!标量(型,INT64_MIN,INT64_MAX) || !事.引(型,k[1],左) || !事.引(型,k[2],右)
                || !事.引(型,k[3],k[0]) || !事.记(型,键_[6],0)) return false;
        }
        端 域{};
        if (!事.子(型,对.时间差纳秒,域,true) || !标量(域,对.时间差纳秒,对.时间差纳秒)) return false;
        if (auto* 点=std::get_if<稳定码>(&域)) {
            读取结果 见;
            if (!事.读(读取项{目标引用项{*点,k[15]}},见)) return false;
            auto 数=static_cast<std::int64_t>(见.逐项[0].size());
            if (!事.记(域,键_[6],数)) return false;
            if (事.写) {
                auto& 前=std::get<集合要求>(事.组.前提.back());
                auto& 字=std::get<字段关系>(std::get<std::vector<记录>>(前.预期).front());
                if (数==INT64_MAX) return 事.拒(结::范围未开放);
                事.组.项.push_back(变化项{改字段{字.编码,直接值{数+1}}});
            } else 事.实.结果.push_back({{},std::get<稳定码>(型),*点});
        } else if (!事.记(域,键_[6],1)) return false;
        事.域.push_back(域);
    }
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_特征概念类::参加方法(重构_治理参与& 事) const {
    using 源=重构_治理类型来源;
    using 结=重构_结构结论;
    if(!同库(事.库))return 事.拒(结::输入非法);
    constexpr std::array 序{源::方法启用,源::条件结果配对数,源::已知结果配对数};
    for(std::size_t i=0;i<序.size();++i){
        auto 定=取类型(序[i],false,&事.组);
        if(!定.信息){词条内部::交付概念失败(定,事.回);return false;}
        auto& 实=*定.信息;
        事.类型[i]=实.身份.编码;
        if(!事.建){
            if(实.引用实例数<1)return 事.拒();
            continue;
        }
        if(实.引用实例数==INT64_MAX)return 事.拒(结::资源失败);
        读取请求 求;
        求.项.push_back(读取项{宿主字段项{实.身份.编码,键_[6]}});
        读取结果 读;
        if(!定键内部::取保护(事.库,求,读,事.组,事.回))return false;
        auto* 字=特征结构内部::单字段(读.逐项[0],实.身份.编码,键_[6],事.回);
        if(!字)return false;
        if(字->内容!=字段内容{直接值{实.引用实例数}})return 事.拒(结::前提变化);
        事.组.项.push_back(变化项{改字段{字->编码,直接值{实.引用实例数+1}}});
    }
    return true;
}
} // namespace 海中鱼巣
