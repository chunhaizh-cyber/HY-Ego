#pragma once

#include "转换.语言场景归类.h"
#include "../领域/新_词类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_存在类.h"
#include "../领域/概念_特征类.h"

#include <string_view>

namespace 海中鱼巣::语言场景转换内部 {
enum class 读取状态 : std::uint8_t {
    已完成, 输入拒绝, 格式失败, 未知词, 缺名称, 缺规则, 额度不足,
    引用不可读, 读取漂移, 内部不一致, 工程未完成
};
struct 原文映射 final { std::string 原文; std::vector<std::size_t> 标量字节边界; };
struct 普通名称材料 final {
    新词条信息 词条;
    概念名称关系信息 名称关系;
    std::variant<存在概念信息, 特征概念信息> 目标概念;
};
struct 名称读取结果 final { 读取状态 状态; std::vector<普通名称材料> 完整普通名称材料组; };
struct 知识读取结果 final { 读取状态 状态; std::vector<新语言知识信息> 完整知识组; };
inline bool 范围相同(解释原文范围 左, 解释原文范围 右) noexcept {
    return 左.起始标量 == 右.起始标量 && 左.结束标量 == 右.结束标量;
}
bool 同一指代名称关系(const 指代名称关系信息& 左, const 指代名称关系信息& 右);
bool 知识相同(const 新语言知识信息& 左, const 新语言知识信息& 右);
bool 知识列表相同(const std::vector<新语言知识信息>& 左,
    const std::vector<新语言知识信息>& 右);
bool 特征概念关系相同(const 单特征概念关系结果& 左,
    const 单特征概念关系结果& 右);
bool S02候选顺序(const 基础概念上下位候选& 左, const 基础概念上下位候选& 右);
bool S02候选相同(const 基础概念上下位候选& 左, const 基础概念上下位候选& 右);
bool 行动请求候选相同(const 语言图含义材料& 左, const 语言图含义材料& 右);
bool 是概念归类确认图(const 语言图含义材料& 图);
bool 归类确认图候选相同(const 语言图含义材料& 左, const 语言图含义材料& 右);
bool 是目标存在需求节点(const 新语言图含义节点& 节点);
std::optional<std::string> 规范整数词面(std::string_view 词面);
// 两端均为规范整数；按十进制文本比较，保留超出机器整数范围的值。
int 比较规范整数(std::string_view 左, std::string_view 右);

bool 图含义操作是招呼(新语言知识含义操作 操作);
bool 图招呼零角色节点(const 新语言图含义节点& 节点);
bool 可直接召回基础图知识(const 新语言知识定义& 定义);
新语言知识含义图 取基础表达知识图(const 新语言知识定义& 定义);
新语言知识图子规则项 转换旧子规则项(std::int64_t 根含义编号, const 新语言知识子规则项& 旧子);
std::string 图词面语义键(const 语言图含义材料& 图);
bool 依据快照相同(const 基础联合节点快照&, const 基础联合节点快照&);
bool 正式候选组相同(const std::vector<概念名称候选正式信息>&,
    const std::vector<概念名称候选正式信息>&);
// 仅完整解释链内部使用：实例引用计数不是含义，祖先定义和每条直接父边都是含义依据。
bool 特征定义语义相同(const 特征概念信息&, const 特征概念信息&);
bool 特征依据语义相同(const 语言特征概念读取依据&, const 语言特征概念读取依据&);
// 仅本次纯解释链的值式依据；不持锁、不写事实，也不裁决语言含义。
struct 解释读取依据 final {
    const 新_语言类& 语言;
    const 新_词类& 词;
    const 概念_名称关系类& 名称;
    const 概念_特征类& 特征;
    读取状态 失败 = 读取状态::已完成;
    std::vector<基础联合节点快照> 完整保护;
    std::vector<语言特征概念读取依据> 特征概念依据组;
    std::vector<语言词面查询依据> 词面查询依据组;
    std::vector<语言名称候选读取依据> 名称候选依据组;
    void 并保护(const std::vector<基础联合节点快照>&);
    新词条查询结果 读词(稳定编码);
    新词条查询结果 查词(稳定编码, 稳定编码, const std::string&);
    概念名称关系列表查询结果 读名称(稳定编码);
    void 读特征(稳定编码);
    void 核特征读取(稳定编码, const 特征概念信息&);
    新语言词条匹配结果 匹配词条(稳定编码, const std::string&);
    void 合并依据(const std::vector<语言特征概念读取依据>&,
        const std::vector<语言词面查询依据>&,
        const std::vector<语言名称候选读取依据>&);
};
语言图解释结果 读取指定基础知识图(const 语言图解释请求& 请求, std::span<const 新语言知识信息> 根组,
    const 新_语言类& 语言, const 新_词类& 词, const 概念_名称关系类& 名称,
    const 概念_存在类& 存在概念, const 概念_特征类& 特征概念, 解释读取依据* 依据,
    std::span<const 解释原文范围> 已核叶范围 = {});
const 语言图绑定值* 读取基础陈述角色(const 带原文定位的语言图候选& 候选,
    稳定编码 知识, std::int64_t 角色, 解释原文范围 范围);
基础概念归类确认输入结果 核对归类确认前置(const 基础概念归类确认输入请求& q,
    const 新_语言类& lang, const 新_词类& words, const 概念_名称关系类& names,
    const 概念_存在类& es, const 概念_特征类& fs, const 新_存在类& instances, 解释读取依据* 依据);
基础语言输入状态 核验基础归类确认图(const 语言图含义材料& 图,
    const std::vector<语言图角色原文定位>& 定位组, const 新语言知识信息& 外层知识,
    const std::vector<新语言知识信息>& 完整知识组, const 新_语言类&, const 新_词类&,
    const 概念_名称关系类&, const 概念_存在类&, const 概念_特征类&,
    语言解释读取模式, 解释读取依据*, 基础概念归类确认候选& 候选);
struct 命名来源项 final {
    解释原文范围 范围;
    稳定编码 词条节点, 名称关系节点, 概念节点;
};
std::optional<原文映射> 解码语言场景原文(const std::string&);
std::string 读取语言场景原文范围(const 原文映射&, 解释原文范围);
名称读取结果 读取词条普通名称完整(稳定编码, 稳定编码,
    const 新_词类&, const 概念_名称关系类&, const 概念_存在类&, const 概念_特征类&,
    解释读取依据* = nullptr);
名称读取结果 读取概念当前名称完整(稳定编码, 稳定编码,
    const 新_词类&, const 概念_名称关系类&, const 概念_存在类&, const 概念_特征类&);
知识读取结果 读取语言场景基础知识完整(稳定编码, std::size_t,
    const 新_语言类&, const 新_词类&, const 概念_存在类&,
    语言解释读取模式 = 语言解释读取模式::显式额度);
读取状态 核验语言场景命名来源(const 原文映射&, const std::vector<命名来源项>&,
    稳定编码, const 新_词类&, const 概念_名称关系类&);
bool 是S01结构(const 新语言知识信息& 知识);
bool 是双概念引用角色组(const 新语言知识目标描述& 目标);
bool 是S09结构(const 新语言知识信息& 知识, 稳定编码 语言节点);
bool 是S01知识(const 新语言知识信息&, 稳定编码);
struct S01只读结果 final {
    语言场景归类输入状态 状态;
    std::vector<语言场景归类候选> 完整候选组;
    std::vector<语言特征概念读取依据> 特征概念依据组;
    std::vector<语言词面查询依据> 词面查询依据组;
    std::vector<语言名称候选读取依据> 名称候选依据组;
};
S01只读结果 只读识别语言场景S01(const 语言场景归类输入请求&,
    const 新_语言类&, const 新_词类&, const 概念_名称关系类&,
    const 概念_存在类&, const 概念_特征类&,
    语言解释读取模式 = 语言解释读取模式::显式额度);
} // namespace 海中鱼巣::语言场景转换内部
