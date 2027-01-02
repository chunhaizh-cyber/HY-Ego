#pragma once

#include "../适配/词典.离线数据源.h"
#include "../领域/新_语言类.h"
#include "../领域/词典语言.数据.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace 海中鱼巣 {

// 本次查阅共用的正式模式。被释主体由本层词头与义项提供，不向文面插入主体。
struct 词典归类模式 final {
    新语言表达模式信息 模式;
    std::string 上位角色;
    std::optional<std::string> 修饰角色;
};

// 空 optional 表示读据变化，需要续接。成功的空列表表示暂无适用句式。
std::optional<std::vector<词典归类模式>> 读取词典归类模式(
    const 新_语言类&, const 新_词类&, 基础数据::稳定码 释义语言);

enum class 词典释义解读状态 : std::uint8_t {
    已解读 = 1,       // 正式句式确定同一上位中心
    缺规则,           // 无结构匹配（含另行裁决句型、字词说明、词性不适用），保留原文材料
    辅助表未配置,     // 词头表／繁简字表／词性表未就绪，读释义不可用（工程配置，不是未知词义）
    输入不合法        // 释义原文不是合法 UTF-8 或为空
};

// 释义中的一个切分词段；标量位置同时是原文与规范化文本的位置（繁简逐标量对应）。
struct 词典释义词段 final {
    std::size_t 起始标量 = 0, 结束标量 = 0;
    std::string 规范化词面;
    bool 是词头 = false;
    bool 可作正文取材 = false; // 保留标注和标点的原词段，仅限制递归依赖的选择
};

struct 词典释义解读结果 final {
    词典释义解读状态 状态 = 词典释义解读状态::输入不合法;
    std::string 释义原文;       // 本行原文（未去句末“。”）
    std::string 规范化释义;     // 去句末“。”后的繁简规范化文本
    std::vector<词典释义词段> 词段组; // 以词典词头表正向最长匹配的切分（7250 §3.4第3项）
    std::optional<std::int64_t> 结构;
    std::optional<词典释义词段> 中心词;             // N
    std::optional<std::size_t> 修饰起始标量, 修饰结束标量; // M（未解析原文材料），无修饰时为空
    std::string 诊断;
};

// 读单行释义；被释词面X用于排除“N与X相同”的自指释义。
词典释义解读结果 解读词典释义行(const 离线词典数据源&, std::string_view 被释词面,
    std::string_view 释义行, const std::optional<std::string>& 记录词性,
    std::span<const 词典归类模式> 模式组);

} // namespace 海中鱼巣
