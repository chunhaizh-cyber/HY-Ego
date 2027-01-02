#pragma once
#include <functional>
#include <exception>
#include <string>
#include <map>
#include <memory>
#include <mutex>
#include <vector>
#include "../领域/本能交互.运行接口.h"
#include "../领域/本能字段询问.运行接口.h"
#include "../领域/方法学习.数据.h"

namespace 海中鱼巣 {
class 新_方法类;
struct 新方法条件结果信息;
struct 新本能函数本次条件结果对;
class 新_存在类;
class 概念_存在类;
struct 新学习结束通知 final {
    稳定编码 方法节点;
    std::optional<新定向学习结束材料> 定向结束;
};
enum class 新学习运行异常原因 : std::uint8_t {
    停止取消=1, 输入不合法, 资源不足, 结构不一致,
    本能运行异常, 发布结果未知, 内部错误, 规格未支持, 定义前提已变化
};
struct 新学习运行异常记录 final {
    稳定编码 方法节点;
    新学习运行异常原因 原因=新学习运行异常原因::内部错误;
    std::string 诊断;
};
class 新学习运行异常 final : public std::exception {
public:
    新学习运行异常(稳定编码 方法节点, 新学习运行异常原因 原因) noexcept;
    新学习运行异常(稳定编码 方法节点, 新学习运行异常原因 原因, std::string 诊断);
    const 新学习运行异常记录& 记录() const noexcept;
    const char* what() const noexcept override;
private:
    新学习运行异常记录 记录_;
};
class 模拟学习服务 final {
public:
    explicit 模拟学习服务(新_方法类& 方法) noexcept : 方法_(方法) {}
    新学习结束通知 学习(const 新方法学习请求&,
        const std::function<bool()>& 停止检查 = {});
    void 配置需求执行来源(稳定编码 自我存在,const 新_存在类&,const 概念_存在类&);
    void 配置字段询问语言(std::shared_ptr<const 新字段询问语言接口>,
        std::optional<新字段询问登记配置>);
private:
    新_方法类& 方法_;
    稳定编码 需求执行来源_{};
    const 新_存在类* 来源身份_=nullptr;
    const 概念_存在类* 存在概念_=nullptr;
    std::mutex 字段询问装配锁_;
    std::size_t 活动学习数_=0;
    std::shared_ptr<const 新字段询问语言接口> 字段询问语言_;
    std::optional<新字段询问登记配置> 字段询问配置_;
};
} // namespace 海中鱼巣
