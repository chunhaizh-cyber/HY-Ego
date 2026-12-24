#pragma once
#include "../领域/新_语言类.h"

namespace 海中鱼巣 {
class 概念_名称关系类;
class 概念_特征类;
class 新_特征值类;

class 来话词出现 final {
public:
    // 只确认已登记的内容词。空凭据保留原待决解释，不表示没有词义。
    static 新前置语言读取状态 确认(const 新语言前置来源信息&, const 新语言表达模式信息&,
        const 新语言结构概念定义&, const 新关系实例树&, std::span<const 接收语言已解释角色>,
        const 新_词类&, std::stop_token, std::optional<新接收词序凭据>&, std::vector<基础联合节点快照>&);

    static std::optional<新接收词序凭据> 确认部分(const 新语言前置来源信息&,
        const 新语言表达模式信息&,const 新语言结构概念定义&,const 新_词类&,
        const 接收语言已解释角色&,稳定编码,std::vector<基础联合节点快照>&,std::stop_token);
    static 新来话模式段结果 复核(const 新来话模式段&, const 新_语言类&, const 新_词类&, const 概念_存在类&,
        const 概念_特征类&, const 概念_名称关系类&, const 新_特征类&, const 新_特征值类&, std::stop_token);
};
} // namespace 海中鱼巣
