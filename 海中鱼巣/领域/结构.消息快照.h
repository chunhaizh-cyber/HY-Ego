#pragma once
#include "结构.定键取证.h"
namespace 海中鱼巣 {
enum class 重构_非标量来源;
enum class 重构_消息变更 { 入尾, 领取, 接收, 完整写出 };
struct 重构_消息快照 {
    基础数据::稳定码 身份{}, 类型{};
    // 仅结构读据。历史按完整码规范序交付，队列保持原位次。
    std::vector<基础数据::稳定码> 成员;
};
struct 重构_消息快照结果 : 重构_结构回执 { std::optional<重构_消息快照> 信息; };
struct 重构_消息组结果 : 重构_结构回执 { std::optional<基础数据::端点> 后值; };
}
