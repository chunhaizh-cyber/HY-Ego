#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <vector>

#include "新_方法公共类型.h"
#include "概念_动态类.h"
#include "概念_存在类.h"
#include "新_方法参数场景.h"
#include "新_本能函数集.h"
#include "新_内部治理对象引用.h"
#include "概念_特征类.h"
#include "新_特征值类.h"
#include "参数限定.数据.h"

namespace 海中鱼巣 {


class 新_存在类;
class 新_场景类;
class 新_特征类;
class 概念_存在类;
class 概念_特征类;
class 新_任务类;
class 新_状态类;
struct 新存在信息;
struct 新存在概念匹配结果;
struct 新存在概念匹配材料;
enum class 新方法执行分支读取状态 : std::uint8_t {
    已读取=1,方法不存在,分支未指定,分支不属于方法,前提已变化
};
struct 新方法执行分支读取结果 final {
    新方法执行分支读取状态 状态=新方法执行分支读取状态::方法不存在;
    std::optional<新方法执行分支信息> 分支;
    新方法初始必要条件定义 有效必要条件;
};
struct 新方法参数特征声明读取结果 final {
    新方法参数特征读取状态 状态=新方法参数特征读取状态::未声明;
    std::optional<新特征匹配定义快照> 特征定义;
    bool 正式信息参数 = false;
};

// 方法拥有自己的独立根；该根不挂入世界树、需求树或任务集合根。
extern 稳定编码 新方法组织根节点;

struct 新方法参数场景结果 final {
    新方法操作状态 状态 = 新方法操作状态::入口拒绝;
    std::shared_ptr<const 方法参数场景> 参数场景;
};

enum class 新方法本能调用状态 : std::uint8_t {
    已调用 = 1,
    入口拒绝,
    方法不存在,
    方法停用,
    不是本能方法,
    参数场景不匹配,
    函数未登记,
    资源失败,
    内部错误,
    定义前提已变化
};

struct 新方法本能调用结果 final {
    新方法本能调用状态 状态 = 新方法本能调用状态::入口拒绝;
    std::optional<新本能函数本次条件结果对> 本次条件结果对;
};

// 直接本能调用的正式来源，不挂方法召回树，也不承担任务执行实例语义。
struct 新方法直接调用身份 final {
    稳定编码 节点, 方法节点, 现实场景, 外设场景;
    std::vector<新方法有序参数引用> 参数引用组;
    std::optional<稳定编码> 动作节点;
    bool 已收束 = false;
};

struct 方法统计特征类型 final { 稳定编码 运行次数, 成功次数, 可靠度; };

enum class 新方法目录读取状态 : std::uint8_t {
    已读取, 尚未初始化, 结构不一致, 资源失败, 内部错误
};
struct 新方法目录项 final {
    稳定编码 节点, 方法头节点, 方法虚拟存在节点;
    新方法头定义 方法头;
    新方法作用域 作用域 = 新方法作用域::普通世界;
    新方法实现方式 实现方式 = 新方法实现方式::本能;
    新方法启用状态 启用状态 = 新方法启用状态::停用;
    std::optional<新方法行为> 行为;
    std::optional<std::string> 本能函数登记名;
    std::optional<稳定编码> 来源方法节点, 实例根节点, 父代方法节点;
    std::vector<新方法参数规格> 参数规格组;
    std::uint64_t 条件结果配对数量 = 0;
};
struct 新方法目录读取结果 final {
    新方法目录读取状态 状态 = 新方法目录读取状态::内部错误;
    std::optional<稳定编码> 方法组织根;
    std::vector<新方法目录项> 项组;
};

// 来自同一说明内的局部模式。只描述要求，不是实参或条件成立证据。
struct 方法参数限定 final {
    稳定编码 模式{};
    参数限定定义 定义;
    std::vector<std::uint32_t> 位置;
    std::string 步骤, 宿主;
    稳定编码 所属步骤{}, 结果类型{};
};
// 5350 §2.2。语义来自正式接收网的引用，不含执行分支、Vm 或调用资格。
struct 方法说明关系 final {
    稳定编码 消息{},含义{},定义{};
    std::string 编号;
    std::vector<std::string> 名称;
    std::vector<稳定编码> 绑定;
    // 同一正式关系的类型化投影。未取得位置、范围或计量依据时仅保留原说明。
    std::optional<新方法有序参数规格> 参数{};
    std::optional<新方法条件项定义> 条件{};
    std::optional<新方法结果项定义> 结果{};
    std::optional<方法参数限定> 限定{};
    稳定编码 出处{};
};
struct 方法说明范围 final {
    稳定编码 自我{},说明者{},窗口{},场景{},语种{};
    friend bool operator==(const 方法说明范围&,const 方法说明范围&)=default;
};
struct 方法说明材料 final {
    方法说明范围 范围;
    std::vector<方法说明关系> 各句;
    std::vector<基础联合节点快照> 保护;
};
struct 待完善方法读回 final {
    稳定编码 头{};
    std::string 名称;
    方法说明范围 范围;
    std::vector<方法说明关系> 各句;
};

struct 新语言方法出处 final {
    稳定编码 自我, 原消息, 含义, 所求操作, 主体, 作用目标;
    std::int64_t 起点{}, 终点{};
    friend bool operator==(const 新语言方法出处&,const 新语言方法出处&)=default;
};
struct 新待学习方法索引项 final {
    稳定编码 节点;
    新语言方法出处 出处;
};
class 新_方法类 final : public 新方法治理对象读取接口 {
public:
    新_方法类(
        新_存在类& 存在服务,
        新_场景类& 场景服务,
        新_特征值类& 特征值服务,
        新_特征类& 特征服务,
        概念_存在类& 存在概念服务,
        概念_特征类& 特征概念服务,
        新_状态类& 状态服务) noexcept;

    // 只建立独立方法组织根以及本类使用的类型、字段节点。
    bool 初始化() noexcept;
    bool 装配正式信息参数读取接口(const 正式信息参数读取接口*) noexcept;
    void 装配词条读取(const 新_词类&) noexcept;
    bool 装配字段询问运行接口(std::shared_ptr<新本能字段询问运行接口>) noexcept;
    bool 解除字段询问运行接口(const 新本能字段询问运行接口&) noexcept;
    std::optional<稳定编码> 获取方法启用特征类型() const noexcept;
    std::optional<方法统计特征类型> 初始化并读取方法统计特征类型() noexcept;
    // 独立缺失列表：不建M/Vm/条件结果，不进方法根，不注册或调用函数。
    // 同一来源和规范化定义重复时复用。数据集生命周期内保留，不自动晋升/删除。
    std::vector<新待学习方法索引项> 读取语言方法出处(稳定编码 自我) const;
    std::vector<待完善方法读回> 读取待完善方法(稳定编码 自我,
        std::vector<基础联合节点快照>* 保护=nullptr) const;
private:
    friend class 方法问题学习服务;
    新方法建立结果 按声明组合方法(const 待完善方法读回&,稳定编码 入口,稳定编码 调用头,
        稳定编码 本能,稳定编码 授课含义,const std::vector<基础联合节点快照>&);
    void 采用方法关系(const 方法说明材料&);
    新待学习方法索引项 采用语言方法出处(const 新语言方法出处&,std::vector<基础联合节点快照>);
public:
    新缺失方法登记结果 登记缺失方法(const 新缺失方法登记请求&) noexcept;
    // nullopt仅表示该身份不在列表；工程读取错误终止，不伪装成空列表。
    std::optional<新缺失方法信息> 读取缺失方法(稳定编码 方法头节点) const noexcept;
    std::vector<新缺失方法信息> 查询缺失方法列表() const noexcept;
    bool 装配内部治理世界(新方法治理世界协作接口&) noexcept;
    void 初始化治理场景组织() noexcept;
    std::optional<新方法虚拟存在读回> 读取方法虚拟存在引用(
        const 新方法虚拟存在引用&) const noexcept override;
    // METHOD-LEARN-STATE：方法状态变化定义（学习种类×改变的特征）与学习记录的只读核验。
    std::optional<新方法状态变化定义> 读取方法状态变化定义(稳定编码) const noexcept override;
    std::optional<新方法学习记录> 读取方法学习记录(稳定编码) const noexcept override;
    // 列表只提供某一方法的正式记录身份；关系判断使用按身份读回的联合保护。
    std::optional<std::vector<稳定编码>> 读取方法学习记录身份组(稳定编码) const noexcept;
    // 治理动作执行主体（自我）的只读提供者；启动装配一次，借用者寿命覆盖全部方法状态变化。
    bool 装配治理执行主体读取(std::function<std::optional<稳定编码>()>) noexcept;
    // 方法状态形成后的就绪通知（以方法虚拟存在节点为键），只提示重读；在方法锁外投递。
    bool 装配方法状态就绪通知(std::function<void(稳定编码)>) noexcept;

    // 模拟取样只读取正式概念定义；不创建现实实例或修改固定规格。
    std::optional<存在概念信息> 读取模拟存在范围(稳定编码 C) const noexcept;
    存在范围语义保护结果 读取模拟存在范围语义保护(稳定编码 C) const noexcept;
    存在概念实例候选读取结果 读取模拟存在原型候选(稳定编码 C) const noexcept;
    新存在概念匹配结果 比较模拟存在匹配材料(const 新存在概念匹配材料&) const noexcept;
    std::optional<新特征匹配定义快照> 读取模拟特征范围(稳定编码 C) const noexcept;
    // 读取模拟特征范围只接受特征概念；声明可为特征或信息结构的位置（如可能结果）先用本函数分流。
    // 节点不存在或属其它概念模块为false；类型字段损坏或读取未完成属工程故障，就地终止。
    bool 是模拟特征概念(稳定编码 C) const noexcept;
    std::optional<新特征值信息> 读取模拟候选材料(稳定编码 V) const noexcept;
    // 只解码调用方取得的批次，不重新读取底层。
    新名称挂接概念批次结果 解码模拟名称挂接概念批次(稳定编码 C,
        std::span<const 基础联合节点读取项>) const;
    新特征值快照解码结果 解码模拟特征值快照(const 基础节点结构&) const;
    std::optional<新名称挂接概念解码结构> 读取模拟名称挂接解码结构() const;
    std::optional<新特征值快照解码结构> 读取模拟特征值解码结构() const;
    // 单向复制的只读来源；调用者持有值快照，不取得源owner的写入口。
    std::optional<新存在信息> 读取模拟来源存在(稳定编码 E) const;
    std::optional<新特征匹配实例快照> 读取模拟来源特征(稳定编码 F) const;
    std::optional<新特征信息> 读取模拟来源完整特征(稳定编码 F) const;
    先天信息概念结果 读取模拟需求概念组() const noexcept;
    正式结构概念保护结果 读取模拟正式结构(稳定编码) const noexcept;
    先天特征类型槽结果 读取模拟先天特征类型槽(std::uint32_t 语义序号) const noexcept;
    稳定编码 建立模拟I64目标域(稳定编码 父概念,std::int64_t 准确值);
    稳定编码 保存模拟材料值域(稳定编码 C,const 新特征值信息&);
    // 在范围概念C下建立或取得存在集合或概念集合约束值域概念。
    稳定编码 保存模拟集合约束值域(稳定编码 C,const 特征概念值域& 约束);
    稳定编码 保存模拟概念引用值域(稳定编码 父特征概念,稳定编码 正式内容范围);
    稳定编码 确保已确认消息连接概念();
    正式结构概念保护结果 读取初始场景事实概念保护(稳定编码) const noexcept;
    新方法建立结果 补齐空头初始必要条件(稳定编码,const 新方法信息&,
        const 新方法初始必要条件定义&) noexcept;
    新方法执行分支读取结果 读取执行分支必要条件(稳定编码,std::optional<稳定编码>) const noexcept;
    // 仅条件样例（2026-11-12用户裁决：模拟执行不了只生成条件节点，结果可为空）：把声明必要条件中
    // 未被实际条件涵盖的项（判定与配对分支来源核验相同）、参数关系与场景事实限定合入实际条件；不改已有项。
    enum class 必要条件合入状态 : std::uint8_t { 已合入 = 1, 前提已变化 };
    必要条件合入状态 合入未涵盖必要条件(const 新方法初始必要条件定义& 必要条件,
        const std::vector<新方法参数规格>& 参数规格组,新方法条件定义& 条件) const noexcept;
    新方法参数特征声明读取结果 读取存在参数特征声明(
        稳定编码,std::optional<稳定编码>,std::uint32_t,稳定编码) const noexcept;

    // 建立方法知识，不登记或调用本能函数。
    新方法建立结果 建立方法知识(
        const 新方法知识建立请求& 请求) noexcept;
    // 每次接受一对：完整条件/结果判重，无同条件时追加，模拟不增加命中。
    struct 执行结构读取结果;
    // 学习基线非空时，在方法锁内发布前以 核对学习发布基线 复核；不成立返回 前提已变化。
    新方法学习发布结果 追加模拟条件结果(
        稳定编码 方法节点,
        const std::vector<新方法条件结果定义>& 新配对定义组,
        const 执行结构读取结果* 学习基线 = nullptr) noexcept;
    // 本能登记后由其运行服务调用：确保一条先天被动结果配对（知识来源=先天，CONV-INSTINCT 6.3）。
    // 同条件同结果为精确重复；同条件异结果为同条件结果冲突。
    新方法学习发布结果 确保先天被动配对(
        稳定编码 方法节点,const 新方法条件结果定义& 定义) noexcept;
    // 新配对发表后调用（2026-11-06用户裁决）：同方法模拟配对只在同一数值条件位置不同、
    // 结果随条件逐段同向/反向/均不变时，融合为覆盖样例的闭区间配对并替换被融合的旧配对。
    // 已发布=已融合；精确重复=无可融合；其余为工程/前提状态。替换配对节点写入 结果.已有配对节点 之外的 新配对节点组。
    新方法学习发布结果 融合模拟条件结果(
        稳定编码 方法节点, 稳定编码 新配对节点,
        std::vector<稳定编码>* 被替换配对组 = nullptr) noexcept;
    // TRIAL-LEARNING-REVIEW：只读，与追加相同的配对合法性校验（非仅条件节点），不写入。
    新方法学习发布状态 核验条件结果定义(
        稳定编码 方法节点, const 新方法条件结果定义& 定义) const noexcept;
    // TRIAL-LEARNING-DIRECT：实际条件与原条件相同则替换原空结果配对，否则追加；知识来源=尝试、命中=0。
    // 原配对已不被引用、结果非空或条件已变化返回前提已变化，零写入。
    新方法学习发布结果 发布尝试条件结果(const 新尝试补全候选& 候选) noexcept;
    // 只读：按原请求查找已发布的尝试配对，供发布结果未知后收敛。
    std::optional<稳定编码> 查找尝试配对(稳定编码 方法节点,
        const 新方法条件定义& 条件, const 新方法结果定义& 结果) const noexcept;
    // R102（SET-DOMAIN-MEMBER-CONCEPT §4.2）：方法是否属于方法类别概念（槽3或其下位）；不取方法锁，
    // 仅供结构型范围嵌套判定使用。
    特征成员概念归属结果 判定方法集合成员概念(稳定编码 方法节点, 稳定编码 概念) const noexcept;

    // 以登记名定位自身；仅新建时发布初始知识，不覆盖后来学习的配对。
    新方法建立结果 确保本能方法登记(
        const std::string& 登记名,
        const 新方法知识建立请求& 请求) noexcept;
    // 仅退役已完整识别的旧网页方法族；历史方法知识保持不变。
    新方法建立结果 退役旧网页本能登记(const std::string& 登记名) noexcept;
    新方法建立结果 退役旧服务对象需求登记(const 新方法知识建立请求& 预期旧声明) noexcept;
    新方法建立结果 查询本能登记(
        const std::string& 登记名) const noexcept;

    // 只建立“方法节点 -> 稳定登记名 -> C++函数入口”的调用绑定。
    // 不读取或写入参数规格、条件结果和方法虚拟存在内容，也不调用函数。
    新方法操作状态 登记本能函数(
        稳定编码 方法节点,
        const std::string& 本能函数登记名) noexcept;
    std::optional<新方法信息> 获取方法(
        稳定编码 方法节点) const noexcept;
    // 全部正式M的轻量只读目录，含停用与副本；配对只计引用，不授予执行资格。
    新方法目录读取结果 读取方法目录() const noexcept;
    enum class 执行结构读取状态 : std::uint8_t {
        已读取 = 1, 入口拒绝, 尚未初始化, 方法不存在, 来源不是抽象方法, 前提已变化
    };
    struct 执行结构读取结果 final {
        执行结构读取状态 状态 = 执行结构读取状态::入口拒绝;
        std::vector<稳定编码> 根方法节点组;
        std::vector<新方法信息> 方法组;
        std::vector<基础联合节点快照> 完整保护组;
    };
    // 在已有完整读回上检查调用图和结果转移。只判结构，函数可用性、效果和执行许可另核。
    static bool 组合调用结构闭合(const 执行结构读取结果&);
    // 未分配步骤节点时以从零起的步骤位置表示转移。无后步表示在该结果终止。
    struct 组合结果去向 final {
        std::size_t 当前{};
        稳定编码 结果;
        std::optional<std::size_t> 后步;
        friend bool operator==(const 组合结果去向&,const 组合结果去向&)=default;
    };
    // 核完整分支、位置、可达性和可终止性。不能替代适用条件及过程进度证明。
    static bool 核组合结果去向(const 执行结构读取结果&,const std::vector<新方法组合步骤信息>&,
        const std::vector<组合结果去向>&);
    // 学习阶段结构投影。位置均为正式规格序号，前序写入的特征仍需由外部提供载体。
    // 只有前序实际执行的独立结果核验通过，才可消费该特征的当前材料。
    struct 相邻步骤映射 final {
        std::vector<新方法有序参数规格> 外部规格;
        std::vector<std::uint32_t> 前步位置, 后步位置;
        std::vector<std::uint32_t> 需前步确认的后步位置;
        std::vector<稳定编码> 前步待核配对;
    };
    // 两个分支来自同一保护闭包。共享位置由已知角色给出，不按同型推断身份。
    static std::optional<相邻步骤映射> 组织相邻步骤映射(const 执行结构读取结果&,
        稳定编码 前步, 稳定编码 前分支, 稳定编码 后步, 稳定编码 后分支,
        const std::vector<std::uint32_t>& 后步对应前步位置);
    新方法建立结果 按配对组合方法(const 新方法步骤实证&) noexcept;
    动态实现状态 关联组合实现(稳定编码,稳定编码,稳定编码,概念_动态类&);
    // 一次方法锁内读完整调用图；不复制知识、不授予执行资格。
    执行结构读取结果 读取方法执行结构闭包(
        const std::vector<稳定编码>& 根方法节点组) const noexcept;
    // 由配对正式持有关系定位抽象方法，再按同一执行结构保护读回配对。
    执行结构读取结果 读取抽象方法配对保护(稳定编码 配对) const noexcept;
    执行结构读取结果 读取抽象方法步骤保护(稳定编码 步骤) const noexcept;
    enum class 方法谱系判断状态 : std::uint8_t { 成立, 不成立, 入口拒绝, 依赖未就绪, 错型, 结构不一致, 前提已变化, 资源失败 };
    方法谱系判断状态 读取缺失方法来源保护(稳定编码,std::optional<新缺失方法信息>&,
        std::vector<基础联合节点快照>&) const noexcept;
    enum class 模拟学习作用配对状态 : std::uint8_t {
        成立, 不成立, 输入拒绝, 未支持, 依赖未就绪, 错型, 结构不一致, 前提已变化, 资源失败
    };
    模拟学习作用配对状态 判断模拟学习记录作用配对保护(稳定编码,稳定编码,
        std::vector<基础联合节点快照>&) const noexcept;
    方法谱系判断状态 判断学习记录方法归属保护(稳定编码,稳定编码,
        std::vector<基础联合节点快照>&) const noexcept;
    方法谱系判断状态 判断混合实例候选入口保护(稳定编码,稳定编码,
        std::vector<基础联合节点快照>&) const noexcept;
    方法谱系判断状态 判断方法定义父代保护(
        稳定编码 定义, 稳定编码 对照,
        std::vector<基础联合节点快照>& 证明) const noexcept;
    方法谱系判断状态 判断方法副本关系保护(稳定编码,稳定编码,bool 核实例根,
        std::vector<基础联合节点快照>&) const noexcept;
    struct 配对项保护读取结果 final {
        执行结构读取状态 状态 = 执行结构读取状态::入口拒绝;
        稳定编码 配对;
        std::vector<稳定编码> 项组;
        std::vector<基础联合节点快照> 完整保护组;
        稳定编码 所属方法{}, 结果确认宿主{};
        std::optional<新方法结果确认要求> 结果确认;
    };
    配对项保护读取结果 读取抽象方法配对项保护(稳定编码, bool 取条件, bool 按项 = false) const noexcept;
    struct 分支条件项保护读取结果 final {
        执行结构读取状态 状态 = 执行结构读取状态::入口拒绝;
        稳定编码 方法,分支;
        std::vector<稳定编码> 项组;
        std::vector<基础联合节点快照> 完整保护组;
    };
    分支条件项保护读取结果 读取分支条件项保护(稳定编码,bool 按项 = false) const noexcept;
    struct 模拟输入方案保护读取结果 final {
        执行结构读取状态 状态 = 执行结构读取状态::入口拒绝;
        稳定编码 方法;
        std::vector<std::pair<稳定编码,新方法模拟输入方案定义>> 方案组;
        std::vector<基础联合节点快照> 完整保护组;
    };
    模拟输入方案保护读取结果 读取模拟输入方案保护(稳定编码,bool 按方案 = false) const noexcept;
    // 学习发布基线（2026-11-09用户裁决）：结果按身份引用概念、认知允许漂移，只核①基线闭包读过的节点仍存在、
    // ②闭包内各方法除已学条件结果组外的结构不变。概念内容变化与他处引用增删不影响。
    // 节点存在性读取出现内部不一致等工程损坏时抛 std::logic_error；资源失败抛 std::bad_alloc。
    enum class 学习发布基线状态 : std::uint8_t { 成立 = 1, 已变化 };
    学习发布基线状态 核对学习发布基线(const 执行结构读取结果& 基线) const;
    // 完整复制内部结构及被调用方法闭包；不裁剪路径、不复制外部概念。
    新方法复制结果 复制方法(稳定编码 来源方法节点) noexcept;
    新方法混合实例结果 建立混合方法实例(
        const std::vector<稳定编码>& 来源方法节点组) noexcept;
    // 旧单方法副本根投影为一个候选；混合根本身不是可调用方法。
    std::optional<新方法混合实例信息> 获取混合方法实例(
        稳定编码 实例根节点) const noexcept;
    新方法实例配对结果 查询实例条件结果(
        稳定编码 实例根节点) const noexcept;
    bool 是方法节点(稳定编码 节点) const noexcept;
    // 只读识别退役结算家族，包含实例来源及父代；坏引用/环属于工程故障。
    新方法候选结果 查询候选方法(
        const 新方法候选查询& 查询) const noexcept;

