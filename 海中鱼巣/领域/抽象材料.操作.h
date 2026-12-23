#pragma once
#include "新_本能函数管理类.h"
#include <array>

namespace 海中鱼巣 {
class 新_模拟世界类;
struct 新教学精确配对;
class 新_方法类;
class 新_场景类;
struct 新世界事实服务引用;
class 动作方法定义只读提供者;

enum class 材料操作 : std::size_t { 有序取项, 单项标记, 单项对应, 合并引用, 终项取材 };
enum class 材料进展 : std::int64_t { 已交付=1, 处理完毕, 对应不足, 缺空项 };
struct 材料出现 final {
    稳定编码 范围;
    std::size_t 起{},止{};
    std::string 原文;
    friend bool operator==(const 材料出现&,const 材料出现&)=default;
};
struct 材料步骤读据 final {
    稳定编码 方法,调用,动作,特征,结果组,配对,结果节点;
    std::int64_t 操作前态{};
    材料进展 进展{};
    std::optional<材料出现> 取得;
    std::vector<稳定编码> 成员;
    std::vector<std::pair<稳定编码,材料出现>> 对应;
};

// 一张加工场景内的工作材料。模拟样例仅在这张纸的生命周期内可引用。
class 抽象材料加工 final {
public:
    static 新本能函数登记状态 登记函数() noexcept;
    // 仅读取本次授权加工范围的能力。装配不授予执行许可，实际调用仍需核验 X。
    static bool 本次已装配(稳定编码 操作,const std::vector<新方法信息>& 闭包);
    static std::array<新方法信息,5> 确保登记(新_方法类&,新世界事实服务引用&);
    抽象材料加工(新_方法类&,新世界事实服务引用&,const 动作方法定义只读提供者&,
        新_场景类&,稳定编码 加工场景,稳定编码 计量依据,
        std::vector<材料出现> 顺序,std::optional<材料出现> 空项);
    ~抽象材料加工();
    抽象材料加工(const 抽象材料加工&)=delete;
    抽象材料加工& operator=(const 抽象材料加工&)=delete;
    // 角色按来源出现建组。以组身份取材，不能把外部成员直接塞入工作区。
    稳定编码 新组(const 材料出现& 来源,std::size_t 角色);
    void 绑定已有成员(稳定编码 组,稳定编码 来源场景,const std::vector<稳定编码>& 成员);
    材料步骤读据 模拟一步(材料操作,稳定编码 组,std::optional<稳定编码> 另一组={});
    // 由已核正式方法身份查本次登记，仅读取单组输入的工作材料。
    材料步骤读据 模拟已知步骤(稳定编码 方法,稳定编码 组);
private:
    friend class 方法问题学习服务;
    inline static thread_local 抽象材料加工* 当前执行_{};
    void 绑定本次操作(稳定编码);
    材料步骤读据 执行组合(class 新_任务类&,const struct 新任务治理本能执行请求&,
        const std::vector<稳定编码>&,const 新教学精确配对&,std::vector<材料步骤读据>&,
        稳定编码,稳定编码,稳定编码&,稳定编码&);
    材料步骤读据 按闭包调用(稳定编码,const std::vector<稳定编码>&,const 新教学精确配对&,
        std::int64_t,std::vector<材料步骤读据>&);
    材料步骤读据 执行一步(材料操作,稳定编码,std::optional<稳定编码>);
public:
    void 使用模拟学习(class 模拟学习服务&);
private:
    struct 工作;
    std::unique_ptr<工作> 数据_;
    template<材料操作 操作> static 新本能函数本次条件结果对 入口(const 方法参数场景&) noexcept;
};
}
