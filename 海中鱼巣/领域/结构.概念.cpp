#include "结构.概念.h"
#include <algorithm>
#include <new>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using namespace 基础数据;
using 判 = 重构_概念结论;
using 步 = 重构_概念步骤;
constexpr std::array<const char*, 9> 根标记{
    "HY-Ego/4110/节点类型字段节点/v1",
    "HY-Ego/2220/存在根类型/v1", "HY-Ego/2220/特征根类型/v1",
    "HY-Ego/2220/动态根类型/v1", "HY-Ego/2220/因果链根类型/v1",
    "HY-Ego/2220/存在根/v1", "HY-Ego/2220/特征根/v1",
    "HY-Ego/2220/动态根/v1", "HY-Ego/2220/因果链根/v1"
};

判 底座失败(结论 原因) noexcept {
    switch (原因) {
    case 结论::入口非法: case 结论::空编码: return 判::输入非法;
    case 结论::对象未找到: return 判::未找到;
    case 结论::对象类别不符: return 判::非本类;
    case 结论::材料不完整: return 判::材料缺失;
    case 结论::重复或基数冲突: return 判::重复身份;
    case 结论::引用目标未找到: case 结论::仍被引用: return 判::引用冲突;
    case 结论::必要前提变化: return 判::前提变化;
    case 结论::并发冲突: return 判::并发冲突;
    case 结论::资源失败: return 判::资源失败;
    case 结论::未开放或已停门: return 判::已停门;
    case 结论::保存故障: return 判::保存故障;
    case 结论::提交未定: return 判::发布未定;
    default: return 判::内部不一致;
    }
}

const 字段关系* 唯一标记(const std::vector<命中>& 组, const char* 文, 重构_概念回执& 回) {
    if (组.size() != 1) {
        回.状态 = 组.empty() ? 判::材料缺失 : 判::重复身份;
        return nullptr;
    }
    const auto& 项 = 组.front();
    auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
    auto* 直 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
    auto* 串 = 直 ? std::get_if<std::string>(直) : nullptr;
    if (!串 || *串 != 文 || 字->宿主 == 稳定码{} || 字->宿主 != 字->键 || 字->编码 == 稳定码{}
        || 字->编码 != 项.编码 || 字->宿主 != 项.对应节点 || 字->编码 == 字->宿主) {
        回.状态 = 判::结构损坏;
        return nullptr;
    }
    return 字;
}
} // namespace

重构_概念类::重构_概念类(新_基础数据集& 库, 重构_四根引用& 引用) noexcept
    : 库_(库), 引用_(引用), 特征_(*this), 动态_(*this), 存在引用_(库) {}

读取项 重构_概念类::标记项(const char* 文) {
    return 读取项{自键项{直接值{std::string{文}}}};
}

void 重构_概念类::失败(重构_概念回执& 回, 判 原因) noexcept {
    if (回.发表 && (回.发表->发表情况 == 确定性::未定 || 回.发表->结果状态 == 结论::提交未定))
        回.状态 = 判::发布未定;
    else if (回.发表 && 回.发表->发表情况 == 确定性::已发表) {
        回.读回失败原因 = 原因;
        回.状态 = 判::已发表读回失败;
    } else 回.状态 = 原因;
}

bool 重构_概念类::读(新_基础数据集& 库, const 读取请求& 求, 读取结果& 取, 重构_概念回执& 回) {
    取 = 库.读取(求);
    回.底座.emplace(std::move(static_cast<回执&>(取)));
    if (回.底座->结果状态 != 结论::完整已读) {
        回.状态 = 底座失败(回.底座->结果状态);
        return false;
    }
    if (取.逐项.size() != 求.项.size()) { 回.状态 = 判::内部不一致; return false; }
    return true;
}

bool 重构_概念类::核标记(const std::vector<命中>& 组, const char* 文,
    const 稳定码& 码, 重构_概念回执& 回) {
    const auto* 字 = 唯一标记(组, 文, 回);
    if (!字) return false;
    if (字->宿主 != 码) { 回.状态 = 判::前提变化; return false; }
    return true;
}

