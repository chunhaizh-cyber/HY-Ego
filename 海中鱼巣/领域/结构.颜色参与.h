#pragma once
#include "结构.变化参与.h"

namespace 海中鱼巣 {
struct 重构_颜色参与 final : 重构_变化参与 {
    std::optional<重构_颜色材料身份> 输入;
    重构_颜色变化 旧{};
    std::vector<重构_颜色材料身份> 新域{};
    端 特征{}, 准确{};
    码 所属键{}, 所属字段{}, 整体{};
    重构_二值域据* 域据{};
};
} // namespace 海中鱼巣
