#pragma once
#include "自我.独立学习交接.h"

namespace 海中鱼巣 {
void 读取材料任务关联(新学习取材结果&);
std::optional<新自我消息处理状态> 推进材料承接(新学习来源交接&,
    新_自我工作线程类&, 新_任务管理线程类&, std::stop_token);
bool 收回材料承接(新学习来源交接&, 新_自我工作线程类&);
} // namespace 海中鱼巣
