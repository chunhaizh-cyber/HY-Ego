#include "结构.定键取证.h"
#include <algorithm>
#include <string_view>

namespace 海中鱼巣::定键内部 {
using namespace 基础数据;
namespace {
判 底座失败(结论 原因) noexcept {
    switch (原因) {
    case 结论::入口非法: case 结论::空编码: return 判::输入非法;
    case 结论::对象未找到: return 判::未找到;
    case 结论::对象类别不符: return 判::非本类;
    case 结论::材料不完整: return 判::材料缺失;
    case 结论::重复或基数冲突: return 判::重复;
    case 结论::引用目标未找到: case 结论::仍被引用: return 判::引用冲突;
    case 结论::必要前提变化: return 判::前提变化;
    case 结论::并发冲突: return 判::并发冲突;
    case 结论::资源失败: return 判::资源失败;
    case 结论::未开放或已停门: return 判::停门;
    case 结论::保存故障: return 判::保存故障;
    case 结论::提交未定: return 判::发布未定;
    default: return 判::内部不一致;
    }
}

} // namespace

bool 自键相符(const 字段关系& 字, const char* 文) noexcept {
    const auto* 直 = std::get_if<直接值>(&字.内容);
    const auto* 串 = 直 ? std::get_if<std::string>(直) : nullptr;
    return 串 && *串 == 文 && 字.宿主 != 稳定码{} && 字.宿主 == 字.键
        && 字.编码 != 稳定码{} && 字.编码 != 字.宿主;
}

const 字段关系* 标记字段(const 命中& 项, const char* 文) noexcept {
    const auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
    return 字 && 自键相符(*字, 文) && 字->编码 == 项.编码 && 字->宿主 == 项.对应节点 ? 字 : nullptr;
}

const 字段关系* 唯一标记(const std::vector<命中>& 组, const char* 文, 答& 回) {
    if (组.size() != 1) {
        回.状态 = 组.empty() ? 判::材料缺失 : 判::重复;
        return nullptr;
    }
    const auto* 字 = 标记字段(组.front(), 文);
    if (!字) 回.状态 = 判::损坏;
    return 字;
}

判 映射失败(结论 原因) noexcept { return 底座失败(原因); }

读取项 标记项(const char* 文) {
    return 读取项{自键项{直接值{std::string{文}}}};
}

void 失败(答& 回, 判 原因) noexcept {
    if (回.发表 && (回.发表->发表情况 == 确定性::未定 || 回.发表->结果状态 == 结论::提交未定))
        回.状态 = 判::发布未定;
    else if (回.发表 && 回.发表->发表情况 == 确定性::已发表) {
        回.读回原因 = 原因;
        回.状态 = 判::已发表读回失败;
    } else 回.状态 = 原因;
}

bool 取完整组(新_基础数据集& 库, const 读取请求& 求, 读取结果& 读, std::optional<回执>& 底座) {
    读 = 库.读取(求);
    底座.emplace(std::move(static_cast<回执&>(读)));
    return 底座->结果状态 == 结论::完整已读 && 读.逐项.size() == 求.项.size();
}

bool 取(新_基础数据集& 库, const 读取请求& 求, 读取结果& 读, 答& 回) {
    if (取完整组(库, 求, 读, 回.底座)) return true;
    失败(回, 回.底座->结果状态 == 结论::完整已读 ? 判::内部不一致 : 底座失败(回.底座->结果状态));
    return false;
}

bool 取保护(新_基础数据集& 库, const 读取请求& 求, 读取结果& 读, 变化组& 组, 答& 回) {
    if (!取(库, 求, 读, 回)) return false;
    for (std::size_t i = 0; i < 求.项.size(); ++i) {
        std::vector<记录> 原;
        for (const auto& 项 : 读.逐项[i]) {
            if (!项.全项) { 回.状态 = 判::内部不一致; return false; }
            原.push_back(*项.全项);
        }
        组.前提.emplace_back(集合要求{求.项[i], std::move(原), false});
    }
    return true;
}

bool 正确标记(const std::vector<命中>& 组, const char* 文, const 稳定码& 码, 答& 回) {
    auto* 字 = 唯一标记(组, 文, 回);
    if (!字) return false;
    if (字->宿主 != 码) { 回.状态 = 判::前提变化; return false; }
    return true;
}

const 字段关系* 单字段(const std::vector<命中>& 组, const 稳定码& 点, const 稳定码& 键, 答& 回) {
    if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return nullptr; }
    auto* 字 = 组[0].全项 ? std::get_if<字段关系>(&*组[0].全项) : nullptr;
    if (!字 || 字->宿主 != 点 || 字->键 != 键 || 字->编码 == 稳定码{} || 字->编码 != 组[0].编码) {
        回.状态 = 判::损坏;
        return nullptr;
    }
    return 字;
}

