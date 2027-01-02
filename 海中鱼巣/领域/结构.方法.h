#pragma once
#include "结构.定键.h"
#include "结构.特征概念.h"
#include "结构.词条.h"

namespace 海中鱼巣 {
enum class 重构_规格位置类 { 存在 = 1, 特征, 其它, 词条 };
struct 重构_参数规格布局 {
    std::size_t 序号{};
    基础数据::稳定码 规格{}, 信息类型{}, 范围概念{};
    重构_规格位置类 类别{};
    std::optional<std::vector<基础数据::稳定码>> 必需特征类型组;
    std::optional<std::size_t> 所属存在位置;
};
struct 重构_方法规格布局 {
    基础数据::稳定码 方法{}, 虚拟存在{}, 反指方法{};
    std::optional<std::vector<重构_参数规格布局>> 参数;
};
struct 重构_规格布局结果 : 重构_结构回执 { std::optional<std::size_t> 失败位置; };
struct 重构_方法组织 {
    基础数据::稳定码 组织根, 缺失列表;
    bool operator==(const 重构_方法组织&) const = default;
};
struct 重构_方法组织结果 : 重构_结构回执 { std::optional<重构_方法组织> 信息; };
enum class 重构_方法成员类 { 已登记, 待完善头, 缺失头 };
struct 重构_方法成员结果 : 重构_结构回执 {
    std::optional<std::vector<基础数据::稳定码>> 成员;
};
enum class 重构_方法学习种类 : std::int64_t {
    模拟发布 = 1, 尝试补全, 融合, 启用修改, 规格修订删除, 选择验证
};
struct 重构_方法变化选择 {
    重构_方法学习种类 学习;
    重构_治理类型来源 特征;
    bool operator==(const 重构_方法变化选择&) const = default;
};
struct 重构_方法变化定义 {
    重构_方法变化选择 选择;
    基础数据::稳定码 治理根, 定义, 角色;
    重构_概念身份 规格;
    bool operator==(const 重构_方法变化定义&) const = default;
};
struct 重构_方法变化组结果 : 重构_结构回执 { std::vector<重构_方法变化定义> 定义组; };
struct 重构_方法变化结果 : 重构_结构回执 { std::optional<重构_方法变化定义> 信息; };
class 重构_先天概念类;
struct 重构_词条实参结果 : 重构_结构回执 {
    std::optional<重构_词条信息> 信息;
    std::vector<重构_非标量来源> 必需来源;
    基础数据::变化组 保护;
};
struct 重构_规格定位结果 : 重构_结构回执 {
    std::optional<重构_登记定位> 方法;
    std::optional<重构_参数规格布局> 规格;
};
struct 重构_方法头命中 {
    重构_登记定位 定位;
    std::string 绑定;
    bool 索引命中{};
};
struct 重构_方法头范围 : 重构_结构回执 {
    std::optional<std::vector<重构_方法头命中>> 方法;
};
class 重构_方法类 final {
    friend class 重构_方法登记;
    friend class 新_自我线程类;
    friend class 新_任务管理线程类;
    bool 核缺失头(基础数据::稳定码,std::span<const 基础数据::稳定码>,基础数据::变化组&,重构_结构回执&) const;
    std::array<基础数据::稳定码,6> 缺失键_{};
    重构_结构回执 受理查无(const struct 重构_服务查找回执&,基础数据::变化组&,
        基础数据::稳定码&,bool) const noexcept;
    bool 定位动作头(新_基础数据集&,std::span<const 基础数据::稳定码>,重构_登记定位&,
        基础数据::稳定码&,基础数据::变化组&,重构_结构回执&) const;
    static std::string 绑定键(std::string_view);
    重构_登记定键 登记_;
    static 重构_结构结论 核登记(const 重构_登记节点&);
public:
    重构_词条实参结果 核交词条实参(const 重构_先天概念类&,const 重构_词条类&,
        重构_概念身份 范围,重构_词条身份,std::span<const 重构_概念身份> 必需,
        std::optional<重构_特征身份> 所属={}) const noexcept;
    重构_结构回执 初始化登记(重构_引导方式) noexcept;
    重构_登记结果 发布(const 重构_登记节点&, const 重构_登记所有者*) const noexcept;
    重构_方法头范围 按涉及类型定位(const 新_基础数据集&,const 重构_特征概念类&,基础数据::稳定码,bool 核全域=false) const noexcept;
    重构_登记定位结果 按登记码定位(基础数据::稳定码) const noexcept;
    重构_登记定位结果 按登记名查询(std::string_view) const noexcept;
    重构_规格定位结果 按位置读取规格(基础数据::稳定码,std::size_t) const noexcept;
    重构_登记结果 按码读取(基础数据::稳定码, const 重构_登记所有者*) const noexcept;
private:
    std::array<基础数据::稳定码,27> 条件键_{};
    std::array<基础数据::稳定码,11> 实例键_{};
    std::array<基础数据::稳定码,6> 治理键_{};
    bool 治理就绪_{}, 可登记_{};
    重构_方法变化组结果 变化定义(const 重构_特征概念类&, std::span<const 重构_方法变化选择>, bool) const noexcept;
    新_基础数据集& 库_;
    std::array<基础数据::稳定码,10> 键_{};
    bool 就绪_{};
    bool 核组织(基础数据::读取请求&, 基础数据::读取结果&, 重构_结构回执&) const;
public:
    bool 同库(const 新_基础数据集& 库) const noexcept { return &库==&库_; }
    explicit 重构_方法类(新_基础数据集& 库) noexcept : 库_(库) {}
    重构_方法类(const 重构_方法类&) = delete;
    重构_方法类& operator=(const 重构_方法类&) = delete;
    重构_方法组织结果 初始化(重构_引导方式) noexcept;
    重构_结构回执 初始化治理(重构_引导方式) noexcept;
    重构_方法变化组结果 建立或取得变化定义组(const 重构_特征概念类&) noexcept;
    重构_方法变化结果 读取变化定义(const 重构_特征概念类&, 重构_方法变化选择) const noexcept;
    重构_方法变化结果 按码读取变化定义(const 重构_特征概念类&, 基础数据::稳定码) const noexcept;
    重构_方法组织结果 读取组织() const noexcept;
    重构_方法成员结果 读取成员(重构_方法成员类) const noexcept;
    // 参数按原序号核验，不对位置排序或按概念去重。
    static 重构_规格布局结果 核规格布局(const 重构_方法规格布局&) noexcept;
};
} // namespace 海中鱼巣
