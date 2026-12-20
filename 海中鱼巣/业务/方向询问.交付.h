#pragma once
#include "../领域/字段询问.数据.h"
#include "../核心/基础数据集.h"

namespace 海中鱼巣 {
class 新_任务类;
class 新_世界树类;
class 新_外设世界树类;
class 新_语言类;
struct 新外设对话框来源;

// 只读已发表 E 的原事项，不能作为执行许可或创建 E 的入口。
基础节点组追加状态 核方向交付来源(稳定编码 E,const 正式表达需求&,
    const 新外设对话框来源&,const 新_任务类&,const 新_世界树类&,
    const 新_外设世界树类&,const 新_语言类&);
}