bool 核类型(const 读取结果& 读, const 稳定码& 点, const 稳定码& 键, const 稳定码& 类型, 答& 回) {
    const auto& 组 = 读.逐项.at(0);
    if (组.empty()) { 回.状态 = 判::未找到; return false; }
    auto* 本 = 组.size() == 1 && 组[0].全项 ? std::get_if<节点>(&*组[0].全项) : nullptr;
    if (!本 || 本->编码 != 点 || 组[0].编码 != 点) { 回.状态 = 判::损坏; return false; }
    if (读.逐项.at(1).empty()) { 回.状态 = 判::非本类; return false; }
    auto* 字 = 单字段(读.逐项[1], 点, 键, 回);
    if (!字) return false;
    auto* 码 = std::get_if<稳定码>(&字->内容);
    if (!码 || *码 == 稳定码{}) { 回.状态 = 判::损坏; return false; }
    if (*码 != 类型) { 回.状态 = 判::非本类; return false; }
    return true;
}

bool 核引用(const std::vector<命中>& 组, const 稳定码& 宿主, const 稳定码& 键, const 稳定码& 目标, 答& 回) {
    const auto* 字 = 单字段(组, 宿主, 键, 回);
    if (!字) return false;
    if (字->内容 != 字段内容{目标}) { 回.状态 = 判::损坏; return false; }
    return true;
}

bool 顺序新建映射相符(const 发布结果& 发, std::size_t 数) noexcept {
    if (数 != 发.映射.size()) return false;
    for (std::size_t i = 0; i < 数; ++i) {
        const auto& 项 = 发.映射[i];
        if (项.片序 || 项.项序 != i || !项.有变化 || 项.编码 == 稳定码{}) return false;
        for (std::size_t j = 0; j < i; ++j) if (项.编码 == 发.映射[j].编码) return false;
    }
    return true;
}

bool 核发表(发布结果&& 结果, std::size_t 数, 答& 回) {
    auto& 发 = 回.发表.emplace(std::move(结果));
    回.底座.reset();
    回.底座.emplace(static_cast<const 回执&>(发));
    if (发.发表情况 != 确定性::已发表 || 发.结果状态 != 结论::已发表) {
        失败(回, 底座失败(发.结果状态));
        return false;
    }
    if (!顺序新建映射相符(发, 数)) { 失败(回, 判::内部不一致); return false; }
    回.步骤 = 步::独读;
    return true;
}

读取项 编号范围(稳定码 键, std::string_view 名, std::vector<同项条件> 限定组) {
    return 读取项{逆查项{键,字段内容{直接值{std::string(名)}},true},std::move(限定组)};
}

稳定码 核编号(const std::vector<命中>& 候选, 稳定码 键, std::string_view 名, 答& 回) {
    if (候选.size()!=1) { 回.状态=候选.empty() ? 判::前提变化 : 判::重复; return {}; }
    const auto& 项=候选.front();
    auto* 字=项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
    auto* 值=字 ? std::get_if<直接值>(&字->内容) : nullptr;
    auto* 串=值 ? std::get_if<std::string>(值) : nullptr;
    if (!串 || *串!=名 || 字->编码!=项.编码 || 字->键!=键 || 字->宿主==稳定码{} || 字->宿主==键) {
        回.状态=判::损坏;
        return {};
    }
    return 字->宿主;
}

