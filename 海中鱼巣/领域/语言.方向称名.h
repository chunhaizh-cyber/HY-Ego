#pragma once

#include "新_语言类.h"
#include <array>

namespace 海中鱼巣 {
std::optional<std::array<std::string, 2>> 取方向称名模板角色(
    const 新语言结构概念定义&, 稳定编码 挂接类型);

新表达组织知识定义 名称取材(const 新语言结构概念定义&);
新语言结构概念定义 首次名称结构(稳定编码,bool);
新语言结构概念定义 概念所指结构(稳定编码,std::size_t);
std::optional<稳定编码> 解读所指成分(std::string_view,const 新语境义项读据&,稳定编码,
    const 新_词类&,std::vector<基础联合节点快照>&,bool& 漂移,bool& 多义);
bool 核名称问项映射(const 正式表达需求&,const 新关系实例树&,std::span<const 新提问单选绑定>);
bool 核名称填项原问(const 新关系实例树&,const 正式表达需求&);
std::optional<稳定编码> 读取同义答复概念(const 新关系实例树&,const 正式表达需求&);
新语言结构概念定义 方向选择结构(稳定编码 方向类型);
新表达组织知识定义 方向询问组织定义(稳定编码 方向类型);
std::vector<新提问单选绑定> 取名称选择项(const 新关系实例树&,const 正式表达需求&);
std::vector<新提问单选绑定> 取方向原问选项(const 新关系实例树&, const 正式表达需求&);

struct 新方向比较例证 final {
    std::array<std::int64_t,2> 子项;
    std::array<稳定编码,2> 模式, 主体;
    std::array<新含义原文范围,2> 子句;
    稳定编码 类型, 单位, 关系;
    std::array<std::int64_t,2> 值;
};

struct 新方向称名端 final {
    稳定编码 模式, 挂接类型;
    新绑定指称 名称, 比较;
    std::array<新含义原文范围, 2> 范围;
    新含义原文范围 全文;
    std::optional<新方向比较例证> 例证;
    // 只记录说话者明示的词义。例证的数值之差不能填入此项。
    std::optional<新类型化表达值> 明示方向;
};

// 只认结构。原文和知识身份由语言所有者另行核验。
std::optional<新方向称名端> 解码方向称名(const 新接收统一含义&);

enum class 方向称名取材状态 { 已读取, 未命中, 多义, 前提变化, 资源失败 };
struct 方向称名取材结果 final {
    方向称名取材状态 状态;
    新绑定指称 指称;
    std::vector<基础联合节点快照> 保护;
    稳定编码 比较类型{}; // 仅比较槽有值，与比较概念在同次读取中取得。
};

方向称名取材结果 读取方向称名指称(bool 名称槽, 稳定编码 语种, const std::string& 词面,
    const 新_词类&, const 概念_存在类&, const 概念_名称关系类&,
    const 新_特征类&, const 新_自然语言世界树类&);
}
