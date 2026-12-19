#pragma once
#include "../领域/前置语言输入.数据.h"
#include <stop_token>

namespace 海中鱼巣 {
struct 新学习交接上下文;
struct 新任务来话模式结果;

// 只消费管理方已释放、仍为原消息待收的回执。资源不足时调用方保留同一份回执。
新前置语言读取状态 交付来话首次名称(const 新任务来话模式结果&,新学习交接上下文*,std::stop_token);
} // namespace 海中鱼巣
