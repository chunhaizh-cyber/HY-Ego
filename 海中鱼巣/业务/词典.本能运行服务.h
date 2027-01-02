#pragma once

#include "新_世界树类.h"
#include "世界树.词典组合.h"
#include <mutex>
#include <map>
#include "../领域/结构.方法.h"
#include "../领域/本能词典.运行接口.h"

namespace 海中鱼巣 {

class 离线词典数据源;
struct 重构_词典读口;
struct 重构_查词实参 {
    重构_词条身份 词;
    重构_特征身份 材料;
    重构_存在身份 资源,执行者;
    重构_特征身份 批次,定位;
};
// 仅为本次条件取材。既不是执行凭据，也不是查询记录。
struct 重构_查词输入结果 : 重构_结构回执 {
    struct 取材 {
        重构_词条键 原键;
        std::string 源语种,查询词面,批次;
        基础数据::变化组 保护;
    };
    std::optional<取材> 信息;
};
struct 重构_定向查词输入 {
    基础数据::稳定码 方法;
    重构_查词实参 参数;
    重构_词条键 键;
    基础数据::稳定码 所在场景,来源场景;
    std::string 批次;
};
struct 重构_查词工作环境 {
    const 重构_词典读口& 环;
    重构_特征值类& 值;
    const 重构_加工服务& 加工;
    const 重构_方法类& 方法;
    const 重构_先天概念类& 图;
    const 重构_词条类& 词条;
    const 重构_词典材料类& 材;
    重构_概念身份 词域,材料型;
    基础数据::稳定码 语言场景,释义语言;
    std::shared_ptr<const 离线词典数据源> 包;
    std::string 原包;
};
class 新_外设世界树类;
class 新_任务管理线程类;
class 新_任务类;
class 新_需求类;
class 词典材料类;
class 新_模拟世界类;
struct 新词典任务执行依赖 final {
    新_任务类& 任务;
    新_需求类& 需求;
    新_词类& 词条;
    新_语言类& 语言;
    新_动态类& 动态;
    新_场景类& 场景;
    词典材料类& 材料;
    稳定编码 材料组织, 释义语言;
};

// 应用持有来源及运行服务；解除场景接收并等待调用退出后才能销毁所借用owner。
class 词典本能运行服务 final : public 新自我场景资源接收接口,
                              public 新词典登记端口,
                              public 新本能词典任务参数工厂 {
public:
    static 重构_查词输入结果 核学习输入(新_基础数据集&,const 重构_词典读口&,
        const 重构_方法类&,const 重构_先天概念类&,const 重构_词条类&,
        重构_概念身份,重构_概念身份,const 重构_定向查词输入&,const 离线词典数据源&) noexcept;
    static 重构_查词输入结果 核查词实参(新_基础数据集&,const 重构_词典读口&,
        const 重构_方法类&,const 重构_先天概念类&,const 重构_词条类&,
        重构_概念身份 词域,重构_概念身份 材料型,基础数据::稳定码 所在场景,基础数据::稳定码 外设场景,
        const 重构_查词实参&,const 离线词典数据源&) noexcept;
private:
    // 任务所有者核 X 及主动作。只处理已发生动作的接收和首次材料参与，不单独提交 Q。
    friend class 重构_任务承接;
    friend class 新_任务工作线程类;
public:
    class 本次查阅 final {
        friend class 重构_任务承接;
        friend class 新_任务工作线程类;
        std::mutex 锁;
        基础数据::稳定码 执行{},主动作{};
        friend class 词典本能运行服务;
        重构_世界树词典组合::批据 批;
        std::map<基础数据::稳定码,重构_世界树词典组合::批据> 子批;
        bool 已取得副本() const noexcept {return 批.有副本();}
    public:
        本次查阅()=default;
    };
private:
    struct 递归定位 {
        基础数据::稳定码 消息{};
        std::int64_t 行{},起{},止{};
    };
    static 重构_查询结果 查递归词段(本次查阅&,const 重构_查词工作环境&,
        const 重构_语言类&,const struct 重构_查阅回执&,const 重构_词条键&,
        基础数据::稳定码,std::span<const 递归定位>) noexcept;
    static 重构_查询结果 接收本次查阅(本次查阅&,const 重构_词典读口&,重构_特征值类&,
        const 重构_加工服务&,const 重构_查询来源&,const 重构_查词输入结果::取材&,
        const std::string&,const std::shared_ptr<const 离线词典数据源>&) noexcept;
    static bool 准备首次持有(const 重构_词典读口&,const 重构_词典材料类&,基础数据::稳定码,
        基础数据::稳定码,const 重构_定向查词输入&,const 重构_查词输入结果::取材&,
        const 重构_查询来源&,const 重构_查询记录&,基础数据::变化组&,
        std::optional<基础数据::端点>&,重构_结构回执&);
    static 重构_查词输入结果 核查询词条(const 重构_方法类&,const 重构_先天概念类&,
        const 重构_词条类&,重构_概念身份,重构_词条身份,重构_概念身份,重构_特征身份,
        const 离线词典数据源&,std::string_view) noexcept;
public:
    词典本能运行服务(新_世界树类&, 新_外设世界树类&, 新_方法类&,
        新_特征类&, 新_特征值类&, 新_任务管理线程类&, 新词典任务执行依赖);
    ~词典本能运行服务();
    词典本能运行服务(const 词典本能运行服务&) = delete;
    词典本能运行服务& operator=(const 词典本能运行服务&) = delete;

    // 仅装配期使用；空来源仍允许登记方法规格，不创建可用入口。
    void 初始化来源(const 新词典登记配置&, std::shared_ptr<const 离线词典数据源>, std::string 原包标识);
    新词典运行状态 保障当前场景词典入口();
    void 接收自我场景就绪() noexcept override;
    void 关闭() noexcept;
    std::optional<新词典登记配置> 读取登记材料() const noexcept override;
    新词典运行状态 配置隔离词典运行(const std::shared_ptr<新_模拟世界类>&,概念_特征类&);
    新方法建立结果 确保方法登记(const 新方法知识建立请求&) noexcept override;

    bool 支持任务方法(稳定编码) const noexcept override;
    新词典学习来源读取结果 读取定向学习来源(稳定编码) const noexcept override;
    新词典运行状态 读取学习词典依据(const 新词条信息&, 稳定编码 Q,
        std::shared_ptr<const 新学习词典依赖>&) const override;
    新词典任务参数场景结果 建立任务参数场景(const 新本能词典任务参数请求&,
        const 新内部治理对象读取接口*, std::optional<新方法任务成员绑定>) override;
    新词典任务参数场景结果 取得任务续接参数场景(稳定编码) override;
    新词典推进收束读取结果 读取任务推进收束(稳定编码) const noexcept override;

private:
    struct 实现;
    std::shared_ptr<实现> 实现_;
};

} // namespace 海中鱼巣

namespace 海中鱼巣 {
struct 重构_查词调用 {
    const 重构_查词工作环境& 环境;
    词典本能运行服务::本次查阅 上下文;
};
}
