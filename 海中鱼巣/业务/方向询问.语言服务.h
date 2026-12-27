#pragma once
#include "../领域/新_语言类.h"
#include <functional>

namespace 海中鱼巣 {
class 新_词类;
class 概念_名称关系类;
class 概念_存在类;
class 概念_特征类;
class 新_特征类;
class 新_自然语言世界树类;

void 登记方向询问模式(新_语言类&,新_词类&,稳定编码 语种,稳定编码 方向类型);

void 登记概念选择模式(新_语言类&,新_词类&,稳定编码,稳定编码,const std::vector<std::vector<std::string>>&);

struct 正式选择模式 final {
    新语言表达模式信息 文面;
    新语言结构概念定义 结构;
};

struct 方向询问读口 final {
    const 新_语言类& 语言;
    const 新_词类& 词;
    const 概念_名称关系类& 名称;
    const 概念_存在类& 存在概念;
    const 概念_特征类& 特征概念;
    const 新_特征类& 特征;
    const 新_自然语言世界树类& 世界;
    std::function<std::vector<新语言表达模式信息>(const 新语言结构概念定义&,
        std::vector<基础联合节点快照>&,bool&)> 读选择模式;
    std::function<std::vector<正式选择模式>(std::vector<基础联合节点快照>&,bool&)> 读填项模式;
};

新字段询问文字结果 方向询问成文(const 正式表达需求&,新表达结构组织结果,const 方向询问读口&);
}
