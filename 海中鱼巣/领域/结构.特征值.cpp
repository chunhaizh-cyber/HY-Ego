#include "结构.特征值.h"

#include <new>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace 海中鱼巣 {
namespace {
using namespace 基础数据;
using 结果码 = 重构_特征值结论;
using 步骤码 = 重构_特征值步骤;
using 键状态 = 重构_结构键状态;

constexpr std::size_t 类型键 = 0, 特征值类型 = 1, 物理键 = 4, 原料键 = 5;
constexpr std::array<const char*, 7> 标记表{
    "HY-Ego/4110/节点类型字段节点/v1",
    "HY-Ego/4110/特征值类型节点/v1",
    "HY-Ego/4110/二维压缩层类型节点/v1",
    "HY-Ego/4110/三维压缩层类型节点/v1",
    "HY-Ego/4110/材料物理类型字段节点/v1",
    "HY-Ego/4110/原始材料字段节点/v1",
    "HY-Ego/4110/压缩材料字段节点/v1"
};

结果码 转换失败(结论 原因) noexcept {
    switch (原因) {
    case 结论::入口非法:
    case 结论::空编码: return 结果码::输入非法;
    case 结论::对象未找到: return 结果码::未找到;
    case 结论::对象类别不符: return 结果码::类别不符;
    case 结论::引用目标未找到: return 结果码::结构损坏;
    case 结论::材料不完整: return 结果码::材料缺失;
    case 结论::重复或基数冲突: return 结果码::重复身份;
    case 结论::必要前提变化: return 结果码::前提变化;
    case 结论::并发冲突: return 结果码::并发冲突;
    case 结论::资源失败: return 结果码::资源失败;
    case 结论::未开放或已停门: return 结果码::未开放或已停门;
    case 结论::保存故障: return 结果码::保存故障;
    case 结论::提交未定: return 结果码::发布未定;
    default: return 结果码::内部不一致;
    }
}

// 完整请求的逐项结果共享一次观察点。只移动回执基类，材料仍由本次调用持有。
bool 完整取材(新_基础数据集& 库, const 读取请求& 请求,
    重构_特征值回执& 输出, 读取结果& 读) {
    读 = 库.读取(请求);
    输出.底座.emplace(std::move(static_cast<回执&>(读)));
    if (输出.底座->结果状态 != 结论::完整已读) {
        输出.状态 = 转换失败(输出.底座->结果状态);
        return false;
    }
    if (读.逐项.size() != 请求.项.size()) {
        输出.状态 = 结果码::内部不一致;
        return false;
    }
    return true;
}

读取项 查标记(std::size_t 位) {
    读取项 项{};
    项.范围 = 自键项{直接值{std::string{标记表[位]}}};
    return 项;
}

bool 同一节点(const 命中& 值, const 稳定码& 码) noexcept {
    const auto* 原 = 值.全项 ? std::get_if<节点>(&*值.全项) : nullptr;
    return 原 && 原->编码 == 码 && 值.编码 == 码 && 值.对应节点 == 码;
}

bool 自键合法(const 字段关系& 字段, std::size_t 位) noexcept {
    const auto* 值 = std::get_if<直接值>(&字段.内容);
    const auto* 文本 = 值 ? std::get_if<std::string>(值) : nullptr;
    return 文本 && *文本 == 标记表[位] && 字段.宿主 == 字段.键
        && 字段.宿主 != 稳定码{} && 字段.编码 != 稳定码{} && 字段.宿主 != 字段.编码;
}

bool 取得身份(const std::vector<命中>& 组, std::size_t 位,
    重构_初始化结果& 输出, 键状态 来源状态) {
    auto& 项 = 输出.逐键[位];
    if (组.size() != 1) {
        输出.状态 = 组.empty() ? 结果码::材料缺失 : 结果码::重复身份;
        return false;
    }
    const auto& 值 = 组.front();
    const auto* 原 = 值.全项 ? std::get_if<字段关系>(&*值.全项) : nullptr;
    if (!原 || !自键合法(*原, 位) || 原->编码 != 值.编码 || 值.对应节点 != 原->宿主
        || (项.宿主 != 稳定码{} && (项.宿主 != 原->宿主 || 项.自键字段 != 原->编码))) {
        输出.状态 = 结果码::结构损坏;
        return false;
    }
    for (std::size_t 另 = 0; 另 < 输出.逐键.size(); ++另) {
        if (另 != 位 && 输出.逐键[另].宿主 == 原->宿主) {
            输出.状态 = 结果码::重复身份;
            return false;
        }
    }
    项.宿主 = 原->宿主;
    项.自键字段 = 原->编码;
    项.状态 = 来源状态;
    return true;
}

// 首次发现宿主后重取标记及宿主自键槽。允许缺项时也核对其余已有槽再进行首建。
bool 复核结构(新_基础数据集& 库, 重构_初始化结果& 输出) {
    输出.步骤 = 步骤码::七键复核;
    输出.键位.reset();
    读取请求 请求;
    std::array<std::size_t, 7> 顺序{};
    for (std::size_t 位 = 0; 位 < 标记表.size(); ++位) {
        const auto& 码 = 输出.逐键[位].宿主;
        if (码 == 稳定码{}) continue;
        顺序[请求.项.size() / 2] = 位;
        请求.项.push_back(查标记(位));
        读取项 项{};
        项.范围 = 按码项{种类::节点, 码};
        项.附带键.push_back(码);
        请求.项.push_back(std::move(项));
    }
    if (请求.项.empty()) return true;
    读取结果 读;
    if (!完整取材(库, 请求, 输出, 读)) {
        if (输出.底座->位置 && *输出.底座->位置 < 请求.项.size())
            输出.键位 = 顺序[*输出.底座->位置 / 2];
        if (输出.状态 == 结果码::未找到 || 输出.状态 == 结果码::类别不符)
            输出.状态 = 结果码::结构损坏;
        return false;
    }
    for (std::size_t 序 = 0; 序 < 读.逐项.size(); 序 += 2) {
        const auto 位 = 顺序[序 / 2];
        输出.键位 = 位;
        const auto& 项 = 输出.逐键[位];
        if (!取得身份(读.逐项[序], 位, 输出, 项.状态)) return false;
        const auto& 组 = 读.逐项[序 + 1];
        if (组.size() != 1 || !同一节点(组.front(), 项.宿主)) {
            输出.状态 = 结果码::结构损坏;
            return false;
        }
        const auto& 槽 = 组.front().附带;
        if (槽.size() != 1 || !自键合法(槽.front(), 位)
            || 槽.front().宿主 != 项.宿主 || 槽.front().编码 != 项.自键字段) {
            输出.状态 = 结果码::结构损坏;
            return false;
        }
    }
    return true;
}

bool 建立单键(新_基础数据集& 库, std::size_t 位, 重构_初始化结果& 输出) {
    输出.步骤 = 步骤码::建立单键;
    输出.键位 = 位;
    变化组 组;
    auto 范围 = 查标记(位);
    范围.只取身份 = true;
    组.前提.emplace_back(集合要求{std::move(范围), std::vector<稳定码>{}, true});
    新节点 新键{};
    新键.启用等值索引 = 位 == 原料键;
    组.项.push_back(变化项{新键});
    const 端点 本键{本片位置{0}};
    组.项.push_back(变化项{新字段{本键, 本键, 直接值{std::string{标记表[位]}}}});

    auto& 项 = 输出.逐键[位];
    auto& 回 = 项.发表.emplace(库.发布(发布请求{std::move(组)}));
    const bool 未定 = 回.发表情况 == 确定性::未定 || 回.结果状态 == 结论::提交未定;
    if (未定) {
        输出.发表情况 = 确定性::未定;
        输出.保存情况 = 保存结论::尚未确认;
    } else if (回.发表情况 == 确定性::已发表) {
        if (输出.发表情况 == 确定性::未发表) 输出.保存情况 = 回.保存情况;
        else if (输出.保存情况 != 回.保存情况) 输出.保存情况 = 保存结论::尚未确认;
        输出.发表情况 = 确定性::已发表;
    }

    // 先保全原始逐键回执，再刷新最近操作。诊断副本分配失败不能掩盖提交未定。
    auto& 最近 = 输出.底座.emplace();
    最近.结果状态 = 回.结果状态;
    最近.失败阶段 = 回.失败阶段;
    最近.位置 = 回.位置;
    try {
        最近.诊断 = 回.诊断;
    } catch (const std::bad_alloc&) {
        输出.状态 = 未定 ? 结果码::发布未定 : 结果码::资源失败;
        return false;
    }
    if (未定) {
        输出.状态 = 结果码::发布未定;
        return false;
    }
    if (回.发表情况 == 确定性::已发表) {
        if (回.结果状态 != 结论::已发表 || 回.映射.size() != 2) {
            输出.状态 = 回.结果状态 == 结论::保存故障 ? 结果码::保存故障 : 结果码::内部不一致;
            return false;
        }
        for (const auto& 映射 : 回.映射) {
            if (映射.片序 != 0 || 映射.项序 > 1 || !映射.有变化 || 映射.编码 == 稳定码{}) {
                输出.状态 = 结果码::内部不一致;
                return false;
            }
            (映射.项序 == 0 ? 项.宿主 : 项.自键字段) = 映射.编码;
        }
        if (项.宿主 == 稳定码{} || 项.自键字段 == 稳定码{} || 项.宿主 == 项.自键字段) {
            输出.状态 = 结果码::内部不一致;
            return false;
        }
        项.状态 = 键状态::本次建立;
        return true;
    }
    输出.状态 = 转换失败(回.结果状态);
    if (回.结果状态 != 结论::必要前提变化 && 回.结果状态 != 结论::并发冲突
        && 回.结果状态 != 结论::重复或基数冲突) return false;

    // 仅明确未发表的竞争允许一次重读。绝不重复发布。
    读取请求 重查;
    重查.项.push_back(查标记(位));
    读取结果 读;
    if (!完整取材(库, 重查, 输出, 读)) return false;
    if (读.逐项.front().empty()) {
        输出.状态 = 结果码::并发冲突;
        return false;
    }
    return 取得身份(读.逐项.front(), 位, 输出, 键状态::并发取得);
}

// 逐字节检查，保留原文中的零字节，不做归一化或编码转换。
bool 有效文本(std::string_view 文本) noexcept {
    std::size_t 位 = 0;
    while (位 < 文本.size()) {
        const auto 首 = static_cast<unsigned char>(文本[位++]);
        if (首 < 0x80) continue;
        if (首 < 0xc2 || 首 > 0xf4) return false;
        const std::size_t 余 = 首 < 0xe0 ? 1 : 首 < 0xf0 ? 2 : 3;
        if (文本.size() - 位 < 余) return false;
        const auto 次 = static_cast<unsigned char>(文本[位]);
        if ((首 == 0xe0 && 次 < 0xa0) || (首 == 0xed && 次 > 0x9f)
            || (首 == 0xf0 && 次 < 0x90) || (首 == 0xf4 && 次 > 0x8f)) return false;
        for (std::size_t 序 = 0; 序 < 余; ++序)
            if ((static_cast<unsigned char>(文本[位++]) & 0xc0) != 0x80) return false;
    }
    return true;
}

结果码 交付材料(const 稳定码& 码, const 字段内容& 类型, 字段内容& 原料,
    std::optional<重构_特征值信息>& 输出) {
    const auto* 物理 = std::get_if<直接值>(&类型);
    const auto* 数 = 物理 ? std::get_if<std::int64_t>(物理) : nullptr;
    auto* 值 = std::get_if<直接值>(&原料);
    if (!数 || !值) return 结果码::结构损坏;
    using 物理类型 = 重构_材料类型;
    const auto 类别 = static_cast<物理类型>(*数);
    switch (类别) {
    case 物理类型::U64数组:
        if (auto* 组 = std::get_if<std::vector<std::uint64_t>>(值))
            输出.emplace(重构_特征值信息{码, {类别, std::move(*组)}});
        break;
    case 物理类型::I64数组:
        if (auto* 组 = std::get_if<std::vector<std::int64_t>>(值))
            输出.emplace(重构_特征值信息{码, {类别, std::move(*组)}});
        break;
    case 物理类型::UTF8字符串:
        if (auto* 文本 = std::get_if<std::string>(值); 文本 && 有效文本(*文本))
            输出.emplace(重构_特征值信息{码, {类别, std::move(*文本)}});
        break;
    case 物理类型::二维二值格:
    case 物理类型::三维二值格:
        // S1a 未核格形状与压缩描述，不能按普通数组交付。
        return std::holds_alternative<std::vector<std::uint64_t>>(*值)
            ? 结果码::范围未开放 : 结果码::结构损坏;
    default: return 结果码::结构损坏;
    }
    return 输出 ? 结果码::已读取 : 结果码::结构损坏;
}

using 结构键组 = std::array<稳定码, 7>;
enum class 等值用途 { 查询, 唯一建立 };

结果码 核普通材料(const 重构_材料输入& 输入) noexcept {
    using 类 = 重构_材料类型;
    switch (输入.类型) {
    case 类::U64数组:
        if (std::holds_alternative<std::vector<std::uint64_t>>(输入.材料)) return 结果码::就绪;
        break;
    case 类::I64数组:
        if (std::holds_alternative<std::vector<std::int64_t>>(输入.材料)) return 结果码::就绪;
        break;
    case 类::UTF8字符串:
        if (auto* 文 = std::get_if<std::string>(&输入.材料); 文 && 有效文本(*文)) return 结果码::就绪;
        break;
    case 类::二维二值格:
    case 类::三维二值格: return 结果码::范围未开放;
    default: break;
    }
    return 结果码::输入非法;
}

直接值 原值(const 重构_材料输入& 输入) {
    return std::visit([](const auto& 值) -> 直接值 { return 值; }, 输入.材料);
}

读取项 构造等值项(const 结构键组& 键, const 重构_材料输入& 输入, 等值用途 用途) {
    读取项 项{};
    项.范围 = 逆查项{键[原料键], 字段内容{原值(输入)}, true};
    项.只取身份 = true;
    if (用途 == 等值用途::查询) {
        项.附带键 = {键[类型键], 键[物理键], 键[原料键]};
    } else {
        项.同宿主.push_back({键[类型键], 字段内容{键[特征值类型]}});
        项.同宿主.push_back({键[物理键], 字段内容{直接值{static_cast<std::int64_t>(输入.类型)}}});
    }
    return 项;
}

结果码 核候选(命中& 项, const 结构键组& 键, const 稳定码& 自键码,
    const 重构_材料输入& 输入, std::optional<重构_特征值信息>& 候选) {
    if (项.依据 != 来源::字段键 || !项.对应节点 || *项.对应节点 == 稳定码{}
        || 项.编码 == 稳定码{}) return 结果码::内部不一致;
    const auto 宿主 = *项.对应节点;
    // 标记文本也可能是合法原值。仅排除精确的结构自键关系。
    if (项.编码 == 自键码) {
        if (宿主 != 键[原料键] || 项.附带.size() != 1) return 结果码::结构损坏;
        const auto& 自键 = 项.附带.front();
        if (自键.编码 != 自键码 || 自键.宿主 != 宿主 || !自键合法(自键, 原料键))
            return 结果码::结构损坏;
        auto* 文 = std::get_if<std::string>(&输入.材料);
        return 文 && *文 == 标记表[原料键] ? 结果码::非本类 : 结果码::内部不一致;
    }
    for (const auto& 码 : 键) if (宿主 == 码) return 结果码::结构损坏;
    字段关系 *类型 = nullptr, *物理 = nullptr, *原料 = nullptr;
    for (auto& 字段 : 项.附带) {
        if (字段.宿主 != 宿主 || 字段.编码 == 稳定码{}) return 结果码::结构损坏;
        if (字段.键 == 键[类型键] && !类型) 类型 = &字段;
        else if (字段.键 == 键[物理键] && !物理) 物理 = &字段;
        else if (字段.键 == 键[原料键] && !原料) 原料 = &字段;
        else return 结果码::结构损坏;
    }
    if (!类型 || !物理 || !原料) return 结果码::材料缺失;
    auto* 目标 = std::get_if<稳定码>(&类型->内容);
    if (!目标 || *目标 != 键[特征值类型] || 原料->编码 != 项.编码
        || 类型->编码 == 物理->编码 || 类型->编码 == 项.编码 || 物理->编码 == 项.编码)
        return 结果码::结构损坏;
    auto 状态 = 交付材料(宿主, 物理->内容, 原料->内容, 候选);
    if (状态 != 结果码::已读取) return 状态;
    if (候选->内容.材料 != 输入.材料) return 结果码::内部不一致;
    return 候选->内容.类型 == 输入.类型 ? 结果码::已读取 : 结果码::非本类;
}

变化组 构造新值组(const 结构键组& 键, const 重构_材料输入& 输入) {
    变化组 组;
    组.前提.emplace_back(集合要求{构造等值项(键, 输入, 等值用途::唯一建立),
        std::vector<稳定码>{}, true});
    组.项.reserve(4);
    组.项.push_back(变化项{新节点{}});
    const 端点 本值{本片位置{0}};
    组.项.push_back(变化项{新字段{本值, 键[类型键], 端点{键[特征值类型]}}});
    组.项.push_back(变化项{新字段{本值, 键[物理键], 直接值{static_cast<std::int64_t>(输入.类型)}}});
    组.项.push_back(变化项{新字段{本值, 键[原料键], 原值(输入)}});
    return 组;
}

bool 核发表映射(const 发布结果& 回, 重构_保存结果& 输出) noexcept {
    std::array<稳定码, 4> 表{};
    bool 合法 = 回.映射.size() == 表.size();
    for (const auto& 项 : 回.映射) {
        if (项.片序 || 项.项序 >= 表.size() || !项.有变化 || 项.编码 == 稳定码{}
            || 表[项.项序] != 稳定码{}) { 合法 = false; continue; }
        for (const auto& 码 : 表) if (项.编码 == 码) 合法 = false;
        表[项.项序] = 项.编码;
    }
    if (表[0] != 稳定码{}) 输出.已发表定位码 = 表[0];
    return 合法;
}

} // namespace