bool 重构_概念类::定位(新_基础数据集& 库, std::span<const char* const> 标,
    std::span<稳定码> 码, 重构_概念回执& 回) {
    回.步骤 = 步::定位;
    if (码.size() != 标.size()) { 回.状态 = 判::内部不一致; return false; }
    读取请求 求;
    for (auto 文 : 标) 求.项.push_back(标记项(文));
    读取结果 取;
    if (!读(库, 求, 取, 回)) return false;
    for (std::size_t i = 0; i < 码.size(); ++i) {
        if (取.逐项[i].empty()) { 码[i] = {}; continue; }
        auto* 字 = 唯一标记(取.逐项[i], 标[i], 回);
        if (!字) return false;
        for (std::size_t j = 0; j < i; ++j)
            if (码[j] == 字->宿主) { 回.状态 = 判::重复身份; return false; }
        码[i] = 字->宿主;
    }
    return true;
}

void 重构_概念类::加标记(变化组& 组, const char* 文, std::optional<端点> 父) {
    const 端点 本{本片位置{组.项.size()}};
    组.前提.emplace_back(集合要求{标记项(文), std::vector<记录>{}, true});
    组.项.push_back(变化项{新节点{父}});
    组.项.push_back(变化项{新字段{本, 本, 直接值{std::string{文}}}});
}

// 返回真只允许进入独读。竞争只在明确未发表时重取一次。
bool 重构_概念类::提交(新_基础数据集& 库, 变化组&& 组, 重构_概念回执& 回) {
    回.步骤 = 步::建立;
    auto 数 = 组.项.size();
    auto& 发 = 回.发表.emplace(库.发布(发布请求{std::move(组)}));
    回.底座.reset();
    回.底座.emplace(static_cast<const 回执&>(发));
    if (发.发表情况 == 确定性::未定 || 发.结果状态 == 结论::提交未定) {
        回.状态 = 判::发布未定;
        return false;
    }
    if (发.发表情况 != 确定性::已发表) {
        回.状态 = 底座失败(发.结果状态);
        return 回.状态 == 判::重复身份 || 回.状态 == 判::前提变化 || 回.状态 == 判::并发冲突;
    }
    if (发.结果状态 != 结论::已发表 || 发.映射.size() != 数) {
        失败(回, 底座失败(发.结果状态));
        return false;
    }
    for (std::size_t i = 0; i < 数; ++i) {
        const auto& 映 = 发.映射[i];
        if (映.片序 || 映.项序 != i || !映.有变化 || 映.编码 == 稳定码{}) {
            失败(回, 判::内部不一致);
            return false;
        }
        for (std::size_t j = 0; j < i; ++j)
            if (发.映射[j].编码 == 映.编码) { 失败(回, 判::内部不一致); return false; }
    }
    回.步骤 = 步::独读;
    return true;
}

