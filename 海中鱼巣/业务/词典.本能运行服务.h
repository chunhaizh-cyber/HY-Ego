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
class 词典本能运行服务 final {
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
};

} // namespace 海中鱼巣

namespace 海中鱼巣 {
struct 重构_查词调用 {
    const 重构_查词工作环境& 环境;
    词典本能运行服务::本次查阅 上下文;
    // 仅在本次正式命中并完成采用后，随回执移交独读的原 Q/I，不作活动批次缓存。
    std::optional<重构_内部词典材料> 学习取材;
};
}