重构_特征值类::重构_特征值类(新_基础数据集& 实例) noexcept : 数据集_(实例) {}

重构_初始化结果 重构_特征值类::初始化(重构_引导方式 方式) noexcept {
    重构_初始化结果 输出;
    就绪_ = false;
    try {
        if (方式 != 重构_引导方式::受控首建 && 方式 != 重构_引导方式::原库重开) {
            输出.状态 = 结果码::输入非法;
            return 输出;
        }
        if (已绑定_) {
            for (std::size_t 位 = 0; 位 < 键_.size(); ++位) {
                auto& 项 = 输出.逐键[位];
                项.宿主 = 键_[位];
                项.自键字段 = 自键字段_[位];
                项.状态 = 键状态::原有;
            }
        } else {
            输出.步骤 = 步骤码::七键查找;
            基础数据::读取请求 请求;
            for (std::size_t 位 = 0; 位 < 键_.size(); ++位)
                请求.项.push_back(查标记(位));
            基础数据::读取结果 读;
            if (!完整取材(数据集_, 请求, 输出, 读)) {
                if (输出.底座->位置 && *输出.底座->位置 < 键_.size())
                    输出.键位 = static_cast<std::size_t>(*输出.底座->位置);
                return 输出;
            }
            for (std::size_t 位 = 0; 位 < 键_.size(); ++位) {
                if (读.逐项[位].empty() && 方式 == 重构_引导方式::受控首建) continue;
                输出.键位 = 位;
                if (!取得身份(读.逐项[位], 位, 输出, 键状态::原有)) return 输出;
            }
        }

        if (!复核结构(数据集_, 输出)) return 输出;
        bool 需要复核 = false;
        for (std::size_t 位 = 0; 位 < 键_.size(); ++位) {
            if (输出.逐键[位].状态 != 键状态::未完成) continue;
            if (!建立单键(数据集_, 位, 输出)) return 输出;
            需要复核 = true;
        }
        if (需要复核 && !复核结构(数据集_, 输出)) return 输出;
        for (std::size_t 位 = 0; 位 < 键_.size(); ++位) {
            键_[位] = 输出.逐键[位].宿主;
            自键字段_[位] = 输出.逐键[位].自键字段;
        }
        已绑定_ = 就绪_ = true;
        输出.键位.reset();
        输出.步骤 = 步骤码::交付;
        输出.状态 = 结果码::就绪;
    } catch (const std::bad_alloc&) {
        输出.状态 = 结果码::资源失败;
    } catch (const std::length_error&) {
        输出.状态 = 结果码::资源失败;
    } catch (...) {
        输出.状态 = 结果码::内部不一致;
    }
    return 输出;
}

