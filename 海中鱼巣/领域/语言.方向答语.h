#pragma once

#include "新_语言类.h"

namespace 海中鱼巣 {
struct 新名称方向答据 final {
    新提问回答 回答;
    稳定编码 输出{};
    std::int64_t 方向{};
    std::optional<稳定编码> 同义概念;
    std::optional<新状态强时间> 窗口收件时间;
    基础只读预期 消息保护;
    稳定编码 说明含义{};
};

// 只有已完成才交付答据。语言联合保护与交互只读保护须随正式提交一起核对。
新接收指代调用结果<新名称方向答据> 读取名称方向答据(
    const 新_语言类&,稳定编码 E,const 正式表达需求& 预期,std::stop_token);
namespace 方向答语内部 {
bool 完整说明(const 新关系实例树&);
基础节点组追加状态 抽取说明句式(const 新_语言类&,const 新_词类&,稳定编码 语种,
    const 新关系实例树&,const std::string& 原话,const std::string& 说明,
    新语言表达模式信息&,std::vector<基础联合节点快照>&,std::stop_token,
    std::vector<新语言语法规则定义>* 派生语序=nullptr);
新接收指代调用状态 核答复来源(const 新_语言类&,const 正式表达需求&,
    新名称方向答据&,std::vector<基础联合节点快照>& 原含义保护,std::stop_token);
}

新语言结构概念定义 方向答语结构(稳定编码 方向类型,std::int64_t 值);
bool 方向答网核同(const 正式表达需求&,const 新关系实例树& 原问,
    const 新提问单选绑定&,const 新关系实例树& 答网);
}
