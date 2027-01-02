#pragma once

#include <stop_token>
#include <cstdint>
#include <optional>
#include <vector>

#include "../核心/基础数据集.h"
#include "新_场景类.h"
#include "语言分界.数据.h"
#include "词条.数据.h"

namespace 海中鱼巣 {

class 概念_特征类;
class 概念_存在类;
class 概念_名称关系类;
class 新_词类;
class 新_语言类;
class 新_特征值类;
class 概念_二次特征类;
struct 二次特征定义保护结果;
struct 新语言场景方向实例读取;
struct 新接收语言解释信息;

// 自然语言世界树与现实世界树并列。它只组织彼此不保证关联的语言场景，
// 不保存概念副本，也不把语言场景自动解释为现实场景。
extern 基础数据::稳定码 自然语言世界树根节点;

struct 新自然语言场景信息 final {
    基础数据::稳定码 节点;
    friend bool operator==(const 新自然语言场景信息&,
        const 新自然语言场景信息&) = default;
};

enum class 新自然语言世界初始化状态 : std::uint8_t {
    未装配 = 0,
    已完成 = 1,
    无变化 = 2,
    结构不一致 = 3,
    资源失败 = 4
};

struct 新自然语言世界初始化结果 final {
    新自然语言世界初始化状态 状态 =
        新自然语言世界初始化状态::结构不一致;
    std::optional<基础数据::稳定码> 根节点;

    bool 成功() const noexcept;
};

enum class 新自然语言场景操作状态 : std::uint8_t {
    已建立 = 1,
    未初始化 = 2,
    入口拒绝 = 3,
    结构不一致 = 4,
    资源失败 = 5
};

struct 新自然语言场景建立结果 final {
    新自然语言场景操作状态 状态 =
        新自然语言场景操作状态::入口拒绝;
    std::optional<基础数据::稳定码> 场景节点;
};

enum class 新自然语言概念实例种类 : std::uint8_t {
    存在概念 = 1,
    特征概念 = 2
};

struct 新自然语言概念实例信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 所属场景节点;
    基础数据::稳定码 概念节点;
    新自然语言概念实例种类 种类 =
        新自然语言概念实例种类::存在概念;
    friend bool operator==(const 新自然语言概念实例信息&,
        const 新自然语言概念实例信息&) = default;
};

enum class 新自然语言概念实例操作状态 : std::uint8_t {
    已建立 = 1,
    未初始化 = 2,
    场景不存在 = 3,
    概念不存在 = 4,
    结构不一致 = 5,
    资源失败 = 6
};

struct 新自然语言概念实例建立结果 final {
    新自然语言概念实例操作状态 状态 =
        新自然语言概念实例操作状态::概念不存在;
    std::optional<新自然语言概念实例信息> 实例;

    bool 成功() const noexcept;
};

enum class 新自然语言场景结构比较状态 : std::uint8_t {
    已完成 = 1,
    未初始化 = 2,
    场景不存在 = 3,
    结构不一致 = 4,
    资源失败 = 5,
    复制内容未支持 = 6,
    前提已变化 = 7
};
struct 新自然语言场景复制信息 final {
    新场景信息 场景;
    std::vector<新自然语言概念实例信息> 概念实例组;
    std::vector<基础数据::稳定码> 普通成员存在组;
};
struct 新自然语言场景复制结果 final {
    新自然语言场景结构比较状态 状态=新自然语言场景结构比较状态::场景不存在;
    std::optional<新自然语言场景复制信息> 信息;
    std::vector<基础联合节点快照> 完整保护;
};

struct 新自然语言词条场景记录结果 final {
    新自然语言场景结构比较状态 状态 = 新自然语言场景结构比较状态::未初始化;
    std::optional<新词条场景记录读取结果> 信息;
};

struct 新自然语言场景结构比较结果 final {
    新自然语言场景结构比较状态 状态 =
        新自然语言场景结构比较状态::场景不存在;
    // 0表示两个场景的概念实例及重复次数完全一致；正数表示差异。
    // 不能完成比较时不返回数值，调用方不得把结构错误解释为语义差异。
    std::optional<std::int64_t> 差异;
};

class 新_自然语言世界树类;

} // namespace 海中鱼巣