bool 重构_概念类::核根(std::size_t 起, std::size_t 末, const std::array<稳定码, 9>& 键,
    重构_四本体根& 根, 重构_概念回执& 回, 变化组* 保护) const {
    回.步骤 = 步::复核;
    读取请求 求;
    求.项.push_back(标记项(根标记[0]));
    for (auto i = 起; i < 末; ++i) {
        求.项.push_back(标记项(根标记[1+i]));
        求.项.push_back(标记项(根标记[5+i]));
        求.项.push_back(读取项{宿主字段项{键[5+i], 键[0]}});
        求.项.push_back(读取项{邻接项{键[5+i], 方向::入向, 边类::父子}});
    }
    读取结果 取;
    if (!读(库_, 求, 取, 回) || !核标记(取.逐项[0], 根标记[0], 键[0], 回)) return false;
    for (auto i = 起; i < 末; ++i) {
        const auto 位 = 1 + (i - 起) * 4;
        if (!核标记(取.逐项[位], 根标记[1+i], 键[1+i], 回)
            || !核标记(取.逐项[位+1], 根标记[5+i], 键[5+i], 回)) return false;
        const auto& 槽 = 取.逐项[位+2];
        if (槽.size() != 1) { 回.状态 = 槽.empty() ? 判::材料缺失 : 判::重复身份; return false; }
        auto* 字 = 槽.front().全项 ? std::get_if<字段关系>(&*槽.front().全项) : nullptr;
        if (!字 || 字->宿主 != 键[5+i] || 字->键 != 键[0] || 字->内容 != 字段内容{键[1+i]}
            || !取.逐项[位+3].empty()) { 回.状态 = 判::结构损坏; return false; }
        根[i] = {{键[5+i]}, static_cast<重构_本体类别>(i), {}};
    }
    if (保护) for (std::size_t i = 0; i < 求.项.size(); ++i) {
        std::vector<记录> 列;
        if (!取.逐项[i].empty()) 列.push_back(*取.逐项[i].front().全项);
        保护->前提.emplace_back(集合要求{std::move(求.项[i]), std::move(列), true});
    }
    return true;
}

重构_四根结果 重构_概念类::初始化(重构_引导方式 方式) noexcept {
    重构_四根结果 回;
    引用_.就绪_ = 就绪_ = 特征_.就绪_ = 存在引用_.就绪_ = false;
    try {
        if (方式 != 重构_引导方式::受控首建 && 方式 != 重构_引导方式::原库重开) {
            回.状态 = 判::输入非法;
            return 回;
        }
        std::array<稳定码, 9> 新{};
        if (!定位(库_, 根标记, 新, 回)) return 回;
        const auto 缺 = std::count(新.begin() + 1, 新.end(), 稳定码{});
        if (新[0] == 稳定码{} || (缺 && (缺 != 8 || 方式 == 重构_引导方式::原库重开
            || 引用_.已绑定_ || 键_[0] != 稳定码{}))) { 回.状态 = 判::材料缺失; return 回; }
        if (缺) {
            变化组 组;
            读取请求 求;
            求.项.push_back(标记项(根标记[0]));
            读取结果 取;
            if (!读(库_, 求, 取, 回) || !核标记(取.逐项.front(), 根标记[0], 新[0], 回)) return 回;
            组.前提.emplace_back(集合要求{std::move(求.项.front()),
                std::vector<记录>{*取.逐项.front().front().全项}, true});
            for (std::size_t i = 1; i <= 4; ++i) 加标记(组, 根标记[i]);
            for (std::size_t i = 0; i < 4; ++i) {
                const 端点 本{本片位置{组.项.size()}};
                加标记(组, 根标记[5+i]);
                组.项.push_back(变化项{新字段{本, 新[0], 端点{本片位置{i*2}}}});
            }
            if (!提交(库_, std::move(组), 回)) return 回;
            if (回.发表->发表情况 == 确定性::已发表) {
                for (std::size_t i = 0; i < 4; ++i) {
                    新[1+i] = 回.发表->映射[i*2].编码;
                    新[5+i] = 回.发表->映射[8+i*3].编码;
                }
            } else {
                if (!定位(库_, 根标记, 新, 回)) return 回;
                if (std::count(新.begin(), 新.end(), 稳定码{})) return 回;
            }
        }
        重构_四本体根 根{};
        if (!核根(0, 4, 新, 根, 回)) { 失败(回, 回.状态); return 回; }
        if (键_[0] != 稳定码{} && 键_ != 新) { 失败(回, 判::前提变化); return 回; }
        if (引用_.已绑定_) for (std::size_t i = 0; i < 4; ++i)
            if ((*引用_.已绑定_)[i].身份 != 根[i].身份) { 失败(回, 判::前提变化); return 回; }
        键_ = 新;
        回.根组 = 引用_.已绑定_ = 根;
        首建_ = 方式 == 重构_引导方式::受控首建;
        引用_.就绪_ = 就绪_ = true;
        回.步骤 = 步::交付;
        回.状态 = 判::就绪;
    } catch (const std::bad_alloc&) { 失败(回, 判::资源失败); }
    catch (const std::length_error&) { 失败(回, 判::资源失败); }
    catch (...) { 失败(回, 判::内部不一致); }
    return 回;
}