    新方法操作状态 修改启用状态(
        稳定编码 方法节点,
        新方法启用状态 新状态) noexcept;

    新方法结构节点结果 添加组合步骤(
        const 新方法组合步骤添加请求& 请求) noexcept;
    新方法操作状态 设置组合入口步骤(
        稳定编码 组合方法节点,
        稳定编码 步骤节点) noexcept;
    新方法结构节点结果 添加结果转移(
        const 新方法结果转移添加请求& 请求) noexcept;

    // 形成一次调用期只读视图。这里仅绑定并校验实时节点，不复制当前值。
    新方法参数场景结果 建立参数场景(
        稳定编码 方法节点,
        std::vector<新方法参数角色绑定> 角色绑定组,
        const 新内部治理对象读取接口* 治理对象读取 = nullptr,
        const 新服务要求材料读取接口* 服务要求读取 = nullptr,
        std::optional<新方法任务成员绑定> 任务成员绑定 = {},
        std::optional<稳定编码> 执行分支 = {},
        std::shared_ptr<新本能需求运行接口> 需求运行 = {},
        std::shared_ptr<新本能词典运行接口> 词典运行 = {},
        std::shared_ptr<新本能词条归类运行接口> 词条归类运行 = {}) const noexcept;
    新方法参数场景结果 建立本能登记参数场景(
        std::vector<新方法参数角色绑定> 角色绑定组) const noexcept;
    // 服务需求两入口的登记专用空容器，不放入任何运行实参。
    新方法参数场景结果 建立服务需求登记参数场景() const noexcept;
    新方法参数场景结果 建立模拟参数场景(
        稳定编码 方法节点,
        std::vector<新方法参数角色绑定> 绑定,
        std::shared_ptr<新方法模拟运行接口> 模拟,
        std::optional<新方法任务成员绑定> 任务成员绑定 = {},
        std::optional<稳定编码> 执行分支 = {}) const noexcept;

    // 只在参数场景已经由本方法建立且方法仍启用时解析登记名并调用一次。
    // 本函数不建立任务执行实例，不判断需求满足，也不自动重试现实动作。
    新方法本能调用结果 调用本能函数(
        稳定编码 方法节点,
        const 方法参数场景& 参数场景) const noexcept;

