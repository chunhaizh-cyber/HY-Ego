#pragma once
#include "定义.指代参数.h"

#include <cstdint>
#include <string>
#include <array>
#include <exception>
#include <optional>
#include <vector>
#include <variant>
#include <span>
#include <functional>
#include <set>
#include <utility>

#include "../核心/基础数据集.h"
#include "信息内容.数据.h"
#include "特征概念.定义材料.h"

namespace 海中鱼巣 {


enum class 正式结构操作状态 : std::uint8_t {
    已建立=1, 已复用, 已读取, 未找到, 输入拒绝, 依赖未就绪, 前提已变化, 定义冲突
};
struct 结构概念内容项 final {
    std::uint32_t 序号;
    基础数据::稳定码 特征类型, 内容概念;
    std::vector<基础数据::稳定码> 读取路径;
    friend bool operator==(const 结构概念内容项&, const 结构概念内容项&) = default;
};
struct 成员组织概念定义 final {
    基础数据::稳定码 成员概念;
    std::uint32_t 最少成员=0;
    std::optional<std::uint32_t> 最多成员;
    bool 有序=false, 全部成立=false;
    friend bool operator==(const 成员组织概念定义&, const 成员组织概念定义&) = default;
};
enum class 基础概念原语 : std::uint8_t {
    合法存在=1,合法FT根,合法特征概念,合法比较关系,正式信息身份,正式概念身份,
    I64闭区间,I64有限枚举,具名领域身份,唯一存在,词条同键=11
};
struct 基础范围概念定义 final {
    基础概念原语 原语;
    std::vector<std::int64_t> 整数参数;
    std::vector<基础数据::稳定码> 引用参数;
    friend bool operator==(const 基础范围概念定义&, const 基础范围概念定义&) = default;
};
enum class 新基础范围读取状态 : std::uint8_t {
    已读取 = 1, 未找到, 范围未支持, 依赖未就绪, 资源失败
};
struct 新基础范围读取结果 final {
    新基础范围读取状态 状态 = 新基础范围读取状态::未找到;
    基础数据::稳定码 节点;
    std::optional<基础范围概念定义> 定义;
};

struct 新词条同键信息 final {
    基础数据::稳定码 概念节点, 正式来源词条, 词条语言, 规范化合同;
    std::string 原规范化词面;
};
enum class 新词条同键操作状态 : std::uint8_t {
    已建立 = 1, 已复用, 已读取, 已删除, 未找到,
    仍被引用, 非本原语, 依赖未就绪, 资源失败
};
struct 新词条同键结果 final {
    新词条同键操作状态 状态;
    std::optional<新词条同键信息> 信息;
};

enum class 结构约束原语 : std::uint8_t {
    禁止项目=1,域属于FT,比较适用于目标,数值不大于,连续有序,同所属父链无环,
    固定配对基数,允许未知当前值,需求父链合法,同一对象恰一结构分支
};
struct 结构约束定义 final {
    结构约束原语 原语;
    std::vector<基础数据::稳定码> 项目FT组;
    std::vector<std::int64_t> 整数参数;
    std::vector<基础数据::稳定码> 引用参数;
    friend bool operator==(const 结构约束定义&, const 结构约束定义&) = default;
};
struct 信息结构概念定义 final {
    std::vector<基础数据::稳定码> 上位结构概念组;
    std::vector<结构概念内容项> 新增项组;
    std::vector<std::pair<基础数据::稳定码,基础数据::稳定码>> 收窄组;
    std::vector<基础数据::稳定码> 约束概念组;
    friend bool operator==(const 信息结构概念定义&, const 信息结构概念定义&) = default;
};
using 正式结构定义=std::variant<基础范围概念定义,结构约束定义,成员组织概念定义,信息结构概念定义>;
struct 正式结构概念信息 final {
    基础数据::稳定码 节点;
    正式结构定义 定义;
    std::vector<基础数据::稳定码> 名称关系;
    friend bool operator==(const 正式结构概念信息&, const 正式结构概念信息&) = default;
};
struct 正式结构概念结果 final {
    正式结构操作状态 状态=正式结构操作状态::输入拒绝;
    std::optional<正式结构概念信息> 信息;
};
struct 正式结构概念保护结果 final {
    正式结构操作状态 状态=正式结构操作状态::输入拒绝;
    std::optional<正式结构概念信息> 信息;
    std::vector<基础联合节点快照> 完整保护组;
};
enum class 正式结构有效内容读取状态 : std::uint8_t {
    已读取=1, 输入不合法, 未找到, 非信息结构,
    依赖未就绪, 前提已变化, 资源失败
};
struct 正式结构有效内容项 final {
    基础数据::稳定码 特征类型, 内容概念;
    std::vector<基础数据::稳定码> 读取路径;
    friend bool operator==(const 正式结构有效内容项&,
        const 正式结构有效内容项&) = default;
};
struct 正式结构有效约束 final {
    基础数据::稳定码 约束概念节点;
    结构约束定义 定义;
    std::vector<基础数据::稳定码> 声明结构概念组;
    friend bool operator==(const 正式结构有效约束&,
        const 正式结构有效约束&) = default;
};
struct 正式结构有效内容 final {
    基础数据::稳定码 概念节点;
    std::vector<正式结构有效内容项> 内容项组;
    std::vector<正式结构有效约束> 约束组;
    friend bool operator==(const 正式结构有效内容&,
        const 正式结构有效内容&) = default;
};
struct 正式结构有效内容读取结果 final {
    正式结构有效内容读取状态 状态=正式结构有效内容读取状态::输入不合法;
    std::optional<正式结构有效内容> 信息;
    std::vector<基础联合节点快照> 完整保护组;
};
struct 引用内容筹办概念组 final {
    基础数据::稳定码 完整被认知需求, 自我引用内容值需求, 自我引用内容单项值需求, 恰一分支约束;
};
struct 引用内容筹办概念结果 final {
    正式结构操作状态 状态=正式结构操作状态::输入拒绝;
    std::optional<引用内容筹办概念组> 信息;
    std::vector<基础联合节点快照> 完整保护组;
};
enum class 正式内容符合状态 : std::uint8_t {
    符合=1, 不符合, 当前未知, 不适用, 未支持, 前提已变化, 资源失败
};
struct 正式内容符合结果 final {
    正式内容符合状态 状态=正式内容符合状态::未支持;
    std::vector<基础联合节点快照> 完整保护组;
};
struct 正式结构项目判定 final {
    基础数据::稳定码 特征类型, 要求概念;
    正式内容符合状态 状态{};
    friend bool operator==(const 正式结构项目判定&,const 正式结构项目判定&)=default;
};
struct 正式结构分支判定 final {
    基础数据::稳定码 约束概念;
    std::optional<基础数据::稳定码> 所选分支;
    正式内容符合状态 状态{};
    friend bool operator==(const 正式结构分支判定&,const 正式结构分支判定&)=default;
};
struct 正式结构内容判定结果 final {
    正式内容符合状态 状态=正式内容符合状态::未支持;
    std::vector<正式结构项目判定> 项目组;
    std::vector<正式结构分支判定> 分支组;
    std::vector<基础联合节点快照> 完整保护组;
};
// R102（SET-DOMAIN-MEMBER-CONCEPT §4.1）：调用方已解析的读取路径值，按（实例, 完整路径）精确定位。
enum class 正式路径值状态 : std::uint8_t { 已读取 = 1, 无值, 未知, 不适用, 未支持 };
struct 正式已解析路径值 final {
    基础数据::稳定码 实例;
    std::vector<基础数据::稳定码> 完整路径;
    正式路径值状态 状态 = 正式路径值状态::未支持;
    std::optional<正式内容值> 值;
    std::vector<基础联合节点快照> 保护;
};
// R102（§4.2）：引用型内容值遇结构型范围概念时，交对应领域继续判定。
using 正式结构范围判定器=std::function<特征成员概念归属结果(const 正式内容值&,基础数据::稳定码)>;
// 嵌套判定防护：同线程重复（对象,概念）或深度超过8时不允许继续，调用方返回未知。
class 正式嵌套判定防护 final {
public:
    正式嵌套判定防护(基础数据::稳定码 对象, 基础数据::稳定码 概念) noexcept {
        try {
            auto& 集 = 访问集();
            if (深度() >= 8) return;
            键_ = {对象, 概念};
            if (!集.insert(键_).second) return;
            ++深度(); 允许_ = true;
        } catch (...) { 允许_ = false; }
    }
    ~正式嵌套判定防护() { if (允许_) { 访问集().erase(键_); --深度(); } }
    正式嵌套判定防护(const 正式嵌套判定防护&) = delete;
    正式嵌套判定防护& operator=(const 正式嵌套判定防护&) = delete;
    bool 允许() const noexcept { return 允许_; }
private:
    static std::set<std::pair<基础数据::稳定码, 基础数据::稳定码>>& 访问集() noexcept {
        thread_local std::set<std::pair<基础数据::稳定码, 基础数据::稳定码>> 集; return 集;
    }
    static int& 深度() noexcept { thread_local int 值 = 0; return 值; }
    std::pair<基础数据::稳定码, 基础数据::稳定码> 键_{};
    bool 允许_ = false;
};
using 正式直接内容读取器=std::function<正式内容值(基础数据::稳定码,基础数据::稳定码)>;
using 正式引用身份核验器=std::function<正式内容符合结果(
    基础概念原语,const std::vector<std::int64_t>&,const std::vector<基础数据::稳定码>&,const 正式内容值&)>;
using 正式关联约束核验器=std::function<正式内容符合结果(基础数据::稳定码,const 结构约束定义&)>;
enum class 结构项概念保护状态 : std::uint8_t { 已读取=1,输入拒绝,依赖未就绪,未取得正式概念证明,前提已变化 };
struct 结构项概念保护结果 final {
    结构项概念保护状态 状态=结构项概念保护状态::输入拒绝;
    std::optional<基础数据::稳定码> 特征类型根,内容概念;
    std::vector<基础联合节点快照> 完整保护组;
};
struct 先天信息概念组 final {
    基础数据::稳定码 需求,任务,方法;
    std::vector<std::pair<std::uint32_t,基础数据::稳定码>> 子类与支持定义;
    friend bool operator==(const 先天信息概念组&, const 先天信息概念组&) = default;
};
struct 先天信息概念结果 final {
    正式结构操作状态 状态=正式结构操作状态::输入拒绝;
    std::optional<先天信息概念组> 信息;
};
struct 新词典归类信息概念组 final {
    基础数据::稳定码 材料范围, 明确材料范围, 目标词条FT, 采用概念FT;
};
struct 新词典归类信息概念结果 final {
    正式结构操作状态 状态 = 正式结构操作状态::未找到;
    std::optional<新词典归类信息概念组> 信息;
};
struct 先天信息类型依赖 final {
    基础数据::稳定码 任务状态FT,任务服务值FT,方法启用FT;
    基础数据::稳定码 方法运行次数FT,方法成功次数FT,方法可靠度FT;
    // TASK-STATE-CAUSAL 切片2：任务虚拟存在的I64因素特征类型根（承接依据、候选结论、条件结论、
    // 执行进入结论、影响评估结论、后继决议），镜像为结构301条目与基础枚举槽421..426。
    std::array<基础数据::稳定码,6> 任务因素FT{};
};

enum class 新主体身份批次状态 : std::uint8_t {
    已解码 = 1, 需补快照, 未初始化, 不存在或非本类, 清理中, 结构不可解码
};
struct 新主体身份批次结果 final {
    新主体身份批次状态 状态 = 新主体身份批次状态::未初始化;
    std::optional<基础数据::稳定码> 存在节点, 专属概念节点;
    基础只读预期 窄预期;
    std::vector<基础数据::稳定码> 需补节点组;
};

enum class 专属存在概念身份读取状态 : std::uint8_t {
    已完成 = 1, 输入拒绝, 提供者未就绪, 节点不存在,
    前提已变化, 结构不一致, 资源失败
};
struct 专属存在概念身份保护结果 final {
    专属存在概念身份读取状态 状态 = 专属存在概念身份读取状态::输入拒绝;
    std::optional<基础数据::稳定码> 专属概念节点, 对应存在节点;
    std::vector<基础联合节点快照> 身份保护;
};

enum class 存在概念种类 : std::uint8_t {
    专属 = 1,
    抽象 = 2
};

struct 存在概念特征项 final {
    基础数据::稳定码 特征类型概念;
    基础数据::稳定码 具体特征概念;
    friend bool operator==(const 存在概念特征项&,
        const 存在概念特征项&) = default;
};

struct 存在概念信息 final {
    基础数据::稳定码 节点;
    存在概念种类 种类 = 存在概念种类::专属;
    std::optional<基础数据::稳定码> 对应存在节点;
    std::vector<存在概念特征项> 特征组;
    std::vector<基础数据::稳定码> 名称关系;
    std::vector<基础数据::稳定码> 上位概念组;
    std::vector<基础数据::稳定码> 下位概念组;
    friend bool operator==(const 存在概念信息&,
        const 存在概念信息&) = default;
};

enum class 待完善存在概念状态 : std::uint8_t {
    已建立 = 1, 已复用, 已读取, 未找到, 入口拒绝,
    依赖未就绪, 前提已变化, 结构不一致, 资源失败
};

struct 待完善存在概念来源 final {
    基础数据::稳定码 前置来源, 词条, 构式;
    std::size_t 起始标量, 结束标量;
    std::optional<基础数据::稳定码> 词典依据;
    friend bool operator==(const 待完善存在概念来源&, const 待完善存在概念来源&) = default;
};

struct 待完善存在概念信息 final {
    基础数据::稳定码 节点, 所属存在根;
    待完善存在概念来源 来源;
    std::vector<基础数据::稳定码> 名称关系;
    std::optional<基础数据::稳定码> 归属父端;
};

struct 待完善存在概念结果 final {
    待完善存在概念状态 状态;
    std::optional<待完善存在概念信息> 信息;
    std::vector<基础联合节点快照> 完整保护组;
};

struct 普通存在概念定义保护结果 final {
    正式概念读取状态 状态=正式概念读取状态::非本提供者概念;
    std::optional<存在概念信息> 信息;
    std::vector<基础联合节点快照> 完整保护组;
};

// 范围语义不包含名称、无关下位或使用本概念的入向引用。
struct 存在范围语义信息 final {
    基础数据::稳定码 节点;
    存在概念种类 种类;
    std::optional<基础数据::稳定码> 对应存在节点;
    std::vector<存在概念特征项> 特征组;
    std::vector<基础数据::稳定码> 上位概念组;
    friend bool operator==(const 存在范围语义信息&, const 存在范围语义信息&) = default;
};
struct 存在范围语义保护结果 final {
    正式概念读取状态 状态=正式概念读取状态::非本提供者概念;
    std::optional<存在范围语义信息> 信息;
    基础只读预期 只读预期;
};

enum class 存在概念操作状态 : std::uint8_t {
    已建立 = 1,
    已复用 = 2,
    已更新 = 3,
    无变化 = 4,
    无共同点 = 5,
    入口拒绝 = 6,
    来源不足 = 7,
    概念不存在 = 8,
    特征概念不一致 = 9,
    层级不成立 = 10,
    会形成环 = 11,
    结构不一致 = 12,
    资源失败 = 13
};

struct 存在概念建立结果 final {
    存在概念操作状态 状态 = 存在概念操作状态::入口拒绝;
    std::optional<基础数据::稳定码> 概念节点;
};

struct 存在根建立请求 final {
    std::optional<基础数据::稳定码> 既有根候选;
    std::vector<基础数据::稳定码> 必要直接下位普通概念组;
};

enum class 存在分类概念形状 : std::uint8_t {
    普通专属=1, 普通抽象, 信息结构
};
struct 存在分类关系信息 final {
    基础数据::稳定码 概念节点;
    存在分类概念形状 形状;
    std::vector<基础数据::稳定码> 直接上位概念组, 直接下位概念组;
};
struct 存在分类关系保护结果 final {
    正式结构操作状态 状态=正式结构操作状态::输入拒绝;
    std::optional<存在分类关系信息> 信息;
    std::vector<基础联合节点快照> 完整保护组;
};

struct 存在概念抽象结果 final {
    存在概念操作状态 状态 = 存在概念操作状态::入口拒绝;
    std::optional<基础数据::稳定码> 抽象概念节点;
    std::vector<存在概念特征项> 共同特征组;
};

enum class 存在概念实例候选读取状态 : std::uint8_t {
    已完成 = 1, 输入拒绝, 概念不可读, 读取已变化, 结构不一致, 资源失败
};
struct 存在概念专属实例候选 final {
    基础数据::稳定码 专属概念节点, 对应存在节点;
};
struct 存在概念实例候选读取结果 final {
    存在概念实例候选读取状态 状态 = 存在概念实例候选读取状态::输入拒绝;
    std::optional<基础数据::稳定码> 起始概念节点;
    std::vector<存在概念专属实例候选> 候选组;
};

struct 指代I64特征约束 final {
    指代参数角色 被约束角色;
    基础数据::稳定码 特征类型根;
    std::vector<特征概念I64闭区间> 允许值域;
    特征概念定义 特征类型快照;
    friend bool operator==(const 指代I64特征约束&,
        const 指代I64特征约束&) = default;
};
struct 指代概念定义 final {
    指代目标范围 目标范围 = 指代目标范围::单个已登记强类型信息节点;
    std::vector<指代参数定义> 参数组;
    指代声明规则 规则;
    std::vector<指代I64特征约束> 特征约束组;
    friend bool operator==(const 指代概念定义&,
        const 指代概念定义&) = default;
};
struct 指代概念信息 final {
    基础数据::稳定码 节点;
    指代概念定义 定义;
    std::vector<基础数据::稳定码> 名称关系;
    friend bool operator==(const 指代概念信息&,
        const 指代概念信息&) = default;
};
enum class 指代定义结构状态 : std::uint8_t {
    已就绪 = 1, 入口拒绝, 内部不一致, 资源失败
};
enum class 指代概念发布阶段 : std::uint8_t {
    未发布 = 1, 已发布待核验, 已完整读回
};
enum class 指代概念写入状态 : std::uint8_t {
    已建立 = 1, 已复用, 输入拒绝, 依赖缺失,
    依赖已变化, 结构不一致, 资源失败, 读取未完成, 读取漂移
};
struct 指代概念写入结果 final {
    指代概念写入状态 状态 = 指代概念写入状态::输入拒绝;
    指代概念发布阶段 阶段 = 指代概念发布阶段::未发布;
    std::optional<基础数据::稳定码> 已发生身份;
    std::optional<指代概念信息> 信息;
    std::exception_ptr 发布后异常;
};
enum class 指代概念查询状态 : std::uint8_t {
    已找到 = 1, 未找到, 输入拒绝, 依赖缺失,
    依赖已变化, 结构不一致, 资源失败, 读取未完成, 读取漂移
};
struct 指代概念查询结果 final {
    指代概念查询状态 状态 = 指代概念查询状态::输入拒绝;
    std::optional<指代概念信息> 信息;
};
struct 指代概念保护结果 final {
    指代概念查询状态 状态 = 指代概念查询状态::输入拒绝;
    std::optional<指代概念信息> 信息;
    std::vector<基础联合节点快照> 完整保护;
};



// 全局基础数据集中的物理组织根。它不是存在概念，不参与抽象和匹配。
extern 基础数据::稳定码 存在概念图根节点;

struct 存在概念上位保护信息 final {
    基础数据::稳定码 概念节点;
    std::vector<基础数据::稳定码> 上位概念组;
};
struct 存在概念上位保护结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::optional<存在概念上位保护信息> 信息;
    std::vector<基础联合节点快照> 预期节点组;
    bool 前提已变化 = false;
};
} // namespace 海中鱼巣