void 重构_特征值类::点读(const 基础数据::稳定码& 编码, 重构_特征值回执& 结果,
    std::optional<重构_特征值信息>* 信息) const noexcept {
    using namespace 基础数据;
    try {
        if (!就绪_) { 结果.状态 = 结果码::未初始化; return; }
        if (编码 == 稳定码{}) { 结果.状态 = 结果码::输入非法; return; }
        结果.步骤 = 步骤码::节点定位;
        读取项 项{};
        项.范围 = 按码项{种类::节点, 编码};
        项.附带键.push_back(键_[类型键]);
        if (信息) {
            项.附带键.push_back(键_[物理键]);
            项.附带键.push_back(键_[原料键]);
        }
        读取请求 请求;
        请求.项.push_back(std::move(项));
        读取结果 读;
        if (!完整取材(数据集_, 请求, 结果, 读)) return;
        auto& 组 = 读.逐项.front();
        结果.步骤 = 步骤码::字段核验;
        结果.状态 = 结果码::结构损坏;
        if (组.size() != 1 || !同一节点(组.front(), 编码)) return;
        字段关系* 类型 = nullptr;
        字段关系* 物理 = nullptr;
        字段关系* 原料 = nullptr;
        for (auto& 字段 : 组.front().附带) {
            if (字段.宿主 != 编码 || 字段.编码 == 稳定码{}) return;
            if (字段.键 == 键_[类型键] && !类型) 类型 = &字段;
            else if (信息 && 字段.键 == 键_[物理键] && !物理) 物理 = &字段;
            else if (信息 && 字段.键 == 键_[原料键] && !原料) 原料 = &字段;
            else return;
        }
        if (!类型) return;
        const auto* 目标 = std::get_if<稳定码>(&类型->内容);
        if (!目标 || *目标 == 稳定码{}) return;
        if (*目标 != 键_[特征值类型]) 结果.状态 = 结果码::非本类;
        else if (!信息) 结果.状态 = 结果码::属于;
        else {
            if (!物理 || !原料 || 类型->编码 == 物理->编码
                || 类型->编码 == 原料->编码 || 物理->编码 == 原料->编码) return;
            结果.状态 = 交付材料(编码, 物理->内容, 原料->内容, *信息);
            if (结果.状态 != 结果码::已读取) return;
        }
        结果.步骤 = 步骤码::交付;
    } catch (const std::bad_alloc&) {
        结果.状态 = 结果码::资源失败;
    } catch (const std::length_error&) {
        结果.状态 = 结果码::资源失败;
    } catch (...) {
        结果.状态 = 结果码::内部不一致;
    }
}

