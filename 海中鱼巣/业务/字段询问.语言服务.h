#pragma once

#include "../领域/本能字段询问.运行接口.h"
#include "正式表达需求.h"
#include "../领域/新_语言类.h"

namespace 海中鱼巣 {
class 新_语言类;
class 新_词类;
class 概念_名称关系类;
class 概念_存在类;
class 概念_特征类;
class 新_存在类;
class 新_特征类;
class 新_自然语言世界树类;
class 新_需求类;
class 新_外设世界树类;

void 登记枚举字段询问表达模式(新_语言类&,新_词类&,稳定编码 语言);
// 只读投影与统一语言组合；不写需求、不选择待问字段、不入列、不发送。
class 字段询问语言服务 final : public 新字段询问语言接口 {
public:
    // 初始化期登记方向询问的参数知识。构造后只持有只读引用。
    字段询问语言服务(新_语言类&,新_词类&,
        概念_名称关系类&,概念_存在类&,const 概念_特征类&,
        const 新_存在类&,const 新_自然语言世界树类&,const 新_特征类&,
        const 新_需求类* 需求=nullptr,const 新_外设世界树类* 外设=nullptr) noexcept;
    新表达结构组织结果 组织字段询问(const 新正式字段询问目标&,
        const 正式信息参数读取结果&,const 正式信息参数读取结果&) const override;
    新字段询问文字结果 生成名称方向询问(const 正式表达需求&) const override;
    新表达结构组织结果 组织名称方向询问(const 正式表达需求&) const;
    新表达结构组织结果 组织枚举字段询问(
        const 新正式字段询问目标&,const 正式信息参数读取接口&) const override;
    新字段询问文字结果 生成服务结果陈述(稳定编码,const 正式表达需求&,
        std::span<const 基础联合节点快照>) const override;
    新字段询问文字结果 生成服务需求开放询问(const 正式表达需求&) const override;
    新字段询问文字结果 生成双栏原问(const 正式表达需求& 请求) const override;
    新字段询问文字结果 生成已组织字段询问(
        const 新正式字段询问目标&,const 新表达结构组织结果&,const 正式信息参数读取接口&) const override;
    新字段询问文字结果 生成候选话语(
        const 正式表达需求&,const 正式信息参数读取接口&) const;
    新字段询问文字结果 生成字段询问(
        const 新正式字段询问目标&,const 正式信息参数读取接口&) const override;
private:
    新字段询问文字结果 生成需求原问(const 正式表达需求&) const;
    const 新_语言类& 语言_;
    const 新_词类& 词_;
    const 概念_名称关系类& 名称_;
    const 概念_存在类& 存在概念_;
    const 概念_特征类& 特征概念_;
    const 新_存在类& 存在_;
    const 新_自然语言世界树类& 语言世界_;
    const 新_特征类& 特征_;
    const 新_需求类* 需求_;
    const 新_外设世界树类* 外设_;
};
} // namespace 海中鱼巣
