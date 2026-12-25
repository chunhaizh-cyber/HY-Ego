#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "新_状态类.h"
#include "新_特征值类.h"
#include "概念_特征类.h"
#include "概念_二次特征类.h"
#include "动作概念.只读投影合同.h"

namespace 海中鱼巣 {

class 概念_存在类;
class 新_方法类;
struct 新事实追加保护增量;

enum class 动态概念种类 : std::uint8_t {
    实例 = 1,
    聚合 = 2
};

// 定义类别与实例/共享抽象程度是不同维度。
enum class 动态概念定义类别 : std::int64_t { 变化 = 1, 动作 = 2 };

// 已采用的前、后值域由特征概念承载。缺少某一侧表示该侧没有值域约束。
struct 动态概念状态项 final {
    稳定编码 特征类型概念节点;
    std::optional<稳定编码> 前值域概念节点;
    std::optional<稳定编码> 后值域概念节点;
    // 实例概念保留准确时长；上位概念为空表示不限定具体时长。
    std::optional<std::int64_t> 相对纳秒;
    friend bool operator==(const 动态概念状态项&,
        const 动态概念状态项&) = default;
};

// 动态概念自身保存的可复用变化特征。实例概念保留来源状态；后续由
// 多个实例抽象出的概念可以省略具体来源，但类型、结果和值域仍须完整。
struct 动态概念特征项 final {
    std::int64_t 状态间位置 = 0;
    稳定编码 二次特征类型概念节点;
    // 实例概念保留准确结果；聚合概念只保存结果值域。
    std::optional<std::int64_t> 准确结果;
    稳定编码 结果值域概念节点;
    std::optional<稳定编码> 前来源状态节点;
    std::optional<稳定编码> 后来源状态节点;
    friend bool operator==(const 动态概念特征项&,
        const 动态概念特征项&) = default;
};

struct 动态概念信息 final {
    稳定编码 节点;
    动态概念种类 种类 = 动态概念种类::实例;
    std::optional<稳定编码> 对应动态节点;
    std::vector<动态概念状态项> 状态变化组;
    std::vector<动态概念特征项> 动态特征组;
    std::vector<稳定编码> 上位概念组;
    std::vector<稳定编码> 下位概念组;
    动态概念定义类别 定义类别 = 动态概念定义类别::变化;
    std::optional<动作概念定义> 动作定义;
    std::vector<稳定编码> 名称关系;
    // 显式模式的同一主体角色范围；实例的主体仍由原动态提供。
    std::optional<稳定编码> 主体范围;
    friend bool operator==(const 动态概念信息&,
        const 动态概念信息&) = default;
};
enum class 动作概念定义保护状态 : std::uint8_t { 已读取=1,概念不存在,前提已变化,待完善 };
struct 动作概念定义保护结果 final {
    动作概念定义保护状态 状态=动作概念定义保护状态::概念不存在;
    std::optional<动态概念信息> 信息;
    std::vector<基础联合节点快照> 完整保护组;
    // 7190 §1.2、5350 §2.4。精确声明链接不含经验、配对或本次执行资格。
    std::vector<稳定编码> 本能声明方法组;
};

enum class 动态概念操作状态 : std::uint8_t {
    已建立 = 1,
    已复用 = 2,
    已更新 = 3,
    无变化 = 4,
    无共同点 = 5,
    入口拒绝 = 6,
    状态不足 = 7,
    状态不一致 = 8,
    来源不足 = 9,
    特征概念不存在 = 10,
    值域概念不存在 = 11,
    概念不存在 = 12,
    层级不成立 = 13,
    会形成环 = 14,
    结构不一致 = 15,
    资源失败 = 16,
    状态数量不合法 = 17,
    已判断 = 18,
    前提变化 = 19
};

struct 动态概念建立结果 final {
    动态概念操作状态 状态 = 动态概念操作状态::入口拒绝;
    std::optional<稳定编码> 概念节点;
};

struct 动态概念聚合结果 final {
    动态概念操作状态 状态 = 动态概念操作状态::入口拒绝;
    std::optional<稳定编码> 聚合概念节点;
    std::vector<动态概念状态项> 共同状态变化组;
    std::vector<动态概念特征项> 共同动态特征组;
};

struct 动态概念包含结果 final {
    动态概念操作状态 状态 = 动态概念操作状态::入口拒绝;
    std::optional<bool> 包含;
};

// 全局基础数据集中的物理组织根。它不是动态概念。
extern 稳定编码 动态概念图根节点;

struct 待完善动态概念信息 final {
    稳定编码 节点,来源,词条;
    std::vector<稳定编码> 名称关系;
    基础联合节点快照 快照;
    bool 已明示动作 = false;
};
// 关联的物理读据只有概念对正式配对的引用。参数及适用限制沿同一配对和 M 读回。
enum class 动态实现状态 { 已读取, 尚无关联, 全部暂不可用, 待完善, 已关联, 已解除,
    无变化, 依据不符, 读取失败, 前提变化, 资源失败 };
struct 动态实现投影 final {
    稳定编码 概念, 方法;
    新方法有序参数规格 主体;
    新方法条件结果信息 分支;
    bool 实现已装配 = false;
    std::optional<新方法有序参数规格> 取材特征;
};
struct 动态实现读取结果 final {
    动态实现状态 状态 = 动态实现状态::读取失败;
    std::vector<动态实现投影> 关联组;
};

class 概念_动态类 final : public 正式概念身份读取接口 {
public:
    std::optional<待完善动态概念信息> 读取待完善动态概念(稳定编码 节点) const;
    std::optional<待完善动态概念信息> 按来源读取待完善动态概念(稳定编码 来源) const;
    std::optional<稳定编码> 建立或取得待完善动态概念(稳定编码 来源,稳定编码 词条,
        const std::vector<基础联合节点快照>& 保护,bool 已明示动作=false);
    std::optional<稳定编码> 按声明读取动作概念(稳定编码 来源) const;
    // 7190 §1：声明所有者先核操作依据及角色。原位补齐，不取得执行资格。
    动态概念建立结果 完善动作概念(const 待完善动态概念信息&,const 动作概念定义&) noexcept;
    概念_动态类(
        概念_特征类& 特征概念服务,
        const 新_特征值类& 特征值服务,
        概念_二次特征类& 二次特征概念服务,
        概念_存在类* 动作存在概念读取 = nullptr) noexcept;