重构_类型结果 重构_特征值类::是特征值节点(const 基础数据::稳定码& 节点) const noexcept {
    重构_类型结果 结果;
    点读(节点, 结果, nullptr);
    return 结果;
}

重构_读取结果 重构_特征值类::获取特征值(const 基础数据::稳定码& 节点) const noexcept {
    重构_读取结果 结果;
    点读(节点, 结果, &结果.信息);
    return 结果;
}

重构_读取结果 重构_特征值类::查询特征值(const 重构_材料输入& 输入) const noexcept {
    using namespace 基础数据;
    重构_读取结果 输出;
    输出.步骤 = 步骤码::验输入;
    if (!就绪_) { 输出.状态 = 结果码::未初始化; return 输出; }
    输出.状态 = 核普通材料(输入);
    if (输出.状态 != 结果码::就绪) return 输出;
    try {
        输出.步骤 = 步骤码::同值查询;
        读取请求 请求;
        请求.项.push_back(构造等值项(键_, 输入, 等值用途::查询));
        读取结果 读;
        if (!完整取材(数据集_, 请求, 输出, 读)) return 输出;
        输出.步骤 = 步骤码::核候选;
        std::optional<重构_特征值信息> 唯一;
        bool 重复 = false;
        for (auto& 项 : 读.逐项.front()) {
            std::optional<重构_特征值信息> 候选;
            auto 状态 = 核候选(项, 键_, 自键字段_[原料键], 输入, 候选);
            if (状态 == 结果码::非本类) continue;
            if (状态 != 结果码::已读取) { 输出.状态 = 状态; return 输出; }
            if (唯一) 重复 = true;
            else 唯一 = std::move(候选);
        }
        if (重复) { 输出.状态 = 结果码::重复候选; return 输出; }
        输出.信息 = std::move(唯一);
        输出.状态 = 输出.信息 ? 结果码::已读取 : 结果码::未找到;
        输出.步骤 = 步骤码::交付;
    } catch (const std::bad_alloc&) {
        输出.状态 = 结果码::资源失败;
    } catch (const std::length_error&) {
        输出.状态 = 结果码::资源失败;
    } catch (...) {
        输出.状态 = 结果码::内部不一致;
    }
    return 输出;
}

