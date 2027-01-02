#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../核心/新_基础数据集.数据.h"

namespace 海中鱼巣 {

enum class 新词典语言理解状态 : std::uint8_t { 已识别结构 = 1, 缺规则 };
// 归类结构 1–3 保留给历史释义。新行按关系实例树的语义关系记录，文面模式可独立增补。
inline constexpr std::int64_t 词典上下位结构 = 4;
enum class 新词典词段依据 : std::uint8_t { 同批词头表 = 1, 单标量回退 };

struct 新词典语言词段 final {
    std::int64_t 起始标量 = 0, 结束标量 = 0;
    std::string 规范化词面;
    新词典词段依据 依据 = 新词典词段依据::单标量回退;
    friend bool operator==(const 新词典语言词段&, const 新词典语言词段&) = default;
};

struct 新词典归类材料定义 final {
    基础数据::稳定码 材料Q, 义项I, 来源场景, 说话者, 释义语言, 词条X;
    std::int64_t 原行号 = 0, 原文起始标量 = 0, 原文结束标量 = 0;
    std::string 释义原文, 规范化释义;
    新词典语言理解状态 状态 = 新词典语言理解状态::缺规则;
    std::optional<std::int64_t> 结构编号;
    std::vector<新词典语言词段> 词段组;
    std::optional<新词典语言词段> 中心词;
    std::optional<std::int64_t> 修饰起始标量, 修饰结束标量;
    std::optional<基础数据::稳定码> 词条N;
    std::string 诊断;
    std::string 记录键,义项键,原词性;
    std::uint64_t 义项消息{};
    friend bool operator==(const 新词典归类材料定义&, const 新词典归类材料定义&) = default;
};

enum class 新词典归类概念状态 : std::uint8_t {
    未解析 = 1, 缺规则, 中心词未取得, 中心词待归类,
    多义待解, 已明确, 不适用归类
};

struct 新词典归类概念解读 final {
    新词典归类概念状态 状态 = 新词典归类概念状态::未解析;
    std::optional<基础数据::稳定码> 依据词条N;
    std::vector<基础数据::稳定码> 候选概念组;
    std::optional<基础数据::稳定码> 采用概念;
    friend bool operator==(const 新词典归类概念解读&,
        const 新词典归类概念解读&) = default;
};

struct 新词典归类材料信息 final {
    基础数据::稳定码 节点;
    新词典归类材料定义 定义;
    新词典归类概念解读 概念解读;
};

struct 新词典语言材料组定义 final {
    基础数据::稳定码 来源场景;
    std::vector<基础数据::稳定码> 已处理行组;
    friend bool operator==(const 新词典语言材料组定义&, const 新词典语言材料组定义&) = default;
};

struct 新词典语言材料组信息 final {
    基础数据::稳定码 节点, 材料Q, 来源场景;
    std::vector<新词典归类材料信息> 行组;
};

// 父为根义项 I 或上层来源。外设消息和记录保留普通编号，不作跨世界强引用。
struct 新词典递归来源 final {
    基础数据::稳定码 主动作, 材料Q, 父, 语言;
    std::uint64_t 父消息 = 0;
    std::int64_t 行号 = 0, 行起点 = 0;
    新词典语言词段 词段;
    std::string 语种;
    friend bool operator==(const 新词典递归来源&, const 新词典递归来源&) = default;
};

struct 新词典内层解读 final {
    std::int64_t 行号 = 0;
    std::optional<std::int64_t> 结构;
    std::optional<新词典语言词段> 中心词;
    新词典归类概念解读 解读;
    std::optional<std::int64_t> 修饰起点,修饰终点;
    friend bool operator==(const 新词典内层解读&, const 新词典内层解读&) = default;
};

struct 新词典释义依据 final {
    std::uint64_t 消息 = 0;
    std::string 释义, 例句原文, 例句汉译;
    std::vector<新词典内层解读> 行组;
    std::string 记录键,义项键,原词性;
    friend bool operator==(const 新词典释义依据&, const 新词典释义依据&) = default;
};

struct 新词典递归取材 final {
    std::uint64_t 查询记录 = 0;
    bool 命中 = false;
    std::optional<基础数据::稳定码> 词条;
    std::vector<新词典释义依据> 义项组;
    friend bool operator==(const 新词典递归取材&, const 新词典递归取材&) = default;
};

// 语言事实按原行或递归来源定位。外设消息仅记录普通编号。
// 行号从零开始，原义项内的标量范围为左闭右开，保留空行与换行占位。
enum class 词典概念类别 : std::uint8_t { 存在=1, 特征, 动态 };
// 从已核原记录投影语义用途。既不据此创建实例，也不代替完整派生算法。
enum class 词典语义用途 { 未定, 存在类别, 个体所指, 动态概念, 存在二次特征, 动态二次特征, 关系连接 };
inline 词典语义用途 读取词性用途(const std::string& 词性) {
    using T=词典语义用途;
    if (词性=="noun") return T::存在类别;
    if (词性=="name") return T::个体所指;
    if (词性=="verb") return T::动态概念;
    if (词性=="adj") return T::存在二次特征;
    if (词性=="adv") return T::动态二次特征;
    if (词性=="prep") return T::关系连接;
    return T::未定;
}
inline std::optional<词典概念类别> 原词性定类(const std::string& 词性) {
    using T=词典语义用途;
    switch (读取词性用途(词性)) {
    case T::存在类别: case T::个体所指: return 词典概念类别::存在;
    case T::存在二次特征: case T::动态二次特征: return 词典概念类别::特征;
    case T::动态概念: return 词典概念类别::动态;
    default: return {};
    }
}
// 仅解码词典正文的用法标注及正文界限。不改原词性，不解析普通来话。
struct 词典释义用法 final {
    std::string 词性;
    bool 冲突=false;
    std::int64_t 正文起点{},正文终点{};
};
词典释义用法 读取释义用法(const std::string& 原行);

struct 新词典概念依据 final {
    基础数据::稳定码 主动作, 交互场景, 材料Q, 语言场景, 行或递归来源, 可信词头;
    基础数据::稳定码 词条;
    std::optional<基础数据::稳定码> 中心词条, 上位;
    std::uint64_t 消息{};
    std::string 记录键, 义项键;
    std::int64_t 行号{}, 起点{}, 终点{}, 结构{};
    std::string 原词性;
    词典概念类别 类别{};
    std::string 释义词性;
    std::optional<新词典语言词段> 释词;
    std::optional<基础数据::稳定码> 参照词条,参照概念;
    const std::string& 有效词性() const { return 原词性=="unknown" ? 释义词性 : 原词性; }
    friend bool operator==(const 新词典概念依据&,const 新词典概念依据&)=default;
};
enum class 新释义称名角色 { 无, 定义中心, 简称所指, 全称所指, 完整专名 };
// 由受保护的词典行导出的只读成分。不得作为全局同义关系或分类边提交。
struct 新释义称名 final {
    新释义称名角色 角色{};
    std::vector<新词典语言词段> 成分;
};
新释义称名 读取释义称名(const std::vector<新词典语言词段>&,std::string_view,
    const std::optional<新词典语言词段>&);
struct 新词典概念依据读回 final {
    新释义称名 称名;
    新词典概念依据 信息;
    std::vector<基础数据::必要前提> 保护;
};

enum class 新词典归类需求来源用途 : std::int64_t {
    词条挂接 = 1,
    中心词归类 = 2
};

struct 新词典归类需求来源 final {
    新词典归类需求来源用途 用途 = 新词典归类需求来源用途::词条挂接;
    基础数据::稳定码 材料Q, 材料组, 行节点, 词条W, 词条N;
    friend bool operator==(const 新词典归类需求来源&,
        const 新词典归类需求来源&) = default;
};

} // namespace 海中鱼巣