    bool 初始化() noexcept;
    正式概念身份读取结果 读取正式概念身份保护(稳定编码) const noexcept override;

    // 7191 单原子有向变化，A 为后端，B 为前端。同一角色、同一特征，无实例和发生时间。
    动态概念建立结果 建立或取得变化模式(稳定编码 主体范围, const 动态概念状态项&,
        const 动态概念特征项&);
    动态实现状态 关联本能声明(稳定编码,稳定编码,const 动作概念定义&,const std::string&,const 新_方法类&);
    动态实现状态 关联实现(稳定编码 概念, 稳定编码 方法, 稳定编码 配对, const 新_方法类&);
    // 先天登记方明示该 M/P 实施哪个操作；不从历史调用或相似结果补签声明。
    动态实现状态 关联先天取材实现(稳定编码 概念, 稳定编码 方法, 稳定编码 配对,
        const 动作概念定义& 操作声明, const 新_方法类&);
    动态实现状态 解除实现(稳定编码 概念, 稳定编码 方法, 稳定编码 配对, const 新_方法类&);
    动态实现读取结果 按概念读取实现(稳定编码 概念, const 新_方法类&) const;
    动态实现读取结果 按方法读取关联概念(稳定编码 方法, const 新_方法类&) const;

    // 调用投影和取材声明入口。仅知词条时走待完善动态，不得在此补造 M。
    动态概念建立结果 建立或取得动作概念(const 动作概念定义&) noexcept;
    动态概念建立结果 建立或取得动作概念(const 动作概念定义&, 新事实追加保护增量&) noexcept;
    bool 是动作概念节点(稳定编码 节点) const noexcept;
    动作概念定义保护结果 读取动作概念定义保护(稳定编码) const noexcept;

    // 每个双状态原子动态先建立一个新的实例概念，不按内容相同复用。
    动态概念建立结果 建立实例动态概念(
        稳定编码 实际动态节点,
        const std::vector<新状态信息>& 有序状态组,const 特征存在成员读取接口* 实例读取) noexcept;

    // 复合动态的专属实例概念复制成员概念已经发布的状态变化材料，
    // 不持久引用成员实例概念，避免成员改用聚合概念后形成悬空关系。
    动态概念建立结果 建立复合实例动态概念(
        稳定编码 实际动态节点,
        const std::vector<稳定编码>& 有序成员动态概念组,
        const std::vector<动态概念特征项>& 跨特征时间特征组) noexcept;

