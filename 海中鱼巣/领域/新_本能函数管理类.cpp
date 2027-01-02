#include "新_本能函数管理类.h"

#include <condition_variable>
#include "../核心/容错检查.h"

#include "新_任务类.h"
#include "语言分界.数据.h"
#include "词典.数据.h"
#include "任务.学习查找.h"
#include "概念_存在类.h"
#include "概念_特征类.h"
#include <stdexcept>
#include <algorithm>
#include <map>
#include <mutex>
#include <new>
#include <set>
#include <string>

namespace 海中鱼巣 {
namespace {

std::mutex 本能函数管理互斥;
struct 已登记本能 { 新本能函数 函数; 新本能筹办声明 声明; };
std::map<std::string, 已登记本能, std::less<>> 本能函数登记表;

新本能函数登记状态 登记实现(std::string_view,新本能函数,新本能筹办声明 = {}) noexcept;
std::shared_ptr<新服务对象新需求本能端口> 服务对象新需求端口;
std::weak_ptr<新服务对象新需求本能端口> 退役服务对象新需求端口;
std::shared_ptr<新服务对象获取本能端口> 服务对象获取端口;
std::weak_ptr<新服务对象获取本能端口> 退役服务对象获取端口;
std::shared_ptr<新进入场景本能端口> 进入场景端口;
std::weak_ptr<新进入场景本能端口> 退役进入场景端口;
std::shared_ptr<新字段询问登记端口> 字段询问端口;
std::weak_ptr<新字段询问登记端口> 退役字段询问端口;
std::shared_ptr<新词典登记端口> 词典登记端口;
std::weak_ptr<新词典登记端口> 退役词典登记端口;
std::shared_ptr<新词条归类登记端口> 词条归类登记端口;
std::weak_ptr<新词条归类登记端口> 退役词条归类登记端口;
std::shared_ptr<新本能语言分界运行接口> 语言分界端口;
std::weak_ptr<新本能计数环境> 计数端口;
std::weak_ptr<新本能语言分界运行接口> 退役语言分界端口;
thread_local std::stop_token 本次停止信号;
thread_local const 方法参数场景* 本次调用场景 = nullptr;
// 仅借用本次同步调用栈内的原请求，不能成为下一次动作的许可。
thread_local const 新任务治理本能执行请求* 本次方向请求 = nullptr;
thread_local 稳定编码 本次调用执行实例{};
thread_local const 方法参数场景* 本次直接调用场景 = nullptr;
thread_local 稳定编码 本次直接调用身份{};
thread_local bool 本次动作入口已消费 = false;
std::mutex 本能执行租约互斥;
std::set<稳定编码> 活动本能执行组;

} // namespace

新本能函数登记状态 新_本能函数管理类::登记(
    std::string_view 登记名,
    新本能函数 函数, 新本能筹办声明 声明) noexcept {
    return 登记实现(登记名,函数,声明);
}

bool 新_本能函数管理类::核同目标提示(const 新任务执行信息& x,const 新学习激活读据& 据,bool 父目标) {
    if (!x.词典读取 || x.词典读取->动作!=x.普通动作节点 || !据.需求.子项 || !据.父需求
        || 据.需求.词条!=x.词典读取->词条 || 据.材料特征!=x.词典读取->材料特征) return false;
    if (父目标) return !据.命中关系与概念.empty();
    return 据.判断==新学习激活判断::目标已满足 && x.词典读取->采用阶段==新词典材料采用阶段::已采用
        && 据.词典材料 && 据.词典材料->节点==x.词典读取->材料Q;
}

std::optional<bool> 新_本能函数管理类::本次来源无材料(const 新任务执行信息& x) noexcept {
    if (!x.词典读取) return std::nullopt;
    const auto& r=*x.词典读取;
    return r.动作==x.普通动作节点 && r.查阅结局==新词典查阅结局::正式未命中
        && !r.材料Q && r.采用阶段==新词典材料采用阶段::未取得;
}

新本能筹办声明 新_本能函数管理类::筹办声明(const 新方法信息& 方法) {
    if (方法.实现方式!=新方法实现方式::本能 || !方法.本能函数登记名) return {};
    return 按登记名读取筹办声明(*方法.本能函数登记名).value_or(新本能筹办声明{});
}

std::optional<新本能筹办声明> 新_本能函数管理类::按登记名读取筹办声明(std::string_view 登记名) {
    std::lock_guard 锁(本能函数管理互斥);
    const auto i=本能函数登记表.find(登记名);
    if (i==本能函数登记表.end()) return std::nullopt;
    return i->second.声明;
}

namespace {
新本能函数登记状态 登记实现(std::string_view 登记名,新本能函数 函数,新本能筹办声明 声明) noexcept {
    if (登记名.empty() || !函数) return 新本能函数登记状态::入口拒绝;
    if (声明.范围作用) {
        const auto& x=*声明.范围作用;
        if (!x.必要约束) return 新本能函数登记状态::入口拒绝;
        const std::uint32_t roles[]={x.工作对象,x.交付特征,x.来源范围,x.执行者};
        for (const auto n:roles)
            if(!n || std::count(std::begin(roles),std::end(roles),n)!=1)
                return 新本能函数登记状态::入口拒绝;
    }
    const auto& a=声明.续接;
    if (a!=新本能续接合同{} && (!a.准备 || !a.返回 || !a.已收束 || !a.推进 || !a.读回))
        return 新本能函数登记状态::入口拒绝;
    if ((声明.核间接结果 && (!声明.原需求 || !声明.核信息声明)) || (声明.核读取参数 && !声明.定向发现)) return 新本能函数登记状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        const auto 已有 = 本能函数登记表.find(登记名);
        if (已有 != 本能函数登记表.end()) {
            return 已有->second.函数 == 函数 && 已有->second.声明==声明
                ? 新本能函数登记状态::精确重复
                : 新本能函数登记状态::登记名冲突;
        }
        本能函数登记表.emplace(std::string(登记名), 已登记本能{函数,声明});
        return 新本能函数登记状态::已登记;
    } catch (const std::bad_alloc&) {
        return 新本能函数登记状态::资源失败;
    } catch (...) {
        return 新本能函数登记状态::内部错误;
    }
}

} // namespace

新本能函数解析结果 新_本能函数管理类::解析(
    std::string_view 登记名) noexcept {
    if (登记名.empty()) return {};
    try {
        std::lock_guard 锁(本能函数管理互斥);
        const auto 已有 = 本能函数登记表.find(登记名);
        if (已有 == 本能函数登记表.end()) {
            return {新本能函数解析状态::未登记, nullptr};
        }
        return {新本能函数解析状态::已解析, 已有->second.函数};
    } catch (...) {
        return {新本能函数解析状态::内部错误, nullptr};
    }
}

新本能函数可用状态 新_本能函数管理类::检查可用(
    std::string_view 登记名) noexcept {
    if (登记名.empty()) return 新本能函数可用状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        const auto 已有 = 本能函数登记表.find(登记名);
        if (已有 == 本能函数登记表.end()) {
            return 新本能函数可用状态::未登记;
        }
        if ((登记名 == 新本能函数登记名_获取服务对象 || 登记名 == 新本能函数登记名_获取交互者) && !服务对象获取端口)
            return 新本能函数可用状态::依赖未装配;
        if ((登记名 == 新本能函数登记名_获取服务对象需求节点 || 登记名 == 新本能函数登记名_补全指定需求)
            && !服务对象新需求端口)
            return 新本能函数可用状态::依赖未装配;
        if (登记名==新本能函数登记名_计数 && 计数端口.expired()) return 新本能函数可用状态::依赖未装配;
        if (登记名 == 新本能函数登记名_进入场景 && !进入场景端口)
            return 新本能函数可用状态::依赖未装配;
        if (登记名 == 新本能函数登记名_查词典 && !词典登记端口)
            return 新本能函数可用状态::依赖未装配;
        if (登记名 == 新本能函数登记名_按归类材料挂接词条 && !词条归类登记端口)
            return 新本能函数可用状态::依赖未装配;
        if ((登记名 == 新本能函数登记名_语言片段分词
                || 登记名 == 新本能函数登记名_未登记片段建立或取得词条) && !语言分界端口)
            return 新本能函数可用状态::依赖未装配;
        if ((登记名 == 新本能函数登记名_通用询问
                || 登记名 == 新本能函数登记名_向交互窗口表达) && !字段询问端口)
            return 新本能函数可用状态::依赖未装配;
        return 新本能函数可用状态::可调用;
    } catch (...) {
        return 新本能函数可用状态::内部错误;
    }
}

新本能函数本次条件结果对 新_本能函数管理类::执行(
    std::string_view 登记名,
    const 方法参数场景& 参数场景) noexcept {
    if (参数场景.用途() != 新方法参数场景用途::登记) {
        新本能函数本次条件结果对 结果;
        结果.结果.状态 = 新本能函数执行状态::参数不匹配;
        return 结果;
    }
    const auto 解析结果 = 解析(登记名);
    if (!解析结果.函数) {
        新本能函数本次条件结果对 结果;
        结果.结果.状态 = 解析结果.状态 == 新本能函数解析状态::内部错误
            ? 新本能函数执行状态::内部错误
            : 新本能函数执行状态::函数未登记;
        return 结果;
    }
    return 解析结果.函数(参数场景);
}

新本能函数端口装配状态 新_本能函数管理类::装配词典登记端口(
    std::shared_ptr<新词典登记端口> port) noexcept {
    if (!port) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (词典登记端口) return 词典登记端口 == port
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役词典登记端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        词典登记端口 = std::move(port);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配词典登记端口", L"登记端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭词典登记端口(新词典登记端口& port) noexcept {
    std::shared_ptr<新词典登记端口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!词典登记端口 && 退役词典登记端口.lock().get() == &port)
                return 新本能函数端口装配状态::已关闭;
            if (词典登记端口.get() != &port) return 新本能函数端口装配状态::所有者冲突;
            退役词典登记端口 = 词典登记端口;
            release = std::move(词典登记端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭词典登记端口", L"登记端口关闭工程异常。");
    }
}
std::shared_ptr<新词典登记端口> 新_本能函数管理类::租用词典登记端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 词典登记端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用词典登记端口", L"登记端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配计数端口(const std::shared_ptr<新本能计数环境>& env) {
    using S=新本能函数端口装配状态;
    if (!env || !env->自我.值) return S::入口拒绝;
    std::lock_guard lock(本能函数管理互斥);
    if (auto old=计数端口.lock()) return old==env ? S::精确重复 : S::所有者冲突;
    计数端口=env;
    return S::已装配;
}
std::shared_ptr<新本能计数环境> 新_本能函数管理类::租用计数端口() {
    std::lock_guard lock(本能函数管理互斥);
    return 计数端口.lock();
}

新本能函数端口装配状态 新_本能函数管理类::装配语言分界端口(
    std::shared_ptr<新本能语言分界运行接口> port) noexcept {
    if (!port) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (语言分界端口) return 语言分界端口 == port
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役语言分界端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        语言分界端口 = std::move(port);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配语言分界端口", L"登记端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭语言分界端口(新本能语言分界运行接口& port) noexcept {
    std::shared_ptr<新本能语言分界运行接口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!语言分界端口 && 退役语言分界端口.lock().get() == &port)
                return 新本能函数端口装配状态::已关闭;
            if (语言分界端口.get() != &port) return 新本能函数端口装配状态::所有者冲突;
            退役语言分界端口 = 语言分界端口;
            release = std::move(语言分界端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭语言分界端口", L"登记端口关闭工程异常。");
    }
}
std::shared_ptr<新本能语言分界运行接口> 新_本能函数管理类::租用语言分界端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 语言分界端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用语言分界端口", L"登记端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配词条归类登记端口(
    std::shared_ptr<新词条归类登记端口> port) noexcept {
    if (!port) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (词条归类登记端口) return 词条归类登记端口 == port
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役词条归类登记端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        词条归类登记端口 = std::move(port);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配词条归类登记端口", L"登记端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭词条归类登记端口(新词条归类登记端口& port) noexcept {
    std::shared_ptr<新词条归类登记端口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!词条归类登记端口 && 退役词条归类登记端口.lock().get() == &port)
                return 新本能函数端口装配状态::已关闭;
            if (词条归类登记端口.get() != &port) return 新本能函数端口装配状态::所有者冲突;
            退役词条归类登记端口 = 词条归类登记端口;
            release = std::move(词条归类登记端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭词条归类登记端口", L"登记端口关闭工程异常。");
    }
}
std::shared_ptr<新词条归类登记端口> 新_本能函数管理类::租用词条归类登记端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 词条归类登记端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用词条归类登记端口", L"登记端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配服务对象新需求端口(
    std::shared_ptr<新服务对象新需求本能端口> 端口) noexcept {
    if (!端口) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (服务对象新需求端口) return 服务对象新需求端口 == 端口
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役服务对象新需求端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        服务对象新需求端口 = std::move(端口);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配服务对象新需求端口", L"端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭服务对象新需求端口(
    新服务对象新需求本能端口& 端口) noexcept {
    std::shared_ptr<新服务对象新需求本能端口> 待释放;
    try {
        {
            std::lock_guard 锁(本能函数管理互斥);
            if (服务对象新需求端口.get() != &端口) return 新本能函数端口装配状态::所有者冲突;
            退役服务对象新需求端口 = 服务对象新需求端口;
            待释放 = std::move(服务对象新需求端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭服务对象新需求端口", L"端口关闭工程异常。");
    }
}
std::shared_ptr<新服务对象新需求本能端口> 新_本能函数管理类::租用服务对象新需求端口() noexcept {
    try { std::lock_guard 锁(本能函数管理互斥); return 服务对象新需求端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用服务对象新需求端口", L"端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配服务对象获取端口(
    std::shared_ptr<新服务对象获取本能端口> 端口) noexcept {
    if (!端口) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (服务对象获取端口) return 服务对象获取端口 == 端口
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役服务对象获取端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        服务对象获取端口 = std::move(端口);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配服务对象获取端口", L"端口装配异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::关闭服务对象获取端口(
    新服务对象获取本能端口& 端口) noexcept {
    std::shared_ptr<新服务对象获取本能端口> 待释放;
    try {
        {
            std::lock_guard 锁(本能函数管理互斥);
            if (服务对象获取端口.get() != &端口) return 新本能函数端口装配状态::所有者冲突;
            退役服务对象获取端口 = 服务对象获取端口;
            待释放 = std::move(服务对象获取端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭服务对象获取端口", L"端口关闭异常。");
    }
}

std::shared_ptr<新服务对象获取本能端口> 新_本能函数管理类::租用服务对象获取端口() noexcept {
    try { std::lock_guard 锁(本能函数管理互斥); return 服务对象获取端口; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用服务对象获取端口", L"端口租用异常。"); }
}

新本能函数端口装配状态 新_本能函数管理类::装配字段询问端口(
    std::shared_ptr<新字段询问登记端口> p) noexcept {
    if (!p) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (字段询问端口) return 字段询问端口==p ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役字段询问端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        字段询问端口=std::move(p);
        return 新本能函数端口装配状态::已装配;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"装配字段询问端口",L"登记端口装配工程异常。"); }
}
新本能函数端口装配状态 新_本能函数管理类::关闭字段询问端口(新字段询问登记端口& p) noexcept {
    std::shared_ptr<新字段询问登记端口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!字段询问端口 && 退役字段询问端口.lock().get()==&p) return 新本能函数端口装配状态::已关闭;
            if (字段询问端口.get()!=&p) return 新本能函数端口装配状态::所有者冲突;
            退役字段询问端口=字段询问端口;
            release=std::move(字段询问端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"关闭字段询问端口",L"登记端口关闭工程异常。"); }
}
std::shared_ptr<新字段询问登记端口> 新_本能函数管理类::租用字段询问端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 字段询问端口; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"租用字段询问端口",L"登记端口租用工程异常。"); }
}

新本能函数端口装配状态 新_本能函数管理类::装配进入场景端口(
    std::shared_ptr<新进入场景本能端口> 端口) noexcept {
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (!端口) return 新本能函数端口装配状态::入口拒绝;
        if (进入场景端口) return 进入场景端口 == 端口
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役进入场景端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        进入场景端口 = std::move(端口);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配进入场景端口", L"端口装配异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::关闭进入场景端口(
    新进入场景本能端口& 端口) noexcept {
    std::shared_ptr<新进入场景本能端口> 待释放;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (进入场景端口.get() != &端口) return 新本能函数端口装配状态::所有者冲突;
        退役进入场景端口 = 进入场景端口;
        待释放 = std::move(进入场景端口);
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭进入场景端口", L"端口关闭异常。");
    }
}

std::shared_ptr<新进入场景本能端口> 新_本能函数管理类::租用进入场景端口() noexcept {
    try { std::lock_guard 锁(本能函数管理互斥); return 进入场景端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用进入场景端口", L"端口租用异常。");
    }
}


新_本能函数管理类::本能直接调用守卫::本能直接调用守卫(
    const 方法参数场景& 场景, 稳定编码 调用身份) noexcept : 场景_(&场景) {
    if (本次直接调用场景 || 本次调用场景
        || 场景.用途() != 新方法参数场景用途::执行 || !有效(调用身份))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能直接调用守卫", L"直接调用身份或场景不合法。");
    本次直接调用场景 = 场景_;
    本次直接调用身份 = 调用身份;
}

新_本能函数管理类::本能直接调用守卫::~本能直接调用守卫() {
    if (本次直接调用场景 != 场景_ || !有效(本次直接调用身份))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能直接调用守卫析构", L"直接调用现场被错误替换。");
    本次直接调用场景 = nullptr;
    本次直接调用身份 = {};
}

std::optional<稳定编码> 新_本能函数管理类::读取本次直接调用(
    const 方法参数场景& 场景) noexcept {
    return 本次直接调用场景 == &场景
        ? std::optional<稳定编码>{本次直接调用身份} : std::nullopt;
}

新_本能函数管理类::本能停止守卫::本能停止守卫(std::stop_token 信号) noexcept
    : 原停止_(本次停止信号) { 本次停止信号 = 信号; }
新_本能函数管理类::本能停止守卫::~本能停止守卫() { 本次停止信号 = 原停止_; }
bool 新_本能函数管理类::本次停止可用() noexcept { return 本次停止信号.stop_possible(); }
bool 新_本能函数管理类::本次停止已请求() noexcept { return 本次停止信号.stop_requested(); }
void 新_本能函数管理类::等待本次停止(std::chrono::milliseconds 间隔) {
    std::mutex 互斥;
    std::condition_variable_any 等待;
    std::unique_lock 锁(互斥);
    (void)等待.wait_for(锁, 本次停止信号, 间隔, [] { return false; });
}

新_本能函数管理类::本能执行守卫::本能执行守卫(
    const 方法参数场景& 场景, 稳定编码 执行实例节点,
    const 新任务治理本能执行请求* 方向请求) noexcept : 场景_(&场景) {
    if (本次调用场景 || 场景.用途() != 新方法参数场景用途::执行 || 执行实例节点.值 == 0)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫", L"本能执行身份非法或重复进入。");
    try {
        std::lock_guard 锁(本能执行租约互斥);
        if (!活动本能执行组.insert(执行实例节点).second)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫", L"同一执行实例已被其它调用占用。");
        本次调用场景 = 场景_; 本次调用执行实例 = 执行实例节点;
        本次方向请求 = 方向请求;
        本次动作入口已消费 = false;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫", L"执行租约建立失败。");
    }
}
新_本能函数管理类::本能执行守卫::~本能执行守卫() {
    if (本次调用场景 != 场景_)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫析构", L"本能执行身份被错误替换。");
    try {
        std::lock_guard 锁(本能执行租约互斥);
        if (活动本能执行组.erase(本次调用执行实例) != 1)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫析构", L"执行租约缺失。");
        本次调用场景 = nullptr; 本次调用执行实例 = {}; 本次方向请求 = nullptr;
        本次动作入口已消费 = false;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫析构", L"执行租约释放失败。");
    }
}
const 新任务治理本能执行请求* 新_本能函数管理类::读取方向询问请求(
    const 方法参数场景& 场景,稳定编码 X) noexcept {
    return 本次调用场景==&场景 && 本次调用执行实例==X && !本次动作入口已消费 ? 本次方向请求 : nullptr;
}
std::optional<稳定编码> 新_本能函数管理类::读取本次执行实例(const 方法参数场景& 场景) noexcept {
    return 本次调用场景 == &场景 ? std::optional<稳定编码>{本次调用执行实例} : std::nullopt;
}
void 新_本能函数管理类::标记本次动作入口(const 方法参数场景& 场景) noexcept {
    if (本次调用场景 != &场景 || 本次调用执行实例.值 == 0 || 本次动作入口已消费)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能动作入口", L"缺少同次执行守卫或重复进入动作。");
    本次动作入口已消费 = true;
}
} // namespace 海中鱼巣
