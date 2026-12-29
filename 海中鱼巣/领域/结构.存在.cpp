#include "结构.存在.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*, 3> 标记{类型标记, "HY-Ego/1140/存在节点类型/v1", "HY-Ego/1140/实例特征字段/v1"};
}

bool 重构_存在类::可用() const noexcept {
    return 就绪_ && 概念_.就绪_ && 概念_.类型键_ == 键_[0] && &库_ == &概念_.库_;
}

答 重构_存在类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (&库_ != &概念_.库_) { 回.状态 = 判::输入非法; return; }
        if (!概念_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!初始化键(库_, 方式, 标记, 键_, 回)) return;
        if (概念_.类型键_ != 键_[0]) { 失败(回, 判::前提变化); return; }
        就绪_ = true;
    });
}

bool 重构_存在类::同组建立(变化组& 组, 本片位置 本, 答& 回) const {
    if (!可用()) { 回.状态 = 判::未初始化; return false; }
    读取请求 求;
    for (auto 文 : 标记) 求.项.push_back(标记项(文));
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    for (std::size_t i = 0; i < 键_.size(); ++i)
        if (!正确标记(读.逐项[i], 标记[i], 键_[i], 回)) return false;
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
    return 概念_.签发(组, 本, 回);
}

void 重构_存在类::取证(读取请求& 求, const 稳定码& 点, bool 已取根) const {
    求.项.push_back(读取项{宿主字段项{点, 键_[0]}});
    求.项.push_back(读取项{宿主字段项{点, 键_[2]}});
    if (已取根) 概念_.取同根引用(求, 点);
    else 概念_.取证(求, 点);
}

bool 重构_存在类::核验(const 读取结果& 读, std::size_t 起, const 稳定码& 点,
    重构_零特征身份& 结果, 答& 回, bool 已核根) const {
    if (!核引用(读.逐项.at(起), 点, 键_[0], 键_[1], 回)) return false;
    if (!读.逐项.at(起+1).empty()) { 回.状态 = 判::范围未开放; return false; }
    if (!(已核根 ? 概念_.核同根引用(读, 起+2, 点, 回) : 概念_.核验(读, 起+2, 点, 回))) return false;
    结果 = {{点}, 概念_.根_};
    return true;
}

重构_零特征结果 重构_存在类::核零特征身份(const 重构_存在身份& 身份) const noexcept {
    return 受理<重构_零特征结果>([&](重构_零特征结果& 回) {
        if (!可用()) { 回.状态 = 判::未初始化; return; }
        if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        回.步骤 = 步::核验;
        读取请求 求;
        取证(求, 身份.编码);
        读取结果 读;
        重构_零特征身份 实{};
        if (!取(库_, 求, 读, 回) || !核验(读, 0, 身份.编码, 实, 回)) return;
        回.信息 = 实;
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣
