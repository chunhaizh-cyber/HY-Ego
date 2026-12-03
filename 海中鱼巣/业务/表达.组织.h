#pragma once
#include "正式表达需求.h"
#include "../领域/新_语言类.h"
namespace 海中鱼巣 {
class 概念_存在类; class 概念_特征类; class 新_存在类; class 新_特征类;

// 只读；成文参数完全不参与组织条件、取材和模板绑定。工程故障向调用者上送。
新表达结构组织结果 组织具体表达结构(const 正式表达需求&,const 新_语言类&,
    const 正式信息参数读取接口&,const 概念_存在类&,const 概念_特征类&);
void 登记关系补问组织知识(新_语言类&,稳定编码 字段,稳定编码 关系);
新表达结构组织结果 组织具体表达结构(const 正式表达需求&,const 新_语言类&,
    const 正式信息参数读取结果&,const 正式信息参数读取结果&,
    const 概念_特征类&,const 新_存在类&,const 新_特征类&);
struct 新场景期望值成文 final {
    稳定编码 所用组织知识;
    新语言含义网 含义网;
    std::string 正文;
};
std::optional<新场景期望值成文> 组织场景期望值询问(const 正式表达需求&,新_语言类&);
} // namespace 海中鱼巣
