#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "语言.表达材料.h"
#include "新_场景类.h"
#include "词条.数据.h"
#include "本能词典.数据.h"

namespace 海中鱼巣 {

extern 基础数据::稳定码 词组织根节点;
extern 基础数据::稳定码 严格UTF8字节精确规范化合同节点;

class 新词典结果参与准备;
class 新词条材料采用准备 final {
public:
    ~新词条材料采用准备();
    新词条材料采用准备(新词条材料采用准备&&) noexcept;
    新词条材料采用准备& operator=(新词条材料采用准备&&) noexcept;
    新词条材料采用准备(const 新词条材料采用准备&) = delete;
    新词条材料采用准备& operator=(const 新词条材料采用准备&) = delete;
private:
    struct 实现;
    explicit 新词条材料采用准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
};
struct 新词条材料采用投影 final {
    基础数据::稳定码 词条, 材料特征, 材料Q;
    std::optional<基础数据::稳定码> 前状态;
    bool 本次形成新状态 = false;
};
struct 新词条材料采用准备结果 final {
    新词典材料操作状态 状态 = 新词典材料操作状态::输入拒绝;
    std::optional<新词条材料采用准备> 准备;
};
struct 新词条材料采用提交结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::optional<基础数据::稳定码> 新状态;
};

struct 新词条建立请求 final {
    基础数据::稳定码 语言节点;
    基础数据::稳定码 规范化合同节点;
    std::string 规范化词面;
    std::optional<基础数据::稳定码> 创建来源节点;
};

struct 新词条信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 语言节点;
    基础数据::稳定码 规范化合同节点;
    std::string 规范化词面;
    std::optional<基础数据::稳定码> 创建来源节点;
    friend bool operator==(const 新词条信息&, const 新词条信息&) = default;
};

enum class 新词条建立状态 : std::uint8_t {
    已建立 = 1,
    已复用 = 2,
    输入不合法 = 3,
    依赖不存在 = 4,
    结构不一致 = 5,
    资源失败 = 6,
    依赖已变化 = 7
};

enum class 新词条查询状态 : std::uint8_t {
    已找到 = 1,
    未找到 = 2,
    输入不合法 = 3,
    结构不一致 = 4,
    资源失败 = 5,
    特征未建立 = 6
};

struct 新词条建立结果 final {
    新词条建立状态 状态 = 新词条建立状态::输入不合法;
    std::optional<基础数据::稳定码> 词条节点;
};

struct 新词条查询结果 final {
    新词条查询状态 状态 = 新词条查询状态::输入不合法;
    std::optional<新词条信息> 信息;
};

struct 新词条列表查询结果 final {
    新词条查询状态 状态 = 新词条查询状态::输入不合法;
    std::vector<基础数据::稳定码> 词条节点组;
};

struct 新词条特征信息 final {
    新词条信息 词条;
    基础数据::稳定码 所属自然语言场景;
    std::vector<新词条特征定位> 特征组;
};
struct 新词条特征读取结果 final {
    新词条查询状态 状态 = 新词条查询状态::未找到;
    std::optional<新词条特征信息> 信息;
};
enum class 新词条快照解码状态 : std::uint8_t { 已解码 = 1, 未初始化, 非本类节点, 结构不可解码 };
struct 新词条快照挂接 final {
    基础数据::稳定码 场景;
    std::vector<基础数据::稳定码> 特征节点组;
};
struct 新词条快照信息 final {
    新词条信息 词条;
    std::optional<新词条快照挂接> 挂接;
};
struct 新词条快照解码结果 final {
    新词条快照解码状态 状态=新词条快照解码状态::未初始化;
    std::optional<新词条快照信息> 信息;
};
struct 新词条特征定位结果 final {
    新词条查询状态 状态 = 新词条查询状态::未找到;
    std::optional<新词条特征定位> 特征;
};
struct 新词条挂接发布结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::vector<基础片段发布回执> 附加片段回执组;
    std::optional<基础数据::稳定码> 词条, 新状态, 变化动态;
    新词条动态记录原因 动态原因 = 新词条动态记录原因::无值变化;
};

enum class 新词条保护状态 : std::uint8_t {
    已读取 = 1, 未找到, 输入拒绝, 前提已变化, 资源失败
};
struct 新词条保护结果 final {
    新词条保护状态 状态 = 新词条保护状态::输入拒绝;
    std::optional<新词条信息> 信息;
    std::vector<基础联合节点快照> 完整保护;
};
} // namespace 海中鱼巣
