#pragma once
#include "../领域/前置语言输入.数据.h"
#include <stop_token>

namespace 海中鱼巣 {
struct 新学习交接上下文;
struct 新任务来话模式结果;

// 文件词段没有网页父任务。以原读取动作和已复核的词出现为独立来源。
新前置语言读取状态 交付文件首次名称(const 新来话模式段&,const 新来话名称读据&,新学习交接上下文*,std::stop_token);
// 只消费管理方已释放、仍为原消息待收的回执。资源不足时调用方保留同一份回执。
新前置语言读取状态 交付来话首次名称(const 新任务来话模式结果&,新学习交接上下文*,std::stop_token);
} // namespace 海中鱼巣