    // 依正式有序规格核验各位置的存在/特征引用，不依赖任务或固定参数数量。
    新方法直接调用身份 建立直接调用身份(
        稳定编码 方法节点, const std::vector<新方法参数角色绑定>&,
        稳定编码 现实场景, 稳定编码 外设场景);
    std::optional<新方法直接调用身份> 读取直接调用身份(稳定编码,
        std::vector<基础联合节点快照>* 只读保护 = nullptr) const;
    void 绑定直接调用动作(稳定编码 调用, 稳定编码 动作);
    void 收束直接调用身份(稳定编码 调用);

private:
    friend class 新_自我线程类;
    using 调用核准=std::function<bool(const 方法参数场景&,std::optional<稳定编码>,
        std::optional<稳定编码>,const std::optional<新方法任务成员绑定>&)>;
    // 装配时冻结。端口只持有弱引用；无当次核准时拒绝实际调用。
    调用核准 函数核准_;
    std::vector<新缺失方法信息> 查询缺失方法列表内部(稳定编码,std::vector<基础联合节点快照>*) const noexcept;
    // METHOD-LEARN-STATE：方法owner统一入口（学习发布与启用修改形成方法状态、动态、治理动作并交付因果）。
    void 确保方法状态治理结构已加锁();
    void 确保方法配对数特征已加锁(稳定编码 方法节点);
    void 校准方法配对数特征已加锁(稳定编码 方法节点);
    std::pair<稳定编码, 稳定编码> 读取治理执行主体已加锁() const;
    稳定编码 发布方法学习记录已加锁(const 新方法虚拟存在引用&, 新方法学习种类,
        新方法状态特征种类, 稳定编码 特征, std::int64_t 前值, std::int64_t 后值,
        稳定编码 前状态, std::int64_t 动作时间, const std::vector<稳定编码>& 来源材料);
    void 形成方法状态变化已加锁(const 新方法虚拟存在引用&, 新方法学习种类,
        新方法状态特征种类, 稳定编码 特征, std::int64_t 前值, std::int64_t 后值,
        稳定编码 前状态, std::int64_t 动作时间, const std::function<void()>& 提交,
        const std::vector<稳定编码>& 来源材料);
    void 同步方法配对数状态已加锁(稳定编码 方法节点, 新方法学习种类,
        const std::vector<稳定编码>& 来源材料);
    void 学习前确保配对数特征(稳定编码 方法节点) noexcept;
    void 学习后形成方法状态(稳定编码 方法节点, 新方法学习种类,
        const std::vector<稳定编码>& 来源材料) noexcept;
    void 发出方法状态通知() noexcept;
    新方法学习发布结果 融合模拟条件结果内部(稳定编码 方法节点, 稳定编码 新配对节点,
        std::vector<稳定编码>* 被替换配对组) noexcept;
    新方法学习发布结果 发布尝试条件结果内部(const 新尝试补全候选& 候选) noexcept;
    新方法操作状态 修改启用状态内部(稳定编码 方法节点, 新方法启用状态 新状态) noexcept;
    新方法建立结果 退役旧网页本能登记内部(const std::string& 登记名) noexcept;
    新方法建立结果 确保本能方法登记内部(const std::string& 登记名,
        const 新方法知识建立请求& 请求) noexcept;
    // 方案D（2026-11-12用户裁决，R119）：已登记本能方法只在参数范围上与函数声明不同时，就地修订参数范围
    // （含来源方法族），删除与新规格不相容的旧配对，并经方法状态统一入口同步配对数。
    新方法建立结果 修订本能参数范围已加锁(const 新方法信息& 根方法,
        const std::vector<新方法参数规格>& 新规格组);
    新方法学习发布结果 追加条件结果内部(稳定编码 方法节点,
        const std::vector<新方法条件结果定义>& 新配对定义组,新方法知识来源种类 来源,
        const 执行结构读取结果* 学习基线 = nullptr,
        const 新方法选择经验* 选择 = nullptr) noexcept;
    // 仅任务治理可提交已独读 X、A 的选择验证。选择知识不进入普通候选。
    std::optional<新方法信息> 读取选择方法() const;
    void 完善选择方法(const 新方法选择经验& 经验);
    // 仅供任务同一准备批使用，批末仍须核同完整方法闭包。
    新方法参数特征声明读取结果 读取存在参数特征声明内部(
        稳定编码, std::optional<稳定编码>, std::uint32_t, 稳定编码, const 新方法信息*) const noexcept;
    friend class 新_任务类;
    // 只在一次全量调度调用栈上持有。正式信息、词条端口沿用应用装配期。
    struct 调度参数端口 {
        const 正式信息参数读取接口* 正式信息;
        const 新_词类* 词条;
        std::shared_ptr<新本能字段询问运行接口> 字段询问;
    };
    调度参数端口 读取调度参数端口() const;
    新方法参数场景结果 建立参数场景内部(
        const 新方法信息* 已读方法, const 调度参数端口* 端口,
        稳定编码 方法节点, std::vector<新方法参数角色绑定> 角色绑定组,
        const 新内部治理对象读取接口* 治理对象读取,
        const 新服务要求材料读取接口* 服务要求读取,
        std::optional<新方法任务成员绑定> 任务成员绑定, std::optional<稳定编码> 执行分支,
        std::shared_ptr<新本能需求运行接口> 需求运行,
        std::shared_ptr<新本能词典运行接口> 词典运行,
        std::shared_ptr<新本能词条归类运行接口> 词条归类运行) const noexcept;
    // 仅供一次全量调度在方法锁内复核未命中。保留全部成员，包括停用方法和副本。
    struct 调度方法头 final {
        稳定编码 方法, 头;
        std::vector<稳定编码> 特征类型;
    };
    using 调度方法头组 = std::vector<调度方法头>;
    bool 复核调度未命中已加锁(const 调度方法头组&, const std::vector<稳定编码>&, 稳定编码) const;
    // 没有独立操作概念的过程只能由持有原说明及其完整读据的调用者使用。
    static bool 符合声明作用域(const 执行结构读取结果&, const 待完善方法读回*);
    // 信息交付声明与直接作用于目标特征的候选取并集。仅供同轮读前筛选。
    struct 信息召回范围 final { std::optional<稳定编码> 直接目标; };
    新方法候选结果 查询候选方法内部(const 新方法候选查询&, 调度方法头组*,
        const 待完善方法读回* 所据说明=nullptr, std::vector<新方法信息>* 本次候选定义=nullptr,
        std::optional<信息召回范围> 信息范围=std::nullopt) const noexcept;
    // 仅标记本次私有准备是否已经完整交付，不作为长期业务状态。
    struct 方法虚拟存在准备 final {
        新方法虚拟存在读回 信息;
        bool 完整准备 = false;
    };
    void 核验治理组织就绪() const;
    方法虚拟存在准备 准备方法虚拟存在(
        稳定编码 方法, 稳定编码 虚拟存在, std::int64_t 启用);
    void 核验方法私有材料未消费(const 方法虚拟存在准备&,
        std::optional<新方法治理场景信息> 本批场景 = std::nullopt) const;
    void 清理未绑定方法特征(const 方法虚拟存在准备&) noexcept;
    void 同步方法专属概念(const 新方法虚拟存在引用&) noexcept;
    新方法操作状态 准备新方法最终发布保护(const 新方法知识建立请求&,
        const 方法虚拟存在准备&,基础节点组追加请求&,const std::string*);
    新方法建立结果 发布方法结构(const 新方法知识建立请求&,
        const std::string* 登记名, const 新方法信息* 替代父代 = nullptr,
        const std::vector<基础联合节点快照>* 初始必要保护 = nullptr,
        const std::vector<新方法组合步骤信息>* 步骤 = nullptr,
        const std::vector<组合结果去向>* 去向 = nullptr,bool 选择知识=false) noexcept;
    void 回收本批方法图(const std::vector<稳定编码>& 节点,
        const std::vector<稳定编码>& 字段,
        const std::vector<方法虚拟存在准备>& 虚拟组,
        bool 已发布) noexcept;
    enum class 新方法实例条件覆盖状态 : std::uint8_t {
        已覆盖 = 1, 无变化, 入口拒绝, 来源已变化,
        值域不支持, 资源失败, 已生效但结构不一致, 结构不一致
    };
    struct 新方法实例条件覆盖结果 final {
        新方法实例条件覆盖状态 状态 = 新方法实例条件覆盖状态::入口拒绝;
        bool 已生效 = false;
        std::optional<新方法条件结果信息> 当前配对;
    };
    新方法实例条件覆盖结果 覆盖实例配对条件值域(
        稳定编码 实例根节点, 稳定编码 方法节点,
        const 新方法条件结果信息& 预期配对,
        const std::vector<特征概念I64闭区间>& 所需条件域组) noexcept;

