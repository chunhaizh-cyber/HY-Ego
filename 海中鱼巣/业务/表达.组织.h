#pragma once
#include "正式表达需求.h"
#include "../领域/新_语言类.h"
namespace 海中鱼巣 {
class 概念_存在类; class 概念_特征类; class 新_存在类; class 新_特征类;

using 组织角色绑定 = std::map<新组织绑定角色,新绑定指称>;
using 组织步骤绑定 = std::map<std::int64_t,新绑定指称>;
using 组织原文绑定 = std::map<std::string,新原始语言材料引用>;
std::optional<新语言含义网> 实例化表达含义网(const 新语言含义网&,
    const 组织角色绑定&, const 组织步骤绑定&,
    const std::optional<新特征值谓项::关系签名>& = std::nullopt,
    const 组织原文绑定& = {});

// 只读；成文参数完全不参与组织条件、取材和模板绑定。工程故障向调用者上送。
新表达结构组织结果 组织具体表达结构(const 正式表达需求&,const 新_语言类&,
    const 正式信息参数读取接口&,const 概念_存在类&,const 概念_特征类&);
struct 新认知表达组织信息 final {
    新语言含义网 含义网;
    稳定编码 接收消息, 认知依据, 语言;
    std::string 固定原文;
};

// 显式组织自我对同一已理解来话的表述；无正式结果时保持未决。
新语言分界调用结果<新认知表达组织信息> 组织实际认知表达(
    稳定编码 自我, const 新接收认知来源键&, const std::optional<新原始语言材料引用>&,
    const 新_语言类&, const 新_自然语言世界树类&, const 新语言分界消息读取接口&,
    const 新_特征值类&);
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