重构_保存结果 重构_特征值类::保存或取得特征值(const 重构_材料输入& 输入) noexcept {
    using namespace 基础数据;
    重构_保存结果 输出;
    // 返回真只表示完整查空。缺键等底座错误也可映射到未找到，绝不能据此发布。
    auto 查空 = [&](bool 竞争) {
        auto 查 = 查询特征值(输入);
        输出.底座 = std::move(查.底座);
        输出.步骤 = 竞争 ? 步骤码::竞争复读 : 查.步骤;
        输出.状态 = 查.状态;
        if (查.状态 == 结果码::已读取 && 查.信息) {
            输出.节点 = 查.信息->节点;
            输出.状态 = 结果码::复用;
            输出.步骤 = 步骤码::交付;
        }
        return 查.状态 == 结果码::未找到 && 查.步骤 == 步骤码::交付
            && 输出.底座 && 输出.底座->结果状态 == 结论::完整已读;
    };
    auto 失败 = [&](结果码 原因) {
        if (输出.发表情况 == 确定性::未定) 输出.状态 = 结果码::发布未定;
        else if (输出.发表情况 == 确定性::已发表) {
            输出.读回失败原因 = 原因;
            输出.状态 = 结果码::已发表读回失败;
        } else 输出.状态 = 原因;
    };
    try {
        if (!查空(false)) return 输出;
        输出.步骤 = 步骤码::建立原值;
        auto& 回 = 输出.发表.emplace(数据集_.发布(发布请求{构造新值组(键_, 输入)}));
        const bool 未定 = 回.发表情况 == 确定性::未定 || 回.结果状态 == 结论::提交未定;
        输出.发表情况 = 未定 ? 确定性::未定 : 回.发表情况;
        输出.保存情况 = 未定 ? 保存结论::尚未确认 : 回.保存情况;
        const bool 已发 = 输出.发表情况 == 确定性::已发表;
        const bool 映射完整 = 已发 && 核发表映射(回, 输出);
        auto& 最近 = 输出.底座.emplace();
        最近.结果状态 = 回.结果状态;
        最近.失败阶段 = 回.失败阶段;
        最近.位置 = 回.位置;
        最近.诊断 = 回.诊断;
        if (未定) { 输出.状态 = 结果码::发布未定; return 输出; }
        if (!已发) {
            auto 原因 = 转换失败(回.结果状态);
            输出.状态 = 原因;
            if (回.发表情况 == 确定性::未发表 && (回.结果状态 == 结论::必要前提变化
                || 回.结果状态 == 结论::并发冲突 || 回.结果状态 == 结论::重复或基数冲突)) {
                if (查空(true)) 输出.状态 = 原因;
            }
            return 输出;
        }
        if (!映射完整 || 回.结果状态 != 结论::已发表) {
            失败(回.结果状态 == 结论::保存故障 ? 结果码::保存故障 : 结果码::内部不一致);
            return 输出;
        }
        输出.步骤 = 步骤码::按码读回;
        auto 读 = 获取特征值(*输出.已发表定位码);
        输出.底座 = std::move(读.底座);
        if (读.状态 != 结果码::已读取) 失败(读.状态);
        else if (!读.信息 || 读.信息->内容.类型 != 输入.类型 || 读.信息->内容.材料 != 输入.材料)
            失败(结果码::内部不一致);
        else {
            输出.节点 = 输出.已发表定位码;
            输出.状态 = 结果码::新建;
            输出.步骤 = 步骤码::交付;
        }
    } catch (const std::bad_alloc&) {
        失败(结果码::资源失败);
    } catch (const std::length_error&) {
        失败(结果码::资源失败);
    } catch (...) {
        失败(结果码::内部不一致);
    }
    return 输出;
}

} // namespace 海中鱼巣