bool 初始化键(新_基础数据集& 库, 重构_引导方式 方式, std::span<const char* const> 标,
    std::span<稳定码> 键, 答& 回, std::span<const std::size_t> 类型位, std::span<const std::size_t> 有序位) {
    for (auto i : 有序位) if (i>=标.size()) { 回.状态=判::内部不一致; return false; }
    if (标.empty() || 标.size() != 键.size() || (!类型位.empty() && (类型位.size() != 标.size()
        || std::string_view(标[0]) != 类型标记))
        || (方式 != 重构_引导方式::受控首建 && 方式 != 重构_引导方式::原库重开)) {
        回.状态 = 判::输入非法;
        return false;
    }
    读取请求 求;
    for (auto 文 : 标) 求.项.push_back(标记项(文));
    读取结果 读;
    回.步骤 = 步::定位;
    if (!取(库, 求, 读, 回)) return false;
    变化组 组;
    std::vector<稳定码> 新(标.size());
    std::vector<std::size_t> 位(标.size());
    for (std::size_t i = 0; i < 标.size(); ++i) {
        if (!读.逐项[i].empty()) continue;
        if (方式 != 重构_引导方式::受控首建 || 键[i] != 稳定码{} || std::string_view(标[i]) == 类型标记) {
            回.状态 = 判::材料缺失;
            return false;
        }
        位[i] = 组.项.size() + 1;
        端点 本{本片位置{组.项.size()}};
        组.前提.emplace_back(集合要求{求.项[i], std::vector<记录>{}, true});
        const bool 有序=std::ranges::find(有序位,i)!=有序位.end();
        组.项.push_back(变化项{新节点{std::nullopt,0,有序}});
        组.项.push_back(变化项{新字段{本, 本, 直接值{std::string{标[i]}}}});
    }
    auto 检查 = [&](bool 跳空) {
        for (std::size_t i = 0; i < 标.size(); ++i) {
            if (跳空 && 位[i]) continue;
            auto* 字 = 唯一标记(读.逐项[i], 标[i], 回);
            if (!字) return false;
            if ((键[i] != 稳定码{} && 键[i] != 字->宿主)
                || (新[i] != 稳定码{} && 新[i] != 字->宿主)) { 回.状态 = 判::前提变化; return false; }
            新[i] = 字->宿主;
            for (std::size_t j = 0; j < i; ++j)
                if (新[i] == 新[j]) { 回.状态 = 判::重复; return false; }
        }
        return true;
    };
    if (!检查(true)) return false;
    if (!组.项.empty()) {
        for (std::size_t i = 0; i < 类型位.size(); ++i) {
            if (!位[i] || !类型位[i]) continue;
            const auto 类 = 类型位[i];
            if (类 >= 标.size() || 类 == i) { 回.状态 = 判::内部不一致; return false; }
            const 端点 目标 = 位[类] ? 端点{本片位置{位[类]-1}} : 端点{新[类]};
            组.项.push_back(变化项{新字段{本片位置{位[i]-1}, 新[0], 目标}});
        }
        if (!类型位.empty()) for (std::size_t i = 0; i < 标.size(); ++i) {
            if (!位[i]) 组.前提.emplace_back(集合要求{求.项[i], std::vector<记录>{*读.逐项[i].front().全项}, true});
        }
        回.步骤 = 步::发布;
        auto 数 = 组.项.size();
        if (核发表(库.发布({std::move(组)}), 数, 回)) {
            for (std::size_t i = 0; i < 标.size(); ++i)
                if (位[i]) 新[i] = 回.发表->映射[位[i]-1].编码;
        } else if (回.发表->发表情况 != 确定性::未发表
            || (回.状态 != 判::前提变化 && 回.状态 != 判::并发冲突 && 回.状态 != 判::重复)) return false;
        if (!取(库, 求, 读, 回)) return false;
        if (!检查(false)) { 失败(回, 回.状态); return false; }
    }
    if (!类型位.empty()) {
        读取请求 验;
        for (std::size_t i = 0; i < 标.size(); ++i)
            if (类型位[i]) 验.项.push_back(读取项{宿主字段项{新[i], 新[0]}});
        if (!验.项.empty()) {
            读取结果 验读;
            if (!取(库, 验, 验读, 回)) return false;
            std::size_t 序 = 0;
            for (std::size_t i = 0; i < 标.size(); ++i)
                if (类型位[i] && !核引用(验读.逐项[序++], 新[i], 新[0], 新.at(类型位[i]), 回)) {
                    失败(回, 回.状态);
                    return false;
                }
        }
    }
    for (auto i : 有序位) {
        读取结果 验;
        if (!取(库,读取请求{{编号范围(新[i],标[i])}},验,回)) return false;
        if (std::ranges::none_of(验.逐项[0],[&](const 命中& 项){ return 项.编码==读.逐项[i].front().编码; })) {
            失败(回,判::损坏);
            return false;
        }
    }
    std::copy(新.begin(), 新.end(), 键.begin());
    回.状态 = 判::就绪;
    回.步骤 = 步::交付;
    return true;
}
bool 准备发表(变化组& 组,答& 回){
    // L1 发布的单记录前提用原记录核等，按码读不能作为集合前提。
    for(auto& 条:组.前提){
        auto* 项=std::get_if<集合要求>(&条);
        if(!项 || !std::holds_alternative<按码项>(项->范围.范围))continue;
        auto* 原=std::get_if<std::vector<记录>>(&项->预期);
        if(!原 || 原->size()!=1 || 项->范围.只取身份 || !项->范围.附带键.empty() || 项->最终唯一){回.状态=判::内部不一致;return false;}
        auto 记录值=std::move(原->front());
        条=std::move(记录值);
    }
    return true;
}

bool 同根复核(新_基础数据集& 库, const 变化组& 组, 答& 回) {
    读取请求 求;
    for (const auto& 项 : 组.前提) 求.项.push_back(std::get<集合要求>(项).范围);
    读取结果 读;
    if (!取(库, 求, 读, 回)) return false;
    return 核前提部分(组, 读, 回);
}

// 原请求可在前提之后一并取头和子项，不再发起第二轮读取。
bool 核前提部分(const 变化组& 组, const 读取结果& 读, 答& 回) {
    if (读.逐项.size() < 组.前提.size()) { 回.状态 = 判::内部不一致; return false; }
    for (std::size_t i = 0; i < 组.前提.size(); ++i) {
        const auto& 原 = std::get<std::vector<记录>>(std::get<集合要求>(组.前提[i]).预期);
        const auto& 今 = 读.逐项.at(i);
        if (原.size() != 今.size()) { 回.状态 = 判::前提变化; return false; }
        for (std::size_t j = 0; j < 原.size(); ++j)
            if (!今[j].全项 || *今[j].全项 != 原[j]) { 回.状态 = 判::前提变化; return false; }
    }
    return true;
}
} // namespace 海中鱼巣::定键内部