重构_四根结果 重构_概念类::读取四根() const noexcept {
    return 取四根(nullptr);
}

重构_四根结果 重构_概念类::参加四根核验(重构_根读证& 证) const noexcept {
    using 段 = 重构_根读证::进度;
    const bool 可取 = &证.库_ == &库_ && 证.当前_ == 段::初始;
    证.当前_ = 段::已结束;
    if (!可取) { 重构_四根结果 回; 回.状态 = 判::输入非法; return 回; }
    auto 回 = 取四根(&证.联_);
    if (回.根组) 证.当前_ = 段::四根已取;
    return 回;
}

重构_四根结果 重构_概念类::取四根(变化组* 保护) const noexcept {
    重构_四根结果 回;
    if (!就绪_) { 回.状态 = 判::未初始化; return 回; }
    try {
        重构_四本体根 根{};
        if (!核根(0, 4, 键_, 根, 回, 保护)) return 回;
        回.根组 = 根;
        回.状态 = 判::已读取;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 失败(回, 判::资源失败); }
    catch (const std::length_error&) { 失败(回, 判::资源失败); }
    catch (...) { 失败(回, 判::内部不一致); }
    return 回;
}

重构_本体根结果 重构_概念类::读取本体根(重构_本体类别 类别) const noexcept {
    重构_本体根结果 回;
    if (!就绪_) { 回.状态 = 判::未初始化; return 回; }
    const auto i = static_cast<std::size_t>(类别);
    if (i >= 4) { 回.状态 = 判::输入非法; return 回; }
    try {
        重构_四本体根 根{};
        if (!核根(i, i+1, 键_, 根, 回)) return 回;
        回.根 = 根[i];
        回.状态 = 判::已读取;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 失败(回, 判::资源失败); }
    catch (const std::length_error&) { 失败(回, 判::资源失败); }
    catch (...) { 失败(回, 判::内部不一致); }
    return 回;
}

重构_本体根结果 重构_概念类::核验本体根(const 重构_概念身份& 身份) const noexcept {
    重构_本体根结果 回;
    if (!就绪_) 回.状态 = 判::未初始化;
    else if (身份.编码 == 稳定码{}) 回.状态 = 判::输入非法;
    else {
        for (std::size_t i = 0; i < 4; ++i)
            if (键_[5+i] == 身份.编码) return 读取本体根(static_cast<重构_本体类别>(i));
        try {
            读取请求 求;
            求.项.push_back(读取项{按码项{种类::节点, 身份.编码}});
            读取结果 取;
            if (读(库_, 求, 取, 回)) 回.状态 = 判::非本类;
        } catch (const std::bad_alloc&) { 失败(回, 判::资源失败); }
        catch (const std::length_error&) { 失败(回, 判::资源失败); }
        catch (...) { 失败(回, 判::内部不一致); }
    }
    return 回;
}
重构_结构回执 重构_概念类::初始化存在引用(重构_引导方式 方式) noexcept {
    存在引用_.就绪_ = false;
    return 定键内部::受理<重构_结构回执>([&](auto& 回) {
        if (!就绪_) { 回.状态 = 重构_结构结论::未初始化; return; }
        if (!首建_ && 方式 == 重构_引导方式::受控首建) { 回.状态 = 重构_结构结论::输入非法; return; }
        constexpr std::array<const char*, 1> 标{"HY-Ego/4240/存在概念引用/v1"};
        if (!定键内部::初始化键(库_, 方式, 标, 存在引用_.键_, 回)) return;
        存在引用_.根_ = 键_[5];
        存在引用_.根类_ = 键_[1];
        存在引用_.类型键_ = 键_[0];
        存在引用_.就绪_ = true;
    });
}
} // namespace 海中鱼巣
