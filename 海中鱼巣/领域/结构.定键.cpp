#include "结构.定键.h"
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

const 字段关系* 唯一标记(const std::vector<命中>& 组, const char* 文, 答& 回) {
    if (组.size() != 1) {
        回.状态 = 组.empty() ? 判::材料缺失 : 判::重复;
        return nullptr;
    }
    const auto& 项 = 组.front();
    auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
    auto* 直 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
    auto* 串 = 直 ? std::get_if<std::string>(直) : nullptr;
    if (!串 || *串 != 文 || 字->宿主 == 稳定码{} || 字->宿主 != 字->键 || 字->编码 == 稳定码{}
        || 字->编码 != 项.编码 || 字->宿主 != 项.对应节点 || 字->编码 == 字->宿主) {
        回.状态 = 判::损坏;
        return nullptr;
    }
    return 字;
}
} // namespace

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

bool 取(新_基础数据集& 库, const 读取请求& 求, 读取结果& 读, 答& 回) {
    读 = 库.读取(求);
    回.底座.emplace(std::move(static_cast<回执&>(读)));
    if (回.底座->结果状态 != 结论::完整已读) {
        失败(回, 底座失败(回.底座->结果状态));
        return false;
    }
    if (读.逐项.size() != 求.项.size()) { 失败(回, 判::内部不一致); return false; }
    return true;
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

bool 核引用(const std::vector<命中>& 组, const 稳定码& 宿主, const 稳定码& 键, const 稳定码& 目标, 答& 回) {
    if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return false; }
    auto* 字 = 组.front().全项 ? std::get_if<字段关系>(&*组.front().全项) : nullptr;
    if (!字 || 字->宿主 != 宿主 || 字->键 != 键 || 字->内容 != 字段内容{目标}
        || 字->编码 == 稳定码{} || 字->编码 != 组.front().编码) { 回.状态 = 判::损坏; return false; }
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
    if (数 != 发.映射.size()) { 失败(回, 判::内部不一致); return false; }
    for (std::size_t i = 0; i < 数; ++i) {
        const auto& 项 = 发.映射[i];
        if (项.片序 || 项.项序 != i || !项.有变化 || 项.编码 == 稳定码{}) {
            失败(回, 判::内部不一致);
            return false;
        }
        for (std::size_t j = 0; j < i; ++j) if (项.编码 == 发.映射[j].编码) {
            失败(回, 判::内部不一致);
            return false;
        }
    }
    回.步骤 = 步::独读;
    return true;
}

bool 初始化键(新_基础数据集& 库, 重构_引导方式 方式, std::span<const char* const> 标,
    std::span<稳定码> 键, 答& 回, std::span<const std::size_t> 类型位) {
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
        组.项.push_back(变化项{新节点{}});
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
    std::copy(新.begin(), 新.end(), 键.begin());
    回.状态 = 判::就绪;
    回.步骤 = 步::交付;
    return true;
}
bool 同根复核(新_基础数据集& 库, const 变化组& 组, 答& 回) {
    读取请求 求;
    for (const auto& 项 : 组.前提) 求.项.push_back(std::get<集合要求>(项).范围);
    读取结果 读;
    if (!取(库, 求, 读, 回)) return false;
    for (std::size_t i = 0; i < 求.项.size(); ++i) {
        const auto& 原 = std::get<std::vector<记录>>(std::get<集合要求>(组.前提[i]).预期);
        const auto& 今 = 读.逐项.at(i);
        if (原.size() != 今.size()) { 回.状态 = 判::前提变化; return false; }
        for (std::size_t j = 0; j < 原.size(); ++j)
            if (!今[j].全项 || *今[j].全项 != 原[j]) { 回.状态 = 判::前提变化; return false; }
    }
    return true;
}
} // namespace 海中鱼巣::定键内部
