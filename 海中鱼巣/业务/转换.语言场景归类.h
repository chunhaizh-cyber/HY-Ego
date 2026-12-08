#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "解释.基础语言.h"

namespace 海中鱼巣 {

class 新_自然语言世界树类;

enum class 语言场景归类角色 : std::uint8_t { 主体 = 1, 归类概念 = 2 };

struct 语言场景归类出现 final {
    std::int64_t 局部出现编号;
    语言场景归类角色 角色;
    解释原文范围 原文范围;
    稳定编码 词条节点, 名称关系节点, 概念节点;
};

struct 语言场景归类含义 final {
    稳定编码 场景节点, 主体实例节点, 主体来源概念节点;
    稳定编码 归类概念节点, 所用知识节点;
    新语言知识作用域 作用域;
    std::string 固定原文;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::vector<语言场景归类出现> 出现组;
};

struct 语言场景归类候选 final {
    稳定编码 主体概念节点, 归类概念节点, 所用知识节点;
    std::vector<语言场景归类出现> 出现组;
};

} // namespace 海中鱼巣