    enum class 新方法实例交付状态 : std::uint8_t {
        已采用 = 1, 未采用, 采用状态不明
    };
    enum class 新方法实例增补状态 : std::uint8_t {
        已扩充 = 1, 精确重复, 入口拒绝, 尚未初始化,
        实例不存在, 来源方法不存在, 来源无法对齐,
        结构不一致, 资源失败, 未采用, 发布结果未知
    };
    struct 新方法实例增补结果 final {
        新方法实例增补状态 状态 = 新方法实例增补状态::入口拒绝;
        std::optional<稳定编码> 实例根节点;
    };
    新方法实例增补结果 扩充并交付混合方法实例(
        稳定编码 预期旧实例根,
        const std::vector<稳定编码>& 候选抽象方法组,
        const std::function<新方法实例交付状态(稳定编码)>& 采用) noexcept;
    新方法混合实例结果 建立并交付混合方法实例(
        const std::vector<稳定编码>& 来源方法节点组,
        const std::function<新方法实例交付状态(稳定编码)>& 采用) noexcept;
    新方法复制结果 复制方法闭包(
        const std::vector<稳定编码>& 来源方法节点组, bool 混合,
        const std::function<新方法实例交付状态(稳定编码)>& 采用 = {}) noexcept;

    新_存在类& 存在服务_;
    const 新_词类* 词条读取_ = nullptr;
    新_场景类& 场景服务_;
    新_特征值类& 特征值服务_;
    新_特征类& 特征服务_;
    概念_存在类& 存在概念服务_;
    概念_特征类& 特征概念服务_;
    新_状态类& 状态服务_;
    const 正式信息参数读取接口* 正式信息读取_ = nullptr;
    std::shared_ptr<新本能字段询问运行接口> 字段询问运行_;
    std::weak_ptr<新本能字段询问运行接口> 退役字段询问运行_;
    新方法治理世界协作接口* 内部治理世界_ = nullptr;
    bool 治理组织已就绪_ = false;
    std::function<std::optional<稳定编码>()> 治理执行主体读取_;
    std::function<void(稳定编码)> 方法状态就绪通知_;
    std::vector<稳定编码> 待发方法状态通知_;
};

} // namespace 海中鱼巣
