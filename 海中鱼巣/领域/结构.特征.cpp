#include "结构.特征.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*, 4> 标记{类型标记, "HY-Ego/4110/实例特征节点类型/v1",
    "HY-Ego/4110/所属特征概念字段/v1", "HY-Ego/4110/当前值字段/v1"};
}

namespace 特征结构内部 {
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

bool 提取准确值(const std::vector<命中>& 组, const 稳定码& 点, const 稳定码& 键,
    std::optional<重构_准确值载体>& 值, 答& 回) {
    值.reset();
    if (组.empty()) return true;
    const auto* 字 = 单字段(组, 点, 键, 回);
    if (!字) return false;
    if (auto* 码 = std::get_if<稳定码>(&字->内容)) {
        if (*码 != 稳定码{}) { 值.emplace(*码); return true; }
    } else if (auto* 直 = std::get_if<直接值>(&字->内容)) {
        if (auto* 数 = std::get_if<std::int64_t>(直)) { 值.emplace(*数); return true; }
    }
    回.状态 = 判::损坏;
    return false;
}
} // namespace 特征结构内部

答 重构_特征类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    return 受理<答>([&](答& 回) { 就绪_ = 初始化键(库_, 方式, 标记, 键_, 回); });
}

重构_当前结果 重构_特征类::读取当前投影(重构_特征身份 身份) const noexcept {
    using namespace 特征结构内部;
    return 受理<重构_当前结果>([&](重构_当前结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        const auto& 点 = 身份.编码;
        if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项 = {读取项{按码项{种类::节点, 点}}, 读取项{宿主字段项{点, 键_[0]}},
            读取项{邻接项{点, 方向::入向, 边类::父子}}, 读取项{宿主字段项{点, 键_[2]}},
            读取项{宿主字段项{点, 键_[3]}}};
        读取结果 读;
        if (!取(库_, 求, 读, 回)) return;
        回.步骤 = 步::核验;
        if (!核类型(读, 点, 键_[0], 键_[1], 回)) return;
        const auto& 组 = 读.逐项[2];
        if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return; }
        auto* 边 = 组[0].全项 ? std::get_if<外部关系>(&*组[0].全项) : nullptr;
        if (!边 || 边->类型 != 边类::父子 || 边->角色 != 持有角色 || 边->目标 != 点
            || 边->源 == 点 || 边->源 == 稳定码{} || 边->编码 == 稳定码{} || 边->编码 != 组[0].编码) {
            回.状态 = 判::损坏;
            return;
        }
        auto* 字 = 单字段(读.逐项[3], 点, 键_[2], 回);
        if (!字) return;
        auto* 类 = std::get_if<稳定码>(&字->内容);
        if (!类 || *类 == 稳定码{} || *类 == 点) { 回.状态 = 判::损坏; return; }
        重构_当前投影 实{身份, 边->源, 边->编码, *类, {}};
        if (!提取准确值(读.逐项[4], 点, 键_[3], 实.当前值, 回)) return;
        回.信息 = 实;
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣
