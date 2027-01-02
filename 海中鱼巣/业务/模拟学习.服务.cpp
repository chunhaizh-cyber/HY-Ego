#include "模拟学习.服务.h"
#include "模拟学习.方向询问.h"
#include "../领域/新_本能函数集.h"
#include "../领域/新_方法类.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/概念_特征类.h"
#include "../领域/概念_二次特征类.h"
#include "../领域/概念_存在类.h"
#include "../领域/新_存在类.h"
#include <stdexcept>

namespace 海中鱼巣 {
void 模拟学习服务::配置需求执行来源(稳定编码 自我存在,const 新_存在类& 来源,const 概念_存在类& 存在) {
    if(!有效(自我存在)||(有效(需求执行来源_)&&需求执行来源_!=自我存在)
        ||(来源身份_&&来源身份_!=&来源)||(存在概念_&&存在概念_!=&存在))
        throw std::logic_error("simulation demand actor source conflict");
    需求执行来源_=自我存在;来源身份_=&来源;存在概念_=&存在;
}
void 模拟学习服务::配置字段询问语言(std::shared_ptr<const 新字段询问语言接口> 语言,
    std::optional<新字段询问登记配置> 配置) {
    if(static_cast<bool>(语言)!=配置.has_value())
        throw std::invalid_argument("simulation question dependencies must be paired");
    std::lock_guard 锁(字段询问装配锁_);
    if(活动学习数_)throw std::logic_error("simulation question dependencies are in use");
    if(语言&&字段询问语言_&&(语言!=字段询问语言_||配置!=字段询问配置_))
        throw std::logic_error("simulation question dependency conflict");
    字段询问语言_=std::move(语言);字段询问配置_=std::move(配置);
}

新学习运行异常::新学习运行异常(稳定编码 方法节点, 新学习运行异常原因 原因) noexcept
    : 记录_{方法节点,原因} {}
新学习运行异常::新学习运行异常(稳定编码 方法节点, 新学习运行异常原因 原因, std::string 诊断)
    : 记录_{方法节点, 原因, std::move(诊断)} {}
const 新学习运行异常记录& 新学习运行异常::记录() const noexcept { return 记录_; }
const char* 新学习运行异常::what() const noexcept {
    if (!记录_.诊断.empty()) return 记录_.诊断.c_str();
    switch (记录_.原因) {
    case 新学习运行异常原因::规格未支持: return "unsupported simulation specification";
    case 新学习运行异常原因::停止取消: return "learning operation cancelled";
    case 新学习运行异常原因::输入不合法: return "invalid learning input";
    case 新学习运行异常原因::资源不足: return "learning resource exhausted";
    case 新学习运行异常原因::结构不一致: return "learning structure inconsistent";
    case 新学习运行异常原因::本能运行异常: return "instinct execution abnormal";
    case 新学习运行异常原因::发布结果未知: return "learning publication indeterminate";
    default: return "learning internal error";
    }
}

新学习结束通知 模拟学习服务::学习(const 新方法学习请求& 请求, const std::function<bool()>& 停止检查) {
    const auto 方法节点=请求.方法节点;
    using 原因 = 新学习运行异常原因;
    try {
        struct 学习装配保护 final {
            std::mutex& 锁;
            std::size_t& 活动数;
            学习装配保护(std::mutex& m,std::size_t& n) : 锁(m),活动数(n) {
                std::lock_guard guard(锁);++活动数;
            }
            ~学习装配保护() { std::lock_guard guard(锁);--活动数; }
        } 装配保护{字段询问装配锁_,活动学习数_};
        if (停止检查 && 停止检查())
            throw 新学习运行异常(方法节点, 原因::停止取消);
        if (!有效(方法节点))
            throw 新学习运行异常(方法节点, 原因::输入不合法);
        const auto 协作停止 = [&] {
            return 停止检查 && 停止检查();
        };
        if (协作停止()) throw 新学习运行异常(方法节点, 原因::停止取消);
        const auto 方法 = 方法_.获取方法(方法节点);
        const auto 定向输入数=请求.定向输入.has_value()+请求.归类定向输入.has_value()
            +请求.分界定向输入.has_value()+bool(请求.方向定向输入);
        if (定向输入数>1)
            throw 新学习运行异常(方法节点,原因::输入不合法,"multiple directed learning inputs");
        if (定向输入数 && (!方法 || 方法->来源方法节点 || 方法->实例根节点
            || 方法->实现方式 != 新方法实现方式::本能
            || 方法->启用状态 != 新方法启用状态::启用))
            return {方法节点,新定向学习结束材料{新定向学习结局::需重新组织输入,{},{}}};
        if (!方法)
            throw 新学习运行异常(方法节点, 原因::结构不一致,"structure inconsistent at line 146");
        if (方法->来源方法节点 || 方法->实例根节点
            || 方法->实现方式 != 新方法实现方式::本能
            || 方法->启用状态 != 新方法启用状态::启用)
            throw 新学习运行异常(方法节点, 原因::输入不合法);
        if (!方法->本能函数登记名 || 方法->本能函数登记名->empty())
            throw 新学习运行异常(方法节点, 原因::结构不一致,"structure inconsistent at line 152");
        // 两个来源都只学习声明条件。需求根不限定为可构造的数值目标。
        if (*方法->本能函数登记名==新本能函数登记名_通用询问) {
            if (!字段询问配置_ || !新_本能函数集::核同通用询问声明(*方法,新_本能函数集::通用询问声明(*字段询问配置_)))
                throw 新学习运行异常(方法节点,原因::输入不合法);
            if (定向输入数 && !请求.方向定向输入) throw 新学习运行异常(方法节点,原因::输入不合法);
            if (!来源身份_ || !存在概念_) throw std::logic_error("ask source not configured");
            auto 读=学习通用询问(方法_,*来源身份_,*存在概念_,需求执行来源_,*方法,请求.方向定向输入.get(),协作停止);
            if (请求.方向定向输入) return {方法节点,std::move(读)};
            if (读.结局==新定向学习结局::需重新组织输入) throw 新学习运行异常(方法节点,原因::定义前提已变化);
            return {方法节点};
        }
        if (请求.方向定向输入) throw 新学习运行异常(方法节点,原因::输入不合法);
        if (请求.分界定向输入) {
            if (*方法->本能函数登记名 != 新本能函数登记名_语言片段分词
                && *方法->本能函数登记名 != 新本能函数登记名_未登记片段建立或取得词条)
                throw 新学习运行异常(方法节点,原因::输入不合法,"boundary input on another intrinsic");
            throw 新学习运行异常(方法节点,原因::规格未支持,"isolated language sample unavailable");
        }
        if (请求.归类定向输入) {
            if (*方法->本能函数登记名 != 新本能函数登记名_按归类材料挂接词条)
                throw 新学习运行异常(方法节点,原因::输入不合法,"classification input on another intrinsic");
            throw 新学习运行异常(方法节点,原因::规格未支持,"isolated classification sample unavailable");
        }
        if (请求.定向输入) {
            if (*方法->本能函数登记名 != "builtin.dictionary.lookup.v1")
                throw 新学习运行异常(方法节点, 原因::输入不合法,"directed dictionary input on another intrinsic");
        }
        if (*方法->本能函数登记名 == "builtin.dictionary.lookup.v1") {
            新定向学习结束材料 normal;
            normal.结局=新定向学习结局::条件未具备;
            normal.缺口组.push_back({新词典学习缺口种类::参数未定位,1,{},{},{}});
            return {方法节点,std::move(normal)};
        }
        for (std::size_t i = 0; i < 方法->参数规格组.size(); ++i) {
            if (!方法->参数规格组[i].有序规格)
                throw 新学习运行异常(方法节点, 原因::规格未支持,
                    "simulation parameter " + std::to_string(i + 1)
                    + ": legacy role specification requires migration to ordered parameters");
            if(方法->参数规格组[i].有序规格->信息类型==新方法参数信息类型::词条)
                throw 新学习运行异常(方法节点,原因::规格未支持,
                    "词条参数的隔离模拟尚未支持");
        }
        // 只有真实隔离调用能够交付学习结果，缺样例持有者不能返回已学习。
        throw 新学习运行异常(方法节点,原因::规格未支持,"isolated ordered sample unavailable");
    } catch (新定向学习结束材料& 正常结束) {
        return {方法节点,std::move(正常结束)};
    } catch (const 新学习运行异常&) {
        throw;
    } catch (const std::bad_alloc&) {
        throw 新学习运行异常(方法节点, 原因::资源不足);
    } catch (const std::exception& e) {
        throw 新学习运行异常(方法节点, 原因::内部错误, e.what());
    } catch (...) {
        throw 新学习运行异常(方法节点, 原因::内部错误);
    }
}
} // namespace 海中鱼巣