    // 仅供动态建立失败或动态删除使用；调用前必须解除动态节点中的概念字段。
    bool 删除实例动态概念(
        稳定编码 实例概念节点,
        稳定编码 实际动态节点) noexcept;

    // 至少两个不同来源概念才可执行。状态变化项顺序、特征类型须一致；
    // 相对时间不一致时，上位概念不限定准确时长。
    动态概念聚合结果 聚合共同动态概念(
        const std::vector<稳定编码>& 来源概念组) noexcept;

    // 完整比较状态变化槽位和动态特征槽位；上位的值域必须逐项包含下位。
    动态概念包含结果 判断动态概念包含(
        稳定编码 上位概念节点,
        稳定编码 下位概念节点) const noexcept;

    // 返回当前物理组织中的全部可完整读回动态概念，稳定编码升序且去重。
    std::vector<稳定编码> 查询全部动态概念() const noexcept;

    // 保存调用方已经通过新版二次特征计算确认的完整特征组。同一内容
    // 重复保存无写入；概念已有不同特征组时拒绝静默覆盖。
    动态概念操作状态 保存动态特征(
        稳定编码 概念节点,
        const std::vector<动态概念特征项>& 动态特征组) noexcept;

    std::optional<动态概念信息> 获取动态概念(
        稳定编码 概念节点) const noexcept;
    std::optional<稳定编码> 读取状态变化项身份(稳定编码,std::size_t) const noexcept;
    std::optional<稳定编码> 读取动态二次特征项身份(稳定编码,std::int64_t,稳定编码) const noexcept;
    基础结构操作状态 读取实例动态二次特征完整保护(
        稳定编码 C, 稳定编码 Δ, bool& 是本实例,
        std::vector<动态概念特征项>& 组,
        std::vector<基础联合节点快照>& p) const noexcept;
    基础结构操作状态 读取动态二次特征项保护(稳定编码,稳定编码&,动态概念特征项&,
        std::vector<基础联合节点快照>&) const noexcept;
    特征概念规则状态 读取单段变化定义保护(稳定编码, std::optional<稳定编码>&, 动态概念状态项&,
        std::vector<动态概念特征项>&, std::vector<基础联合节点快照>&) const noexcept;
    基础结构操作状态 读取动态定义项保护(稳定编码,动态概念状态项&,
        std::vector<基础联合节点快照>&,稳定编码* 所属定义 = nullptr,
        std::size_t* 逻辑顺位 = nullptr) const noexcept;
    bool 是动态概念节点(稳定编码 节点) const noexcept;
    bool 是实例动态概念节点(稳定编码 节点) const noexcept;
    bool 是聚合动态概念节点(稳定编码 节点) const noexcept;
    基础节点组追加状态 判断登记上位动态概念保护(稳定编码 下,稳定编码 上,bool&,
        std::vector<基础联合节点快照>&) const noexcept;
    std::vector<稳定编码> 查询上位动态概念(
        稳定编码 概念节点) const noexcept;
    std::vector<稳定编码> 查询下位动态概念(
        稳定编码 概念节点) const noexcept;

private:
    动态概念建立结果 发布动作概念(const 动作概念定义&,新事实追加保护增量&,
        const 待完善动态概念信息*) noexcept;
    friend class 新_动态类;
    friend class 概念_名称关系类;
    基础片段封存结果 封存建立名称参与(
        const 基础节点组追加请求&, std::size_t 名称槽, 稳定编码 概念) const;
    基础片段封存结果 封存删除名称参与(稳定编码 概念, 稳定编码 名称) const;
    基础结构操作状态 删除实例概念及动态结构(
        稳定编码 实例概念节点, 稳定编码 实际动态节点,
        const std::vector<稳定编码>& 动态私有节点组,
        const std::vector<稳定编码>& 动态字段关系组,
        const std::vector<稳定编码>& 动态外部关系组) noexcept;
    概念_特征类& 特征概念服务_;
    const 新_特征值类& 特征值服务_;
    概念_存在类* 动作存在概念读取_ = nullptr;
    概念_二次特征类& 二次特征概念服务_;
};

} // namespace 海中鱼巣
