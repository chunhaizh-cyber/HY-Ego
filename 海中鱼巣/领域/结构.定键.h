#pragma once

#include "结构.特征值.h"
#include <new>
#include <map>
#include <span>
#include <stdexcept>

namespace 海中鱼巣 {
enum class 重构_结构结论 {
    就绪, 已读, 新建, 复用, 未初始化, 输入非法, 未找到, 非本类, 材料缺失,
    重复, 损坏, 前提变化, 引用冲突, 并发冲突, 资源失败, 停门, 保存故障,
    发布未定, 已发表读回失败, 内部不一致, 范围未开放
};
enum class 重构_结构步骤 { 输入, 定位, 核验, 封存, 发布, 独读, 交付 };
struct 重构_结构回执 {
    重构_结构结论 状态 = 重构_结构结论::内部不一致;
    重构_结构步骤 步骤 = 重构_结构步骤::输入;
    std::optional<基础数据::回执> 底座;
    std::optional<基础数据::发布结果> 发表;
    std::optional<重构_结构结论> 读回原因;
};

// 单次联合读的局部预期。外部只能请求各结构类取证和最终复核。
class 重构_根读证 final {
    friend class 重构_概念类;
    friend class 重构_场景类;
    enum class 进度 { 初始, 四根已取, 世界已取, 已结束 };
    新_基础数据集& 库_;
    基础数据::变化组 联_;
    进度 当前_ = 进度::初始;
public:
    explicit 重构_根读证(新_基础数据集& 库) noexcept : 库_(库) {}
    重构_根读证(const 重构_根读证&) = delete;
    重构_根读证& operator=(const 重构_根读证&) = delete;
    重构_结构回执 复核() noexcept;
};

// 直属子项按原序表达。数值只保存所属位置、参数位置或方向，不装稳定码。
enum class 重构_登记种 { 方法, 方法虚拟存在, 存在规格, 特征规格, 其它规格, 必需特征, 条件, 条件项, 结果, 结果项, 被认知需求, 任务, 任务虚拟存在, 词条规格 };
enum class 重构_登记栏 { 函数绑定, 出处, 作用域, 动作, 参数映射, 共同约束, 登记结果, 信息类型, 范围概念, 特征类型, 条件定义, 对象, 判定定义, 值域, 时间约束, 联合约束, 主体, 目标, 比较关系, 建立需求, 表达需求 };
inline constexpr const char* 重构_表达需求类型键="HY-Ego/7240/表达需求类型/v1";
struct 重构_登记节点 {
    重构_登记种 类别{};
    基础数据::稳定码 身份{};
    std::map<重构_登记栏, 基础数据::稳定码> 引用;
    std::optional<std::int64_t> 数值;
    std::vector<重构_登记节点> 子项;
    bool operator==(const 重构_登记节点&) const = default;
    bool 核栏(std::initializer_list<重构_登记栏> 必, std::initializer_list<重构_登记栏> 可={}) const noexcept;
};
struct 重构_登记结果 : 重构_结构回执 {
    std::optional<重构_登记节点> 信息;
    std::optional<基础数据::稳定码> 启用或状态特征;
};

// 所有者只读核验，成功返回就绪。不得独立发布。被认知D须同组挂概念，M/T须交Vm启用或Vt状态F。
// 由正式所有者核原定义和所属关系。首建按先序提供各节点局部槽。
// 附属组仅追加本所有者事实，局部位置按起位计算。复用和独读仅交原记录前提。
struct 重构_登记所有者 {
    virtual ~重构_登记所有者() = default;
    virtual 重构_结构结论 核交(新_基础数据集&, const 重构_登记节点&,
        std::span<const 基础数据::本片位置>, std::size_t 起位, 基础数据::变化组& 附属组,
        std::optional<基础数据::端点>& 启用或状态特征) const = 0;
};
class 重构_方法类;
class 重构_需求类;
class 重构_任务类;
// 身份投影不承诺规格、治理状态或业务资格。只读定位不替代完整 owner 核交。
struct 重构_登记定位 {
    重构_登记种 类别{};
    基础数据::稳定码 实体{},定位引用{};
    std::optional<基础数据::稳定码> 虚拟存在;
    bool 表达来源{};
    bool operator==(const 重构_登记定位&) const = default;
};
struct 重构_登记定位结果 : 重构_结构回执 { std::optional<重构_登记定位> 信息; };
class 重构_登记定键 final {
    friend class 重构_任务承接;
    friend class 重构_方法类;
    friend class 重构_需求类;
    friend class 重构_任务类;
    using 码 = 基础数据::稳定码;
    using 核法 = 重构_结构结论 (*)(const 重构_登记节点&);
    新_基础数据集* 库_{};
    重构_登记种 根类_{};
    重构_登记栏 定位_{};
    核法 核_{};
    std::map<重构_登记种, 码> 类_;
    std::map<重构_登记栏, 码> 栏_;
    码 类型_{}, 数值_{}, 组织_{}, 成员_{};
    重构_结构回执 初始化(新_基础数据集&, 重构_引导方式, 重构_登记种,
        重构_登记栏, 核法, 码 = {}, 码 = {}) noexcept;
    重构_登记定位结果 定位(码,码,const char* 绑定键=nullptr,基础数据::变化组* 共同=nullptr) const noexcept;
    重构_登记结果 办(码, const 重构_登记节点*, const 重构_登记所有者*,基础数据::变化组* 联读=nullptr) const noexcept;
};

namespace 定键内部 {
using 判 = 重构_结构结论;
using 步 = 重构_结构步骤;
using 答 = 重构_结构回执;
inline constexpr auto 类型标记 = "HY-Ego/4110/节点类型字段节点/v1";
判 映射失败(基础数据::结论) noexcept;
void 失败(答&, 判) noexcept;
template<class 结果, class 操作>
结果 受理(操作 执行) noexcept {
    结果 回;
    try { 执行(回); }
    catch (const std::bad_alloc&) { 失败(回, 判::资源失败); }
    catch (const std::length_error&) { 失败(回, 判::资源失败); }
    catch (...) { 失败(回, 判::内部不一致); }
    return 回;
}

基础数据::读取项 标记项(const char*);
bool 正确标记(const std::vector<基础数据::命中>&, const char*, const 基础数据::稳定码&, 答&);
bool 取(新_基础数据集&, const 基础数据::读取请求&, 基础数据::读取结果&, 答&);
bool 取保护(新_基础数据集&, const 基础数据::读取请求&, 基础数据::读取结果&,
    基础数据::变化组&, 答&);
bool 初始化键(新_基础数据集&, 重构_引导方式, std::span<const char* const>,
    std::span<基础数据::稳定码>, 答&, std::span<const std::size_t> 类型位 = {},
    std::span<const std::size_t> 有序位 = {});
基础数据::读取项 编号范围(基础数据::稳定码, std::string_view, std::vector<基础数据::同项条件> = {});
基础数据::稳定码 核编号(const std::vector<基础数据::命中>&, 基础数据::稳定码, std::string_view, 答&);
bool 核引用(const std::vector<基础数据::命中>&, const 基础数据::稳定码& 宿主,
    const 基础数据::稳定码& 键, const 基础数据::稳定码& 目标, 答&);
bool 准备发表(基础数据::变化组&,答&);
bool 同根复核(新_基础数据集&, const 基础数据::变化组&, 答&);
bool 核发表(基础数据::发布结果&&, std::size_t, 答&);
} // namespace 定键内部
} // namespace 海中鱼巣
