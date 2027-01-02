#include "../核心/治理分段计时.h"
#include "../领域/学习.需求治理.h"
#include "新_任务管理线程类.h"
#include "../领域/结构键.绑定.h"
#include "任务管理.学习激活.h"
#include "任务管理.学习查找.h"
#include "../领域/任务.学习来源.h"
#include "../领域/数据服务.词典材料类.h"
#include "../领域/新_本能函数集.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/本能字段询问.运行接口.h"
#include "../领域/新_方法类.h"
#include "../业务/新_世界树类.h"
#include "../核心/日志系统.h"
#include <sstream>
#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <condition_variable>
#include <limits>
#include <map>
#include <mutex>
#include <new>
#include <set>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include <vector>

#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
#define 派发诊断(任务值, 文字) do { try { static std::map<std::uint64_t, std::wstring> 上次_; std::wostringstream 流_; 流_ << 文字;     auto& 旧_ = 上次_[任务值]; if (旧_ != 流_.str()) { 旧_ = 流_.str(); std::wostringstream 全_; 全_ << L"任务=" << 任务值 << L" " << 旧_;     (void)调试日志<调试切片::PARAM_BINDING>(L"筹办派发", L"后段", 全_.str()); } } catch (...) {} } while (false)
#else
#define 派发诊断(任务值, 文字) do { } while (false)
#endif
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
#define HY_交接失败诊断(行) do { try { (void)::海中鱼巣::调试日志<::海中鱼巣::调试切片::PARAM_BINDING>(L"任务管理", L"条件交接失败", std::wstring(L"行=") + std::to_wstring(行)); } catch (...) {} } while (false)
#else
#define HY_交接失败诊断(行) do {} while (false)
#endif
namespace 海中鱼巣 {

namespace {
// 诊断责任：向上送出。仅本次因果读取/接纳的工程控制，不改业务状态。
void 检查因果提交停止(std::stop_token 停止) {
    if (停止.stop_requested()) throw 新任务因果读取取消{};
}

// 诊断责任：向上送出。只获取manager原互斥，局部停车不持共享等待仓。
std::unique_lock<std::mutex> 获取因果提交锁(
    std::mutex& 互斥, std::stop_token 停止) {
    检查因果提交停止(停止);
    std::unique_lock<std::mutex> 锁(互斥, std::defer_lock);
    if (!停止.stop_possible()) {
        锁.lock();
        return 锁;
    }
    std::mutex 等待互斥;
    std::condition_variable_any 等待;
    while (!锁.try_lock()) {
        检查因果提交停止(停止);
        std::unique_lock 等待锁(等待互斥);
        (void)等待.wait_for(等待锁, 停止, std::chrono::milliseconds(10), [] { return false; });
        检查因果提交停止(停止);
    }
    检查因果提交停止(停止);
    return 锁;
}

#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
const wchar_t* 因果承接诊断状态名(新任务治理承接状态 状态) noexcept {
    switch (状态) {
#define HY_CAUSAL_ADOPT_STATE(名称) case 新任务治理承接状态::名称: return HY_EGO_WIDEN(#名称);
    HY_CAUSAL_ADOPT_STATE(已读回) HY_CAUSAL_ADOPT_STATE(已重新启用)
    HY_CAUSAL_ADOPT_STATE(既有终结任务) HY_CAUSAL_ADOPT_STATE(需求当前已满足)
    HY_CAUSAL_ADOPT_STATE(尚未初始化) HY_CAUSAL_ADOPT_STATE(需求不存在)
    HY_CAUSAL_ADOPT_STATE(任务操作未完成) HY_CAUSAL_ADOPT_STATE(读回不一致)
    HY_CAUSAL_ADOPT_STATE(资源失败)
#undef HY_CAUSAL_ADOPT_STATE
    }
    return L"未知承接状态";
}
void 记录管理因果阶段(const wchar_t* 阶段, 稳定编码 父任务,
    稳定编码 子需求 = {}, const wchar_t* 状态 = nullptr,
    std::optional<稳定编码> 子任务 = {}) noexcept {
    try {
        static std::atomic<std::uint64_t> 条数{0};
        const auto 序号 = 条数.fetch_add(1, std::memory_order_relaxed);
        if (序号 > 256) return;
        if (序号 == 256) {
            (void)调试日志<调试切片::MAINLINE_PHASE>(L"管理因果等待", L"日志截断",
                L"因果等待阶段投影已达256条，仅停止诊断，不裁剪真实任务。");
            return;
        }
        std::wostringstream 文本;
        文本 << L"父任务引用=" << 父任务.值;
        if (子需求.值) 文本 << L"；子需求引用=" << 子需求.值;
        if (状态) 文本 << L"；状态=" << 状态;
        if (子任务) 文本 << L"；子任务引用=" << 子任务->值;
        (void)调试日志<调试切片::MAINLINE_PHASE>(L"管理因果等待", 阶段, 文本.str());
    } catch (...) {}
}
void 记录管理停止阶段(const wchar_t* 阶段) noexcept {
    try {
        (void)调试日志<调试切片::MAINLINE_PHASE>(L"任务管理停止", 阶段,
            L"仅观察原工作池停止和回执收束，不跳过或取消真实结果。");
    } catch (...) {}
}
#endif
bool 是定义前提变化完整回执(const 新任务工作处理结果& 返回,const 新任务工作请求& 请求) {
    return 返回.原请求==请求&&请求.种类==新任务工作种类::检查条件
        &&返回.状态==新任务工作处理状态::执行组织定义前提已变化
        &&返回.执行组织交付&&返回.执行组织交付->状态==新任务执行组织状态::定义前提已变化
        &&!返回.执行组织交付->组织&&!返回.条件筹办&&!返回.条件子需求提议
        &&!返回.方法召回&&!返回.本能执行&&!返回.本能结果获取&&!返回.调度材料
        &&!返回.本能结果检测&&!返回.最终消费&&!返回.贡献治理;
}
// worker回执和self直调共用同一正式结果核验；返回值只表示已完成入账及收尾。
bool 核验最终消费正式结果(const 新服务值最终来源定位& 来源,
    const 新服务值最终消费结果& 结果, const 新服务值最终消费结果& 正式) {
    if (结果.来源 != 来源 || 正式.来源 != 来源)
        throw std::logic_error("最终消费独立读回来源不一致");
    if (结果.状态 == 新服务值最终消费状态::资源延后
        || 结果.状态 == 新服务值最终消费状态::已准备待续) {
        if (正式.状态 != 新服务值最终消费状态::已完成) return false;
        if (!正式.消费节点 || !正式.收尾阶段节点)
            throw std::logic_error("资源延后后正式完成缺少U/J5");
        return true;
    }
    const bool 完成 = 结果.状态 == 新服务值最终消费状态::已完成
        || 结果.状态 == 新服务值最终消费状态::精确重复;
    if (完成) {
        if (!结果.消费节点 || !结果.收尾阶段节点)
            throw std::logic_error("完成回执缺少U/J5");
        if (正式.状态 == 新服务值最终消费状态::资源延后) return false;
        if (正式.状态 != 新服务值最终消费状态::已完成
            || 正式.消费节点 != 结果.消费节点 || 正式.收尾阶段节点 != 结果.收尾阶段节点
            || 正式.普通动作节点 != 结果.普通动作节点)
            throw std::logic_error("最终消费U/J5独立读回不一致");
    } else if (结果.消费节点 || 结果.普通动作节点 || 结果.收尾阶段节点
        || (结果.状态 != 新服务值最终消费状态::来源条件不具备
            && 结果.状态 != 新服务值最终消费状态::来源已变化
            && 结果.状态 != 新服务值最终消费状态::等待配置
            && 结果.状态 != 新服务值最终消费状态::等待同源工作)) {
        throw std::logic_error("未消费结果不是合法零动作等待");
    }
    return 完成;
}

bool 学习筹办安全状态(新任务状态 状态) noexcept {
    return 状态 == 新任务状态::已建立 || 状态 == 新任务状态::待查找方法
        || 状态 == 新任务状态::待检查条件 || 状态 == 新任务状态::等待条件;
}

bool 条件筹办为业务等待(const 新任务治理条件筹办结果& 结果) noexcept {
    if (结果.状态 != 新任务治理条件筹办状态::已完成
        || 结果.候选已完整核验 || !结果.方法选择状态) return false;
    switch (*结果.方法选择状态) {
    case 新任务方法选择状态::等待条件:
    case 新任务方法选择状态::匹配不唯一:
    case 新任务方法选择状态::目标已满足:
    case 新任务方法选择状态::无适用结果:
    case 新任务方法选择状态::幅度材料不足:
    case 新任务方法选择状态::结果定义暂不支持:
        return true;
    default: return false;
    }
}

bool 条件筹办有结构错误(const 新任务治理条件筹办结果& 结果) noexcept {
    return 结果.状态 == 新任务治理条件筹办状态::结构不一致
        || std::any_of(结果.方法筹办组.begin(), 结果.方法筹办组.end(), [](const auto& 方法) {
            return 方法.状态 == 新任务候选方法筹办状态::结构缺口
                || std::any_of(方法.条件结果组.begin(), 方法.条件结果组.end(), [](const auto& 配对) {
                    return 配对.状态 == 新任务方法条件项核验状态::结构缺口;
                });
        });
}

// 比较选定方法的声明，不把其它参数补齐当作整个来源失效。
bool 条件提议来源一致(const 新任务条件子需求提议& 当前,
    const 新任务条件子需求提议& 原提议) noexcept {
    if(!当前.分解依据||!原提议.分解依据)return false;
    const auto& 今=*当前.分解依据;
    const auto& 原=*原提议.分解依据;
    return (当前.状态 == 新任务条件子需求提议状态::已形成
            || 当前.状态 == 新任务条件子需求提议状态::无需子需求
            || 当前.状态 == 新任务条件子需求提议状态::材料未到)
        && 当前.任务节点 == 原提议.任务节点
        && 当前.父需求节点 == 原提议.父需求节点
        && 当前.父需求目标存在节点 == 原提议.父需求目标存在节点
        && 当前.父需求目标 == 原提议.父需求目标
        && 当前.方法节点 == 原提议.方法节点
        && 当前.配对节点 == 原提议.配对节点
        && 今.来源方法节点==原.来源方法节点&&今.来源配对节点==原.来源配对节点
        && 今.来源条件节点==原.来源条件节点&&今.来源结果节点==原.来源结果节点
        && 今.参数要求组==原.参数要求组&&今.原始条件==原.原始条件
        && 今.结果==原.结果&&今.线性关系组==原.线性关系组
        && 今.执行分支节点==原.执行分支节点;
}

bool 条件提议等材料(const 新任务条件子需求提议& 当前) noexcept {
    return 当前.状态==新任务条件子需求提议状态::材料未到
        ||当前.状态==新任务条件子需求提议状态::需求信息待完善;
}

enum class 条件子项当前支持 : std::uint8_t { 仍支持,等材料,已变化 };

条件子项当前支持 读取条件子项当前支持(const 新任务条件子需求提议& 当前,
    const 新任务条件子需求提议& 原提议,const 新任务条件子需求项& 项) noexcept {
    using S=条件子项当前支持;
    if(条件提议等材料(当前)||!当前.分解依据)return S::等材料;
    if(std::find(当前.子需求项组.begin(),当前.子需求项组.end(),项)!=当前.子需求项组.end())return S::仍支持;
    const auto& 未解析=当前.分解依据->未解析条件序号组;
    const auto 未取得=[&](std::uint64_t 序号){
        return std::find(未解析.begin(),未解析.end(),序号)!=未解析.end();
    };
    if(!项.集合目标) {
        if(std::find(当前.已知条件项组.begin(),当前.已知条件项组.end(),项)!=当前.已知条件项组.end())return S::仍支持;
        return 未取得(项.条件项序号) ? S::等材料 : S::已变化;
    }
    const auto 同槽=[&](const auto& x){return x.目标存在节点==项.目标存在节点
        &&x.目标特征类型概念节点==项.目标特征类型概念节点;};
    if(std::any_of(原提议.已知条件项组.begin(),原提议.已知条件项组.end(),[&](const auto& x){
        return 同槽(x)&&未取得(x.条件项序号);
    }))return S::等材料;
    const auto 原数量=std::count_if(原提议.已知条件项组.begin(),原提议.已知条件项组.end(),同槽);
    if(!原数量||原数量!=std::count_if(当前.已知条件项组.begin(),当前.已知条件项组.end(),同槽))return S::已变化;
    return std::all_of(原提议.已知条件项组.begin(),原提议.已知条件项组.end(),[&](const auto& x){
        return !同槽(x)||std::count(原提议.已知条件项组.begin(),原提议.已知条件项组.end(),x)
            ==std::count(当前.已知条件项组.begin(),当前.已知条件项组.end(),x);
    }) ? S::仍支持 : S::已变化;
}

void 记录需求任务承接观察(const 新任务承接处理结果& 结果) noexcept {
    try {
        if (!结果.承接) return;
        const auto& 承接 = *结果.承接;
        const auto* 建立 = 承接.建立结果 ? &*承接.建立结果 : nullptr;
        const bool 同步未完成 = 建立
            && 建立->状态 == 新任务操作状态::服务任务集合同步失败;
        const bool 结构异常 = 建立
            && (建立->状态 == 新任务操作状态::结构不一致
                || 建立->状态 == 新任务操作状态::需求已有多个任务);
        const bool 已建立 = 建立 && 建立->状态 == 新任务操作状态::已建立;
        const bool 资源未完成 = 承接.状态 == 新任务治理承接状态::资源失败
            || (建立 && 建立->状态 == 新任务操作状态::资源失败);
        const auto& 前置分界=结果.原消息.前置分界来源;
        const bool 分界已承接=前置分界 && 承接.状态==新任务治理承接状态::已重新启用;
        const bool 学习待核=结果.原消息.依据==新任务承接依据::自我独立学习需求
            && 结果.状态!=新任务承接处理状态::已承接;
        if (!同步未完成 && !结构异常 && !已建立 && !资源未完成 && !分界已承接 && !学习待核) return;
        std::wostringstream 文本;
        文本 << (同步未完成 ? L"任务集合未完成同步；返回值未区分来源读取、回调或写后失败"
            : 结构异常 ? L"需求任务结构异常"
            : 学习待核 ? L"独立学习承接未完成"
            : 分界已承接 ? L"同源有效分界任务承接"
            : 已建立 ? L"任务建立返回及承接摘要" : L"本次承接因资源问题未完成")
            << L"；消息=" << 结果.原消息.消息编号
            << L"；需求=" << 结果.原消息.需求节点.值
            << L"；消息依据=" << static_cast<int>(结果.原消息.依据)
            << L"；处理状态=" << static_cast<int>(结果.状态)
            << L"；承接状态=" << static_cast<int>(承接.状态)
            << L"；写入已尝试=" << 承接.写入已尝试 << L"；建立状态=";
        if (建立) 文本 << static_cast<int>(建立->状态); else 文本 << L"无";
        文本 << L"；任务=";
        if (建立 && 建立->任务节点) 文本 << 建立->任务节点->值; else 文本 << L"无";
        文本 << L"；任务虚拟存在=";
        if (建立 && 建立->任务虚拟存在节点) 文本 << 建立->任务虚拟存在节点->值;
        else 文本 << L"无";
        if(前置分界 && 前置分界->材料 && 前置分界->材料->有效分界缺口) {
            const auto& 目标=*前置分界->材料->有效分界缺口;
            const auto& 来源=前置分界->原请求;
            文本 << L"；原M=" << 来源.输入.来源.接收消息节点.值 << L"；R=" << 目标.范围.值
                << L"；FT=" << 目标.特征类型.值 << L"；F=" << 目标.特征.值
                << L"；父D=" << 来源.父需求节点.值 << L"；父T=" << 来源.父任务节点.值;
            if(承接.任务)文本 << L"；筹办状态=" << static_cast<int>(承接.任务->当前状态);
        }
        if (结构异常) {
            (void)记录逻辑错误日志(L"任务管理线程", L"需求任务承接", 文本.str());
        } else {
            (void)记录运行日志(L"任务管理线程", L"需求任务承接", 文本.str());
        }
    } catch (...) {
        // 日志不可用不改变已经形成的结构化结果。
    }
}
} // namespace

bool 新长期服务值结算配置::完整() const noexcept {
    return 世界树服务
        && 有效(自我所在场景)
        && 有效(自我存在)
        && 有效(服务值特征)
        && 有效(完成服务需求) && 有效(服务根需求)
        && 有效(自我概念节点) && 有效(服务值特征类型节点)
        && 能力.类别 == 新结算能力类别::自我服务值治理
        && 有效(能力.节点) && 工程诊断端口;
}

std::optional<新筹办来源行动请求候选> 读取唯一筹办来源行动请求(
    const 新任务因果子需求提议& 提议) {
    using 状态 = 新任务因果子需求提议状态;
    using 角色 = 新来源前驱角色;
    using 步骤 = 新来源前驱治理步骤;
    using 分支 = 新来源前驱发生分支;
    if ((提议.状态 != 状态::已形成 && 提议.状态 != 状态::无需子需求)
        || !提议.依据 || 提议.路径选择未确定 || !提议.子需求项组.empty()
        || !提议.来源前驱前端组.empty() || !提议.继续推进任务组.empty())
        return {};
    const auto& 上下文 = 提议.依据->请求.来源前驱上下文;
    const auto& 路径读回 = 提议.依据->读回.来源前驱读回;
    if (!上下文 || !路径读回) return {};

    const auto 满足 = [](const 新来源前驱规则读回& 规则) {
        return !规则.输入条件组.empty()
            && std::all_of(规则.输入条件组.begin(), 规则.输入条件组.end(), [](const auto& 条件) {
                return 条件.状态 == 新来源前驱条件状态::满足;
            });
    };
    std::optional<新筹办来源行动请求候选> 唯一候选;
    for (const auto& 材料 : 上下文->完整候选组) {
        if (!材料.正式请求 || !材料.H当前需求特征引用本D || !材料.主体需求特征节点
            || 材料.唯一任务) continue;
        const auto& 来源 = 材料.正式请求->来源;
        if (!来源.本次发生状态 || !有效(*来源.本次发生状态)
            || 来源.被认知需求节点 != 材料.D || 来源.来源人类节点 != 材料.H)
            continue;
        const auto 复用需求 = 材料.同源自我需求
            ? std::optional{材料.同源自我需求->节点} : std::nullopt;
        const auto 可用 = [&](const 新来源前驱OR路径& 路径) {
            const auto 自我 = std::find_if(路径.来源规则组.begin(), 路径.来源规则组.end(), [&](const auto& 规则) {
                return 规则.规则.定义.步骤 == 步骤::自我采用请求
                    && 规则.规则.定义.分支 == (复用需求 ? 分支::复用 : 分支::新建);
            });
            if (自我 == 路径.来源规则组.end() || !满足(*自我)) return false;
            const auto 核角色 = [](const 新来源前驱规则读回& 规则, 角色 谁, 新来源前驱绑定值 值) {
                const auto& 输入 = 规则.动作前输入角色;
                return std::count_if(输入.begin(), 输入.end(), [&](const auto& 绑定) {
                    return 绑定.角色 == 谁 && 绑定.实际绑定 == 值;
                }) == 1;
            };
            if (!核角色(*自我, 角色::人类, 新来源前驱人类身份绑定{材料.H})
                || !核角色(*自我, 角色::被认知需求, 新因果需求信息绑定{材料.D})
                || !核角色(*自我, 角色::接收消息, 新来源前驱消息绑定{来源.需求来源.键.接收消息节点})
                || !核角色(*自我, 角色::采用含义, 新来源前驱含义绑定{来源.需求来源.采用含义节点})
                || !核角色(*自我, 角色::认知出现定位, 来源.需求来源.键)
                || !核角色(*自我, 角色::完成服务父需求, 新因果需求信息绑定{上下文->完成服务父需求}))
                return false;
            const auto 受话者 = std::find_if(自我->动作前输入角色.begin(), 自我->动作前输入角色.end(),
                [](const auto& 绑定) { return 绑定.角色 == 角色::自我; });
            if (受话者 == 自我->动作前输入角色.end()) return false;
            const auto* 自我绑定 = std::get_if<新因果普通存在绑定>(&受话者->实际绑定);
            if (!自我绑定 || 自我绑定->存在节点 != 来源.受请求者节点) return false;
            if (!复用需求) return true;
            const auto 管理 = std::find_if(路径.来源规则组.begin(), 路径.来源规则组.end(), [](const auto& 规则) {
                return 规则.规则.定义.步骤 == 步骤::管理关联任务 && 规则.规则.定义.分支 == 分支::新建;
            });
            return 管理 != 路径.来源规则组.end() && 满足(*管理)
                && 核角色(*自我, 角色::自我需求, 新因果需求信息绑定{*复用需求})
                && 核角色(*管理, 角色::自我需求, 新因果需求信息绑定{*复用需求});
        };
        if (std::none_of(路径读回->OR路径组.begin(), 路径读回->OR路径组.end(), 可用)) continue;
        using 处理 = 新筹办来源行动请求候选::分支;
        const 新筹办来源行动请求候选 候选{
            来源, 复用需求 ? 处理::续办任务关联 : 处理::首次承接, 复用需求};
        if (唯一候选 && *唯一候选 != 候选) return {};
        唯一候选 = 候选;
    }
    return 唯一候选;
}

bool 核服务查找结论(const 新任务筹办处理结果& b,const 新任务候选方法材料& c) {
    const auto& w=b.原工作;
    const auto& 因果=b.因果子需求提议;
    if (!w.工作编号 || !w.筹办排除.空() || !b.工作结果 || b.工作结果->原请求!=w
        || c.需求目标.引用内容定位 || c.需求目标.新增成员来源见证 || c.任务节点!=w.任务节点
        || !c.查询完整 || c.查询状态!=新方法操作状态::已找到 || !有效(c.节点) || !有效(c.需求节点)
        || !因果 || 因果->状态!=新任务因果子需求提议状态::无路径 || 因果->路径选择未确定
        || !因果->子需求项组.empty() || !因果->继续推进任务组.empty() || !因果->能力缺口组.empty()
        || !因果->未满足关系组.empty() || !因果->来源前驱前端组.empty()) return false;
    if (b.状态==新任务筹办处理状态::完整无候选并进入等待) {
        const auto& r=b.工作结果->方法召回;
        if (w.种类!=新任务工作种类::查找方法 || !c.候选方法节点组.empty()
            || b.工作结果->状态!=新任务工作处理状态::已发布完整无候选
            || !r || r->状态!=新任务治理方法召回状态::已发布完整无候选 || r->任务节点!=c.任务节点
            || r->需求节点!=c.需求节点 || !r->发布已尝试 || r->候选材料节点!=c.节点
            || !r->方法查询 || r->方法查询->状态!=新方法操作状态::已找到 || !r->方法查询->方法节点组.empty()
            || !r->发布结果 || r->发布结果->材料节点!=c.节点 || !b.独立消费
            || b.独立消费->状态!=新任务治理候选消费状态::已进入等待条件
            || b.独立消费->读回.状态!=新任务治理候选读回状态::已读回完整无候选
            || b.独立消费->读回.材料!=c) return false;
        return true;
    }
    return false;
}

bool 新任务筹办反馈定位::完整() const noexcept {
    return 有效(任务节点)
        && 原工作.工作编号 != 0
        && 原工作.任务节点 == 任务节点
        && (原工作.种类 == 新任务工作种类::查找方法
            || 原工作.种类 == 新任务工作种类::检查条件);
}

bool 新任务等待复核定位::完整() const noexcept {
    return 复核编号 && 定位.完整()
        && ((原因 > 新任务等待原因::无 && 原因 < 新任务等待原因::需核查)
            || 原因 == 新任务等待原因::词典执行前条件未具备);
}

bool 新任务结果反馈定位::完整() const noexcept {
    if (!有效(任务节点) || !有效(执行实例节点) || !有效(影响评估节点)
        || (已发布需求节点 && !有效(*已发布需求节点))
        || !原工作.工作编号 || 原工作.任务节点 != 任务节点) return false;
    if (原工作.种类 == 新任务工作种类::检测本能结果)
        return 原工作.本能结果检测请求
            && 原工作.本能结果检测请求->任务节点 == 任务节点
            && 原工作.本能结果检测请求->执行实例节点 == 执行实例节点
            && !原工作.本能执行请求 && !原工作.本能结果获取请求;
    return 原工作.种类 == 新任务工作种类::获取本能结果
        && 原工作.本能结果获取请求
        && 原工作.本能结果获取请求->任务节点 == 任务节点
        && 原工作.本能结果获取请求->执行实例节点 == 执行实例节点
        && !原工作.本能执行请求 && !原工作.本能结果检测请求;
}

namespace {
std::mutex 管理所有者互斥;
const 新_任务管理线程类* 管理所有者 = nullptr;

std::chrono::milliseconds 等待时长(std::uint64_t 毫秒) noexcept {
    const auto 最大 = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::duration::max() / 4).count();
    return std::chrono::milliseconds((std::min)(毫秒, static_cast<std::uint64_t>(最大)));
}

enum class 筹办派发状态 : std::uint8_t {
    已派发 = 1, 无可派发任务, 资源暂不可用, 已停止, 内部错误
};
}

struct 新_任务管理线程类::实现 final {
    explicit 实现(新_任务类& 任务) noexcept
        : 任务服务(&任务),
          工作线程(new (std::nothrow) 新_任务工作线程类(
              任务, [this] {
                  try {
                      std::lock_guard 锁(互斥);
                      变化.notify_all();
                  } catch (...) {}
              })) {}
    新_任务类* 任务服务;
    // 已失效的旧筹办工作（等待复核放行、零动作回筹办等使旧筹办失效）：任务值→原工作编号。
    std::map<std::uint64_t, std::uint64_t> 失效筹办工作;
    mutable std::mutex 互斥;
    std::mutex 加入互斥;
    std::condition_variable 变化;
    std::thread 线程;
    新任务管理运行配置 配置;
    新任务管理生命周期 生命周期 = 新任务管理生命周期::未启动;
    bool 创建已尝试 = false, 已进入 = false, 停止 = false, 已完成 = false, 已加入 = false;
    std::stop_source 停止源;
    bool 内部错误发生 = false;
    std::function<新表达任务推进结果(稳定编码)> 表达任务推进;
    using 通知类型 = 新外设通知类型;
    std::function<std::optional<稳定编码>(const 新任务调度材料项&)> 外设窗口读取;
    enum class 外设等待种类 { 发现交互, 等待来话, 等待输出 };
    struct 外设监听 final {
        外设等待种类 种类;
        std::optional<稳定编码> 窗口;
        bool 命中(const 新外设变化通知& 提示) const noexcept {
            if (窗口 && *窗口 != 提示.窗口) return false;
            if (种类 == 外设等待种类::发现交互)
                return 提示.类型 == 通知类型::窗口建立 || 提示.类型 == 通知类型::交互确认
                    || 提示.类型 == 通知类型::接收信息;
            if (!窗口) return false;
            if (种类 == 外设等待种类::等待来话) return 提示.类型 == 通知类型::接收信息;
            return 提示.类型 == 通知类型::输出队列变化 || 提示.类型 == 通知类型::发送信息;
        }
        bool operator==(const 外设监听&) const = default;
    };
    // W0 扫描时锁外取材，派发期间和转入等待时共用同一任务的声明。
    struct 筹办外设声明 final {
        稳定编码 需求;
        外设监听 监听;
        bool 待复核 = false;
    };
    std::map<std::uint64_t, 筹办外设声明> 筹办外设监听;
    bool 外设调度待触发 = false;
    bool 本轮又有外设提示 = false;

    std::optional<外设监听> 读取筹办外设监听(const 新任务调度材料项& 项) const {
        if (!外设窗口读取 || !项.任务 || !项.需求治理 || 项.状态 == 新任务调度项状态::结构不一致)
            return {};
        switch (项.定位.任务状态) {
        case 新任务状态::已建立:
        case 新任务状态::待查找方法:
        case 新任务状态::待检查条件:
        case 新任务状态::等待条件: break;
        default: return {};
        }
        bool 发现 = false, 来话 = false;
        for (const auto& 方法 : 项.当前候选方法闭包) {
            if (!方法.本能函数登记名 || 方法.启用状态 != 新方法启用状态::启用) continue;
            const auto 声明=新_本能函数管理类::筹办声明(方法);
            发现 |= 声明.监听发现;
            来话 |= 声明.监听来话;
        }
        if (!发现 && !来话) return {};
        if (发现 && !项.原交互来源需求)
            return 外设监听{外设等待种类::发现交互, {}};
        const auto 窗口 = 外设窗口读取(项);
        if (!窗口) return {};
        return 外设监听{发现 ? 外设等待种类::发现交互 : 外设等待种类::等待来话, 窗口};
    }

    struct 表达任务事件 final {
        稳定编码 任务;
        std::chrono::steady_clock::time_point 可推进时点;
        std::optional<稳定编码> 输出窗{};
        std::optional<新服务反馈工作> 告知{};
        std::uint64_t 在途号{};
        bool 学习来源 = false;
        std::optional<新任务调度材料项> 筹办;
        std::optional<新任务方法选择结果> 同次选择{};
        std::int64_t 入队微秒{}, 就绪微秒{}, 派发微秒{};
    };
    std::vector<表达任务事件> 待推进表达任务;
    struct 消息项 final {
        新任务承接消息 消息;
        std::optional<新任务筹办反馈定位> 父筹办定位;
        std::optional<稳定编码> 条件承接任务;
        std::promise<新任务承接处理结果> 承诺;
        std::shared_future<新任务承接处理结果> 结果 = 承诺.get_future().share();
        std::chrono::steady_clock::time_point 可处理时点;
        std::optional<新任务建立结果> 待核学习首建;
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
        using 钟 = std::chrono::steady_clock;
        钟::time_point 入队{}, 首次{}, 本次{}, 回执{};
        钟::duration 办理{}, 等锁{}, 等锁起点{};
        unsigned 次数 = 0, 入队忙 = 0, 开始忙 = 0;
        void 记入队() noexcept {
            入队 = 钟::now();
            入队忙 = 日志系统内部::工作执行数.load(std::memory_order_relaxed);
        }
        void 记开始() noexcept {
            本次 = 钟::now();
            等锁起点 = 日志系统内部::学习交接计时::任务锁等待;
            if (++次数 == 1) {
                首次 = 本次;
                开始忙 = 日志系统内部::工作执行数.load(std::memory_order_relaxed);
            }
        }
        void 记返回() noexcept {
            回执 = 钟::now();
            办理 += 回执 - 本次;
            等锁 += 日志系统内部::学习交接计时::任务锁等待 - 等锁起点;
        }
        void 输出回执计时() const noexcept {
            try {
                const auto 微秒 = [](钟::duration 值) {
                    return std::chrono::duration_cast<std::chrono::microseconds>(值).count();
                };
                (void)调试日志<调试切片::MANAGER_REPLY>(L"任务管理", L"承接回执", [&] {
                    std::wostringstream 文;
                    文 << L"PID=" << ::GetCurrentProcessId() << L" msg=" << 消息.消息编号
                       << L" kind=" << static_cast<int>(消息.依据) << L" D=" << 消息.需求节点.值
                       << L" T=" << (父筹办定位 ? 父筹办定位->任务节点.值 : 0)
                       << L" W=" << (父筹办定位 ? 父筹办定位->原工作.工作编号 : 0)
                       << L" queued=" << 微秒(入队.time_since_epoch()) << L" start=" << 微秒(首次.time_since_epoch())
                       << L" reply=" << 微秒(回执.time_since_epoch()) << L" queue_us=" << 微秒(首次 - 入队)
                       << L" work_us=" << 微秒(办理) << L" wait_us=" << 微秒(等锁)
                       << L" retry_us=" << 微秒(回执 - 首次 - 办理) << L" attempts=" << 次数
                       << L" workers_in=" << 入队忙 << L" workers_start=" << 开始忙;
                    return 文.str();
                });
            } catch (...) {} // 不改变已交付的承接回执。
        }
#endif
    };
    std::vector<std::shared_ptr<消息项>> 活动;
    std::size_t 普通消息数量已加锁() const noexcept {
        return 活动.size();
    }
    struct 已完成自动决议 final {
        新任务承接消息 消息;
        std::shared_future<新任务承接处理结果> 结果;
    };
    // 普通自动治理分别处理安全根和服务根；保留固定小容量槽位，仅保存最近
    // 已完成自动决议的共享结果，不建立历史消息账。
    std::array<std::optional<已完成自动决议>, 2> 最近自动决议;
    std::function<void()> 治理推进;
    std::unique_ptr<新_任务工作线程类> 工作线程;
    struct 工作占用 final {
        新任务工作请求 请求;
        std::shared_future<新任务工作处理结果> 结果;
        std::optional<新任务工作处理结果> 前置已读回;
        std::uint64_t 派发代次 = 0;
        bool 来话停止移交 = false;
        std::int64_t 检查就绪时{},检查派发时{};
    };
    static_assert(std::is_nothrow_move_constructible_v<新任务工作请求>);
    static_assert(std::is_nothrow_move_constructible_v<工作占用>);
    static_assert(std::is_nothrow_copy_assignable_v<std::shared_future<新任务工作处理结果>>);
    std::vector<工作占用> 活动工作;
    enum class 最终工作领取 : std::uint8_t { 自我待取, 自我确认中, 停止收束中, 已确认 };
    struct 最终工作记录 final {
        工作占用 工作;
        const void* 自我所有者 = nullptr;
        最终工作领取 领取 = 最终工作领取::自我待取;
        bool 提交中 = false, 已通知 = false;
        bool 工作池已确认 = false;
        std::optional<新任务完成结算确认状态> 贡献确认;
        std::optional<新服务值最终消费结果> 最终交付结果;
    };
    // 当前K只指向一个在途请求；已确认编号保留原future，只用于技术交接幂等。
    std::map<std::uint64_t, 最终工作记录> 最终工作组;
    std::map<稳定编码, std::uint64_t> 当前最终工作;
    using 贡献工作键 = std::array<std::uint64_t, 3>;
    std::map<贡献工作键, std::uint64_t> 当前贡献工作;
    std::set<std::uint64_t> 普通工作提交中;
    static 贡献工作键 贡献键(const 新任务贡献反馈定位& 定位) noexcept {
        return {定位.任务节点.值, 定位.执行实例节点.值, 定位.影响评估节点.值};
    }
    bool 贡献占用任务已加锁(std::uint64_t 任务值) const noexcept {
        return std::any_of(当前贡献工作.begin(), 当前贡献工作.end(),
            [&](const auto& 项) { return 项.first[0] == 任务值; });
    }
    // 同T技术占用覆盖pool ACK之后、贡献确认之前的窗口。
    // 该helper只从无manager锁的派发路径进入。
    新任务工作接收结果 提交普通工作(const 新任务工作请求& 请求,
        std::optional<std::uint64_t> 学习选择代次 = {}) {
        工作占用 待安装;
        try {
            std::lock_guard 锁(互斥);
            if (停止 || 已完成) return {新任务工作接收状态::已停止接收, {}};
            for(const auto& 项:活动工作)if(项.请求.工作编号==请求.工作编号) {
                if(项.请求!=请求)return {新任务工作接收状态::身份冲突,{}};
                if(!项.结果.valid())throw std::logic_error("accepted ordinary work future missing");
                return {新任务工作接收状态::精确重复,项.结果};
            }
            // 扫描附带的学习复核不改变扫描职责。学习执行工作从已核裁决回查原条件工作。
            if (学习选择代次) {
                if (*学习选择代次 != 就绪代次 || !已有完整调度材料)
                    return {新任务工作接收状态::任务已占用,{}};
                if (请求.种类 == 新任务工作种类::执行本能动作) {
                    const auto i = 最近自我筹办裁决.find(请求.任务节点.值);
                    if (i == 最近自我筹办裁决.end() || i->second.执行工作 != 请求
                        || !i->second.裁决.定位.原工作.学习查找 || i->second.执行工作已派发)
                        return {新任务工作接收状态::任务已占用,{}};
                }
            }
            if (学习激活.在途 && 请求.任务节点 == 学习激活.在途->定位.T)
                return {新任务工作接收状态::任务已占用,{}};
            if(std::any_of(活动工作.begin(),活动工作.end(),[&](const auto& 项){return 项.请求.任务节点==请求.任务节点;})
                ||贡献占用任务已加锁(请求.任务节点.值)||普通工作提交中.contains(请求.任务节点.值)
                ||std::any_of(最终工作组.begin(),最终工作组.end(),[&](const auto& 项){
                    return 项.second.提交中&&项.second.工作.请求.任务节点==请求.任务节点;
                }))return {新任务工作接收状态::任务已占用,{}};
            if((请求.种类==新任务工作种类::筹办前置语言输入||请求.种类==新任务工作种类::筹办来话模式段
                || (请求.服务反馈 && !请求.服务反馈->执行))
                &&(任务有执行保护已加锁(请求.任务节点.值)||待反馈任务.contains(请求.任务节点.值)
                    ||等待复核占用.contains(请求.任务节点.值)
                    ||有服务结算来源待处理已加锁(请求.任务节点.值)))
                return {新任务工作接收状态::任务已占用,{}};
            const auto 特殊提交数=static_cast<std::size_t>(std::count_if(最终工作组.begin(),最终工作组.end(),
                [](const auto& 项){return 项.second.提交中;}));
            const auto 占用数=活动工作.size()+普通工作提交中.size()+特殊提交数;
            if(占用数>=配置.邮箱容量)return {新任务工作接收状态::邮箱已满,{}};
            // 所有请求内分配及全部在途安装槽均在投池前完成。
            待安装=工作占用{请求,{},{}};
            待安装.派发代次 = 就绪代次;
            if (请求.学习复核) {
                if (!学习激活.在途 || 学习激活.在途->工作号 != 请求.工作编号
                    || 请求.学习复核 != 学习激活.在途->定位) return {新任务工作接收状态::身份冲突, {}};
                学习激活.在途->代次 = 待安装.派发代次;
            }
            if (请求.学习查找 && 请求.种类==新任务工作种类::读取任务调度材料) {
                if (!学习激活.在途 || 学习激活.在途->工作号!=请求.工作编号
                    || 学习激活.在途->定位!=请求.学习查找->来源) return {新任务工作接收状态::身份冲突,{}};
                学习激活.在途->代次=待安装.派发代次;
            }
            活动工作.reserve(占用数+1);
            if (请求.种类 == 新任务工作种类::查找方法 || 请求.种类 == 新任务工作种类::检查条件) {
                const auto 原 = 筹办知识基线.find(请求.任务节点.值);
                if (请求.学习查找) {
                    const auto i=学习查找.项.find(请求.任务节点.值);
                    if (!配置.启用直属学习查找 || !学习激活.开放 || i==学习查找.项.end()
                        || i->second.定位!=*请求.学习查找 || !i->second.材料 || !学习任务可复核已加锁(请求.任务节点))
                        return {新任务工作接收状态::任务已占用,{}};
                    if (请求.种类==新任务工作种类::检查条件)
                        待安装.检查就绪时=i->second.检查就绪微秒;
                    if (i->second.当前==查阶::就绪)
                        筹办知识基线.insert_or_assign(请求.任务节点.值,筹办知识记录{请求,{},待安装.派发代次,i->second.材料});
                    else if (i->second.当前!=查阶::查找中 || i->second.工作号!=请求.工作编号
                        || 原==筹办知识基线.end() || 原->second.原工作!=请求 || !原->second.学习)
                        return {新任务工作接收状态::身份冲突,{}};
                } else if (原 == 筹办知识基线.end() || 原->second.原工作 != 请求) {
                const auto it=调度材料.find(请求.任务节点.值);
                const auto* 材料=it!=调度材料.end() ? &it->second : nullptr;
                if (!材料) {
                    const auto e=std::ranges::find(待推进表达任务,请求.任务节点,&表达任务事件::任务);
                    if (e!=待推进表达任务.end() && e->筹办) 材料=&*e->筹办;
                }
                if (!材料 || !材料->需求 || 材料->定位.任务节点!=请求.任务节点
                    || 材料->定位.需求节点!=材料->需求->节点)
                    throw std::logic_error("planning knowledge baseline missing before dispatch");
                筹办知识基线.insert_or_assign(请求.任务节点.值, 筹办知识记录{请求,*材料,待安装.派发代次});
                }
            }
            if(!普通工作提交中.insert(请求.任务节点.值).second)
                throw std::logic_error("ordinary submission reservation changed under manager lock");
        }catch(const std::bad_alloc&){return {新任务工作接收状态::资源失败,{}};}
        catch(const std::length_error&){return {新任务工作接收状态::资源失败,{}};}
        if (请求.种类==新任务工作种类::检查条件)
            待安装.检查派发时=新任务工作处理结果::单调微秒();
        const auto 接收 = 工作线程->提交分层工作(请求, 学习选择代次.has_value());
        try {
            std::lock_guard 锁(互斥);
            if (接收.状态 == 新任务工作接收状态::已接收 || 接收.状态 == 新任务工作接收状态::精确重复) {
                if (!接收.处理结果.valid()) throw std::logic_error("普通工作已接收但future缺失");
                待安装.结果=接收.处理结果;
                活动工作.push_back(std::move(待安装));
            }
            // 先安装活动项再释放提交占用，避免self确认窗口漏看已入池工作。
            普通工作提交中.erase(请求.任务节点.值);
            变化.notify_all();
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"普通工作交接", L"池返回后无法保存原future");
        }
        return 接收;
    }
    新服务值结算确认接口* 最终消费端口 = nullptr;
    std::set<std::uint64_t> 阻塞任务;
    // 只承载可以被新的筹办输入替代的W1/W2来源；其它保护仍在阻塞任务。
    std::set<std::uint64_t> 筹办阻塞任务;
    struct 表达补问等待 final {
        稳定编码 任务;
        稳定编码 表达需求;
        std::optional<std::chrono::steady_clock::time_point> 下次读取;
        std::optional<稳定编码> 接收窗{};
        std::optional<稳定编码> 双栏表达任务{};
        std::optional<稳定编码> 询问执行{};
    };
    // Q -> 原任务与正式表达需求。没有读取时点时由原 Q 的通知唤醒。
    std::map<稳定编码,表达补问等待> 等待表达补问答案;
    std::map<std::uint64_t,稳定编码> 同事项暂停询问;
    // W0是完整只读快照，不授予执行许可；接受新工作后移出本轮就绪集合。
    std::map<std::uint64_t, 新任务调度材料项> 调度材料;
    bool 已有完整调度材料 = false, 调度待触发 = true;
    std::optional<新任务工作请求> 待派调度工作;
    // 各层未接纳请求独立保留原工作号，学习重试不能占住双根筹办入口。
    std::array<std::optional<新任务工作请求>,2> 各层待派筹办;
    新学习激活管理 学习激活;
    新学习查找管理 学习查找;
    using 查阶=新学习查找管理::阶段;

    void 撤回待派扫描已加锁() noexcept {
        if (待派调度工作) 学习激活.释放(*待派调度工作);
        待派调度工作.reset();
    }

    bool 学习任务可复核已加锁(稳定编码 T) const {
        return !停止源.stop_requested() && !停止 && !已完成 && !服务结算来源排空中 && 学习激活.开放
            && !普通工作提交中.contains(T.值) && !贡献占用任务已加锁(T.值)
            && !任务有执行保护已加锁(T.值) && !待反馈任务.contains(T.值)
            && !等待复核占用.contains(T.值) && !筹办阻塞任务.contains(T.值)
            && !阻塞任务.contains(T.值) && !等待来源.contains(T.值)
            && !有服务结算来源待处理已加锁(T.值)
            && std::ranges::none_of(活动工作, [T](const auto& x){ return x.请求.任务节点 == T; })
            && std::ranges::none_of(最终工作组, [T](const auto& x){ return x.second.工作.请求.任务节点 == T; });
    }
    std::set<std::uint64_t> 零动作失效调度工作;
    std::chrono::steady_clock::time_point 下一调度时点{}, 最早事件调度时点{};
    struct 等待来源记录 final {
        新任务信息 任务;
        新任务等待原因 原因 = 新任务等待原因::未分类;
        std::optional<新任务工作请求> 原工作;
    };
    std::map<std::uint64_t, 等待来源记录> 等待来源;
    std::set<std::uint64_t> 等待目标复核;
    std::set<std::uint64_t> 词典待刷新等待依赖;
    // 复合目标分解后等子任务取得材料的父任务：子需求→父任务。这类“需求材料未到”等待只由
    // 子任务状态变化触发复核（2026-11-11 用户裁决：等待状态等消息触发），不按扫描周期复核。
    std::map<std::uint64_t, std::uint64_t> 复合子需求父任务;
    bool 有复合子任务等待已加锁(std::uint64_t 父任务值) const noexcept {
        return std::any_of(复合子需求父任务.begin(), 复合子需求父任务.end(),
            [&](const auto& 项) { return 项.second == 父任务值; });
    }
    std::map<std::uint64_t, 新任务工作请求> 筹办延后重入;
    std::array<std::uint64_t,2> 各层轮转起点{}; // 筹办派发轮转起点（仅调度公平，不含业务语义）
    struct 等待复核记录 final {
        新任务等待复核定位 定位;
        std::optional<新自我等待复核决议> 决议;
        bool 已反馈 = false, 已终结 = false, 准备已尝试 = false;
        bool 知识直接重筹 = false, 仅登记依赖 = false;
        // 准备重新筹办遇读取期间材料变化（预期已变化）时的退避重试时点。
        std::chrono::steady_clock::time_point 可重试时点{};
        // DEP-READY-WAKE B：复核记录建立时的就绪代次（self复核读取在其后进行）。
        std::uint64_t 登记代次 = 0;
    };
    std::map<std::uint64_t, 等待复核记录> 等待复核组;
    std::set<std::uint64_t> 等待复核占用;
    std::map<std::uint64_t, 新任务调度材料项> 上次等待材料;
    struct 筹办知识记录 final {
        新任务工作请求 原工作;
        新任务调度材料项 材料;
        std::uint64_t 派发代次 = 0;
        std::shared_ptr<const 新学习查找回执> 学习;
    };
    std::map<std::uint64_t, 筹办知识记录> 筹办知识基线;
    std::uint64_t 下一等待复核编号 = 1;
    std::chrono::steady_clock::time_point 下一条件复核时点{};
    // 复核自适应限频（仅调度节奏，不含业务语义）：一轮复核结束后，下次不早于“本轮耗时×3”之后，
    // 使同步领域读取在主循环中的占比不超过约四分之一，派发不被连续复核挤占。
    static auto 复核后时点(std::chrono::steady_clock::time_point 末,
        std::chrono::steady_clock::duration 耗时) noexcept { return 末 + 耗时 * 3; }
    struct 复核限频守卫 final {
        实现& 主;
        std::chrono::steady_clock::time_point& 下次;
        std::chrono::steady_clock::time_point 起 = std::chrono::steady_clock::now();
        复核限频守卫(实现& m, std::chrono::steady_clock::time_point& n) noexcept : 主(m), 下次(n) {}
        复核限频守卫(const 复核限频守卫&) = delete;
        复核限频守卫& operator=(const 复核限频守卫&) = delete;
        ~复核限频守卫() {
            try {
                const auto 末 = std::chrono::steady_clock::now();
                const auto 候 = 复核后时点(末,末-起);
                std::lock_guard 锁(主.互斥);
                if (候 > 下次) 下次 = 候;
            } catch (...) {}
        }
    };
    std::chrono::steady_clock::time_point 下一工作消费时点{};
    std::optional<新任务调度读取状态> 最近调度读取状态;
    std::vector<稳定编码> 最近调度异常任务;
    std::map<std::uint64_t, 新任务筹办处理结果> 最近筹办结果;
    struct 来源请求等待记录 final {
        新任务筹办反馈定位 定位;
        新任务信息 原任务;
        新自我筹办裁决::来源行动请求回执材料 回执;
        bool 复核待触发 = false;
    };
    std::map<std::uint64_t, 来源请求等待记录> 来源请求等待组;
    std::chrono::steady_clock::time_point 下次来源请求复核{};
    std::optional<std::pair<稳定编码,std::uint64_t>> 最近来话反馈占用;
    std::set<std::uint64_t> 待反馈任务;
    struct 自我筹办裁决记录 final {
        新自我筹办裁决 裁决;
        bool 已完成接收 = false;
        bool 执行工作已派发 = false;
        std::optional<新任务工作请求> 执行工作;
        std::vector<新任务已确认条件子需求> 已确认子需求组;
        // 与成功D一一对应；收到回执即预分配，尚未送达也占等待位置。
        std::vector<std::shared_ptr<消息项>> 子需求承接组;
        std::vector<bool> 子需求承接完成组;
        std::vector<bool> 条件准备依据已交付组;
        std::set<std::uint64_t> 来源变化子需求;
        bool 条件复核待触发 = false;
        bool 外设提前复核 = false;
        bool 条件交接失败 = false;
        bool 条件来源待重筹办 = false;
    };
    std::map<std::uint64_t, 自我筹办裁决记录> 最近自我筹办裁决;
    // R112（5260 §5.5第6项）：挂起依据由父任务虚拟存在的“不合法子需求”持久特征承载，挂起与
    // 恢复以特征为准。特征只存子需求节点，被排除候选（方法/分解/因果依据）的身份无法从持久事实
    // 重建，故本表只作运行期候选缓存：键为父任务，每条记被排除的候选及依赖它的不合法子需求；
    // 子需求恢复合法时从全部候选中移除，与特征同步。重启后缓存为空，由同一候选再次经过自我发送点
    // 时的通知补回。
    struct 子需求挂起依据 final {
        新子需求不合法候选 候选;
        std::set<std::uint64_t> 子需求;
    };
    std::map<std::uint64_t, std::vector<子需求挂起依据>> 子需求不合法挂起;
    // 处于“子需求不合法”而无运行期候选缓存（重启后）的任务，已按特征读回处理过的集合：特征非空
    // 继续挂起等方法知识变化，特征为空即无挂起依据，重新筹办。
    std::set<std::uint64_t> 子需求不合法已读回;
    // 挂起依据新增后待重新筹办（排除依据中的候选找其它方法）的任务。
    std::set<std::uint64_t> 子需求不合法待重筹办;
    // 排除后再无可用候选、留在“子需求不合法”等方法知识变化的任务；学习结束时转入待重筹办。
    std::set<std::uint64_t> 子需求不合法等方法知识;
    bool 子需求不合法方法知识变化 = false;
    // 由挂起依据形成本任务的筹办排除集；无依据时为空。
    新任务筹办排除集 筹办排除集已加锁(std::uint64_t 任务值) const {
        新任务筹办排除集 排除;
        const auto 位置 = 子需求不合法挂起.find(任务值);
        if (位置 == 子需求不合法挂起.end()) return 排除;
        for (const auto& 依据 : 位置->second) {
            switch (依据.候选.种类) {
            case 新子需求不合法候选种类::条件方法:
                排除.方法节点组.push_back(依据.候选.方法节点); break;
            case 新子需求不合法候选种类::复合分解:
                if (依据.候选.复合分解) 排除.复合分解组.push_back(*依据.候选.复合分解); break;
            case 新子需求不合法候选种类::因果路径:
                if (依据.候选.因果依据) 排除.因果依据组.push_back(*依据.候选.因果依据); break;
            }
        }
        return 排除;
    }
    // 与等待复核放行重新筹办同一组控制面记录；不触碰执行保护、学习占用或结算来源。
    void 清除筹办控制记录已加锁(std::uint64_t 任务值) {
        if (const auto 来源 = 来源请求等待组.find(任务值); 来源 != 来源请求等待组.end()) {
            const auto 依赖 = 依赖等待.find({任务值, 依赖等待种类::调度});
            if (依赖 != 依赖等待.end() && 依赖->second.来源请求定位 == 来源->second.定位)
                撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
            来源请求等待组.erase(来源);
        }
        最近筹办结果.erase(任务值);
        待反馈任务.erase(任务值);
        最近自我筹办裁决.erase(任务值);
        筹办阻塞任务.erase(任务值);
        等待来源.erase(任务值);
        上次等待材料.erase(任务值);
        等待目标复核.erase(任务值);
        筹办延后重入.erase(任务值);
    }
    struct 条件准备待交付项 final {
        新任务筹办反馈定位 原定位;
        新任务条件子需求提议 原提议;
        新任务已确认条件子需求 已确认项;
        friend bool operator==(const 条件准备待交付项&, const 条件准备待交付项&) = default;
    };
    using 条件准备待交付指针 = std::shared_ptr<const 条件准备待交付项>;
    std::map<std::uint64_t, 条件准备待交付指针> 待交付条件准备组;
    struct 因果子需求承接进度 final {
        std::shared_ptr<const 新任务治理承接结果> 最近本次回执;
        std::shared_ptr<const 新任务治理承接结果> 写入尝试依据回执;
        std::optional<std::pair<稳定编码,稳定编码>> 已证任务与虚拟存在;
        std::shared_ptr<const 新任务治理承接结果> 身份依据回执;
        std::shared_ptr<const 新任务治理承接结果> 任务副本依据回执;
        std::shared_ptr<const 新任务治理承接结果> 虚拟存在副本依据回执;
        std::shared_ptr<const 新任务治理承接结果> 激活尝试依据回执;
        std::shared_ptr<const 新任务治理承接结果> 激活生效依据回执;
    };
    using 因果承接回执指针=std::shared_ptr<const 新任务治理承接结果>;
    using 因果承接身份=std::optional<std::pair<稳定编码,稳定编码>>;
    using 因果重筹办前缀=std::optional<std::pair<新任务调度定位,新任务操作状态>>;
    static_assert(std::is_nothrow_move_constructible_v<新任务治理承接结果>
        &&std::is_nothrow_move_assignable_v<新任务治理承接结果>
        &&std::is_nothrow_destructible_v<新任务治理承接结果>);
    static_assert(std::is_nothrow_move_constructible_v<因果承接回执指针>
        &&std::is_nothrow_move_assignable_v<因果承接回执指针>
        &&std::is_nothrow_copy_constructible_v<因果承接回执指针>
        &&std::is_nothrow_copy_assignable_v<因果承接回执指针>
        &&std::is_nothrow_constructible_v<因果承接回执指针,std::shared_ptr<新任务治理承接结果>&&>);
    static_assert(std::is_nothrow_move_constructible_v<因果承接身份>
        &&std::is_nothrow_move_assignable_v<因果承接身份>
        &&std::is_nothrow_copy_constructible_v<因果承接身份>
        &&std::is_nothrow_copy_assignable_v<因果承接身份>
        &&std::is_nothrow_move_constructible_v<因果重筹办前缀>
        &&std::is_nothrow_move_assignable_v<因果重筹办前缀>);
    struct 因果等待记录 final {
        新任务筹办反馈定位 定位;
        新自我筹办裁决::因果采用回执 回执;
        新任务因果等待依据 依据;
        std::vector<bool> 子需求已承接;
        bool 来源已变化 = false;
        // 复核由事件定向触发：建立时一次；所依赖的子需求任务或待推进任务状态变化时再触发。
        // 没有任何子需求和待推进任务的记录无可触发事件，仍按定时复核。
        bool 复核待触发 = true;
        std::optional<外设监听> 监听;
        bool 外设提前复核 = false;
        std::shared_ptr<const 新因果计算请求> 已算依据;
        std::shared_ptr<const 新因果计算回执> 已算回执;
        std::vector<因果子需求承接进度> 子需求承接进度;
        因果重筹办前缀 重新筹办前缀;
        std::shared_ptr<const 新任务因果子需求提议> 定时前读;
        std::chrono::steady_clock::duration 上次完整复核用时{};
        std::chrono::steady_clock::time_point 下次定时复核{};
    };
    std::map<std::uint64_t, 因果等待记录> 因果等待组;

    bool 因果等待可随原工作退出已加锁(const 因果等待记录& 等,稳定编码 T,稳定编码 D) const {
        const auto 原=最近筹办结果.find(T.值);
        const auto 裁决=最近自我筹办裁决.find(T.值);
        return 等.定位.任务节点==T && 等.依据.采用依据.请求.父需求节点==D
            && 原!=最近筹办结果.end() && 原->second.原工作==等.定位.原工作
            && 裁决!=最近自我筹办裁决.end() && 裁决->second.裁决.定位==等.定位
            && 裁决->second.裁决.因果回执==等.回执
            && 等.子需求已承接.size()==等.依据.子需求节点组.size()
            && std::all_of(等.子需求已承接.begin(),等.子需求已承接.end(),[](bool 已接){return 已接;});
    }
    std::chrono::steady_clock::time_point 下一因果复核时点{};

    using 因果等待组织快照 = std::vector<std::pair<bool, std::pair<稳定编码, 稳定编码>>>;
    // 调用者持管理锁。false为D引用，true为直接T引用，不混淆两个身份空间。
    // 诊断责任：向上送出；调用者已取得本manager原锁。
    因果等待组织快照 读取因果等待组织已加锁(std::stop_token 停止 = {}) const {
        检查因果提交停止(停止);
        因果等待组织快照 结果;
        for (const auto& [_, 记录] : 因果等待组) {
            检查因果提交停止(停止);
            for (auto D : 记录.依据.子需求节点组) {
                检查因果提交停止(停止);
                结果.push_back({false, {记录.定位.任务节点, D}});
            }
            for (auto T : 记录.依据.待推进任务组) {
                检查因果提交停止(停止);
                结果.push_back({true, {记录.定位.任务节点, T}});
            }
        }
        for (const auto& [_, 记录] : 最近自我筹办裁决) {
            检查因果提交停止(停止);
            for (const auto& D : 记录.已确认子需求组) {
                检查因果提交停止(停止);
                结果.push_back({false, {记录.裁决.定位.任务节点, D.需求节点}});
            }
        }
        检查因果提交停止(停止);
        std::sort(结果.begin(), 结果.end());
        检查因果提交停止(停止);
        结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
        检查因果提交停止(停止);
        return 结果;
    }

    // 只复制manager的等待组织；D→T在锁外由任务owner正式读取。
    std::vector<新因果任务等待边> 读取因果等待边内部(
        因果等待组织快照* 组织快照 = nullptr, std::stop_token 停止 = {}) const {
        检查因果提交停止(停止);
        std::vector<std::pair<稳定编码, 稳定编码>> 需求边;
        std::vector<新因果任务等待边> 结果;
        {
            auto 锁 = 获取因果提交锁(互斥, 停止);
            if (组织快照) *组织快照 = 读取因果等待组织已加锁(停止);
            for (const auto& [_, 记录] : 因果等待组) {
                检查因果提交停止(停止);
                const auto 父任务 = 记录.定位.任务节点;
                for (auto 子需求 : 记录.依据.子需求节点组) {
                    检查因果提交停止(停止);
                    需求边.emplace_back(父任务, 子需求);
                }
                for (auto 候选 : 记录.依据.待推进任务组) {
                    检查因果提交停止(停止);
                    结果.push_back({父任务, 候选});
                }
            }
            for (const auto& [_, 记录] : 最近自我筹办裁决) {
                检查因果提交停止(停止);
                for (const auto& 子需求 : 记录.已确认子需求组) {
                    检查因果提交停止(停止);
                    需求边.emplace_back(记录.裁决.定位.任务节点, 子需求.需求节点);
                }
            }
        }
        for (const auto& [父任务, 子需求] : 需求边) {
            检查因果提交停止(停止);
            const auto 读取 = 任务服务->查询需求任务(子需求, 停止);
            if (std::holds_alternative<新任务因果读取取消>(读取)) throw 新任务因果读取取消{};
            const auto& 子任务 = std::get<std::optional<稳定编码>>(读取);
            检查因果提交停止(停止);
            if (子任务) 结果.push_back({父任务, *子任务});
        }
        const auto 小于 = [](const auto& 左, const auto& 右) {
            return std::pair{左.等待任务节点, 左.被等待任务节点}
                < std::pair{右.等待任务节点, 右.被等待任务节点};
        };
        检查因果提交停止(停止);
        std::sort(结果.begin(), 结果.end(), 小于);
        检查因果提交停止(停止);
        结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
        检查因果提交停止(停止);
        return 结果;
    }

    // 诊断责任：向上送出；只由两个筹办提交入口调用。
    新自我因果筹办提交结果 提交因果筹办裁决内部(
        const 新自我筹办裁决&, std::stop_token);
    新自我因果筹办提交结果 提交非执行筹办裁决内部(
        const 新自我筹办裁决&, const std::optional<新任务因果子需求提议>&,
        std::stop_token);
    新自我因果筹办提交结果 提交来源行动请求裁决内部(
        const 新自我筹办裁决&, std::stop_token);
    std::map<std::uint64_t, 新任务执行处理结果> 最近执行结果;
    // 只有运行期定位；正式结果仍从同一T/X读取，不保存第二份状态材料。
    struct 结果等待记录 final {
        稳定编码 执行实例节点;
        std::chrono::steady_clock::time_point 下次检测时点{};
        bool 待检测 = true;
        std::optional<外设监听> 监听;
        bool 在途期间再次唤醒 = false;
        std::optional<新任务工作请求> 原检测工作;
        bool 已派发 = false;
        // DEP-READY-WAKE B：检测工作派发时的就绪代次；登记依赖等待时比对，变化即复核一次。
        std::uint64_t 派发代次 = 0;
        // 只在本次执行取不到任何依赖键（保底不永久停住）时保留按资源间隔的复核。补问等答案执行
        // 由语言owner的问题答案就绪通知按问题节点键唤醒（ASK-READ-SCENE v0.5 §3.2）。
        bool 无依赖键按时复核 = false;
        bool 已补查评估漂移 = false;
    };
    std::map<std::uint64_t, 结果等待记录> 结果等待任务;

    // DEP-READY-WAKE B（设计4.2—4.4）：依赖精确唤醒。等待者登记“缺的是什么”（依赖键），
    // 就绪通知只唤醒依赖有交集的等待；就绪消息只提示重读，不携带结论。每接纳一次就绪通知
    // 就绪代次加一；登记前先读代次再做领域读取，登记时代次已变即复核一次、不登记。
    enum class 依赖等待种类 : std::uint8_t { 调度 = 1, 结果, 因果, 本能续接 };
    struct 本能续接记录 final {
        稳定编码 执行实例节点;
        稳定编码 来源{};
        bool 待推进 = false, 已派发 = false, 在途期间再次唤醒 = false;
        std::optional<新任务工作请求> 原工作;
        // 仅记本次在途交接已通知的事实身份，避免同一等待回执反复唤醒自身。
        std::optional<稳定编码> 已通知动作, 已通知状态, 已通知动态, 已通知采用身份;
    };
    std::map<std::uint64_t, 本能续接记录> 本能续接任务;
    struct 本能执行前等待记录 final {
        新任务调度定位 定位;
        std::vector<新任务依赖键> 附加依赖键;
    };
    std::map<std::uint64_t, 本能执行前等待记录> 本能执行前等待;
    std::uint64_t 最近本能续接任务值 = 0;
    using 依赖等待者 = std::pair<std::uint64_t, 依赖等待种类>;
    struct 依赖等待项 final {
        std::vector<新任务依赖键> 键组;
        std::uint64_t 登记代次 = 0;
        // 各种类等待的原定位；消费和扫描时核对，定位已变的登记视为失效。
        std::optional<新任务调度定位> 调度定位;
        std::optional<稳定编码> 执行实例节点;
        std::optional<新任务筹办反馈定位> 因果定位;
        std::optional<新任务筹办反馈定位> 来源请求定位;
        std::optional<新学习查找定位> 学习定位;
    };
    std::map<依赖等待者, 依赖等待项> 依赖等待;
    std::map<新任务依赖键, std::set<依赖等待者>> 依赖等待组;
    std::uint64_t 就绪代次 = 0;
    // 外部输入（事实变化）带来的状态节点，由管理循环在锁外换算为就绪事实。
    std::vector<稳定编码> 待换算就绪状态;
    enum class 依赖登记结果 : std::uint8_t { 已登记 = 1, 需立即复核, 无依赖键 };

    void 撤销依赖等待已加锁(std::uint64_t 任务值, 依赖等待种类 种类) noexcept {
        const auto 位置 = 依赖等待.find({任务值, 种类});
        if (位置 == 依赖等待.end()) return;
        for (const auto& 键 : 位置->second.键组) {
            const auto 组 = 依赖等待组.find(键);
            if (组 == 依赖等待组.end()) continue;
            组->second.erase(位置->first);
            if (组->second.empty()) 依赖等待组.erase(组);
        }
        依赖等待.erase(位置);
    }

    // 调用者持manager锁；只登记内存进度，不做领域读取。
    依赖登记结果 登记依赖等待已加锁(std::uint64_t 任务值, 依赖等待种类 种类, 依赖等待项 项) {
        撤销依赖等待已加锁(任务值, 种类);
        if (项.登记代次 != 就绪代次) return 依赖登记结果::需立即复核;
        if (项.键组.empty()) return 依赖登记结果::无依赖键;
        const 依赖等待者 者{任务值, 种类};
        for (const auto& 键 : 项.键组) 依赖等待组[键].insert(者);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        // 临时诊断（依赖唤醒排查）：持manager锁写人读日志，只投影内存键组。
        try {
            std::wostringstream 文本;
            文本 << L"任务=" << 任务值 << L" 种类=" << static_cast<int>(种类) << L" 键=";
            for (const auto& 键 : 项.键组)
                文本 << static_cast<int>(键.种类) << L"/" << 键.节点.值 << L"/" << 键.特征类型.值 << L",";
            (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程", L"登记依赖等待", 文本.str());
        } catch (...) {}
#endif
        依赖等待.insert_or_assign(者, std::move(项));
        return 依赖登记结果::已登记;
    }

    struct 来源请求依赖预备 final {
        std::map<依赖等待者, 依赖等待项> 记录;
        std::map<新任务依赖键, std::set<依赖等待者>> 反向组;
    };

    static 来源请求依赖预备 预备来源请求依赖(
        const 来源请求等待记录& 来源, std::uint64_t 代次) {
        const 依赖等待者 者{来源.定位.任务节点.值, 依赖等待种类::调度};
        来源请求依赖预备 预备;
        依赖等待项 项;
        项.键组 = 来源.回执.等待键组;
        项.登记代次 = 代次;
        项.来源请求定位 = 来源.定位;
        for (const auto& 键 : 项.键组) 预备.反向组[键].insert(者);
        预备.记录.emplace(者, std::move(项));
        return 预备;
    }

    void 安装来源请求依赖已加锁(来源请求等待记录& 来源, 来源请求依赖预备& 预备) {
        const auto& [者, 项] = *预备.记录.begin();
        来源.复核待触发 = 项.登记代次 != 就绪代次;
        if (来源.复核待触发) return;
        if (依赖等待.contains(者))
            throw std::logic_error("source request wait would replace another scheduling dependency");
        依赖等待.merge(预备.记录);
        依赖等待组.merge(预备.反向组);
        for (auto& [键, 等待者] : 预备.反向组) 依赖等待组.at(键).merge(等待者);
    }

    void 推进来源请求等待() noexcept {
        try {
            const auto 停止令牌 = 停止源.get_token();
            std::vector<来源请求等待记录> 待复核;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成 || std::chrono::steady_clock::now() < 下次来源请求复核) return;
                下次来源请求复核 = std::chrono::steady_clock::now() + 等待时长(配置.资源重试间隔毫秒);
                for (const auto& [任务值, 来源] : 来源请求等待组) {
                    const auto 筹办 = 最近筹办结果.find(任务值);
                    const auto 失效 = 失效筹办工作.find(任务值);
                    if (来源.复核待触发 || 筹办 == 最近筹办结果.end()
                        || 筹办->second.原工作 != 来源.定位.原工作
                        || (失效 != 失效筹办工作.end() && 失效->second == 来源.定位.原工作.工作编号))
                        待复核.push_back(来源);
                }
            }
            for (const auto& 来源 : 待复核) {
                检查因果提交停止(停止令牌);
                const auto 任务值 = 来源.定位.任务节点.值;
                新任务筹办排除集 排除;
                std::uint64_t 代次;
                {
                    std::lock_guard 锁(互斥);
                    排除 = 筹办排除集已加锁(任务值);
                    代次 = 就绪代次;
                }
                auto 任务读取 = 任务服务->获取任务(来源.定位.任务节点, 停止令牌);
                if (std::holds_alternative<新任务因果读取取消>(任务读取)) return;
                const auto& 当前任务 = std::get<std::optional<新任务信息>>(任务读取);
                const bool 状态同工 = 当前任务 && 当前任务->需求节点 == 来源.原任务.需求节点
                    && 当前任务->当前状态 == 来源.原任务.当前状态;
                bool 同源仍拒绝 = false;
                if (状态同工) {
                    const auto 边 = 读取因果等待边内部(nullptr, 停止令牌);
                    const auto 当前读 = 任务服务->提议任务因果子需求(
                        来源.定位.任务节点, 边, 停止令牌, 排除);
                    if (std::holds_alternative<新任务因果读取取消>(当前读)) return;
                    const auto& 当前 = std::get<新任务因果子需求提议>(当前读);
                    if (当前.状态 == 新任务因果子需求提议状态::资源延后
                        || 当前.状态 == 新任务因果子需求提议状态::材料已变化) continue;
                    using 终态 = 新自我筹办裁决::来源行动请求回执材料::终态;
                    if (来源.回执.状态 == 终态::来源不适用) {
                        const auto& 原来源 = 来源.回执.来源;
                        const auto* 上下文 = 当前.依据 && 当前.依据->请求.来源前驱上下文
                            ? &*当前.依据->请求.来源前驱上下文 : nullptr;
                        // 无可交付候选不等于原发生已经换版。只凭正式来源变化解除稳定拒绝。
                        同源仍拒绝 = !上下文 || std::none_of(
                            上下文->完整候选组.begin(), 上下文->完整候选组.end(), [&](const auto& 材料) {
                                if (材料.H != 原来源.来源人类节点 || !材料.H当前需求特征引用本D)
                                    return false;
                                if (材料.D != 原来源.被认知需求节点) return true;
                                if (!材料.正式请求) return false;
                                const auto& 新来源 = 材料.正式请求->来源;
                                return (新来源.本次发生状态 && 新来源.本次发生状态 != 原来源.本次发生状态)
                                    || (新来源 == 原来源 && 材料.同源自我需求 && 材料.唯一任务);
                            });
                    }
                }
                std::set<std::uint64_t> 待目标复核{任务值};
                auto 预备 = 同源仍拒绝 ? std::optional{预备来源请求依赖(来源, 代次)} : std::nullopt;
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                const auto 当前 = 来源请求等待组.find(任务值);
                if (当前 == 来源请求等待组.end() || 当前->second.定位 != 来源.定位
                    || 当前->second.回执 != 来源.回执) continue;
                const auto 筹办 = 最近筹办结果.find(任务值);
                const auto 失效 = 失效筹办工作.find(任务值);
                const bool 同工 = 筹办 != 最近筹办结果.end() && 筹办->second.原工作 == 来源.定位.原工作
                    && (失效 == 失效筹办工作.end() || 失效->second != 来源.定位.原工作.工作编号);
                const auto 依赖 = 依赖等待.find({任务值, 依赖等待种类::调度});
                if (依赖 != 依赖等待.end() && 依赖->second.来源请求定位 != 来源.定位) continue;
                if (同工 && (复核占用或旧筹办已失效已加锁(来源.定位)
                    || 任务有执行保护已加锁(任务值))) continue;
                if (同工 && 同源仍拒绝) {
                    安装来源请求依赖已加锁(当前->second, *预备);
                    continue;
                }
                if (依赖 != 依赖等待.end()) 撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
                来源请求等待组.erase(当前);
                if (!同工) continue;
                if (!状态同工 || 当前任务->当前状态 == 新任务状态::待查找方法) {
                    筹办阻塞任务.erase(任务值);
                } else {
                    等待目标复核.merge(待目标复核);
                }
                调度待触发 = true;
                变化.notify_all();
            }
        } catch (const 新任务因果读取取消&) {
        } catch (const std::bad_alloc&) {
        } catch (const std::length_error&) {
        } catch (...) { 报告工程停止("source action request wait recheck failed"); }
    }

    bool 调度依赖已登记已加锁(std::uint64_t 任务值, const 新任务调度定位& 定位) noexcept {
        const auto 位置 = 依赖等待.find({任务值, 依赖等待种类::调度});
        if (位置 == 依赖等待.end()) return false;
        if (位置->second.调度定位 == 定位) return true;
        撤销依赖等待已加锁(任务值, 依赖等待种类::调度); // 任务已离开原等待定位：登记失效。
        return false;
    }

    bool 因果依赖已登记已加锁(std::uint64_t 任务值, const 新任务筹办反馈定位& 定位) const noexcept {
        const auto 位置 = 依赖等待.find({任务值, 依赖等待种类::因果});
        return 位置 != 依赖等待.end() && 位置->second.因果定位 == 定位;
    }

    // 命中的等待按原种类消费：调度等待→等待目标复核；结果等待→待检测（在途则在途期间再次唤醒）；
    // 因果等待→复核待触发。消费即撤销登记，复核后仍等待时重新登记。
    void 消费依赖等待已加锁(const 依赖等待者& 者) {
        const auto 位置 = 依赖等待.find(者);
        if (位置 == 依赖等待.end()) return;
        const auto 项 = 位置->second;
        撤销依赖等待已加锁(者.first, 者.second);
        switch (者.second) {
        case 依赖等待种类::调度: {
            if (项.学习定位) {
                const auto i=学习查找.项.find(者.first);
                if (i==学习查找.项.end() || i->second.定位!=*项.学习定位) break;
                i->second.已提醒=true;
            } else if (项.来源请求定位) {
                const auto 来源 = 来源请求等待组.find(者.first);
                if (来源 == 来源请求等待组.end() || 来源->second.定位 != 项.来源请求定位) break;
                来源->second.复核待触发 = true;
            } else {
                等待目标复核.insert(者.first);
            }
            调度待触发 = true;
            break;
        }
        case 依赖等待种类::结果: {
            const auto 记录 = 结果等待任务.find(者.first);
            if (记录 == 结果等待任务.end() || !项.执行实例节点
                || 记录->second.执行实例节点 != *项.执行实例节点) break;
            if (记录->second.已派发) 记录->second.在途期间再次唤醒 = true;
            else 记录->second.待检测 = true;
            break;
        }
        case 依赖等待种类::因果: {
            const auto 记录 = 因果等待组.find(者.first);
            if (记录 == 因果等待组.end() || 项.因果定位 != 记录->second.定位) break;
            记录->second.复核待触发 = true;
            break;
        }
        case 依赖等待种类::本能续接: {
            const auto 记录 = 本能续接任务.find(者.first);
            if (记录 == 本能续接任务.end() || 项.执行实例节点 != 记录->second.执行实例节点) break;
            if (记录->second.已派发) 记录->second.在途期间再次唤醒 = true;
            else 记录->second.待推进 = true;
            break;
        }
        }
    }

    // 调用者持manager锁。节点键与前驱键都按就绪事实中的节点匹配，方法知识键由方法状态就绪通知匹配。
    void 接纳依赖就绪已加锁(const 新任务依赖就绪事实& 事实) {
        ++就绪代次;
        std::set<依赖等待者> 命中;
        const auto 记入命中=[&](const auto& 组, [[maybe_unused]] const wchar_t* 来源, [[maybe_unused]] 稳定编码 键) {
#ifdef HY_EGO_DEBUG_LOG_TASK_TIMELINE
            for (const auto& 者:组->second) if (者.second==依赖等待种类::因果) {
                治理分段计时::记(来源,者.first);
                治理分段计时::记(L"因果命中节点",键.值);
            }
#endif
            命中.insert(组->second.begin(),组->second.end());
        };
        for (const auto 节点 : 事实.节点组) {
            if (const auto 组 = 依赖等待组.find({新任务依赖键种类::节点, 节点, {}}); 组 != 依赖等待组.end())
                记入命中(组,L"因果命中节点键",节点);
            for (auto 组 = 依赖等待组.lower_bound({新任务依赖键种类::前驱, 节点, {}});
                组 != 依赖等待组.end() && 组->first.种类 == 新任务依赖键种类::前驱
                    && 组->first.节点 == 节点; ++组)
                记入命中(组,L"因果命中前驱键",节点);
        }
        if (事实.方法知识)
            if (const auto 组 = 依赖等待组.find({新任务依赖键种类::方法知识, {}, {}}); 组 != 依赖等待组.end())
                记入命中(组,L"因果命中方法键",稳定编码{});
        // 切片4：需求键由需求owner字段更新的就绪通知匹配。
        for (const auto 需求 : 事实.需求组)
            if (const auto 组 = 依赖等待组.find({新任务依赖键种类::需求, 需求, {}}); 组 != 依赖等待组.end())
                记入命中(组,L"因果命中需求键",需求);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        // 临时诊断（依赖唤醒排查）：就绪事实与命中的等待者。
        try {
            std::wostringstream 文本;
            文本 << L"代次=" << 就绪代次 << L" 方法知识=" << 事实.方法知识 << L" 节点=";
            for (const auto 节点 : 事实.节点组) 文本 << 节点.值 << L",";
            文本 << L" 需求=";
            for (const auto 需求 : 事实.需求组) 文本 << 需求.值 << L",";
            文本 << L" 命中=";
            for (const auto& 者 : 命中) 文本 << 者.first << L"/" << static_cast<int>(者.second) << L",";
            (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程", L"接纳依赖就绪", 文本.str());
        } catch (...) {}
#endif
        for (const auto& 者 : 命中) {
            // 方法状态只要求一次新扫描。保留原订阅，直到核实本 T 的候选或条件确实改变。
            if (事实.方法知识 && 者.second == 依赖等待种类::调度) {
                const auto i = 依赖等待.find(者);
                const auto j = 等待来源.find(者.first);
                if (i != 依赖等待.end() && i->second.调度定位 && j != 等待来源.end()
                    && j->second.任务.需求节点 == i->second.调度定位->需求节点
                    && (j->second.原因 == 新任务等待原因::尚无方法
                        || j->second.原因 == 新任务等待原因::候选条件未齐)) {
                    调度待触发 = true;
                    continue;
                }
            }
            消费依赖等待已加锁(者);
        }
        if (!命中.empty()) 变化.notify_all();
    }

    // 管理循环步骤：把外部事实变化的状态节点在锁外换算为就绪事实后接纳。分配失败时放回，下轮重试。
    void 推进依赖就绪换算() noexcept {
        std::vector<稳定编码> 批;
        try {
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成 || 待换算就绪状态.empty()) return;
                批.swap(待换算就绪状态);
            }
            const auto 事实 = 任务服务->读取依赖就绪事实(批, {});
            std::lock_guard 锁(互斥);
            接纳依赖就绪已加锁(事实);
        } catch (const std::bad_alloc&) {
            try {
                std::lock_guard 锁(互斥);
                待换算就绪状态.insert(待换算就绪状态.end(), 批.begin(), 批.end());
            } catch (...) { 报告工程停止("依赖就绪换算失败后无法保留待换算状态"); }
        } catch (...) { 报告工程停止("依赖就绪换算发生工程错误"); }
    }

    // 调度等待的依赖键：需求目标（前驱键）、旧执行的结果依赖键；尚无方法/候选条件未齐另附方法知识键。
    std::vector<新任务依赖键> 调度等待依赖键已加锁(std::uint64_t 任务值,
        const 新任务调度定位& 定位, 新任务等待原因 原因,
        const std::vector<新任务依赖键>* 本次附加键 = nullptr) const {
        std::vector<新任务依赖键> 键组;
        const auto 裁决 = 最近自我筹办裁决.find(任务值);
        if (本次附加键) 键组 = *本次附加键;
        else if (裁决 != 最近自我筹办裁决.end() && 裁决->second.裁决.定位.任务节点 == 定位.任务节点)
            键组 = 裁决->second.裁决.附加等待依赖键组;
        const auto 等待 = 等待来源.find(任务值);
        if (裁决 != 最近自我筹办裁决.end() && 等待 != 等待来源.end()
            && 裁决->second.裁决.定位.任务节点 == 定位.任务节点
            && 等待->second.任务.需求节点 == 定位.需求节点
            && 等待->second.原工作 == 裁决->second.裁决.定位.原工作
            && 裁决->second.裁决.来源行动请求回执) {
            const auto& 来源键 = 裁决->second.裁决.来源行动请求回执->等待键组;
            键组.insert(键组.end(), 来源键.begin(), 来源键.end());
        }
        if (原因 == 新任务等待原因::词典执行前条件未具备) {
            const auto 等待 = 本能执行前等待.find(任务值);
            if (等待 != 本能执行前等待.end() && 等待->second.定位 == 定位)
                键组.insert(键组.end(), 等待->second.附加依赖键.begin(), 等待->second.附加依赖键.end());
        }
        const auto 材料 = 调度材料.find(任务值);
        if (材料 == 调度材料.end() || 材料->second.定位 != 定位 || !材料->second.需求) return 键组;
        const auto 目标键 = 新_任务类::读取需求目标依赖键(*材料->second.需求);
        键组.insert(键组.end(), 目标键.begin(), 目标键.end());
        if (材料->second.执行) {
            const auto 执行键 = 新_任务类::读取执行结果依赖键(*材料->second.执行);
            键组.insert(键组.end(), 执行键.begin(), 执行键.end());
        }
        // METHOD-LEARN-STATE（5260）：有候选方法的等待以候选方法虚拟存在节点为键，由方法状态唤醒；
        // 没有候选方法的等待（尚无方法）用“方法知识”键，由任何方法状态变化唤醒。
        if (原因 == 新任务等待原因::候选条件未齐) {
            for (const auto& 方法 : 材料->second.当前候选方法闭包)
                if (有效(方法.方法虚拟存在节点))
                    键组.push_back({新任务依赖键种类::节点, 方法.方法虚拟存在节点, {}});
            if (材料->second.当前候选方法闭包.empty())
                键组.push_back({新任务依赖键种类::方法知识, {}, {}});
        } else if (原因 == 新任务等待原因::尚无方法)
            键组.push_back({新任务依赖键种类::方法知识, {}, {}});
        std::sort(键组.begin(), 键组.end());
        键组.erase(std::unique(键组.begin(), 键组.end()), 键组.end());
        return 键组;
    }
    bool 结果通知待处理 = false;
    std::uint8_t 下次派发类别 = 0; // 普通工作、结果检测、本能续接轮转。
    std::uint64_t 最近检测任务值 = 0;
    std::set<std::uint64_t> 待结果反馈任务;
    std::map<std::uint64_t, 新任务贡献反馈定位> 待完成贡献复核;
    std::map<std::uint64_t, 新任务贡献反馈定位> 贡献复核在途;
    std::map<std::uint64_t, 新任务贡献反馈定位> 贡献复核再次唤醒;
    std::map<std::uint64_t, 新任务贡献反馈定位> 贡献复核待重投;
    std::vector<新任务贡献反馈定位> 贡献复核批次;
    bool 贡献复核批次来自新进度 = false;
    std::size_t 贡献复核游标 = 0;
    bool 贡献复核待触发 = true;
    std::chrono::steady_clock::time_point 下次贡献投递{};
    std::set<稳定编码> 已通知贡献接收;
    std::set<稳定编码> 待最终贡献消费;
    std::map<std::uint64_t, 新自我任务后继决议> 最近任务后继决议;
    std::optional<新长期服务值结算配置> 服务值结算配置;
    std::optional<稳定编码> 服务值结算任务;
    // 仅为进程内交接队列；绑定及重新筹办只由管理循环推进。
    std::vector<稳定编码> 待服务结算来源;
    bool 服务结算来源排空中 = false;
    const void* 自我反馈所有者 = nullptr;
    新_任务管理线程类::筹办反馈接收函数 自我反馈接收;
    新_任务管理线程类::结果反馈接收函数 自我结果反馈接收;
    新_任务管理线程类::等待复核接收函数 自我等待反馈接收;
    新_任务管理线程类::贡献反馈接收函数 自我贡献反馈接收;
    std::function<void()> 自我最终工作唤醒;
    std::function<void(std::uint64_t)> 自我来话结果就绪;
    bool 工程停止已报告 = false;
    std::uint64_t 下一工作编号{}, 工作编号上界{};

    // 同一数据集的唯一 manager 先发表不复用界。运行中未派发的余号也随本次进程失效。
    bool 保留工作编号() {
        static 稳定编码 组织, 界键;
        constexpr std::array<结构键内部::键定义, 2> 定义{{
            {"HY-Ego/5260/工作编号组织/v1", &组织, true},
            {"HY-Ego/5260/工作编号上界/v1", &界键},
        }};
        if (!结构键内部::绑定字段键(全局基础数据集, 定义)) return false;
        auto r = 全局基础数据集.查询节点组完整结构({组织});
        if (r.状态 != 基础结构操作状态::已完成 || r.节点组.size() != 1 || !r.节点组[0].快照)
            return false;
        auto& 根 = *r.节点组.front().快照;
        std::uint64_t 起点 = 1;
        稳定编码 原界;
        for (const auto& f : 根.结构.字段组) {
            if (f.字段节点 == 组织) continue;
            if (f.字段节点 != 界键 || 有效(原界)) return false;
            const auto* 值 = std::get_if<基础值>(&f.内容);
            const auto* 组 = 值 ? std::get_if<std::vector<std::uint64_t>>(&值->材料) : nullptr;
            if (!组 || 组->size() != 1 || !组->front()) return false;
            起点 = 组->front();
            原界 = f.编码;
        }
        constexpr std::uint64_t 段长 = std::uint64_t{1} << 32;
        if (起点 > (std::numeric_limits<std::uint64_t>::max)() - 段长) return false;
        基础节点组追加请求 q;
        q.预期联合节点组.push_back(std::move(根));
        基础值 新界{std::vector<std::uint64_t>{起点 + 段长}};
        if (有效(原界)) q.替换字段组.push_back({原界, 新界});
        else q.追加字段组.push_back({组织, 界键, 新界});
        if (全局基础数据集.原子追加节点组(q).状态 != 基础节点组追加状态::已完成) return false;
        下一工作编号 = 起点;
        工作编号上界 = 起点 + 段长;
        return true;
    }

    void 报告工程停止(std::string_view 原因) noexcept {
        try {
            新服务值结算确认接口* 诊断 = nullptr;
            {
                std::lock_guard 锁(互斥);
                if (工程停止已报告) return;
                内部错误发生 = true;
                停止源.request_stop(); 停止 = true;
                工程停止已报告 = true;
                if (服务值结算配置) 诊断 = 服务值结算配置->工程诊断端口;
                变化.notify_all();
            }
            if (诊断) 诊断->报告并停止(原因);
        } catch (...) {}
    }

    // DEP-READY-WAKE A：结构依赖未就绪（读取接口未装配、先天槽值不存在等）在运行期出现即装配缺陷，
    // 不登记等待、不轮询。本线程运行中进工程诊断链；已请求停止返回true，调用方按停止取消处理，不弹窗。
    // 只读停止令牌，不取manager互斥，调用方持锁与否均可。
    bool 结构依赖未就绪已停止(const wchar_t* 入口, int 状态值, std::uint64_t 任务值 = 0) const noexcept {
        if (停止源.stop_requested()) return true;
        char 说明[128] = {};
        (void)std::snprintf(说明, sizeof(说明), "入口状态值=%d；任务=%llu",
            状态值, static_cast<unsigned long long>(任务值));
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__, 入口, L"运行期结构依赖未就绪", 说明);
    }

    // 已请求停止时按停止取消回收一项普通工作：确认工作池结果并移出活动表，不形成业务反馈。
    void 停止取消回收工作(const 工作占用& 占用) noexcept {
        try {
            const auto 确认 = 工作线程->确认结果已接收(占用.请求.工作编号,
                占用.请求.种类 == 新任务工作种类::读取任务调度材料 ? 稳定编码{} : 占用.请求.任务节点);
            if (确认 != 新任务工作操作状态::已完成 && 确认 != 新任务工作操作状态::无变化) {
                报告工程停止("停止中结构依赖未就绪工作未能收回");
                return;
            }
            std::lock_guard 锁(互斥);
            学习激活.释放(占用.请求);
            std::erase_if(活动工作, [&](const auto& 项) { return 项.请求.工作编号 == 占用.请求.工作编号; });
            变化.notify_all();
        } catch (...) { 报告工程停止("停止中结构依赖未就绪工作回收失败"); }
    }

    // 工作回执（调度项、筹办结果、执行回流）中的结构依赖未就绪在此一次判定。
    // 返回true表示已按停止取消回收；运行中不返回（工程异常终止）；无结构依赖未就绪返回false。
    bool 收回结构依赖未就绪工作(const 工作占用& 占用) noexcept {
        const 新任务工作处理结果* 返回 = nullptr;
        try { 返回 = &占用.结果.get(); } catch (...) { return false; } // 读取失败交原处理路径报告。
        const wchar_t* 入口 = nullptr; int 值 = 0;
        const auto 命中 = [&](bool 条件, const wchar_t* 名, auto 状态) {
            if (!入口 && 条件) { 入口 = 名; 值 = static_cast<int>(状态); }
        };
        命中(返回->状态 == 新任务工作处理状态::结构依赖未就绪, L"任务工作回执", 返回->状态);
        if (返回->调度材料) 命中(返回->调度材料->状态 == 新任务调度读取状态::结构依赖未就绪,
            L"读取任务调度材料", 返回->调度材料->状态);
        if (返回->方法召回) 命中(返回->方法召回->状态 == 新任务治理方法召回状态::结构依赖未就绪,
            L"查询任务方法候选并发布", 返回->方法召回->状态);
        if (返回->条件筹办) 命中(返回->条件筹办->状态 == 新任务治理条件筹办状态::结构依赖未就绪,
            L"筹办任务条件和参数", 返回->条件筹办->状态);
        if (返回->条件子需求提议) 命中(返回->条件子需求提议->状态 == 新任务条件子需求提议状态::结构依赖未就绪,
            L"提议任务条件子需求", 返回->条件子需求提议->状态);
        if (返回->本能执行) 命中(返回->本能执行->状态 == 新任务治理本能执行状态::结构依赖未就绪,
            L"执行任务本能方法", 返回->本能执行->状态);
        if (返回->本能结果获取) 命中(返回->本能结果获取->状态 == 新任务治理结果获取状态::结构依赖未就绪,
            L"获取任务本能结果", 返回->本能结果获取->状态);
        if (返回->复合目标提议) 命中(返回->复合目标提议->状态 == 新任务复合分解状态::结构依赖未就绪,
            L"读取当前复合目标提议", 返回->复合目标提议->状态);
        if (返回->执行前目标收束) 命中(返回->执行前目标收束->状态 == 新任务执行前目标收束状态::结构依赖未就绪,
            L"复核并收束执行前已满足目标", 返回->执行前目标收束->状态);
        if (!入口) return false;
        (void)结构依赖未就绪已停止(入口, 值, 占用.请求.任务节点.值);
        停止取消回收工作(占用);
        return true;
    }

    新任务管理操作结果 操作结果(新任务管理操作状态 状态) const noexcept {
        return {状态, 生命周期};
    }

    bool 有服务结算来源待处理已加锁(std::uint64_t 任务值) const noexcept {
        return 服务值结算任务 && 服务值结算任务->值 == 任务值
            && !待服务结算来源.empty();
    }

    bool 复核占用或旧筹办已失效已加锁(
        const 新任务筹办反馈定位& 定位) const noexcept {
        const auto 位置 = 失效筹办工作.find(定位.任务节点.值);
        return 等待复核占用.contains(定位.任务节点.值)
            || 有服务结算来源待处理已加锁(定位.任务节点.值)
            || (位置 != 失效筹办工作.end()
                && 位置->second == 定位.原工作.工作编号);
    }

    // 仅登记运行进度；调用者已持邮箱锁，不在这里调用领域服务。
    void 触发条件子需求复核已加锁() noexcept {
        调度待触发 = true;
        for (auto& [任务值, 记录] : 最近自我筹办裁决) {
            (void)任务值;
            if (记录.裁决.子需求回执 && 记录.已完成接收)
                记录.条件复核待触发 = true;
        }
        变化.notify_all();
    }

    // 名称先达、材料后交。只把同一缺口保留的检查工作放回调度，完成回执不得重复派发。
    bool 唤醒学习父项已加锁(const 新学习激活定位& 子,bool 查无,稳定编码 X) {
        if (!子.子项) return false;
        const auto& src=*子.子项;
        const auto 父=学习查找.项.find(src.父任务.值);
        const auto 基=筹办知识基线.find(src.父任务.值);
        if (父==学习查找.项.end() || 基==筹办知识基线.end() || !基->second.学习) return false;
        auto& p=父->second;
        const auto& k=p.定位.来源;
        if (p.当前!=查阶::保留原工作 || k.T!=src.父任务 || k.D!=src.父需求
            || k.记录!=子.记录 || k.实例号!=子.实例号 || k.T==子.T || k.D==子.D
            || !基->second.原工作.学习查找 || 基->second.原工作.学习查找->来源!=k
            || !p.材料 || p.材料->工作号!=src.工作号 || p.材料->工作号!=基->second.原工作.工作编号
            || p.定位.原查找号!=基->second.学习->工作号 || p.材料->当前!=基->second.学习->当前)
            return false;
        p.材料=基->second.学习;
        p.定位.检查票.reset();
        p.定位.查无子任务与执行.reset();
        if (查无) p.定位.查无子任务与执行.emplace(子.T,X);
        p.当前=查阶::就绪;
        p.检查就绪微秒=新任务工作处理结果::单调微秒();
        最近自我筹办裁决.erase(src.父任务.值);
        调度待触发=true;
        变化.notify_all();
        return true;
    }

    // 子任务状态变化只标记直接等待该需求或经正式承接复用该任务的父任务。
    // 调用者持邮箱锁；子任务的建立需求节点由调用者在锁外读取。
    void 触发父任务条件复核已加锁(稳定编码 子需求节点, 稳定编码 子任务节点) noexcept {
        调度待触发 = true;
        for (auto& [任务值, 等待] : 因果等待组) {
            (void)任务值;
            const auto& 依 = 等待.依据;
            if (std::find(依.子需求节点组.begin(), 依.子需求节点组.end(), 子需求节点) != 依.子需求节点组.end()
                || std::find(依.待推进任务组.begin(), 依.待推进任务组.end(), 子任务节点) != 依.待推进任务组.end())
            {
                治理分段计时::记(L"因果子项触发",任务值);
                等待.复核待触发 = true;
            }
        }
        if (const auto 父 = 复合子需求父任务.find(子需求节点.值); 父 != 复合子需求父任务.end())
            等待目标复核.insert(父->second);
        for (auto& [任务值, 记录] : 最近自我筹办裁决) {
            (void)任务值;
            if (!记录.裁决.子需求回执 || !记录.已完成接收) continue;
            const bool 建立需求匹配 = std::any_of(记录.已确认子需求组.begin(), 记录.已确认子需求组.end(),
                [&](const auto& 子项) { return 子项.需求节点 == 子需求节点; });
            // R108：同项条件子需求可由以另一需求建立的同一任务服务。
            const bool 承接任务匹配 = std::any_of(记录.子需求承接组.begin(), 记录.子需求承接组.end(),
                [&](const auto& 子项) { return 子项 && 子项->条件承接任务 == 子任务节点; });
            if (建立需求匹配 || 承接任务匹配) {
                记录.条件复核待触发 = true;
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                try {
                    std::wostringstream 文;
                    文 << L"任务=" << 任务值 << L" 子任务=" << 子任务节点.值
                        << L" 建立需求匹配=" << 建立需求匹配 << L" 承接任务匹配=" << 承接任务匹配;
                    (void)调试日志<调试切片::PARAM_BINDING>(L"任务管理", L"触发父任务条件复核", 文.str());
                } catch (...) {}
#endif
            }
        }
        变化.notify_all();
    }

    // 仅置进度标记；调用者持邮箱锁，领域读取始终在锁外完成。
    void 标记贡献复核待触发() noexcept {
        贡献复核待触发 = true;
        变化.notify_all();
    }

    bool 子需求承接定位有效已加锁(const 消息项& 项) const noexcept {
        if (!项.父筹办定位
            || 复核占用或旧筹办已失效已加锁(*项.父筹办定位)) return false;
        const auto 任务值 = 项.父筹办定位->任务节点.值;
        const auto 筹办 = 最近筹办结果.find(任务值);
        const auto 裁决 = 最近自我筹办裁决.find(任务值);
        if (筹办 == 最近筹办结果.end()
            || 筹办->second.原工作 != 项.父筹办定位->原工作
            || 裁决 == 最近自我筹办裁决.end()
            || !裁决->second.已完成接收
            || 裁决->second.裁决.定位 != *项.父筹办定位
            || !裁决->second.裁决.子需求回执
            || 裁决->second.来源变化子需求.contains(项.消息.需求节点.值)) return false;
        return std::any_of(裁决->second.已确认子需求组.begin(),
            裁决->second.已确认子需求组.end(), [&](const auto& 子项) {
                return 子项.需求节点 == 项.消息.需求节点;
            });
    }

    // 诊断责任：向上送出。原正式接收的不可变投影只在task实际接收后去项。
    void 尝试交付条件准备依据(std::stop_token 停止令牌) {
        检查因果提交停止(停止令牌);
        std::vector<条件准备待交付指针> 待交付;
        {
            auto 锁 = 获取因果提交锁(互斥, 停止令牌);
            if (停止 || 已完成) return;
            待交付.reserve(待交付条件准备组.size());
            for (const auto& [子D, 项] : 待交付条件准备组) {
                检查因果提交停止(停止令牌);
                if (!项 || 子D != 项->已确认项.需求节点.值)
                    throw std::logic_error("条件准备待交付身份不符");
                待交付.push_back(项);
            }
        }
        for (const auto& 项 : 待交付) {
            检查因果提交停止(停止令牌);
            const auto 返回 = 任务服务->接收已确认方法条件准备依据(
                项->原提议, 项->已确认项, 停止令牌);
            if (std::holds_alternative<新任务因果读取取消>(返回))
                throw 新任务因果读取取消{};
            const auto* 正常 = std::get_if<新_任务类::条件准备交付状态>(&返回);
            if (!正常) throw std::logic_error("条件准备交付回执分支不符");
            switch (*正常) {
            case 新_任务类::条件准备交付状态::来源已变化:
            case 新_任务类::条件准备交付状态::依赖未就绪:
            case 新_任务类::条件准备交付状态::未支持:
                continue; // 保原待项，原调度节奏在后续材料到达后再试。
            case 新_任务类::条件准备交付状态::资源失败:
                return;
            case 新_任务类::条件准备交付状态::已交付:
            case 新_任务类::条件准备交付状态::已复用:
                break;
            default:
                throw std::logic_error("条件准备交付状态未知");
            }
            // task已经发表或复用。这里不响应stop、不分配，必须先收口真实交付。
            std::lock_guard 锁(互斥);
            const auto 当前待项 = 待交付条件准备组.find(项->已确认项.需求节点.值);
            if (当前待项 != 待交付条件准备组.end()) {
                if (!当前待项->second || 当前待项->second->原提议 != 项->原提议
                    || 当前待项->second->已确认项 != 项->已确认项)
                    throw std::logic_error("条件准备交付后同键原值改变");
                待交付条件准备组.erase(当前待项);
            }
            // 另一调用可已收口同待项；工程工作定位更新或record退出不撤销交付。
            const auto 当前记录 = 最近自我筹办裁决.find(项->原提议.任务节点.值);
            if (当前记录 != 最近自我筹办裁决.end()) {
                auto& 记录 = 当前记录->second;
                if (记录.已完成接收 && 记录.裁决.子需求回执
                    && 记录.裁决.定位.任务节点 == 项->原提议.任务节点
                    && 记录.裁决.子需求回执->原提议 == 项->原提议) {
                    if (记录.条件准备依据已交付组.size() != 记录.已确认子需求组.size())
                        throw std::logic_error("条件准备逐项交付进度不完整");
                    for (std::size_t i = 0; i < 记录.已确认子需求组.size(); ++i)
                        if (记录.已确认子需求组[i] == 项->已确认项)
                            记录.条件准备依据已交付组[i] = true;
                }
            }
            调度待触发 = true;
            变化.notify_all();
        }
    }

    void 尝试复核条件子需求() noexcept {
        struct 待复核 final {
            新任务筹办反馈定位 定位;
            std::vector<新任务已确认条件子需求> 子需求组;
            新任务条件子需求提议 原提议;
            bool 来源过期 = false;
        };
        try {
            bool 仅外设 = false;
            std::vector<待复核> 待复核组;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                const auto 此刻 = std::chrono::steady_clock::now();
                仅外设 = 此刻 < 下一条件复核时点;
                if (仅外设 && !std::ranges::any_of(最近自我筹办裁决,
                    [](const auto& 项) { return 项.second.外设提前复核; })) return;
                if (!仅外设) 下一条件复核时点 = 此刻 + 等待时长(配置.调度复核间隔毫秒);
            }
            std::optional<复核限频守卫> 限频;
            if (!仅外设) 限频.emplace(*this, 下一条件复核时点);
            const auto 停止令牌 = 停止源.get_token();
            if (!仅外设) 尝试交付条件准备依据(停止令牌);
            {
                auto 锁 = 获取因果提交锁(互斥, 停止令牌);
                if (停止 || 已完成) return;
                for (auto& [任务值, 记录] : 最近自我筹办裁决) {
                    (void)任务值;
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                    try {
                        std::wostringstream 文; 文 << L"条件复核候选 任务=" << 任务值
                            << L" 失效=" << 复核占用或旧筹办已失效已加锁(记录.裁决.定位) << L" 执行保护=" << 任务有执行保护已加锁(任务值)
                            << L" 接收=" << 记录.已完成接收 << L" 回执=" << 记录.裁决.子需求回执.has_value()
                            << L" 待触发=" << 记录.条件复核待触发 << L" 交接失败=" << 记录.条件交接失败
                            << L" 已交付=" << std::count(记录.条件准备依据已交付组.begin(), 记录.条件准备依据已交付组.end(), true)
                            << L"/" << 记录.已确认子需求组.size()
                            << L" 承接=" << std::count(记录.子需求承接完成组.begin(), 记录.子需求承接完成组.end(), true)
                            << L"/" << 记录.子需求承接完成组.size();
                        static std::map<std::uint64_t, std::wstring> 上次;
                        if (上次[任务值] != 文.str()) { 上次[任务值] = 文.str();
                            (void)调试日志<调试切片::PARAM_BINDING>(L"任务管理", L"条件复核候选", 文.str()); }
                    } catch (...) {}
#endif
                    if (仅外设 && !记录.外设提前复核) continue;
                    if (复核占用或旧筹办已失效已加锁(记录.裁决.定位)
                        || 任务有执行保护已加锁(任务值)
                        || !记录.已完成接收 || !记录.裁决.子需求回执
                        || !记录.条件复核待触发 || 记录.条件交接失败
                        || 记录.条件准备依据已交付组.size() != 记录.已确认子需求组.size()
                        || !std::all_of(记录.条件准备依据已交付组.begin(),
                            记录.条件准备依据已交付组.end(), [](bool 完成) { return 完成; })
                        || !std::all_of(记录.子需求承接完成组.begin(),
                            记录.子需求承接完成组.end(), [](bool 完成) { return 完成; }))
                        continue;
                    // 取出即消费：复核期间到达的新触发会重新置位，不被本轮吃掉。
                    记录.外设提前复核 = false;
                    记录.条件复核待触发 = false;
                    待复核组.push_back({记录.裁决.定位, 记录.已确认子需求组,
                        记录.裁决.子需求回执->原提议, 记录.条件来源待重筹办});
                }
            }
            for (const auto& 项 : 待复核组) {
                const auto 就绪 = 任务服务->复核条件子需求就绪(
                    项.定位.任务节点, 项.子需求组);
                if (就绪.状态 == 新任务条件子需求就绪状态::结构依赖未就绪
                    && 结构依赖未就绪已停止(L"复核条件子需求就绪", static_cast<int>(就绪.状态), 项.定位.任务节点.值))
                    return;
                if (就绪.状态 == 新任务条件子需求就绪状态::结构不一致
                    || 就绪.状态 == 新任务条件子需求就绪状态::资源失败)
                    throw std::logic_error("条件子需求就绪读取失败");
                if (就绪.状态 == 新任务条件子需求就绪状态::任务状态已变化)
                    continue;
                const auto 当前 = 任务服务->提议任务条件子需求(项.定位.任务节点);
                if (当前.状态 == 新任务条件子需求提议状态::结构依赖未就绪
                    && 结构依赖未就绪已停止(L"提议任务条件子需求", static_cast<int>(当前.状态), 项.定位.任务节点.值))
                    return;
                if (当前.状态 == 新任务条件子需求提议状态::结构不一致
                    || 当前.状态 == 新任务条件子需求提议状态::资源失败)
                    throw std::logic_error("条件子需求重新分解失败");
                if (当前.状态 == 新任务条件子需求提议状态::任务状态已变化) continue;
                const bool 全部就绪 = 就绪.状态 == 新任务条件子需求就绪状态::已就绪
                    && 就绪.全部需求已满足 && 就绪.当前选择
                    && 就绪.当前选择->状态 == 新任务方法选择状态::已选定;
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                try { std::wostringstream 文; 文 << L"条件子需求复核 任务=" << 项.定位.任务节点.值
                    << L" 就绪=" << static_cast<int>(就绪.状态) << L" 全部满足=" << 就绪.全部需求已满足
                    << L" 选择=" << (就绪.当前选择 ? static_cast<int>(就绪.当前选择->状态) : -1)
                    << L" 提议=" << static_cast<int>(当前.状态) << L" 来源过期=" << 项.来源过期;
                    (void)调试日志<调试切片::PARAM_BINDING>(L"任务管理", L"条件子需求复核", 文.str()); } catch (...) {}
#endif
                if(!全部就绪&&!项.来源过期) {
                    if(条件提议等材料(当前)) {
                        // 本次提议暂取不到材料（并发改动等），不是结论：置回触发，下一周期重做。
                        std::lock_guard 锁(互斥);
                        const auto 位置 = 最近自我筹办裁决.find(项.定位.任务节点.值);
                        if (位置 != 最近自我筹办裁决.end() && 位置->second.裁决.定位 == 项.定位)
                            位置->second.条件复核待触发 = true;
                        continue;
                    }
                    if(当前.状态!=新任务条件子需求提议状态::无需子需求&&条件提议来源一致(当前,项.原提议)) {
                        const bool 有未覆盖项=std::any_of(当前.子需求项组.begin(),当前.子需求项组.end(),[&](const auto& 待办){
                            return std::none_of(项.子需求组.begin(),项.子需求组.end(),[&](const auto& 已确认){
                                return 已确认.原提议==待办;
                            });
                        });
                        const bool 有变化项=std::any_of(项.子需求组.begin(),项.子需求组.end(),[&](const auto& 已确认){
                            return 读取条件子项当前支持(当前,项.原提议,已确认.原提议)==条件子项当前支持::已变化;
                        });
                        if(!有未覆盖项&&!有变化项)continue;
                    }
                }
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                const auto 任务值 = 项.定位.任务节点.值;
                const auto 筹办 = 最近筹办结果.find(任务值);
                const auto 裁决 = 最近自我筹办裁决.find(任务值);
                if (筹办 == 最近筹办结果.end()
                    || 任务有执行保护已加锁(任务值)
                    || 复核占用或旧筹办已失效已加锁(项.定位)
                    || 筹办->second.原工作 != 项.定位.原工作
                    || 裁决 == 最近自我筹办裁决.end()
                    || 裁决->second.裁决.定位 != 项.定位
                    || 裁决->second.已确认子需求组 != 项.子需求组
                    || !裁决->second.裁决.子需求回执
                    || 裁决->second.裁决.子需求回执->原提议 != 项.原提议
                    || 裁决->second.条件来源待重筹办 != 项.来源过期
                    || 裁决->second.条件交接失败
                    || 裁决->second.条件准备依据已交付组.size() != 裁决->second.已确认子需求组.size()
                    || !std::all_of(裁决->second.条件准备依据已交付组.begin(),
                        裁决->second.条件准备依据已交付组.end(), [](bool 完成) { return 完成; })
                    || !std::all_of(裁决->second.子需求承接完成组.begin(),
                        裁决->second.子需求承接完成组.end(), [](bool 完成) { return 完成; }))
                    continue;
                待反馈任务.erase(任务值);
                最近筹办结果.erase(筹办);
                最近自我筹办裁决.erase(裁决);
                // 只释放相同W2的软阻塞；独立读回/确认/执行保护绝不清空。
                筹办阻塞任务.erase(任务值);
                调度待触发 = true;
                // T仍是待检查条件，下一步只经普通调度形成新W2。
                变化.notify_all();
            }
        } catch (const 新任务因果读取取消&) {
            // 已交付事实、待项及原record均保留；不继续下一次跨owner调用。
        } catch (const std::bad_alloc&) {
            // 当前尚未完成的待项由原条件复核节奏继续，不重建D。
        } catch (const std::length_error&) {
            // 容器资源边界同上；不是业务否定或交付成功。
        } catch (...) {
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"尝试复核条件子需求", L"条件分解重新筹办工程故障");
        }
    }

    void 终结待办(新任务承接处理状态 状态) noexcept {
        待推进表达任务.clear();
        同事项暂停询问.clear();
        for (const auto& 项 : 活动) {
            try { 项->承诺.set_value({项->消息, 状态, std::nullopt}); }
            catch (...) {}
        }
        活动.clear();
        for (const auto& [任务值, 来源] : 来源请求等待组) {
            const auto 依赖 = 依赖等待.find({任务值, 依赖等待种类::调度});
            if (依赖 != 依赖等待.end() && 依赖->second.来源请求定位 == 来源.定位)
                撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
        }
        来源请求等待组.clear();
        for (auto& [编号, 记录] : 等待复核组) {
            (void)编号;
            记录.已终结 = true;
        }
        等待复核占用.clear();
    }

    void 尝试反馈筹办结果(const 新任务工作请求* 刚发布 = nullptr) noexcept {
        新任务筹办反馈定位 定位;
        新_任务管理线程类::筹办反馈接收函数 接收;
        try {
            {
                std::lock_guard 锁(互斥);
                if (!自我反馈接收 || 待反馈任务.empty() || 停止 || 已完成) return;
                const auto 可通知 = [&](const auto 任务值) {
                    const auto 位置 = 最近筹办结果.find(任务值);
                    return 位置 == 最近筹办结果.end()
                        || !复核占用或旧筹办已失效已加锁(
                            {稳定编码{任务值}, 位置->second.原工作});
                };
                const auto 待反馈 = 刚发布
                    ? 待反馈任务.find(刚发布->任务节点.值)
                    : std::find_if(待反馈任务.begin(), 待反馈任务.end(), 可通知);
                if (待反馈 == 待反馈任务.end() || (刚发布 && !可通知(*待反馈))) return;
                const auto 任务值 = *待反馈;
                const auto 结果位置 = 最近筹办结果.find(任务值);
                if (结果位置 == 最近筹办结果.end()) {
                    待反馈任务.erase(任务值);
                    return;
                }
                if (刚发布 && 结果位置->second.原工作 != *刚发布) return;
                定位 = {稳定编码{任务值}, 结果位置->second.原工作};
                接收 = 自我反馈接收;
            }
            // 回调可能进入self邮箱，绝不持manager互斥调用。
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
            日志系统内部::学习交接计时::定位 计时定位(定位.原工作.种类 == 新任务工作种类::检查条件 ? 定位.原工作.工作编号 : 0, 定位.原工作.任务节点.值);
            日志系统内部::学习交接计时::记(L"管理通知开始");
#endif
            (void)接收(定位);
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
        日志系统内部::学习交接计时::记(L"管理通知返回");
#endif
        } catch (...) {
            // 定位仍保留在待反馈集合；后续按具名重试间隔再次尝试。
        }
    }

    void 尝试反馈任务结果() noexcept {
        新任务结果反馈定位 定位;
        新_任务管理线程类::结果反馈接收函数 接收;
        try {
            {
                std::lock_guard 锁(互斥);
                if (!自我结果反馈接收 || 待结果反馈任务.empty()
                    || 停止 || 已完成) return;
                const auto 任务值 = *待结果反馈任务.begin();
                const auto 结果位置 = 最近执行结果.find(任务值);
                if (结果位置 == 最近执行结果.end()
                    || 结果位置->second.状态
                        != 新任务执行处理状态::已完成影响评估
                    || !结果位置->second.独立读回
                    || !结果位置->second.独立读回->执行
                    || !结果位置->second.独立读回->影响评估) {
                    待结果反馈任务.erase(任务值);
                    return;
                }
                定位 = {稳定编码{任务值}, 结果位置->second.原工作,
                    结果位置->second.独立读回->执行->节点,
                    结果位置->second.独立读回->影响评估->节点};
                接收 = 自我结果反馈接收;
            }
            // 跨task/factory/publisher的正式读取不持manager互斥。
            const auto 需求结果 = 任务服务->读取执行已发布需求(定位.任务节点, 定位.执行实例节点);
            switch (需求结果.状态) {
            case 新任务需求结果读取状态::已读取:
                if (!需求结果.结果)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"反馈已发布需求", L"正式需求结果成功但无材料。");
                定位.已发布需求节点 = 需求结果.结果->需求节点;
                break;
            case 新任务需求结果读取状态::无此结果:
                if (需求结果.结果)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"反馈已发布需求", L"无需求结果却携带材料。");
                break;
            case 新任务需求结果读取状态::资源失败:
            case 新任务需求结果读取状态::前提已变化:
            case 新任务需求结果读取状态::执行不存在:
                return; // 保留原待反馈定位，后续按现调度重读。
            default:
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"反馈已发布需求", L"正式需求结果依赖未装配或状态不合法。");
            }
            {
                std::lock_guard 锁(互斥);
                const auto 当前 = 最近执行结果.find(定位.任务节点.值);
                if (停止 || 已完成 || !待结果反馈任务.contains(定位.任务节点.值)
                    || 当前 == 最近执行结果.end()
                    || 当前->second.原工作 != 定位.原工作
                    || 当前->second.状态 != 新任务执行处理状态::已完成影响评估
                    || !当前->second.独立读回 || !当前->second.独立读回->执行
                    || !当前->second.独立读回->影响评估
                    || 当前->second.独立读回->执行->节点 != 定位.执行实例节点
                    || 当前->second.独立读回->影响评估->节点 != 定位.影响评估节点) return;
            }
            (void)接收(定位);
        } catch (const std::bad_alloc&) {
            // 保留正式定位，资源恢复后按现调度再次尝试。
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"反馈已发布需求", L"任务结果正式交付工程异常，保留原定位与已发表事实。");
        }
    }

    void 尝试反馈任务完成贡献() noexcept {
        try {
            bool 建批 = false;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成 || !自我贡献反馈接收) return;
                if (贡献复核游标 == 贡献复核批次.size() && !贡献复核待重投.empty()) {
                    贡献复核批次.clear();
                    for (const auto& [任务值, 定位] : 贡献复核待重投) {
                        (void)任务值;
                        贡献复核批次.push_back(定位);
                    }
                    贡献复核待重投.clear();
                    贡献复核游标 = 0;
                    贡献复核批次来自新进度 = false;
                } else if (贡献复核游标 == 贡献复核批次.size() && 贡献复核待触发) {
                    贡献复核待触发 = false;
                    建批 = true;
                }
            }
            if (建批) {
                const auto 全集 = 任务服务->查询全部任务();
                if (全集.状态 != 新任务操作状态::已找到)
                    throw std::logic_error("贡献复核任务全集读取失败");
                std::vector<新任务贡献反馈定位> 新批次;
                bool 需要重读 = false;
                for (const auto 编码 : 全集.任务节点组) {
                    const auto 任务 = 任务服务->获取任务(编码);
                    if (!任务) throw std::logic_error("贡献复核任务不可读");
                    if (任务->当前状态 != 新任务状态::已完成
                        && 任务->当前状态 != 新任务状态::已结算) continue;
                    // 3200、5260：独立学习不参与普通贡献。已在原任务核收目标，不在结算扫描中重放执行核验。
                    if (配置.启用直属学习查找) {
                        if (const auto 源=任务服务->核学习任务来源(编码)) {
                            if (*源==新任务操作状态::预期已变化) 需要重读=true;
                            else if (*源==新任务操作状态::资源失败) throw std::bad_alloc{};
                            else if (*源!=新任务操作状态::已找到)
                                throw std::logic_error("完成贡献扫描无法核实学习任务来源");
                            continue;
                        }
                    }
                    const auto 读取 = 任务服务->读取任务完成贡献交接(编码);
                    if (读取.状态 == 新任务贡献交接读取状态::预期已变化) {
                        需要重读 = true; continue;
                    }
                    if (读取.状态 != 新任务贡献交接读取状态::已读取 || !读取.交接)
                        throw std::logic_error("贡献交接完整投影读取失败");
                    const auto& 交接 = *读取.交接;
                    // R108：最新K属于更早轮（重启后新一轮已完成）→ 本轮尚未结算，不按旧K跳过。
                    const auto 最新K = 交接.完成结算节点 ? 任务服务->读取任务完成结算(编码) : std::nullopt;
                    const bool 新轮未结算 = 最新K && 最新K->执行实例节点 != 任务->最近执行实例节点;
                    // R已存在仍可能尚未收尾；只补普通9或明确待配置，不重复计值。
                    if (!新轮未结算 && 交接.完成结算节点 && (!交接.服务贡献值
                        || !交接.直接父需求节点)) continue;
                    if (!新轮未结算 && 交接.接收节点
                        && 交接.直属收尾.分类 != 新任务直属收尾分类::普通待收尾
                        && 交接.直属收尾.分类 != 新任务直属收尾分类::等待结算配置
                        && 交接.直属收尾.分类 != 新任务直属收尾分类::最终消费保留) continue;
                    const auto 执行码 = 任务->最近执行实例节点;
                    if (!执行码) throw std::logic_error("已完成任务缺少执行定位");
                    const auto 执行 = 任务服务->获取执行实例(*执行码);
                    if (!执行 || 执行->任务节点 != 编码 || !执行->影响评估节点)
                        throw std::logic_error("已完成任务缺少评估定位");
                    if (交接.完成结算节点) {
                        const auto 结算 = 任务服务->读取任务完成结算(编码);
                        if (!结算 || 结算->节点 != *交接.完成结算节点) {
                            需要重读 = true; continue;
                        }
                        // 旧K不授予新X/A贡献资格。R108：K.X≠本次X为新一轮待结算，进入批次；
                        // 同X而A不符才是稳定等待。
                        if (结算->执行实例节点 == *执行码
                            && 结算->影响评估节点 != *执行->影响评估节点) continue;
                    }
                    新批次.push_back({编码, *执行码, *执行->影响评估节点});
                }
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                贡献复核批次.swap(新批次);
                贡献复核游标 = 0;
                贡献复核批次来自新进度 = true;
                贡献复核待触发 = 贡献复核待触发 || 需要重读;
            }
            新任务贡献反馈定位 定位;
            新_任务管理线程类::贡献反馈接收函数 接收;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成 || !自我贡献反馈接收
                    || std::chrono::steady_clock::now() < 下次贡献投递) return;
                while (贡献复核游标 < 贡献复核批次.size()
                    && 贡献复核在途.contains(贡献复核批次[贡献复核游标].任务节点.值)) {
                    if (贡献复核批次来自新进度) {
                        const auto& 待重读 = 贡献复核批次[贡献复核游标];
                        贡献复核再次唤醒.insert_or_assign(待重读.任务节点.值, 待重读);
                    }
                    ++贡献复核游标;
                }
                if (贡献复核游标 == 贡献复核批次.size()) return;
                定位 = 贡献复核批次[贡献复核游标];
                待完成贡献复核.insert_or_assign(定位.任务节点.值, 定位);
                // 回调可能很快完成确认，故先占位，回调成功后不能重新加回在途。
                贡献复核在途.emplace(定位.任务节点.值, 定位);
                接收 = 自我贡献反馈接收;
                下次贡献投递 = std::chrono::steady_clock::now() + 等待时长(配置.资源重试间隔毫秒);
            }
            const auto 接纳 = 接收(定位);
            {
                std::lock_guard 锁(互斥);
                if (接纳 == 新任务结果反馈接收状态::已接收
                    || 接纳 == 新任务结果反馈接收状态::精确重复) {
                    ++贡献复核游标;
                    return;
                }
                贡献复核在途.erase(定位.任务节点.值);
                // 身份冲突=同任务旧定位消息仍在途，尚未配置=启动顺序等待：
                // 与邮箱已满同组，暂不接纳，游标不前进，下次投递间隔后重投。
                if (接纳 == 新任务结果反馈接收状态::邮箱已满
                    || 接纳 == 新任务结果反馈接收状态::身份冲突
                    || 接纳 == 新任务结果反馈接收状态::尚未配置
                    || 接纳 == 新任务结果反馈接收状态::资源失败
                    || 接纳 == 新任务结果反馈接收状态::尚未启动
                    || 接纳 == 新任务结果反馈接收状态::已停止接收) return;
            }
            throw std::logic_error("贡献复核消息被拒绝");
        } catch (const std::exception& 异常) {
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"尝试反馈任务完成贡献", L"贡献复核读取或消息交接异常", 异常.what());
        } catch (...) {
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"尝试反馈任务完成贡献", L"贡献复核读取或消息交接异常");
        }
    }

    void 登记本能执行前等待已加锁(const 新任务调度定位& 定位,
        const std::vector<新任务依赖键>& 键组, std::uint64_t 派发代次) {
        if (键组.empty()) throw std::logic_error("dictionary pre-action wait lacks dependency keys");
        const auto t = 定位.任务节点.值;
        本能执行前等待.insert_or_assign(t, 本能执行前等待记录{定位, 键组});
        依赖等待项 项;
        项.键组 = 键组; 项.调度定位 = 定位; 项.登记代次 = 派发代次;
        if (登记依赖等待已加锁(t, 依赖等待种类::调度, std::move(项)) != 依赖登记结果::已登记)
            等待目标复核.insert(t);
        调度待触发 = true;
    }

    void 登记本能续接等待已加锁(const 新任务本能正常处置& 处置, std::uint64_t 派发代次) {
        if (!处置.续接定位 || 处置.等待依赖键组.empty())
            throw std::logic_error("dictionary continuation wait lacks identity or dependencies");
        const auto& 定位 = *处置.续接定位;
        auto& 记录 = 本能续接任务.at(定位.任务节点.值);
        if (记录.执行实例节点 != 定位.执行实例节点 || 记录.来源 != 定位.来源)
            throw std::logic_error("dictionary continuation wait belongs to another X");
        依赖等待项 项;
        项.键组 = 处置.等待依赖键组; 项.登记代次 = 派发代次; 项.执行实例节点 = 定位.执行实例节点;
        const auto 登记 = 登记依赖等待已加锁(定位.任务节点.值, 依赖等待种类::本能续接, std::move(项));
        记录.待推进 = 记录.在途期间再次唤醒 || 登记 != 依赖登记结果::已登记;
        记录.在途期间再次唤醒 = false;
    }

    筹办派发状态 尝试派发本能续接() noexcept {
        try {
            std::unique_lock 锁(互斥);
            if (停止 || 已完成) return 筹办派发状态::已停止;
            if (本能续接任务.empty()) return 筹办派发状态::无可派发任务;
            auto 位置 = 本能续接任务.upper_bound(最近本能续接任务值);
            for (std::size_t 剩余 = 本能续接任务.size(); 剩余; --剩余) {
                if (位置 == 本能续接任务.end()) 位置 = 本能续接任务.begin();
                const auto 当前 = 位置++;
                const auto t = 当前->first;
                auto& 记录 = 当前->second;
                // 不能用总执行保护过滤自身；词典等待本身就持有该保护。
                if (!记录.待推进 || 记录.已派发 || 普通工作提交中.contains(t) || 贡献占用任务已加锁(t)
                    || std::any_of(活动工作.begin(), 活动工作.end(), [&](const auto& w) { return w.请求.任务节点.值 == t; })) continue;
                if (!记录.原工作) {
                    if (!下一工作编号 || 下一工作编号 >= 工作编号上界)
                        return 筹办派发状态::内部错误;
                    新任务工作请求 请求;
                    请求.工作编号 = 下一工作编号++; 请求.种类 = 新任务工作种类::续接本能执行;
                    请求.任务节点 = 稳定编码{t};
                    请求.本能续接 = 新任务本能续接定位{请求.任务节点, 记录.执行实例节点, 记录.来源};
                    记录.原工作 = std::move(请求);
                }
                const auto 请求 = *记录.原工作;
                锁.unlock();
                const auto 接收 = 提交普通工作(请求);
                锁.lock();
                if (接收.状态 == 新任务工作接收状态::已接收 || 接收.状态 == 新任务工作接收状态::精确重复) {
                    const auto 读回 = 本能续接任务.find(t);
                    if (读回 == 本能续接任务.end() || 读回->second.原工作 != 请求)
                        return 筹办派发状态::内部错误;
                    读回->second.已派发 = true; 读回->second.待推进 = false;
                    最近本能续接任务值 = t;
                    return 筹办派发状态::已派发;
                }
                // 未接收时保留原编号；不重建X，也不在持锁期间重试投池。
                if (接收.状态 == 新任务工作接收状态::任务已占用) return 筹办派发状态::无可派发任务;
                if (接收.状态 == 新任务工作接收状态::资源失败 || 接收.状态 == 新任务工作接收状态::邮箱已满)
                    return 筹办派发状态::资源暂不可用;
                return 接收.状态 == 新任务工作接收状态::已停止接收 ? 筹办派发状态::已停止 : 筹办派发状态::内部错误;
            }
            return 筹办派发状态::无可派发任务;
        } catch (const std::bad_alloc&) { return 筹办派发状态::资源暂不可用; }
        catch (...) { return 筹办派发状态::内部错误; }
    }

    // 仅在manager锁内登记已独立读回的当前执行，不做领域读取。
    void 登记结果等待已加锁(稳定编码 任务节点, 稳定编码 执行实例节点,
        const 新任务执行信息* 执行 = nullptr) {
        auto [位置, 新建] = 结果等待任务.try_emplace(任务节点.值);
        auto& 记录 = 位置->second;
        if (!新建 && 记录.执行实例节点 != 执行实例节点)
            throw std::logic_error("same task has another pending execution");
        记录.执行实例节点 = 执行实例节点;
        if (执行 && 执行->表达窗口节点)
            记录.监听 = 外设监听{外设等待种类::等待输出, 执行->表达窗口节点};
        if (记录.已派发) 记录.在途期间再次唤醒 = true;
        else 记录.待检测 = true;
    }

    // 只置位，不在外设线程读取任务或执行业务。每项等待仍由原消费路径核验定位。
    bool 匹配外设变化已加锁(const 新外设变化通知& 提示) {
        bool 命中 = false;
        for (auto& [值, 等待] : 因果等待组) {
            if (等待.监听 && 等待.监听->命中(提示))
                命中 = 等待.外设提前复核 = 等待.复核待触发 = true;
        }
        for (auto& [值, 声明] : 筹办外设监听) {
            if (!声明.监听.命中(提示) || 因果等待组.contains(值) || 结果等待任务.contains(值)
                || 有复合子任务等待已加锁(值) || 等待表达补问答案.contains(声明.需求)) continue;
            const auto 裁决 = 最近自我筹办裁决.find(值);
            if (裁决 != 最近自我筹办裁决.end() && 裁决->second.裁决.子需求回执) {
                auto& 记录 = 裁决->second;
                命中 = 记录.外设提前复核 = 记录.条件复核待触发 = true;
                continue;
            }
            const auto 等待 = 等待来源.find(值);
            if (等待 != 等待来源.end() && 等待->second.任务.需求节点 == 声明.需求
                && 等待->second.原因 == 新任务等待原因::候选条件未齐) {
                命中 = 声明.待复核 = 外设调度待触发 = true;
            } else if (待反馈任务.contains(值) || 普通工作提交中.contains(值)
                || 等待复核占用.contains(值) || std::ranges::any_of(活动工作, [值](const auto& 工作) {
                    return 工作.请求.任务节点.值 == 值 && (工作.请求.种类 == 新任务工作种类::查找方法
                        || 工作.请求.种类 == 新任务工作种类::检查条件);
                })) {
                命中 = 声明.待复核 = true;
            }
        }
        for (auto& [值, 结果] : 结果等待任务) {
            if (!结果.监听 || !结果.监听->命中(提示)) continue;
            // 原检测工作在投池前建立，覆盖解锁提交至登记已派发之间的窄窗。
            if (结果.已派发 || 结果.原检测工作) 结果.在途期间再次唤醒 = true;
            else 结果.待检测 = true;
            命中 = true;
        }
        for (auto& 事件 : 待推进表达任务) {
            if (外设监听{外设等待种类::等待输出, 事件.输出窗}.命中(提示)) {
                事件.可推进时点 = {};
                命中 = true;
            }
        }
        for (auto& [问题, 等待] : 等待表达补问答案) {
            if (外设监听{外设等待种类::等待来话, 等待.接收窗}.命中(提示)) {
                等待.下次读取 = std::chrono::steady_clock::time_point::min();
                命中 = true;
            }
        }
        return 命中;
    }

    void 更新结果检测唤醒已加锁() noexcept {
        const bool 收到通知 = 结果通知待处理;
        结果通知待处理 = false;
        const auto 当前 = std::chrono::steady_clock::now();
        for (auto& [任务值, 记录] : 结果等待任务) {
            (void)任务值;
            if (记录.已派发) {
                if (收到通知) 记录.在途期间再次唤醒 = true;
            } else if (收到通知 || (记录.无依赖键按时复核 && 当前 >= 记录.下次检测时点)) {
                // DEP-READY-WAKE B：结果检测不再按资源间隔轮询，只由事实变化通知与依赖就绪唤醒。
                记录.待检测 = true;
            }
        }
    }

    筹办派发状态 尝试派发结果检测() noexcept {
        try {
            std::unique_lock 锁(互斥);
            if (停止 || 已完成) return 筹办派发状态::已停止;
            更新结果检测唤醒已加锁();
            if (结果等待任务.empty()) return 筹办派发状态::无可派发任务;
            auto 位置 = 结果等待任务.upper_bound(最近检测任务值);
            for (std::size_t 剩余 = 结果等待任务.size(); 剩余; --剩余) {
                if (位置 == 结果等待任务.end()) 位置 = 结果等待任务.begin();
                const auto 当前位置 = 位置++;
                const auto 任务值 = 当前位置->first;
                auto& 记录 = 当前位置->second;
                if (!记录.待检测 || 记录.已派发 || 贡献占用任务已加锁(任务值)
                    || std::any_of(活动工作.begin(), 活动工作.end(),
                        [&](const auto& 项) { return 项.请求.任务节点.值 == 任务值; }))
                    continue;
                活动工作.reserve(活动工作.size() + 1);
                if (!记录.原检测工作) {
                    if (!下一工作编号 || 下一工作编号 >= 工作编号上界)
                        return 筹办派发状态::内部错误;
                    新任务工作请求 请求;
                    请求.工作编号 = 下一工作编号++;
                    请求.种类 = 新任务工作种类::检测本能结果;
                    请求.任务节点 = 稳定编码{任务值};
                    请求.本能结果检测请求 = 新任务结果检测请求{请求.任务节点, 记录.执行实例节点};
                    记录.原检测工作 = std::move(请求);
                }
                工作占用 待接纳{*记录.原检测工作, {}};
                const auto 派发前代次 = 就绪代次; // 先读代次，再由worker做领域读取。
                锁.unlock();
                const auto 接收 = 提交普通工作(待接纳.请求);
                锁.lock();
                if (接收.状态 == 新任务工作接收状态::已接收
                    || 接收.状态 == 新任务工作接收状态::精确重复) {
                    // 提交前已预留；即使停止恰好到达也必须保住future交给收束。
                    待接纳.结果 = 接收.处理结果;
                    const auto 当前 = 结果等待任务.find(任务值);
                    if (当前 == 结果等待任务.end()
                        || 当前->second.原检测工作 != 待接纳.请求)
                        return 筹办派发状态::内部错误;
                    当前->second.已派发 = true;
                    当前->second.待检测 = false;
                    当前->second.派发代次 = 派发前代次;
                    最近检测任务值 = 任务值;
                    return 筹办派发状态::已派发;
                }
                // 提交期间已释放manager锁，贡献确认可能改动等待表；不再沿用旧迭代器。
                if (接收.状态 == 新任务工作接收状态::任务已占用)
                    return 筹办派发状态::无可派发任务;
                if (接收.状态 == 新任务工作接收状态::邮箱已满
                    || 接收.状态 == 新任务工作接收状态::资源失败)
                    return 筹办派发状态::资源暂不可用;
                return 接收.状态 == 新任务工作接收状态::已停止接收
                    ? 筹办派发状态::已停止 : 筹办派发状态::内部错误;
            }
            return 筹办派发状态::无可派发任务;
        } catch (const std::bad_alloc&) { return 筹办派发状态::资源暂不可用; }
        catch (...) { return 筹办派发状态::内部错误; }
    }

    bool 任务有执行保护已加锁(std::uint64_t 任务值) const noexcept {
        return 贡献占用任务已加锁(任务值) || 普通工作提交中.contains(任务值)
            || 阻塞任务.contains(任务值)
            || 结果等待任务.contains(任务值) || 待结果反馈任务.contains(任务值)
            || 本能续接任务.contains(任务值)
            || std::any_of(活动工作.begin(), 活动工作.end(), [&](const auto& 工作) {
                return 工作.请求.任务节点.值 == 任务值;
            });
    }

    void 登记等待来源已加锁(const 新任务信息& 任务, 新任务等待原因 原因,
        std::optional<新任务工作请求> 原工作 = {}) {
        等待来源.insert_or_assign(任务.节点.值, 等待来源记录{任务, 原因, std::move(原工作)});
        上次等待材料.erase(任务.节点.值);
        if (等待来源.at(任务.节点.值).原工作 && 等待来源.at(任务.节点.值).原工作->学习查找) return;
        if (const auto 声明 = 筹办外设监听.find(任务.节点.值);
            原因 == 新任务等待原因::候选条件未齐 && 声明 != 筹办外设监听.end()
            && 声明->second.需求 == 任务.需求节点 && 声明->second.待复核)
            外设调度待触发 = true;
        // 查找方法后的“候选条件未齐”（因果路径待选择等）：查找方法本身已改变任务状态与候选材料，
        // 派发前W0基线必然不同，会使每轮扫描立即复核、重新筹办而空转。改由登记后首个扫描材料建立
        // 基线，此后只在材料真实变化时复核；方法知识变化另经学习唤醒处理。
        if (原因 == 新任务等待原因::候选条件未齐 && 等待来源.at(任务.节点.值).原工作
            && 等待来源.at(任务.节点.值).原工作->种类 == 新任务工作种类::查找方法) {
            调度待触发 = true;
            return;
        }
        if (原因 == 新任务等待原因::尚无方法
            || 原因 == 新任务等待原因::候选条件未齐) {
            const auto& 来源 = 等待来源.at(任务.节点.值);
            const auto 原 = 筹办知识基线.find(任务.节点.值);
            if (!来源.原工作
                || (来源.原工作->种类 != 新任务工作种类::查找方法
                    && 来源.原工作->种类 != 新任务工作种类::检查条件)
                || 原 == 筹办知识基线.end() || 原->second.原工作 != *来源.原工作)
                throw std::logic_error("planning wait lacks original scheduling baseline");
            auto 基线 = 原->second.材料;
            // W1完整零召回已证明本次实际消费的是空候选，不沿用更早W0候选。
            if (原因 == 新任务等待原因::尚无方法
                && 来源.原工作->种类 == 新任务工作种类::查找方法) 基线.当前候选方法闭包.clear();
            // 条件等待也保留派发前的W0材料，不能拿W2选择结论与W0核验混比。
            // 使用原工作基线，仍能发现工作运行至等待登记期间发生的真实变化。
            上次等待材料.insert_or_assign(任务.节点.值, std::move(基线));
        }
        调度待触发 = true;
    }

    static bool 等待能力知识相同(新任务调度材料项 左, 新任务调度材料项 右) {
        for (auto* 项 : {&左, &右})
            for (auto& 方法 : 项->当前候选方法闭包)
                for (auto& 配对 : 方法.条件结果组) 配对.命中次数 = 0;
        return 左.定位.任务节点 == 右.定位.任务节点 && 左.定位.需求节点 == 右.定位.需求节点
            && 左.需求 && 右.需求 && 左.需求->目标存在节点 == 右.需求->目标存在节点
            && 左.需求->目标 == 右.需求->目标 && 左.当前候选方法闭包 == 右.当前候选方法闭包;
    }

    static bool 等待知识相同(新任务调度材料项 左, 新任务调度材料项 右) {
        for (auto* 项 : {&左, &右}) {
            // 权重不是候选条件知识；仅归一比较副本，不改真实调度材料。
            if (项->需求) 项->需求->权重 = 0;
            for (auto& 方法 : 项->当前候选方法闭包)
                for (auto& 配对 : 方法.条件结果组) 配对.命中次数 = 0;
        }
        return 左.定位 == 右.定位 && 左.需求 == 右.需求
            && 左.候选材料 == 右.候选材料 && 左.条件核验 == 右.条件核验
            && 左.当前候选方法闭包 == 右.当前候选方法闭包;
    }

    // 只消费完整W0。所有可能分配失败的副本先构造，最后在邮箱锁内交换。
    void 恢复主动双栏交接(稳定编码 T,稳定编码 Q) {
        using S=新主动双栏交付状态;
        const auto 可处理=[&] {
            const auto i=调度材料.find(T.值);
            return !停止 && !已完成 && !停止源.stop_requested() && i!=调度材料.end()
                && i->second.定位.需求节点==Q && i->second.定位.任务状态==新任务状态::待查找方法
                && !任务有执行保护已加锁(T.值) && !待反馈任务.contains(T.值)
                && !等待复核占用.contains(T.值) && !等待表达补问答案.contains(Q);
        };
        {
            std::lock_guard 锁(互斥);
            if (!可处理()) return;
        }
        const auto t=任务服务->获取任务(T);
        if (!t || t->需求节点!=Q || t->当前状态!=新任务状态::待查找方法) return;
        const auto r=任务服务->读取主动双栏交付(T,{});
        if (r.状态==S::前提已变化 || 停止源.stop_requested()) return;
        if (r.状态!=S::本问已冻结) {
            std::lock_guard 锁(互斥);
            if (!可处理()) return;
            if (r.状态==S::同事项已有问) 同事项暂停询问.insert_or_assign(T.值,Q);
            else 同事项暂停询问.erase(T.值);
            return;
        }
        if (r.冻结触发!=Q || !外设窗口读取) throw std::logic_error("invalid recovered expression handoff");
        const auto 建立=任务服务->建立或取得表达任务(r.表达需求);
        using O=新任务操作状态;
        if (建立.状态==O::资源失败) throw std::bad_alloc{};
        if ((建立.状态!=O::已建立 && 建立.状态!=O::已复用) || !建立.任务节点) return;
        const auto TE=*建立.任务节点;
        新任务调度材料项 项;
        项.任务=任务服务->获取任务(TE);
        if (!项.任务 || 项.任务->表达需求节点!=r.表达需求 || 任务服务->查询表达需求任务(r.表达需求)!=TE)
            throw std::logic_error("recovered expression task mismatch");
        const auto 窗=外设窗口读取(项);
        if (窗!=r.原窗 || 任务服务->获取任务(T)!=t || 停止源.stop_requested()) return;
        const auto 状态=项.任务->当前状态;
        if (状态==新任务状态::已取消 || 状态==新任务状态::已失败 || 状态==新任务状态::放弃结算) return;
        std::lock_guard 锁(互斥);
        if (!可处理()) return;
        // 仅插入缺失事件，不得改动输出等待的时点或覆盖并发通知。
        if (状态!=新任务状态::已完成 && 状态!=新任务状态::已结算
            && std::ranges::find(待推进表达任务,TE,&表达任务事件::任务)==待推进表达任务.end())
            待推进表达任务.push_back({TE,{},{},{},0,学习查找.项.contains(T.值)});
        同事项暂停询问.erase(T.值);
        筹办阻塞任务.insert(T.值);
        等待表达补问答案.try_emplace(Q,表达补问等待{T,r.表达需求,std::chrono::steady_clock::time_point::min(),窗,TE});
        变化.notify_all();
    }

    // W0 预约和普通扫描共用一个 T 排他。已挂起项只可穿过本次同号软等待。
    bool 可核学习等待(std::uint64_t k,const 新学习查找管理::进度& x) const {
        const auto j=等待来源.find(k);
        const auto& 问=x.定位.问答;
        return j!=等待来源.end() && j->second.原工作
            && j->second.原工作->工作编号==(问 ? 问->交付工作号 : x.定位.原查找号)
            && (!问 || (j->second.原因==新任务等待原因::执行后等待
                && j->second.任务.最近执行实例节点==问->执行
                && j->second.任务.需求节点==x.定位.来源.D
                && j->second.任务.任务虚拟存在节点==x.定位.来源.Vt))
            && !停止 && !已完成 && !停止源.stop_requested() && 学习激活.开放 && !服务结算来源排空中
            && !普通工作提交中.contains(k) && !贡献占用任务已加锁(k) && !阻塞任务.contains(k)
            && !待反馈任务.contains(k) && !任务有执行保护已加锁(k) && !有服务结算来源待处理已加锁(k)
            && !等待复核占用.contains(k) && std::ranges::none_of(最终工作组,[k](const auto& p){
                return p.second.工作.请求.任务节点.值==k;})
            && std::ranges::none_of(活动工作,[k](const auto& w){return w.请求.任务节点.值==k;});
    }

    void 附入学习查找(新任务工作请求& q) {
        auto& a=学习查找.项;
        auto i=a.upper_bound(学习查找.游标);
        for (auto left=a.size();left;--left) {
            if (i==a.end()) i=a.begin();
            const auto& [k,x]=*i++;
            if (x.当前!=查阶::待核 && x.当前!=查阶::等待) continue;
            if (x.当前==查阶::等待) {
                // 恢复的空组已经用当次准派复核过，不随调度扫描反复查询。
                const bool 原空等待=x.材料 && x.材料->定位.用途==新学习查找用途::准派
                    && x.材料->判断==新学习查找判断::仍等知识 && x.材料->工作号==x.定位.原查找号;
                if (!x.已提醒 && 依赖等待.contains({k,依赖等待种类::调度})) {
                    if (x.定位.问答) continue;
                    const auto& 原=x.定位.来源;
                    if (原空等待 && std::ranges::none_of(学习激活.待核,[&](const auto& p) {
                        return p.T==原.T && p.D==原.D && p.Vt==原.Vt && p.实例号==原.实例号
                            && p.记录==原.记录 && !p.子项 && p.修订>原.修订;
                    })) continue;
                }
                if (!可核学习等待(k,x)) continue;
            } else if (!学习任务可复核已加锁(x.定位.来源.T)) continue;
            q.学习查找=x.定位;
            学习激活.在途=新学习激活管理::预约{q.工作编号,x.定位.来源,就绪代次};
            学习查找.游标=k;学习查找.先查=false;
            break;
        }
    }

    void 登记学习等待(std::uint64_t k,新学习查找管理::进度& x,std::uint64_t 代次) {
        依赖等待项 等;
        等.登记代次=代次;
        等.学习定位=x.定位;
        if (x.定位.问答) {
            等.键组.push_back({新任务依赖键种类::节点,x.定位.问答->表达,{}});
        } else if (x.定位.等待依据) {
            const auto& 旧=*x.定位.等待依据;
            const bool 方向=旧.核同方向等待(x.定位);
            if (!方向 && (!旧.定位.检查票 || !旧.定位.检查票->查找))
                throw std::logic_error("unbound learning wait");
            const auto& 基=方向 ? 旧.闭包 : 旧.定位.检查票->查找->闭包;
            等.键组.push_back({新任务依赖键种类::节点,方向 ? 旧.条件方法()->方法虚拟存在节点 : 基.at(0).方法虚拟存在节点,{}});
        } else {
            等.键组.push_back({新任务依赖键种类::方法知识,{},{}});
            if (x.材料 && x.材料->依据 && x.材料->依据->资格.信息 && x.材料->依据->资格.信息->名称特征)
                等.键组.push_back({新任务依赖键种类::节点,*x.材料->依据->资格.信息->名称特征,{}});
        }
        x.已提醒=登记依赖等待已加锁(k,依赖等待种类::调度,std::move(等))!=依赖登记结果::已登记;
        if (x.已提醒) 调度待触发=true;
    }

    void 核收学习扫描(const 工作占用& o,const 新任务工作处理结果& r) {
        using J=新学习查找判断;
        using S=新学习激活读取状态;
        const auto& p=*o.请求.学习查找;
        const auto k=p.来源.T.值;
        const auto& d=*r.学习查找;
        if (p.问答) {
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
            try {
                (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程",L"学习问答复核",[&]{
                    return L"T="+std::to_wstring(k)+L" W="+std::to_wstring(d.工作号)
                        +L" E="+std::to_wstring(p.问答->表达.值)+L" read="+std::to_wstring(int(d.状态))
                        +L" judge="+std::to_wstring(int(d.判断))+L" proof="+std::to_wstring(bool(d.本问答据));
                });
            } catch (...) {}
#endif
            std::unique_lock l(互斥);
            const auto i=学习查找.项.find(k);
            const bool 对应=学习激活.同号(o.请求,o.派发代次) && i!=学习查找.项.end()
                && i->second.当前==查阶::等待 && i->second.定位==p
                && d.工作号==o.请求.工作编号 && d.定位==p;
            学习激活.释放(o.请求);
            if (!对应 || !可核学习等待(k,i->second)) return;
            auto& x=i->second;
            if (d.状态==S::已读取 && d.判断==J::等待本问回答 && !d.本问答据) {
                // 登记代次取派发时的值，扫描期间的同 E 通知不能被这次未答覆盖。
                登记学习等待(k,x,o.派发代次);
                return;
            }
            if (d.状态==S::已读取 && d.判断==J::已核本问回答 && d.本问答据) {
                // 管理线程只核代次和工作归属。写门与领域读写均在管理锁外。
                l.unlock();
                const auto a=任务服务->采用学习查找回执(o.请求.工作编号,d,停止源.get_token());
                l.lock();
                auto it=学习查找.项.find(k);
                if (it==学习查找.项.end() || it->second.定位!=p || it->second.当前!=查阶::等待) return;
                if (a.状态==S::已读取 && a.迁移 && a.迁移->状态==新学习迁移状态::已执行已满足) {
                    撤销依赖等待已加锁(k,依赖等待种类::调度);
                    等待来源.erase(k);筹办阻塞任务.erase(k);等待目标复核.erase(k);
                    最近自我筹办裁决.erase(k);筹办知识基线.erase(k);学习查找.项.erase(it);
                    调度待触发=true;
                    变化.notify_all();
                    return;
                }
                if (a.状态==S::已停止) return;
                if (新学习查找管理::需退回(a.状态)) {
                    it->second.已提醒=true;
                    return;
                }
                if (a.状态==S::来源不适用) {
                    撤销依赖等待已加锁(k,依赖等待种类::调度);
                    it->second.当前=查阶::保留原工作;
                    return;
                }
                l.unlock();
                报告工程停止("学习内部采用或收束材料不符");
                return;
            }
            if (d.状态==S::来源不适用) {
                撤销依赖等待已加锁(k,依赖等待种类::调度);
                x.当前=查阶::保留原工作;
                return;
            }
            if (新学习查找管理::需退回(d.状态)) return;
            l.unlock();
            报告工程停止("学习问答复核来源或结构不符");
            return;
        }
        const auto a=任务服务->采用学习查找回执(o.请求.工作编号,d,停止源.get_token());
        const bool 恢复等待=a.状态==S::已读取 && p.用途==新学习查找用途::准派 && d.判断==J::仍等知识;
        const auto 原任务=恢复等待 ? 任务服务->获取任务(p.来源.T) : std::nullopt;
        std::unique_lock l(互斥);
        学习激活.释放(o.请求);
        auto& x=学习查找.项.at(k);
        if (a.状态!=S::已读取) {
            const auto 旧修订=x.定位.来源.修订;
            新学习查找管理::更新修订(x,d);
            if (x.当前==查阶::等待 && 旧修订!=x.定位.来源.修订) {
                撤销依赖等待已加锁(k,依赖等待种类::调度);
                x.已提醒=true;
                调度待触发=true;
            }
            if (!新学习查找管理::需退回(a.状态)) {
                l.unlock();
                (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",L"扫描核收不符",[&]{
                    return L"T="+std::to_wstring(k)+L" read="+std::to_wstring(int(d.状态))
                        +L" judge="+std::to_wstring(int(d.判断))+L" use="+std::to_wstring(int(a.状态));
                });
                // 工程异常归属本次不可变回执，不以最近建立的学习任务推断来源。
                char 说明[384]{};
                (void)std::snprintf(说明,sizeof(说明),
                    "直属学习扫描材料无效 D=%llu T=%llu W=%llu prior=%llu child=%d phase=%d read=%d judge=%d use=%d basis=%d",
                    static_cast<unsigned long long>(p.来源.D.值),static_cast<unsigned long long>(k),
                    static_cast<unsigned long long>(o.请求.工作编号),static_cast<unsigned long long>(p.原查找号),
                    int(bool(p.来源.子项)),int(p.用途),int(d.状态),int(d.判断),int(a.状态),
                    d.依据 ? int(d.依据->资格.状态) : 0);
                报告工程停止(说明);return;
            }
            return;
        }
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        const bool 提醒=x.已提醒;
        const auto 记录=[&] {
            l.unlock();
            try { (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程",L"学习查找扫描",[&]{
                return L"W0="+std::to_wstring(o.请求.工作编号)+L" T="+std::to_wstring(k)
                    +L" prior="+std::to_wstring(p.原查找号)+L" judge="+std::to_wstring(int(d.判断))
                    +L" prompted="+std::to_wstring(提醒);}); } catch (...) {}
        };
#endif
        if (d.判断==J::仍等知识) {
            if (恢复等待) {
                if (!原任务 || x.当前!=查阶::待核 || x.定位!=p || d.定位!=p || d.工作号!=o.请求.工作编号
                    || !d.当前 || !d.当前->候选方法节点组.empty() || !d.闭包.empty()
                    || 原任务->当前状态!=新任务状态::等待条件 || 原任务->需求节点!=p.来源.D
                    || 原任务->任务虚拟存在节点!=p.来源.Vt || 原任务->当前候选方法材料节点!=p.当前材料
                    || 原任务->最近执行实例节点 || 原任务->最近方法节点 || 原任务->方法实例节点
                    || 原任务->方法执行组织节点 || 原任务->完成结算节点 || !原任务->影响评估节点组.empty()
                    || !学习任务可复核已加锁(p.来源.T)) return;
                // 只以本次真实扫描号关联等待，既不恢复执行许可，也不合成原筹办裁决。
                登记等待来源已加锁(*原任务,新任务等待原因::尚无方法,o.请求);
                筹办阻塞任务.insert(k);
                x.材料=r.学习查找;
                x.定位={p.来源,新学习查找用途::等待复核,p.当前材料,d.工作号};
                x.当前=查阶::等待;
            }
            if (恢复等待 || x.已提醒 || !依赖等待.contains({k,依赖等待种类::调度})) 登记学习等待(k,x,o.派发代次);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
            记录();
#endif
            return;
        }
        if (x.当前==查阶::等待) {
            撤销依赖等待已加锁(k,依赖等待种类::调度);
            等待来源.erase(k);筹办阻塞任务.erase(k);等待目标复核.erase(k);
            最近自我筹办裁决.erase(k);
        }
        if (d.原候选已核() && x.当前==查阶::待核 && p==x.定位 && d.定位==p
            && d.工作号==o.请求.工作编号 && !最近筹办结果.contains(k)) {
            // 本轮只独读原候选和已发生的消费。检查另派新号，不合成旧消费回执。
            x.当前=查阶::就绪;
                x.检查就绪微秒=新任务工作处理结果::单调微秒();
            x.材料=r.学习查找;
            x.定位={p.来源,新学习查找用途::检查条件,p.当前材料,d.工作号};
            调度待触发=true;
        } else if (d.判断==J::可查 || d.判断==J::知识已变化) {
            x.当前=查阶::就绪;
            x.定位.用途=新学习查找用途::实际查找;
            x.定位.原查找号=0;
            if (x.定位.等待依据) x.定位.查无子任务与执行=x.定位.等待依据->定位.查无子任务与执行;
            x.定位.等待依据.reset();
            x.材料=r.学习查找;
        } else {
            学习查找.项.erase(k);
            筹办知识基线.erase(k);
        }
        变化.notify_all();
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        记录();
#endif
    }

    void 核收学习查找(const 工作占用& o) {
        const auto 开始核收=新任务工作处理结果::单调微秒();
        using S=新学习激活读取状态;
        using B=新任务筹办处理状态;
        const auto& q=o.请求;
        const auto k=q.任务节点.值;
        const auto& r=o.结果.get();
        const auto& d=r.学习查找;
        const bool 检查=q.种类==新任务工作种类::检查条件;
        std::shared_ptr<const 新学习查找回执> 前次;
        bool 子项复读=false,父项重取=false;
        {
            std::lock_guard l(互斥);
            if (r.原请求!=q || !学习查找.匹配(r) || std::ranges::none_of(活动工作,
                [&](const auto& w){return w.请求==q;})) throw std::logic_error("learning worker receipt mismatch");
            const auto 基=筹办知识基线.find(k);
            if (基==筹办知识基线.end() || 基->second.原工作!=q || !基->second.学习
                || 基->second.学习->定位.来源!=q.学习查找->来源)
                throw std::logic_error("missing learning dispatch evidence");
            if (检查) {
                前次=基->second.学习;
                const auto i=最近筹办结果.find(k);
                // 父项从原查找回执重取。查无交回只增加本次子 T/X，原始 W2 不可能含有未来的 X。
                bool 父复读=false;
                if (!q.学习查找->来源.子项 && i!=最近筹办结果.end()) {
                    const auto& 上次=i->second;
                    const auto& 旧=上次.原工作;
                    if (旧.工作编号!=q.工作编号 && 旧.任务节点==q.任务节点 && 旧.种类==q.种类
                        && 旧.学习查找 && !q.学习查找->检查票) {
                        auto 期望=*旧.学习查找;
                        if (q.学习查找->方向复核 && 前次->依据 && 前次->依据->资格.信息
                            && 前次->依据->资格.信息->需求.方向
                            && q.学习查找->方向复核->修订>期望.本次来源().修订)
                            期望.方向复核=q.学习查找->方向复核;
                        父项重取=上次.状态==B::工作未完成 && 期望==*q.学习查找
                            && 上次.工作结果 && 上次.工作结果->学习查找
                            && 上次.工作结果->学习查找->工作号==旧.工作编号;
                        auto 原定位=*q.学习查找;
                        原定位.查无子任务与执行.reset();
                        父复读=上次.学习材料核收 && 上次.状态==B::条件筹办已完成
                            && *旧.学习查找==原定位 && 上次.学习材料核收->原工作->工作号==旧.工作编号;
                    }
                }
                if (q.学习查找->来源.子项 && i!=最近筹办结果.end()) {
                    const auto& 旧=i->second.原工作;
                    const auto& 新票=q.学习查找->检查票;
                    if (旧.学习查找 && 旧.学习查找->检查票 && 新票) {
                        const auto& 旧票=旧.学习查找->检查票;
                        // 同一项既可有父端也可等自己的材料。只换本次检查票，原查找和来源必须逐项相同。
                        const bool 同一查找=旧.任务节点==q.任务节点 && 旧.种类==q.种类 && 旧.工作编号!=q.工作编号
                            && 旧票->工作号==旧.工作编号 && 新票->工作号==q.工作编号
                            && 旧票->查找==前次 && 新票->查找==前次 && 新票!=旧票
                            && 旧.学习查找->来源==q.学习查找->来源 && 旧.学习查找->当前材料==q.学习查找->当前材料
                            && 旧.学习查找->原查找号==q.学习查找->原查找号;
                        子项复读=同一查找 && i->second.状态==B::工作未完成;
                        if (同一查找 && i->second.状态==B::条件筹办已完成 && i->second.学习材料核收) {
                            const auto& 原=i->second.学习材料核收->原工作;
                            auto 预期=*q.学习查找;
                            预期.检查票=旧票;
                            预期.查无子任务与执行.reset();
                            父复读=原 && 原->工作号==旧.工作编号 && 原->定位==预期 && *旧.学习查找==预期;
                        }
                    }
                }
                const bool 独读原候选=前次->原候选已核()
                    && 前次->定位.当前材料==q.学习查找->当前材料
                    && 前次->工作号==q.学习查找->原查找号 && 前次->工作号!=q.工作编号
                    && (i==最近筹办结果.end() || 父复读 || 父项重取);
                if (前次!=学习查找.项.at(k).材料 || (!独读原候选 && (i==最近筹办结果.end() || !i->second.独立消费
                    || (!父复读 && !父项重取 && !子项复读 && (i->second.原工作.工作编号!=前次->工作号
                        || i->second.状态!=B::有候选并进入条件检查)))))
                    throw std::logic_error("missing original learning lookup consumption");
            }
        }
        if (停止源.stop_requested()) {停止取消回收工作(o);return;}
        // 在锁外预留，未核收的任务不向自我暴露默认构造的筹办结果。
        decltype(最近筹办结果) 暂存结果;
        暂存结果.try_emplace(k);
        新任务筹办处理结果 b;
        b.原工作=q;b.工作结果=r;
        const bool 重试=(!d || (d->状态==S::资源失败 && !d->召回.发布已尝试));
        const bool 空=d && d->状态==S::已读取 && d->判断==新学习查找判断::已发表 && d->闭包.empty();
        // 先预留反馈位置，原请求核收成功后才由本管理循环发布反馈。
        decltype(待反馈任务) 暂存;
        // 只交本次筹办指向的条件。其他方法已选中或配对有歧义时不得代它建立子项。
        const auto 可交条件=[&] {
            if (!检查 || !d || !d->条件 || !d->条件方法() || r.状态!=新任务工作处理状态::已完成条件筹办)
                return false;
            if (!r.方向选择) return !r.执行组织交付 && (d->可学方向询问() || d->条件->查阅发现 || 新学习材料核收::可提议(*d));
            const auto& s=*r.方向选择;
            if (!r.条件筹办 || r.条件筹办->状态!=新任务治理条件筹办状态::已完成
                || r.条件筹办->候选材料节点!=d->定位.当前材料 || 条件筹办有结构错误(*r.条件筹办)
                || std::ranges::none_of(r.条件筹办->方法筹办组,[&](const auto& i){
                    return i.方法节点==d->条件->方法 && i.状态!=新任务候选方法筹办状态::资源失败;
                })) return false;
            if (s.状态!=新任务方法选择状态::等待条件 && s.状态!=新任务方法选择状态::无适用结果) return false;
            if (s.方法节点) return s.方法节点==d->条件->方法;
            return std::ranges::all_of(r.条件筹办->方法筹办组,[&](const auto& i){
                return i.方法节点==d->条件->方法 || i.状态==新任务候选方法筹办状态::条件不具备
                    || i.状态==新任务候选方法筹办状态::参数缺失 || i.状态==新任务候选方法筹办状态::材料未到;
            });
        }();
        const bool 材料缺口=可交条件 && 新学习材料核收::可提议(*d);
        const bool 定向=可交条件 && q.学习查找->来源.子项 && d && d->条件 && d->条件->可提交定向学习()
            && d->条件->材料特征 && 有效(d->条件方法()->方法虚拟存在节点);
        const bool 子项已选=检查 && q.学习查找->来源.子项 && d && d->条件 && d->条件->唯一查阅配对()
            && r.方向选择 && r.方向选择->状态==新任务方法选择状态::已选定
            && r.方向选择->方法节点==d->条件->方法 && r.方向选择->配对节点==d->条件->配对.front()
            && r.执行组织交付 && r.执行组织交付->组织 && r.条件筹办
            && r.条件筹办->状态==新任务治理条件筹办状态::已完成 && r.条件筹办->候选已完整核验
            && r.条件筹办->任务节点==q.任务节点 && r.条件筹办->候选材料节点==q.学习查找->当前材料;
        bool 选择=子项已选 && r.方向许可依据
            && r.方向许可依据->状态==新任务治理执行方向核验状态::已核验可执行
            && r.方向许可依据->本能采用==r.方向选择->本能采用;
        if (选择) {
            b.条件筹办=r.条件筹办;
            b.独立条件筹办=任务服务->核收本次条件(q.工作编号,q.任务节点,r.本次条件依据,*r.条件筹办,nullptr);
            if (b.独立条件筹办->状态==新任务治理条件筹办状态::结构不一致)
                throw std::logic_error("invalid learning condition receipt");
            选择=b.条件筹办==b.独立条件筹办;
        }
        const bool 学方向=可交条件 && d->可学方向询问();
        治理分段计时::记(L"学习条件核收",q.工作编号);
        const auto 条件核收时=新任务工作处理结果::单调微秒();
        const bool 核收前提变化=b.独立条件筹办 && b.独立条件筹办->状态==新任务治理条件筹办状态::任务状态已变化;
        b.工作结果->本次条件依据.reset();
        if (空 || 材料缺口 || 定向 || 选择 || 学方向 || r.方向许可依据) 暂存.insert(k);
        const bool 方向检查=检查 && 前次->依据 && 前次->依据->资格.信息
            && (前次->依据->资格.信息->需求.方向 || (d && d->条件 && d->条件->询问准备));
        // 方向检查在 W2 已重新取完整方法声明和配对，核收仍须核验本次联合保护。
        // 允许同一方法在两次取材间学到配对，不从 W1 沿用旧配对。
        const auto 仅方向配对变化=[&] {
            if (!方向检查 || !d->条件 || !d->条件->比较 || !d->条件->询问准备
                || !d->条件方法()) return false;
            for (auto 原:前次->闭包) {
                const auto i=std::ranges::find(d->闭包,原.节点,&新方法信息::节点);
                if (i==d->闭包.end()) return false;
                auto 现=*i;
                if (原.节点==d->条件->方法) {
                    原.条件结果组.clear();
                    现.条件结果组.clear();
                }
                if (原!=现) return false;
            }
            return true;
        };
        const bool 已变=检查 && d && d->状态==S::已读取 && d->判断==新学习查找判断::条件已核
            && (d->当前!=前次->当前 || (std::ranges::any_of(前次->闭包,[&](const auto& m){
                return std::ranges::find(d->闭包,m)==d->闭包.end();}) && !仅方向配对变化() && !d->核同子项查找定义(*前次)));
        auto a=已变 ? 新学习查找采用结果{S::需重读}
                 : d ? 任务服务->采用学习查找回执(q.工作编号,*d,停止源.get_token())
                 : 新学习查找采用结果{S::资源失败,true};
        治理分段计时::记(L"采用学习查找",q.工作编号);
        if (a.状态==S::资源失败 && d && d->状态==S::已读取) {
            std::lock_guard l(互斥);待反馈任务.erase(k);
            下一工作消费时点=std::chrono::steady_clock::now()+等待时长(配置.资源重试间隔毫秒);
            return;
        }
        const bool 依赖不足=检查 && (a.状态==S::依赖未就绪 || a.状态==S::来源不适用
            || a.状态==S::关联不符 || a.状态==S::节点不存在);
        const bool 错误=(a.状态!=S::已读取 && !依赖不足 && !新学习查找管理::需退回(a.状态))
            || (检查 && r.条件筹办 && 条件筹办有结构错误(*r.条件筹办));
        // 同一查找的取材或核收保护可能连续失效。每次撤掉检查票，交回正常轮转。
        // 父项重取和子项复读只用于上面的来源核验。新工作仍从资格开始核实，
        // 不能重复消费原候选，也不能拿旧检查结果交付或执行。
        const bool 子项条件已核=检查 && !已变 && !错误 && q.学习查找->来源.子项 && q.学习查找->检查票
            && d && d->状态==S::已读取 && d->判断==新学习查找判断::条件已核 && d->条件
            && a.状态==S::已读取 && !r.方向许可依据;
        // 工作线程先预留选择输出。场景批失效时尚未进入选择，不能消费默认状态。
        const bool 筹办前提变化=子项条件已核 && r.状态==新任务工作处理状态::任务状态已变化
            && r.执行组织交付 && r.执行组织交付->组织 && r.条件筹办
            && r.条件筹办->任务节点==q.任务节点 && r.条件筹办->状态==新任务治理条件筹办状态::任务状态已变化
            && r.方向选择 && r.方向选择->任务节点==稳定编码{} && !r.方向选择->方法节点 && !r.方向选择->本能采用;
        const bool 组织前提变化=子项条件已核 && r.状态==新任务工作处理状态::执行组织定义前提已变化
            && r.执行组织交付 && r.执行组织交付->状态==新任务执行组织状态::定义前提已变化
            && !r.执行组织交付->组织 && !r.条件筹办 && !r.方向选择;
        const bool 检查重取=检查 && !已变 && (a.状态==S::需重读 || 组织前提变化 || 筹办前提变化
            || (核收前提变化 && a.状态==S::已读取 && !a.消费 && !a.迁移))
            && (bool(q.学习查找->来源.子项)==bool(q.学习查找->检查票)) && d && !停止源.stop_requested()
            && ((d->状态==S::需重读 && d->依据 && !d->依据->新定位)
                || (d->状态==S::已读取 && d->判断==新学习查找判断::条件已核 && d->条件)
                // 目标独读与迁移之间保护失效，保留原消费号，仅重取本次检查。
                || (a.重排 && d->状态==S::已读取 && d->判断==新学习查找判断::已满足
                    && !q.学习查找->来源.子项 && !d->条件 && d->当前 && d->当前==前次->当前
                    && d->依据 && !d->依据->新定位 && !r.执行组织交付 && !r.方向选择));
        const bool 交材料=材料缺口 && !错误 && a.状态==S::已读取;
        const bool 交方向=学方向 && a.状态==S::已读取;
        const bool 组织核收=方向检查 && a.状态==S::已读取 && q.方向组织票
            && q.方向组织票->工作号==q.工作编号 && q.方向组织票->查找==前次
            && r.状态==新任务工作处理状态::已完成条件筹办 && r.执行组织交付
            && r.执行组织交付->组织 && d->核同方向组织(*r.执行组织交付->组织);
        if (方向检查 && !组织核收) b.工作结果->执行组织交付.reset();
        const bool 询问已选=组织核收 && r.方向选择 && r.条件筹办
            && d->核同方向筹办(*r.执行组织交付->组织,*r.条件筹办,*r.方向选择);
        if (询问已选) b.条件筹办=r.条件筹办;
        else if (方向检查) b.工作结果->方向选择.reset();
        const auto* 问=询问已选 && r.方向询问定义
            ? std::get_if<正式表达名称方向>(&r.方向询问定义->表达对象) : nullptr;
        if (!问 || 问->原任务!=q.任务节点 || !r.方向询问方案 || !r.方向询问方案->完整()
            || r.方向询问方案->方向询问需求节点!=q.学习查找->来源.D
            || r.方向询问定义->来源关联.触发需求节点!=q.学习查找->来源.D
            || r.方向询问定义->来源关联.触发方法节点!=r.方向选择->方法节点
            || !d->核同方向询问(*r.方向询问定义,*r.方向选择->本能采用)) {
            b.工作结果->方向询问定义.reset();
            b.工作结果->方向询问方案.reset();
        }
        using U=新任务治理执行方向核验状态;
        const auto& 许=r.方向许可依据;
        const bool 交询问=询问已选 && b.工作结果->方向询问定义 && 许 && 许->状态==U::已核验可执行
            && 许->任务节点==q.任务节点 && 许->方法节点==r.方向选择->方法节点
            && 许->配对节点==r.方向选择->配对节点 && 许->结果节点==r.方向选择->结果节点
            && 许->本能采用==r.方向选择->本能采用 && 许->预计变化阶段组.empty()
            && 许->结果获取方案==r.方向询问方案;
        if (方向检查 && 许 && !交询问 && (许->状态==U::结构不一致 || 许->状态==U::结构依赖未就绪
            || (询问已选 && 许->状态==U::已核验可执行)))
            throw std::logic_error("invalid direction inquiry permission evidence");
        // 同一检查工作尚未交出执行许可。定位失效只撤检查票，沿原查找号重新核验，
        // 不转交本次选择、执行材料或许可，也不重放已经开始的动作。
        const bool 方向重取=检查 && !已变 && !错误 && !停止源.stop_requested()
            && (子项已选 || 询问已选) && r.状态==新任务工作处理状态::已完成条件筹办
            && 许 && 许->状态==U::定位已变化 && (!有效(许->任务节点) || 许->任务节点==q.任务节点)
            && a.状态==S::已读取 && !a.消费 && !a.迁移 && d && d->状态==S::已读取
            && d->判断==新学习查找判断::条件已核 && d->条件 && d->工作号==q.工作编号
            && bool(q.学习查找->来源.子项)==bool(q.学习查找->检查票);
        const bool 重新取材=检查重取 || 方向重取;
        const bool 待比较=方向检查 && !交方向 && !交询问 && !错误;
        if (交材料) b.学习材料核收=std::shared_ptr<const 新学习材料核收>(new 新学习材料核收(d));
        const bool 反馈=!方向重取 && !错误 && ((空 && a.消费.has_value()) || 交材料 || 交方向 || 交询问 || ((定向 || 选择) && a.状态==S::已读取));
        if (a.消费) {
            b.独立消费=std::move(a.消费);
            b.状态=反馈 ? B::完整无候选并进入等待:B::有候选并进入条件检查;
        } else if (检查 && a.迁移 && a.迁移->状态==新学习迁移状态::未执行已满足) {
            // 名称目标已在原任务收束，没有待采用的条件或新的方法执行。
            b.状态=B::未执行目标已满足;
        } else if (检查 && !错误) {
            b.状态=(a.状态!=S::已读取 || 待比较 || 组织前提变化 || 筹办前提变化 || 方向重取 || 核收前提变化) ? B::工作未完成 :
                d->条件->判断==新学习条件判断::分支未确定 ? B::组织能力暂不支持 : B::条件筹办已完成;
        } else b.状态=错误 ? B::内部错误:B::任务状态已变化;
        std::unique_lock l(互斥);
        auto& x=学习查找.项.at(k);
        if (重试) 筹办延后重入.insert_or_assign(k,q);
        if (工作线程->确认结果已接收(q.工作编号,q.任务节点)!=新任务工作操作状态::已完成)
            throw std::logic_error("learning worker acknowledgement failed");
        std::erase_if(活动工作,[&](const auto& y){return y.请求.工作编号==q.工作编号;});
        if (!最近筹办结果.contains(k)) 最近筹办结果.insert(暂存结果.extract(k));
        if (!检查 || !重试) {
            // 独立消费只归属原查找号，W2 不发布材料也不消费候选。
            if (检查) b.独立消费=std::move(最近筹办结果.at(k).独立消费);
            最近筹办结果.at(k)=std::move(b);
        }
        if (反馈) 待反馈任务.insert(暂存.extract(k));
        if (反馈) {
            x.当前=查阶::待反馈;
            x.材料=d;
            if (!交材料 && !交方向 && !交询问 && !定向 && !选择) x.定位={q.学习查找->来源,新学习查找用途::等待复核,d->召回.候选材料节点,q.工作编号};
        } else if (重试) {
            下一工作消费时点=std::chrono::steady_clock::now()+等待时长(配置.资源重试间隔毫秒);
        } else if (重新取材) {
            x.定位.检查票.reset();
            x.当前=查阶::就绪;
            x.检查就绪微秒=新任务工作处理结果::单调微秒();
        } else if (!检查 && a.消费) {
            x.当前=查阶::就绪;
            x.检查就绪微秒=新任务工作处理结果::单调微秒();
            x.材料=d;
            x.定位={q.学习查找->来源,新学习查找用途::检查条件,d->召回.候选材料节点,q.工作编号};
            x.定位.查无子任务与执行=q.学习查找->查无子任务与执行;
            if (d->依据 && d->依据->资格.信息 && d->依据->资格.信息->需求.方向
                && !新学习查找管理::定位方向来源(x.定位,*d->依据->资格.信息,x.定位.来源))
                x.当前=查阶::保留原工作;
        } else if (!检查 && a.重排 && !错误) {
            x.当前=查阶::待核;
            x.定位.用途=新学习查找用途::准派;
            if (d->召回.候选材料节点) x.定位.当前材料=d->召回.候选材料节点;
            新学习查找管理::更新修订(x,*d);
            x.材料.reset();
        } else if (检查 && q.学习查找->查无子任务与执行) {
            // 已交父项重取。保留原任务，不能以同源查无再次提出相同子项。
            x.当前=查阶::保留原工作;
            x.材料=d;
        } else if (待比较) {
            // 组织已独读时，原检查回执留在最近筹办结果。新承接仍须从原查找号重取。
            x.当前=查阶::保留原工作;
            x.材料=前次;
        } else if (q.学习查找->来源.子项) {
            x.当前=查阶::保留原工作;
            x.材料=d;
        } else {
            学习查找.项.erase(k);
            筹办知识基线.erase(k);
        }
        调度待触发=true;
        变化.notify_all();
        l.unlock();
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        try { (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程",L"学习查找已核收",[&]{
            const auto* 筹办项 = r.条件筹办 && r.条件筹办->方法筹办组.size()==1
                ? &r.条件筹办->方法筹办组.front() : nullptr;
            return L"W="+std::to_wstring(q.工作编号)+L" T="+std::to_wstring(k)
                +L" read="+std::to_wstring(int(a.状态))+L" judge="+std::to_wstring(d?int(d->判断):-1)
                +L" count="+std::to_wstring(d?d->闭包.size():0)+L" feedback="+std::to_wstring(反馈)
                +L" prior="+std::to_wstring(q.学习查找->原查找号)
                +L" direction="+std::to_wstring(r.方向许可依据 ? int(r.方向许可依据->状态) : -1)
                +L" choose="+std::to_wstring(r.条件筹办 && r.条件筹办->方法选择状态 ? int(*r.条件筹办->方法选择状态) : -1)
                +L" prepare="+std::to_wstring(r.条件筹办 ? int(r.条件筹办->状态) : -1)
                +L" verified="+std::to_wstring(选择)
                +L" askOrg="+std::to_wstring(组织核收 ? r.执行组织交付->组织->节点.值 : 0)
                +L" askSelected="+std::to_wstring(询问已选)
                +L" askArgs="+std::to_wstring(r.方向选择 ? r.方向选择->参数绑定组.size() : 0)
                +L" askPair="+std::to_wstring(r.方向选择 && r.方向选择->配对节点 ? r.方向选择->配对节点->值 : 0)
                +L" askGuarantee="+std::to_wstring(r.方向选择 && r.方向选择->保证满足目标)
                +L" askCheck="+std::to_wstring(筹办项 && 筹办项->条件结果组.size()==1 ? int(筹办项->条件结果组.front().状态) : -1)
                +L" askGap="+std::to_wstring(筹办项 && !筹办项->条件缺口组.empty() ? int(筹办项->条件缺口组.front().种类) : -1)
                +L" retry="+std::to_wstring(重新取材)
                +L" revised="+std::to_wstring(d && d->依据 && d->依据->新定位)
                +L" F="+std::to_wstring(d && d->条件 && d->条件->材料特征 ? d->条件->材料特征->值 : 0)
                +L" Q="+std::to_wstring(d && d->条件 && d->条件->当前引用 ? d->条件->当前引用->值 : 0)
                +L" pairs="+std::to_wstring(d && d->条件 ? d->条件->配对.size() : 0)
                +L" fromX="+std::to_wstring(q.学习查找->查无子任务与执行 ? q.学习查找->查无子任务与执行->second.值 : 0)
                +L" lookup="+std::to_wstring(d && d->条件 && d->条件->查阅发现 ? int(d->条件->查阅发现->处置) : -1)
                +L" check="+std::to_wstring(d && d->条件 ? int(d->条件->判断) : -1);}); } catch (...) {}
#endif
        // 只记核收现场，不在锁内补读。普通构建也能按同一任务、查找号追到失败位置。
        if (错误 || 检查 || 反馈 || a.消费) try {
            const auto& 指向=*q.学习查找;
            std::wostringstream 文;
            文<<L"T="<<k<<L" D="<<指向.来源.D.值<<L" W="<<q.工作编号
                <<L" prior="<<指向.原查找号<<L" 子项="<<bool(指向.来源.子项)
                <<L" 父="<<(指向.来源.子项 ? 指向.来源.子项->父任务.值 : 0)
                <<L" 词条="<<(d && d->依据 && d->依据->资格.信息 ? d->依据->资格.信息->需求.词条.值 : 0)
                <<L" 反馈="<<反馈<<L" 选择核同="<<选择<<L" 方向许可="<<(r.方向许可依据 ? int(r.方向许可依据->状态) : -1)
                <<L" 工序="<<int(指向.用途)<<L" 工作="<<int(r.状态)
                <<L" 资格="<<(d && d->依据 ? int(d->依据->资格.状态) : -1)
                <<L" 取材="<<(d ? int(d->状态) : -1)<<L" 核收="<<int(a.状态)
                <<L" 判断="<<(d ? int(d->判断) : -1)<<L" 闭包变化="<<已变
                <<L" 条件="<<(d && d->条件 ? int(d->条件->判断) : -1)
                <<L" 交付="<<(r.执行组织交付 ? int(r.执行组织交付->状态) : -1)
                <<L" 选择="<<(r.方向选择 ? int(r.方向选择->状态) : -1)
                <<L" 方法="<<(d && d->条件 ? d->条件->方法.值 : 0)
                <<L" 配对="<<(d && d->条件方法() ? d->条件方法()->条件结果组.size() : 0)
                <<L" 适用="<<(d && d->条件 ? d->条件->配对.size() : 0)
                <<L" 筹办="<<(r.条件筹办 ? int(r.条件筹办->状态) : -1)
                <<L" 方向重取="<<方向重取<<L" 重取="<<重新取材<<L" 已重取="<<(子项复读 || 父项重取);
            if constexpr (调试切片信息<调试切片::TASK_TIMELINE>::开启) {
            if (检查) {
                const auto 差=[](std::int64_t a,std::int64_t b){return a && b>=a ? b-a : -1;};
                const auto 完=新任务工作处理结果::单调微秒();
                文<<L" 核收变化="<<核收前提变化<<L" 就绪起点微秒="<<o.检查就绪时
                  <<L" 调度微秒="<<差(o.检查就绪时,o.检查派发时)
                  <<L" 排队微秒="<<差(o.检查派发时,r.开工时)<<L" 取材微秒="<<差(r.开工时,r.取材时)
                  <<L" 组织微秒="<<差(r.取材时,r.组织时)<<L" 筹办微秒="<<差(r.组织时,r.筹办时)
                  <<L" 方向微秒="<<差(r.筹办时,r.方向时)
                  <<L" 发布微秒="<<差((std::max)({r.开工时,r.取材时,r.组织时,r.筹办时,r.方向时}),r.交回时)
                  <<L" 待收微秒="<<差(r.交回时,开始核收)<<L" 条件核收微秒="<<差(开始核收,条件核收时)
                  <<L" 余核微秒="<<差(条件核收时,完)<<L" 全程微秒="<<差(o.检查就绪时,完);
            }
            }
            (void)记录运行日志(L"任务管理线程",错误 ? L"学习查找失败现场" :
                反馈 ? L"学习查找反馈" : 检查 ? L"学习检查未交付" : L"学习查找已消费",文.str());
        } catch (...) {} // 诊断分配失败不改变原核收和工程停止。
        if (错误) 报告工程停止("学习查找未取得有效材料");
        else if (反馈) 尝试反馈筹办结果(&q);
    }

    void 处理调度扫描结果(const 工作占用& 占用) noexcept {
        try {
            const auto& 返回 = 占用.结果.get();
            if (返回.原请求 != 占用.请求 || !新学习激活管理::匹配(返回)
                || (返回.状态 != 新任务工作处理状态::调度材料已返回
                    && 返回.状态 != 新任务工作处理状态::停止取消)
                || (返回.状态 == 新任务工作处理状态::调度材料已返回 && !返回.调度材料)) {
                报告工程停止("调度扫描工作返回结构不一致");
                return;
            }
            std::map<std::uint64_t, 新任务调度材料项> 新材料;
            std::vector<std::pair<稳定编码,稳定编码>> 交接提示;
            decltype(筹办外设监听) 新监听;
            std::vector<稳定编码> 异常任务;
            const bool 已读取 = 返回.状态 == 新任务工作处理状态::调度材料已返回
                && 返回.调度材料->状态 == 新任务调度读取状态::已读取;
            if (已读取) {
                交接提示.reserve(返回.调度材料->项组.size());
                for (const auto& 项 : 返回.调度材料->项组) {
                    if (!有效(项.定位.任务节点)
                        || !新材料.emplace(项.定位.任务节点.值, 项).second) {
                        报告工程停止("调度扫描返回重复或空任务身份");
                        return;
                    }
                    if (项.状态 == 新任务调度项状态::结构不一致)
                        异常任务.push_back(项.定位.任务节点);
                    else if (const auto 监听 = 读取筹办外设监听(项))
                        新监听.emplace(项.定位.任务节点.值, 筹办外设声明{项.定位.需求节点, *监听});
                }
            }
            std::unique_lock 锁(互斥);
            if (!学习查找.匹配(返回) || (占用.请求.学习查找 && !学习激活.同号(占用.请求,占用.派发代次))) {
                锁.unlock();报告工程停止("学习扫描原工作不符");return;
            }
            if (占用.请求.学习复核 && (!学习激活.同号(占用.请求, 占用.派发代次)
                || (已读取 && !停止 && !返回.学习复核 && !返回.学习回执资源失败))) {
                锁.unlock();
                报告工程停止("学习附项缺少对应的扫描占用或回执");
                return;
            }
            if (零动作失效调度工作.contains(占用.请求.工作编号)) {
                if (工作线程->确认结果已接收(占用.请求.工作编号, {}) != 新任务工作操作状态::已完成) {
                    锁.unlock();
                    报告工程停止("条件失效后的陈旧调度结果无法确认回收");
                    return;
                }
                学习激活.释放(占用.请求);
                零动作失效调度工作.erase(占用.请求.工作编号);
                std::erase_if(活动工作, [&](const auto& 项) { return 项.请求.工作编号 == 占用.请求.工作编号; });
                调度材料.clear(); 已有完整调度材料 = false; 调度待触发 = true;
                变化.notify_all();
                return;
            }
            const bool 诊断变化 = 返回.调度材料
                && (最近调度读取状态 != 返回.调度材料->状态 || 最近调度异常任务 != 异常任务);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
            if (诊断变化) try {
                std::wostringstream 文本;
                文本 << L"读取状态=" << static_cast<int>(返回.调度材料->状态) << L" 项数=" << 返回.调度材料->项组.size()
                     << L" 异常任务=";
                for (const auto t : 异常任务) 文本 << t.值 << L",";
                (void)调试日志<调试切片::PARAM_BINDING>(L"调度扫描", L"结果变化", 文本.str());
            } catch (...) {}
#endif
            auto 新上次 = 上次等待材料;
            auto 新记录 = 等待复核组;
            auto 新占用 = 等待复核占用;
            auto 新失效 = 失效筹办工作;
            auto 新编号 = 下一等待复核编号;
            if (已读取 && !停止) {
                for (auto& [任务值, 声明] : 新监听) {
                    const auto 原 = 筹办外设监听.find(任务值);
                    if (原 != 筹办外设监听.end() && 原->second.需求 == 声明.需求 && 原->second.监听 == 声明.监听)
                        声明.待复核 = 原->second.待复核;
                    else {
                        // 首次登记、关注切换或窗口恢复可读时补查一次，覆盖锁外取材间隙。
                        声明.待复核 = 等待来源.contains(任务值);
                        const auto 裁决 = 最近自我筹办裁决.find(任务值);
                        if (裁决 != 最近自我筹办裁决.end() && 裁决->second.裁决.子需求回执)
                            裁决->second.条件复核待触发 = true;
                    }
                }
                for (const auto& [任务值, 项] : 新材料) {
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                    {
                        const auto 裁决诊 = 最近自我筹办裁决.find(任务值);
                        派发诊断(任务值, L"等待扫描 状态=" << static_cast<int>(项.定位.任务状态) << L" 项=" << static_cast<int>(项.状态)
                            << L" 原因=" << static_cast<int>(项.等待原因) << L" 执行保护=" << 任务有执行保护已加锁(任务值)
                            << L" 复核占用=" << 新占用.contains(任务值)
                            << L" 待反馈=" << 待反馈任务.contains(任务值)
                            << L" 裁决=" << (裁决诊 != 最近自我筹办裁决.end()) << L"/" << (裁决诊 != 最近自我筹办裁决.end() && 裁决诊->second.已完成接收)
                            << L"/" << (裁决诊 != 最近自我筹办裁决.end() && 裁决诊->second.执行工作.has_value())
                            << L" 来源原因=" << (等待来源.contains(任务值) ? static_cast<int>(等待来源.at(任务值).原因) : -1));
                    }
#endif
                    if (项.需求治理 && !项.需求治理->完整目标) {
                        // 信息完善等待由R变化唤醒，不因定时扫描派发普通筹办。
                        新上次.insert_or_assign(任务值, 项);
                        continue;
                    }
                    const auto 状态 = 项.定位.任务状态;
                    if ((状态 != 新任务状态::等待条件 && 状态 != 新任务状态::待检查条件
                            && 状态 != 新任务状态::已建立)
                        || !项.任务 || !项.需求 || !项.定位.完整()
                        || 项.状态 == 新任务调度项状态::结构不一致
                        || 项.状态 == 新任务调度项状态::旧执行待结果
                        || 项.状态 == 新任务调度项状态::仅材料治理
                        || 任务有执行保护已加锁(任务值)
                        || 有服务结算来源待处理已加锁(任务值)
                        || 新占用.contains(任务值)) continue;
                    const auto 裁决 = 最近自我筹办裁决.find(任务值);
                    if (待反馈任务.contains(任务值) || 来源请求等待组.contains(任务值)
                        || (裁决 != 最近自我筹办裁决.end()
                            && (!裁决->second.已完成接收 || 裁决->second.执行工作
                                || 裁决->second.裁决.子需求回执))) continue;
                    // 子需求交接未完成时仍由因果复核推进，不让普通复核先释放父筹办。
                    if (const auto it=因果等待组.find(任务值); it!=因果等待组.end()
                        && !因果等待可随原工作退出已加锁(it->second,项.定位.任务节点,项.定位.需求节点)) continue;
                    const auto 学=学习查找.项.find(任务值);
                    if (学!=学习查找.项.end() && 学->second.定位.问答
                        && 学->second.定位.来源.D==项.任务->需求节点
                        && 学->second.定位.问答->执行==项.任务->最近执行实例节点) continue;
                    // 原问 X→E 已交付，等待 Q 的通知读答。普通执行后复核不能抢先把 T 送回方法召回。
                    const auto 问=等待表达补问答案.find(项.任务->需求节点);
                    if (状态==新任务状态::等待条件 && 问!=等待表达补问答案.end()
                        && 问->second.任务.值==任务值 && 问->second.询问执行
                        && 问->second.询问执行==项.任务->最近执行实例节点) continue;
                    auto 原因 = 项.等待原因;
                    const auto 来源 = 等待来源.find(任务值);
                    if (来源 != 等待来源.end() && 来源->second.任务 == *项.任务)
                        原因 = 来源->second.原因;
                    const auto 词典等待 = 本能执行前等待.find(任务值);
                    if (词典等待 != 本能执行前等待.end()) {
                        if (词典等待->second.定位 == 项.定位)
                            原因 = 新任务等待原因::词典执行前条件未具备;
                        else 本能执行前等待.erase(词典等待);
                    }
                    if (原因 == 新任务等待原因::需核查 || 原因 == 新任务等待原因::未分类
                        || 原因 == 新任务等待原因::无) continue;
                    const auto 上次 = 新上次.find(任务值);
                    bool 需复核 = 等待目标复核.contains(任务值);
                    bool 知识直接重筹 = false, 仅登记依赖 = false;
                    const auto 声明 = 新监听.find(任务值);
                    if (原因 == 新任务等待原因::候选条件未齐 && 声明 != 新监听.end() && 声明->second.待复核)
                        需复核 = true;
                    // 等复合子任务取得材料的父任务：只在子任务状态变化（或登记时）触发，取出即消费。
                    const bool 等复合子任务 = 原因 == 新任务等待原因::需求材料未到
                        && 有复合子任务等待已加锁(任务值);
                    if (等复合子任务) { if (需复核) 等待目标复核.erase(任务值); }
                    else if (原因 == 新任务等待原因::首次关联待许可
                        || 原因 == 新任务等待原因::需求材料未到
                        || 原因 == 新任务等待原因::执行后等待
                        || 原因 == 新任务等待原因::同次执行比较材料不足
                        || 原因 == 新任务等待原因::词典执行前条件未具备)
                        // DEP-READY-WAKE B：已登记依赖等待的任务不再每轮建复核记录，只由依赖就绪
                        // （放入等待目标复核）触发；未登记（首次或登记失效）时照旧复核一次。
                        需复核 = 需复核 || !调度依赖已登记已加锁(任务值, 项.定位);
                    else if (原因 == 新任务等待原因::尚无方法 || 原因 == 新任务等待原因::候选条件未齐) {
                        const bool 空召回 = 原因 == 新任务等待原因::尚无方法;
                        const bool 有基线 = 上次 != 新上次.end();
                        const bool 有变化 = 空召回
                            ? !项.当前候选方法闭包.empty() && (!有基线 || !等待能力知识相同(上次->second, 项))
                            : 有基线 && !等待知识相同(上次->second, 项);
                        // 只对同一已筹办目标放行。权重、命中数和筹办自身的状态迁移不是知识变化。
                        const bool 原等待 = 来源 != 等待来源.end() && 来源->second.任务 == *项.任务
                            && 来源->second.原工作 && !来源->second.原工作->学习查找
                            && 来源->second.原工作->任务节点 == 项.定位.任务节点
                            && !学习查找.项.contains(任务值);
                        if (有变化 && 原等待 && 有基线 && 上次->second.需求
                            && 上次->second.定位.任务节点 == 项.定位.任务节点
                            && 上次->second.定位.需求节点 == 项.定位.需求节点
                            && 上次->second.需求->目标存在节点 == 项.需求->目标存在节点
                            && 上次->second.需求->目标 == 项.需求->目标) {
                            知识直接重筹 = !等待能力知识相同(上次->second, 项)
                                || 上次->second.条件核验 != 项.条件核验;
                        }
                        需复核 = 需复核 || 有变化;
                        仅登记依赖 = 原等待 && !需复核 && !调度依赖已登记已加锁(任务值, 项.定位);
                        需复核 = 需复核 || 仅登记依赖;
                    }
                    新上次.insert_or_assign(任务值, 项);
                    if (!需复核) continue;
                    if (!新编号 || 新编号 == (std::numeric_limits<std::uint64_t>::max)()) {
                        内部错误发生 = true;
                        停止源.request_stop(); 停止 = true;
                        break;
                    }
                    等待复核记录 记录;
                    记录.定位 = {新编号++, 项.定位, 原因};
                    记录.知识直接重筹 = 知识直接重筹;
                    记录.仅登记依赖 = 仅登记依赖;
                    记录.登记代次 = 仅登记依赖 || 知识直接重筹 ? 占用.派发代次 : 就绪代次;
                    // 复核触发取出即消费：复核结论仍为等待时，由依赖等待登记或保底重排决定下次触发。
                    等待目标复核.erase(任务值);
                    if (声明 != 新监听.end()) 声明->second.待复核 = false;
                    撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
                    新记录.emplace(记录.定位.复核编号, 记录);
                    新占用.insert(任务值);
                    const auto 筹办 = 最近筹办结果.find(任务值);
                    if (!仅登记依赖 && 筹办 != 最近筹办结果.end())
                        新失效.insert_or_assign(任务值, 筹办->second.原工作.工作编号);
                }
                for (auto 位置 = 新上次.begin(); 位置 != 新上次.end();) {
                    const auto 当前 = 新材料.find(位置->first);
                    if (当前 == 新材料.end() || !学习筹办安全状态(当前->second.定位.任务状态))
                        位置 = 新上次.erase(位置);
                    else ++位置;
                }
            }
            const auto 确认 = 工作线程->确认结果已接收(占用.请求.工作编号, {});
            if (确认 != 新任务工作操作状态::已完成) {
                内部错误发生 = true;
                停止源.request_stop(); 停止 = true;
                return; // future及容量保留，绝不伪装确认成功。
            }
            if (已读取 && !停止) {
                for (const auto& [任务值, 项] : 新材料) {
                    const auto 状态 = 项.定位.任务状态;
                    const auto 旧 = 调度材料.find(任务值);
                    if ((状态 == 新任务状态::已完成 || 状态 == 新任务状态::已结算
                            || 状态 == 新任务状态::已失败 || 状态 == 新任务状态::已取消
                            || 状态 == 新任务状态::放弃结算) // R108：放弃无R，靠此触发父按零贡献复核
                        && (旧 == 调度材料.end() || 旧->second.定位.任务状态 != 状态))
                        标记贡献复核待触发();
                }
                for (auto 来源 = 来源请求等待组.begin(); 来源 != 来源请求等待组.end();) {
                    const auto 当前 = 新材料.find(来源->first);
                    if (当前 != 新材料.end() && 当前->second.定位.任务状态 == 来源->second.原任务.当前状态
                        && 当前->second.定位.需求节点 == 来源->second.原任务.需求节点) {
                        ++来源;
                        continue;
                    }
                    const auto 任务值 = 来源->first;
                    const auto 依赖 = 依赖等待.find({任务值, 依赖等待种类::调度});
                    if (依赖 != 依赖等待.end() && 依赖->second.来源请求定位 == 来源->second.定位)
                        撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
                    const auto 旧筹办 = 最近筹办结果.find(任务值);
                    if (旧筹办 != 最近筹办结果.end() && 旧筹办->second.原工作 == 来源->second.定位.原工作) {
                        筹办阻塞任务.erase(任务值);
                        const auto 旧等待 = 等待来源.find(任务值);
                        if (旧等待 != 等待来源.end() && 旧等待->second.原工作 == 来源->second.定位.原工作)
                            等待来源.erase(旧等待);
                    }
                    来源 = 来源请求等待组.erase(来源);
                }
                筹办外设监听.swap(新监听);
                调度材料.swap(新材料);
                // 只清理由已接受调度批明确证明撤销或终结的原问等待，缺项不视作取消。
                std::erase_if(等待表达补问答案,[&](const auto& x) {
                    if (!x.second.双栏表达任务 && !x.second.询问执行) return false;
                    const auto i=调度材料.find(x.second.任务.值);
                    if (i==调度材料.end() || i->second.定位.需求节点!=x.first) return false;
                    const auto 状态=i->second.定位.任务状态;
                    if (状态!=新任务状态::已取消 && 状态!=新任务状态::已失败 && 状态!=新任务状态::已结算
                        && 状态!=新任务状态::已完成 && 状态!=新任务状态::放弃结算
                        && 状态!=新任务状态::未执行但目标已满足) return false;
                    筹办阻塞任务.erase(i->first);
                    return true;
                });
                std::erase_if(同事项暂停询问,[&](const auto& x) {
                    const auto i=调度材料.find(x.first);
                    return i==调度材料.end() || i->second.定位.需求节点!=x.second
                        || i->second.定位.任务状态!=新任务状态::待查找方法
                        || !i->second.需求 || i->second.需求->补问答案;
                });
                for (const auto& [值,项]:调度材料) {
                    if (!项.需求 || !项.任务 || !项.需求->复合来源 || 项.需求->补问答案
                        || 项.定位.任务状态!=新任务状态::待查找方法 || !项.定位.完整()
                        || 项.状态==新任务调度项状态::结构不一致 || 项.状态==新任务调度项状态::旧执行待结果
                        || 项.状态==新任务调度项状态::仅材料治理 || 任务有执行保护已加锁(值)
                        || 等待表达补问答案.contains(项.定位.需求节点)) continue;
                    const auto& z=项.需求->目标.引用内容定位;
                    if (z && z->正式内容路径.size()==1) 交接提示.emplace_back(项.定位.任务节点,项.定位.需求节点);
                }
                上次等待材料.swap(新上次);
                等待复核组.swap(新记录);
                等待复核占用.swap(新占用);
                失效筹办工作.swap(新失效);
                下一等待复核编号 = 新编号;
                已有完整调度材料 = true;
                // 不再于每轮扫描后全量触发条件子需求复核：父任务复核由其子任务完成定向触发。
            } else if (!已读取 && 返回.调度材料
                && 返回.调度材料->状态 != 新任务调度读取状态::资源失败) {
                // 结构失败没有完整新视图，冻结旧普通候选；结果回流不受阻。
                调度材料.clear();
                已有完整调度材料 = false;
            }
            std::erase_if(活动工作, [&](const auto& 项) {
                return 项.请求.工作编号 == 占用.请求.工作编号;
            });
            const auto 此刻 = std::chrono::steady_clock::now();
            下一调度时点 = 此刻 + 等待时长(配置.调度复核间隔毫秒);
            最早事件调度时点 = 下一调度时点;
            if (返回.调度材料) {
                最近调度读取状态 = 返回.调度材料->状态;
                最近调度异常任务 = std::move(异常任务);
            }
            if (诊断变化) {
                try {
                    std::wostringstream 文本;
                    文本 << L"调度扫描读取状态=" << static_cast<int>(*最近调度读取状态)
                        << L"；完整视图=" << 已读取 << L"；工作并发上限=" << 新任务工作并发上限
                        << L"；结构异常任务=";
                    for (const auto 任务 : 最近调度异常任务) 文本 << 任务.值 << L",";
                    (void)记录运行日志(L"任务管理线程", L"任务调度扫描", 文本.str());
                } catch (...) {} // 诊断不能改变已ack工作或调度资格。
            }
            const bool 交还学习 = 占用.请求.学习复核 && 已读取
                && 学习激活.仍适用(占用.请求) && 学习任务可复核已加锁(占用.请求.学习复核->T);
            const bool 交还查找=占用.请求.学习查找 && 已读取 && !停止 && 返回.学习查找
                && (占用.请求.学习查找->用途==新学习查找用途::等待复核
                    ? 可核学习等待(占用.请求.学习查找->来源.T.值,学习查找.项.at(占用.请求.学习查找->来源.T.值))
                    : 学习任务可复核已加锁(占用.请求.学习查找->来源.T));
            if (!交还学习 && !交还查找) 学习激活.释放(占用.请求);
            变化.notify_all();
            锁.unlock();
            if (交还查找) 核收学习扫描(占用,返回);
            if (交还学习) {
                const auto 结果 = 新学习激活管理::交还(*任务服务, 返回, 停止源.get_token());
                {
                    std::lock_guard 守卫(互斥);
                    if (配置.启用直属学习查找 && !停止 &&
                        学习查找.激活交回(*占用.请求.学习复核,结果,返回.学习复核.get())) 调度待触发=true;
                    学习激活.核收(占用.请求, 返回.学习复核.get(), 结果);
                }
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
                try {
                    (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程", L"学习扫描已确认", [&] {
                        return L"W=" + std::to_wstring(占用.请求.工作编号)
                            + L" T=" + std::to_wstring(占用.请求.学习复核->T.值)
                            + L" result=" + std::to_wstring(int(结果));
                    });
                } catch (...) {} // 独立诊断。
#endif
                if (结果 == 新学习迁移状态::待核) 报告工程停止("学习激活正式读据或迁移结果待核");
            }
            for (const auto& [T,Q]:交接提示) 恢复主动双栏交接(T,Q);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
            // 只投影已返回材料；不持邮箱/业务锁写日志，不追加领域查询。
            if (返回.调度材料) {
                try {
                    static thread_local std::wstring 上次调度诊断;
                    std::wostringstream 文本;
                    for (const auto& 项 : 返回.调度材料->项组) {
                        文本 << L"任务=" << 项.定位.任务节点.值
                            << L" 需求=" << 项.定位.需求节点.值
                            << L" 任务状态=" << static_cast<int>(项.定位.任务状态)
                            << L" 调度状态=" << static_cast<int>(项.状态)
                            << L" 候选材料=" << (项.定位.候选材料节点 ? 项.定位.候选材料节点->值 : 0)
                            << L" 候选数量=" << (项.候选材料 ? 项.候选材料->候选方法节点组.size() : 0)
                            << L" 执行组织=" << (项.定位.方法执行组织节点 ? 项.定位.方法执行组织节点->值 : 0)
                            << L" 条件核验=" << (项.条件核验 ? static_cast<int>(项.条件核验->状态) : 0)
                            << L" 完整核验=" << (项.条件核验 && 项.条件核验->候选已完整核验)
                            << L"\n";
                    }
                    const auto 本次诊断 = 文本.str();
                    if (本次诊断 != 上次调度诊断) {
                        (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程",
                            L"处理调度扫描结果", 本次诊断);
                        上次调度诊断 = 本次诊断;
                    }
                } catch (...) {} // 独立人读诊断，不改变已确认的工作结果。
            }
#endif
        } catch (const std::bad_alloc&) {
            std::lock_guard 锁(互斥);
            下一工作消费时点 = std::chrono::steady_clock::now() + 等待时长(配置.资源重试间隔毫秒);
        } catch (...) { 报告工程停止("调度扫描结果无法读取"); }
    }

    筹办派发状态 尝试派发调度扫描() noexcept {
        try {
            std::unique_lock 锁(互斥);
            if (停止 || 已完成) return 筹办派发状态::已停止;
            if (服务结算来源排空中) return 筹办派发状态::无可派发任务;
            const auto 当前 = std::chrono::steady_clock::now();
            if (std::any_of(活动工作.begin(), 活动工作.end(), [](const auto& 项) {
                    return 项.请求.种类 == 新任务工作种类::读取任务调度材料;
                }) || (!待派调度工作 && !外设调度待触发 && 当前 < 下一调度时点
                    && (!调度待触发 || 当前 < 最早事件调度时点)))
                return 筹办派发状态::无可派发任务;
            if (活动工作.size() >= 配置.邮箱容量) return 筹办派发状态::资源暂不可用;
            活动工作.reserve(活动工作.size() + 1);
            if (!待派调度工作) {
                if (!下一工作编号 || 下一工作编号 >= 工作编号上界)
                    return 筹办派发状态::内部错误;
                新任务工作请求 请求;
                请求.工作编号 = 下一工作编号++;
                请求.种类 = 新任务工作种类::读取任务调度材料;
                if (学习激活.开放 && !学习激活.在途) {
                    if (配置.启用直属学习查找 && 学习查找.先查) 附入学习查找(请求);
                    if (!请求.学习查找) for (const auto& p : 学习激活.待核) {
                        if (!学习任务可复核已加锁(p.T)) continue;
                        if (配置.启用直属学习查找) {
                            学习查找.预留(p);
                            学习查找.先查=true;
                        }
                        学习激活.附入(请求, p, 就绪代次);
                        break;
                    }
                }
                if (配置.启用直属学习查找 && 学习激活.开放 && !学习激活.在途) 附入学习查找(请求);
                待派调度工作 = 请求;
            }
            工作占用 待接纳{*待派调度工作, {}};
            外设调度待触发 = false;
            调度待触发 = false; // 只消费提交前事件；解锁后新事件不能被覆盖。
            锁.unlock();
            const auto 接收 = 提交普通工作(待接纳.请求);
            锁.lock();
            if (接收.状态 == 新任务工作接收状态::已接收 || 接收.状态 == 新任务工作接收状态::精确重复) {
                待接纳.结果 = 接收.处理结果;
                待派调度工作.reset();
                return 筹办派发状态::已派发;
            }
            调度待触发 = true;
            if (接收.状态 == 新任务工作接收状态::邮箱已满
                || 接收.状态 == 新任务工作接收状态::资源失败
                || 接收.状态 == 新任务工作接收状态::任务已占用) return 筹办派发状态::资源暂不可用;
            return 接收.状态 == 新任务工作接收状态::已停止接收
                ? 筹办派发状态::已停止 : 筹办派发状态::内部错误;
        } catch (const std::bad_alloc&) { return 筹办派发状态::资源暂不可用; }
        catch (...) { return 筹办派发状态::内部错误; }
    }

    // R111：处于“子需求不合法”的任务的重新筹办（v0.3 §5.4第3、4、9项）。来源：
    // 挂起依据新增（含刚进入挂起、部分恢复）；方法知识变化（学习结束）唤醒等方法的任务。
    // R112（5260 §5.5第6项）：无运行期候选缓存（重启后）的挂起任务按“不合法子需求”特征读回：
    // 特征非空则继续挂起、等方法知识变化；特征为空即无挂起依据，重新筹办。写回待查找方法后按既有
    // 路径派发，查找方法工作携带当前排除集。资源失败留待下轮；不按扫描周期轮询。
    void 推进子需求不合法重筹办() noexcept {
        try {
            std::vector<稳定编码> 待重筹办, 待读回;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                if (子需求不合法方法知识变化) {
                    子需求不合法方法知识变化 = false;
                    子需求不合法待重筹办.insert(子需求不合法等方法知识.begin(), 子需求不合法等方法知识.end());
                    子需求不合法等方法知识.clear();
                }
                for (const auto 任务值 : 子需求不合法待重筹办)
                    if (!任务有执行保护已加锁(任务值)) 待重筹办.push_back(稳定编码{任务值});
                for (const auto& [任务值, 项] : 调度材料) {
                    if (项.定位.任务状态 != 新任务状态::子需求不合法
                        || 子需求不合法挂起.contains(任务值)
                        || 子需求不合法已读回.contains(任务值)
                        || 子需求不合法待重筹办.contains(任务值)
                        || 子需求不合法等方法知识.contains(任务值)
                        || 任务有执行保护已加锁(任务值)) continue;
                    待读回.push_back(项.定位.任务节点);
                }
            }
            for (const auto 任务节点 : 待读回) {
                const auto 组 = 任务服务->读取任务不合法子需求(任务节点);
                std::lock_guard 锁(互斥);
                子需求不合法已读回.insert(任务节点.值);
                if (!组) continue; // 任务已不存在：由其当前路径处理。
                if (组->empty()) 待重筹办.push_back(任务节点);
                else 子需求不合法等方法知识.insert(任务节点.值);
            }
            for (const auto 任务节点 : 待重筹办) {
                const auto 写入 = 任务服务->迁移任务状态(任务节点, 新任务状态::待查找方法,
                    {新任务状态迁移原因种类::子需求不合法重新筹办, {}});
                if (写入 == 新任务操作状态::资源失败) continue;
                std::lock_guard 锁(互斥);
                const auto 任务值 = 任务节点.值;
                子需求不合法待重筹办.erase(任务值);
                if (写入 == 新任务操作状态::已修改 || 写入 == 新任务操作状态::无变化) {
                    清除筹办控制记录已加锁(任务值);
                    调度材料.erase(任务值);
                    调度待触发 = true;
                }
                // 任务状态不允许/任务不存在：任务已离开挂起，由其当前路径处理。
            }
        } catch (const std::bad_alloc&) {
            // 未尝试的任务保留在下轮；已写入的迁移由下轮调度材料读回。
        } catch (...) { 报告工程停止("子需求不合法重新筹办内部错误"); }
    }

    void 推进词典等待依赖刷新() noexcept {
        try {
            std::vector<std::uint64_t> 批;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                批.assign(词典待刷新等待依赖.begin(), 词典待刷新等待依赖.end());
            }
            for (const auto 任务值 : 批) {
                const auto 仍有在途交接 = [&]() {
                    if (等待复核占用.contains(任务值) || 任务有执行保护已加锁(任务值)
                        || 待反馈任务.contains(任务值) || 来源请求等待组.contains(任务值)
                        || 有服务结算来源待处理已加锁(任务值)) return true;
                    const auto 裁决 = 最近自我筹办裁决.find(任务值);
                    return 裁决 != 最近自我筹办裁决.end()
                        && (!裁决->second.已完成接收 || 裁决->second.执行工作 || 裁决->second.裁决.子需求回执);
                };
                {
                    std::lock_guard 锁(互斥);
                    if (停止 || 已完成) return;
                    // 已有复核或工作继续收束，保留一次后继刷新。
                    if (仍有在途交接()) continue;
                }
                const auto 材料 = 任务服务->读取任务调度材料(稳定编码{任务值});
                if (材料.状态 == 新任务调度读取状态::资源失败) continue;
                if (材料.状态 == 新任务调度读取状态::任务不存在) {
                    std::lock_guard 锁(互斥);
                    词典待刷新等待依赖.erase(任务值);
                    撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
                    continue;
                }
                if (材料.状态 == 新任务调度读取状态::结构依赖未就绪) {
                    (void)结构依赖未就绪已停止(L"词典等待依赖刷新", static_cast<int>(材料.状态), 任务值);
                    return;
                }
                if (材料.状态 != 新任务调度读取状态::已读取 || 材料.项组.size() != 1)
                    throw std::logic_error("dictionary wait dependency current task unavailable");
                const auto& 项 = 材料.项组.front();
                if (项.状态 == 新任务调度项状态::终结) {
                    std::lock_guard 锁(互斥);
                    词典待刷新等待依赖.erase(任务值);
                    撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
                    continue;
                }
                const auto 状态 = 项.定位.任务状态;
                if (状态 != 新任务状态::等待条件 && 状态 != 新任务状态::待检查条件
                    && 状态 != 新任务状态::已建立) continue;
                if (!项.任务 || !项.需求 || !项.定位.完整()
                    || (项.需求治理 && !项.需求治理->完整目标)
                    || 项.状态 == 新任务调度项状态::结构不一致
                    || 项.状态 == 新任务调度项状态::旧执行待结果
                    || 项.状态 == 新任务调度项状态::仅材料治理) continue;
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                if (仍有在途交接()) continue;
                等待目标复核.insert(任务值);
                撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
                词典待刷新等待依赖.erase(任务值);
                调度待触发 = true;
                变化.notify_all();
            }
        } catch (const std::bad_alloc&) {
            // 尚未消费的定位仍在集合中，下轮从当前任务材料继续。
        } catch (...) { 报告工程停止("词典等待依赖刷新发生工程错误"); }
    }

    void 推进等待复核() noexcept {
        try {
            等待复核记录 记录;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return;
                const auto 位置 = std::find_if(等待复核组.begin(), 等待复核组.end(),
                    [&](const auto& 项) {
                        const auto 任务值 = 项.second.定位.定位.任务节点.值;
                        return !项.second.已终结 && (!项.second.已反馈 || 项.second.决议)
                            && 项.second.可重试时点 <= std::chrono::steady_clock::now()
                            && !任务有执行保护已加锁(任务值);
                    });
                if (位置 == 等待复核组.end()) return;
                记录 = 位置->second;
            }
            const auto 编号 = 记录.定位.复核编号;
            const auto 任务值 = 记录.定位.定位.任务节点.值;
            const auto 终结 = [&](bool 硬错误, [[maybe_unused]] const wchar_t* 出口 = L"", [[maybe_unused]] int 值 = -1) {
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                if (硬错误) try {
                    std::wostringstream 文本;
                    文本 << L"任务=" << 任务值 << L" 出口=" << 出口 << L" 值=" << 值;
                    (void)调试日志<调试切片::PARAM_BINDING>(L"等待复核", L"硬错误入阻塞", 文本.str());
                } catch (...) {}
#endif
#ifdef HY_EGO_DEBUG_LOG_TASK_TIMELINE
            if(硬错误)try{
                (void)记录运行日志(L"任务管理",L"等待复核阻塞",L"T="+std::to_wstring(任务值)+L" 出口="+出口+L" 状态="+std::to_wstring(值));
            }catch(...){}
#endif
                std::lock_guard 锁(互斥);
                if (硬错误) 阻塞任务.insert(任务值);
                等待复核组.at(编号).已终结 = true;
                等待复核占用.erase(任务值);
                const auto 声明 = 筹办外设监听.find(任务值);
                if (!硬错误 && 声明 != 筹办外设监听.end() && 声明->second.待复核
                    && 等待来源.contains(任务值)) 外设调度待触发 = true;
            };
            {
                std::lock_guard 锁(互斥);
                if (任务有执行保护已加锁(任务值)) return;
            }
            if (!记录.决议 && !记录.知识直接重筹 && !记录.仅登记依赖) {
                等待复核接收函数 接收;
                { std::lock_guard 锁(互斥); 接收 = 自我等待反馈接收; }
                const auto 状态 = 接收 ? 接收(记录.定位) : 新任务等待复核反馈接收状态::尚未配置;
                if (状态 == 新任务等待复核反馈接收状态::已接收
                    || 状态 == 新任务等待复核反馈接收状态::精确重复) {
                    std::lock_guard 锁(互斥);
                    等待复核组.at(编号).已反馈 = true;
                } else if (状态 != 新任务等待复核反馈接收状态::资源失败
                    && 状态 != 新任务等待复核反馈接收状态::邮箱已满
                    && 状态 != 新任务等待复核反馈接收状态::尚未启动) 终结(true, L"自我拒收", static_cast<int>(状态));
                return;
            }
            // DEP-READY-WAKE B：复核结论为业务等待时登记调度依赖等待（依赖键见调度等待依赖键已加锁），
            // 由依赖就绪放入等待目标复核；复核期间代次已变则立即再复核一次；取不到依赖键时保底重排复核。
            // 调用者持manager锁。
            const auto 登记调度依赖等待已加锁 = [&]() {
                依赖等待项 项;
                项.键组 = 调度等待依赖键已加锁(任务值, 记录.定位.定位, 记录.定位.原因,
                    记录.决议 ? &记录.决议->附加等待依赖键组 : nullptr);
                std::sort(项.键组.begin(), 项.键组.end());
                项.键组.erase(std::unique(项.键组.begin(), 项.键组.end()), 项.键组.end());
                // W0 取材期间可能已经发生下一次变化。只补取一次当前材料，不把代次变化当成有效知识。
                if (记录.仅登记依赖 && 记录.登记代次 != 就绪代次) {
                    调度待触发 = true;
                    return;
                }
                项.登记代次 = 记录.登记代次;
                项.调度定位 = 记录.定位.定位;
                if (登记依赖等待已加锁(任务值, 依赖等待种类::调度, std::move(项)) != 依赖登记结果::已登记) {
                    等待目标复核.insert(任务值);
                    调度待触发 = true;
                }
            };
            if (记录.仅登记依赖) {
                { std::lock_guard 锁(互斥); 登记调度依赖等待已加锁(); }
                终结(false);
                return;
            }
            if (!记录.知识直接重筹 && 记录.决议->状态 != 新自我等待复核状态::允许重新筹办) {
                if (记录.决议->状态 == 新自我等待复核状态::等待材料
                    || 记录.决议->状态 == 新自我等待复核状态::当前已满足
                    || 记录.决议->状态 == 新自我等待复核状态::需求非活动
                    || 记录.决议->状态 == 新自我等待复核状态::等待同次执行比较) {
                    std::lock_guard 锁(互斥);
                    // 等复合子任务的父任务不自动再排复核，等子任务状态变化的触发。
                    if (!(记录.定位.原因 == 新任务等待原因::需求材料未到 && 有复合子任务等待已加锁(任务值))) {
                        // 需求非活动等的是需求活动状态（非世界状态），不属依赖键可描述的业务材料，保持原重排。
                        if (记录.决议->状态 == 新自我等待复核状态::需求非活动) 等待目标复核.insert(任务值);
                        else 登记调度依赖等待已加锁();
                    }
                }
                终结(记录.决议->状态 == 新自我等待复核状态::需核查, L"自我决议需核查", static_cast<int>(记录.决议->状态));
                return;
            }
            if (记录.知识直接重筹) {
                // 业务目标、许可或满足状态变了仍由原治理办理，单纯知识变化不再增设审批。
                治理分段计时::记(L"进入等待资格复核",任务值);
                const auto 资格 = 任务服务->复核任务筹办资格(记录.定位.定位.任务节点);
                治理分段计时::记(L"等待筹办资格复核",任务值);
                using Q = 新需求筹办资格状态;
                if (资格.状态 == Q::资源失败) return;
                if (资格.状态 == Q::结构依赖未就绪) {
                    (void)结构依赖未就绪已停止(L"知识变化复核任务筹办资格", static_cast<int>(资格.状态), 任务值);
                    return;
                }
                if (资格.状态 == Q::结构不一致 || 资格.状态 == Q::目标定义不合法) {
                    终结(true, L"知识变化复核任务筹办资格", static_cast<int>(资格.状态));
                    return;
                }
                std::lock_guard 锁(互斥);
                const auto 基 = 上次等待材料.find(任务值);
                if (资格.状态 != Q::允许筹办 || !资格.需求 || 基 == 上次等待材料.end()
                    || !基->second.需求 || 基->second.定位 != 记录.定位.定位
                    || 资格.需求->节点 != 记录.定位.定位.需求节点
                    || 资格.需求->目标存在节点 != 基->second.需求->目标存在节点
                    || 资格.需求->目标 != 基->second.需求->目标) {
                    等待复核组.at(编号).知识直接重筹 = false;
                    return;
                }
            }
            { std::lock_guard 锁(互斥); 等待复核组.at(编号).准备已尝试 = true; }
            治理分段计时::记(L"准备等待重筹",任务值);
            const auto 准备 = 任务服务->准备等待任务重新筹办(记录.定位.定位);
            治理分段计时::记(L"完成等待重筹",任务值);
            治理分段计时::记(L"重筹返回状态",static_cast<std::uint64_t>(准备));
            if (准备 == 新任务操作状态::结构依赖未就绪) {
                (void)结构依赖未就绪已停止(L"准备等待任务重新筹办", static_cast<int>(准备), 任务值);
                return;
            }
            if (准备 == 新任务操作状态::资源失败) return;
            // 预期已变化只表示读取期间材料并发变化（定位变化另返回任务状态不允许），退避后按同一决议重试。
            if (准备 == 新任务操作状态::预期已变化) {
                std::lock_guard 锁(互斥);
                等待复核组.at(编号).可重试时点 = std::chrono::steady_clock::now()
                    + 等待时长(配置.资源重试间隔毫秒);
                return;
            }
            // 状态材料不足属业务等待（2026-11-11用户裁决）：登记依赖等待，不作硬错误阻塞。
            // 任务状态不允许含“资格等待普通材料”：同样登记；任务已离开原定位时登记因定位核对自然失效。
            if (准备 == 新任务操作状态::状态材料不足 || 准备 == 新任务操作状态::任务状态不允许) {
                { std::lock_guard 锁(互斥); 登记调度依赖等待已加锁(); }
                终结(false);
                return;
            }
            if (准备 != 新任务操作状态::已修改 && 准备 != 新任务操作状态::无变化) {
                终结(准备 != 新任务操作状态::任务不存在,
                    L"准备等待任务重新筹办", static_cast<int>(准备));
                return;
            }
            std::uint64_t 退出因果工作{};
            {
                std::lock_guard 锁(互斥);
                // 普通复核也能使等待任务重新筹办。与旧筹办一并退出同一工作登记的等待边和监听。
                const auto 等=因果等待组.find(任务值);
                if (等!=因果等待组.end()) {
                    if (!因果等待可随原工作退出已加锁(等->second,记录.定位.定位.任务节点,记录.定位.定位.需求节点))
                        throw std::logic_error("causal wait changed during preparation review");
                    退出因果工作=等->second.定位.原工作.工作编号;
                    撤销依赖等待已加锁(任务值,依赖等待种类::因果);
                    因果等待组.erase(等);
                }
                撤销依赖等待已加锁(任务值, 依赖等待种类::调度);
                最近筹办结果.erase(任务值);
                待反馈任务.erase(任务值);
                最近自我筹办裁决.erase(任务值);
                筹办阻塞任务.erase(任务值);
                等待来源.erase(任务值);
                const auto 词典等待 = 本能执行前等待.find(任务值);
                if (词典等待 != 本能执行前等待.end() && 词典等待->second.定位 == 记录.定位.定位)
                    本能执行前等待.erase(词典等待);
                上次等待材料.erase(任务值);
                等待目标复核.erase(任务值);
                筹办延后重入.erase(任务值);
                调度待触发 = true;
            }
            终结(false);
            if (退出因果工作) (void)记录运行日志(L"任务管理",L"普通重筹退出同工因果等待",
                L"T="+std::to_wstring(任务值)+L" work="+std::to_wstring(退出因果工作));
        } catch (const std::bad_alloc&) {
            // 原定位和已经接受的决定保留，重试不得签新动作。
        } catch (...) { 报告工程停止("等待复核交接内部错误"); }
    }

    筹办派发状态 尝试派发执行工作(std::optional<std::uint64_t> 学习代次) noexcept {
        try {
            工作占用 待接纳;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return 筹办派发状态::已停止;
                if (!已有完整调度材料) return 筹办派发状态::无可派发任务;
                活动工作.reserve(活动工作.size() + 1);
                for (const auto& [任务值, 记录] : 最近自我筹办裁决) {
                    if (记录.裁决.定位.原工作.学习查找.has_value() != 学习代次.has_value()) continue;
                    if (!记录.已完成接收 || 记录.执行工作已派发 || !记录.执行工作
                        || 任务有执行保护已加锁(任务值)
                        || 复核占用或旧筹办已失效已加锁(记录.裁决.定位)) continue;
                    if (记录.执行工作->种类 != 新任务工作种类::执行本能动作)
                        return 筹办派发状态::内部错误;
                    const auto 上次 = 最近执行结果.find(任务值);
                    if (上次 != 最近执行结果.end() && 上次->second.工作结果
                        && 上次->second.工作结果->本能执行) {
                        const auto& 回执 = *上次->second.工作结果->本能执行;
                        if (回执.状态 == 新任务治理本能执行状态::转换已停用
                            && 记录.执行工作->本能执行请求 == 回执.原请求) continue;
                    }
                    待接纳.请求 = *记录.执行工作;
                    break;
                }
            }
            if (!待接纳.请求.工作编号) return 筹办派发状态::无可派发任务;
            const auto 接收 = 提交普通工作(待接纳.请求, 学习代次);
            if (接收.状态 == 新任务工作接收状态::已接收
                || 接收.状态 == 新任务工作接收状态::精确重复) {
                std::lock_guard 锁(互斥);
                待接纳.结果 = 接收.处理结果;
                const auto& 请求 = 待接纳.请求;
                调度材料.erase(请求.任务节点.值);
                const auto 位置 = 最近自我筹办裁决.find(请求.任务节点.值);
                if (位置 == 最近自我筹办裁决.end()
                    || !位置->second.执行工作 || *位置->second.执行工作 != 请求)
                    return 筹办派发状态::内部错误;
                位置->second.执行工作已派发 = true;
                最近执行结果.erase(请求.任务节点.值);
                变化.notify_all();
                return 筹办派发状态::已派发;
            }
            if (接收.状态 == 新任务工作接收状态::邮箱已满
                || 接收.状态 == 新任务工作接收状态::任务已占用
                || 接收.状态 == 新任务工作接收状态::资源失败)
                return 筹办派发状态::资源暂不可用;
            return 接收.状态 == 新任务工作接收状态::已停止接收
                ? 筹办派发状态::已停止 : 筹办派发状态::内部错误;
        } catch (const std::bad_alloc&) { return 筹办派发状态::资源暂不可用; }
        catch (...) { return 筹办派发状态::内部错误; }
    }

    // 诊断：记录尝试派发筹办工作的出口行（与上次不同才写）。
    static 筹办派发状态 派发出口诊断([[maybe_unused]] int 行, 筹办派发状态 状态) noexcept {
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
        try {
            static int 上次行 = 0; static int 上次态 = -1;
            if (true) {
                上次行 = 行; 上次态 = static_cast<int>(状态);
                (void)调试日志<调试切片::PARAM_BINDING>(L"筹办派发", L"出口",
                    L"行=" + std::to_wstring(行) + L" 状态=" + std::to_wstring(上次态));
            }
        } catch (...) {}
#endif
        return 状态;
    }

    筹办派发状态 尝试派发筹办工作(std::optional<std::uint64_t> 学习代次) noexcept {
        auto& 待派筹办工作 = 各层待派筹办[学习代次.has_value()];
        auto& 上次筹办派发任务 = 各层轮转起点[学习代次.has_value()];
        try {
            std::vector<新任务调度定位> 就绪;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成) return 派发出口诊断(__LINE__, 筹办派发状态::已停止);
                if (!已有完整调度材料) return 派发出口诊断(__LINE__, 筹办派发状态::无可派发任务);
                if (活动工作.size() >= 配置.邮箱容量) return 派发出口诊断(__LINE__, 筹办派发状态::资源暂不可用);
                活动工作.reserve(活动工作.size() + 1);
                if (学习代次) {
                    if (配置.启用直属学习查找) 学习查找.加入轮转(就绪);
                } else {
                    for (const auto& [任务值, 项] : 调度材料) {
                        if (项.状态 != 新任务调度项状态::普通可筹办) continue;
                        if (!项.需求 || 项.需求->节点 != 项.定位.需求节点 || 学习查找.项.contains(任务值))
                            return 筹办派发状态::内部错误;
                        就绪.push_back(项.定位);
                    }
                }
            // E 与 D 两种正式来源只在取得定位时不同，工作号、轮转及候选消费共用。
            for (const auto& x:待推进表达任务)
                if (x.筹办 && x.学习来源==学习代次.has_value() && !待反馈任务.contains(x.任务.值))
                    就绪.push_back(x.筹办->定位);
            std::ranges::sort(就绪,{},[](const auto& x){ return x.任务节点.值; });
                // 轮转公平：每个扫描周期通常只派出一项筹办工作，固定按编号从小到大会让排在后面的任务
                // 被反复循环的前序任务饿死；从上次派出任务之后的编号开始，回绕到开头。
                const auto 起点 = std::find_if(就绪.begin(), 就绪.end(), [&](const auto& 定) {
                    return 定.任务节点.值 > 上次筹办派发任务; });
                std::rotate(就绪.begin(), 起点, 就绪.end());
            }
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
            try {
                std::wostringstream 文; 文 << L"就绪=";
                for (const auto& 定 : 就绪) 文 << 定.任务节点.值 << L"/" << static_cast<int>(定.任务状态) << L",";
                static std::wstring 上次就绪;
                if (!就绪.empty()) { 上次就绪 = 文.str();
                    (void)调试日志<调试切片::PARAM_BINDING>(L"筹办派发", L"就绪", 文.str()); }
            } catch (...) {}
#endif
            const auto 复核筹办准备=[&](稳定编码 T,const std::optional<新学习查找定位>& p,
                std::uint64_t 重入号=0) -> 新任务需求准备结果 {
                if (!p) return 任务服务->复核任务需求准备(T);
                using S=新任务需求准备状态;
                using J=新学习查找判断;
                // 只核调度轮已交回的不可变身份。工作取材及正式采用仍各自核当前保护。
                std::lock_guard 锁(互斥);
                const auto i=学习查找.项.find(T.值);
                const auto& k=p->来源;
                const 新任务需求准备结果 退{S::来源前提已变化,T,k.D};
                if (T!=k.T || i==学习查找.项.end()) return 退;
                const auto& x=i->second;
                const auto& r=x.材料;
                if (x.定位!=*p || !r || !r->依据 || !r->依据->资格.信息
                    || r->状态!=新学习激活读取状态::已读取 || !r->工作号
                    || (重入号 ? x.当前!=查阶::查找中 || x.工作号!=重入号 : x.当前!=查阶::就绪)) return 退;
                const auto& a=*r->依据->资格.信息;
                if (!a.需求.活动 || a.任务!=T || a.虚拟存在!=k.Vt || a.需求.需求!=k.D
                    || a.实例号!=k.实例号 || a.需求.记录!=k.记录 || a.需求.子项!=k.子项
                    || a.记录修订<k.修订 || a.当前材料!=p->当前材料) return 退;
                if (p->用途==新学习查找用途::检查条件) {
                    if (r->判断!=J::已发表 || r->工作号!=p->原查找号 || r->定位.来源!=k
                        || !r->当前 || r->当前->节点!=p->当前材料 || r->当前->候选方法节点组.empty()) return 退;
                } else if (p->用途!=新学习查找用途::实际查找 || (r->判断!=J::可查 && r->判断!=J::知识已变化))
                    return 退;
                return {S::可筹办,T,k.D};
            };
            for (const auto 工作种类 : {
                    新任务工作种类::检查条件,
                    新任务工作种类::查找方法}) {
                // 资源失败沿原工作号重入，不伪造新的筹办尝试或丢掉已形成材料。
                std::optional<工作占用> 重试;
                {
                    std::lock_guard 锁(互斥);
                    const auto 当前时点 = std::chrono::steady_clock::now();
                    if (当前时点 >= 下一工作消费时点) {
                        for (const auto& [任务值, 请求] : 筹办延后重入) {
                            if (请求.学习查找.has_value() != 学习代次.has_value()) continue;
                            if (请求.种类 != 工作种类 || 任务有执行保护已加锁(任务值)
                                || 有服务结算来源待处理已加锁(任务值)
                                || 等待复核占用.contains(任务值)) continue;
                            重试 = 工作占用{请求, {}};
                            break;
                        }
                    }
                }
                if (重试) {
                    const auto 信息准备=复核筹办准备(重试->请求.任务节点,重试->请求.学习查找,重试->请求.工作编号);
                    if(信息准备.状态==新任务需求准备状态::来源前提已变化
                        ||信息准备.状态==新任务需求准备状态::资源延后) {
                        std::lock_guard lock(互斥);
                        下一工作消费时点=std::chrono::steady_clock::now()+等待时长(配置.资源重试间隔毫秒);
                        return 派发出口诊断(__LINE__, 筹办派发状态::资源暂不可用);
                    }
                    if (信息准备.状态 == 新任务需求准备状态::待完善
                        || 信息准备.状态 == 新任务需求准备状态::工程故障) {
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                        try {
                            std::wostringstream 文本;
                            文本 << L"任务=" << 重试->请求.任务节点.值 << L" 需求准备=" << static_cast<int>(信息准备.状态);
                            (void)调试日志<调试切片::PARAM_BINDING>(L"筹办派发", L"需求准备未就绪", 文本.str());
                        } catch (...) {}
#endif
                        continue;
                    }
                    if (信息准备.状态 != 新任务需求准备状态::可筹办)
                        throw std::logic_error("planning retry demand readiness unreadable");
                    const auto 接收 = 提交普通工作(重试->请求, 学习代次);
                    派发诊断(重试->请求.任务节点.值, L"重入提交种类=" << static_cast<int>(重试->请求.种类) << L" 接收=" << static_cast<int>(接收.状态));
                    std::lock_guard 锁(互斥);
                    if (接收.状态 == 新任务工作接收状态::已接收 || 接收.状态 == 新任务工作接收状态::精确重复) {
                        const auto 任务值 = 重试->请求.任务节点.值;
                        重试->结果 = 接收.处理结果;
                        上次筹办派发任务 = 任务值;
                        筹办延后重入.erase(任务值);
                        调度材料.erase(任务值);
                        return 派发出口诊断(__LINE__, 筹办派发状态::已派发);
                    }
                    if (接收.状态 == 新任务工作接收状态::资源失败
                        || 接收.状态 == 新任务工作接收状态::邮箱已满
                        || 接收.状态 == 新任务工作接收状态::任务已占用) return 派发出口诊断(__LINE__, 筹办派发状态::资源暂不可用);
                    return 接收.状态 == 新任务工作接收状态::已停止接收
                        ? 筹办派发状态::已停止 : 筹办派发状态::内部错误;
                }
                for (const auto& 定位 : 就绪) {
                    const auto 任务节点 = 定位.任务节点;
                    std::optional<新学习查找定位> 学习项;
                    if (工作种类 == 新任务工作种类::检查条件
                        ? 定位.任务状态 != 新任务状态::待检查条件
                        : (定位.任务状态 != 新任务状态::已建立 && 定位.任务状态 != 新任务状态::待查找方法)) continue;
                    {
                        std::lock_guard 锁(互斥);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                        try {
                            const int 原因 = 贡献占用任务已加锁(任务节点.值) ? 1 : 阻塞任务.contains(任务节点.值) ? 2
                                : 有服务结算来源待处理已加锁(任务节点.值) ? 3 : 筹办阻塞任务.contains(任务节点.值) ? 4
                                : 等待复核占用.contains(任务节点.值) ? 6
                                : 筹办延后重入.contains(任务节点.值) ? 7
                                : std::any_of(活动工作.begin(), 活动工作.end(), [&](const auto& 占用) {
                                    return 占用.请求.任务节点 == 任务节点; }) ? 8 : 0;
                            static std::map<std::uint64_t, int> 上次原因;
                            const auto 键 = 任务节点.值 * 16 + static_cast<std::uint64_t>(工作种类);
                            const auto 旧 = 上次原因.find(键);
                            if (旧 == 上次原因.end() || 旧->second != 原因) {
                                上次原因[键] = 原因;
                                std::wostringstream 文本;
                                文本 << L"任务=" << 任务节点.值 << L" 种类=" << static_cast<int>(工作种类) << L" 跳过原因=" << 原因;
                                (void)调试日志<调试切片::PARAM_BINDING>(L"筹办派发", L"过滤", 文本.str());
                            }
                        } catch (...) {}
#endif
                        if (停止 || 已完成 || 贡献占用任务已加锁(任务节点.值) || 阻塞任务.contains(任务节点.值)
                            || 有服务结算来源待处理已加锁(任务节点.值)
                            || 筹办阻塞任务.contains(任务节点.值)
                            || (同事项暂停询问.contains(任务节点.值) && 同事项暂停询问.at(任务节点.值)==定位.需求节点)
                            || 等待复核占用.contains(任务节点.值)
                            || 筹办延后重入.contains(任务节点.值)
                            || std::any_of(活动工作.begin(), 活动工作.end(),
                                [&](const auto& 占用) {
                                    return 占用.请求.任务节点 == 任务节点;
                                })) continue;
                    }
                    if (配置.启用直属学习查找) {
                        std::lock_guard lock(互斥);
                        const auto i=学习查找.项.find(任务节点.值);
                        if (i!=学习查找.项.end()) {
                            if (i->second.当前!=查阶::就绪 || i->second.定位.来源.D!=定位.需求节点
                                || !学习任务可复核已加锁(任务节点) || !筹办排除集已加锁(任务节点.值).空()) continue;
                            学习项=i->second.定位;
                        }
                    }
            if (学习项.has_value()!=学习代次.has_value()) {
                std::lock_guard 锁(互斥);
                if (!学习代次 || !std::ranges::any_of(待推进表达任务,[&](const auto& x){
                    return x.学习来源 && x.筹办 && x.筹办->定位==定位;
                })) continue;
            }
                    调试内部::筹办计时 分段耗时(L"复核筹办准备", 任务节点.值);
                    const auto 信息准备=复核筹办准备(任务节点,学习项);
                    分段耗时.记(L"准备复核返回");
                    派发诊断(任务节点.值, L"需求准备=" << static_cast<int>(信息准备.状态) << L" 种类=" << static_cast<int>(工作种类));
                    if(信息准备.状态==新任务需求准备状态::来源前提已变化
                        ||信息准备.状态==新任务需求准备状态::资源延后) {
                        std::lock_guard lock(互斥);
                        下一工作消费时点=std::chrono::steady_clock::now()+等待时长(配置.资源重试间隔毫秒);
                        return 派发出口诊断(__LINE__, 筹办派发状态::资源暂不可用);
                    }
                    if (信息准备.状态 == 新任务需求准备状态::待完善
                        || 信息准备.状态 == 新任务需求准备状态::工程故障) {
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                        try {
                            std::wostringstream 文本;
                            文本 << L"任务=" << 任务节点.值 << L" 需求准备=" << static_cast<int>(信息准备.状态);
                            (void)调试日志<调试切片::PARAM_BINDING>(L"筹办派发", L"需求准备未就绪", 文本.str());
                        } catch (...) {}
#endif
                        continue;
                    }
                    if (信息准备.状态 != 新任务需求准备状态::可筹办)
                        throw std::logic_error("planning demand readiness unreadable");
                    if (工作种类 == 新任务工作种类::查找方法) {
                        const auto 准备 = 任务服务->准备任务查找方法(任务节点);
                        if (准备 != 新任务操作状态::已修改
                            && 准备 != 新任务操作状态::无变化) {
                            派发诊断(任务节点.值, L"查找准备=" << static_cast<int>(准备));
                            if (准备 != 新任务操作状态::任务状态不允许
                                && 准备 != 新任务操作状态::资源失败) {
                                std::lock_guard 锁(互斥);
                                筹办阻塞任务.insert(任务节点.值);
                            }
                            continue;
                        }
                    }

                    工作占用 待接纳;
                    新任务工作请求 请求;
                    {
                        std::lock_guard 锁(互斥);
                        if (停止 || 已完成) return 派发出口诊断(__LINE__, 筹办派发状态::已停止);
                        if (有服务结算来源待处理已加锁(任务节点.值)) continue;
                        if (!下一工作编号 || 下一工作编号 >= 工作编号上界) {
                            阻塞任务.insert(任务节点.值);
                            return 派发出口诊断(__LINE__, 筹办派发状态::内部错误);
                        }
                        if (活动工作.size() >= 配置.邮箱容量) return 派发出口诊断(__LINE__, 筹办派发状态::资源暂不可用);
                        if (待派筹办工作 && (待派筹办工作->任务节点 != 任务节点
                            || 待派筹办工作->种类 != 工作种类)) {
                            // 原未接纳请求所属任务已离开就绪集合，不能堵住其它T。
                            const auto 旧 = std::find_if(就绪.begin(), 就绪.end(), [&](const auto& 项) {
                                return 项.任务节点 == 待派筹办工作->任务节点;
                            });
                            if (旧 != 就绪.end() && !等待复核占用.contains(旧->任务节点.值)
                                && !有服务结算来源待处理已加锁(旧->任务节点.值)
                                && !筹办阻塞任务.contains(旧->任务节点.值)
                                && (!同事项暂停询问.contains(旧->任务节点.值) || 同事项暂停询问.at(旧->任务节点.值)!=旧->需求节点)
                                && !阻塞任务.contains(旧->任务节点.值)) {
                                派发诊断(任务节点.值, L"让位待派=" << 待派筹办工作->任务节点.值 << L" 种类=" << static_cast<int>(工作种类));
                                continue;
                            }
                            待派筹办工作.reset();
                        }
                        if (!待派筹办工作) {
                            请求.工作编号 = 下一工作编号++;
                            请求.种类 = 工作种类;
                            请求.任务节点 = 任务节点;
                            if (学习项 && 学习项->来源.子项 && 学习项->用途==新学习查找用途::检查条件) {
                                auto& x=学习查找.项.at(任务节点.值);
                                if (x.定位!=*学习项 || x.当前!=查阶::就绪 || !x.材料) continue;
                                学习项->检查票=std::shared_ptr<const 新学习材料检查票>(
                                    new 新学习材料检查票(请求.工作编号,x.材料));
                                x.定位.检查票=学习项->检查票;
                            }
                            if (学习项 && !学习项->来源.子项 && 学习项->用途==新学习查找用途::检查条件) {
                                const auto& x=学习查找.项.at(任务节点.值);
                                if (x.定位!=*学习项 || x.当前!=查阶::就绪 || !x.材料) continue;
                                if (x.材料->依据 && x.材料->依据->资格.信息 && !x.材料->依据->资格.信息->需求.子项)
                                    请求.方向组织票=std::shared_ptr<const 新方向组织票>(
                                        new 新方向组织票(请求.工作编号,x.材料));
                            }
                            请求.学习查找=学习项;
                            请求.筹办排除 = 筹办排除集已加锁(任务节点.值); // R111
                            待派筹办工作 = 请求;
                        } else 请求 = *待派筹办工作;
                        待接纳.请求 = 请求;
                    }
            分段耗时.记(L"提交普通工作前");
            const auto 派发微秒=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
                    const auto 接收 = 提交普通工作(请求, 学习代次);
                    分段耗时.记(L"提交普通工作后");
                    派发诊断(任务节点.值, L"提交种类=" << static_cast<int>(工作种类) << L" 接收=" << static_cast<int>(接收.状态));
                    if (接收.状态 == 新任务工作接收状态::已接收
                        || 接收.状态 == 新任务工作接收状态::精确重复) {
                        std::lock_guard 锁(互斥);
                        待接纳.结果 = 接收.处理结果;
                        待派筹办工作.reset();
                        if (请求.学习查找) {
                            auto& x=学习查找.项.at(任务节点.值);
                            x.当前=查阶::查找中;x.工作号=请求.工作编号;
                        }
                        调度材料.erase(任务节点.值);
                for (auto& x:待推进表达任务) if (x.任务==任务节点) {
                    x.派发微秒=派发微秒;
                    x.筹办.reset();
                }
                        等待来源.erase(任务节点.值);
                        上次等待材料.erase(任务节点.值);
                        if (!学习项 || 学习项->用途!=新学习查找用途::检查条件)
                            最近筹办结果.erase(任务节点.值);
                        待反馈任务.erase(任务节点.值);
                        待结果反馈任务.erase(任务节点.值);
                        最近自我筹办裁决.erase(任务节点.值);
                        变化.notify_all();
                        上次筹办派发任务 = 任务节点.值;
                        派发诊断(任务节点.值, L"已派发种类=" << static_cast<int>(工作种类) << L" 号=" << 请求.工作编号);
                        return 派发出口诊断(__LINE__, 筹办派发状态::已派发);
                    }
                    if (接收.状态 != 新任务工作接收状态::邮箱已满
                        && 接收.状态 != 新任务工作接收状态::任务已占用
                        && 接收.状态 != 新任务工作接收状态::资源失败) {
                        std::lock_guard 锁(互斥);
                        待派筹办工作.reset();
                        if (接收.状态 == 新任务工作接收状态::已停止接收)
                            阻塞任务.insert(任务节点.值);
                        else 筹办阻塞任务.insert(任务节点.值);
                    }
                    if (接收.状态 == 新任务工作接收状态::已停止接收) {
                        return 派发出口诊断(__LINE__, 筹办派发状态::已停止);
                    }
                    if (接收.状态 == 新任务工作接收状态::邮箱已满
                        || 接收.状态 == 新任务工作接收状态::任务已占用
                        || 接收.状态 == 新任务工作接收状态::资源失败) {
                        return 派发出口诊断(__LINE__, 筹办派发状态::资源暂不可用);
                    }
                }
            }
            return 派发出口诊断(__LINE__, 筹办派发状态::无可派发任务);
        } catch (const std::bad_alloc&) {
            return 派发出口诊断(__LINE__, 筹办派发状态::资源暂不可用);
        } catch (const std::exception& e) {
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"尝试派发筹办工作",L"筹办工作派发失败",e.what());
        } catch (...) {
            return 派发出口诊断(__LINE__, 筹办派发状态::内部错误);
        }
    }

    void 处理已完成结果检测(const 工作占用& 占用) noexcept {
        try {
            const auto& 返回 = 占用.结果.get();
            if (返回.原请求 != 占用.请求 || !占用.请求.本能结果检测请求)
                throw std::logic_error("result detection reply identity mismatch");
            const auto 定位 = *占用.请求.本能结果检测请求;
            const auto t = 定位.任务节点.值;
            const bool 取消 = 返回.状态 == 新任务工作处理状态::停止取消;
            新任务执行处理结果 处理;
            处理.原工作 = 占用.请求;
            if (!取消) {
                if (返回.状态 != 新任务工作处理状态::本能结果检测已返回
                    || !返回.本能结果检测 || 返回.本能结果检测->原请求 != 定位
                    || 返回.本能执行 || 返回.本能结果获取 || 返回.条件子需求提议)
                    throw std::logic_error("result detection reply shape mismatch");
                const auto& 检测 = *返回.本能结果检测;
                const auto& 回读 = 检测.正式读回;
                switch (检测.状态) {
                case 新任务结果检测状态::等待结果材料:
                    if (回读.状态 != 新任务治理执行读回状态::已读回等待观察
                        && 回读.状态 != 新任务治理执行读回状态::已读回等待评估)
                        throw std::logic_error("waiting reply has no pending execution");
                    break;
                case 新任务结果检测状态::已完成影响评估:
                    if (回读.状态 != 新任务治理执行读回状态::已读回影响评估 || !回读.影响评估)
                        throw std::logic_error("completed detection has no assessment");
                    break;
                case 新任务结果检测状态::定位已变化:
                    if (回读.状态 != 新任务治理执行读回状态::执行不在当前位)
                        throw std::logic_error("stale detection readback mismatch");
                    break;
                case 新任务结果检测状态::正式记录不存在:
                    if (回读.状态 != 新任务治理执行读回状态::任务或执行不存在)
                        throw std::logic_error("missing detection readback mismatch");
                    break;
                default: throw std::logic_error("unknown detection status");
                }
                if (检测.状态 == 新任务结果检测状态::等待结果材料
                    || 检测.状态 == 新任务结果检测状态::已完成影响评估) {
                    if (!回读.任务 || !回读.执行
                        || 回读.任务->节点 != 定位.任务节点
                        || 回读.任务->最近执行实例节点 != 定位.执行实例节点
                        || 回读.执行->节点 != 定位.执行实例节点
                        || 回读.执行->任务节点 != 定位.任务节点)
                        throw std::logic_error("detection material belongs to another execution");
                }
                处理.工作结果 = 返回;
                处理.独立读回 = 任务服务->读回任务执行(定位.任务节点, 定位.执行实例节点);
                switch (处理.独立读回->状态) {
                case 新任务治理执行读回状态::已读回等待观察:
                case 新任务治理执行读回状态::已读回等待评估:
                    处理.状态 = 新任务执行处理状态::动作已发出等待结果;
                    break;
                case 新任务治理执行读回状态::已读回影响评估:
                    if (!处理.独立读回->影响评估)
                        throw std::logic_error("independent assessment missing");
                    处理.状态 = 新任务执行处理状态::已完成影响评估;
                    break;
                case 新任务治理执行读回状态::执行不在当前位:
                case 新任务治理执行读回状态::任务或执行不存在:
                    处理.状态 = 新任务执行处理状态::任务状态已变化;
                    break;
                default: throw std::logic_error("independent result readback failed");
                }
            }

            // DEP-READY-WAKE B：结果等待的依赖键取自本次执行冻结的结果获取方案与本能采用绑定。
            std::vector<新任务依赖键> 结果依赖键;
            std::optional<外设监听> 本次监听;
            // 补问等答案执行以语言owner查问题答案为材料，不形成状态：登记问题节点键，由问题答案就绪
            // 通知唤醒（ASK-READ-SCENE v0.5 §3.2，取代切片2旧版外设接收数量等待）。
            if (!取消 && 处理.状态 == 新任务执行处理状态::动作已发出等待结果
                && 处理.独立读回 && 处理.独立读回->执行) {
                结果依赖键 = 新_任务类::读取执行结果依赖键(*处理.独立读回->执行);
                const auto 需求键 = 任务服务->读取被动结果依赖键(*处理.独立读回->执行);
                结果依赖键.insert(结果依赖键.end(), 需求键.begin(), 需求键.end());
                if (外设窗口读取 && !需求键.empty()) {
                    新任务调度材料项 项;
                    项.执行 = 处理.独立读回->执行;
                    if (const auto 窗 = 外设窗口读取(项))
                        本次监听 = 外设监听{外设等待种类::等待来话, 窗};
                }
            }
            std::unique_lock 锁(互斥);
            const auto 匹配等待 = [&]() {
                const auto p = 结果等待任务.find(t);
                return p != 结果等待任务.end()
                    && p->second.执行实例节点 == 定位.执行实例节点
                    && p->second.原检测工作 == 占用.请求 && p->second.已派发;
            };
            const bool 当前交接 = 匹配等待();
            const bool 等待 = !取消 && 处理.状态 == 新任务执行处理状态::动作已发出等待结果;
            const bool 完成 = !取消 && 处理.状态 == 新任务执行处理状态::已完成影响评估;
            // 所有可能分配的交接位置先准备，ack之后只移动/清除现存位置。
            if (当前交接 && (等待 || 完成)) {
                最近执行结果.try_emplace(t);
                if (完成) 待结果反馈任务.insert(t);
            }
            锁.unlock();
            if (工作线程->确认结果已接收(占用.请求.工作编号, 定位.任务节点)
                != 新任务工作操作状态::已完成)
                throw std::logic_error("result detection acknowledgement failed");
            锁.lock();
            std::erase_if(活动工作, [&](const auto& 项) { return 项.请求 == 占用.请求; });
            if (!当前交接 || !匹配等待()) return; // 迟到回执不能清掉新的X。
            auto 位置 = 结果等待任务.find(t);
            if (取消) {
                位置->second.原检测工作.reset();
                位置->second.已派发 = false;
            } else if (等待) {
                auto& 记录 = 位置->second;
                记录.原检测工作.reset();
                记录.已派发 = false;
                // 恢复的执行也由正式出站来源找窗。首次登记后补查一次，覆盖取材间隙。
                if (本次监听 && 记录.监听 != 本次监听) {
                    记录.监听 = 本次监听;
                    记录.在途期间再次唤醒 = true;
                }
                记录.待检测 = 记录.在途期间再次唤醒;
                记录.在途期间再次唤醒 = false;
                记录.下次检测时点 = std::chrono::steady_clock::now()
                    + 等待时长(配置.资源重试间隔毫秒);
                // 登记结果依赖等待；检测期间代次已变则立即再检测一次；无依赖键才保留按时复核。
                依赖等待项 项;
                项.键组 = std::move(结果依赖键);
                项.登记代次 = 记录.派发代次;
                项.执行实例节点 = 定位.执行实例节点;
                const auto 登记 = 登记依赖等待已加锁(t, 依赖等待种类::结果, std::move(项));
                记录.无依赖键按时复核 = 登记 == 依赖登记结果::无依赖键;
                if (登记 == 依赖登记结果::需立即复核) 记录.待检测 = true;
                // 结果已经到达，评估读据发生变化并不保证再来一条结果通知。
                // 两端均正式读回同一已结束的 X，最多补派一次结果检测，不重新派发执行。
                const auto& 检测=*返回.本能结果检测;
                const auto& 取=检测.结果获取;
                const auto& 读=*处理.独立读回;
                if (!记录.已补查评估漂移 && !记录.待检测 && !停止 && !已完成
                    && 取 && 取->状态==新任务治理结果获取状态::任务状态已变化
                    && 取->影响评估 && 取->影响评估->状态==新任务操作状态::预期已变化
                    && 检测.正式读回.状态==新任务治理执行读回状态::已读回等待评估
                    && 读.状态==新任务治理执行读回状态::已读回等待评估
                    && 读.任务 && 读.任务->节点==定位.任务节点 && 读.任务->最近执行实例节点==定位.执行实例节点
                    && 读.执行 && 读.执行==检测.正式读回.执行 && !读.执行->影响评估节点
                    && 读.执行->状态==新任务执行状态::已结束待评估) {
                    记录.已补查评估漂移=true;
                    记录.待检测=true;
                    治理分段计时::记(L"评估漂移补查",t);
                }
                最近执行结果.at(t) = std::move(处理);
            } else if (完成) {
                撤销依赖等待已加锁(t, 依赖等待种类::结果);
                最近执行结果.at(t) = std::move(处理);
                结果等待任务.erase(位置);
            } else {
                撤销依赖等待已加锁(t, 依赖等待种类::结果);
                结果等待任务.erase(位置);
                const auto 旧 = 最近执行结果.find(t);
                if (旧 != 最近执行结果.end()) {
                    const auto& 旧结果 = 旧->second;
                    const bool 同X = (旧结果.独立读回 && 旧结果.独立读回->执行
                            && 旧结果.独立读回->执行->节点 == 定位.执行实例节点)
                        || (旧结果.原工作.本能结果检测请求
                            && 旧结果.原工作.本能结果检测请求->执行实例节点 == 定位.执行实例节点);
                    if (同X) {
                        待结果反馈任务.erase(t);
                        const auto 后继 = 最近任务后继决议.find(t);
                        if (后继 != 最近任务后继决议.end()
                            && 后继->second.执行实例节点 == 定位.执行实例节点)
                            最近任务后继决议.erase(后继);
                        最近执行结果.erase(旧);
                    }
                }
            }
            变化.notify_all();
        } catch (...) {
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"处理已完成结果检测", L"结果检测交接、正式读回或确认发生工程错误");
        }
    }

    bool 收回本能执行工作(const 工作占用& 占用) {
        const bool 续接 = 占用.请求.种类 == 新任务工作种类::续接本能执行;
        if (!续接 && 占用.请求.种类 != 新任务工作种类::执行本能动作) return false;
        const auto 返回 = 占用.结果.get();
        if (!续接 && (!返回.本能执行 || 返回.本能执行->状态 != 新任务治理本能执行状态::本能正常处置))
            return false;
        if (返回.原请求 != 占用.请求) throw std::logic_error("dictionary worker reply identity differs");
        const bool 取消 = 返回.状态 == 新任务工作处理状态::停止取消;
        std::optional<新任务本能正常处置> 处置;
        std::optional<稳定编码> X;
        稳定编码 来源{};
        if (续接) {
            if (!占用.请求.本能续接) throw std::logic_error("dictionary continuation request missing");
            X = 占用.请求.本能续接->执行实例节点;
            来源 = 占用.请求.本能续接->来源;
            if (!取消) {
                if (返回.状态 != 新任务工作处理状态::本能推进已返回 || !返回.本能推进
                    || 返回.本能推进->原定位 != *占用.请求.本能续接
                    || 返回.本能推进->状态 != 新任务本能推进状态::已返回正常处置 || !返回.本能推进->正常处置)
                    throw std::logic_error("dictionary continuation reply incomplete");
                处置 = 返回.本能推进->正常处置;
            }
        } else {
            if (!占用.请求.本能执行请求 || !返回.本能执行->本能处置
                || 返回.本能执行->原请求 != *占用.请求.本能执行请求)
                throw std::logic_error("dictionary first execution reply incomplete");
            处置 = 返回.本能执行->本能处置;
            来源 = 处置->来源;
            if (返回.本能执行->执行开始) X = 返回.本能执行->执行开始->执行实例节点;
        }
        const auto T = 占用.请求.任务节点;
        const auto t = T.值;
        if (!有效(来源) || (!续接 && 占用.请求.本能执行请求->方法节点 != 来源)
            || (处置 && 处置->来源 != 来源)) throw std::logic_error("instinct provider differs from its original work");
        if (处置 && 处置->续接定位 && (!X || 处置->续接定位->任务节点 != T
            || 处置->续接定位->执行实例节点 != *X || 处置->续接定位->来源 != 来源))
            throw std::logic_error("dictionary disposition belongs to another execution");
        // 所有领域读取均在manager锁外。原X已离开当前位时不能借结束/评估旧X修改新T。
        std::optional<新任务治理执行读回结果> 执行;
        if (X && !取消) {
            执行 = 任务服务->读回任务执行(T, *X);
            if (执行->状态 == 新任务治理执行读回状态::资源失败) throw std::bad_alloc{};
            if (执行->状态 == 新任务治理执行读回状态::结构不一致)
                throw std::logic_error("dictionary original execution unreadable");
        }
        const auto 当前任务 = !续接 && !取消 ? 任务服务->获取任务(T) : std::nullopt;
        using P = 新本能任务正常处置;
        const bool 当前X = 执行 && (执行->状态 == 新任务治理执行读回状态::已读回等待观察
            || 执行->状态 == 新任务治理执行读回状态::已读回等待评估
            || 执行->状态 == 新任务治理执行读回状态::已读回影响评估);
        const bool 已结束X = 当前X && 执行->状态 != 新任务治理执行读回状态::已读回等待观察;
        const bool 后续评估 = !取消 && 当前X && (已结束X || (处置 && 处置->处置 == P::已有动作可以评估));
        const bool 待续接 = !取消 && 当前X && !后续评估 && 处置
            && (处置->处置 == P::已有动作需要续接 || 处置->处置 == P::已有动作等待条件);
        const bool 当前无动作定位 = 处置 && 处置->调度定位 && 当前任务
            && 处置->调度定位->任务节点 == T && 处置->调度定位->需求节点 == 当前任务->需求节点
            && 处置->调度定位->任务状态 == 当前任务->当前状态
            && 处置->调度定位->最近执行实例节点 == 当前任务->最近执行实例节点;
        std::optional<稳定编码> 动作, 状态, 动态, 采用身份;
        新任务依赖就绪事实 就绪;
        if (!取消 && X) {
            const auto 合并动作 = [&](std::optional<稳定编码> A) {
                if (!A) return;
                if (动作 && 动作 != A) throw std::logic_error("instinct action sources disagree");
                动作 = A;
            };
            if (执行 && 执行->执行) 合并动作(执行->执行->普通动作节点);
            if (!续接 && 返回.本能执行->方法调用 && 返回.本能执行->方法调用->本次条件结果对)
                合并动作(返回.本能执行->方法调用->本次条件结果对->结果.动作动态节点);
            auto 交付=任务服务->读取本能交付(来源,T,*X);
            合并动作(交付.动作);
            状态=交付.状态;
            动态=交付.动态;
            采用身份=交付.采用;
            就绪.节点组=std::move(交付.变化节点);
            {
                std::lock_guard 锁(互斥);
                const auto 已通知 = 本能续接任务.find(t);
                if (已通知 != 本能续接任务.end() && 已通知->second.执行实例节点 == X && 已通知->second.来源 == 来源) {
                    const auto& r = 已通知->second;
                    if (动作 == r.已通知动作) 动作.reset();
                    if (状态 == r.已通知状态) 状态.reset();
                    if (动态 == r.已通知动态) 动态.reset();
                    if (采用身份 == r.已通知采用身份) {
                        采用身份.reset();
                        就绪.节点组.clear();
                    }
                }
            }
            std::vector<稳定编码> 状态组, 动态组;
            if (状态) 状态组.push_back(*状态);
            if (动作) 动态组.push_back(*动作);
            if (动态) 动态组.push_back(*动态);
            const auto 事实 = 任务服务->读取依赖就绪事实(状态组, 动态组);
            就绪.节点组.insert(就绪.节点组.end(), 事实.节点组.begin(), 事实.节点组.end());
        }
        if (当前任务 && 处置) try {
            std::wostringstream 文;
            文<<L"T="<<t<<L" D="<<当前任务->需求节点.值<<L" 工作="<<占用.请求.工作编号
              <<L" 状态="<<int(当前任务->当前状态)<<L" 处置="<<int(处置->处置)
              <<L" 收束="<<(处置->收束原因 ? int(*处置->收束原因) : -1)<<L" X="<<(X ? X->值 : 0)
              <<L" 动作="<<bool(动作)<<L" 定位="<<当前无动作定位;
            (void)记录运行日志(L"任务管理线程",L"本能处置交回",文.str());
        } catch (...) {} // 只观察本轮交接，不改处置。
        std::unique_lock 锁(互斥);
        const auto 匹配工作 = [&]() {
            if (std::none_of(活动工作.begin(), 活动工作.end(), [&](const auto& w) { return w.请求 == 占用.请求; })) return false;
            const auto it = 本能续接任务.find(t);
            if (续接) return it != 本能续接任务.end() && it->second.执行实例节点 == X && it->second.来源 == 来源
                && it->second.原工作 == 占用.请求 && it->second.已派发;
            return it == 本能续接任务.end() || (it->second.执行实例节点 == X && it->second.来源 == 来源 && it->second.原工作 == 占用.请求);
        };
        const bool 本次交接 = 匹配工作();
        if (本次交接) {
            if (!续接) {
                const auto 裁决 = 最近自我筹办裁决.find(t);
                if (裁决 != 最近自我筹办裁决.end() && 裁决->second.执行工作 == 占用.请求) {
                    const auto 旧 = 最近筹办结果.find(t);
                    if (旧 != 最近筹办结果.end() && 旧->second.原工作 == 裁决->second.裁决.定位.原工作) {
                        const auto& 工作=旧->second.原工作;
                        const auto& 查=工作.学习查找;
                        const auto& 回=*返回.本能执行;
                        const auto& 核=回.零动作恢复;
                        const bool 已退=!X || (核 && 核->已撤销执行实例节点==X && !核->原最近执行实例节点
                            && !核->原最近方法节点 && (回.未进入动作撤销状态==新任务操作状态::已修改
                                || 回.未进入动作撤销状态==新任务操作状态::精确重复));
                        if (当前无动作定位 && 处置->处置==P::未动作需要重新组织 && 已退
                            && !取消 && !当前X && !动作 && !状态 && !动态 && !采用身份
                            && 查 && 查->来源.子项 && 查->用途==新学习查找用途::检查条件
                            && 查->来源.T==T && 查->来源.D==当前任务->需求节点
                            && 查->来源.Vt==当前任务->任务虚拟存在节点 && 当前任务->当前状态==新任务状态::待查找方法
                            && !当前任务->最近执行实例节点 && !当前任务->最近方法节点 && !当前任务->方法实例节点
                            && !当前任务->完成结算节点 && 当前任务->影响评估节点组.empty()
                            && 查->当前材料 && 查->当前材料==当前任务->当前候选方法材料节点
                            && 查->当前材料==处置->调度定位->候选材料节点 && 当前任务->方法执行组织节点
                            && 处置->调度定位->方法执行组织节点==当前任务->方法执行组织节点) {
                            auto& 项=学习查找.项.at(t);
                            const auto& b=旧->second.工作结果;
                            if (项.当前!=查阶::待反馈 || 项.定位!=*查 || 项.工作号!=工作.工作编号
                                || !b || !项.材料 || 项.材料!=b->学习查找 || !b->执行组织交付 || !b->执行组织交付->组织
                                || b->执行组织交付->组织->节点!=当前任务->方法执行组织节点
                                || !b->方向选择 || b->方向选择->方法节点!=来源)
                                throw std::logic_error("learning withdrawal differs from accepted work");
                            // 保留原子项来源，从准派重新读目标；不能拿原检查票或执行裁决重新执行。
                            项={{查->来源,新学习查找用途::准派,查->当前材料},查阶::待核};
                            筹办知识基线.erase(t);
                        }
                        失效筹办工作.insert_or_assign(t, 旧->second.原工作.工作编号);
                        for (auto& 待派 : 各层待派筹办) if (待派 == 旧->second.原工作) 待派.reset();
                        最近筹办结果.erase(旧); 待反馈任务.erase(t); 筹办阻塞任务.erase(t);
                    }
                    最近自我筹办裁决.erase(裁决);
                }
            }
            // 先准备接收方保护，再ACK释放本工作；期间无第二个同T工作可开始。
            if (后续评估) {
                登记结果等待已加锁(T, *X);
            } else if (待续接) {
                if (!处置->续接定位) throw std::logic_error("dictionary continuation disposition lacks locator");
                auto [it, inserted] = 本能续接任务.try_emplace(t);
                auto& 记录 = it->second;
                if (inserted) { 记录.执行实例节点 = *X; 记录.来源 = 来源; 记录.原工作 = 占用.请求; 记录.已派发 = true; }
                if (处置->处置 == P::已有动作等待条件) 登记本能续接等待已加锁(*处置, 占用.派发代次);
                else { 撤销依赖等待已加锁(t, 依赖等待种类::本能续接); 记录.待推进 = true; }
            } else if (!续接 && !取消) {
                // 作废仍在途的旧W0，避免它覆盖刚恢复的等待事实。
                for (const auto& w : 活动工作)
                    if (w.请求.种类 == 新任务工作种类::读取任务调度材料) 零动作失效调度工作.insert(w.请求.工作编号);
                调度材料.erase(t); 已有完整调度材料 = false; 撤回待派扫描已加锁(); 调度待触发 = true;
                if (当前无动作定位 && 处置->处置 == P::未动作等待条件)
                    登记本能执行前等待已加锁(*处置->调度定位, 处置->等待依赖键组, 占用.派发代次);
                else if (当前无动作定位 && 处置->处置 == P::未动作需要重新组织) {
                    撤销依赖等待已加锁(t, 依赖等待种类::调度);
                    本能执行前等待.erase(t);
                }
            }
            if (!就绪.节点组.empty()) 接纳依赖就绪已加锁(就绪);
            if (待续接) {
                auto& 已通知 = 本能续接任务.at(t);
                if (动作) 已通知.已通知动作 = 动作;
                if (状态) 已通知.已通知状态 = 状态;
                if (动态) 已通知.已通知动态 = 动态;
                if (采用身份) 已通知.已通知采用身份 = 采用身份;
            }
        }
        锁.unlock();
        if (工作线程->确认结果已接收(占用.请求.工作编号, T) != 新任务工作操作状态::已完成)
            throw std::logic_error("dictionary execution acknowledgement failed");
        锁.lock();
        // ACK期间可能收到新通知；只改原X和原工作，不清除新执行的记录。
        const auto it = 本能续接任务.find(t);
        if (本次交接 && it != 本能续接任务.end() && it->second.执行实例节点 == X && it->second.来源 == 来源 && it->second.原工作 == 占用.请求) {
            if (待续接) {
                it->second.原工作.reset(); it->second.已派发 = false;
                it->second.待推进 = it->second.待推进 || it->second.在途期间再次唤醒;
                it->second.在途期间再次唤醒 = false;
            } else {
                撤销依赖等待已加锁(t, 依赖等待种类::本能续接);
                本能续接任务.erase(it);
            }
        }
        std::erase_if(活动工作, [&](const auto& w) { return w.请求 == 占用.请求; });
        变化.notify_all();
        return true;
    }

    void 处理已完成执行工作(const 工作占用& 占用) noexcept {
        新任务执行处理结果 处理;
        bool 零动作已回筹办 = false;
        bool 旧执行回执已失效 = false;
        bool 零动作定位失效 = false;
        bool 转换已停用 = false;
        bool 补问已组织等待成文 = false;
        try {
            处理.原工作 = 占用.请求;
            处理.工作结果 = 占用.结果.get();
            if (处理.工作结果->原请求 != 占用.请求
                || 处理.工作结果->条件子需求提议) {
                处理.状态 = 新任务执行处理状态::内部错误;
            } else if (处理.工作结果->状态 == 新任务工作处理状态::停止取消) {
                处理.状态 = 新任务执行处理状态::停止取消;
            } else if (占用.请求.种类 == 新任务工作种类::执行本能动作
                && 处理.工作结果->本能执行) {
                const auto& 执行结果 = *处理.工作结果->本能执行;
                if (!占用.请求.本能执行请求
                    || 执行结果.原请求 != *占用.请求.本能执行请求
                    || 执行结果.原请求.任务节点 != 占用.请求.任务节点
                    || !执行结果.原请求.完整()
                    || (执行结果.零动作恢复.has_value()
                        != (执行结果.状态 == 新任务治理本能执行状态::零动作已回筹办)))
                    throw std::logic_error("action reply differs from its original request");
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                try {
                    std::wostringstream 文本;
                    文本 << L"任务=" << 占用.请求.任务节点.值 << L" 执行状态=" << static_cast<int>(执行结果.状态)
                         << L" 已开始=" << (执行结果.执行开始 && 执行结果.执行开始->执行实例节点)
                         << L" 有方法调用=" << 执行结果.方法调用.has_value()
                         << L" 零动作=" << 执行结果.零动作恢复.has_value()
                         << L" X=" << (执行结果.执行开始 && 执行结果.执行开始->执行实例节点 ? 执行结果.执行开始->执行实例节点->值 : 0);
                    if (执行结果.方法调用 && 执行结果.方法调用->本次条件结果对) {
                        const auto& r = 执行结果.方法调用->本次条件结果对->结果;
                        文本 << L" 函数状态=" << static_cast<int>(r.状态) << L" 取得=" << static_cast<int>(r.结果取得状态) << L" 形成状态=";
                        for (const auto 节点 : r.已形成状态节点组) 文本 << 节点.值 << L",";
                        文本 << L" 观察=";
                        for (const auto 节点 : r.建议观察特征节点组) 文本 << 节点.值 << L",";
                    }
                    (void)调试日志<调试切片::PARAM_BINDING>(L"执行工作", L"本能执行回执", 文本.str());
                } catch (...) {}
#endif
                // DEP-READY-WAKE B（设计4.3①）：本能执行回流的已形成状态与动作/形成动态在本线程换算为
                // 所属存在与特征节点后直接产生就绪（与任务状态是否已变化无关，状态已是事实）。
                if (执行结果.方法调用 && 执行结果.方法调用->本次条件结果对) {
                    const auto& 本次 = 执行结果.方法调用->本次条件结果对->结果;
                    std::vector<稳定编码> 动态组 = 本次.已形成动态节点组;
                    if (本次.动作动态节点) 动态组.push_back(*本次.动作动态节点);
                    if (!本次.已形成状态节点组.empty() || !动态组.empty()) {
                        const auto 事实 = 任务服务->读取依赖就绪事实(本次.已形成状态节点组, 动态组);
                        std::lock_guard 锁(互斥);
                        接纳依赖就绪已加锁(事实);
                    }
                }
                if (执行结果.执行开始
                    && 执行结果.执行开始->执行实例节点) {
                    处理.独立读回 = 任务服务->读回任务执行(
                        占用.请求.任务节点,
                        *执行结果.执行开始->执行实例节点);
                }
                // 动作后独立读回遇并发推进：执行已不在当前位或任务/执行已不存在，属任务状态已变化。
                const bool 读回已变化 = 处理.独立读回
                    && (处理.独立读回->状态 == 新任务治理执行读回状态::执行不在当前位
                        || 处理.独立读回->状态 == 新任务治理执行读回状态::任务或执行不存在);
                switch (执行结果.状态) {
                case 新任务治理本能执行状态::工程停止:
                    处理.状态 = 新任务执行处理状态::工程停止;
                    break;
                case 新任务治理本能执行状态::动作已发出且结果材料已具备:
                    if (读回已变化) {
                        处理.状态 = 新任务执行处理状态::任务状态已变化;
                        旧执行回执已失效 = true;
                        break;
                    }
                    if (!处理.独立读回
                        || 处理.独立读回->状态
                            != 新任务治理执行读回状态::已读回等待观察
                        || !执行结果.执行开始
                        || !执行结果.执行开始->执行实例节点
                        || !执行结果.方法调用
                        || !执行结果.方法调用->本次条件结果对
                        || 执行结果.方法调用->本次条件结果对->结果.
                            已形成状态节点组.empty()) {
                        处理.状态 = 新任务执行处理状态::独立读回失败;
                        break;
                    }
                    处理.状态 = 新任务执行处理状态::动作已发出等待结果;
                    break;
                case 新任务治理本能执行状态::动作已发出等待结果:
                    if (读回已变化) {
                        处理.状态 = 新任务执行处理状态::任务状态已变化;
                        旧执行回执已失效 = true;
                        break;
                    }
                    处理.状态 = 处理.独立读回
                            && 处理.独立读回->状态
                                == 新任务治理执行读回状态::已读回等待观察
                        ? 新任务执行处理状态::动作已发出等待结果
                        : 新任务执行处理状态::独立读回失败;
                    break;
                case 新任务治理本能执行状态::结构依赖未就绪:
                    // 已由工作回执边界判定；此处只防御，同一规则。
                    (void)结构依赖未就绪已停止(L"执行任务本能方法", static_cast<int>(执行结果.状态), 占用.请求.任务节点.值);
                    处理.状态 = 新任务执行处理状态::停止取消;
                    break;
                case 新任务治理本能执行状态::执行依赖未就绪:
                    // 现只由执行前目标收束的“等待材料/需同次执行比较”映射而来，其来源混有结构类
                    // （引用内容依赖未就绪、静态来源依赖未就绪）与业务类，不能区分：按结构类保持工程停止并写明原因。
                    报告工程停止("执行依赖未就绪：执行前目标收束等待材料或需同次执行比较，来源不能区分结构类与业务类");
                    处理.状态 = 新任务执行处理状态::工程停止;
                    break;
                case 新任务治理本能执行状态::转换已停用:
                    if (执行结果.执行开始 || 执行结果.方法调用)
                        throw std::logic_error("disabled language conversion must stop before execution");
                    转换已停用 = true;
                    处理.状态 = 新任务执行处理状态::动作未进入;
                    break;
                case 新任务治理本能执行状态::动作未进入:
                    // 没有正式恢复材料的旧拒绝不能解释为可重试的业务条件。
                    处理.状态 = 新任务执行处理状态::工程停止;
                    break;
                case 新任务治理本能执行状态::零动作已回筹办: {
                    const auto& 恢复 = *执行结果.零动作恢复;
                    if (恢复.原最近方法节点.has_value() != 恢复.原最近执行实例节点.has_value()
                        || (恢复.原最近方法节点 && !恢复.原最近方法节点->值)
                        || (恢复.原最近执行实例节点 && !恢复.原最近执行实例节点->值)
                        || 执行结果.动作输出记录状态)
                        throw std::logic_error("invalid zero-action recovery receipt");
                    std::optional<新任务信息> 当前任务;
                    if (恢复.已撤销执行实例节点) {
                        if (!恢复.已撤销执行实例节点->值
                            || 恢复.已撤销执行实例节点 == 恢复.原最近执行实例节点
                            || !执行结果.执行开始
                            || 执行结果.执行开始->状态 != 新任务操作状态::已开始执行
                            || 执行结果.执行开始->执行实例节点 != 恢复.已撤销执行实例节点
                            || (执行结果.未进入动作撤销状态 != 新任务操作状态::已修改
                                && 执行结果.未进入动作撤销状态 != 新任务操作状态::精确重复)
                            || !处理.独立读回
                            || 处理.独立读回->状态 != 新任务治理执行读回状态::任务或执行不存在
                            || 处理.独立读回->执行 || !处理.独立读回->任务)
                            throw std::logic_error("empty execution removal not confirmed");
                        当前任务 = 处理.独立读回->任务;
                        if (执行结果.方法调用) {
                            const auto& 调用 = *执行结果.方法调用;
                            if (调用.状态 == 新方法本能调用状态::已调用 && 调用.本次条件结果对) {
                                const auto& r = 调用.本次条件结果对->结果;
                                // 与执行侧严格零动作同口径；仅组织补问须读回同一 T 的 Q、原方法和刚撤销的 X。
                                const bool 本次补问含义 = 占用.请求.本能执行请求 && r.是本次补问含义组织(
                                    当前任务->需求节点, 占用.请求.本能执行请求->方法节点, *恢复.已撤销执行实例节点);
                                补问已组织等待成文 = 本次补问含义
                                    && r.字段询问->含义组织->状态 == 新表达结构组织状态::已组织;
                                if ((r.状态 != 新本能函数执行状态::参数不匹配
                                        && r.状态 != 新本能函数执行状态::入口拒绝
                                        && r.状态 != 新本能函数执行状态::目标已满足 && !本次补问含义)
                                    || r.动作阶段 != 新本能函数动作阶段::未进入动作
                                    || r.结果取得状态 != 新本能函数结果取得状态::未取得
                                    || r.动作动态节点 || !r.已形成状态节点组.empty()
                                    || !r.已形成动态节点组.empty() || !r.已形成二次特征结果组.empty()
                                    || !r.建议观察特征节点组.empty()
                                    || r.服务需求信息包 || r.服务对象观察材料)
                                    throw std::logic_error("zero-action reply contains effects or engineering failure");
                            } else if (调用.状态 != 新方法本能调用状态::方法停用 || 调用.本次条件结果对) {
                                throw std::logic_error("invocation failure cannot prove zero action");
                            }
                        }
                    } else {
                        if ((执行结果.执行开始 && 执行结果.执行开始->执行实例节点)
                            || 执行结果.方法调用 || 执行结果.未进入动作撤销状态)
                            throw std::logic_error("pre-start recovery contains an execution");
                        当前任务 = 任务服务->获取任务(占用.请求.任务节点);
                    }
                    if (!当前任务)
                        throw std::logic_error("recovered task cannot be read");
                    零动作已回筹办 = 当前任务->当前状态 == 新任务状态::待查找方法
                        && 当前任务->最近方法节点 == 恢复.原最近方法节点
                        && 当前任务->最近执行实例节点 == 恢复.原最近执行实例节点;
                    // 正式任务已前进时，只接收旧工作，不能清理新执行的材料。
                    旧执行回执已失效 = !零动作已回筹办;
                    处理.状态 = 零动作已回筹办 ? 新任务执行处理状态::动作未进入
                        : 新任务执行处理状态::任务状态已变化;
                    break;
                }
                case 新任务治理本能执行状态::任务状态已变化:
                    处理.状态 = 新任务执行处理状态::任务状态已变化;
                    旧执行回执已失效 = true;
                    break;
                case 新任务治理本能执行状态::定位已变化: {
                    // 这是动作前复核不再成立，不是执行失败，也不能重放旧请求。
                    if ((执行结果.执行开始 && 执行结果.执行开始->执行实例节点)
                        || 执行结果.方法调用)
                        throw std::logic_error("changed pre-action locator contains an action");
                    const auto 当前任务 = 任务服务->获取任务(占用.请求.任务节点);
                    if (!当前任务)
                        throw std::logic_error("pre-action task cannot be read");
                    零动作定位失效 = true;
                    处理.状态 = 新任务执行处理状态::任务状态已变化;
                    break;
                }
                default:
                    处理.状态 = 新任务执行处理状态::工作未完成;
                    break;
                }
            } else if (占用.请求.种类 == 新任务工作种类::获取本能结果
                && 占用.请求.本能结果获取请求
                && 处理.工作结果->本能结果获取) {
                const auto& 获取结果 = *处理.工作结果->本能结果获取;
                处理.独立读回 = 任务服务->读回任务执行(
                    占用.请求.任务节点,
                    占用.请求.本能结果获取请求->执行实例节点);
                if (获取结果.状态
                        == 新任务治理结果获取状态::已完成影响评估) {
                    处理.状态 = 处理.独立读回
                            && 处理.独立读回->状态
                                == 新任务治理执行读回状态::已读回影响评估
                        ? 新任务执行处理状态::已完成影响评估
                        : 新任务执行处理状态::独立读回失败;
                } else if (获取结果.状态 == 新任务治理结果获取状态::等待结果材料
                    && 处理.独立读回
                    && (处理.独立读回->状态 == 新任务治理执行读回状态::已读回等待观察
                        || 处理.独立读回->状态 == 新任务治理执行读回状态::已读回等待评估)) {
                    处理.状态 = 新任务执行处理状态::动作已发出等待结果;
                } else if (获取结果.状态
                        == 新任务治理结果获取状态::任务状态已变化) {
                    处理.状态 = 新任务执行处理状态::任务状态已变化;
                } else {
                    处理.状态 = 新任务执行处理状态::工作未完成;
                }
            } else {
                处理.状态 = 新任务执行处理状态::内部错误;
            }
        } catch (const std::exception& e) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"处理已完成执行工作", L"交接执行回执时读取失败，保留工作及实际执行。",e.what());
        } catch (...) {
            处理.状态 = 新任务执行处理状态::内部错误;
        }

#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
        try {
            std::wostringstream 文本;
            文本 << L"任务=" << 占用.请求.任务节点.值 << L" 工作种类=" << static_cast<int>(占用.请求.种类)
                 << L" 处理状态=" << static_cast<int>(处理.状态)
                 << L" 获取状态=" << (处理.工作结果 && 处理.工作结果->本能结果获取 ? static_cast<int>(处理.工作结果->本能结果获取->状态) : -1)
                 << L" 读回=" << (处理.独立读回 ? static_cast<int>(处理.独立读回->状态) : -1);
            (void)调试日志<调试切片::PARAM_BINDING>(L"执行工作", L"处理完成", 文本.str());
        } catch (...) {}
#endif
        if (处理.状态 == 新任务执行处理状态::内部错误
            || 处理.状态 == 新任务执行处理状态::独立读回失败
            || 处理.状态 == 新任务执行处理状态::工作未完成
            || 处理.状态 == 新任务执行处理状态::工程停止) {
            try {
                const auto& r=处理.工作结果;
                std::wostringstream 现场;
                现场 << L"T=" << 占用.请求.任务节点.值 << L" 种类=" << int(占用.请求.种类)
                    << L" 处理=" << int(处理.状态) << L" 工作=" << (r ? int(r->状态) : -1)
                    << L" 读回=" << (处理.独立读回 ? int(处理.独立读回->状态) : -1);
                if(r && r->本能执行){
                    const auto& x=*r->本能执行;
                    现场 << L" M=" << x.原请求.方法节点.值 << L" 动作=" << int(x.状态)
                        << L" 开始=" << (x.执行开始 ? int(x.执行开始->状态) : -1)
                        << L" 调用=" << (x.方法调用 ? int(x.方法调用->状态) : -1);
                }
                if(r && r->本能结果获取){
                    const auto& y=*r->本能结果获取;
                    现场 << L" X=" << y.原请求.执行实例节点.值 << L" 获取=" << int(y.状态)
                        << L" 结束=" << (y.执行结束状态 ? int(*y.执行结束状态) : -1)
                        << L" 评估=" << (y.影响评估 ? int(y.影响评估->状态) : -1);
                }
                (void)记录运行日志(L"任务管理线程",L"执行工作失败现场",现场.str());
            } catch (...) {} // 诊断分配失败仍按原故障停止。
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"处理已完成执行工作", L"动作或结果工作工程失败，不转为业务等待");
        }
        try {
        bool 是工程停止 = false;
        // 先准备可能分配的交接位置，再确认工作；不能丢掉已发生动作的future。
        try {
            std::lock_guard 锁(互斥);
            const auto t = 占用.请求.任务节点.值;
            if (!旧执行回执已失效) 最近执行结果.try_emplace(t);
            if (处理.状态 == 新任务执行处理状态::动作已发出等待结果) {
                if (!处理.独立读回 || !处理.独立读回->执行)
                    throw std::logic_error("pending action has no execution");
                登记结果等待已加锁(占用.请求.任务节点, 处理.独立读回->执行->节点, &*处理.独立读回->执行);
            } else if (处理.状态 == 新任务执行处理状态::已完成影响评估) {
                待结果反馈任务.insert(t);
            }
        } catch (...) {
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"处理已完成执行工作", L"动作回执交接位置准备失败");
        }
        {
            std::lock_guard 锁(互斥);
            // 结算动作后的工程失败不得静默留在等待，也不得交给自我重筹办。
            // 原始工程停止不能被接收确认失败覆盖成普通非成功状态。
            const bool 是结算任务 = 服务值结算任务
                && *服务值结算任务 == 占用.请求.任务节点;
            if (是工程停止 || (是结算任务
                && (处理.状态 == 新任务执行处理状态::独立读回失败
                    || 处理.状态 == 新任务执行处理状态::工作未完成
                    || 处理.状态 == 新任务执行处理状态::内部错误
                    || 处理.状态 == 新任务执行处理状态::执行依赖未就绪))) {
                处理.状态 = 新任务执行处理状态::工程停止;
            }
            if (零动作定位失效 || 零动作已回筹办) {
                const auto t = 占用.请求.任务节点.值;
                const auto 裁决 = 最近自我筹办裁决.find(t);
                // 仅使本次零动作请求所属的筹办材料失效，不能清掉新裁决。
                if (裁决 != 最近自我筹办裁决.end()
                    && 裁决->second.执行工作 == 占用.请求) {
                    const auto 旧 = 最近筹办结果.find(t);
                    if (旧 != 最近筹办结果.end()
                        && 旧->second.原工作 == 裁决->second.裁决.定位.原工作) {
                        失效筹办工作.insert_or_assign(t, 旧->second.原工作.工作编号);
                        for (auto& 待派 : 各层待派筹办) if (待派 == 旧->second.原工作) 待派.reset();
                        待反馈任务.erase(t);
                        最近筹办结果.erase(旧);
                        筹办阻塞任务.erase(t);
                    }
                    最近自我筹办裁决.erase(裁决);
                    零动作定位失效 = true;
                } else {
                    零动作定位失效 = false;
                }
                if (零动作已回筹办 || 零动作定位失效) {
                    // 成文仍停用，避免同一补问立即反复组织；保留任务及其筹办等待。
                    if (零动作已回筹办 && 补问已组织等待成文) 筹办阻塞任务.insert(t);
                    for (const auto& w : 活动工作)
                        if (w.请求.种类 == 新任务工作种类::读取任务调度材料)
                            零动作失效调度工作.insert(w.请求.工作编号);
                    调度材料.clear(); 已有完整调度材料 = false;
                    撤回待派扫描已加锁();
                    调度待触发 = true;
                }
            } else if (!旧执行回执已失效 && !转换已停用
                && 处理.状态 != 新任务执行处理状态::动作已发出等待结果
                && 处理.状态 != 新任务执行处理状态::已完成影响评估
                && 处理.状态 != 新任务执行处理状态::停止取消) {
                治理分段计时::记(L"执行硬阻塞状态",static_cast<std::uint64_t>(处理.状态));
                阻塞任务.insert(占用.请求.任务节点.值);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                try {
                    std::wostringstream 文本;
                    文本 << L"任务=" << 占用.请求.任务节点.值 << L" 执行处理状态=" << static_cast<int>(处理.状态);
                    (void)调试日志<调试切片::PARAM_BINDING>(L"执行结果", L"入阻塞", 文本.str());
                } catch (...) {}
#endif
            }
            // 后继工作构造也可能失败；保持同一结算 X，不发布业务反馈。
            if (是结算任务 && 处理.状态 == 新任务执行处理状态::内部错误) {
                处理.状态 = 新任务执行处理状态::工程停止;
            }
            是工程停止 = 处理.状态 == 新任务执行处理状态::工程停止;
            const bool 需要结果反馈 = 处理.状态
                == 新任务执行处理状态::已完成影响评估;
            if (处理.状态 == 新任务执行处理状态::工程停止) {
                内部错误发生 = true;
                停止源.request_stop(); 停止 = true;
            }
            const auto 最近 = 最近执行结果.find(占用.请求.任务节点.值);
            // 工作编号来自同一manager的单调分配器，迟到旧回执不能覆盖新回执。
            if (!旧执行回执已失效 && 最近 != 最近执行结果.end()
                && 最近->second.原工作.工作编号 <= 占用.请求.工作编号)
                最近->second = std::move(处理);
            if (需要结果反馈) {
                待结果反馈任务.insert(占用.请求.任务节点.值);
            }
            变化.notify_all();
        }
        if (是工程停止)
            throw std::logic_error("action handover requires engineering stop");
        if (工作线程->确认结果已接收(占用.请求.工作编号, 占用.请求.任务节点)
            != 新任务工作操作状态::已完成)
            throw std::logic_error("action reply acknowledgement failed");
        {
            std::lock_guard 锁(互斥);
            std::erase_if(活动工作, [&](const auto& 项) { return 项.请求 == 占用.请求; });
            变化.notify_all();
        }
        } catch (...) {
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"处理已完成执行工作", L"执行工作收束发生工程错误，保留既有事实");
        }
    }

    void 延后工作消费() noexcept {
        try {
            std::lock_guard 锁(互斥);
            下一工作消费时点 = std::chrono::steady_clock::now() + 等待时长(配置.资源重试间隔毫秒);
        } catch (...) { 报告工程停止("筹办结果资源延后失败"); }
    }

    // 来源重筹办不会取消worker。先取得旧future并确认回收，再丢弃其调度作用。
    bool 收回来源已替代工作(const 工作占用& 占用) noexcept {
        try {
            {
                std::lock_guard 锁(互斥);
                const bool 是旧扫描 = 服务结算来源排空中
                    && 占用.请求.种类 == 新任务工作种类::读取任务调度材料;
                const bool 是旧筹办 = 有服务结算来源待处理已加锁(占用.请求.任务节点.值)
                    && (占用.请求.种类 == 新任务工作种类::查找方法
                        || 占用.请求.种类 == 新任务工作种类::检查条件);
                if (!是旧扫描 && !是旧筹办) return false;
            }
            const auto& 返回 = 占用.结果.get();
            const bool 定义前提变化=是定义前提变化完整回执(返回,占用.请求);
            if((返回.状态==新任务工作处理状态::执行组织定义前提已变化
                ||(返回.执行组织交付&&返回.执行组织交付->状态==新任务执行组织状态::定义前提已变化))&&!定义前提变化) {
                报告工程停止("旧来源定义前提变化回执形状不完整");return true;
            }
            const bool 未发布资源失败 = 返回.方法召回 && !返回.方法召回->发布已尝试
                && (返回.方法召回->状态 == 新任务治理方法召回状态::资源失败
                    || (返回.方法召回->方法查询
                        && 返回.方法召回->方法查询->状态 == 新方法操作状态::资源失败));
            const bool 条件资源失败 = 返回.条件筹办
                && 返回.条件筹办->状态 == 新任务治理条件筹办状态::资源失败;
            const bool 缺少工作材料 = 返回.状态 != 新任务工作处理状态::停止取消
                && ((占用.请求.种类 == 新任务工作种类::查找方法 && !返回.方法召回)
                    || (占用.请求.种类 == 新任务工作种类::检查条件 && !返回.条件筹办 && !定义前提变化
                        && !(返回.状态 == 新任务工作处理状态::组织能力暂不支持
                            && 返回.执行组织交付
                            && 返回.执行组织交付->状态 == 新任务执行组织状态::增补结构暂不支持))
                    || (占用.请求.种类 == 新任务工作种类::读取任务调度材料 && !返回.调度材料));
            if (!定义前提变化 && (返回.原请求 != 占用.请求
                || 缺少工作材料
                || 返回.状态 == 新任务工作处理状态::内部错误
                || (返回.状态 == 新任务工作处理状态::需核查 && !未发布资源失败 && !条件资源失败)
                || (返回.状态 == 新任务工作处理状态::查找未完成 && !未发布资源失败)
                || 返回.状态 == 新任务工作处理状态::候选发布未完成
                || 返回.状态 == 新任务工作处理状态::服务未就绪
                || (返回.条件筹办 && 条件筹办有结构错误(*返回.条件筹办))
                || (返回.方法召回 && 返回.方法召回->状态 == 新任务治理方法召回状态::结构不一致)
                || (返回.条件子需求提议 && 返回.条件子需求提议->状态 == 新任务条件子需求提议状态::结构不一致)
                || (返回.调度材料 && 返回.调度材料->状态 != 新任务调度读取状态::已读取
                    && 返回.调度材料->状态 != 新任务调度读取状态::资源失败))) {
                报告工程停止("来源重新筹办排空时发现旧工作工程异常");
                return true;
            }
            // 明确的资源失败没有业务结果；旧请求回收后由新的普通筹办再读，不升级为进程故障。
            const auto 确认 = 工作线程->确认结果已接收(
                占用.请求.工作编号, 占用.请求.任务节点);
            if (确认 != 新任务工作操作状态::已完成) {
                报告工程停止("来源重新筹办未能收回旧工作");
                return true;
            }
            std::lock_guard 锁(互斥);
            std::erase_if(活动工作, [&](const auto& 项) {
                return 项.请求.工作编号 == 占用.请求.工作编号;
            });
            调度待触发 = true;
            return true;
        } catch (...) {
            报告工程停止("来源重新筹办读取旧工作失败");
            return true;
        }
    }

    bool 收回未执行已满足工作(const 工作占用& 占用) {
        const auto& 返回=占用.结果.get();
        if(返回.状态!=新任务工作处理状态::未执行目标已满足)return false;
        if(返回.原请求!=占用.请求||!返回.执行前目标收束
            ||(占用.请求.种类!=新任务工作种类::查找方法&&占用.请求.种类!=新任务工作种类::执行本能动作))
            throw std::logic_error("未执行收束工作回执身份不完整");
        const auto& 原=*返回.执行前目标收束;
        if(原.任务节点!=占用.请求.任务节点||!原.来源需求节点||!原.来源目标
            ||(原.任务读回&&原.任务读回->节点!=原.任务节点)
            ||(原.状态!=新任务执行前目标收束状态::已标记未执行目标已满足
                &&原.状态!=新任务执行前目标收束状态::已处该状态))throw std::logic_error("未执行收束业务材料形状错误");
        // 成功回执只消费一次；这里不再次调用收束写入口，也不冻结旧目标。
        // 当前事实只决定后续控制处理，任务已删除也须收回原工作。
        const auto T=任务服务->获取任务(占用.请求.任务节点);
        const bool 仍已收束=T&&T->当前状态==新任务状态::未执行但目标已满足
            &&任务服务->当前满足需求或建立需求(*T)==*原.来源需求节点;
        std::lock_guard 锁(互斥);
        const auto p=std::find_if(活动工作.begin(),活动工作.end(),[&](const auto& x){return x.请求==占用.请求;});
        if(p==活动工作.end())throw std::logic_error("未执行收束原工作占用已经替换");
        if(工作线程->确认结果已接收(占用.请求.工作编号,占用.请求.任务节点)!=新任务工作操作状态::已完成)
            throw std::logic_error("未执行收束工作ACK失败");
        活动工作.erase(p);
        const auto t=占用.请求.任务节点.值;
        const auto 旧=最近筹办结果.find(t);
        const bool 同旧控制=旧!=最近筹办结果.end()&&旧->second.原工作==占用.请求;
        if(同旧控制&&仍已收束){
            最近筹办结果.erase(旧);待反馈任务.erase(t);筹办阻塞任务.erase(t);
        }
        const auto retry=筹办延后重入.find(t);
        if(retry!=筹办延后重入.end()&&retry->second==占用.请求)筹办延后重入.erase(retry);
        const auto wait=等待来源.find(t);
        if(仍已收束&&wait!=等待来源.end()&&wait->second.原工作==占用.请求)等待来源.erase(wait);
        调度待触发=true;变化.notify_all();return true;
    }

    // 管理循环核收原 future 后通知自我线程，独立读口只取已核收槽。
    // 核父域时不占管理锁，迟到的核验不能重建已经确认的工作。
    void 核收来话结果(const 新任务工作请求& 请求,
        const std::shared_future<新任务工作处理结果>& 结果) {
        if(!结果.valid())throw std::logic_error("missing inbound work future");
        if(结果.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready)return;
        const auto& r=结果.get();
        if(r.原请求!=请求||!请求.来话模式段||!r.来话模式段
            ||r.来话模式段->原请求!=*请求.来话模式段
            ||r.状态!=新任务工作处理状态::来话模式段已返回
            ||请求.任务节点!=请求.来话模式段->父任务节点)
            throw std::logic_error("inbound result identity mismatch");
        if(!任务服务->是前置语言材料父任务(请求.任务节点))
            throw std::logic_error("invalid inbound receipt parent");
        std::function<void(std::uint64_t)> 通知;
        {
            std::lock_guard 锁(互斥);
            const auto i=std::find_if(活动工作.begin(),活动工作.end(),
                [&](const auto& w){return w.请求.工作编号==请求.工作编号;});
            if(i==活动工作.end())return;
            if(i->请求!=请求)throw std::logic_error("inbound receipt allocation mismatch");
            if(i->前置已读回)return;
            // 先取得回调，再发布槽位。分配失败仍可重试，绝不在管理锁内进入 self。
            if(!i->来话停止移交)通知=自我来话结果就绪;
            i->前置已读回.emplace(r);
            变化.notify_all();
        }
        if(通知)通知(请求.工作编号);
    }

    void 核收服务反馈(const 工作占用& 占用) {
        using S=新服务反馈状态;
        const auto& w=占用.请求;
        const auto& q=*w.服务反馈;
        const auto& r=占用.结果.get();
        if (r.原请求!=w || (r.状态!=新任务工作处理状态::停止取消
            && (r.状态!=新任务工作处理状态::服务反馈已返回 || !r.告知回执)))
            throw std::logic_error("notice work receipt inconsistent");
        const auto 状态=r.状态==新任务工作处理状态::停止取消 ? S::已停止 : r.告知回执->状态;
        if (状态==S::依据齐备) throw std::logic_error("notice evidence is not a work result");
        if (状态==S::已发表) {
            const auto E=r.告知回执->表达需求;
            if (q.执行 || !有效(E)) throw std::logic_error("missing notice identity");
            if (!停止源.stop_requested()) {
                const auto t=任务服务->建立或取得表达任务(E);
                using O=新任务操作状态;
                if (t.状态==O::资源失败 || t.状态==O::预期已变化) throw std::bad_alloc{};
                if ((t.状态!=O::已建立 && t.状态!=O::已复用) || !t.任务节点
                    || 任务服务->查询表达需求任务(E)!=t.任务节点)
                    throw std::logic_error("notice expression task unavailable");
                const auto te=任务服务->获取任务(*t.任务节点);
                if (!te || te->表达需求节点!=E) throw std::logic_error("notice expression linkage inconsistent");
                if (te->当前状态!=新任务状态::已完成 && !排队表达任务推进(*t.任务节点)
                    && !停止源.stop_requested()) throw std::bad_alloc{};
            }
        } else if (状态==S::已提交) {
            const auto& o=r.告知回执->提交;
            if (!q.执行 || !o || r.告知回执->表达需求!=o->表达需求 || o->表达需求!=q.执行->表达需求 || o->窗口!=q.执行->窗口
                || !有效(o->输出消息) || !o->提交序号) throw std::logic_error("notice delivery mismatch");
            const auto x=任务服务->获取执行实例(q.执行->执行实例);
            if (!x || x->任务节点!=w.任务节点 || x->表达需求节点!=o->表达需求
                || x->表达窗口节点!=o->窗口) throw std::logic_error("notice execution mismatch");
        }
    治理分段计时::记(L"表达核收结论",static_cast<unsigned>(状态));
        治理分段计时::记(L"表达回执核对",w.任务节点.值);
        const auto ack=工作线程->确认结果已接收(w.工作编号,w.任务节点);
        if (ack!=新任务工作操作状态::已完成) throw std::logic_error("notice ack failed");
        {
            std::lock_guard 锁(互斥);
            std::erase_if(活动工作,[&](const auto& i){return i.请求==w;});
            const auto i=std::ranges::find(待推进表达任务,w.工作编号,&表达任务事件::在途号);
            if (i!=待推进表达任务.end()) {
                i->在途号=0;
                if (i->告知!=q) i->可推进时点={};
                else if (状态==S::已提交) {
                    // 进入普通输出复核，覆盖在途期间已送达的提示，不能再次执行。
                    i->告知.reset();
                    i->可推进时点={};
                } else if (状态==S::暂缺)
                    i->可推进时点=std::chrono::steady_clock::now()+等待时长(配置.资源重试间隔毫秒);
                else 待推进表达任务.erase(i);
            }
            变化.notify_all();
        }
        if (q.授权 && (状态==S::已发表 || 状态==S::已提交)) try {
            (void)记录运行日志(L"任务管理",L"服务反馈核收",L"原T="+std::to_wstring(q.授权->任务.值)
                +L" 原W="+std::to_wstring(q.授权->原工作号)+L" C="+std::to_wstring(q.授权->材料.值)
                +L" S="+std::to_wstring(q.授权->服务需求.值)+L" H="+std::to_wstring(q.授权->缺失方法头.值)+L" D="+std::to_wstring(q.授权->原需求.值)
                +L" W="+std::to_wstring(w.工作编号)+L" T="+std::to_wstring(w.任务节点.值)
                +L" E="+std::to_wstring(r.告知回执->表达需求.值)+L" 输出="
                +std::to_wstring(r.告知回执->提交 ? r.告知回执->提交->输出消息.值 : 0)
                +L" 序号="+std::to_wstring(r.告知回执->提交 ? r.告知回执->提交->提交序号 : 0));
        } catch (...) { /* 已核收，观察不参与裁决。 */ }
    }

    // 回执只保留至原反馈续办。任务、W、用途、等待边和排除集必须仍匹配。
    struct 反馈计算交接 {
        std::shared_ptr<const 新因果计算请求> 请求;
        std::shared_ptr<const 新因果计算回执> 回执;
    };
    std::map<std::uint64_t,反馈计算交接> 反馈计算组;

    bool 调度因果计算(稳定编码 T,新因果计算请求 p) {
        新任务工作请求 q;
        {
            std::lock_guard 锁(互斥);
            if (停止 || 已完成 || std::ranges::any_of(活动工作,[&](const auto& i){return i.请求.任务节点==T;}))
                return false;
            if (!下一工作编号 || 下一工作编号>=工作编号上界) throw std::logic_error("causal work id exhausted");
            q.工作编号=下一工作编号++;
        }
        q.种类=新任务工作种类::因果只读计算;
        q.任务节点=T;
        q.因果计算=std::make_shared<const 新因果计算请求>(std::move(p));
        using S=新任务工作接收状态;
        switch (提交普通工作(q).状态) {
        case S::已接收: case S::精确重复:return true;
        case S::任务已占用: case S::邮箱已满: case S::资源失败: case S::已停止接收:return false;
        default:throw std::logic_error("causal work rejected");
        }
    }

    std::optional<新任务因果提议可停止结果> 取反馈计算(
        const 新任务筹办反馈定位& 定位,新因果计算用途 用途,
        const std::vector<新因果任务等待边>& 边,std::stop_token 停) {
        const auto T=定位.任务节点;
        新因果计算请求 p{用途,定位.原工作.工作编号,0,边,{},{}};
        {
            auto 锁=获取因果提交锁(互斥,停);
            p.排除=筹办排除集已加锁(T.值);
            auto 已算=反馈计算组.extract(T.值);
            if (已算) {
                const auto& x=已算.mapped();
                if (x.请求->原工作号==p.原工作号 && x.请求->用途==用途
                    && x.请求->排除==p.排除 && x.请求->边==边)
                    return *x.回执->提议;
            }
        }
        调度因果计算(T,std::move(p));
        return {};
    }

    void 核收因果计算(const 工作占用& 占用) {
        const auto& w=占用.请求;
        const auto& r=占用.结果.get();
        const auto& p=*w.因果计算;
        const auto T=w.任务节点.值;
        const bool 取消=r.状态==新任务工作处理状态::停止取消 && 停止源.stop_requested();
        if (r.原请求!=w || (!取消 && (r.状态!=新任务工作处理状态::因果计算已返回 || !r.因果回执
            || r.因果回执->复核.has_value()!=p.等待.has_value()
            || r.因果回执->提议.has_value()==p.等待.has_value())))
            throw std::logic_error("causal work receipt mismatch");
        std::map<std::uint64_t,反馈计算交接> 待装;
        if (!取消 && !p.等待) 待装.emplace(T,反馈计算交接{w.因果计算,r.因果回执});
        if (工作线程->确认结果已接收(w.工作编号,w.任务节点)!=新任务工作操作状态::已完成)
            throw std::logic_error("causal work ack failed");
        std::lock_guard 锁(互斥);
        std::erase_if(活动工作,[&](const auto& i){return i.请求==w;});
        if (取消) return;
        if (p.等待) {
            const auto i=因果等待组.find(T);
            if (i==因果等待组.end() || i->second.定位.原工作.工作编号!=p.原工作号) return;
            auto& 等=i->second;
            if (等.依据!=*p.等待) { 等.复核待触发=true; return; }
            等.已算依据=w.因果计算;
            等.已算回执=r.因果回执;
        } else {
            // 已发布的子需求前缀仍须交回原反馈，位置变化由核收入口判定。
            // 不可在此丢弃回执而使旧反馈永远重投。
            反馈计算组.erase(T);
            反馈计算组.merge(待装);
        }
        变化.notify_all();
    }

    void 处理已完成工作(const 工作占用& 占用) noexcept {
        if (占用.请求.因果计算) {
            try { 核收因果计算(占用); }
            catch(const std::bad_alloc&) { 延后工作消费(); }
            catch(const std::exception& e) { 报告工程停止(e.what()); }
            catch(...) { 报告工程停止("因果计算核收异常"); }
            return;
        }
        if (占用.请求.学习查找 && (占用.请求.种类==新任务工作种类::查找方法
            || 占用.请求.种类==新任务工作种类::检查条件)) {
            try { 核收学习查找(占用); }
            catch (const std::bad_alloc&) { 延后工作消费(); }
            catch (const std::exception& e) { 报告工程停止(e.what()); }
            catch (...) { 报告工程停止("学习任务查找核收异常"); }
            return;
        }
        if (占用.请求.服务反馈) {
            try { 核收服务反馈(占用); }
            catch (const std::bad_alloc&) { 延后工作消费(); }
            catch (const std::exception& e) { 报告工程停止(e.what()); }
            catch (...) { 报告工程停止("服务反馈核收异常"); }
            return;
        }
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
        日志系统内部::学习交接计时::定位 计时定位(占用.请求.种类 == 新任务工作种类::检查条件 ? 占用.请求.工作编号 : 0, 占用.请求.任务节点.值);
        日志系统内部::学习交接计时::记(L"管理接手");
#endif
        [[maybe_unused]] int 读回失败行 = 0;
        try { if (收回本能执行工作(占用)) return; }
        catch (const std::bad_alloc&) { 延后工作消费(); return; }
        catch (...) { 报告工程停止("词典执行工作交接工程错误"); return; }
        if(占用.请求.种类==新任务工作种类::筹办来话模式段) {
            try {
                if(占用.来话停止移交&&占用.前置已读回) {
                    const auto ack=工作线程->确认结果已接收(占用.请求.工作编号,占用.请求.任务节点);
                    if(ack!=新任务工作操作状态::已完成&&ack!=新任务工作操作状态::无变化)
                        throw std::logic_error("inbound stop acknowledgement failed");
                    std::lock_guard 锁(互斥);
                    std::erase_if(活动工作,[&](const auto& w){return w.请求==占用.请求;});
                    调度待触发=true;变化.notify_all();return;
                }
                核收来话结果(占用.请求,占用.结果);
                return;
            }catch(const std::bad_alloc&){延后工作消费();return;}
            catch(const std::length_error&){延后工作消费();return;}
            catch(const std::exception& e){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"来话取材收件",L"工作收件失败",e.what());}
            catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"来话取材收件",L"未知收件异常");}
        }
        if(占用.请求.种类==新任务工作种类::筹办前置语言输入) {
            try {
                const auto r=占用.结果.get();
                if(r.原请求!=占用.请求||!占用.请求.前置语言输入||!r.前置语言输入
                    ||r.前置语言输入->原请求!=*占用.请求.前置语言输入
                    ||r.状态!=新任务工作处理状态::前置语言输入已返回
                    ||!任务服务->是前置语言材料父任务(占用.请求.任务节点))throw std::logic_error("material worker result identity corrupt");
                std::lock_guard 锁(互斥);
                const auto i=std::find_if(活动工作.begin(),活动工作.end(),[&](const auto& w){return w.请求==占用.请求;});
                if(i!=活动工作.end())i->前置已读回=r;
                变化.notify_all();return;
            }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"前置材料工作读回",L"原请求、父域或只读返回结构异常");}
        }
        if (占用.请求.种类 == 新任务工作种类::执行最终服务消费
            || 占用.请求.种类 == 新任务工作种类::执行任务贡献治理)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"普通任务工作回收", L"最终消费必须走专属领取和确认");
        if (收回结构依赖未就绪工作(占用)) return;
        if (收回来源已替代工作(占用)) return;
        try{if(收回未执行已满足工作(占用))return;}
        catch(const std::bad_alloc&){延后工作消费();return;}
        catch(...){报告工程停止("未执行已满足工作收束失败");return;}
        if (占用.请求.种类 == 新任务工作种类::读取任务调度材料) {
            处理调度扫描结果(占用);
            return;
        }
        if (占用.请求.种类 == 新任务工作种类::检测本能结果) {
            处理已完成结果检测(占用);
            return;
        }
        if (占用.请求.种类 == 新任务工作种类::执行本能动作
            || 占用.请求.种类 == 新任务工作种类::获取本能结果) {
            处理已完成执行工作(占用);
            return;
        }
        const auto 消费微秒=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        新任务筹办处理结果 处理;
        新任务方法选择结果 同次选择;
        处理.原工作 = 占用.请求;
        try {
            处理.工作结果 = 占用.结果.get();
            const auto& 返回 = *处理.工作结果;
            const bool 定义前提变化=是定义前提变化完整回执(返回,占用.请求);
            if((返回.状态==新任务工作处理状态::执行组织定义前提已变化
                ||(返回.执行组织交付&&返回.执行组织交付->状态==新任务执行组织状态::定义前提已变化))&&!定义前提变化) {
                报告工程停止("定义前提变化工作回执形状不完整");return;
            }
            bool 资源重入 = !定义前提变化 && 返回.原请求 == 占用.请求 && (
                (返回.方法召回 && !返回.方法召回->发布已尝试
                    && (返回.方法召回->状态 == 新任务治理方法召回状态::资源失败
                        || (返回.方法召回->方法查询
                            && 返回.方法召回->方法查询->状态 == 新方法操作状态::资源失败)))
                || (返回.条件筹办 && (返回.条件筹办->状态 == 新任务治理条件筹办状态::资源失败
                    || 返回.条件筹办->方法选择状态 == 新任务方法选择状态::资源失败
                    || std::any_of(返回.条件筹办->方法筹办组.begin(), 返回.条件筹办->方法筹办组.end(),
                        [](const auto& 方法) { return 方法.状态 == 新任务候选方法筹办状态::资源失败
                            || std::any_of(方法.条件结果组.begin(), 方法.条件结果组.end(),
                                [](const auto& 配对) { return 配对.状态 == 新任务方法条件项核验状态::资源失败; }); })))
                || (返回.条件子需求提议 && 返回.条件子需求提议->状态 == 新任务条件子需求提议状态::资源失败));
            if (资源重入||定义前提变化) {
                std::lock_guard 锁(互斥);
                if (!停止) 筹办延后重入.insert_or_assign(占用.请求.任务节点.值, 占用.请求);
                const auto 确认 = 工作线程->确认结果已接收(占用.请求.工作编号, 占用.请求.任务节点);
                if (确认 != 新任务工作操作状态::已完成) {
                    阻塞任务.insert(占用.请求.任务节点.值);
                    内部错误发生 = true;
                    停止源.request_stop(); 停止 = true;
                    return;
                }
                std::erase_if(活动工作, [&](const auto& 项) { return 项.请求.工作编号 == 占用.请求.工作编号; });
                下一工作消费时点 = std::chrono::steady_clock::now() + 等待时长(配置.资源重试间隔毫秒);
                调度待触发 = true;
                return;
            }
            if (处理.工作结果->原请求 != 占用.请求) {
                处理.状态 = 新任务筹办处理状态::内部错误;
            } else if (返回.状态 == 新任务工作处理状态::复合目标需自我确认
                || 返回.状态 == 新任务工作处理状态::内容结果定位未支持) {
                if (占用.请求.种类 != 新任务工作种类::查找方法 || !返回.复合目标提议) {
                    { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                } else {
                    处理.复合目标提议 = 任务服务->读取当前复合目标提议(占用.请求.任务节点).提议;
                    if (处理.复合目标提议->状态 == 新任务复合分解状态::结构依赖未就绪) {
                        (void)结构依赖未就绪已停止(L"读取当前复合目标提议", static_cast<int>(处理.复合目标提议->状态), 占用.请求.任务节点.值);
                        停止取消回收工作(占用); return;
                    }
                    if (处理.复合目标提议->状态 == 新任务复合分解状态::资源失败
                        || 处理.复合目标提议->状态 == 新任务复合分解状态::依赖未就绪) {
                        延后工作消费(); return;
                    }
                    const auto& 当前提议 = *处理.复合目标提议;
                    const auto& 原提议 = *返回.复合目标提议;
                    if (当前提议.任务节点 != 占用.请求.任务节点
                        || 原提议.任务节点 != 占用.请求.任务节点) {
                        { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                    } else if (当前提议.父需求节点 != 原提议.父需求节点
                        || 当前提议.父目标 != 原提议.父目标
                        || ((原提议.声明方法节点 || 当前提议.声明方法节点) && 当前提议 != 原提议)) {
                        处理.状态 = 新任务筹办处理状态::任务状态已变化;
                    } else if (返回.状态 == 新任务工作处理状态::复合目标需自我确认
                        && (当前提议.状态 == 新任务复合分解状态::已形成
                            || 当前提议.状态 == 新任务复合分解状态::分支待定)) {
                        处理.状态 = 新任务筹办处理状态::复合目标需自我确认;
                    } else if (返回.状态 == 新任务工作处理状态::内容结果定位未支持
                        && 当前提议.状态 == 新任务复合分解状态::叶子目标) {
                        处理.状态 = 新任务筹办处理状态::内容结果定位未支持;
                    } else {
                        处理.状态 = 新任务筹办处理状态::任务状态已变化;
                    }
                    if (处理.状态 == 新任务筹办处理状态::内容结果定位未支持) {
                        if (!返回.方法召回 || !返回.方法召回->内容学习发现) {
                            { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                        } else {
                            const auto 当前 = 任务服务->查询内容叶方法学习发现(占用.请求.任务节点);
                            if (当前.状态 == 新任务内容学习发现状态::结构依赖未就绪) {
                                (void)结构依赖未就绪已停止(L"查询内容叶方法学习发现", static_cast<int>(当前.状态), 占用.请求.任务节点.值);
                                停止取消回收工作(占用); return;
                            }
                            if (当前.状态 == 新任务内容学习发现状态::资源失败
                                || 当前.状态 == 新任务内容学习发现状态::查询未完成) {
                                延后工作消费(); return;
                            }
                            const auto& 原发现 = *返回.方法召回->内容学习发现;
                            if (当前.状态 != 新任务内容学习发现状态::已形成 || !当前.发现
                                || *当前.发现 != 原发现
                                || 原发现.任务节点 != 占用.请求.任务节点
                                || 原发现.来源需求节点 != 处理.复合目标提议->父需求节点
                                || 原发现.来源目标 != 处理.复合目标提议->父目标)
                                处理.状态 = 新任务筹办处理状态::任务状态已变化;
                        }
                    }
                }
            } else if (返回.状态 == 新任务工作处理状态::组织能力暂不支持) {
                处理.状态 = 占用.请求.种类 == 新任务工作种类::检查条件
                    && 返回.执行组织交付
                    && 返回.执行组织交付->状态 == 新任务执行组织状态::增补结构暂不支持
                    && !返回.条件筹办 && !返回.条件子需求提议
                    ? 新任务筹办处理状态::组织能力暂不支持
                    : 新任务筹办处理状态::独立读回失败;
            } else if (占用.请求.种类 != 新任务工作种类::检查条件
                && 处理.工作结果->条件子需求提议) {
                { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
            } else if (占用.请求.种类 == 新任务工作种类::检查条件
                && 处理.工作结果->状态
                    == 新任务工作处理状态::已完成条件筹办) {
                处理.条件筹办 = 处理.工作结果->条件筹办;
                if (处理.条件筹办 && 处理.条件筹办->任务节点 != 占用.请求.任务节点) {
                    { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                } else if (!处理.条件筹办
                    || 条件筹办有结构错误(*处理.条件筹办)
                    || 处理.条件筹办->状态
                        != 新任务治理条件筹办状态::已完成
                    || (!处理.条件筹办->候选已完整核验
                        && !条件筹办为业务等待(*处理.条件筹办))) {
                    { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                } else {
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
                    日志系统内部::学习交接计时::记(L"管理独读开始");
#endif
                    处理.独立条件筹办 = 任务服务->核收本次条件(占用.请求.工作编号,
                        占用.请求.任务节点,处理.工作结果->本次条件依据,*处理.条件筹办,&同次选择);
                    处理.工作结果->本次条件依据.reset();
                    try {
                        const auto& r=*处理.工作结果;
                        std::wostringstream 文;
                        文<<L"T="<<占用.请求.任务节点.值<<L" W="<<占用.请求.工作编号
                          <<L" 普通条件核收="<<int(处理.独立条件筹办->状态)
                          <<L" 排队微秒="<<(占用.检查派发时 ? r.开工时-占用.检查派发时 : -1)
                          <<L" 组织微秒="<<r.组织时-r.开工时<<L" 筹办微秒="<<r.筹办时-r.组织时
                          <<L" 提议及发布微秒="<<r.交回时-r.筹办时<<L" 待收微秒="<<消费微秒-r.交回时
                          <<L" 条件核收微秒="<<新任务工作处理结果::单调微秒()-消费微秒;
                        (void)记录运行日志(L"任务管理线程",L"普通条件核收计时",文.str());
                    } catch (...) { /* 诊断不得改变核收结果。 */ }
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
                    日志系统内部::学习交接计时::记(L"管理独读返回");
#endif
                    // 结构依赖未就绪改在边界判定（DEP-READY-WAKE A），不再按“尚未初始化”延后轮询。
                    if (处理.独立条件筹办->状态 == 新任务治理条件筹办状态::结构依赖未就绪) {
                        (void)结构依赖未就绪已停止(L"筹办任务条件和参数", static_cast<int>(处理.独立条件筹办->状态), 占用.请求.任务节点.值);
                        停止取消回收工作(占用); return;
                    }
                    if (处理.独立条件筹办->状态 == 新任务治理条件筹办状态::资源失败) {
                        延后工作消费();
                        return;
                    }
                    处理.状态 = 条件筹办有结构错误(*处理.独立条件筹办)
                        || 处理.独立条件筹办->任务节点 != 占用.请求.任务节点
                        ? 新任务筹办处理状态::独立读回失败
                        : 处理.独立条件筹办->状态
                            == 新任务治理条件筹办状态::任务状态已变化
                        ? 新任务筹办处理状态::任务状态已变化
                        : (处理.独立条件筹办->状态
                                == 新任务治理条件筹办状态::已完成
                            && (处理.独立条件筹办->候选已完整核验
                                || 条件筹办为业务等待(*处理.独立条件筹办))
                            ? 新任务筹办处理状态::条件筹办已完成
                            : (处理.独立条件筹办->状态 == 新任务治理条件筹办状态::已完成
                                ? 新任务筹办处理状态::任务状态已变化
                                : 新任务筹办处理状态::独立读回失败));
                    if (处理.状态 == 新任务筹办处理状态::条件筹办已完成) {
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
                        日志系统内部::学习交接计时::记(L"管理子提议开始");
#endif
                        处理.独立子需求提议 = 任务服务->提议任务条件子需求(
                            占用.请求.任务节点);
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
                        日志系统内部::学习交接计时::记(L"管理子提议返回");
#endif
                        if (处理.独立子需求提议->状态 == 新任务条件子需求提议状态::结构依赖未就绪) {
                            (void)结构依赖未就绪已停止(L"提议任务条件子需求", static_cast<int>(处理.独立子需求提议->状态), 占用.请求.任务节点.值);
                            停止取消回收工作(占用); return;
                        }
                        if (处理.独立子需求提议->状态 == 新任务条件子需求提议状态::资源失败) {
                            延后工作消费();
                            return;
                        }
                        if (!处理.工作结果->条件子需求提议
                            || 处理.工作结果->条件子需求提议->任务节点 != 占用.请求.任务节点
                            || 处理.工作结果->条件子需求提议->状态 == 新任务条件子需求提议状态::结构不一致
                            || 处理.独立子需求提议->任务节点 != 占用.请求.任务节点
                            || 处理.独立子需求提议->状态 == 新任务条件子需求提议状态::结构不一致) {
                            { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                        } else if (处理.独立子需求提议->状态 == 新任务条件子需求提议状态::任务状态已变化
                            || 处理.独立子需求提议->状态 == 新任务条件子需求提议状态::来源已变化) {
                            处理.状态 = 新任务筹办处理状态::任务状态已变化;
                        } else {
                            const auto& 当前提议 = *处理.独立子需求提议;
                            const auto& 原提议 = *处理.工作结果->条件子需求提议;
                            // 尚未交给self的提议按当前缺项推进，只固定已经明确的父目标。
                            if (有效(原提议.父需求节点) && 有效(当前提议.父需求节点)
                                && (当前提议.父需求节点 != 原提议.父需求节点
                                    || 当前提议.父需求目标存在节点 != 原提议.父需求目标存在节点
                                    || 当前提议.父需求目标 != 原提议.父需求目标))
                                处理.状态 = 新任务筹办处理状态::任务状态已变化;
                        }
                    }
                }
            } else if (处理.工作结果->状态
                    == 新任务工作处理状态::已发布有候选
                || 处理.工作结果->状态
                    == 新任务工作处理状态::已发布完整无候选) {
                if (!处理.工作结果->方法召回
                    || !处理.工作结果->方法召回->候选材料节点) {
                    { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                } else {
                    处理.独立消费 = 任务服务->消费任务方法候选(
                        占用.请求.任务节点,
                        *处理.工作结果->方法召回->候选材料节点);
                    if (处理.独立消费->状态 == 新任务治理候选消费状态::资源失败
                        || 处理.独立消费->读回.状态 == 新任务治理候选读回状态::资源失败) {
                        延后工作消费();
                        return;
                    }
                    switch (处理.独立消费->状态) {
                    case 新任务治理候选消费状态::已进入条件检查:
                        处理.状态 = 新任务筹办处理状态::有候选并进入条件检查;
                        break;
                    case 新任务治理候选消费状态::已进入等待条件:
                        处理.状态 = 新任务筹办处理状态::完整无候选并进入等待;
                        break;
                    case 新任务治理候选消费状态::任务状态已变化:
                        处理.状态 = 新任务筹办处理状态::任务状态已变化;
                        break;
                    case 新任务治理候选消费状态::读回失败:
                    case 新任务治理候选消费状态::尚未初始化:
                        { 处理.状态 = 新任务筹办处理状态::独立读回失败; 读回失败行 = __LINE__; }
                        break;
                    case 新任务治理候选消费状态::状态写入失败:
                    case 新任务治理候选消费状态::资源失败:
                        处理.状态 = 新任务筹办处理状态::状态推进失败;
                        break;
                    }
                }
            } else if (处理.工作结果->状态
                == 新任务工作处理状态::任务状态已变化) {
                处理.状态 = 新任务筹办处理状态::任务状态已变化;
            } else if (处理.工作结果->状态
                == 新任务工作处理状态::停止取消) {
                处理.状态 = 新任务筹办处理状态::停止取消;
            } else {
                处理.状态 = 新任务筹办处理状态::工作未完成;
            }
        } catch (const std::bad_alloc&) {
            延后工作消费();
            return;
        } catch (...) {
            处理.状态 = 新任务筹办处理状态::内部错误;
        }

        try {
        if (处理.状态 == 新任务筹办处理状态::完整无候选并进入等待
            || (处理.状态 == 新任务筹办处理状态::条件筹办已完成
                && 处理.独立条件筹办
                && 处理.独立条件筹办->方法选择状态 == 新任务方法选择状态::无适用结果)) {
            // 方法优先；只有正式直接查找无适用结果后，才进入因果路径。
                治理分段计时::记(L"候选独立消费",占用.请求.任务节点.值);
            处理.因果子需求提议 = 任务服务->提议任务因果子需求(
                占用.请求.任务节点, 读取因果等待边内部(), 占用.请求.筹办排除);
                治理分段计时::记(L"首次因果提议",占用.请求.任务节点.值);
            if(处理.因果子需求提议->状态==新任务因果子需求提议状态::资源延后) {
                延后工作消费();return;
            }
        }
        // R111（v0.3 §5.4第9项）：挂起依据仍在时，条件、复合、因果都排除后再无可用候选，
        // 任务留在“子需求不合法”（不改写为等待条件、不反馈自我），等方法知识变化再筹办。
        if (!占用.请求.筹办排除.空()) {
            bool 无可用候选 = false;
            if (处理.状态 == 新任务筹办处理状态::完整无候选并进入等待) {
                const auto& 因果 = 处理.因果子需求提议;
                无可用候选 = !因果 || (因果->子需求项组.empty() && 因果->继续推进任务组.empty()
                    && 因果->来源前驱前端组.empty() && !读取唯一筹办来源行动请求(*因果)
                    && 因果->状态 != 新任务因果子需求提议状态::路径待选择
                    && 因果->状态 != 新任务因果子需求提议状态::材料已变化
                    && 因果->状态 != 新任务因果子需求提议状态::能力未支持);
            } else if (处理.状态 == 新任务筹办处理状态::复合目标需自我确认 && 处理.复合目标提议) {
                const auto& 复合 = 占用.请求.筹办排除.复合分解组;
                无可用候选 = std::any_of(复合.begin(), 复合.end(), [&](const auto& 已排除) {
                    return 新任务复合分解同一(已排除, *处理.复合目标提议); });
            }
            if (无可用候选) {
                const auto 写入 = 任务服务->迁移任务状态(占用.请求.任务节点, 新任务状态::子需求不合法,
                    {新任务状态迁移原因种类::子需求不合法重筹办无可用候选, {}});
                if (写入 == 新任务操作状态::资源失败) { 延后工作消费(); return; }
                if (写入 == 新任务操作状态::已修改 || 写入 == 新任务操作状态::无变化) {
                    const auto 确认 = 工作线程->确认结果已接收(占用.请求.工作编号, 占用.请求.任务节点);
                    std::lock_guard 锁(互斥);
                    if (确认 != 新任务工作操作状态::已完成) {
                        内部错误发生 = true;
                        停止源.request_stop(); 停止 = true;
                        return;
                    }
                    std::erase_if(活动工作, [&](const auto& 当前) {
                        return 当前.请求.工作编号 == 占用.请求.工作编号; });
                    const auto 任务值 = 占用.请求.任务节点.值;
                    清除筹办控制记录已加锁(任务值);
                    调度材料.erase(任务值);
                    子需求不合法待重筹办.erase(任务值);
                    子需求不合法等方法知识.insert(任务值);
                    调度待触发 = true;
                    变化.notify_all();
                    return;
                }
                // 任务状态已变化等：按既有路径收束本次筹办结果。
            }
        }
        const auto 等待任务 = 处理.状态 == 新任务筹办处理状态::完整无候选并进入等待
            ? 任务服务->获取任务(占用.请求.任务节点) : std::optional<新任务信息>{};
        if (处理.状态 == 新任务筹办处理状态::完整无候选并进入等待 && !等待任务) {
            延后工作消费();
            return;
        }
        const bool 旧筹办已变化 = 处理.状态 == 新任务筹办处理状态::任务状态已变化;
        const bool 需要反馈 = 处理.状态 != 新任务筹办处理状态::有候选并进入条件检查
            && 处理.状态 != 新任务筹办处理状态::停止取消 && !旧筹办已变化;
        const bool 业务等待 = 处理.状态 == 新任务筹办处理状态::工作未完成
            && 处理.条件筹办 && 条件筹办为业务等待(*处理.条件筹办);
        const bool 技术失败 = (处理.状态 == 新任务筹办处理状态::工作未完成 && !业务等待)
            || 处理.状态 == 新任务筹办处理状态::独立读回失败
            || 处理.状态 == 新任务筹办处理状态::状态推进失败
            || 处理.状态 == 新任务筹办处理状态::内部错误;
        // 所有可分配的记录在ack之前预留，已接受工作不能因分配失败丢失future。
        {
            std::lock_guard 锁(互斥);
            最近筹办结果.try_emplace(占用.请求.任务节点.值);
            if (需要反馈) 待反馈任务.insert(占用.请求.任务节点.值);
            if(技术失败)治理分段计时::记(L"筹办硬阻塞状态",static_cast<std::uint64_t>(处理.状态));
            if (技术失败) 阻塞任务.insert(占用.请求.任务节点.值);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
            if (占用.请求.种类 == 新任务工作种类::检查条件) try {
                const auto& 条件 = 处理.独立条件筹办 ? 处理.独立条件筹办 : 处理.条件筹办;
                std::wostringstream 文本;
                文本 << L"任务=" << 占用.请求.任务节点.值 << L" 处理状态=" << static_cast<int>(处理.状态)
                     << L" 工作处理状态=" << (处理.工作结果 ? static_cast<int>(处理.工作结果->状态) : -1)
                     << L" 条件筹办=" << (条件 ? static_cast<int>(条件->状态) : -1)
                     << L" 方法选择=" << (条件 && 条件->方法选择状态 ? static_cast<int>(*条件->方法选择状态) : -1)
                     << L" 旧筹办已变化=" << 旧筹办已变化 << L" 需要反馈=" << 需要反馈;
                (void)调试日志<调试切片::PARAM_BINDING>(L"筹办结果", L"检查条件完成", 文本.str());
            } catch (...) {}
#endif
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
            if (技术失败) try {
                std::wostringstream 文本;
                文本 << L"任务=" << 占用.请求.任务节点.值 << L" 工作种类=" << static_cast<int>(占用.请求.种类)
                     << L" 处理状态=" << static_cast<int>(处理.状态)
                     << L" 工作处理状态=" << (处理.工作结果 ? static_cast<int>(处理.工作结果->状态) : -1)
                     << L" 召回状态=" << (处理.工作结果 && 处理.工作结果->方法召回 ? static_cast<int>(处理.工作结果->方法召回->状态) : -1)
                     << L" 条件筹办=" << (处理.条件筹办 ? static_cast<int>(处理.条件筹办->状态) : -1)
                     << L" 方法选择=" << (处理.条件筹办 && 处理.条件筹办->方法选择状态 ? static_cast<int>(*处理.条件筹办->方法选择状态) : -1)
                     << L" 已完整核验=" << (处理.条件筹办 ? 处理.条件筹办->候选已完整核验 : false) << L" 读回失败行=" << 读回失败行;
                (void)调试日志<调试切片::PARAM_BINDING>(L"筹办结果", L"技术失败入阻塞", 文本.str());
            } catch (...) {}
#endif
            if ((占用.请求.种类 == 新任务工作种类::检查条件
                    || 处理.复合目标提议) && !旧筹办已变化)
                筹办阻塞任务.insert(占用.请求.任务节点.值);
            // 因果派生期间来源材料已变化：尚未取得本次因果材料，不是无方法；登记每轮复核的
            // “需求材料未到”，由等待复核重新筹办（“尚无方法”等待只在能力知识变化时复核）。
            if (等待任务) 登记等待来源已加锁(*等待任务,
                处理.因果子需求提议 && 处理.因果子需求提议->状态 == 新任务因果子需求提议状态::材料已变化
                    ? 新任务等待原因::需求材料未到 : 新任务等待原因::尚无方法, 占用.请求);
        }
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
        日志系统内部::学习交接计时::记(L"管理确认开始");
#endif
        const auto 确认 = 工作线程->确认结果已接收(
            占用.请求.工作编号, 占用.请求.任务节点);
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
        日志系统内部::学习交接计时::时点 管理发布点;
#endif
        std::unique_lock 锁(互斥);
        const auto 位置 = std::find_if(活动工作.begin(), 活动工作.end(),
            [&](const auto& 当前) {
                return 当前.请求.工作编号 == 占用.请求.工作编号;
            });
        if (确认 != 新任务工作操作状态::已完成) {
            处理.状态 = 新任务筹办处理状态::内部错误;
            内部错误发生 = true;
            停止源.request_stop(); 停止 = true;
            return;
        }
        if (位置 != 活动工作.end()) 活动工作.erase(位置);
            for (auto& x:待推进表达任务) if (x.任务==占用.请求.任务节点) {
                x.同次选择.reset();
                if (处理.状态==新任务筹办处理状态::条件筹办已完成 && 同次选择.状态==新任务方法选择状态::已选定
                    && 同次选择.任务节点==x.任务 && 同次选择.本能采用)
                    x.同次选择.emplace(std::move(同次选择));
                if (处理.状态==新任务筹办处理状态::有候选并进入条件检查 || 旧筹办已变化) x.可推进时点={};
                try {
                    const auto& c=处理.独立条件筹办 ? 处理.独立条件筹办 : 处理.条件筹办;
                    const auto& r=处理.工作结果;
                    std::wostringstream 文;
                    文<<L"T="<<x.任务.值<<L" 工作="<<占用.请求.工作编号<<L" 种类="<<int(占用.请求.种类)
                        <<L" 状态="<<int(处理.状态)<<L" 工作返回="<<(r ? int(r->状态) : -1);
                    if (r && r->方法召回) {
                        const auto& m=*r->方法召回;
                        文<<L" 召回="<<int(m.状态)<<L" 发表="<<(m.发布结果 ? int(m.发布结果->状态) : -1);
                        文<<L" 入队微秒="<<x.入队微秒<<L" 就绪微秒="<<x.就绪微秒<<L" 派发微秒="<<x.派发微秒
                          <<L" 消费微秒="<<消费微秒<<L" 核收微秒="<<std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
                    }
                    if (c) {
                        文<<L" 条件="<<int(c->状态)<<L" 选择="<<(c->方法选择状态 ? int(*c->方法选择状态) : -1);
                        for (const auto& a:c->方法筹办组)
                            文<<L" 方法="<<a.方法节点.值<<L" 条件状态="<<int(a.状态)<<L" 实参="<<a.参数绑定组.size();
                    }
                    (void)记录运行日志(L"任务管理",L"普通筹办",文.str());
                } catch (...) { /* 诊断失败不影响已确认的工作。 */ }
            }
        最近筹办结果[占用.请求.任务节点.值] = std::move(处理);
#ifdef HY_EGO_DEBUG_LOG_LEARNING_HANDOFF
        管理发布点.取(L"管理反馈发布");
#endif
        if (!需要反馈) 待反馈任务.erase(占用.请求.任务节点.值);
        调度待触发 = true;
        变化.notify_all();
        锁.unlock();
        // 池已确认、活动工作已撤下，按本次发布的原工作先通知自我。待反馈仍由裁决收口，周期重试保留。
        if (需要反馈) 尝试反馈筹办结果(&占用.请求);
        } catch (const std::bad_alloc&) { 延后工作消费(); }
        catch (...) { 报告工程停止("筹办工作结果交接失败"); }
    }

    void 尝试复核因果等待() noexcept {
        try {
            const auto 停止令牌=停止源.get_token();
            检查因果提交停止(停止令牌);
            bool 仅外设 = false;
            std::vector<std::pair<std::uint64_t, 因果等待记录>> 批次;
            {
                auto 锁=获取因果提交锁(互斥,停止令牌); 治理分段计时::记(L"等因果批次锁",0);
                if (停止 || 已完成) return;
                const auto 此刻 = std::chrono::steady_clock::now();
                仅外设 = 此刻 < 下一因果复核时点;
                if (仅外设 && !std::ranges::any_of(因果等待组,
                    [](const auto& 项) { return 项.second.外设提前复核 || 项.second.已算回执; })) return;
                if (!仅外设) 下一因果复核时点 = 此刻 + 等待时长(配置.调度复核间隔毫秒);
            }
            std::optional<复核限频守卫> 限频;
            if (!仅外设) 限频.emplace(*this, 下一因果复核时点);
            std::uint64_t 批次代次 = 0; // DEP-READY-WAKE B：先读代次，再做本批领域读取。
            {
                auto 锁=获取因果提交锁(互斥,停止令牌); 治理分段计时::记(L"等因果登记锁",0);
                if (停止 || 已完成) return;
                批次代次 = 就绪代次;
                for (auto& [任务值,原记录] : 因果等待组) {
                    检查因果提交停止(停止令牌);
                    if (原记录.已算回执) {
                        因果等待记录 副本;
                        副本.定位=原记录.定位;副本.回执=原记录.回执;副本.依据=原记录.依据;
                        副本.子需求已承接=原记录.子需求已承接;副本.来源已变化=原记录.来源已变化;
                        副本.已算依据=原记录.已算依据;副本.已算回执=原记录.已算回执;
                        批次.emplace_back(任务值,std::move(副本));
                        原记录.已算回执.reset();
                        原记录.已算依据.reset();
                        continue; // 不消费取材期间到达的新触发。
                    }
                    if (std::ranges::any_of(活动工作,[&](const auto& x){
                        return x.请求.因果计算 && x.请求.任务节点.值==任务值;
                    })) continue;
                    if (仅外设 && !原记录.外设提前复核) continue;
                    // 工作线程已完成的复核也服从同一限频规则。就绪、外设和未收口的复查均不受限。
                    if (!原记录.复核待触发 && !原记录.外设提前复核
                        && std::chrono::steady_clock::now()<原记录.下次定时复核) continue;
                    const bool 仅定时 = !原记录.复核待触发 && !原记录.外设提前复核
                        && !原记录.来源已变化 && 因果依赖已登记已加锁(任务值,原记录.定位);
                [[maybe_unused]] const bool 外设触发 = 原记录.外设提前复核;
                    原记录.外设提前复核 = false;
                    // 缺正式服务对象的原任务保留定时复核，也接收同一特征的就绪事件。
                    if (!原记录.复核待触发 && !(原记录.依据.子需求节点组.empty()
                            && 原记录.依据.待推进任务组.empty()
                            && (!因果依赖已登记已加锁(任务值, 原记录.定位)
                                || 是持续服务任务缺登记对象(原记录.依据.采用依据.请求)))) continue;
                    // 取出即消费：复核期间到达的新触发会重新置位，不被本轮吃掉。
                治理分段计时::记(外设触发 ? L"因果外设触发" : 仅定时 ? L"因果到期触发"
                    : 原记录.复核待触发 ? L"因果待办触发" : L"因果未登记触发",任务值);
                    原记录.复核待触发 = false;
                    因果等待记录 复制;
                    复制.定位=原记录.定位;复制.回执=原记录.回执;复制.依据=原记录.依据;
                    复制.子需求已承接=原记录.子需求已承接;复制.来源已变化=原记录.来源已变化;
                    if (仅定时) 复制.定时前读=原记录.定时前读;
                    批次.emplace_back(任务值,std::move(复制));
                    检查因果提交停止(停止令牌);
                }
            }
            for (auto& [任务值, 记录] : 批次) {
                检查因果提交停止(停止令牌); 治理分段计时::记(L"因果批次准备",任务值);
                // 调用者持manager锁；不跨owner。真实返回只能接回原始同一等待记录。
                const auto 定位原记录已加锁=[&]() -> 因果等待记录& {
                    const auto 位置=因果等待组.find(任务值);
                    if(位置==因果等待组.end()||任务值!=记录.定位.任务节点.值
                        ||位置->second.定位!=记录.定位||位置->second.回执!=记录.回执
                        ||位置->second.依据!=记录.依据
                        ||位置->second.子需求已承接.size()!=记录.依据.子需求节点组.size()
                        ||位置->second.子需求承接进度.size()!=记录.依据.子需求节点组.size())
                        throw std::logic_error("因果承接返回的等待记录身份已改变");
                    return 位置->second;
                };
                // 本轮未做完（承接未收口、材料暂不可用、资源失败）：置回触发，下一周期重做。
                const auto 置回触发=[&]() {
                    std::lock_guard 锁(互斥);
                    const auto 位置=因果等待组.find(任务值);
                    if(位置!=因果等待组.end()&&位置->second.定位==记录.定位&&位置->second.回执==记录.回执)
                        位置->second.复核待触发=true;
                };
                // DEP-READY-WAKE B：结论为继续等待时登记因果依赖等待；本批读取期间代次已变则置回触发
                // 立即再复核；取不到依赖键时置回触发保底（不应出现：键组总含父目标与方法知识）。
                const auto 登记因果依赖等待=[&](std::vector<新任务依赖键> 键组) {
                    std::lock_guard 锁(互斥);
                    const auto 位置=因果等待组.find(任务值);
                    if(位置==因果等待组.end()||位置->second.定位!=记录.定位||位置->second.回执!=记录.回执)return;
                    依赖等待项 项;
                    项.键组=std::move(键组);项.登记代次=记录.已算依据 ? 记录.已算依据->取材代次 : 批次代次;项.因果定位=记录.定位;
                治理分段计时::记(项.登记代次 == 就绪代次 ? L"因果登记同代" : L"因果登记跨代",任务值);
                    const auto 登记 = 登记依赖等待已加锁(任务值,依赖等待种类::因果,std::move(项));
                    if(登记!=依赖登记结果::已登记) {
                        治理分段计时::记(登记==依赖登记结果::无依赖键 ? L"因果无键" : L"因果需补读",任务值);
                        位置->second.复核待触发=true;
                    }
                    else if (记录.已算回执) {
                        auto& 等=位置->second;
                        const auto& 回=记录.已算回执->复核;
                        const auto 用时=记录.已算回执->复核用时;
                        if (回 && 回->fresh提议 && 回->状态==新任务因果复核状态::仍等条件 && 等.监听) {
                            等.定时前读=std::shared_ptr<const 新任务因果子需求提议>(记录.已算回执,&*回->fresh提议);
                            等.上次完整复核用时=用时;
                        } else if (!记录.已算依据 || !记录.已算依据->定时前读) {
                            等.定时前读.reset();
                            等.上次完整复核用时={};
                        }
                        // 核同未变时延续同一完整复核的限频基准。就绪、外设及跨代仍立即触发。
                        等.下次定时复核=复核后时点(std::chrono::steady_clock::now(),
                            (std::max)(用时,等.上次完整复核用时));
                    }
                };
                {
                    // 已发布D不能因自身被扫描建立T而跳过交接；合法变化由任务owner核验。
                    // 真正来源过期时仍保留已发布身份，随后转入原任务重新筹办。
                    for (std::size_t i = 0; i < 记录.依据.子需求节点组.size(); ++i) {
                        检查因果提交停止(停止令牌);
                        if (记录.子需求已承接[i]) continue;
                        if (记录.来源已变化 && 记录.依据.来源前端
                            && std::any_of(记录.回执.项组.begin(), 记录.回执.项组.end(), [&](const auto& 项) {
                                检查因果提交停止(停止令牌);
                                return 项.来源前驱模板 && 项.需求节点 == 记录.依据.子需求节点组[i];
                            }))
                            continue; // 过期来源只保存真实G/R，不能据此许可新T。
                        { auto 锁=获取因果提交锁(互斥,停止令牌); if (停止 || 已完成) return; }
                        auto 候选回执=std::make_shared<新任务治理承接结果>();
                        检查因果提交停止(停止令牌);
                        治理分段计时::记(L"因果子需求承接前",任务值);
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
                        记录管理因果阶段(L"已确认因果子需求承接前", 记录.定位.任务节点, 记录.依据.子需求节点组[i]);
#endif
                        auto 承接读取 = 任务服务->承接已确认因果子需求(
                            记录.依据.采用依据,记录.依据.子需求节点组[i],停止令牌);
                        if(std::holds_alternative<新任务因果读取取消>(承接读取))return;
                        auto* 正常承接=std::get_if<新任务治理承接结果>(&承接读取);
                        if(!正常承接)throw std::logic_error("因果承接variant无合法分支");
                        *候选回执=std::move(*正常承接);
                        因果承接回执指针 本次回执=std::move(候选回执);
                        const auto& 承接=*本次回执;
                        const bool 承接成功=承接.状态==新任务治理承接状态::已读回
                            ||承接.状态==新任务治理承接状态::已重新启用
                            ||承接.状态==新任务治理承接状态::既有终结任务
                            ||承接.状态==新任务治理承接状态::需求当前已满足;
                        {
                            // 此保存区不响应stop、不分配节点、不复制DTO。先保存本次，再核身份，最后增空历史槽。
                            std::lock_guard 锁(互斥);
                            auto& 正式=定位原记录已加锁();
                            if(i>=正式.子需求承接进度.size())throw std::logic_error("因果承接进度索引越界");
                            auto& 进度=正式.子需求承接进度[i];进度.最近本次回执=本次回执;
                            const auto D=记录.依据.子需求节点组[i];
                            if(承接.需求节点!=D)throw std::logic_error("因果承接回执需求身份不一致");
                            if(进度.已证任务与虚拟存在.has_value()!=static_cast<bool>(进度.身份依据回执)
                                ||(!进度.已证任务与虚拟存在&&(进度.任务副本依据回执||进度.虚拟存在副本依据回执
                                    ||进度.激活尝试依据回执||进度.激活生效依据回执)))
                                throw std::logic_error("因果承接历史身份与依据不闭合");
                            因果承接身份 本次身份;
                            const auto 核入本次身份=[&](稳定编码 T,稳定编码 Vt) {
                                if(!有效(T)||!有效(Vt)||(本次身份&&*本次身份!=std::pair{T,Vt}))
                                    throw std::logic_error("因果承接回执内部任务身份冲突");
                                本次身份=std::pair{T,Vt};
                            };
                            if(承接.建立结果&&(承接.建立结果->状态==新任务操作状态::已建立
                                ||承接.建立结果->状态==新任务操作状态::已复用)) {
                                if(!承接.建立结果->任务节点||!承接.建立结果->任务虚拟存在节点)
                                    throw std::logic_error("因果承接成功建立缺少任务身份");
                                核入本次身份(*承接.建立结果->任务节点,*承接.建立结果->任务虚拟存在节点);
                            }
                            if(承接.任务) {
                                if(!任务服务->需求属于任务服务集(承接.任务->节点,D))throw std::logic_error("因果承接任务副本需求不一致");
                                核入本次身份(承接.任务->节点,承接.任务->任务虚拟存在节点);
                            }
                            if(进度.已证任务与虚拟存在&&本次身份&&*进度.已证任务与虚拟存在!=*本次身份)
                                throw std::logic_error("因果承接跨次任务身份冲突");
                            const auto 锚定=进度.已证任务与虚拟存在 ? 进度.已证任务与虚拟存在 : 本次身份;
                            if(承接.虚拟存在&&锚定&&(承接.虚拟存在->节点!=锚定->second
                                ||承接.虚拟存在->任务节点!=锚定->first))
                                throw std::logic_error("因果承接虚拟存在身份冲突");
                            if(承接成功&&(!承接.任务||!承接.虚拟存在||!锚定))
                                throw std::logic_error("因果承接成功缺少完整任务读回");
                            switch(承接.状态) {
                            case 新任务治理承接状态::已读回:case 新任务治理承接状态::已重新启用:
                            case 新任务治理承接状态::既有终结任务:case 新任务治理承接状态::需求当前已满足:
                            case 新任务治理承接状态::尚未初始化:case 新任务治理承接状态::需求不存在:
                            case 新任务治理承接状态::任务操作未完成:case 新任务治理承接状态::读回不一致:
                            case 新任务治理承接状态::资源失败:break;
                            default:throw std::logic_error("因果子需求承接状态未知");
                            }
                            if(承接.写入已尝试&&!进度.写入尝试依据回执)进度.写入尝试依据回执=本次回执;
                            if(!进度.已证任务与虚拟存在&&本次身份) {
                                进度.已证任务与虚拟存在=本次身份;进度.身份依据回执=本次回执;
                            }
                            if(锚定&&承接.任务&&!进度.任务副本依据回执)进度.任务副本依据回执=本次回执;
                            if(锚定&&承接.虚拟存在&&!进度.虚拟存在副本依据回执)进度.虚拟存在副本依据回执=本次回执;
                            if(锚定&&承接.任务&&承接.重新启用结果) {
                                if(!进度.激活尝试依据回执)进度.激活尝试依据回执=本次回执;
                                if((*承接.重新启用结果==新任务操作状态::已修改||*承接.重新启用结果==新任务操作状态::无变化)
                                    &&!进度.激活生效依据回执)进度.激活生效依据回执=本次回执;
                            }
                            if(承接成功) {
                                正式.子需求已承接[i]=true;记录.子需求已承接[i]=true;
                                调度待触发=true;变化.notify_all();
                            }
                        }
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
                        记录管理因果阶段(L"已确认因果子需求承接后", 记录.定位.任务节点, 记录.依据.子需求节点组[i],
                            因果承接诊断状态名(承接.状态), 承接.任务 ? std::optional{承接.任务->节点} : std::nullopt);
#endif
                        if (承接.状态 == 新任务治理承接状态::需求不存在) {
                            // 子需求被并发删除属内部世界正常变化：视同来源已变化，走既有重新筹办路径。
                            std::lock_guard 锁(互斥);
                            定位原记录已加锁().来源已变化 = true;
                            记录.来源已变化 = true;
                            continue;
                        }
                        if (承接.状态 == 新任务治理承接状态::读回不一致)
                            throw std::logic_error("因果子需求承接正式身份不一致");
                        检查因果提交停止(停止令牌);
                        if(!承接成功)continue;
                    }
                    if (!记录.来源已变化
                        && !std::all_of(记录.子需求已承接.begin(), 记录.子需求已承接.end(), [&](bool x) {
                            检查因果提交停止(停止令牌);return x;
                        })) {
                        置回触发();
                        continue;
                    }
                }
                // 包含零子D等待；每次由正式事实判断，不依赖方法选择或单条唤醒消息。
                治理分段计时::记(L"承接因果子需求",任务值);
                检查因果提交停止(停止令牌);
                const auto 边=读取因果等待边内部(nullptr,停止令牌);
                治理分段计时::记(L"读等待边",任务值);
                if (!记录.已算回执) {
                    try {
                        if (!调度因果计算(记录.定位.任务节点,{新因果计算用途::等待复核,
                            记录.定位.原工作.工作编号,批次代次,边,{},记录.依据,记录.定时前读})) 置回触发();
                    } catch (...) {置回触发();throw;}
                    治理分段计时::记(L"派因果复核",任务值);
                    continue;
                }
                if (记录.已算依据->边!=边 || *记录.已算依据->等待!=记录.依据) {
                    治理分段计时::记(L"因果回执边变化",任务值);
                    置回触发();continue;
                }
                const auto& 复核=*记录.已算回执->复核;
                if(复核.fresh提议&&(复核.fresh提议->状态==新任务因果子需求提议状态::资源延后
                    ||复核.fresh提议->状态==新任务因果子需求提议状态::材料已变化)) {
                    治理分段计时::记(L"因果回执材料延后",任务值);
                    置回触发();
                    continue; // 尚未取得本次可用材料，保留原等待和已承接进度。
                }
                switch(复核.状态) {
                case 新任务因果复核状态::仍等条件:case 新任务因果复核状态::条件发生变化需重新筹办:
                case 新任务因果复核状态::原目标当前满足待完成核验:case 新任务因果复核状态::既有入账待收尾:
                case 新任务因果复核状态::原需求失活:break;
                default:throw std::logic_error("因果等待复核状态未知");
                }
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
                记录管理因果阶段(L"因果等待复核后", 记录.定位.任务节点);
#endif
                检查因果提交停止(停止令牌);
                if (!记录.来源已变化 && (复核.状态 == 新任务因果复核状态::仍等条件
                        || 复核.状态 == 新任务因果复核状态::既有入账待收尾)) {
                    // 结论为继续等待：触发已在取出时消费，等所依赖任务状态再次变化或依赖就绪。
                    登记因果依赖等待(新_任务类::读取因果等待依赖键(记录.依据,
                        复核.fresh提议 ? &*复核.fresh提议 : 记录.已算依据->定时前读.get()));
                    continue;
                }
                const bool 当前满足 = 复核.状态 == 新任务因果复核状态::原目标当前满足待完成核验;
                const bool 已失活 = 复核.状态 == 新任务因果复核状态::原需求失活;
                if (!当前满足 && !已失活) {
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
                    记录管理因果阶段(L"重新筹办调度读取前", 记录.定位.任务节点);
#endif
                    检查因果提交停止(停止令牌);
                    const auto 材料 = 任务服务->读取任务调度材料(记录.定位.任务节点);
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
                    记录管理因果阶段(L"重新筹办调度读取后", 记录.定位.任务节点);
#endif
                    if (材料.状态 == 新任务调度读取状态::结构依赖未就绪) {
                        (void)结构依赖未就绪已停止(L"读取单任务调度材料", static_cast<int>(材料.状态), 任务值);
                        检查因果提交停止(停止令牌);continue;
                    }
                    if (材料.状态 == 新任务调度读取状态::资源失败) {置回触发();检查因果提交停止(停止令牌);continue;}
                    if (材料.状态 == 新任务调度读取状态::任务不存在) {
                        // 父任务被并发删除：该等待已失效，撤销本等待记录。
                        std::lock_guard 锁(互斥);
                        const auto 位置 = 因果等待组.find(任务值);
                        if (位置 != 因果等待组.end() && 位置->second.定位 == 记录.定位
                            && 位置->second.回执 == 记录.回执) {
                            因果等待组.erase(位置);
                            调度待触发 = true; 变化.notify_all();
                        }
                        continue;
                    }
                    if (材料.状态 != 新任务调度读取状态::已读取 || 材料.项组.size() != 1)
                        throw std::logic_error("因果等待任务定位不可读");
                    检查因果提交停止(停止令牌);
                    const auto 准备 = 任务服务->准备等待任务重新筹办(材料.项组.front().定位);
                    if (准备 == 新任务操作状态::结构依赖未就绪) {
                        (void)结构依赖未就绪已停止(L"准备等待任务重新筹办", static_cast<int>(准备), 任务值);
                        检查因果提交停止(停止令牌);continue;
                    }
                    {
                        std::lock_guard 锁(互斥);auto& 正式=定位原记录已加锁();
                        正式.重新筹办前缀=std::pair{材料.项组.front().定位,准备};
                    }
                    // 预期已变化：读取期间场景材料被并发改动，同资源失败下一周期重试。
                    if (准备 == 新任务操作状态::资源失败 || 准备 == 新任务操作状态::预期已变化) {置回触发();检查因果提交停止(停止令牌);continue;}
                    // 状态材料不足属业务等待（2026-11-11用户裁决）：保留等待记录，登记依赖等待
                    // （父需求目标、旧执行结果依赖与因果依据），由所缺状态形成时唤醒复核；补上所缺
                    // 状态不是子任务造成时永久停住的缺口（DEP-READY-WAKE 设计4.4）。
                    if (准备 == 新任务操作状态::状态材料不足) {
                        const auto& 项 = 材料.项组.front();
                        auto 键组 = 新_任务类::读取因果等待依赖键(记录.依据, nullptr);
                        if (项.需求) {
                            const auto 目标键 = 新_任务类::读取需求目标依赖键(*项.需求);
                            键组.insert(键组.end(), 目标键.begin(), 目标键.end());
                        }
                        if (项.执行) {
                            const auto 执行键 = 新_任务类::读取执行结果依赖键(*项.执行);
                            键组.insert(键组.end(), 执行键.begin(), 执行键.end());
                        }
                        std::sort(键组.begin(), 键组.end());
                        键组.erase(std::unique(键组.begin(), 键组.end()), 键组.end());
                        登记因果依赖等待(std::move(键组));
                        检查因果提交停止(停止令牌);continue;
                    }
                    // 任务/需求被并发删除与任务状态不允许同组：退出该等待。
                    if (准备 != 新任务操作状态::已修改 && 准备 != 新任务操作状态::无变化
                        && 准备 != 新任务操作状态::任务状态不允许
                        && 准备 != 新任务操作状态::任务不存在
                        && 准备 != 新任务操作状态::需求不存在)
                        throw std::logic_error("因果等待重新筹办失败 状态="+std::to_string(static_cast<int>(准备)));
                    检查因果提交停止(停止令牌);
                }
                std::set<std::uint64_t> 预备目标复核;
                if(当前满足)预备目标复核.insert(任务值);
                auto 锁=获取因果提交锁(互斥,停止令牌);
                const auto 位置 = 因果等待组.find(任务值);
                if (位置 == 因果等待组.end() || 位置->second.定位 != 记录.定位
                    || 位置->second.回执 != 记录.回执 || 任务有执行保护已加锁(任务值)) continue;
                const auto 筹办 = 最近筹办结果.find(任务值);
                检查因果提交停止(停止令牌);
                if (筹办 != 最近筹办结果.end() && 筹办->second.原工作 == 记录.定位.原工作) {
                    if(当前满足&&!等待目标复核.contains(任务值))等待目标复核.insert(预备目标复核.extract(任务值));
                    最近筹办结果.erase(筹办); 待反馈任务.erase(任务值);
                    最近自我筹办裁决.erase(任务值); 筹办阻塞任务.erase(任务值);
                }
                // 这里只退出等待/再次筹办；无X/A时不造完成结算或贡献。
                撤销依赖等待已加锁(任务值, 依赖等待种类::因果);
                因果等待组.erase(位置);
                调度待触发 = true; 变化.notify_all();
            }
        } catch (const 新任务因果读取取消&) {
            // 仅取消本次后台工作；正式等待、已移交回执和历史前缀保持。
        } catch (const std::bad_alloc&) {
            // 尚未接收/承接的进度仍在等待组，下一真实管理周期继续。
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"复核因果等待",
                L"正式因果条件或任务读取失败；保留已发布需求和任务。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"复核因果等待",
                L"正式因果条件或任务读取失败；保留已发布需求和任务。");
        }
    }

    新任务完成结算确认状态 确认任务贡献复核内部(
        const 新任务贡献反馈定位& 定位, const 新任务贡献推进结果& 推进, bool 停止收束) noexcept {
        if (!有效(定位.任务节点) || !有效(定位.执行实例节点) || !有效(定位.影响评估节点))
            return 新任务完成结算确认状态::入口拒绝;
        try {
            const auto 读取 = 任务服务->读取任务完成贡献交接(定位.任务节点);
            if (读取.状态 == 新任务贡献交接读取状态::预期已变化)
                return 新任务完成结算确认状态::资源失败; // 原消息保留，重读，不释放缓存。
            if (读取.状态 != 新任务贡献交接读取状态::已读取 || !读取.交接)
                throw std::logic_error("贡献确认投影读取失败");
            const auto& 交接 = *读取.交接;
            const auto 任务 = 任务服务->获取任务(定位.任务节点);
            const auto 执行 = 任务服务->获取执行实例(定位.执行实例节点);
            const auto 结算 = 任务服务->读取任务完成结算(定位.任务节点);
            if ((结算 ? std::optional{结算->节点} : std::nullopt) != 交接.完成结算节点)
                return 新任务完成结算确认状态::资源失败;
            if (!任务 || !执行 || 执行->任务节点 != 定位.任务节点
                || 执行->影响评估节点 != 定位.影响评估节点)
                throw std::logic_error("贡献确认执行评估身份损坏");
            if ((任务->当前状态 != 新任务状态::已完成 && 任务->当前状态 != 新任务状态::已结算)
                || 任务->最近执行实例节点 != 定位.执行实例节点) {
                std::lock_guard 锁(互斥);
                贡献复核在途.erase(定位.任务节点.值);
                待完成贡献复核.erase(定位.任务节点.值);
                if (auto 再次 = 贡献复核再次唤醒.extract(定位.任务节点.值); !再次.empty()) {
                    if (!停止收束) 贡献复核待重投.insert_or_assign(再次.key(), 再次.mapped());
                    变化.notify_all();
                }
                return 新任务完成结算确认状态::定位已变化;
            }
            using 状态 = 新任务贡献推进状态;
            using 收尾分类 = 新任务直属收尾分类;
            // R108：本轮无K——无K，或最新K属于更早轮（重启后新一轮尚未结算）。
            const bool 本轮无K = !交接.完成结算节点 || (结算 && 结算->执行实例节点 != 定位.执行实例节点);
            bool 等待 = true;
            bool 相符 = true;
            switch (推进.状态) {
            case 状态::已完成:
            case 状态::精确重复:
                相符 = 交接.完成结算节点 && 交接.服务贡献值
                    && (交接.接收节点 || !交接.直接父需求节点);
                if (交接.接收节点) {
                    const auto c = 交接.直属收尾.分类;
                    相符 = 相符 && ((((c == 收尾分类::普通已收尾 || c == 收尾分类::最终已收尾)
                        && 交接.直属收尾.阶段节点)
                        || c == 收尾分类::历史已收尾) ? 任务->当前状态 == 新任务状态::已结算
                        : c == 收尾分类::最终消费保留 || c == 收尾分类::结算任务排除);
                }
                等待 = false; break;
            case 状态::等待结算配置:
                相符 = 交接.完成结算节点 && 交接.服务贡献值 && 交接.接收节点
                    && 交接.直属收尾.分类 == 收尾分类::等待结算配置;
                break;
            case 状态::无直接父任务:
                相符 = 交接.完成结算节点 && 交接.服务贡献值 && !交接.直接父需求节点;
                等待 = false; break;
            case 状态::等待直接父任务:
                相符 = 交接.完成结算节点 && 交接.服务贡献值
                    && 交接.直接父需求节点 && !交接.直接父任务节点; break;
            case 状态::父完成结算已封口:
                相符 = 交接.完成结算节点 && 交接.服务贡献值
                    && 交接.直接父完成结算节点 && !交接.接收节点; break;
            case 状态::历史结算缺贡献:
                相符 = 交接.完成结算节点 && !交接.服务贡献值; break;
            case 状态::等待直接子结算:
            case 状态::等待目标分类:
                // R108：本轮无K（无K，或最新K属于更早轮）。
                相符 = 本轮无K; break;
            case 状态::预期已变化: break;
            case 状态::已放弃结算: // R108：本轮无K、无交接；任务已为14时上方已按定位变化收束。
                相符 = 本轮无K; 等待 = false; break;
            case 状态::工程故障:
            default: throw std::logic_error("贡献推进报告工程故障");
            }
            if (推进.状态 != 状态::预期已变化
                && ((推进.完成结算节点 != 交接.完成结算节点 && !(!推进.完成结算节点 && 本轮无K))
                    || (推进.接收节点 && 推进.接收节点 != 交接.接收节点)
                    || (推进.直接父任务节点 && 推进.直接父任务节点 != 交接.直接父任务节点)))
                相符 = false;
            std::lock_guard 锁(互斥);
            if (!停止收束 && (停止 || 已完成)) return 新任务完成结算确认状态::已停止接收;
            const auto 值 = 定位.任务节点.值;
            贡献复核在途.erase(值);
            if (auto 再次 = 贡献复核再次唤醒.extract(值); !再次.empty()) {
                if (!停止收束) 贡献复核待重投.insert_or_assign(再次.key(), 再次.mapped());
                变化.notify_all();
            }
            if (const auto 原结果 = 最近执行结果.find(值);
                原结果 != 最近执行结果.end()
                    && 原结果->second.独立读回 && 原结果->second.独立读回->执行
                    && 原结果->second.独立读回->执行->节点 == 定位.执行实例节点)
                待结果反馈任务.erase(值);
            // R108：最新K属于更早轮不是来源不符（本轮尚未结算）；同X而A不符才是。
            const bool 结算来源不符 = 结算 && 结算->执行实例节点 == 定位.执行实例节点
                && 结算->影响评估节点 != 定位.影响评估节点;
            if (!相符 || 推进.状态 == 状态::预期已变化 || 结算来源不符) {
                待完成贡献复核.insert_or_assign(值, 定位);
                // 技术交接已回收；旧K与当前完成来源不符时只等真实变化，不能自激空转。
                if (!停止收束 && !结算来源不符) 标记贡献复核待触发();
                return 新任务完成结算确认状态::已确认;
            }
            if (等待) 待完成贡献复核.insert_or_assign(值, 定位);
            else 待完成贡献复核.erase(值);
            // 有正式完成身份后可丢弃工程运行缓存。无完成身份的归集等待保留X/A。
            if (交接.完成结算节点) {
                const auto 旧 = 最近执行结果.find(值);
                const auto 决议 = 最近任务后继决议.find(值);
                const auto 筹办 = 最近筹办结果.find(值);
                const auto 裁决 = 最近自我筹办裁决.find(值);
                // 缓存不存在不是清理许可。重启后新W1/W2没有X时，不能被旧贡献回执删除。
                const bool 同轮 = 旧 != 最近执行结果.end()
                    && 旧->second.独立读回 && 旧->second.独立读回->执行
                    && 旧->second.独立读回->执行->节点 == 定位.执行实例节点
                    && 决议 != 最近任务后继决议.end()
                    && 决议->second.执行实例节点 == 定位.执行实例节点
                    && 决议->second.类型 == 新自我任务后继类型::完成
                    && (筹办 == 最近筹办结果.end()
                        || 筹办->second.原工作.工作编号 <= 旧->second.原工作.工作编号)
                    && (裁决 == 最近自我筹办裁决.end()
                        || 裁决->second.裁决.定位.原工作.工作编号 <= 旧->second.原工作.工作编号)
                    && std::ranges::none_of(各层待派筹办, [&](const auto& w){ return w && w->任务节点 == 定位.任务节点; })
                    && !普通工作提交中.contains(值)
                    && std::none_of(活动工作.begin(), 活动工作.end(), [&](const auto& 工作) {
                        return 工作.请求.任务节点 == 定位.任务节点;
                    });
                if (同轮) {
                    if (const auto 等 = 结果等待任务.find(值);
                        等 != 结果等待任务.end() && !等->second.已派发
                            && 等->second.执行实例节点 == 定位.执行实例节点) {
                        撤销依赖等待已加锁(值, 依赖等待种类::结果);
                        结果等待任务.erase(等);
                    }
                    阻塞任务.erase(值);
                    筹办阻塞任务.erase(值);
                    最近筹办结果.erase(值);
                    最近自我筹办裁决.erase(值);
                    最近执行结果.erase(值);
                    最近任务后继决议.erase(值);
                }
            }
            if (交接.接收节点 && 已通知贡献接收.insert(*交接.接收节点).second) {
                if (!停止收束) 标记贡献复核待触发();
                if (!停止收束) 触发父任务条件复核已加锁(任务->需求节点, 任务->节点);
            }
            // 旧R本轮才补9→12时，R通知去重不能挡住新状态的条件复核。
            // 完整重复允许幂等唤醒，但不再置贡献全批次触发，避免空转。
            if (!等待 && 交接.直属收尾.分类 == 收尾分类::普通已收尾) {
                if (!停止收束) 触发父任务条件复核已加锁(任务->需求节点, 任务->节点);
                变化.notify_all();
            }
            return 新任务完成结算确认状态::已确认;
        } catch (...) {
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"确认任务贡献复核", L"贡献正式材料或交接一致性检查异常");
        }
    }

    新任务完成结算确认状态 收回贡献工作(std::uint64_t 编号,
        const 新任务贡献反馈定位& 来源, const void* 所有者, bool 停止收束) noexcept {
        try {
            工作占用 占用;
            bool 池已确认 = false;
            {
                std::lock_guard 锁(互斥);
                const auto i = 最终工作组.find(编号);
                if (i == 最终工作组.end() || i->second.工作.请求.贡献来源 != 来源
                    || (!停止收束 && i->second.自我所有者 != 所有者))
                    throw std::logic_error("贡献工作确认身份不一致");
                auto& 项 = i->second;
                if (项.领取 == 最终工作领取::已确认)
                    return 项.贡献确认.value_or(新任务完成结算确认状态::精确重复);
                if (项.领取 != 最终工作领取::自我待取 || 项.提交中 || !项.工作.结果.valid())
                    return 新任务完成结算确认状态::资源失败;
                占用 = 项.工作; 池已确认 = 项.工作池已确认;
                停止收束 = 停止收束 || 停止 || 已完成;
                项.领取 = 停止收束 ? 最终工作领取::停止收束中 : 最终工作领取::自我确认中;
            }
            const auto 延后 = [&]() {
                std::lock_guard 锁(互斥);
                最终工作组.at(编号).领取 = 最终工作领取::自我待取;
                变化.notify_all();
                return 新任务完成结算确认状态::资源失败;
            };
            if (占用.结果.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) return 延后();
            const auto& 返回 = 占用.结果.get();
            if (返回.原请求 != 占用.请求 || 返回.方法召回 || 返回.条件筹办 || 返回.条件子需求提议
                || 返回.本能执行 || 返回.本能结果获取 || 返回.调度材料 || 返回.执行组织交付
                || 返回.本能结果检测 || 返回.最终消费)
                throw std::logic_error("贡献工作回执含异义负载");
            const 新任务贡献治理返回材料* 材料 = nullptr;
            if (返回.状态 == 新任务工作处理状态::任务贡献治理已返回 && 返回.贡献治理) {
                const auto& 对 = *返回.贡献治理;
                const auto& r = 对.结果;
                if (!r.任务贡献治理 || r.任务贡献治理->来源 != 来源
                    || r.状态 != 新本能函数执行状态::已按合同返回
                    || r.结果取得状态 != 新本能函数结果取得状态::已取得
                    || r.动作阶段 != (r.任务贡献治理->本次动作组.empty()
                        ? 新本能函数动作阶段::未进入动作 : 新本能函数动作阶段::已按函数合同返回)
                    || !对.条件.参数角色组.empty() || r.动作动态节点 || !r.已形成状态节点组.empty()
                    || !r.已形成动态节点组.empty() || !r.已形成二次特征结果组.empty()
                    || !r.建议观察特征节点组.empty() || r.服务需求信息包 || r.服务对象观察材料 || r.服务值消费节点 || r.已发布需求
                    || (对.条件.任务贡献治理参数 && 对.条件.任务贡献治理参数->完成来源 != 来源)
                    || (!对.条件.任务贡献治理参数 && (!对.条件.治理动作前特征组.empty()
                        || !r.任务贡献治理->本次动作组.empty()
                        || r.任务贡献治理->推进.状态 != 新任务贡献推进状态::预期已变化)))
                    throw std::logic_error("贡献本能材料违反治理隔离合同");
                材料 = &*r.任务贡献治理;
                任务服务->核验任务贡献治理返回材料(*材料);
            } else if (返回.状态 != 新任务工作处理状态::停止取消 || 返回.贡献治理) {
                throw std::logic_error("贡献工作不是正式返回或未开始取消");
            }
            // 尚未开始取消也独立核读已有正式交接，不把已有事实归给本次。
            const auto 正式 = 任务服务->读取任务完成贡献交接(来源.任务节点);
            if (正式.状态 == 新任务贡献交接读取状态::预期已变化) return 延后();
            if (正式.状态 != 新任务贡献交接读取状态::已读取 || !正式.交接)
                throw std::logic_error("贡献工作正式交接不可读");
            if (!池已确认) {
                const auto 接收 = 工作线程->确认结果已接收(编号, 来源.任务节点);
                if (接收 != 新任务工作操作状态::已完成 && 接收 != 新任务工作操作状态::无变化)
                    throw std::logic_error("贡献工作池确认失败");
                std::lock_guard 锁(互斥);
                最终工作组.at(编号).工作池已确认 = true;
                std::erase_if(活动工作, [&](const auto& 项) { return 项.请求.工作编号 == 编号; });
            }
            // 当前T/X/A映射仍保留，阻止其它工作趁pool已释放抢占同T。
            const auto 确认 = 材料 ? 确认任务贡献复核内部(来源, 材料->推进, 停止收束)
                : 新任务完成结算确认状态::已确认;
            if (确认 == 新任务完成结算确认状态::资源失败
                || 确认 == 新任务完成结算确认状态::已停止接收) return 延后();
            if (确认 != 新任务完成结算确认状态::已确认 && 确认 != 新任务完成结算确认状态::精确重复
                && 确认 != 新任务完成结算确认状态::定位已变化)
                throw std::logic_error("贡献工作正式确认失败");
            {
                std::lock_guard 锁(互斥);
                auto& 项 = 最终工作组.at(编号);
                项.贡献确认 = 确认; 项.领取 = 最终工作领取::已确认;
                const auto 当前 = 当前贡献工作.find(贡献键(来源));
                if (当前 != 当前贡献工作.end() && 当前->second == 编号) 当前贡献工作.erase(当前);
                变化.notify_all();
            }
            return 确认;
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"收回贡献治理工作", L"贡献工作或正式材料确认失败");
        }
    }

    新任务工作操作状态 收回最终工作(std::uint64_t 编号,
        const 新服务值最终来源定位& 来源, const void* 所有者, bool 停止收束) noexcept {
        try {
            工作占用 占用;
            新服务值结算确认接口* 端口 = nullptr;
            {
                std::lock_guard 锁(互斥);
                const auto i = 最终工作组.find(编号);
                if (i == 最终工作组.end() || i->second.工作.请求.最终来源 != 来源
                    || (!停止收束 && i->second.自我所有者 != 所有者))
                    throw std::logic_error("最终服务工作确认身份不一致");
                auto& 项 = i->second;
                if (项.领取 == 最终工作领取::已确认) return 新任务工作操作状态::无变化;
                if (项.领取 != 最终工作领取::自我待取 || 项.提交中)
                    return 新任务工作操作状态::已在运行;
                if (!项.工作.结果.valid()) return 新任务工作操作状态::尚未启动;
                占用 = 项.工作;
                端口 = 最终消费端口;
                项.领取 = 停止收束 ? 最终工作领取::停止收束中 : 最终工作领取::自我确认中;
            }
            if (!端口) throw std::logic_error("最终服务消费端口提前释放");
            if (占用.结果.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) {
                std::lock_guard 锁(互斥);
                最终工作组.at(编号).领取 = 最终工作领取::自我待取;
                变化.notify_all();
                return 新任务工作操作状态::已在运行;
            }
            const auto& 返回 = 占用.结果.get();
            if (返回.原请求 != 占用.请求 || 返回.方法召回 || 返回.条件筹办 || 返回.本能执行
                || 返回.本能结果获取 || 返回.本能结果检测 || 返回.调度材料
                || 返回.条件子需求提议 || 返回.执行组织交付 || 返回.贡献治理)
                throw std::logic_error("最终消费工作回执含异义材料");
            const auto 正式 = 端口->读取最终来源结果(来源);
            bool 完成 = false;
            if (返回.状态 == 新任务工作处理状态::最终服务消费已返回 && 返回.最终消费) {
                完成 = 核验最终消费正式结果(来源, *返回.最终消费, 正式);
                // 未动作回执不冻结以后资格；正式reader已核无坏半现场。
                // 后续合法进度可改变状态，不能强求与旧否定回执状态相等。
            } else {
                if (正式.来源 != 来源) throw std::logic_error("最终消费独立读回来源不一致");
                if (返回.状态 != 新任务工作处理状态::停止取消 || 返回.最终消费)
                    throw std::logic_error("最终消费工作不是完整结果或未开始取消");
            }
            const bool 技术回执 = 返回.最终消费
                && (返回.最终消费->状态 == 新服务值最终消费状态::资源延后
                    || 返回.最终消费->状态 == 新服务值最终消费状态::已准备待续);
            if (!完成 && !技术回执 && !停止收束
                && 正式.状态 == 新服务值最终消费状态::已入账待收尾)
                throw std::logic_error("未消费回执却发现U已入账而J5未收尾，保留现场");
            {
                std::lock_guard 锁(互斥);
                最终工作组.at(编号).最终交付结果 = 返回.最终消费;
            }
            // ready工作已经交付；ACK只回收transport，不声称消费完成。
            // 尤其停止阶段不能反复等待同一ready资源回执。
            const auto 接收 = 工作线程->确认结果已接收(编号, 来源.来源任务节点);
            if (接收 != 新任务工作操作状态::已完成 && 接收 != 新任务工作操作状态::无变化)
                throw std::logic_error("最终消费工作池确认失败");
            {
                std::lock_guard 锁(互斥);
                auto& 项 = 最终工作组.at(编号);
                项.工作池已确认 = true;
                项.领取 = 最终工作领取::已确认;
                std::erase_if(活动工作, [&](const auto& w) { return w.请求.工作编号 == 编号; });
                if (完成) {
                    待最终贡献消费.erase(来源.完成结算节点);
                    调度待触发 = true;
                    标记贡献复核待触发();
                    触发条件子需求复核已加锁();
                } else {
                    const auto 当前 = 当前最终工作.find(来源.完成结算节点);
                    if (当前 != 当前最终工作.end() && 当前->second == 编号) 当前最终工作.erase(当前);
                }
                变化.notify_all();
            }
            return 新任务工作操作状态::已完成;
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"收回最终服务工作", L"最终工作身份、正式读回或交接失败");
        }
    }

    void 处理最终工作通知() noexcept {
        try {
            std::vector<工作占用> 待检测;
            std::vector<工作占用> 待收束;
            std::function<void()> 唤醒;
            {
                std::lock_guard 锁(互斥);
                for (const auto& [编号, 项] : 最终工作组) {
                    (void)编号;
                    if (项.领取 != 最终工作领取::自我待取 || 项.提交中 || !项.工作.结果.valid()) continue;
                    待检测.push_back(项.工作);
                }
            }
            for (const auto& 工作 : 待检测) {
                if (工作.结果.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) continue;
                {
                    std::lock_guard 锁(互斥);
                    auto& 项 = 最终工作组.at(工作.请求.工作编号);
                    if (项.领取 != 最终工作领取::自我待取) continue;
                    if (!自我反馈所有者 || !自我最终工作唤醒) 待收束.push_back(项.工作);
                    else if (!项.已通知) { 项.已通知 = true; 唤醒 = 自我最终工作唤醒; }
                }
            }
            if (唤醒) 唤醒();
            for (const auto& 项 : 待收束) {
                if (项.请求.种类 == 新任务工作种类::执行任务贡献治理)
                    (void)收回贡献工作(项.请求.工作编号, *项.请求.贡献来源, nullptr, true);
                else (void)收回最终工作(项.请求.工作编号, *项.请求.最终来源, nullptr, true);
            }
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"通知最终服务工作", L"完成唤醒或专属收束失败");
        }
    }

    bool 停止工作线程并收束() noexcept {
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
        记录管理停止阶段(L"工作收束入口");
#endif
        停止源.request_stop();
        if (!工作线程) return false;
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
        记录管理停止阶段(L"工作池请求前");
#endif
        const auto 停止结果 = 工作线程->请求停止();
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
        记录管理停止阶段(L"工作池请求已返回_等待前");
#endif
        const auto 等待结果 = 工作线程->等待停止(
            (std::numeric_limits<std::uint64_t>::max)());
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
        记录管理停止阶段(L"工作池等待已返回_提交收口等待前");
#endif
        {
            std::unique_lock 锁(互斥);
            变化.wait(锁, [&] {
                return 普通工作提交中.empty() && std::none_of(最终工作组.begin(), 最终工作组.end(),
                    [](const auto& 项) { return 项.second.提交中; });
            });
        }
        bool 完整 = (停止结果.状态 == 新任务工作操作状态::已完成
                || 停止结果.状态 == 新任务工作操作状态::无变化)
            && (等待结果.状态 == 新任务工作操作状态::已完成
                || 等待结果.状态 == 新任务工作操作状态::无变化);
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
        记录管理停止阶段(L"提交收口已返回_结果排空前");
#endif
        for (;;) {
            工作占用 占用;
            {
                std::lock_guard 锁(互斥);
                if (活动工作.empty()) {
                    // pool已ACK而贡献尚在确认的记录不再在活动表，仍须drain。
                    const auto 剩余 = std::find_if(最终工作组.begin(), 最终工作组.end(), [](const auto& 项) {
                        return 项.second.领取 != 最终工作领取::已确认 && 项.second.工作.结果.valid();
                    });
                    if (剩余 == 最终工作组.end()) break;
                    占用 = 剩余->second.工作;
                } else 占用 = 活动工作.front();
            }
            if (!占用.结果.valid()
                || 占用.结果.wait_for(std::chrono::milliseconds(0))
                    != std::future_status::ready) {
                完整 = false;
                break;
            }
            if (占用.请求.种类 == 新任务工作种类::执行任务贡献治理) {
                const auto 收回 = 收回贡献工作(占用.请求.工作编号, *占用.请求.贡献来源, nullptr, true);
                if (收回 == 新任务完成结算确认状态::资源失败) {
                    std::unique_lock 锁(互斥);
                    // 同源确认或合法读回漂移只重读，不能重新执行工作。
                    变化.wait_for(锁, std::chrono::milliseconds(1));
                    continue;
                }
            } else if (占用.请求.种类 == 新任务工作种类::执行最终服务消费) {
                const auto 收回 = 收回最终工作(占用.请求.工作编号, *占用.请求.最终来源, nullptr, true);
                if (收回 == 新任务工作操作状态::已在运行) {
                    std::unique_lock 锁(互斥);
                    变化.wait(锁, [&] {
                        const auto& 项 = 最终工作组.at(占用.请求.工作编号);
                        return 项.领取 == 最终工作领取::已确认 || 项.领取 == 最终工作领取::自我待取;
                    });
                    continue;
                }
            } else if(占用.请求.种类==新任务工作种类::筹办前置语言输入
                ||占用.请求.种类==新任务工作种类::筹办来话模式段) {
                if(!占用.前置已读回)处理已完成工作(占用);
                const auto 确认=工作线程->确认结果已接收(占用.请求.工作编号,占用.请求.任务节点);
                if(确认!=新任务工作操作状态::已完成&&确认!=新任务工作操作状态::无变化){完整=false;break;}
                std::lock_guard 锁(互斥);std::erase_if(活动工作,[&](const auto& w){return w.请求==占用.请求;});
            } else {
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
                记录管理停止阶段(L"普通已完成工作处理前");
#endif
                处理已完成工作(占用);
#ifdef HY_EGO_DEBUG_LOG_MAINLINE_PHASE
                记录管理停止阶段(L"普通已完成工作处理后");
#endif
            }
            {
                std::lock_guard 锁(互斥);
                if (std::any_of(活动工作.begin(), 活动工作.end(), [&](const auto& 项) {
                        return 项.请求.工作编号 == 占用.请求.工作编号;
                    })) {
                    完整 = false; // 收束失败保留证据，不在停止中无限重复同一ready项。
                    break;
                }
            }
        }
        {
            std::lock_guard 锁(互斥);
            撤回待派扫描已加锁();
            if (!活动工作.empty() || 学习激活.在途) 完整 = false;
            学习查找.项.clear();
            学习激活.待核.clear();
            学习激活.开放 = false;
        }
        return 完整;
    }

    // 每次只推进一个事件的一项；所有领域读取和self回调都在manager锁外。
    void 推进服务结算来源事件() noexcept {
        try {
            稳定编码 来源;
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成 || 待服务结算来源.empty() || !服务值结算配置) return;
                来源 = 待服务结算来源.front();
            }
            // 新治理不再把完成来源绑定给结算方法，亦不重筹办原首子目标。
            // 此队列仅保留完成来源的进度通知；事实与最终入账由self直接治理。
            const auto 完成 = 任务服务->读取任务完成结算(来源);
            std::lock_guard 锁(互斥);
            if (待服务结算来源.empty() || 待服务结算来源.front() != 来源)
                throw std::logic_error("结算来源队列身份变化");
            if (完成 && 完成->服务贡献) 待最终贡献消费.insert(完成->节点);
            else 标记贡献复核待触发();
            待服务结算来源.erase(待服务结算来源.begin());
            服务结算来源排空中 = false;
            调度待触发 = true;
            变化.notify_all();
        } catch (const std::bad_alloc&) {
            // 先完成待办分配，再移除原消息；资源恢复后重试同一来源。
        } catch (...) { 报告工程停止("结算来源消息串行推进失败"); }
    }
    auto 查找已到期表达任务事件已加锁() {
        const auto 此刻 = std::chrono::steady_clock::now();
        auto 余位 = 待推进表达任务.end();
        for (auto i = 待推进表达任务.begin(); i != 待推进表达任务.end(); ++i) {
            if (i->在途号 || i->可推进时点 > 此刻) continue;
            if (!i->学习来源) return i;
            if (余位 == 待推进表达任务.end()) 余位 = i;
        }
        return 余位;
    }

    bool 排队表达任务推进(稳定编码 T, 稳定编码 来源任务 = {}) noexcept {
        if (!有效(T)) return false;
        try {
            std::lock_guard 锁(互斥);
            if (!已进入 || 停止 || 已完成 || 停止源.stop_requested() || !表达任务推进) return false;
            const bool 学习来源 = 学习查找.项.contains(来源任务.值);
            const auto 已排队 = std::ranges::find(待推进表达任务,T,&表达任务事件::任务);
            if (已排队 == 待推进表达任务.end()) {
                待推进表达任务.push_back({T,{},{},{},0,学习来源});
                待推进表达任务.back().入队微秒=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
            } else {
                if (有效(来源任务)) 已排队->学习来源 = 学习来源;
                已排队->可推进时点 = {};
            }
            变化.notify_all();
            return true;
        } catch (const std::bad_alloc&) {
            return false;
        } catch (const std::length_error&) {
            return false;
        } catch (...) {
            报告工程停止("表达任务推进事件接纳发生工程错误");
            return false;
        }
    }

    auto 查找已到期表达补问答案已加锁() {
        const auto 此刻 = std::chrono::steady_clock::now();
        return std::ranges::find_if(等待表达补问答案,[此刻](const auto& 项) {
            const auto& 时点 = 项.second.下次读取;
            return 时点 && *时点 <= 此刻;
        });
    }

    void 推进表达补问答案() {
        稳定编码 Q{}, T{}, E{};
        {
            std::lock_guard 锁(互斥);
            if (停止 || 停止源.stop_requested()) return;
            const auto 等待 = 查找已到期表达补问答案已加锁();
            if (等待 == 等待表达补问答案.end()) return;
            Q = 等待->first;
            T = 等待->second.任务;
            E = 等待->second.表达需求;
            等待->second.下次读取.reset();
        }
        if (停止源.stop_requested()) return;
        const auto 状态 = 任务服务->取得本次补问答案(T,Q,E);
        using S = 新需求操作状态;
        {
            std::lock_guard 锁(互斥);
            const auto 等待 = 等待表达补问答案.find(Q);
            if (等待 == 等待表达补问答案.end() || 等待->second.任务 != T || 等待->second.表达需求 != E)
                return;
            派发诊断(T.值,L"原问取答 Q=" << Q.值 << L" E=" << E.值 << L" 结果=" << int(状态));
            if (状态 != S::已修改 && 状态 != S::无变化) {
                auto& 下次读取 = 等待->second.下次读取;
                // 锁外读回期间到达的通知已标记立即复核。
                if ((状态 == S::资源失败 || 状态 == S::前提已变化) && !下次读取
                    && !停止 && !停止源.stop_requested()) {
                    下次读取 = std::chrono::steady_clock::now() + 等待时长(配置.资源重试间隔毫秒);
                }
                return;
            }
            触发父任务条件复核已加锁(Q,T);
            等待表达补问答案.erase(等待);
        }
        try {
            (void)记录运行日志(L"回答关联",L"原补问任务取得答案",
                L"T="+std::to_wstring(T.值)+L" Q="+std::to_wstring(Q.值)+L" E="+std::to_wstring(E.值));
        } catch (...) {
            // 已交付的补问答案不依赖运行观察。
        }
    }

    void 推进一个表达任务事件() noexcept {
        稳定编码 T{};
        新任务工作请求 w;
        try {
            {
                std::lock_guard 锁(互斥);
                if (停止 || 已完成 || 停止源.stop_requested()) return;
                const auto 事件 = 查找已到期表达任务事件已加锁();
                if (事件 == 待推进表达任务.end()) return;
                T = 事件->任务;
                if (事件->告知) {
                    if (!下一工作编号 || 下一工作编号 >= 工作编号上界)
                        throw std::overflow_error("notice work id exhausted");
                    w.工作编号=事件->在途号=下一工作编号++;
                    w.种类=新任务工作种类::办理服务反馈;
                    w.任务节点=T;
                    w.服务反馈=事件->告知;
                }
                事件->可推进时点 = (std::chrono::steady_clock::time_point::max)();
            }
            if (w.服务反馈) {
                const auto 接收=提交普通工作(w);
                using A=新任务工作接收状态;
                if (接收.状态==A::已接收 || 接收.状态==A::精确重复) return;
                if (接收.状态!=A::任务已占用 && 接收.状态!=A::邮箱已满 && 接收.状态!=A::资源失败
                    && 接收.状态!=A::已停止接收) throw std::logic_error("notice work rejected");
                std::lock_guard 锁(互斥);
                const auto i=std::ranges::find(待推进表达任务,w.工作编号,&表达任务事件::在途号);
                if (i!=待推进表达任务.end()) {
                    i->在途号=0;
                    i->可推进时点=std::chrono::steady_clock::now()+等待时长(配置.资源重试间隔毫秒);
                }
                return;
            }
            const auto 来源=任务服务->获取任务(T);
            if (来源 && 来源->表达需求节点 && (来源->当前状态==新任务状态::已建立
                || 来源->当前状态==新任务状态::待查找方法 || 来源->当前状态==新任务状态::待检查条件)) {
                const auto 目标=任务服务->读取交付目标(*来源->表达需求节点);
                if (!目标) return;
                新任务调度材料项 材料;
                材料.状态=新任务调度项状态::普通可筹办;
                材料.任务=来源;
                材料.需求=目标->筹办投影();
                材料.定位={T,来源->筹办来源(),来源->当前状态,来源->当前候选方法材料节点,
                    来源->方法实例节点,来源->最近执行实例节点,{},来源->方法执行组织节点};
                if (来源->当前候选方法材料节点) {
                    材料.候选材料=任务服务->获取候选方法材料(*来源->当前候选方法材料节点);
                    if (!材料.候选材料 || 材料.候选材料->任务节点!=T
                        || 材料.候选材料->需求节点!=来源->筹办来源()
                        || 材料.候选材料->需求目标!=材料.需求->目标) return;
                }
                std::lock_guard 锁(互斥);
                const auto i=std::ranges::find(待推进表达任务,T,&表达任务事件::任务);
                if (i!=待推进表达任务.end() && !待反馈任务.contains(T.值)
                    && !std::ranges::any_of(活动工作,[&](const auto& x){return x.请求.任务节点==T;})) {
                    i->筹办=std::move(材料);
                    i->就绪微秒=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
                    调度待触发=true;
                    变化.notify_all();
                }
                return;
            }
            // 先登记冻结窗，再由原推进回调重读输出。回调中到达的变化合并到同一事件。
            if (外设窗口读取) {
                新任务调度材料项 项;
                项.任务 = 任务服务->获取任务(T);
                if (项.任务 && 项.任务->表达需求节点) {
                    const auto 窗 = 外设窗口读取(项);
                    std::lock_guard 锁(互斥);
                    const auto 事件 = std::ranges::find(待推进表达任务,T,&表达任务事件::任务);
                    if (停止 || 已完成 || 事件 == 待推进表达任务.end()) return;
                    事件->输出窗 = 窗;
                }
            }
            治理分段计时::记(L"表达推进前",T.值);
            const auto 结果 = 表达任务推进(T);
            治理分段计时::记(L"表达推进后",T.值);
            std::lock_guard 锁(互斥);
            if (停止 || 已完成 || 停止源.stop_requested()) return;
            const auto 事件 = std::ranges::find(待推进表达任务,T,&表达任务事件::任务);
            if (事件 == 待推进表达任务.end() || 事件->可推进时点 <= std::chrono::steady_clock::now()) return;
            if (结果 == 新表达任务推进结果::保护变化需重读)
                事件->可推进时点 = std::chrono::steady_clock::now() + 等待时长(配置.资源重试间隔毫秒);
            else if (结果 != 新表达任务推进结果::等待输出变化)
                待推进表达任务.erase(事件);
        } catch (const std::exception& 异常) {
            char 说明[512]{};
            (void)std::snprintf(说明, sizeof(说明), "表达任务推进回调失败，任务=%llu：%s",
                static_cast<unsigned long long>(T.值), 异常.what());
            报告工程停止(说明);
        } catch (...) {
            报告工程停止("表达任务推进回调发生工程错误");
        }
    }

    void 运行() noexcept {
        try {
            治理分段计时 轨迹(L"管理循环");
            std::unique_lock 锁(互斥);
            if (配置.启动时开放直属学习 && !停止 && !停止源.stop_requested())
                学习激活.开放 = true;
            已进入 = true;
            变化.notify_all();
            // 调用前后均由管理线程持锁。轮首按原规则排空，治理阶段之间至多领取一份，
            // 不插入尚未完成的状态迁移，也不越过资源退避。
            const auto 核收就绪 = [&](bool 单份) {
                while (!停止 && std::chrono::steady_clock::now() >= 下一工作消费时点) {
                    const auto 已完成工作 = std::find_if(
                        活动工作.begin(), 活动工作.end(), [](const auto& 占用) {
                            return 占用.请求.种类 != 新任务工作种类::执行最终服务消费
                                && 占用.请求.种类 != 新任务工作种类::执行任务贡献治理 && (!占用.前置已读回||占用.来话停止移交) && 占用.结果.valid()
                                && 占用.结果.wait_for(std::chrono::milliseconds(0))
                                    == std::future_status::ready;
                        });
                    if (已完成工作 == 活动工作.end()) break;
                    const auto 占用 = *已完成工作;
                    生命周期 = 新任务管理生命周期::处理消息;
                    锁.unlock(); 治理分段计时::记(L"领取",占用.请求.工作编号);
                    治理分段计时::记(L"工作种类",static_cast<unsigned>(占用.请求.种类));
                    治理分段计时::记(L"任务",占用.请求.任务节点.值);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                    {
                        const auto 起 = std::chrono::steady_clock::now();
                        处理已完成工作(占用);
                        const auto 毫秒 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - 起).count();
                        if (毫秒 >= 200) (void)调试日志<调试切片::PARAM_BINDING>(L"任务管理", L"主循环计时",
                            [&] { return L"处理已完成工作 种类=" + std::to_wstring(static_cast<int>(占用.请求.种类)) + L" 任务="
                                + std::to_wstring(占用.请求.任务节点.值) + L" 毫秒=" + std::to_wstring(毫秒); });
                    }
#else
                    处理已完成工作(占用);
#endif
                    治理分段计时::记(L"办理回执"); 锁.lock(); 治理分段计时::记(L"等管理锁");
                    调度待触发 = true;
                    if (单份) return true;
                }
                return false;
            };
            const auto 阶段间核收 = [&] {
                锁.lock();
                治理分段计时::记(L"等管理锁");
                核收就绪(true);
                if (停止) return false;
                锁.unlock();
                return true;
            };
            while (!停止) {
                治理分段计时::记(L"轮首",下一工作消费时点>std::chrono::steady_clock::now());
                本轮又有外设提示 = false;
                核收就绪(false);
                if (停止) continue;

                锁.unlock(); 治理分段计时::记(L"扫描回执"); 轨迹.输出(); 治理分段计时::记(L"记录");
                {
                    if (治理推进) 治理推进();
                    治理分段计时::记(L"治理推进");
                    if (!阶段间核收()) continue;
                    // 诊断：主循环各推进步骤耗时（超过200毫秒才记）；调试开关关闭时直接调用。
                    const auto 计时 = [&]([[maybe_unused]] const wchar_t* 名, auto&& 步骤) {
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                        const auto 起 = std::chrono::steady_clock::now();
                        步骤();
                        const auto 毫秒 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - 起).count();
                        if (毫秒 >= 200) (void)调试日志<调试切片::PARAM_BINDING>(L"任务管理", L"主循环计时",
                            [&] { return std::wstring(名) + L" 毫秒=" + std::to_wstring(毫秒); });
#else
                        步骤();
#endif
                        治理分段计时::记(名);
                    };
                    计时(L"推进表达任务事件", [&] { 推进一个表达任务事件(); });
                    推进表达补问答案(); 治理分段计时::记(L"表达补问");
                    计时(L"处理最终工作通知", [&] { 处理最终工作通知(); });
                    计时(L"推进服务结算来源事件", [&] { 推进服务结算来源事件(); });
                    计时(L"推进依赖就绪换算", [&] { 推进依赖就绪换算(); });
                    推进词典等待依赖刷新(); 治理分段计时::记(L"词典依赖");
                    推进来源请求等待(); 治理分段计时::记(L"来源等待");
                    计时(L"推进等待复核", [&] { 推进等待复核(); });
                    if (!阶段间核收()) continue;
                    计时(L"推进子需求不合法重筹办", [&] { 推进子需求不合法重筹办(); });
                    计时(L"尝试反馈筹办结果", [&] { 尝试反馈筹办结果(); });
                    计时(L"尝试反馈任务结果", [&] { 尝试反馈任务结果(); });
                    计时(L"尝试反馈任务完成贡献", [&] { 尝试反馈任务完成贡献(); });
                    计时(L"尝试复核条件子需求", [&] { 尝试复核条件子需求(); });
                    计时(L"尝试复核因果等待", [&] { 尝试复核因果等待(); });
                }
                治理分段计时::记(L"治理结束"); 锁.lock(); 治理分段计时::记(L"等管理锁");

                核收就绪(true);
                if (停止) continue;
                std::shared_ptr<消息项> 项;
                if (!活动.empty()) {
                    const auto 最早 = std::min_element(活动.begin(), 活动.end(),
                        [](const auto& 左, const auto& 右) {
                            return 左->可处理时点 < 右->可处理时点;
                        });
                    if ((*最早)->可处理时点 <= std::chrono::steady_clock::now()) {
                        项 = *最早;
                    }
                }
                if (项) {
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
                    项->记开始();
#endif
                    生命周期 = 新任务管理生命周期::处理消息;
                    锁.unlock(); 治理分段计时::记(L"承接开始",static_cast<unsigned>(项->消息.依据));
                    新任务承接处理结果 结果;
                    结果.原消息 = 项->消息;
                    const bool 是条件子需求 = 项->消息.依据
                        == 新任务承接依据::自我条件子需求;
                    const bool 是外部服务要求 = 项->消息.依据
                        == 新任务承接依据::外部服务要求;
                    const bool 是行动请求 = 项->消息.依据==新任务承接依据::行动请求;
                    const bool 是前置分界 = 项->消息.依据==新任务承接依据::自我前置分界;
                    const bool 是词条学习 = 项->消息.依据==新任务承接依据::自我词条学习子需求;
                    const bool 是独立学习 = 项->消息.依据 == 新任务承接依据::自我独立学习需求;
                    const bool 自动决议 = 项->消息.依据
                        != 新任务承接依据::显式请求
                        && !是条件子需求 && !是外部服务要求 && !是行动请求 && !是前置分界
                        && !是词条学习 && !是独立学习;
                    bool 条件暂缓 = false;
                    if (是条件子需求) {
                        结果.承接 = 新任务治理承接结果{};
                        try {
                            std::vector<新任务已确认条件子需求> 单项组;
                            新任务条件子需求提议 原提议;
                            bool 来源过期 = false;
                            bool 等待凭据交付 = false;
                            {
                                std::lock_guard 定位锁(互斥);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                                if (!停止 && !子需求承接定位有效已加锁(*项)) try {
                                    (void)调试日志<调试切片::PARAM_BINDING>(L"消息收发", L"管理条件子需求定位失效",
                                        L"子需求=" + std::to_wstring(项->消息.需求节点.值)); } catch (...) {}
#endif
                                if (!停止 && 子需求承接定位有效已加锁(*项)) {
                                    const auto& 记录 = 最近自我筹办裁决.at(
                                        项->父筹办定位->任务节点.值);
                                    const auto 子项 = std::find_if(记录.已确认子需求组.begin(),
                                        记录.已确认子需求组.end(), [&](const auto& 候选) {
                                            return 候选.需求节点 == 项->消息.需求节点;
                                        });
                                    const auto 序号 = static_cast<std::size_t>(
                                        std::distance(记录.已确认子需求组.begin(), 子项));
                                    if (子项 == 记录.已确认子需求组.end()
                                        || 记录.条件准备依据已交付组.size() != 记录.已确认子需求组.size())
                                        throw std::logic_error("条件子需求后台交付进度不闭合");
                                    等待凭据交付 = !记录.条件准备依据已交付组[序号];
                                    if (!等待凭据交付) {
                                        单项组.push_back(*子项);
                                        原提议 = 记录.裁决.子需求回执->原提议;
                                        来源过期 = 记录.条件来源待重筹办;
                                    }
                                }
                            }
                            条件暂缓 = 等待凭据交付;
                            if (!单项组.empty()) {
                                // 历史确认已由静态核心及task凭据保留；这里只核当前必要性。
                                const auto 身份 = 任务服务->复核已发布条件子需求身份(
                                    项->父筹办定位->任务节点, 单项组.front());
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                                try { (void)调试日志<调试切片::PARAM_BINDING>(L"消息收发", L"管理条件子需求身份",
                                    L"子需求=" + std::to_wstring(项->消息.需求节点.值) + L" 身份=" + std::to_wstring(static_cast<int>(身份))); } catch (...) {}
#endif
                                if (身份 == 新任务已发布条件子需求核验状态::结构不一致)
                                    throw std::logic_error("条件子需求承接身份读取失败");
                                if (身份 == 新任务已发布条件子需求核验状态::资源失败)
                                    结果.承接->状态 = 新任务治理承接状态::资源失败;
                                else if (身份 == 新任务已发布条件子需求核验状态::身份一致
                                    || 身份 == 新任务已发布条件子需求核验状态::材料已变化
                                    || 身份 == 新任务已发布条件子需求核验状态::任务状态已变化) {
                                    来源过期 |= 身份 != 新任务已发布条件子需求核验状态::身份一致;
                                    const auto 当前 = 任务服务->提议任务条件子需求(
                                        项->父筹办定位->任务节点);
                                    if (当前.状态 == 新任务条件子需求提议状态::结构不一致)
                                        throw std::logic_error("条件子需求承接来源读取失败");
                                    // 结构依赖未就绪：运行中工程异常终止；停机期间丢弃本次读取，随停止收束，不形成业务结论。
                                    const bool 读取资源失败 = 当前.状态 == 新任务条件子需求提议状态::资源失败
                                        || (当前.状态 == 新任务条件子需求提议状态::结构依赖未就绪
                                            && 结构依赖未就绪已停止(L"提议任务条件子需求", static_cast<int>(当前.状态), 项->父筹办定位->任务节点.值));
                                    const bool 提议等材料=条件提议等材料(当前);
                                    const bool 同来源=!提议等材料&&条件提议来源一致(当前,原提议);
                                    const auto 支持=同来源
                                        ? 读取条件子项当前支持(当前,原提议,单项组.front().原提议)
                                        : 条件子项当前支持::已变化;
                                    const bool 读取暂缓=提议等材料||(同来源&&支持==条件子项当前支持::等材料);
                                    const bool 本项无需推进=同来源&&支持==条件子项当前支持::仍支持
                                        &&std::find(当前.子需求项组.begin(),当前.子需求项组.end(),单项组.front().原提议)==当前.子需求项组.end();
                                    if (读取资源失败) 结果.承接->状态 = 新任务治理承接状态::资源失败;
                                    else if(读取暂缓)条件暂缓=true;
                                    else 来源过期=来源过期||!同来源||支持==条件子项当前支持::已变化;
                                    bool 定位有效 = false;
                                    {
                                        std::lock_guard 定位锁(互斥);
                                        定位有效 = !停止 && 子需求承接定位有效已加锁(*项);
                                        if (定位有效 && !读取资源失败 && !读取暂缓) {
                                            auto& 记录 = 最近自我筹办裁决.at(
                                                项->父筹办定位->任务节点.值);
                                            定位有效 = 记录.裁决.子需求回执->原提议 == 原提议;
                                            const auto 确认项 = std::find(记录.已确认子需求组.begin(),
                                                记录.已确认子需求组.end(), 单项组.front());
                                            if (确认项 == 记录.已确认子需求组.end()
                                                || 记录.条件准备依据已交付组.size() != 记录.已确认子需求组.size())
                                                定位有效 = false;
                                            else 定位有效 = 定位有效 && 记录.条件准备依据已交付组[
                                                static_cast<std::size_t>(std::distance(记录.已确认子需求组.begin(), 确认项))];
                                            if (定位有效)
                                                记录.条件来源待重筹办 |= 来源过期;
                                        }
                                    }
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                                    try { std::wostringstream 文; 文 << L"子需求=" << 项->消息.需求节点.值
                                        << L" 提议=" << static_cast<int>(当前.状态) << L" 等材料=" << 提议等材料 << L" 同来源=" << 同来源
                                        << L" 支持=" << static_cast<int>(支持) << L" 无需推进=" << 本项无需推进 << L" 来源过期=" << 来源过期
                                        << L" 定位有效=" << 定位有效;
                                        static std::map<std::uint64_t, std::wstring> 上次;
                                        if (上次[项->消息.消息编号] != 文.str()) { 上次[项->消息.消息编号] = 文.str();
                                            (void)调试日志<调试切片::PARAM_BINDING>(L"消息收发", L"管理条件子需求必要性", 文.str()); } } catch (...) {}
#endif
                                    if (定位有效 && !读取资源失败 && !读取暂缓) {
                                        // 过期或当前无需推进的项只补齐D-T前缀，不重新启用。
                                        结果.承接 = 来源过期||本项无需推进
                                            ? 任务服务->建立需求任务关联(项->消息.需求节点)
                                            : 任务服务->承接已确认条件子需求(
                                                项->父筹办定位->任务节点, 单项组.front());
                                    }
                                } else throw std::logic_error("条件子需求当前必要性状态未知");
                            }
                        } catch (const std::bad_alloc&) {
                            结果.承接->状态 = 新任务治理承接状态::资源失败;
                        } catch (const std::length_error&) {
                            结果.承接->状态 = 新任务治理承接状态::资源失败;
                        } catch (...) {
                            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                                L"条件子需求承接", L"条件子需求承接工程故障");
                        }
                    } else if (是前置分界) {
                        结果.承接=任务服务->承接前置有效分界子需求(
                            *项->消息.前置分界来源,项->消息.需求节点,停止源.get_token());
                    } else if (是词条学习) {
                        结果.承接=任务服务->承接已确认词条学习子需求(项->消息.需求节点);
                    } else if (是独立学习) {
                        结果.承接 = 承接独立学习需求(*任务服务, 项->消息.需求节点,
                            项->待核学习首建 ? &*项->待核学习首建 : nullptr);
                    } else if (是行动请求) {
                        if(!项->消息.行动请求来源)
                            throw std::logic_error("action request task source missing");
                        结果.承接=任务服务->承接行动请求需求(项->消息.需求节点,*项->消息.行动请求来源);
                    } else if (是外部服务要求) {
                        if (!项->消息.外部要求节点)
                            throw std::logic_error("external service request locator missing");
                        结果.承接 = 任务服务->承接外部服务要求(
                            项->消息.需求节点, *项->消息.外部要求节点);
                    } else {
                        结果.承接 = 任务服务->承接需求任务(
                            项->消息.需求节点, 自动决议,
                                项->消息.依据 == 新任务承接依据::自我状态变化复核);
                    }
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                    if (是条件子需求) try {
                        std::wostringstream 文;
                        文 << L"任务=" << (项->父筹办定位 ? 项->父筹办定位->任务节点.值 : 0)
                           << L" 子需求=" << 项->消息.需求节点.值 << L" 消息=" << 项->消息.消息编号
                           << L" 暂缓=" << 条件暂缓 << L" 承接=" << (结果.承接 ? static_cast<int>(结果.承接->状态) : -1)
                           << L" 建立=" << (结果.承接 && 结果.承接->建立结果 ? static_cast<int>(结果.承接->建立结果->状态) : -1)
                           << L" 有任务=" << (结果.承接 && 结果.承接->任务 ? 1 : 0);
                        static std::map<std::uint64_t, std::wstring> 上次;
                        if (上次[项->消息.消息编号] != 文.str()) { 上次[项->消息.消息编号] = 文.str();
                            (void)调试日志<调试切片::PARAM_BINDING>(L"消息收发", L"管理处理条件子需求承接", 文.str()); }
                    } catch (...) {}
#endif
                    if (条件暂缓) {
                        // 未执行承接写入，不制造失败回执；保留原消息等待原节奏补齐材料。
                        治理分段计时::记(L"承接暂缓"); 锁.lock(); 治理分段计时::记(L"等管理锁");
                        if (!停止) 项->可处理时点 = std::chrono::steady_clock::now()
                            + 等待时长(配置.调度复核间隔毫秒);
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
                        项->记返回();
#endif
                        continue;
                    }
                    switch (结果.承接->状态) {
                    case 新任务治理承接状态::已读回:
                        结果.状态 = 新任务承接处理状态::已承接; break;
                    case 新任务治理承接状态::已重新启用:
                        结果.状态 = 新任务承接处理状态::已重新启用; break;
                    case 新任务治理承接状态::既有终结任务:
                        结果.状态 = 新任务承接处理状态::既有终结; break;
                    case 新任务治理承接状态::需求当前已满足:
                        结果.状态 = 新任务承接处理状态::需求当前已满足; break;
                    case 新任务治理承接状态::需求不存在:
                        结果.状态 = 新任务承接处理状态::入口拒绝; break;
                    case 新任务治理承接状态::尚未初始化:
                        结果.状态 = 新任务承接处理状态::服务未就绪; break;
                    default:
                        结果.状态 = 新任务承接处理状态::需核查; break;
                    }
                    // 合法的被认知需求不是执行需求：终结本次误投，不配任务，
                    // 也不把这个零写拒绝当作资源失败重新派发。
                    if (结果.承接->建立结果
                        && 结果.承接->建立结果->状态 == 新任务操作状态::需求非执行域) {
                        结果.状态 = 新任务承接处理状态::入口拒绝;
                    }
                    if(是前置分界 && 结果.承接->建立结果
                        && 结果.承接->建立结果->状态==新任务操作状态::入口拒绝)
                        结果.状态=新任务承接处理状态::入口拒绝;
                    // task调用及其递归锁已退出，manager锁尚未重新取得。
                    记录需求任务承接观察(结果);
                    治理分段计时::记(L"办理承接"); 锁.lock(); 治理分段计时::记(L"等管理锁");
                    // 普通承接只重试零写资源失败；受限条件承接则通过一D一T
                    // 读回收敛。
                     const bool 请求技术重试=(是行动请求||是外部服务要求||是前置分界||是词条学习)&&结果.承接
                        &&(结果.承接->状态==新任务治理承接状态::资源失败
                            ||(结果.承接->状态==新任务治理承接状态::任务操作未完成
                                &&结果.承接->建立结果
                                &&(结果.承接->建立结果->状态==新任务操作状态::预期已变化
                                    ||结果.承接->建立结果->状态==新任务操作状态::任务状态不允许
                                    ||结果.承接->建立结果->状态==新任务操作状态::资源失败)));
                    // 条件子需求承接遇“任务操作未完成”（并发建立/读回未收敛，暂时状态）同资源失败退避重试，不记交接失败。
                    const bool 条件承接暂未完成 = 是条件子需求
                        && 结果.承接->状态 == 新任务治理承接状态::任务操作未完成;
                    const bool 分界迁移暂缓=是前置分界 && 结果.承接->重新启用结果
                        && (*结果.承接->重新启用结果==新任务操作状态::预期已变化
                            || *结果.承接->重新启用结果==新任务操作状态::资源失败);
                    // 保留同一消息、容量及承诺。未发表重取，首建后只读原 T/Vt；
                    // 不把失去关联的反查结果当作管理成功。
                    bool 学习暂缓=false;
                    if (是独立学习 && 结果.承接->建立结果) {
                        const auto& 建=*结果.承接->建立结果;
                        if ((建.状态==新任务操作状态::预期已变化 || 建.状态==新任务操作状态::资源失败)
                            && bool(建.任务节点)==bool(建.任务虚拟存在节点)) {
                            if (建.任务节点) 项->待核学习首建=建;
                            学习暂缓=true;
                        }
                    }
                    // 停止已到时保留原承诺。已发表项在工作线程加入后只读核收；
                    // 未发表项沿终结待办取消，交接方仍须独立确认同一 D 没有任务。
                    if (学习暂缓 && 停止) continue;
                    if (请求技术重试 || 条件承接暂未完成 || 分界迁移暂缓 || 学习暂缓
                        || ((!结果.承接->写入已尝试 || 是条件子需求)
                            && 结果.承接->状态 == 新任务治理承接状态::资源失败)) {
                        if (!停止) {
                            项->可处理时点 = std::chrono::steady_clock::now()
                                + 等待时长(配置.资源重试间隔毫秒);
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
                            项->记返回();
#endif
                            continue;
                        }
                        结果.状态 = 新任务承接处理状态::停止取消;
                    }
                    if (是条件子需求 && 项->父筹办定位) {
                        const auto 父记录 = 最近自我筹办裁决.find(
                            项->父筹办定位->任务节点.值);
                        if (父记录 != 最近自我筹办裁决.end()
                            && 父记录->second.裁决.定位 == *项->父筹办定位) {
                            auto& 记录 = 父记录->second;
                            for (std::size_t i = 0; i < 记录.子需求承接组.size(); ++i) {
                                if (记录.子需求承接组[i] != 项) continue;
                                记录.子需求承接完成组[i] = true;
                                const bool 承接成功 = 结果.状态 == 新任务承接处理状态::已承接
                                    || 结果.状态 == 新任务承接处理状态::已重新启用
                                    || 结果.状态 == 新任务承接处理状态::既有终结
                                    || 结果.状态 == 新任务承接处理状态::需求当前已满足;
                                if (承接成功) {
                                    if (结果.承接->任务)
                                        项->条件承接任务 = 结果.承接->任务->节点;
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                                    try {
                                        std::wostringstream 文;
                                        文 << L"任务=" << 项->父筹办定位->任务节点.值
                                            << L" 子需求=" << 项->消息.需求节点.值
                                            << L" 承接任务=" << (项->条件承接任务 ? 项->条件承接任务->值 : 0);
                                        (void)调试日志<调试切片::PARAM_BINDING>(L"任务管理", L"条件承接任务", 文.str());
                                    } catch (...) {}
#endif
                                } else {
                                    HY_交接失败诊断(static_cast<int>(结果.状态) * 10000
                                        + (结果.承接 ? static_cast<int>(结果.承接->状态) * 100 : 0)
                                        + (结果.承接 && 结果.承接->建立结果 ? static_cast<int>(结果.承接->建立结果->状态) : 0));
                                    记录.条件交接失败 = true;
                                }
                                break;
                            }
                        }
                        if (结果.承接->任务
                            && 结果.承接->状态 == 新任务治理承接状态::已重新启用) {
                            阻塞任务.erase(结果.承接->任务->节点.值);
                            筹办阻塞任务.erase(结果.承接->任务->节点.值);
                        }
                    }
                    if ((是外部服务要求||是行动请求||是前置分界||是词条学习) && 结果.承接 && 结果.承接->任务
                        && 结果.承接->任务->当前状态 == 新任务状态::待查找方法) {
                        const auto 编码 = 结果.承接->任务->节点.值;
                        阻塞任务.erase(编码);
                        筹办阻塞任务.erase(编码);
                        等待来源.erase(编码);
                    }
                    if (!是独立学习 && 结果.承接 && 结果.承接->任务
                        && 结果.状态 == 新任务承接处理状态::已承接
                        && 结果.承接->任务->当前状态 == 新任务状态::等待条件
                        && !结果.承接->任务->当前候选方法材料节点
                        && !结果.承接->任务->最近执行实例节点)
                        登记等待来源已加锁(*结果.承接->任务, 新任务等待原因::首次关联待许可);
                    if (!是独立学习) 调度待触发 = true;
                    项->承诺.set_value(std::move(结果));
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
                    项->记返回();
#endif
                    if (!是独立学习) 标记贡献复核待触发();
                    if (自动决议) {
                        auto 位置 = std::find_if(最近自动决议.begin(),
                            最近自动决议.end(), [&](const auto& 记录) {
                                return 记录
                                    && 记录->消息.需求节点 == 项->消息.需求节点;
                            });
                        if (位置 == 最近自动决议.end()) {
                            位置 = std::find_if(最近自动决议.begin(),
                                最近自动决议.end(), [](const auto& 记录) {
                                    return !记录;
                                });
                        }
                        if (位置 != 最近自动决议.end()) {
                            *位置 = 已完成自动决议{项->消息, 项->结果};
                        }
                    }
                    活动.erase(std::find(活动.begin(), 活动.end(), 项));
                }

                核收就绪(true);
                if (停止) continue;
                锁.unlock(); 治理分段计时::记(L"承接收束");
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
                if (项) 项->输出回执计时();
#endif
                const auto 普通派发 = [&]() {
                    int 扫=-1,执=-1,筹=-1;
                    auto 状态 = 尝试派发调度扫描(); 治理分段计时::记(L"调度扫描"); 扫=static_cast<int>(状态);
                    // 一次扫描共用同一批材料。双根的筹办也先于学习的执行。
                    std::uint64_t 代次;
                    { std::lock_guard 取代次(互斥); 代次 = 就绪代次; }
                    for (const bool 学习层 : {false,true}) {
                        if (状态 != 筹办派发状态::无可派发任务) break;
                        const auto 学习代次 = 学习层 ? std::optional{代次} : std::nullopt;
                        状态 = 尝试派发执行工作(学习代次); 治理分段计时::记(L"派发执行",学习层);
                        执=static_cast<int>(状态);
                        if (状态 == 筹办派发状态::无可派发任务) {
                            状态 = 尝试派发筹办工作(学习代次); 治理分段计时::记(L"派发筹办",学习层);
                            筹=static_cast<int>(状态);
                        }
                    }
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                    try { static std::wstring 上次; const std::wstring 文 = L"扫描=" + std::to_wstring(扫)
                            + L" 执行=" + std::to_wstring(执) + L" 筹办=" + std::to_wstring(筹);
                        if (文 != 上次) { 上次 = 文; (void)调试日志<调试切片::PARAM_BINDING>(L"筹办派发", L"普通派发链", 文); } } catch (...) {}
#else
                    (void)扫; (void)执; (void)筹;
#endif
                    return 状态;
                };
                auto 本次类别 = 下次派发类别;
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                const auto 派发起 = std::chrono::steady_clock::now();
#endif
                auto 派发 = 筹办派发状态::无可派发任务;
                for (int 次 = 0; 次 != 3; ++次) {
                    派发 = 本次类别 == 0 ? 普通派发()
                        : 本次类别 == 1 ? 尝试派发结果检测() : 尝试派发本能续接();
                    治理分段计时::记(L"派发类别",本次类别);
                    if (派发 != 筹办派发状态::无可派发任务) break;
                    本次类别 = static_cast<std::uint8_t>((本次类别 + 1) % 3);
                }
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
                {
                    const auto 毫秒 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - 派发起).count();
                    if (毫秒 >= 200) (void)调试日志<调试切片::PARAM_BINDING>(L"任务管理", L"主循环计时",
                        [&] { return L"派发 结果=" + std::to_wstring(static_cast<int>(派发)) + L" 毫秒=" + std::to_wstring(毫秒); });
                }
#endif
                治理分段计时::记(L"派发结束"); 锁.lock(); 治理分段计时::记(L"等管理锁");
                if (派发 == 筹办派发状态::已派发) {
                    下次派发类别 = static_cast<std::uint8_t>((本次类别 + 1) % 3);
                    continue;
                }
                if (派发 == 筹办派发状态::内部错误) {
                    锁.unlock();
                    工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                        L"任务工作派发", L"工作接纳或调度结构发生工程错误");
                }
                if (派发 == 筹办派发状态::已停止) {
                    停止源.request_stop(); 停止 = true;
                    continue;
                }
                // 锁外办理或派发期间的通知可能早于 wait；已有到期承接则回到正常调度。
                // 每轮仍先回收工作、只办一条承接并尝试派发，未到期的资源重试不触发空转。
                const auto 现在 = std::chrono::steady_clock::now();
                if (std::any_of(活动.begin(), 活动.end(),
                    [&](const auto& 项) { return 项->可处理时点 <= 现在; })) continue;
                if (本轮又有外设提示 || 查找已到期表达任务事件已加锁() != 待推进表达任务.end()
                    || 查找已到期表达补问答案已加锁() != 等待表达补问答案.end()) continue;
                if (核收就绪(true) || 停止) continue;
                生命周期 = 新任务管理生命周期::等待消息; 治理分段计时::记(L"准备等待");
                变化.wait_for(锁, (std::min)(等待时长(治理推进 ? (std::min<std::uint64_t>)(50,配置.资源重试间隔毫秒) : 配置.资源重试间隔毫秒),
                    等待时长(配置.调度复核间隔毫秒)));
                治理分段计时::记(L"条件等待含重锁");
            }

            锁.unlock();
            const bool 工作已收束 = 停止工作线程并收束();
            锁.lock();
            // 停止不再办理新写入。已首建的任务仍由同一管理请求交回真实身份。
            while (!内部错误发生 && 工作已收束) {
                const auto i=std::find_if(活动.begin(),活动.end(),[](const auto& p){return bool(p->待核学习首建);});
                if (i==活动.end()) break;
                const auto 项=*i;
                锁.unlock();
                auto 回=承接独立学习需求(*任务服务,项->消息.需求节点,&*项->待核学习首建);
                const auto 状态=回.状态==新任务治理承接状态::已读回
                    ? 新任务承接处理状态::已承接 : 新任务承接处理状态::需核查;
                锁.lock();
                const auto it=std::find(活动.begin(),活动.end(),项);
                if (it==活动.end()) throw std::logic_error("stopped learning handoff lost its request");
                项->承诺.set_value({项->消息,状态,std::move(回)});
                活动.erase(it);
            }
            终结待办(内部错误发生
                ? 新任务承接处理状态::内部错误
                : 新任务承接处理状态::停止取消);
            生命周期 = !内部错误发生 && 工作已收束
                ? 新任务管理生命周期::已停止
                : 新任务管理生命周期::内部错误;
            已完成 = true;
            变化.notify_all();
        } catch (...) {
            try {
                {
                    std::lock_guard 锁(互斥);
                    内部错误发生 = true;
                    停止源.request_stop(); 停止 = true;
                    生命周期 = 新任务管理生命周期::停止中;
                    变化.notify_all();
                }
                (void)停止工作线程并收束();
                {
                    std::lock_guard 锁(互斥);
                    终结待办(新任务承接处理状态::内部错误);
                    生命周期 = 新任务管理生命周期::内部错误;
                    已完成 = true;
                    变化.notify_all();
                }
            } catch (...) { std::terminate(); }
        }
    }
};

新_任务管理线程类::新_任务管理线程类(新_任务类& 任务服务) noexcept
    : 实现_(new (std::nothrow) 实现(任务服务)) {}

void 新_任务管理线程类::绑定外设窗口读取(
    std::function<std::optional<稳定编码>(const 新任务调度材料项&)> 读取) {
    if (!实现_) return;
    std::lock_guard 锁(实现_->互斥);
    if (实现_->创建已尝试 && !实现_->已完成) {
        if (!读取) return; // 停止超时仍由管理线程持有，随线程回收。
        throw std::logic_error("cannot replace peripheral reader while running");
    }
    if (!读取) {
        实现_->筹办外设监听.clear();
        实现_->外设调度待触发 = false;
        实现_->本轮又有外设提示 = false;
    }
    实现_->外设窗口读取 = std::move(读取);
}

新任务结果状态接收状态 新_任务管理线程类::提交外设变化通知(const 新外设变化通知& 提示) noexcept {
    using S = 新任务结果状态接收状态;
    if (!实现_ || !有效(提示.外设场景) || !有效(提示.窗口)
        || 提示.类型 < 新外设通知类型::窗口建立 || 提示.类型 > 新外设通知类型::发送信息)
        return S::内部错误;
    try {
        auto& 管理 = *实现_;
        std::lock_guard 锁(管理.互斥);
        if (!管理.已进入 || 管理.停止 || 管理.已完成 || 管理.停止源.stop_requested()) return S::已停止接收;
        if (!管理.匹配外设变化已加锁(提示)) return S::与等待执行无关;
        管理.本轮又有外设提示 = true;
        管理.变化.notify_all();
        return S::已接收待异步检测;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交外设变化通知", L"外设变化接纳失败");
    }
}

bool 新_任务管理线程类::装配服务反馈(新服务反馈端口 端口) {
    return 实现_ && 实现_->工作线程 && 实现_->工作线程->装配服务反馈(std::move(端口));
}

bool 新_任务管理线程类::提交服务反馈执行(const 新服务反馈工作& q) {
    if (!实现_ || !q.执行) return false;
    std::lock_guard 锁(实现_->互斥);
    const auto i=std::ranges::find(实现_->待推进表达任务,q.执行->表达任务,&实现::表达任务事件::任务);
    if (i==实现_->待推进表达任务.end() || 实现_->停止 || i->在途号 || (i->告知 && i->告知!=q)) return false;
    i->告知=q;
    i->可推进时点={};
    实现_->变化.notify_all();
    return true;
}

bool 新_任务管理线程类::装配表达任务推进(
    std::function<新表达任务推进结果(稳定编码)> 推进) noexcept {
    if (!实现_ || !推进) return false;
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->创建已尝试 || 实现_->停止 || 实现_->已完成
            || 实现_->停止源.stop_requested() || 实现_->表达任务推进) return false;
        实现_->表达任务推进 = std::move(推进);
        return true;
    } catch (...) {
        实现_->报告工程停止("表达任务推进装配发生工程错误");
        return false;
    }
}

bool 新_任务管理线程类::提交表达任务推进(稳定编码 T) noexcept {
    return 实现_ && 实现_->排队表达任务推进(T);
}

新服务值结算协作状态 新_任务管理线程类::接纳服务值结算来源(
    稳定编码 已完成任务节点) noexcept {
    if (!实现_) return 新服务值结算协作状态::工程停止;
    try {
        // 领域读取在manager锁外，避免与任务集合同步/通知链形成反向锁序。
        const auto 准入 = 实现_->任务服务->核验直接服务结算来源(已完成任务节点);
        switch (准入.状态) {
        case 新直接服务结算来源状态::最终贡献消费尚未装配: {
            const auto 结算 = 实现_->任务服务->读取任务完成结算(已完成任务节点);
            if (!结算 || !结算->服务贡献)
                throw std::logic_error("待最终消费来源缺少贡献身份");
            const auto 交接 = 实现_->任务服务->读取任务完成贡献交接(已完成任务节点);
            if (交接.状态 == 新任务贡献交接读取状态::预期已变化)
                return 新服务值结算协作状态::来源不具备;
            if (交接.状态 != 新任务贡献交接读取状态::已读取 || !交接.交接)
                throw std::logic_error("最终消费贡献交接不可读");
            std::lock_guard 锁(实现_->互斥);
            if (交接.交接->直属收尾.分类 == 新任务直属收尾分类::最终已收尾) {
                实现_->待最终贡献消费.erase(结算->节点);
                return 新服务值结算协作状态::精确重复;
            }
            实现_->待最终贡献消费.insert(结算->节点);
            return 新服务值结算协作状态::最终贡献消费尚未装配;
        }
        case 新直接服务结算来源状态::非直接服务:
            return 新服务值结算协作状态::非本方法;
        case 新直接服务结算来源状态::尚未完成:
        case 新直接服务结算来源状态::需重新确认:
            return 新服务值结算协作状态::来源不具备;
        case 新直接服务结算来源状态::允许结算: break;
        default: throw std::logic_error("direct service settlement source read failed");
        }
        std::lock_guard 锁(实现_->互斥);
        if (!有效(已完成任务节点) || !实现_->服务值结算配置 || !实现_->服务值结算任务)
            return 新服务值结算协作状态::工程停止;
        // 内部错误导致的停止已由manager报告工程停止；正常停机只表示不再接收来源。
        if (实现_->停止 || 实现_->已完成)
            return 实现_->内部错误发生 ? 新服务值结算协作状态::工程停止
                                       : 新服务值结算协作状态::已停止接收;
        if (已完成任务节点 == *实现_->服务值结算任务) return 新服务值结算协作状态::非本方法;
        auto& 来源组 = 实现_->待服务结算来源;
        if (std::find(来源组.begin(), 来源组.end(), 已完成任务节点) == 来源组.end())
            来源组.push_back(已完成任务节点);
        实现_->变化.notify_all();
        return 新服务值结算协作状态::已接收待筹办;
    } catch (...) {
        实现_->报告工程停止("服务结算来源消息未能收存");
        return 新服务值结算协作状态::工程停止;
    }
}

bool 新_任务管理线程类::使用任务服务(const 新_任务类& 任务服务) const noexcept {
    return 实现_ && 实现_->任务服务 == &任务服务;
}

新贡献治理工作接收结果 新_任务管理线程类::提交任务贡献治理工作(
    const void* 所有者, const 新任务贡献反馈定位& 来源) noexcept {
    新贡献治理工作接收结果 结果;
    if (!实现_ || !所有者 || !有效(来源.任务节点)
        || !有效(来源.执行实例节点) || !有效(来源.影响评估节点)) return 结果;
    try {
        // 这里只核定位身份；完整父子参数采集留给worker，不能在self提交栈归集。
        const auto t = 实现_->任务服务->获取任务(来源.任务节点);
        const auto x = 实现_->任务服务->获取执行实例(来源.执行实例节点);
        const auto a = 实现_->任务服务->获取影响评估(来源.影响评估节点);
        if (!t || !x || !a || x->任务节点 != 来源.任务节点 || x->影响评估节点 != 来源.影响评估节点
            || a->任务节点 != 来源.任务节点 || a->执行实例节点 != 来源.执行实例节点)
            throw std::logic_error("贡献提交正式定位损坏");
        新任务工作请求 请求;
        实现::工作占用 待安装;
        {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->自我反馈所有者 != 所有者) return 结果;
            if (实现_->停止 || 实现_->已完成) {
                结果.状态 = 新任务工作接收状态::已停止接收; return 结果;
            }
            const auto 键 = 实现::贡献键(来源);
            auto 当前 = 实现_->当前贡献工作.find(键);
            if (当前 == 实现_->当前贡献工作.end()) {
                if (实现_->贡献占用任务已加锁(来源.任务节点.值)
                    || 实现_->普通工作提交中.contains(来源.任务节点.值)) {
                    结果.状态 = 新任务工作接收状态::任务已占用; return 结果;
                }
                if (!实现_->下一工作编号 || 实现_->下一工作编号 >= 实现_->工作编号上界)
                    throw std::logic_error("统一工作编号耗尽");
                请求.工作编号 = 实现_->下一工作编号++;
                请求.种类 = 新任务工作种类::执行任务贡献治理;
                请求.任务节点 = 来源.任务节点; 请求.贡献来源 = 来源;
                实现::最终工作记录 记录;
                记录.工作.请求 = 请求; 记录.自我所有者 = 所有者;
                实现_->最终工作组.emplace(请求.工作编号, std::move(记录));
                当前 = 实现_->当前贡献工作.emplace(键, 请求.工作编号).first;
            }
            auto& 记录 = 实现_->最终工作组.at(当前->second);
            if (记录.工作.请求.贡献来源 != 来源 || 记录.自我所有者 != 所有者)
                throw std::logic_error("相同贡献来源存在异义工作");
            try {结果.工作=记录.工作.请求;}
            catch(const std::bad_alloc&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            catch(const std::length_error&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            if (记录.工作.结果.valid()) {
                结果.状态 = 新任务工作接收状态::精确重复;
                结果.处理结果 = 记录.工作.结果; return 结果;
            }
            if (记录.提交中) { 结果.状态 = 新任务工作接收状态::任务已占用; return 结果; }
            if(实现_->普通工作提交中.contains(来源.任务节点.值)
                ||std::any_of(实现_->活动工作.begin(),实现_->活动工作.end(),[&](const auto& 项){return 项.请求.任务节点==来源.任务节点;})
                ||std::any_of(实现_->最终工作组.begin(),实现_->最终工作组.end(),[&](const auto& 项){
                    return 项.first!=当前->second&&项.second.提交中&&项.second.工作.请求.任务节点==来源.任务节点;
                })){结果.状态=新任务工作接收状态::任务已占用;return 结果;}
            const auto 特殊提交数=static_cast<std::size_t>(std::count_if(实现_->最终工作组.begin(),实现_->最终工作组.end(),
                [](const auto& 项){return 项.second.提交中;}));
            const auto 占用数=实现_->活动工作.size()+实现_->普通工作提交中.size()+特殊提交数;
            if(占用数>=实现_->配置.邮箱容量){结果.状态=新任务工作接收状态::邮箱已满;return 结果;}
            try {
                待安装=实现::工作占用{记录.工作.请求,{},{}};
                请求=记录.工作.请求;
                实现_->活动工作.reserve(占用数+1);
            }catch(const std::bad_alloc&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            catch(const std::length_error&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            记录.提交中 = true;
        }
        const auto 接收 = 实现_->工作线程->提交工作(请求);
        {
            std::lock_guard 锁(实现_->互斥);
            auto& 记录 = 实现_->最终工作组.at(请求.工作编号);
            结果.状态 = 接收.状态;
            if (接收.状态 == 新任务工作接收状态::已接收 || 接收.状态 == 新任务工作接收状态::精确重复) {
                if (!接收.处理结果.valid()) throw std::logic_error("贡献工作已接收却没有future");
                记录.工作.结果 = 接收.处理结果; 结果.处理结果 = 接收.处理结果;
                待安装.结果=接收.处理结果;
                实现_->活动工作.push_back(std::move(待安装));
            } else if (接收.状态 != 新任务工作接收状态::任务已占用
                && 接收.状态 != 新任务工作接收状态::邮箱已满
                && 接收.状态 != 新任务工作接收状态::尚未启动
                && 接收.状态 != 新任务工作接收状态::已停止接收
                && 接收.状态 != 新任务工作接收状态::资源失败) {
                throw std::logic_error("贡献工作接收工程错误");
            }
            记录.提交中 = false;
            实现_->变化.notify_all();
        }
        return 结果;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交贡献治理工作", L"贡献来源或技术请求身份错误");
    }
}

新任务完成结算确认状态 新_任务管理线程类::确认任务贡献治理工作(
    const void* 所有者, std::uint64_t 编号, const 新任务贡献反馈定位& 来源) noexcept {
    if (!实现_ || !所有者 || !编号) return 新任务完成结算确认状态::入口拒绝;
    return 实现_->收回贡献工作(编号, 来源, 所有者, false);
}

新最终服务工作接收结果 新_任务管理线程类::提交最终服务消费工作(
    const void* 所有者, const 新服务值最终来源定位& 来源) noexcept {
    新最终服务工作接收结果 结果;
    if (!实现_ || !所有者 || !有效(来源.来源任务节点)
        || !有效(来源.完成结算节点) || !有效(来源.直接接收节点)) return 结果;
    try {
        // 正式K/R读回在manager锁外；不把内存待办集合当作贡献权威。
        const auto 正式 = 实现_->任务服务->读取任务完成贡献交接(来源.来源任务节点);
        if (正式.状态 != 新任务贡献交接读取状态::已读取 || !正式.交接
            || 正式.交接->完成结算节点 != 来源.完成结算节点
            || 正式.交接->接收节点 != 来源.直接接收节点
            || (正式.交接->直属收尾.分类 != 新任务直属收尾分类::最终消费保留
                && 正式.交接->直属收尾.分类 != 新任务直属收尾分类::最终已收尾))
            throw std::logic_error("最终消费提交不是正式最终K/R定位");
        新任务工作请求 请求;
        实现::工作占用 待安装;
        {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->自我反馈所有者 != 所有者) return 结果;
            if (实现_->停止 || 实现_->已完成) {
                结果.状态 = 新任务工作接收状态::已停止接收; return 结果;
            }
            if (实现_->贡献占用任务已加锁(来源.来源任务节点.值)
                || 实现_->普通工作提交中.contains(来源.来源任务节点.值)) {
                结果.状态 = 新任务工作接收状态::任务已占用; return 结果;
            }
            auto 当前 = 实现_->当前最终工作.find(来源.完成结算节点);
            if (当前 == 实现_->当前最终工作.end()) {
                if (!实现_->下一工作编号
                    || 实现_->下一工作编号 >= 实现_->工作编号上界)
                    throw std::logic_error("统一工作编号耗尽");
                请求.工作编号 = 实现_->下一工作编号++;
                请求.种类 = 新任务工作种类::执行最终服务消费;
                请求.任务节点 = 来源.来源任务节点;
                请求.最终来源 = 来源;
                实现::最终工作记录 记录;
                记录.工作.请求 = 请求;
                记录.自我所有者 = 所有者;
                实现_->最终工作组.emplace(请求.工作编号, std::move(记录));
                当前 = 实现_->当前最终工作.emplace(来源.完成结算节点, 请求.工作编号).first;
                实现_->待最终贡献消费.insert(来源.完成结算节点);
            }
            auto& 记录 = 实现_->最终工作组.at(当前->second);
            if (记录.工作.请求.最终来源 != 来源 || 记录.自我所有者 != 所有者)
                throw std::logic_error("相同K存在异义最终消费请求");
            try {结果.工作=记录.工作.请求;}
            catch(const std::bad_alloc&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            catch(const std::length_error&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            if (记录.工作.结果.valid()) {
                结果.状态 = 新任务工作接收状态::精确重复;
                结果.处理结果 = 记录.工作.结果; return 结果;
            }
            if (记录.提交中) { 结果.状态 = 新任务工作接收状态::任务已占用; return 结果; }
            if(实现_->普通工作提交中.contains(来源.来源任务节点.值)
                ||std::any_of(实现_->活动工作.begin(),实现_->活动工作.end(),[&](const auto& 项){return 项.请求.任务节点==来源.来源任务节点;})
                ||std::any_of(实现_->最终工作组.begin(),实现_->最终工作组.end(),[&](const auto& 项){
                    return 项.first!=当前->second&&项.second.提交中&&项.second.工作.请求.任务节点==来源.来源任务节点;
                })){结果.状态=新任务工作接收状态::任务已占用;return 结果;}
            const auto 特殊提交数=static_cast<std::size_t>(std::count_if(实现_->最终工作组.begin(),实现_->最终工作组.end(),
                [](const auto& 项){return 项.second.提交中;}));
            const auto 占用数=实现_->活动工作.size()+实现_->普通工作提交中.size()+特殊提交数;
            if(占用数>=实现_->配置.邮箱容量){结果.状态=新任务工作接收状态::邮箱已满;return 结果;}
            try {
                待安装=实现::工作占用{记录.工作.请求,{},{}};
                请求=记录.工作.请求;
                实现_->活动工作.reserve(占用数+1);
            }catch(const std::bad_alloc&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            catch(const std::length_error&){结果.状态=新任务工作接收状态::资源失败;return 结果;}
            记录.提交中 = true;
        }
        const auto 接收 = 实现_->工作线程->提交工作(请求);
        {
            std::lock_guard 锁(实现_->互斥);
            auto& 记录 = 实现_->最终工作组.at(请求.工作编号);
            结果.状态 = 接收.状态;
            if (接收.状态 == 新任务工作接收状态::已接收
                || 接收.状态 == 新任务工作接收状态::精确重复) {
                if (!接收.处理结果.valid()) throw std::logic_error("池已接收最终工作却无future");
                记录.工作.结果 = 接收.处理结果;
                结果.处理结果 = 接收.处理结果;
                待安装.结果=接收.处理结果;
                实现_->活动工作.push_back(std::move(待安装));
            } else if (接收.状态 != 新任务工作接收状态::任务已占用
                && 接收.状态 != 新任务工作接收状态::邮箱已满
                && 接收.状态 != 新任务工作接收状态::尚未启动
                && 接收.状态 != 新任务工作接收状态::已停止接收
                && 接收.状态 != 新任务工作接收状态::资源失败) {
                throw std::logic_error("最终消费工作提交工程错误");
            }
            记录.提交中 = false;
            实现_->变化.notify_all();
        }
        return 结果;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交最终服务消费工作", L"正式定位、工作编号或池接收不一致");
    }
}

新任务工作操作状态 新_任务管理线程类::确认最终服务消费工作(
    const void* 所有者, std::uint64_t 编号, const 新服务值最终来源定位& 来源) noexcept {
    if (!实现_ || !所有者 || !编号) return 新任务工作操作状态::入口拒绝;
    return 实现_->收回最终工作(编号, 来源, 所有者, false);
}

新任务完成结算确认状态 新_任务管理线程类::确认直接最终服务消费(
    const 新服务值最终来源定位& 来源, const 新服务值最终消费结果& 结果) noexcept {
    using 确认 = 新任务完成结算确认状态;
    if (!实现_ || !有效(来源.来源任务节点) || !有效(来源.完成结算节点)
        || !有效(来源.直接接收节点)) return 确认::入口拒绝;
    try {
        if (结果.来源 != 来源) throw std::logic_error("直接最终消费回执来源不一致");
        新服务值结算确认接口* 端口 = nullptr;
        // 两次锁内核验同K旧工作；外部事实读取绝不跨manager锁。
        const auto 旧工作未收束 = [&]() {
            return std::any_of(实现_->最终工作组.begin(), 实现_->最终工作组.end(),
                [&](const auto& 项) {
                    const auto& 原 = 项.second.工作.请求.最终来源;
                    return 原 && 原->完成结算节点 == 来源.完成结算节点
                        && 项.second.领取 != 实现::最终工作领取::已确认;
                });
        };
        {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->停止 || 实现_->已完成) return 确认::已停止接收;
            if (旧工作未收束()) return 确认::资源失败;
            端口 = 实现_->最终消费端口;
        }
        if (!端口) throw std::logic_error("直接最终消费确认端口缺失");
        const auto 正式 = 端口->读取最终来源结果(来源);
        if (正式.状态 == 新服务值最终消费状态::资源延后
            || ((结果.状态 == 新服务值最终消费状态::资源延后
                    || 结果.状态 == 新服务值最终消费状态::已准备待续)
                && 正式.状态 != 新服务值最终消费状态::已完成)) return 确认::资源失败;
        const bool 完成 = 核验最终消费正式结果(来源, 结果, 正式);
        if (!完成 && 正式.状态 == 新服务值最终消费状态::已入账待收尾)
            throw std::logic_error("未消费回执却发现U已入账而J5未收尾，保留现场");
        if (!完成 && 正式.状态 == 新服务值最终消费状态::等待同源工作)
            return 确认::资源失败;
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) return 确认::已停止接收;
        if (旧工作未收束()) return 确认::资源失败;
        if (完成) {
            实现_->待最终贡献消费.erase(来源.完成结算节点);
            实现_->调度待触发 = true;
            实现_->标记贡献复核待触发();
            实现_->触发条件子需求复核已加锁();
            实现_->变化.notify_all();
        }
        // 零动作等待不清待办、不自激重投；不创建工作号或调用工作池ACK。
        return 确认::已确认;
    } catch (const std::bad_alloc&) {
        return 确认::资源失败;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"确认直接最终服务消费",
            L"直接最终消费的来源、正式结果或交接不一致；保留已发生事实。");
    }
}

void 新_任务管理线程类::绑定治理推进(std::function<void()> 交接) {
    std::lock_guard 锁(实现_->互斥);
    if (实现_->创建已尝试 || 实现_->治理推进 || !交接)
        throw std::logic_error("invalid governance port lifetime");
    实现_->治理推进=std::move(交接);
}

bool 新_任务管理线程类::派发阅读(std::function<void()> 作业) {
    // 仅管理主循环在释放调度锁后调用；池在本线程退出前保持有效。
    return !实现_->停止源.stop_requested() && 实现_->工作线程
        && 实现_->工作线程->提交阅读(std::move(作业));
}

新任务管理操作状态 新_任务管理线程类::绑定自我筹办反馈(
    const void* 所有者,
    筹办反馈接收函数 筹办接收,
    结果反馈接收函数 结果接收,
    等待复核接收函数 等待接收,
    贡献反馈接收函数 贡献接收,
    std::function<void()> 最终服务工作唤醒,
    std::function<void(std::uint64_t)> 来话结果就绪,
    const 新长期服务值结算配置& 服务结算配置) noexcept {
    if (!实现_ || !所有者 || !筹办接收 || !结果接收 || !等待接收 || !贡献接收
        || !最终服务工作唤醒 || !来话结果就绪 || !服务结算配置.完整()) {
        return 新任务管理操作状态::入口拒绝;
    }
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->创建已尝试 || 实现_->停止 || 实现_->已完成)
            return 新任务管理操作状态::服务未就绪;
        if (实现_->自我反馈所有者) {
            return 实现_->自我反馈所有者 == 所有者
                    && 实现_->服务值结算配置 == 服务结算配置
                ? 新任务管理操作状态::无变化
                : 新任务管理操作状态::所有者冲突;
        }
        实现_->自我反馈接收 = std::move(筹办接收);
        实现_->自我结果反馈接收 = std::move(结果接收);
        实现_->自我等待反馈接收 = std::move(等待接收);
        实现_->自我贡献反馈接收 = std::move(贡献接收);
        实现_->自我最终工作唤醒 = std::move(最终服务工作唤醒);
        实现_->自我来话结果就绪 = std::move(来话结果就绪);
        实现_->最终消费端口 = 服务结算配置.工程诊断端口;
        实现_->标记贡献复核待触发();
        实现_->自我反馈所有者 = 所有者;
        实现_->服务值结算配置 = 服务结算配置;
        实现_->变化.notify_all();
        return 新任务管理操作状态::已完成;
    } catch (const std::bad_alloc&) {
        return 新任务管理操作状态::资源失败;
    } catch (...) {
        return 新任务管理操作状态::内部错误;
    }
}

void 新_任务管理线程类::解除自我筹办反馈(const void* 所有者) noexcept {
    if (!实现_ || !所有者) return;
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->自我反馈所有者 != 所有者) return;
        实现_->自我反馈接收 = {};
        实现_->自我结果反馈接收 = {};
        实现_->自我等待反馈接收 = {};
        实现_->自我贡献反馈接收 = {};
        实现_->自我最终工作唤醒 = {};
        实现_->自我来话结果就绪 = {};
        实现_->自我反馈所有者 = nullptr;
        // 端口、L配置必须保留到pool join和专属最终结果收束结束。
        实现_->变化.notify_all();
    } catch (...) {}
}

// 诊断责任：向上送出。旧入口空token复用；所有跨owner读取都在管理锁外。
新自我因果筹办提交结果 新_任务管理线程类::实现::提交因果筹办裁决内部(
    const 新自我筹办裁决& 裁决, std::stop_token 停止) {
    检查因果提交停止(停止);
    const auto 任务值 = 裁决.定位.任务节点.值;

    if (!裁决.因果回执 || 裁决.子需求回执 || 裁决.本能采用 || 裁决.执行前判断
        || 裁决.唯一具备方法节点 || 裁决.唯一具备配对节点 || 裁决.唯一对应结果节点
        || !裁决.因果回执->已完成处理 || !裁决.因果回执->原提议.依据)
        return 新自我筹办裁决接收状态::入口拒绝;
    新任务因果子需求提议 原提议;
    {
        auto 锁 = 获取因果提交锁(互斥, 停止);
        if (this->停止 || 已完成) return 新自我筹办裁决接收状态::已停止接收;
        const auto 已有 = 因果等待组.find(任务值);
        if (已有 != 因果等待组.end())
            return 已有->second.定位 == 裁决.定位 && 已有->second.回执 == *裁决.因果回执
                ? 新自我筹办裁决接收状态::精确重复 : 新自我筹办裁决接收状态::身份冲突;
        const auto 当前 = 最近筹办结果.find(任务值);
        if (当前 == 最近筹办结果.end() || 当前->second.原工作 != 裁决.定位.原工作
            || !当前->second.因果子需求提议 || 复核占用或旧筹办已失效已加锁(裁决.定位))
            return 新自我筹办裁决接收状态::定位已变化;
        原提议 = *当前->second.因果子需求提议;
    }
    const auto& 回执 = *裁决.因果回执;
    if (回执.原提议 != 原提议
        || 回执.项组.size() != 原提议.子需求项组.size() + 原提议.来源前驱前端组.size())
        return 新自我筹办裁决接收状态::身份冲突;
    // 一个正式来源前端才可行动；多义OR不能由回执任选或全部采用。
    if (原提议.来源前驱前端组.size() > 1)
        throw std::logic_error("因果采用包含未选择的多个来源前端");
    因果等待组织快照 等待组织;
    const auto 边 = 读取因果等待边内部(&等待组织, 停止);
    检查因果提交停止(停止);
    因果等待记录 记录;
    记录.定位 = 裁决.定位; 记录.回执 = 回执;
    记录.依据.采用依据 = *原提议.依据;
    记录.依据.待推进任务组 = 原提议.继续推进任务组;
    // 本条来源是否变化由具体项的当前材料判断；新增子D/T或其它候选变化不撤销等待。
    检查因果提交停止(停止);
    if (回执.项组.empty()) {
        auto 已取=取反馈计算(裁决.定位,新因果计算用途::空项核收,边,停止);
        if (!已取) return 新自我筹办裁决接收状态::等待因果计算;
        auto 当前读取=std::move(*已取);
        if (std::holds_alternative<新任务因果读取取消>(当前读取)) throw 新任务因果读取取消{};
        auto 当前 = std::get<新任务因果子需求提议>(std::move(当前读取));
        检查因果提交停止(停止);
        if (当前.状态 == 新任务因果子需求提议状态::资源延后
            || 当前.状态 == 新任务因果子需求提议状态::材料已变化)
            return 新自我筹办裁决接收状态::资源失败;
        const auto& 原请求 = 原提议.依据->请求;
        const bool 可等待 = 当前.依据 && !当前.路径选择未确定
            && (当前.状态 == 新任务因果子需求提议状态::已形成
                || 当前.状态 == 新任务因果子需求提议状态::无需子需求)
            && 当前.子需求项组.empty() && 当前.来源前驱前端组.empty()
            && (!当前.依据->请求.来源前驱上下文 || 是持续服务任务缺登记对象(当前.依据->请求))
            && 当前.依据->请求.父任务节点 == 裁决.定位.任务节点
            && 当前.依据->请求.父任务节点 == 原请求.父任务节点
            && 当前.依据->请求.父需求节点 == 原请求.父需求节点
            && 当前.依据->请求.目标存在节点 == 原请求.目标存在节点
            && 当前.依据->请求.目标 == 原请求.目标;
        if (可等待 && 当前.继续推进任务组.empty() && 当前.依据->读回.派生关系读回
            && 当前.依据->读回.派生关系读回->状态 == 新派生源反推状态::材料已变化)
            return 新自我筹办裁决接收状态::资源失败;
        if (可等待 && (!当前.继续推进任务组.empty() || 新_任务类::支持当前被动条件等待(当前))) {
            记录.依据.采用依据 = std::move(*当前.依据);
            记录.依据.待推进任务组 = std::move(当前.继续推进任务组);
        } else {
            记录.来源已变化 = true;
            记录.依据.待推进任务组.clear();
        }
    }
    新需求任务对应结果 对应;
    if (!回执.项组.empty()) {
        auto 对应读取 = 任务服务->读取需求列表任务对应(停止);
        if (std::holds_alternative<新任务因果读取取消>(对应读取)) throw 新任务因果读取取消{};
        对应 = std::get<新需求任务对应结果>(std::move(对应读取));
        if (对应.状态 != 新任务操作状态::已找到)
            throw std::logic_error("因果回执正式需求列表不可读");
    }
    检查因果提交停止(停止);
    std::set<稳定编码> 已确认;
    for (std::size_t i = 0; i < 回执.项组.size(); ++i) {
        检查因果提交停止(停止);
        const auto& 项 = 回执.项组[i];
        const bool 来源分支 = i >= 原提议.子需求项组.size();
        if (!来源分支) {
            if (项.原提议 != 原提议.子需求项组[i] || 项.来源前驱模板
                || 项.来源前驱实例 || 项.来源前驱具体目标)
                return 新自我筹办裁决接收状态::身份冲突;
        } else {
            const auto& 模板 = 原提议.来源前驱前端组[i - 原提议.子需求项组.size()];
            const auto& 依据 = *原提议.依据;
            if (项.原提议 != 新任务条件子需求项{} || 项.来源前驱模板 != 模板
                || !依据.请求.来源前驱上下文 || !依据.读回.来源前驱读回)
                return 新自我筹办裁决接收状态::身份冲突;
            const auto& 上下文 = *依据.请求.来源前驱上下文;
            const auto& 正式前端 = 依据.读回.来源前驱读回->行动前端组;
            if (std::find(正式前端.begin(), 正式前端.end(), 模板) == 正式前端.end()
                || 模板.支持OR路径序号组.empty())
                throw std::logic_error("因果采用来源模板不属于正式规则前端");
            for (const auto 路径 : 模板.支持OR路径序号组) {
                检查因果提交停止(停止);
                if (路径 >= 依据.读回.来源前驱读回->OR路径组.size())
                    throw std::logic_error("因果采用来源模板的支持路径越界");
            }
            const bool 内容前端 = 模板.种类 == 新来源前驱前端种类::既有需求内容
                || 模板.种类 == 新来源前驱前端种类::待实例化需求内容;
            if (!内容前端 && 模板.种类 != 新来源前驱前端种类::取得服务对象)
                throw std::logic_error("因果采用来源前端种类未知");
            if (!模板.正式根路径.empty())
                throw std::logic_error("因果采用来源前端不是正式根槽");
            if (内容前端) {
                if (!模板.H || !有效(*模板.H) || 模板.目标槽类型 != 上下文.配置.对象需求类型
                    || 模板.要求概念 != 上下文.配置.完整被认知需求概念
                    || (模板.种类 == 新来源前驱前端种类::既有需求内容) != 模板.D.has_value())
                    throw std::logic_error("因果采用内容前端角色或正式概念不符");
                if (项.来源前驱实例) {
                    const auto& 实例 = *项.来源前驱实例;
                    if (!有效(实例.出生记录) || !有效(实例.需求节点)
                        || 实例.键 != 新服务取得目标实例键{裁决.定位.任务节点,
                            模板.目标槽类型, *模板.H, 模板.正式根路径}
                        || 实例.父需求 != 依据.请求.父需求节点
                        || 实例.原父目标 != 新需求完整目标{依据.请求.目标存在节点, 依据.请求.目标}
                        || 实例.人类概念 != 上下文.配置.人类概念
                        || 实例.需求身份概念 != 上下文.配置.需求概念
                        || 实例.完整内容概念 != 模板.要求概念
                        || 实例.复用指定已有需求 != 模板.D.has_value()
                        || (模板.D && 实例.需求节点 != *模板.D))
                        throw std::logic_error("因果采用内容实例与原模板或父目标不符");
                    检查因果提交停止(停止);
                    const auto 实例读取 = 任务服务->读取来源前驱目标实例(实例.键);
                    检查因果提交停止(停止);
                    const auto 核实例身份 = [&](bool 仅核固定身份) {
                        if (!实例读取.信息)
                            throw std::logic_error("因果采用内容实例正式读回缺少信息");
                        auto 当前身份 = *实例读取.信息;
                        if (仅核固定身份)
                            当前身份.骨架就绪 = 实例.骨架就绪;
                        if (当前身份 != 实例)
                            throw std::logic_error("因果采用内容实例正式身份不符");
                    };
                    switch (实例读取.状态) {
                    case 新服务取得目标实例状态::已复用:
                        核实例身份(项.状态 == 新子需求采用状态::来源过期);
                        if (!实例读取.信息->骨架就绪 || 实例读取.完整保护.empty())
                            throw std::logic_error("因果采用内容实例正式读回不符");
                        break;
                    case 新服务取得目标实例状态::已出生待补骨架:
                        if (项.状态 != 新子需求采用状态::来源过期
                            || 项.需求节点 || 项.来源前驱具体目标)
                            throw std::logic_error("因果采用未完成骨架被用作子需求发布许可");
                        核实例身份(true);
                        记录.来源已变化 = true;
                        break;
                    case 新服务取得目标实例状态::资源失败:
                    case 新服务取得目标实例状态::依赖未就绪:
                        return 新自我筹办裁决接收状态::资源失败;
                    case 新服务取得目标实例状态::前提已变化:
                        if (实例读取.信息)
                            核实例身份(true);
                        记录.来源已变化 = true;
                        break;
                    default:
                        throw std::logic_error("因果采用已有内容实例不能正式读回");
                    }
                }
                if (项.来源前驱具体目标) {
                    if (!项.来源前驱实例 || !项.来源前驱实例->骨架就绪
                        || *项.来源前驱具体目标 != 新需求完整目标{*模板.H,
                            {模板.目标槽类型, 新需求目标形式::值, 模板.要求概念,
                             std::nullopt, std::nullopt,
                             新需求引用内容定位{项.来源前驱实例->需求节点, 模板.正式根路径}, std::nullopt}})
                        throw std::logic_error("因果采用内容具体目标与同D绑定不符");
                }
            } else {
                if (模板.H || 模板.D || 项.来源前驱实例
                    || 模板.目标槽类型 != 上下文.配置.交互者类型
                    || 模板.要求概念 != 上下文.配置.交互者人类范围)
                    throw std::logic_error("因果采用H前提混入内容实例或其它范围");
                if (项.来源前驱具体目标) {
                    const auto& 目标 = *项.来源前驱具体目标;
                    if (目标.目标存在节点 != 上下文.交互者.自我存在节点
                        || 目标.目标.目标特征类型概念节点 != 模板.目标槽类型
                        || 目标.目标.目标形式 != 新需求目标形式::值
                        || 目标.目标.目标值域概念节点 != 模板.要求概念
                        || !目标.目标.目标比较关系概念节点
                        || 目标.目标.目标变化方向 || 目标.目标.引用内容定位 || 目标.目标.新增成员来源见证)
                        throw std::logic_error("因果采用H前提具体目标不符");
                }
            }
            记录.依据.来源前端 = 项.来源前驱模板;
            记录.依据.目标实例 = 项.来源前驱实例;
        }
        const bool 已发布来源前缀 = 来源分支 && 项.状态 == 新子需求采用状态::来源过期
            && 项.需求节点.has_value();
        if (项.状态 == 新子需求采用状态::已建立 || 项.状态 == 新子需求采用状态::已复用
            || 已发布来源前缀) {
            if (已发布来源前缀) 记录.来源已变化 = true;
            if (!项.需求节点 || !有效(*项.需求节点) || !已确认.insert(*项.需求节点).second
                || (来源分支 && !项.来源前驱具体目标))
                return 新自我筹办裁决接收状态::入口拒绝;
            const auto 找到 = std::find_if(对应.对应项组.begin(), 对应.对应项组.end(),
                [&](const auto& x) {
                    检查因果提交停止(停止);
                    return x.需求.节点 == *项.需求节点;
                });
            if (找到 == 对应.对应项组.end() || !找到->需求.完整目标
                || 找到->需求.父需求节点 != 原提议.依据->请求.父需求节点
                || 找到->需求.来源承接节点 != 裁决.定位.任务节点
                || 找到->需求.来源类型 != 新需求来源类型::任务子目标
                || (来源分支
                    ? (*找到->需求.完整目标 != *项.来源前驱具体目标
                        || 找到->需求.执行域 != 新需求执行域::自我执行
                        || 找到->需求.需求主体存在节点
                            != 原提议.依据->请求.来源前驱上下文->交互者.自我存在节点)
                    : (找到->需求.完整目标->目标存在节点 != 项.原提议.目标存在节点
                        || 找到->需求.完整目标->目标.目标特征类型概念节点 != 项.原提议.目标特征类型概念节点
                        || 找到->需求.完整目标->目标.目标值域概念节点 != 项.原提议.目标值域概念节点)))
                throw std::logic_error("因果回执子需求正式身份不符");
            const auto& witness=找到->需求.完整目标->目标.新增成员来源见证;
            if(!来源分支 && (项.原提议.新增成员见证要求
                ?(!witness||witness->要求!=*项.原提议.新增成员见证要求):witness.has_value())
                )
                throw std::logic_error("因果回执新增成员来源要求不符");
            检查因果提交停止(停止);
            const auto 身份读取 = 任务服务->核验因果子需求身份(
                *原提议.依据, *项.需求节点, 停止);
            if (std::holds_alternative<新任务因果读取取消>(身份读取)) throw 新任务因果读取取消{};
            if (!std::get<bool>(身份读取)) {
                if (!来源分支)
                    throw std::logic_error("因果回执子需求完整目标或来源不符");
                // 正式静态身份已逐值核同，false只撤销当前支持，不丢已发布G/R。
                记录.来源已变化 = true;
            }
            检查因果提交停止(停止);
            记录.依据.子需求节点组.push_back(*项.需求节点);
        } else {
            if (项.需求节点) return 新自我筹办裁决接收状态::入口拒绝;
            if (项.状态 == 新子需求采用状态::来源过期) 记录.来源已变化 = true;
            else if (项.状态 != 新子需求采用状态::已无需要)
                return 新自我筹办裁决接收状态::入口拒绝;
        }
    }
    记录.子需求已承接.resize(记录.依据.子需求节点组.size(), false);
    记录.子需求承接进度.resize(记录.依据.子需求节点组.size());
    检查因果提交停止(停止);
    const bool 含需求引用 = std::any_of(等待组织.begin(), 等待组织.end(), [&](const auto& 项) {
        检查因果提交停止(停止);
        return !项.first;
    });
    if (含需求引用 && 读取因果等待边内部(nullptr, 停止) != 边)
        return 新自我筹办裁决接收状态::资源失败;
    自我筹办裁决记录 裁决记录;
    裁决记录.裁决 = 裁决; 裁决记录.已完成接收 = true;
    // 先在私有容器分配完整节点；正式采用只转移相同allocator的node_handle。
    std::map<std::uint64_t, 自我筹办裁决记录> 预备裁决;
    std::map<std::uint64_t, 因果等待记录> 预备等待;
    std::set<std::uint64_t> 预备阻塞;
    预备裁决.emplace(任务值, std::move(裁决记录));
    if (是持续服务任务缺登记对象(记录.依据.采用依据.请求))
        记录.监听 = 外设监听{外设等待种类::发现交互, {}};
    预备等待.emplace(任务值, std::move(记录));
    预备阻塞.insert(任务值);
    {
        auto 锁 = 获取因果提交锁(互斥, 停止);
        if (this->停止 || 已完成) return 新自我筹办裁决接收状态::已停止接收;
        if (读取因果等待组织已加锁(停止) != 等待组织)
            return 新自我筹办裁决接收状态::资源失败;
        const auto 当前 = 最近筹办结果.find(任务值);
        if (当前 == 最近筹办结果.end() || 当前->second.原工作 != 裁决.定位.原工作
            || 当前->second.因果子需求提议 != 原提议
            || 复核占用或旧筹办已失效已加锁(裁决.定位))
            return 新自我筹办裁决接收状态::定位已变化;
        const auto 已有等待 = 因果等待组.find(任务值);
        if (已有等待 != 因果等待组.end()) return 已有等待->second.回执 == 回执
            ? 新自我筹办裁决接收状态::精确重复 : 新自我筹办裁决接收状态::身份冲突;
        const auto 已有裁决 = 最近自我筹办裁决.find(任务值);
        if (已有裁决 != 最近自我筹办裁决.end() && 已有裁决->second.裁决 != 裁决)
            return 新自我筹办裁决接收状态::身份冲突;
        // 最后控制检查。首个正式插入开始后完整完成原采用，不中途取消。
        检查因果提交停止(停止);
        if (已有裁决 == 最近自我筹办裁决.end())
            最近自我筹办裁决.insert(预备裁决.extract(任务值));
        if (!筹办阻塞任务.contains(任务值))
            筹办阻塞任务.insert(预备阻塞.extract(任务值));
        因果等待组.insert(预备等待.extract(任务值));
        待反馈任务.erase(任务值);
        变化.notify_all();
    }
    return 新自我筹办裁决接收状态::已接收;
}

// 诊断责任：向上送出。只抽取原非执行采用尾部，不创建执行工作。
新自我因果筹办提交结果 新_任务管理线程类::实现::提交非执行筹办裁决内部(
    const 新自我筹办裁决& 裁决,
    const std::optional<新任务因果子需求提议>& 因果来源, std::stop_token 停止) {
    检查因果提交停止(停止);
    const auto 读取 = 任务服务->获取任务(裁决.定位.任务节点, 停止);
    if (std::holds_alternative<新任务因果读取取消>(读取)) throw 新任务因果读取取消{};
    const auto& 等待任务 = std::get<std::optional<新任务信息>>(读取);
    if (!等待任务) return 新自我筹办裁决接收状态::资源失败;
    const auto 告知候选=裁决.服务反馈 ? 任务服务->获取当前候选方法材料(等待任务->节点) : std::nullopt;
    检查因果提交停止(停止);
    const auto 任务值 = 裁决.定位.任务节点.值;
    auto 锁 = 获取因果提交锁(互斥, 停止);
    if (this->停止 || 已完成) return 新自我筹办裁决接收状态::已停止接收;
    const auto 当前 = 最近筹办结果.find(任务值);
    if (复核占用或旧筹办已失效已加锁(裁决.定位)
        || 当前 == 最近筹办结果.end() || 当前->second.原工作 != 裁决.定位.原工作)
        return 新自我筹办裁决接收状态::定位已变化;
    if (因果来源 && (当前->second.因果子需求提议 != 因果来源
        || (裁决.状态 == 新自我筹办裁决状态::等待材料
            && 因果来源->状态 != 新任务因果子需求提议状态::路径待选择
            && 因果来源->状态 != 新任务因果子需求提议状态::能力未支持)))
        return 新自我筹办裁决接收状态::定位已变化;
    const auto 已有 = 最近自我筹办裁决.find(任务值);
    if (已有 != 最近自我筹办裁决.end()) {
        if (已有->second.裁决 != 裁决) return 新自我筹办裁决接收状态::身份冲突;
        if (!已有->second.已完成接收) return 新自我筹办裁决接收状态::资源失败;
        待反馈任务.erase(任务值);
        return 新自我筹办裁决接收状态::精确重复;
    }
    自我筹办裁决记录 记录;
    记录.裁决 = 裁决;
    记录.已完成接收 = true;
    if (裁决.定位.原工作.学习查找) {
        using 收=新自我筹办裁决接收状态;
        const auto i=学习查找.项.find(任务值);
        const auto 基=筹办知识基线.find(任务值);
        const auto& q=裁决.定位.原工作;
        if (i==学习查找.项.end() || 基==筹办知识基线.end() || 基->second.原工作!=q
            || !基->second.学习 || !待反馈任务.contains(任务值)) return 收::定位已变化;
        if (q.学习查找->用途==新学习查找用途::检查条件) {
            auto& x=i->second;
            const bool 方向=x.材料 && x.材料->可学方向询问();
            if ((q.学习查找->来源.子项 && !当前->second.学习材料核收) || 方向) {
                if (!等待任务 || 等待任务->当前状态!=新任务状态::待检查条件
                    || 等待任务->需求节点!=x.定位.来源.D || 等待任务->任务虚拟存在节点!=x.定位.来源.Vt
                    || 等待任务->当前候选方法材料节点!=x.定位.当前材料
                    || x.当前!=查阶::待反馈 || x.工作号!=q.工作编号 || x.定位!=*q.学习查找
                    || !x.材料 || x.材料->定位!=x.定位 || x.材料->工作号!=x.工作号 || !x.材料->条件
                    || (方向 ? (基->second.学习->工作号!=x.定位.原查找号
                            || 当前->second.状态!=新任务筹办处理状态::条件筹办已完成
                            || !当前->second.工作结果 || 当前->second.工作结果->学习查找!=x.材料)
                        : (!x.定位.检查票 || x.定位.检查票->查找!=基->second.学习 || !x.材料->条件->可提交定向学习()))
                    || 裁决.状态!=新自我筹办裁决状态::等待材料) return 收::定位已变化;
                登记等待来源已加锁(*等待任务,新任务等待原因::候选条件未齐,q);
                筹办阻塞任务.insert(任务值);
                x.定位={q.学习查找->本次来源(),新学习查找用途::等待复核,q.学习查找->当前材料,q.工作编号,{},x.材料};
                登记学习等待(任务值,x,基->second.派发代次);
                最近自我筹办裁决.emplace(任务值,std::move(记录));
                x.当前=查阶::等待;
                待反馈任务.erase(任务值);
                变化.notify_all();
                return 收::已接收;
            }
            const auto& 据=当前->second.学习材料核收;
            if (!据 || x.当前!=查阶::待反馈 || x.工作号!=q.工作编号 || x.材料!=据->原工作
                || x.定位!=*q.学习查找 || x.材料->定位!=x.定位 || x.材料->工作号!=x.工作号
                || 基->second.学习->工作号!=x.定位.原查找号
                || 当前->second.状态!=新任务筹办处理状态::条件筹办已完成) return 收::定位已变化;
            // 子项建议失效且未取得同源子项，不意味着原父任务已经迁移。
            // 仅把仍持有同一候选的父项退到原查找，重新核条件，旧建议与旧检查票均不复用。
            const bool 重查=裁决.状态==新自我筹办裁决状态::任务状态变化
                && 等待任务 && 等待任务->节点==x.定位.来源.T && 等待任务->当前状态==新任务状态::待检查条件
                && 等待任务->需求节点==x.定位.来源.D && 等待任务->任务虚拟存在节点==x.定位.来源.Vt
                && 等待任务->当前候选方法材料节点==x.定位.当前材料 && !x.定位.查无子任务与执行
                && !等待任务->最近执行实例节点 && !等待任务->最近方法节点 && !等待任务->方法实例节点
                && !等待任务->完成结算节点 && 基->second.学习->当前==x.材料->当前
                && 新学习材料核收::可提议(*据->原工作);
            if (重查) {
                x.材料=基->second.学习;
                x.定位.检查票.reset();
                x.当前=查阶::就绪;
                    x.检查就绪微秒=新任务工作处理结果::单调微秒();
                待反馈任务.erase(任务值);
                调度待触发=true;
            } else {
                // 独立学习的材料子项只收回反馈，不向普通条件筹办移交，不发执行票。
                最近自我筹办裁决.emplace(任务值,std::move(记录));
                待反馈任务.erase(任务值);
                // 父项保留已消费 W1 基线和本次缺口 W2；恢复时以新检查号重取。
                if (裁决.状态!=新自我筹办裁决状态::等待材料) 筹办知识基线.erase(基);
                // 留原 W2 与候选供子项达成后核对，不能当作新检查票。
                if (裁决.状态==新自我筹办裁决状态::等待材料)
                    i->second.当前=查阶::保留原工作;
                else 学习查找.项.erase(i);
            }
            变化.notify_all();
            锁.unlock();
            try {
                (void)记录运行日志(L"任务管理线程",L"学习材料反馈核收",L"T="+std::to_wstring(任务值)
                    +L" W="+std::to_wstring(q.工作编号)+L" 状态="+std::to_wstring(static_cast<int>(裁决.状态))
                    +L" 重查="+std::to_wstring(重查));
            } catch (...) {} // 业务核收完成，日志不影响交回。
            return 收::已接收;
        }
        if (当前->second.状态!=新任务筹办处理状态::完整无候选并进入等待) return 收::定位已变化;
        auto& x=i->second;
        if (x.当前!=查阶::待反馈 || x.工作号!=q.工作编号 || !x.材料 || !x.材料->当前
            || x.材料->定位!=*q.学习查找 || !x.材料->闭包.empty()
            || 等待任务->当前状态!=新任务状态::等待条件 || 等待任务->需求节点!=x.定位.来源.D
            || 等待任务->任务虚拟存在节点!=x.定位.来源.Vt || 等待任务->当前候选方法材料节点!=x.定位.当前材料)
            return 收::定位已变化;
        const bool 空=裁决.状态==新自我筹办裁决状态::当前无可用方法;
        登记等待来源已加锁(*等待任务,空 ? 新任务等待原因::尚无方法:新任务等待原因::需求材料未到,q);
        筹办阻塞任务.insert(任务值);
        if (空) 登记学习等待(任务值,x,基->second.派发代次);
        else {x.已提醒=true;调度待触发=true;}
        最近自我筹办裁决.emplace(任务值,std::move(记录));
        x.当前=查阶::等待;
        待反馈任务.erase(任务值);
        变化.notify_all();
        return 收::已接收;
    }
    const bool 登记等待 = 学习筹办安全状态(等待任务->当前状态);
    if (裁决.服务反馈) {
        if (!登记等待 || !告知候选 || 裁决.状态!=新自我筹办裁决状态::当前无可用方法
            || 等待任务->当前候选方法材料节点!=裁决.服务反馈->材料
            || 等待任务->需求节点!=裁决.服务反馈->服务需求
            || 裁决.服务反馈->任务!=等待任务->节点 || 裁决.服务反馈->原工作号!=当前->second.原工作.工作编号
            || !有效(裁决.服务反馈->缺失方法头) || !有效(裁决.服务反馈->原需求)
            || !核服务查找结论(当前->second,*告知候选))
            return 新自我筹办裁决接收状态::定位已变化;
        待推进表达任务.reserve(待推进表达任务.size()+1);
    }
    const bool 条件筹办变化需复核 = 登记等待
        && 等待任务->当前状态 != 新任务状态::待查找方法
        && 裁决.状态 == 新自我筹办裁决状态::任务状态变化
        && 裁决.定位.原工作.种类 == 新任务工作种类::检查条件;
    auto 原因 = 新任务等待原因::需核查;
    const bool 可进入 = 裁决.状态 == 新自我筹办裁决状态::可进入执行前判断;
    if (登记等待) {
        const auto& 当前条件筹办 = 当前->second.独立条件筹办
            ? 当前->second.独立条件筹办 : 当前->second.条件筹办;
        if (裁决.状态 == 新自我筹办裁决状态::当前无可用方法)
            原因 = 当前->second.因果子需求提议
                && 当前->second.因果子需求提议->状态 == 新任务因果子需求提议状态::材料已变化
                ? 新任务等待原因::需求材料未到 : 新任务等待原因::尚无方法;
        else if (裁决.状态 == 新自我筹办裁决状态::等待材料)
            原因 = 新任务等待原因::候选条件未齐;
        else if (条件筹办变化需复核
            || (可进入 && (裁决.执行前判断->状态 == 新自我执行前判断状态::暂缓执行
                || 裁决.执行前判断->状态 == 新自我执行前判断状态::重新判断)))
            // 状态或定位已变化时复核当前目标。需核查不参加等待复核。
            原因 = 新任务等待原因::需求材料未到;
        else if (当前条件筹办 && 条件筹办为业务等待(*当前条件筹办))
            原因 = 新任务等待原因::候选条件未齐;
    }
    // 首个正式修改开始后，不在原等待组织更新中途控制取消。
    检查因果提交停止(停止);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
    try {
        const auto& 诊断条件 = 当前->second.独立条件筹办 ? 当前->second.独立条件筹办 : 当前->second.条件筹办;
        std::wostringstream 文本;
        文本 << L"任务=" << 任务值 << L" 自我裁决=" << static_cast<int>(裁决.状态)
             << L" 登记等待=" << 登记等待
             << L" 执行前判断=" << (裁决.执行前判断 ? static_cast<int>(裁决.执行前判断->状态) : -1)
             << L" 有执行工作=" << 记录.执行工作.has_value()
             << L" 等待原因=" << static_cast<int>(原因)
             << L" 条件筹办=" << (诊断条件 ? static_cast<int>(诊断条件->状态) : -1)
             << L" 方法选择=" << (诊断条件 && 诊断条件->方法选择状态 ? static_cast<int>(*诊断条件->方法选择状态) : -1)
             << L" 已完整核验=" << (诊断条件 ? 诊断条件->候选已完整核验 : false);
        (void)调试日志<调试切片::PARAM_BINDING>(L"筹办裁决", L"登记等待", 文本.str());
    } catch (...) {}
#endif
    if (登记等待) 登记等待来源已加锁(*等待任务, 原因, 裁决.定位.原工作);
    const auto& 条件筹办 = 当前->second.独立条件筹办
        ? 当前->second.独立条件筹办 : 当前->second.条件筹办;
    if (原因 == 新任务等待原因::候选条件未齐 && 条件筹办
        && 条件筹办->状态 == 新任务治理条件筹办状态::已完成
        && 条件筹办->方法选择状态 == 新任务方法选择状态::无适用结果
        && 条件筹办->候选材料节点 == 等待任务->当前候选方法材料节点) {
        // 最初的候选知识等待就登记；以原条件工作代次核对检查期间的学习变化。
        const auto 原基线 = 筹办知识基线.find(任务值);
        const auto 材料 = 调度材料.find(任务值);
        if (原基线 != 筹办知识基线.end() && 原基线->second.原工作 == 裁决.定位.原工作) {
            auto 取材任务 = 材料 != 调度材料.end() ? 材料->second.任务 : std::nullopt;
            if (取材任务 && 裁决.定位.原工作.种类 == 新任务工作种类::检查条件) {
                // W2 可新建本次执行组织。只同核这一项，原需求、候选及其它任务身份须一致。
                取材任务->方法执行组织节点 = 等待任务->方法执行组织节点;
            }
            if (取材任务 == 等待任务 && 材料->second.需求 && 材料->second.定位.完整()) {
                依赖等待项 依赖;
                依赖.调度定位 = 材料->second.定位;
                依赖.调度定位->方法执行组织节点 = 等待任务->方法执行组织节点;
                依赖.登记代次 = 原基线->second.派发代次;
                依赖.键组 = 调度等待依赖键已加锁(任务值, 材料->second.定位, 原因, &裁决.附加等待依赖键组);
                if (登记依赖等待已加锁(任务值, 依赖等待种类::调度, std::move(依赖)) == 依赖登记结果::需立即复核)
                    等待目标复核.insert(任务值);
            } else if (原基线->second.派发代次 != 就绪代次) {
                等待目标复核.insert(任务值);
            }
        }
    }
    const bool 附有材料依赖的条件等待 = 原因 == 新任务等待原因::候选条件未齐
        && 裁决.状态 == 新自我筹办裁决状态::等待材料
        && !裁决.附加等待依赖键组.empty();
    if (条件筹办变化需复核 || 附有材料依赖的条件等待)
        等待目标复核.insert(任务值);
    最近自我筹办裁决.emplace(任务值, std::move(记录));
    if (裁决.服务反馈) {
        const auto t=裁决.定位.任务节点;
        const auto i=std::ranges::find(待推进表达任务,t,&表达任务事件::任务);
        if (i==待推进表达任务.end()) 待推进表达任务.push_back({t,{},{},新服务反馈工作{*裁决.服务反馈,{}}});
        else {
            i->告知=新服务反馈工作{*裁决.服务反馈,{}};
            i->可推进时点={};
        }
    }
    最近任务后继决议.erase(任务值);
    待反馈任务.erase(任务值);
    变化.notify_all();
    return 新自我筹办裁决接收状态::已接收;
}

新自我因果筹办提交结果 新_任务管理线程类::实现::提交来源行动请求裁决内部(
    const 新自我筹办裁决& 裁决, std::stop_token 停止令牌) {
    using 接收 = 新自我筹办裁决接收状态;
    using 终态 = 新自我筹办裁决::来源行动请求回执材料::终态;
    const auto& 回执 = *裁决.来源行动请求回执;
    const bool 承接成功 = 回执.状态 == 终态::已承接;
    if (裁决.子需求回执 || 裁决.因果回执 || 裁决.本能采用 || 裁决.执行前判断
        || 裁决.唯一具备方法节点 || 裁决.唯一具备配对节点 || 裁决.唯一对应结果节点
        || !裁决.附加等待依赖键组.empty() || !回执.来源.本次发生状态
        || (回执.执行需求 && !有效(*回执.执行需求))
        || (承接成功 && (!回执.执行需求 || !回执.对应任务 || !有效(*回执.对应任务)
            || !回执.等待键组.empty()))
        || (!承接成功 && (回执.对应任务 || 回执.等待键组.empty()
            || (回执.状态 != 终态::等待正式登记 && 回执.状态 != 终态::等待本窗身份对应
                && 回执.状态 != 终态::来源不适用))))
        return 接收::入口拒绝;

    const auto 任务值 = 裁决.定位.任务节点.值;
    const auto 核定位已加锁 = [&]() -> std::optional<接收> {
        if (停止 || 已完成) return 接收::已停止接收;
        const auto 已有 = 最近自我筹办裁决.find(任务值);
        if (已有 != 最近自我筹办裁决.end() && 已有->second.裁决.定位 == 裁决.定位)
            return 已有->second.裁决 != 裁决 ? 接收::身份冲突
                : 已有->second.已完成接收 ? 接收::精确重复 : 接收::资源失败;
        const auto 当前 = 最近筹办结果.find(任务值);
        if (已有 != 最近自我筹办裁决.end() || 当前 == 最近筹办结果.end()
            || 当前->second.原工作 != 裁决.定位.原工作 || !当前->second.因果子需求提议
            || !待反馈任务.contains(任务值) || 复核占用或旧筹办已失效已加锁(裁决.定位)
            || 任务有执行保护已加锁(任务值))
            return 接收::定位已变化;
        return {};
    };

    新任务因果子需求提议 原提议;
    // 计算请求在投递和核收时分别取得当前排除集。
    std::uint64_t 代次;
    {
        auto 锁 = 获取因果提交锁(互斥, 停止令牌);
        if (const auto 结果 = 核定位已加锁()) return *结果;
        原提议 = *最近筹办结果.at(任务值).因果子需求提议;
        检查因果提交停止(停止令牌);
        const auto 原 = 筹办知识基线.find(任务值);
        if (原 == 筹办知识基线.end() || 原->second.原工作 != 裁决.定位.原工作)
            return 接收::定位已变化;
        代次 = 原->second.派发代次;
    }
    const auto 候选 = 读取唯一筹办来源行动请求(原提议);
    if (!候选 || 候选->来源 != 回执.来源 || 原提议.依据->请求.父任务节点 != 裁决.定位.任务节点)
        return 接收::定位已变化;
    if (候选->预期执行需求 && (承接成功 || 回执.执行需求)
        && 回执.执行需求 != 候选->预期执行需求)
        return 接收::身份冲突;

    if (承接成功 || 回执.执行需求) {
        const auto 读取 = 任务服务->读取需求列表任务对应(停止令牌);
        if (std::holds_alternative<新任务因果读取取消>(读取)) throw 新任务因果读取取消{};
        const auto& 对应 = std::get<新需求任务对应结果>(读取);
        if (对应.状态 == 新任务操作状态::资源失败) return 接收::资源失败;
        if (对应.状态 != 新任务操作状态::已找到)
            throw std::logic_error("source request formal demand list unavailable");
        const auto 是来源 = [&](const auto& 项) {
            return 项.需求.执行域 == 新需求执行域::自我执行
                && 项.需求.行动请求来源 == 回执.来源;
        };
        const auto Ds = std::find_if(对应.对应项组.begin(), 对应.对应项组.end(), 是来源);
        if (Ds == 对应.对应项组.end() || Ds->需求.节点 != 回执.执行需求
            || Ds->需求.需求主体存在节点 != 回执.来源.受请求者节点
            || Ds->需求.父需求节点 != 原提议.依据->请求.来源前驱上下文->完成服务父需求
            || std::count_if(Ds, 对应.对应项组.end(), 是来源) != 1)
            return 接收::身份冲突;
        if (承接成功) {
            const auto T = 任务服务->查询需求任务(*回执.执行需求, 停止令牌);
            if (std::holds_alternative<新任务因果读取取消>(T)) throw 新任务因果读取取消{};
            if (!Ds->任务 || Ds->任务->节点 != 回执.对应任务 || Ds->任务->需求节点 != 回执.执行需求
                || std::get<std::optional<稳定编码>>(T) != 回执.对应任务)
                return 接收::身份冲突;
            const auto 任务读取 = 任务服务->获取任务(*回执.对应任务, 停止令牌);
            if (std::holds_alternative<新任务因果读取取消>(任务读取)) throw 新任务因果读取取消{};
            const auto& 任务 = std::get<std::optional<新任务信息>>(任务读取);
            if (!任务 || 任务->需求节点 != 回执.执行需求) return 接收::身份冲突;
        }
    }

    if (!承接成功) {
        const auto& 材料组 = 原提议.依据->请求.来源前驱上下文->完整候选组;
        const auto 材料 = std::find_if(材料组.begin(), 材料组.end(), [&](const auto& 项) {
            return 项.正式请求 && 项.正式请求->来源 == 回执.来源 && 项.主体需求特征节点;
        });
        if (材料 == 材料组.end()) return 接收::身份冲突;
        const 新任务依赖键 F{新任务依赖键种类::节点, *材料->主体需求特征节点, {}};
        if (std::find(回执.等待键组.begin(), 回执.等待键组.end(), F) == 回执.等待键组.end()
            || (回执.状态 == 终态::来源不适用 && 回执.等待键组.size() != 1)
            || (回执.状态 != 终态::来源不适用 && 回执.等待键组.size() < 2)
            || std::any_of(回执.等待键组.begin(), 回执.等待键组.end(), [](const auto& 键) {
                return 键.种类 != 新任务依赖键种类::节点 || !有效(键.节点);
            }))
            return 接收::入口拒绝;

        const auto 边 = 读取因果等待边内部(nullptr, 停止令牌);
        auto 已取=取反馈计算(裁决.定位,新因果计算用途::来源核收,边,停止令牌);
        if (!已取) return 接收::等待因果计算;
        auto 当前读=std::move(*已取);
        if (std::holds_alternative<新任务因果读取取消>(当前读)) throw 新任务因果读取取消{};
        auto& 当前 = std::get<新任务因果子需求提议>(当前读);
        if (当前.状态 == 新任务因果子需求提议状态::资源延后
            || 当前.状态 == 新任务因果子需求提议状态::材料已变化) return 接收::资源失败;
        const auto 同次 = 读取唯一筹办来源行动请求(当前);
        if (!同次 || 同次->来源 != 回执.来源) {
            auto 锁 = 获取因果提交锁(互斥, 停止令牌);
            if (const auto 结果 = 核定位已加锁()) return *结果;
            auto& 待反馈 = 最近筹办结果.at(任务值).因果子需求提议;
            if (*待反馈 == 原提议) 待反馈 = std::move(当前);
            调度待触发 = true;
            变化.notify_all();
            return 接收::定位已变化;
        }
    }

    const auto 父读 = 任务服务->获取任务(裁决.定位.任务节点, 停止令牌);
    if (std::holds_alternative<新任务因果读取取消>(父读)) throw 新任务因果读取取消{};
    const auto& 父 = std::get<std::optional<新任务信息>>(父读);
    if (!父 || 父->需求节点 != 原提议.依据->请求.父需求节点 || !学习筹办安全状态(父->当前状态))
        return 接收::定位已变化;
    const bool 待查找方法 = 父->当前状态 == 新任务状态::待查找方法;
    std::map<std::uint64_t, 自我筹办裁决记录> 预备裁决;
    预备裁决.emplace(任务值, 自我筹办裁决记录{裁决, true});
    std::map<std::uint64_t, 来源请求等待记录> 预备等待;
    std::map<std::uint64_t, 等待来源记录> 预备等待来源;
    std::set<std::uint64_t> 预备标记{任务值};
    std::optional<来源请求依赖预备> 预备依赖;
    if (!待查找方法)
        预备等待来源.emplace(任务值, 等待来源记录{*父, 新任务等待原因::候选条件未齐, 裁决.定位.原工作});
    if (!承接成功) {
        const auto [位置, 已放入] = 预备等待.emplace(任务值, 来源请求等待记录{裁决.定位, *父, 回执});
        (void)已放入;
        预备依赖 = 预备来源请求依赖(位置->second, 代次);
    }

    auto 锁 = 获取因果提交锁(互斥, 停止令牌);
    if (const auto 结果 = 核定位已加锁()) return *结果;
    if (*最近筹办结果.at(任务值).因果子需求提议 != 原提议) return 接收::定位已变化;
    const auto 旧等待 = 等待来源.find(任务值);
    if (!待查找方法 && 旧等待 != 等待来源.end()
        && 旧等待->second.原工作 != 裁决.定位.原工作)
        return 接收::定位已变化;
    const auto 旧依赖 = 依赖等待.find({任务值, 依赖等待种类::调度});
    if (!承接成功 && 旧依赖 != 依赖等待.end()) return 接收::资源失败;
    if (来源请求等待组.contains(任务值)) return 接收::定位已变化;
    if (预备依赖) 安装来源请求依赖已加锁(预备等待.at(任务值), *预备依赖);
    if (!待查找方法 && 旧等待 != 等待来源.end()) 等待来源.erase(旧等待);
    等待来源.merge(预备等待来源);
    if (!待查找方法) 上次等待材料.erase(任务值);
    if (承接成功 && 待查找方法) 筹办阻塞任务.erase(任务值);
    else if (承接成功) 等待目标复核.merge(预备标记);
    else {
        筹办阻塞任务.merge(预备标记);
        来源请求等待组.merge(预备等待);
    }
    最近自我筹办裁决.merge(预备裁决);
    待反馈任务.erase(任务值);
    调度待触发 = true;
    变化.notify_all();
    return 接收::已接收;
}

// 诊断责任：本地记录。接收self的因果来源裁决。
新自我因果筹办提交结果 新_任务管理线程类::提交自我因果筹办裁决(
    const 新自我筹办裁决& 裁决, std::stop_token 停止) noexcept {
    if (!实现_ || !裁决.定位.完整()) return 新自我筹办裁决接收状态::入口拒绝;
    try {
        检查因果提交停止(停止);
        if ((裁决.状态 == 新自我筹办裁决状态::已处理来源行动请求)
            != 裁决.来源行动请求回执.has_value())
            return 新自我筹办裁决接收状态::入口拒绝;
        if (裁决.状态 == 新自我筹办裁决状态::已处理来源行动请求)
            return 实现_->提交来源行动请求裁决内部(裁决, 停止);
        if (裁决.状态 == 新自我筹办裁决状态::已处理因果子需求)
            return 实现_->提交因果筹办裁决内部(裁决, 停止);
        if ((裁决.状态 != 新自我筹办裁决状态::等待材料
                && 裁决.状态 != 新自我筹办裁决状态::任务状态变化)
            || 裁决.因果回执 || 裁决.子需求回执 || 裁决.本能采用 || 裁决.执行前判断
            || 裁决.唯一具备方法节点 || 裁决.唯一具备配对节点 || 裁决.唯一对应结果节点)
            return 新自我筹办裁决接收状态::入口拒绝;
        // 先确认已接收的同一工作，重投不再读取或修改提议缓存。
        {
            auto 锁 = 获取因果提交锁(实现_->互斥, 停止);
            if (实现_->停止 || 实现_->已完成) return 新自我筹办裁决接收状态::已停止接收;
            const auto 已有 = 实现_->最近自我筹办裁决.find(裁决.定位.任务节点.值);
            if (已有 != 实现_->最近自我筹办裁决.end()
                && 已有->second.裁决.定位 == 裁决.定位) {
                if (已有->second.裁决 != 裁决) return 新自我筹办裁决接收状态::身份冲突;
                return 已有->second.已完成接收 ? 新自我筹办裁决接收状态::精确重复
                    : 新自我筹办裁决接收状态::资源失败;
            }
        }
        std::optional<新任务因果子需求提议> 当前提议;
        const auto 边=实现_->读取因果等待边内部(nullptr,停止);
        auto 已取=实现_->取反馈计算(裁决.定位,新因果计算用途::裁决复核,边,停止);
        if (!已取) return 新自我筹办裁决接收状态::等待因果计算;
        if (std::holds_alternative<新任务因果读取取消>(*已取)) throw 新任务因果读取取消{};
        当前提议=std::get<新任务因果子需求提议>(std::move(*已取));
        if (当前提议->状态==新任务因果子需求提议状态::资源延后
            || 当前提议->状态==新任务因果子需求提议状态::材料已变化)
            return 新自我筹办裁决接收状态::资源失败;
        std::optional<新任务因果子需求提议> 因果来源;
        {
            auto 锁 = 获取因果提交锁(实现_->互斥, 停止);
            if (实现_->停止 || 实现_->已完成) return 新自我筹办裁决接收状态::已停止接收;
            const auto 当前 = 实现_->最近筹办结果.find(裁决.定位.任务节点.值);
            if (当前 == 实现_->最近筹办结果.end()
                || 当前->second.原工作 != 裁决.定位.原工作
                || !当前->second.因果子需求提议
                || 实现_->复核占用或旧筹办已失效已加锁(裁决.定位)
                || 实现_->任务有执行保护已加锁(裁决.定位.任务节点.值))
                return 新自我筹办裁决接收状态::定位已变化;
            const auto 已有 = 实现_->最近自我筹办裁决.find(裁决.定位.任务节点.值);
            if (已有 != 实现_->最近自我筹办裁决.end()) {
                if (已有->second.裁决 != 裁决) return 新自我筹办裁决接收状态::身份冲突;
                return 已有->second.已完成接收 ? 新自我筹办裁决接收状态::精确重复
                    : 新自我筹办裁决接收状态::资源失败;
            }
            if (当前提议) 当前->second.因果子需求提议 = std::move(当前提议);
            if (裁决.状态 == 新自我筹办裁决状态::任务状态变化
                || (当前->second.因果子需求提议->状态 != 新任务因果子需求提议状态::路径待选择
                    && 当前->second.因果子需求提议->状态 != 新任务因果子需求提议状态::能力未支持)) {
                // 旧等待材料失效。保留原工作及待反馈，旧消息结束后反馈当前提议重新裁决。
                实现_->调度待触发 = true;
                实现_->变化.notify_all();
                return 新自我筹办裁决接收状态::定位已变化;
            }
            因果来源 = 当前->second.因果子需求提议;
        }
        检查因果提交停止(停止);
        return 实现_->提交非执行筹办裁决内部(裁决, 因果来源, 停止);
    } catch (const 新任务因果读取取消&) {
        return 新任务因果读取取消{};
    } catch (const std::bad_alloc&) {
        return 新自我筹办裁决接收状态::资源失败;
    } catch (const std::exception& error) {
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
            L"提交自我因果筹办裁决", L"因果来源裁决接纳发生工程错误",error.what());
    } catch (...) {
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
            L"提交自我因果筹办裁决", L"因果来源裁决接纳发生工程错误");
    }
}

新自我筹办裁决接收状态 新_任务管理线程类::提交自我筹办裁决(
    const 新自我筹办裁决& 裁决) noexcept {
    if (!实现_ || !裁决.定位.完整() || 裁决.来源行动请求回执
        || 裁决.状态 == 新自我筹办裁决状态::已处理来源行动请求)
        return 新自我筹办裁决接收状态::入口拒绝;
    try {
        const auto 任务值 = 裁决.定位.任务节点.值;
        const auto T=裁决.定位.任务节点;
        const auto 来源任务=实现_->任务服务->获取任务(T);
        if (来源任务 && 来源任务->表达需求节点 && 裁决.状态==新自我筹办裁决状态::可进入执行前判断) {
            using R=新自我筹办裁决接收状态;
            const auto E=*来源任务->表达需求节点;
            if (!裁决.本能采用 || 裁决.定位.原工作.种类!=新任务工作种类::检查条件
                || 裁决.唯一具备方法节点!=裁决.本能采用->来源方法节点
                || 裁决.唯一具备配对节点!=裁决.本能采用->来源配对节点
                || 裁决.唯一对应结果节点!=裁决.本能采用->来源结果节点 || 裁决.执行前判断
                || 裁决.因果回执 || 裁决.子需求回执) return R::入口拒绝;
            std::map<std::uint64_t,实现::自我筹办裁决记录> 预备;
            预备.emplace(任务值,实现::自我筹办裁决记录{裁决,true});
            {
                std::lock_guard 锁(实现_->互斥);
                if (实现_->停止 || 实现_->已完成) return R::已停止接收;
                const auto i=实现_->最近筹办结果.find(任务值);
                if (实现_->复核占用或旧筹办已失效已加锁(裁决.定位) || i==实现_->最近筹办结果.end()
                    || i->second.原工作!=裁决.定位.原工作 || i->second.状态!=新任务筹办处理状态::条件筹办已完成)
                    return R::定位已变化;
                if (const auto r=实现_->最近自我筹办裁决.find(任务值);r!=实现_->最近自我筹办裁决.end())
                    return r->second.裁决==裁决 ? R::精确重复 : R::身份冲突;
                if (!实现_->待反馈任务.contains(任务值)) return R::定位已变化;
            }
            // 只接收自我已经选定的同一采用，锁外按交付来源复核并冻结。
            const auto 目标=实现_->任务服务->读取交付目标(E);
            if (!目标) return R::定位已变化;
            const auto 状态=实现_->任务服务->批准表达方法(T,E,*裁决.本能采用,目标->对象);
            try {
                const auto& a=*裁决.本能采用;
                (void)记录运行日志(L"任务管理",L"普通采用复核",
                    L"T="+std::to_wstring(T.值)+L" E="+std::to_wstring(E.值)
                    +L" 工作="+std::to_wstring(裁决.定位.原工作.工作编号)
                    +L" 方法="+std::to_wstring(a.来源方法节点.值)+L" 配对="+std::to_wstring(a.来源配对节点.值)
                    +L" 条件="+std::to_wstring(a.来源条件节点.值)+L" 结果="+std::to_wstring(a.来源结果节点.值)
                    +L" 窗口="+std::to_wstring(目标->对象.值)+L" 状态="+std::to_wstring(int(状态)));
            } catch (...) { /* 诊断不参与正式接收。 */ }
            using O=新任务操作状态;
            if (状态==O::资源失败) return R::资源失败;
            if (状态!=O::已修改 && 状态!=O::精确重复) return R::定位已变化;
            std::lock_guard 锁(实现_->互斥);
            const auto i=std::ranges::find(实现_->待推进表达任务,T,&实现::表达任务事件::任务);
            if (i==实现_->待推进表达任务.end()) return R::定位已变化;
            实现_->最近自我筹办裁决.insert(预备.extract(任务值));
            实现_->待反馈任务.erase(任务值);
            i->可推进时点={};
            实现_->变化.notify_all();
            return R::已接收;
        }
        const auto& 学习项=裁决.定位.原工作.学习查找;
        const auto* 请求=裁决.执行前判断 && 裁决.执行前判断->本能执行请求
            ? &*裁决.执行前判断->本能执行请求 : nullptr;
        const bool 执行核收=学习项 && 学习项->用途==新学习查找用途::检查条件 && 请求
            && 裁决.状态==新自我筹办裁决状态::可进入执行前判断
            && 裁决.执行前判断->状态==新自我执行前判断状态::允许执行;
        if (请求 && 请求->方向工作 && !执行核收) return 新自我筹办裁决接收状态::入口拒绝;
        if (学习项 && !执行核收) {
            const auto& q=裁决.定位.原工作;
            const bool 检查=q.学习查找->用途==新学习查找用途::检查条件;
            const auto 正常=检查 ? 新自我筹办裁决状态::等待材料 : 新自我筹办裁决状态::当前无可用方法;
            if ((裁决.状态!=正常 && 裁决.状态!=新自我筹办裁决状态::任务状态变化)
                || 裁决!=新自我筹办裁决{裁决.定位,裁决.状态}
                || q.种类!=(检查 ? 新任务工作种类::检查条件 : 新任务工作种类::查找方法))
                return 新自我筹办裁决接收状态::入口拒绝;
            return std::get<新自我筹办裁决接收状态>(实现_->提交非执行筹办裁决内部(裁决,{},实现_->停止源.get_token()));
        }
        const bool 是因果回执 = 裁决.状态 == 新自我筹办裁决状态::已处理因果子需求;
        if (是因果回执 != 裁决.因果回执.has_value())
            return 新自我筹办裁决接收状态::入口拒绝;
        if (是因果回执) {
            const auto 提交 = 实现_->提交因果筹办裁决内部(裁决, {});
            return std::get<新自我筹办裁决接收状态>(提交);
        }
        const bool 是子需求回执 = 裁决.状态 == 新自我筹办裁决状态::已处理条件子需求;
        if (是子需求回执 != 裁决.子需求回执.has_value())
            return 新自我筹办裁决接收状态::入口拒绝;
        if (是子需求回执) {
            const auto 停止令牌 = 实现_->停止源.get_token();
            const auto 补交已接收项 = [&]() {
                try { 实现_->尝试交付条件准备依据(停止令牌); }
                catch (const 新任务因果读取取消&) {}
                catch (const std::bad_alloc&) {}
                catch (const std::length_error&) {}
                // 正式record/outbox已经接收；取消或资源只延后交付，不伪撤销接收。
            };
            检查因果提交停止(停止令牌);
            if (裁决.定位.原工作.种类 != 新任务工作种类::检查条件
                || 裁决.唯一具备方法节点 || 裁决.唯一具备配对节点
                || 裁决.唯一对应结果节点 || 裁决.执行前判断 || 裁决.本能采用
                || !裁决.子需求回执->已完成处理)
                return 新自我筹办裁决接收状态::入口拒绝;
            新任务条件子需求提议 原提议;
            bool 是精确重复 = false;
            {
                std::lock_guard 锁(实现_->互斥);
                if (实现_->停止 || 实现_->已完成)
                    return 新自我筹办裁决接收状态::已停止接收;
                const auto 当前 = 实现_->最近筹办结果.find(任务值);
                if (实现_->复核占用或旧筹办已失效已加锁(裁决.定位)
                    || 当前 == 实现_->最近筹办结果.end()
                    || 当前->second.原工作 != 裁决.定位.原工作
                    || 当前->second.状态 != 新任务筹办处理状态::条件筹办已完成
                    || !当前->second.独立子需求提议)
                    return 新自我筹办裁决接收状态::定位已变化;
                const auto 已有 = 实现_->最近自我筹办裁决.find(任务值);
                if (已有 != 实现_->最近自我筹办裁决.end()) {
                    if (已有->second.裁决 != 裁决)
                        return 新自我筹办裁决接收状态::身份冲突;
                    if (!已有->second.已完成接收)
                        return 新自我筹办裁决接收状态::资源失败;
                    是精确重复 = true;
                }
                if (!是精确重复) 原提议 = *当前->second.独立子需求提议;
            }
            if (是精确重复) {
                补交已接收项();
                return 新自我筹办裁决接收状态::精确重复;
            }
            const auto& 回执 = *裁决.子需求回执;
            if (回执.原提议 != 原提议
                || 回执.项组.size() != 原提议.子需求项组.size())
                return 新自我筹办裁决接收状态::身份冲突;
            实现::自我筹办裁决记录 记录;
            记录.裁决 = 裁决;
            std::set<std::uint64_t> 成功需求;
            for (std::size_t i = 0; i < 回执.项组.size(); ++i) {
                const auto& 项 = 回执.项组[i];
                if (项.原提议 != 原提议.子需求项组[i] || 项.来源前驱模板
                    || 项.来源前驱实例 || 项.来源前驱具体目标)
                    return 新自我筹办裁决接收状态::身份冲突;
                switch (项.状态) {
                case 新子需求采用状态::已建立:
                case 新子需求采用状态::已复用:
                    if (!项.需求节点 || !有效(*项.需求节点)
                        || !成功需求.insert(项.需求节点->值).second)
                        return 新自我筹办裁决接收状态::入口拒绝;
                    记录.已确认子需求组.push_back({项.原提议, *项.需求节点});
                    break;
                case 新子需求采用状态::已无需要:
                    if (项.需求节点) return 新自我筹办裁决接收状态::入口拒绝;
                    break;
                case 新子需求采用状态::来源过期:
                    if (项.需求节点) return 新自我筹办裁决接收状态::入口拒绝;
                    记录.条件来源待重筹办 = true;
                    break;
                case 新子需求采用状态::拒绝:
                case 新子需求采用状态::结构错误:
                    if (项.需求节点) return 新自我筹办裁决接收状态::入口拒绝;
                    { HY_交接失败诊断(__LINE__); }
                    记录.条件交接失败 = true;
                    break;
                default:
                    return 新自我筹办裁决接收状态::入口拒绝;
                }
            }
            for (const auto& 子项 : 记录.已确认子需求组) {
                检查因果提交停止(停止令牌);
                const 新_任务类::方法条件准备承接凭据 凭据{原提议, 子项};
                const auto 读取 = 实现_->任务服务->读取方法条件准备静态身份(凭据, 停止令牌);
                if (std::holds_alternative<新任务因果读取取消>(读取))
                    throw 新任务因果读取取消{};
                const auto* 读回 = std::get_if<新_任务类::方法条件准备身份结果>(&读取);
                if (!读回) throw std::logic_error("条件准备静态身份回执分支非法");
                检查因果提交停止(停止令牌);
                if (读回->状态 == 新_任务类::方法条件准备身份状态::来源已变化) {
                    if (读回->静态批) throw std::logic_error("条件准备源变仍携成功静态批");
                    记录.来源变化子需求.insert(子项.需求节点.值);
                    { HY_交接失败诊断(__LINE__); }
                    记录.条件交接失败 = true;
                    continue;
                }
                switch (读回->状态) {
                case 新_任务类::方法条件准备身份状态::依赖未就绪:
                case 新_任务类::方法条件准备身份状态::未支持:
                case 新_任务类::方法条件准备身份状态::资源失败:
                    if (读回->静态批) throw std::logic_error("条件准备非成功仍携静态批");
                    return 新自我筹办裁决接收状态::资源失败;
                case 新_任务类::方法条件准备身份状态::身份一致:
                    if (!读回->静态批 || 读回->静态批->原凭据 != 凭据
                        || 读回->静态批->完整保护.empty())
                        throw std::logic_error("条件准备成功静态身份缺少真实材料");
                    break;
                default:
                    throw std::logic_error("条件准备静态身份状态未知");
                }
            }
            检查因果提交停止(停止令牌);
            const auto 当前提议 = 实现_->任务服务->提议任务条件子需求(裁决.定位.任务节点);
            if (当前提议.状态 == 新任务条件子需求提议状态::结构依赖未就绪
                && 实现_->结构依赖未就绪已停止(L"提交自我筹办裁决/提议任务条件子需求",
                    static_cast<int>(当前提议.状态), 裁决.定位.任务节点.值))
                return 新自我筹办裁决接收状态::已停止接收;
            if (当前提议.状态 == 新任务条件子需求提议状态::结构不一致)
                工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                    L"提交自我筹办裁决", L"条件子需求来源重新读取失败");
            if (当前提议.状态 == 新任务条件子需求提议状态::资源失败)
                return 新自我筹办裁决接收状态::资源失败;
            检查因果提交停止(停止令牌);
            if(!条件提议等材料(当前提议)) {
                记录.条件来源待重筹办 |= !条件提议来源一致(当前提议,原提议)
                    ||std::any_of(记录.已确认子需求组.begin(),记录.已确认子需求组.end(),[&](const auto& 已确认){
                        return 读取条件子项当前支持(当前提议,原提议,已确认.原提议)==条件子项当前支持::已变化;
                    });
            }
            记录.子需求承接组.resize(记录.已确认子需求组.size());
            记录.子需求承接完成组.resize(记录.已确认子需求组.size(), false);
            记录.条件准备依据已交付组.resize(记录.已确认子需求组.size(), false);
            记录.条件复核待触发 = true; // 首次收执后的一次补查，承接未收口先合并。
            记录.已完成接收 = true;
            // record及其每个待交付项的唯一副本全部在正式接收前预分配。
            std::map<std::uint64_t, 实现::条件准备待交付指针> 预备待交付;
            for (const auto& 子项 : 记录.已确认子需求组) {
                检查因果提交停止(停止令牌);
                const auto 项 = std::make_shared<const 实现::条件准备待交付项>(
                    实现::条件准备待交付项{裁决.定位, 原提议, 子项});
                if (!预备待交付.emplace(子项.需求节点.值, 项).second)
                    throw std::logic_error("条件准备预备待交付出现重复子需求");
            }
            std::map<std::uint64_t, 实现::自我筹办裁决记录> 预备裁决;
            std::set<std::uint64_t> 预备阻塞;
            预备裁决.emplace(任务值, std::move(记录));
            预备阻塞.insert(任务值);
            {
                std::lock_guard 锁(实现_->互斥);
                if (实现_->停止 || 实现_->已完成)
                    return 新自我筹办裁决接收状态::已停止接收;
                const auto 当前 = 实现_->最近筹办结果.find(任务值);
                if (实现_->复核占用或旧筹办已失效已加锁(裁决.定位)
                    || 当前 == 实现_->最近筹办结果.end()
                    || 当前->second.原工作 != 裁决.定位.原工作
                    || 当前->second.独立子需求提议 != 原提议)
                    return 新自我筹办裁决接收状态::定位已变化;
                const auto 已有 = 实现_->最近自我筹办裁决.find(任务值);
                if (已有 != 实现_->最近自我筹办裁决.end()) {
                    if (已有->second.裁决 != 裁决)
                        return 新自我筹办裁决接收状态::身份冲突;
                    if (!已有->second.已完成接收)
                        return 新自我筹办裁决接收状态::资源失败;
                    是精确重复 = true;
                } else {
                    for (const auto& [子D, 项] : 预备待交付) {
                        const auto 旧 = 实现_->待交付条件准备组.find(子D);
                        if (旧 != 实现_->待交付条件准备组.end()
                            && (!旧->second || 旧->second->原提议 != 项->原提议
                                || 旧->second->已确认项 != 项->已确认项))
                            throw std::logic_error("条件准备同子需求待交付原值冲突");
                    }
                    // 最后取消门。以下整数key/node_handle转移不再分配或取消。
                    检查因果提交停止(停止令牌);
                    实现_->最近自我筹办裁决.insert(预备裁决.extract(任务值));
                    for (auto 位置 = 预备待交付.begin(); 位置 != 预备待交付.end();) {
                        const auto 子D = 位置->first;
                        ++位置;
                        if (!实现_->待交付条件准备组.contains(子D))
                            实现_->待交付条件准备组.insert(预备待交付.extract(子D));
                    }
                    if (!实现_->筹办阻塞任务.contains(任务值))
                        实现_->筹办阻塞任务.insert(预备阻塞.extract(任务值));
                    实现_->待反馈任务.erase(任务值);
                    实现_->变化.notify_all();
                }
            }
            补交已接收项();
            return 是精确重复 ? 新自我筹办裁决接收状态::精确重复
                : 新自我筹办裁决接收状态::已接收;
        }
        if (裁决.状态 == 新自我筹办裁决状态::任务状态变化
            && 裁决.定位.原工作.种类 == 新任务工作种类::查找方法) {
            if (裁决.唯一具备方法节点 || 裁决.唯一具备配对节点
                || 裁决.唯一对应结果节点 || 裁决.执行前判断
                || 裁决.本能采用)
                return 新自我筹办裁决接收状态::入口拒绝;
            std::optional<新任务内容方法学习发现> 原发现;
            {
                std::lock_guard 锁(实现_->互斥);
                if (实现_->停止 || 实现_->已完成) return 新自我筹办裁决接收状态::已停止接收;
                const auto 当前 = 实现_->最近筹办结果.find(任务值);
                if (当前 == 实现_->最近筹办结果.end()
                    || 当前->second.原工作 != 裁决.定位.原工作
                    || 实现_->复核占用或旧筹办已失效已加锁(裁决.定位))
                    return 新自我筹办裁决接收状态::定位已变化;
                if (当前->second.状态 == 新任务筹办处理状态::内容结果定位未支持) {
                    if (!当前->second.工作结果 || !当前->second.工作结果->方法召回
                        || !当前->second.工作结果->方法召回->内容学习发现)
                        throw std::logic_error("内容旧工作缺少完整学习发现");
                    原发现 = 当前->second.工作结果->方法召回->内容学习发现;
                }
            }
            if (原发现) {
                const auto fresh = 实现_->任务服务->查询内容叶方法学习发现(裁决.定位.任务节点);
                if (fresh.状态 == 新任务内容学习发现状态::结构依赖未就绪
                    && 实现_->结构依赖未就绪已停止(L"提交自我筹办裁决/查询内容叶方法学习发现",
                        static_cast<int>(fresh.状态), 裁决.定位.任务节点.值))
                    return 新自我筹办裁决接收状态::已停止接收;
                if (fresh.状态 == 新任务内容学习发现状态::资源失败
                    || fresh.状态 == 新任务内容学习发现状态::查询未完成)
                    return 新自我筹办裁决接收状态::资源失败;
                if (fresh.状态 == 新任务内容学习发现状态::已形成 && !fresh.发现)
                    throw std::logic_error("内容学习发现成功但未交完整材料");
                if (fresh.状态 == 新任务内容学习发现状态::已形成 && fresh.发现 == 原发现)
                    return 新自我筹办裁决接收状态::资源失败; // 已恢复，令self重新核验，不释放仍有效工作。
                std::lock_guard 锁(实现_->互斥);
                if (实现_->停止 || 实现_->已完成) return 新自我筹办裁决接收状态::已停止接收;
                const auto 当前 = 实现_->最近筹办结果.find(任务值);
                if (当前 == 实现_->最近筹办结果.end()
                    || 当前->second.原工作 != 裁决.定位.原工作
                    || 当前->second.状态 != 新任务筹办处理状态::内容结果定位未支持
                    || !当前->second.工作结果 || !当前->second.工作结果->方法召回
                    || 当前->second.工作结果->方法召回->内容学习发现 != 原发现
                    || 实现_->复核占用或旧筹办已失效已加锁(裁决.定位)
                    || std::any_of(实现_->活动工作.begin(), 实现_->活动工作.end(),
                        [&](const auto& 项) { return 项.请求.任务节点 == 裁决.定位.任务节点; }))
                    return 新自我筹办裁决接收状态::定位已变化;
                const auto 旧裁决 = 实现_->最近自我筹办裁决.find(任务值);
                const auto 等待 = 实现_->等待来源.find(任务值);
                const auto 延后 = 实现_->筹办延后重入.find(任务值);
                if ((旧裁决 != 实现_->最近自我筹办裁决.end() && 旧裁决->second.裁决.定位 != 裁决.定位)
                    || (等待 != 实现_->等待来源.end() && 等待->second.原工作 != std::optional{裁决.定位.原工作})
                    || (延后 != 实现_->筹办延后重入.end() && 延后->second != 裁决.定位.原工作))
                    return 新自我筹办裁决接收状态::定位已变化;
                // 只释放本T该原W1控制进度；不改Vt、不清工程保护或学习占用。
                实现_->最近筹办结果.erase(当前);
                实现_->待反馈任务.erase(任务值);
                实现_->最近自我筹办裁决.erase(任务值);
                实现_->筹办阻塞任务.erase(任务值);
                实现_->等待来源.erase(任务值);
                实现_->等待目标复核.erase(任务值);
                实现_->筹办延后重入.erase(任务值);
                实现_->上次等待材料.erase(任务值);
                实现_->调度待触发 = true;
                实现_->变化.notify_all();
                return 新自我筹办裁决接收状态::已接收;
            }
        }
        const bool 可进入 = 裁决.状态
            == 新自我筹办裁决状态::可进入执行前判断;
        if (可进入) {
            if (!裁决.唯一具备方法节点 || !裁决.唯一具备配对节点
                || !裁决.唯一对应结果节点 || !裁决.执行前判断 || !裁决.本能采用
                || 裁决.本能采用->来源方法节点 != *裁决.唯一具备方法节点
                || 裁决.本能采用->来源配对节点 != *裁决.唯一具备配对节点
                || 裁决.本能采用->来源结果节点 != *裁决.唯一对应结果节点
                || 裁决.执行前判断->任务节点 != 裁决.定位.任务节点
                || 裁决.执行前判断->方法节点
                    != *裁决.唯一具备方法节点
                || 裁决.执行前判断->配对节点
                    != *裁决.唯一具备配对节点
                || 裁决.执行前判断->结果节点
                    != *裁决.唯一对应结果节点
                || (裁决.执行前判断->状态
                        == 新自我执行前判断状态::允许执行
                    && (!裁决.执行前判断->本能执行请求
                        || !裁决.执行前判断->本能执行请求->完整()
                        || 裁决.执行前判断->本能执行请求->本能采用 != 裁决.本能采用
                        || 裁决.执行前判断->本能执行请求->任务节点
                            != 裁决.定位.任务节点
                        || 裁决.执行前判断->本能执行请求->方法节点
                            != *裁决.唯一具备方法节点
                        || 裁决.执行前判断->本能执行请求->配对节点
                            != *裁决.唯一具备配对节点
                        || 裁决.执行前判断->本能执行请求->结果节点
                            != *裁决.唯一对应结果节点))
                || (裁决.执行前判断->状态
                        != 新自我执行前判断状态::允许执行
                    && 裁决.执行前判断->本能执行请求)) {
                return 新自我筹办裁决接收状态::入口拒绝;
            }
        } else if (裁决.唯一具备方法节点 || 裁决.唯一具备配对节点
            || 裁决.唯一对应结果节点 || 裁决.执行前判断 || 裁决.本能采用) {
            return 新自我筹办裁决接收状态::入口拒绝;
        }
        const bool 需要执行 = 可进入
            && 裁决.执行前判断->状态
                == 新自我执行前判断状态::允许执行;
        if (!需要执行) {
            const auto 提交 = 实现_->提交非执行筹办裁决内部(裁决, {}, {});
            return std::get<新自我筹办裁决接收状态>(提交);
        }
        {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->停止 || 实现_->已完成)
                return 新自我筹办裁决接收状态::已停止接收;
            const auto 当前 = 实现_->最近筹办结果.find(任务值);
            if (实现_->复核占用或旧筹办已失效已加锁(裁决.定位)
                || 当前 == 实现_->最近筹办结果.end()
                || 当前->second.原工作 != 裁决.定位.原工作) {
                return 新自我筹办裁决接收状态::定位已变化;
            }
            const auto 已有 = 实现_->最近自我筹办裁决.find(任务值);
            if (已有 != 实现_->最近自我筹办裁决.end()) {
                if (已有->second.裁决 != 裁决)
                    return 新自我筹办裁决接收状态::身份冲突;
                if (!已有->second.已完成接收)
                    return 新自我筹办裁决接收状态::资源失败;
                实现_->待反馈任务.erase(任务值);
                return 新自我筹办裁决接收状态::精确重复;
            }
            if (执行核收) {
                const auto it=实现_->学习查找.项.find(任务值);
                const auto& b=当前->second;
                const auto& q=*请求;
                if (!需要执行 || !实现_->待反馈任务.contains(任务值) || it==实现_->学习查找.项.end()
                    || it->second.当前!=新学习查找管理::阶段::待反馈 || it->second.定位!=*学习项
                    || it->second.工作号!=b.原工作.工作编号 || !b.工作结果 || b.工作结果->原请求!=b.原工作)
                    return 新自我筹办裁决接收状态::定位已变化;
                const auto& y=*b.工作结果;
                const auto& r=y.学习查找;
                const auto& v=y.方向许可依据;
                if (!r || !r->条件 || r!=it->second.材料 || r->工作号!=it->second.工作号 || r->定位!=*学习项
                    || !v || v->状态!=新任务治理执行方向核验状态::已核验可执行 || !y.方向选择
                    || y.方向选择->本能采用!=q.本能采用 || v->本能采用!=q.本能采用 || v->本能采用!=裁决.本能采用
                    || v->结果节点!=裁决.唯一对应结果节点 || v->预计变化阶段组!=q.预计变化阶段组
                    || v->结果获取方案!=q.结果获取方案 || !b.条件筹办 || !y.执行组织交付 || !y.执行组织交付->组织
                    || r->条件->方法!=裁决.唯一具备方法节点)
                    return 新自我筹办裁决接收状态::入口拒绝;
                if (q.方向工作) {
                    if (学习项->来源.子项 || !b.原工作.方向组织票 || r!=q.方向工作
                        || y.方向询问定义!=q.方向询问定义 || y.方向询问方案!=q.结果获取方案
                        || !r->核同方向筹办(*y.执行组织交付->组织,*b.条件筹办,*y.方向选择))
                        return 新自我筹办裁决接收状态::入口拒绝;
                } else if (!学习项->来源.子项 || !学习项->检查票 || !b.独立条件筹办
                    || b.条件筹办!=b.独立条件筹办 || !r->条件->唯一查阅配对()
                    || r->条件->配对.front()!=裁决.唯一具备配对节点)
                    return 新自我筹办裁决接收状态::入口拒绝;
            }
            std::optional<新任务工作请求> 执行工作;
            if (需要执行) {
                if (!实现_->下一工作编号 || 实现_->下一工作编号 >= 实现_->工作编号上界) {
                    return 新自我筹办裁决接收状态::资源失败;
                }
                新任务工作请求 请求;
                请求.工作编号 = 实现_->下一工作编号;
                请求.种类 = 新任务工作种类::执行本能动作;
                请求.任务节点 = 裁决.定位.任务节点;
                请求.本能执行请求 =
                    裁决.执行前判断->本能执行请求;
                执行工作 = std::move(请求);
            }
            实现::自我筹办裁决记录 记录;
            记录.裁决 = 裁决;
            记录.已完成接收 = true;
            记录.执行工作 = std::move(执行工作);
            实现_->最近自我筹办裁决.emplace(任务值, std::move(记录));
            实现_->最近任务后继决议.erase(任务值);
            if (需要执行) ++实现_->下一工作编号;
            实现_->待反馈任务.erase(任务值);
            实现_->变化.notify_all();
        }
        return 新自我筹办裁决接收状态::已接收;
    } catch (const 新任务因果读取取消&) {
        return 新自我筹办裁决接收状态::已停止接收;
    } catch (const std::bad_alloc&) {
        return 新自我筹办裁决接收状态::资源失败;
    } catch (const std::length_error&) {
        return 新自我筹办裁决接收状态::资源失败;
    } catch (...) {
        if (裁决.状态 == 新自我筹办裁决状态::已处理条件子需求)
            工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
                L"提交自我筹办裁决", L"条件准备正式接收或待交付回执发生工程错误");
        return 新自我筹办裁决接收状态::内部错误;
    }
}

新任务结果状态接收状态 新_任务管理线程类::提交结果状态通知(
    稳定编码 状态节点, bool 外设接收) noexcept {
    if (!实现_ || !有效(状态节点)) return 新任务结果状态接收状态::内部错误;
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成)
            return 新任务结果状态接收状态::已停止接收;
        // 通知只提示重读，不在调用者线程查询、核验或接纳S。
        // DEP-READY-WAKE B（设计4.3②）：同时交管理循环在锁外换算为就绪事实，匹配依赖等待组。
        实现_->待换算就绪状态.push_back(状态节点);
        // 接收状态仍换算精确依赖，按窗唤醒由同次接收的类型通知负责。
        if (!外设接收) {
            实现_->结果通知待处理 = true;
            实现_->触发条件子需求复核已加锁();
        }
        实现_->变化.notify_all();
        return 新任务结果状态接收状态::已接收待异步检测;
    } catch (const std::bad_alloc&) {
        return 新任务结果状态接收状态::资源失败;
    } catch (...) {
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
            L"提交结果状态通知", L"结果检测通知接纳失败");
    }
}

// 只传本次学习动作的定位。正式目标和名称命中均由任务所有者复读，消息不授予迁移权。
bool 新_任务管理线程类::核收学习目标提示(稳定编码 T,稳定编码 D,稳定编码 X,稳定编码 A,bool 名称) {
    if (!实现_ || 实现_->停止源.stop_requested()) return false;
    const auto& 服务=*实现_->任务服务;
    const auto t=服务.获取任务(T);
    if (!t || t->当前状态!=新任务状态::执行中 || t->需求节点!=D || t->最近执行实例节点!=X) return false;
    const auto x=服务.获取执行实例(X);
    if (!x || x->状态!=新任务执行状态::执行中 || x->任务节点!=T || x->执行服务需求!=D
        || x->普通动作节点!=A) return false;
    const auto 据=服务.读取子项执行现场(*t);
    if (!据 || !新_本能函数管理类::核同目标提示(*x,*据,名称)) return false;

    const auto 目标=名称 ? 据->父需求->需求 : D;
    新任务依赖就绪事实 事实;
    事实.需求组.push_back(目标);
    bool 重排=false;
    {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) return false;
        const auto 子=实现_->学习查找.项.find(T.值);
        if (子==实现_->学习查找.项.end()) return false;
        const auto& k=子->second.定位.来源;
        if (k.T!=T || k.D!=D || k.Vt!=据->虚拟存在 || k.实例号!=据->实例号
            || k.记录!=据->需求.记录 || !k.子项 || k.子项!=据->需求.子项) return false;
        实现_->接纳依赖就绪已加锁(事实);
        if (名称) 重排=实现_->唤醒学习父项已加锁(k,false,X);
        // 普通条件、因果和复合等待按原依赖复核，不能用查词典的 T 代替名称目标的 T。
        实现_->触发父任务条件复核已加锁(目标,名称 ? k.子项->父任务 : T);
    }
    try {
        std::wostringstream 文本;
        文本 << L"目标D=" << 目标.值 << L" T=" << T.值 << L" X=" << X.值 << L" A=" << A.值
             << L" 父目标=" << 名称 << L" 父任务=" << 据->需求.子项->父任务.值 << L" 重排=" << 重排;
        (void)记录运行日志(L"任务管理线程",L"接收学习目标就绪",文本.str());
    } catch (...) {} // 观察投影不影响已经交付的通知。
    return true;
}

新任务结果状态接收状态 新_任务管理线程类::提交需求就绪通知(
    稳定编码 需求节点) noexcept {
    if (!实现_ || !有效(需求节点)) return 新任务结果状态接收状态::内部错误;
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成)
            return 新任务结果状态接收状态::已停止接收;
        // TASK-STATE-CAUSAL 切片4：需求owner字段更新只提示重读；以需求节点为键唤醒依赖等待。
        新任务依赖就绪事实 事实;
        事实.需求组.push_back(需求节点);
        实现_->接纳依赖就绪已加锁(事实);
        return 新任务结果状态接收状态::已接收待异步检测;
    } catch (const std::bad_alloc&) {
        return 新任务结果状态接收状态::资源失败;
    } catch (...) {
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
            L"提交需求就绪通知", L"需求就绪通知接纳失败");
    }
}

新任务管理操作结果 新_任务管理线程类::请求词典等待依赖刷新(稳定编码 T) noexcept {
    if (!实现_) return {新任务管理操作状态::尚未启动, 新任务管理生命周期::未启动};
    if (!有效(T)) return {新任务管理操作状态::入口拒绝, 新任务管理生命周期::未启动};
    try {
        {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->停止 || 实现_->已完成) return 实现_->操作结果(新任务管理操作状态::无变化);
            if (!实现_->已进入) return 实现_->操作结果(新任务管理操作状态::尚未启动);
            // 独立子项无普通服务调度投影。通知仅唤醒其既有知识复核，不派执行工作。
            if (const auto i=实现_->学习查找.项.find(T.值);i!=实现_->学习查找.项.end()
                && i->second.定位.来源.子项) {
                if (i->second.当前!=新学习查找管理::阶段::等待 || i->second.已提醒)
                    return 实现_->操作结果(新任务管理操作状态::无变化);
                i->second.已提醒=true;
                实现_->调度待触发=true;
                实现_->变化.notify_all();
                return 实现_->操作结果(新任务管理操作状态::已完成);
            }
            if (实现_->词典待刷新等待依赖.contains(T.值))
                return 实现_->操作结果(新任务管理操作状态::无变化);
        }
        // 不持manager锁读取任务存在性；任务后续退出由管理循环读取当前材料收束。
        const bool 存在 = 实现_->任务服务->获取任务(T).has_value();
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成 || !存在)
            return 实现_->操作结果(新任务管理操作状态::无变化);
        const bool 新增 = 实现_->词典待刷新等待依赖.insert(T.值).second;
        实现_->变化.notify_all();
        return 实现_->操作结果(新增 ? 新任务管理操作状态::已完成 : 新任务管理操作状态::无变化);
    } catch (const std::bad_alloc&) {
        return {新任务管理操作状态::资源失败, 新任务管理生命周期::内部错误};
    } catch (...) {
        return {新任务管理操作状态::内部错误, 新任务管理生命周期::内部错误};
    }
}

新任务结果状态接收状态 新_任务管理线程类::提交词典来源就绪通知(
    const std::vector<稳定编码>& 节点组) noexcept {
    if (!实现_ || 节点组.empty()
        || std::any_of(节点组.begin(), 节点组.end(), [](稳定编码 n) { return !有效(n); }))
        return 新任务结果状态接收状态::内部错误;
    try {
        新任务依赖就绪事实 事实;
        事实.节点组 = 节点组;
        std::sort(事实.节点组.begin(), 事实.节点组.end());
        事实.节点组.erase(std::unique(事实.节点组.begin(), 事实.节点组.end()), 事实.节点组.end());
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) return 新任务结果状态接收状态::已停止接收;
        实现_->接纳依赖就绪已加锁(事实);
        实现_->变化.notify_all();
        return 新任务结果状态接收状态::已接收待异步检测;
    } catch (const std::bad_alloc&) {
        return 新任务结果状态接收状态::资源失败;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"提交词典来源就绪通知", L"来源变化通知接纳失败。");
    }
}

新任务结果状态接收状态 新_任务管理线程类::提交方法状态就绪通知(
    稳定编码 方法虚拟存在节点) noexcept {
    if (!实现_ || !有效(方法虚拟存在节点)) return 新任务结果状态接收状态::内部错误;
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成)
            return 新任务结果状态接收状态::已停止接收;
        // METHOD-LEARN-STATE（5260、8100）：方法状态形成只提示重读；以方法虚拟存在节点为节点键唤醒
        // 有候选的等待，并以“方法知识”键唤醒尚无方法的等待；R111挂起中等方法知识的任务转入待重筹办。
        新任务依赖就绪事实 事实;
        事实.节点组.push_back(方法虚拟存在节点);
        事实.方法知识 = true;
        实现_->子需求不合法方法知识变化 = true;
        // 尚未登记依赖等待的“尚无方法/候选条件未齐”任务按调度材料（候选方法闭包）比对复核。
        实现_->调度待触发 = true;
        实现_->接纳依赖就绪已加锁(事实);
        实现_->变化.notify_all();
        return 新任务结果状态接收状态::已接收待异步检测;
    } catch (const std::bad_alloc&) {
        return 新任务结果状态接收状态::资源失败;
    } catch (...) {
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
            L"提交方法状态就绪通知", L"方法状态就绪通知接纳失败");
    }
}

新任务结果状态接收状态 新_任务管理线程类::提交问题答案就绪通知(
    稳定编码 问题节点) noexcept {
    if (!实现_ || !有效(问题节点)) return 新任务结果状态接收状态::内部错误;
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成)
            return 新任务结果状态接收状态::已停止接收;
        // ASK-READ-SCENE v0.5 §3.2：问题可能已有答案只提示重读；以问题节点为节点键唤醒补问等答案的结果等待。
        const auto 等待 = 实现_->等待表达补问答案.find(问题节点);
        if (等待 != 实现_->等待表达补问答案.end()) {
            等待->second.下次读取 = std::chrono::steady_clock::time_point::min();
            实现_->变化.notify_all();
        }
        新任务依赖就绪事实 事实;
        事实.节点组.push_back(问题节点);
        实现_->接纳依赖就绪已加锁(事实);
        return 新任务结果状态接收状态::已接收待异步检测;
    } catch (const std::bad_alloc&) {
        return 新任务结果状态接收状态::资源失败;
    } catch (...) {
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__,
            L"提交问题答案就绪通知", L"问题答案就绪通知接纳失败");
    }
}

bool 新子需求合法性通知::完整() const noexcept {
    if (!父任务定位.完整() || 子需求节点组.empty()) return false;
    std::set<std::uint64_t> 已见;
    for (const auto 节点 : 子需求节点组)
        if (!有效(节点) || !已见.insert(节点.值).second) return false;
    switch (候选.种类) {
    case 新子需求不合法候选种类::条件方法:
        return 有效(候选.方法节点) && !候选.复合分解 && !候选.因果依据;
    case 新子需求不合法候选种类::复合分解:
        return 候选.复合分解.has_value() && !候选.因果依据
            && 候选.复合分解->任务节点 == 父任务定位.任务节点;
    case 新子需求不合法候选种类::因果路径:
        return 候选.因果依据.has_value() && !候选.复合分解;
    }
    return false;
}

新子需求合法性通知接收状态 新_任务管理线程类::提交子需求不合法通知(
    const 新子需求合法性通知& 通知) noexcept {
    using S = 新子需求合法性通知接收状态;
    if (!实现_ || !通知.完整()) return S::入口拒绝;
    try {
        const auto 任务值 = 通知.父任务定位.任务节点.值;
        // 已加锁调用；返回运行期候选缓存是否补入了新的不合法子需求。
        const auto 记入依据 = [&]() {
            auto& 组 = 实现_->子需求不合法挂起[任务值];
            auto 位置 = std::find_if(组.begin(), 组.end(),
                [&](const auto& 依据) { return 依据.候选 == 通知.候选; });
            if (位置 == 组.end()) {
                组.push_back({通知.候选, {}});
                位置 = std::prev(组.end());
            }
            bool 新增 = false;
            for (const auto 节点 : 通知.子需求节点组)
                新增 = 位置->子需求.insert(节点.值).second || 新增;
            return 新增;
        };
        // R112（5260 §5.5第6项）：经任务owner把通知所列子需求并入父任务“不合法子需求”特征。
        bool 特征已变 = false;
        const auto 写入特征 = [&]() -> std::optional<S> {
            switch (实现_->任务服务->更新任务不合法子需求(
                通知.父任务定位.任务节点, 通知.子需求节点组, {})) {
            case 新任务操作状态::已修改: 特征已变 = true; return std::nullopt;
            case 新任务操作状态::无变化: return std::nullopt;
            case 新任务操作状态::任务不存在: return S::任务状态已变化;
            default: return S::内部错误;
            }
        };
        {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->停止 || 实现_->已完成) return S::已停止接收;
            if (!实现_->已进入) return S::资源失败; // 尚未启动：由自我按既有重投间隔重投。
        }
        const auto 父 = 实现_->任务服务->获取任务(通知.父任务定位.任务节点);
        if (!父) return S::任务状态已变化;
        if (父->当前状态 == 新任务状态::子需求不合法) {
            // 补记：父任务已挂起，只把新的不合法子需求写入特征（不迁移状态）。
            if (const auto 失败 = 写入特征()) return *失败;
            std::lock_guard 锁(实现_->互斥);
            if (实现_->停止 || 实现_->已完成) return S::已停止接收;
            const bool 缓存新增 = 记入依据();
            实现_->子需求不合法已读回.erase(任务值);
            if (!缓存新增 && !特征已变) return S::精确重复;
            // 新排除项：重新筹办一次，排除后找其它方法。
            实现_->子需求不合法等方法知识.erase(任务值);
            实现_->子需求不合法待重筹办.insert(任务值);
            实现_->变化.notify_all();
            return S::已接收;
        }
        if (父->当前状态 != 新任务状态::待查找方法
            && 父->当前状态 != 新任务状态::待检查条件
            && 父->当前状态 != 新任务状态::等待条件) return S::任务状态已变化;
        // 进入挂起：统一入口在状态提交前写入“不合法子需求”特征（原因＝子需求不合法通知）。
        const auto 写入 = 实现_->任务服务->迁移任务状态(通知.父任务定位.任务节点,
            新任务状态::子需求不合法, {新任务状态迁移原因种类::子需求不合法通知, 通知.子需求节点组});
        switch (写入) {
        case 新任务操作状态::已修改: break;
        case 新任务操作状态::无变化:
            // 并发已处挂起（入口同状态不写因素）：按补记写入特征。
            if (const auto 失败 = 写入特征()) return *失败;
            break;
        case 新任务操作状态::任务状态不允许:
        case 新任务操作状态::任务不存在: return S::任务状态已变化;
        case 新任务操作状态::资源失败: return S::资源失败;
        default: return S::内部错误; // 含持久登记尚未扩展时的入口拒绝。
        }
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) return S::已停止接收;
        // 分配失败时状态与特征已写入、缓存未记：自我重投后按“已处挂起”补记。
        (void)记入依据();
        实现_->子需求不合法已读回.erase(任务值);
        实现_->子需求不合法等方法知识.erase(任务值);
        实现_->子需求不合法待重筹办.insert(任务值); // 挂起后重新筹办，排除依据中的候选找其它方法
        实现_->清除筹办控制记录已加锁(任务值);
        实现_->调度待触发 = true;
        实现_->变化.notify_all();
        return S::已接收;
    } catch (const std::bad_alloc&) { return S::资源失败;
    } catch (const std::length_error&) { return S::资源失败;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交子需求不合法通知", L"父任务挂起接纳发生工程错误", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交子需求不合法通知", L"父任务挂起接纳发生未知工程错误");
    }
}

std::optional<新任务筹办排除集> 新_任务管理线程类::读取筹办排除集(
    稳定编码 任务节点) const noexcept {
    if (!实现_) return std::nullopt;
    try {
        std::lock_guard 锁(实现_->互斥);
        return 实现_->筹办排除集已加锁(任务节点.值);
    } catch (...) { return std::nullopt; } // 只有分配失败：调用方按资源延后重试。
}

新子需求合法性通知接收状态 新_任务管理线程类::提交子需求恢复合法通知(
    const 新子需求合法性通知& 通知) noexcept {
    using S = 新子需求合法性通知接收状态;
    if (!实现_ || !通知.完整()) return S::入口拒绝;
    try {
        const auto 任务值 = 通知.父任务定位.任务节点.值;
        {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->停止 || 实现_->已完成) return S::已停止接收;
            if (!实现_->已进入) return S::资源失败;
            // 运行期候选缓存与特征同步：所列子需求已恢复合法，从全部候选中移除。
            if (const auto 位置 = 实现_->子需求不合法挂起.find(任务值);
                位置 != 实现_->子需求不合法挂起.end()) {
                for (auto& 依据 : 位置->second)
                    for (const auto 节点 : 通知.子需求节点组) 依据.子需求.erase(节点.值);
                std::erase_if(位置->second, [](const auto& 依据) { return 依据.子需求.empty(); });
                if (位置->second.empty()) 实现_->子需求不合法挂起.erase(位置);
            }
        }
        // R112（5260 §5.5第7项）：是否全部恢复以“不合法子需求”特征为准。
        const auto 当前 = 实现_->任务服务->读取任务不合法子需求(通知.父任务定位.任务节点);
        if (!当前) return S::任务状态已变化;
        std::set<稳定编码> 剩余(当前->begin(), 当前->end());
        for (const auto 节点 : 通知.子需求节点组) 剩余.erase(节点);
        const auto 父 = 实现_->任务服务->获取任务(通知.父任务定位.任务节点);
        if (!父) return S::任务状态已变化;
        const bool 挂起中 = 父->当前状态 == 新任务状态::子需求不合法;
        bool 已写回 = false;
        if (剩余.empty() && 挂起中) {
            // 全部恢复：统一入口在状态提交前从特征移除所列子需求（原因＝子需求恢复合法）。
            const auto 写入 = 实现_->任务服务->迁移任务状态(通知.父任务定位.任务节点,
                新任务状态::待查找方法, {新任务状态迁移原因种类::子需求恢复合法, 通知.子需求节点组});
            switch (写入) {
            case 新任务操作状态::已修改: 已写回 = true; break;
            case 新任务操作状态::无变化:
            case 新任务操作状态::任务状态不允许: break; // 状态已变化：下面只移除特征。
            case 新任务操作状态::任务不存在: return S::任务状态已变化;
            case 新任务操作状态::资源失败: return S::资源失败; // 特征未改，重投时重新判定。
            default: return S::内部错误;
            }
        }
        if (!已写回) {
            switch (实现_->任务服务->更新任务不合法子需求(
                通知.父任务定位.任务节点, {}, 通知.子需求节点组)) {
            case 新任务操作状态::已修改:
            case 新任务操作状态::无变化: break;
            case 新任务操作状态::任务不存在: return S::任务状态已变化;
            default: return S::内部错误;
            }
        }
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) return S::已停止接收;
        实现_->子需求不合法已读回.erase(任务值);
        if (剩余.empty()) {
            实现_->子需求不合法挂起.erase(任务值);
            实现_->子需求不合法待重筹办.erase(任务值);
            实现_->子需求不合法等方法知识.erase(任务值);
            if (已写回) {
                实现_->清除筹办控制记录已加锁(任务值);
                实现_->调度材料.erase(任务值);
                实现_->调度待触发 = true;
            }
        } else if (挂起中) {
            // 部分恢复：被移除的候选重新可选，挂起中的任务再筹办一次。
            实现_->子需求不合法等方法知识.erase(任务值);
            实现_->子需求不合法待重筹办.insert(任务值);
        }
        实现_->变化.notify_all();
        return S::已接收;
    } catch (const std::bad_alloc&) { return S::资源失败;
    } catch (const std::length_error&) { return S::资源失败;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交子需求恢复合法通知", L"父任务恢复接纳发生工程错误", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"提交子需求恢复合法通知", L"父任务恢复接纳发生未知工程错误");
    }
}

新自我任务后继接收状态 新_任务管理线程类::提交自我任务后继决议(
    const 新任务结果反馈定位& 定位,
    const 新自我任务后继决议& 决议) noexcept {
    if (!实现_ || !定位.完整()
        || 决议.任务节点 != 定位.任务节点
        || 决议.执行实例节点 != 定位.执行实例节点
        || 决议.影响评估节点 != 定位.影响评估节点) {
        return 新自我任务后继接收状态::入口拒绝;
    }
    调试内部::筹办计时 分段耗时(L"提交自我任务后继决议", 定位.任务节点.值);
    try {
        bool 本次无材料=false;
        std::optional<新本能词典读取回执> 查阅;
        std::optional<稳定编码> 方向表达;
        {
            分段耗时.记(L"等管理锁");
            std::lock_guard 锁(实现_->互斥);
            分段耗时.记(L"取得管理锁");
            if (实现_->停止 || 实现_->已完成) {
                return 新自我任务后继接收状态::已停止接收;
            }
            const auto 已有决议 = 实现_->最近任务后继决议.find(
                定位.任务节点.值);
            if (已有决议 != 实现_->最近任务后继决议.end()) {
                return 已有决议->second == 决议
                    ? 新自我任务后继接收状态::精确重复
                    : 新自我任务后继接收状态::入口拒绝;
            }
            const auto 当前 = 实现_->最近执行结果.find(定位.任务节点.值);
            if (当前 == 实现_->最近执行结果.end()
                || 当前->second.状态
                    != 新任务执行处理状态::已完成影响评估
                || 当前->second.原工作 != 定位.原工作
                || !当前->second.独立读回
                || !当前->second.独立读回->执行
                || !当前->second.独立读回->影响评估
                || 当前->second.独立读回->执行->节点
                    != 定位.执行实例节点
                || 当前->second.独立读回->影响评估->节点
                    != 定位.影响评估节点) {
                return 新自我任务后继接收状态::定位已变化;
            }
            本次无材料=新_本能函数管理类::本次来源无材料(*当前->second.独立读回->执行).value_or(false);
            查阅=当前->second.独立读回->执行->词典读取;
            方向表达=当前->second.独立读回->执行->方向询问结果节点;
        }
        分段耗时.记(L"准备发布后继");
        const auto 发布 = 实现_->任务服务->发布自我任务后继决议(决议);
分段耗时.记(L"核对后继回执");
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        if (方向表达) try {
            (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程",L"询问后继",[&]{
                return L"T="+std::to_wstring(定位.任务节点.值)+L" X="+std::to_wstring(定位.执行实例节点.值)
                    +L" E="+std::to_wstring(方向表达->值)+L" decision="+std::to_wstring(int(决议.类型))
                    +L" publish="+std::to_wstring(int(发布.状态));
            });
        } catch (...) {}
        if (查阅) try {
            (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务管理线程",L"词典实际结局",[&]{
                return L"T="+std::to_wstring(定位.任务节点.值)+L" X="+std::to_wstring(定位.执行实例节点.值)
                    +L" word="+std::to_wstring(查阅->词条.值)+L" F="+std::to_wstring(查阅->材料特征.值)
                    +L" R="+std::to_wstring(查阅->查询来源.查询记录)+L" A="+std::to_wstring(查阅->动作.值)
                    +L" Q="+std::to_wstring(查阅->材料Q ? 查阅->材料Q->值 : 0)
                    +L" result="+std::to_wstring(int(查阅->查阅结局))+L" adoption="+std::to_wstring(int(查阅->采用阶段))
                    +L" decision="+std::to_wstring(int(决议.类型))+L" publish="+std::to_wstring(int(发布.状态));
            });
        } catch (...) {}
#endif
        新自我任务后继接收状态 状态 =
            新自我任务后继接收状态::内部错误;
        switch (发布.状态) {
        case 新任务治理后继发布状态::已发布并读回:
            状态 = 新自我任务后继接收状态::已发布并读回; break;
        case 新任务治理后继发布状态::精确重复:
            状态 = 新自我任务后继接收状态::精确重复; break;
        case 新任务治理后继发布状态::定位已变化:
        case 新任务治理后继发布状态::需求信息待完善:
            // 完整性或确认依据已变化，旧完成决议失效；不发布完成，
            // 也不把业务等待升级为工程错误。
            状态 = 新自我任务后继接收状态::定位已变化; break;
        case 新任务治理后继发布状态::任务状态已变化:
            状态 = 新自我任务后继接收状态::任务状态已变化; break;
        case 新任务治理后继发布状态::状态发布失败:
            状态 = 新自我任务后继接收状态::状态发布失败; break;
        case 新任务治理后继发布状态::资源失败:
            状态 = 新自我任务后继接收状态::资源失败; break;
        case 新任务治理后继发布状态::结构不一致:
        default:
            状态 = 新自我任务后继接收状态::内部错误; break;
        }
        std::optional<新任务信息> 等待任务;
        if ((状态 == 新自我任务后继接收状态::已发布并读回
                || 状态 == 新自我任务后继接收状态::精确重复)
            && 决议.类型 == 新自我任务后继类型::等待)
            等待任务 = 实现_->任务服务->获取任务(定位.任务节点);
        if ((状态 == 新自我任务后继接收状态::已发布并读回
                || 状态 == 新自我任务后继接收状态::精确重复)
            && 决议.类型 == 新自我任务后继类型::等待 && !等待任务)
            return 新自我任务后继接收状态::资源失败;
        if (状态 == 新自我任务后继接收状态::已发布并读回
            || 状态 == 新自我任务后继接收状态::精确重复) {
            // 后继决议已发布：该任务状态已变（完成、失败、等待等）。锁外读出它所属的需求，
            // 只触发以该需求为已确认子需求的父任务条件复核。
            const auto 后继任务 = 等待任务 ? 等待任务 : 实现_->任务服务->获取任务(定位.任务节点);
            if (查阅 && 后继任务) try {
                std::wostringstream 文;
                文 << L"T=" << 后继任务->节点.值 << L" D=" << 后继任务->需求节点.值
                    << L" X=" << 定位.执行实例节点.值 << L" A=" << 查阅->动作.值
                    << L" W=" << 查阅->词条.值 << L" F=" << 查阅->材料特征.值
                    << L" Q=" << (查阅->材料Q ? 查阅->材料Q->值 : 0)
                    << L" 采用=" << (查阅->采用阶段==新词典材料采用阶段::已采用)
                    << L" 评估=" << 定位.影响评估节点.值 << L" 同执行=" << (后继任务->最近执行实例节点==定位.执行实例节点)
                    << L" 终态=" << int(后继任务->当前状态);
                (void)记录运行日志(L"任务管理线程",L"词典后继独读",文.str());
            } catch (...) {} // 原执行独读与正式后继回读的观察投影。
            // 先核原 T 已在等待，再交付独立表达任务。未交接时原结果定位仍在，重入只取同一 E。
            std::optional<稳定编码> 字段任务,原窗,双栏;
            bool 已按学习来源准备=false;
            if (方向表达) {
                using R=新自我任务后继接收状态;
                using O=新任务操作状态;
                if (!等待任务 || 等待任务->当前状态!=新任务状态::等待条件
                    || 等待任务->最近执行实例节点!=定位.执行实例节点) return R::定位已变化;
                分段耗时.记(L"建立或取得表达任务");
                const auto t=实现_->任务服务->建立或取得表达任务(*方向表达);
                分段耗时.记(L"表达任务复核");
                if (t.状态==O::资源失败 || t.状态==O::预期已变化) return R::资源失败;
                if ((t.状态!=O::已建立 && t.状态!=O::已复用) || !t.任务节点
                    || 实现_->任务服务->查询表达需求任务(*方向表达)!=t.任务节点) return R::内部错误;
                const auto te=实现_->任务服务->获取任务(*t.任务节点);
                if (!te || te->表达需求节点!=方向表达 || te->节点==定位.任务节点) return R::内部错误;
                新任务调度材料项 项;
                项.任务=te;
                bool 学习来源;
                { std::lock_guard 锁(实现_->互斥); 学习来源=实现_->学习查找.项.contains(定位.任务节点.值); }
                if (!学习来源) {
                    if (实现_->外设窗口读取) 原窗=实现_->外设窗口读取(项);
                    const auto 冻结=实现_->任务服务->读取主动双栏交付(定位.任务节点,{});
                    if (冻结.状态==新主动双栏交付状态::本问已冻结 && 冻结.表达需求==方向表达) 双栏=te->节点;
                } else 已按学习来源准备=true;
                字段任务=te->节点;
                分段耗时.记(L"排队表达任务推进");
                if (te->当前状态!=新任务状态::已完成 && !实现_->排队表达任务推进(te->节点,定位.任务节点)) return R::资源失败;
            分段耗时.记(L"入队返回");
            }
            // 只用本次核收的独立读回安排复查。父任务仍须重读同一执行。
            const bool 查无=等待任务 && 等待任务->当前状态==新任务状态::等待条件
                && 本次无材料;
            std::lock_guard 锁(实现_->互斥);
            auto& 学习进度=实现_->学习查找.项;
            const auto 子=学习进度.find(定位.任务节点.值);
            const bool 是材料=后继任务 && 子!=学习进度.end() && 子->second.定位.来源.子项
                && 后继任务->需求节点==子->second.定位.来源.D
                && 后继任务->任务虚拟存在节点==子->second.定位.来源.Vt
                && 后继任务->最近执行实例节点==定位.执行实例节点;
            if (是材料 && (查无 || (决议.类型==新自我任务后继类型::完成 && 后继任务->当前状态==新任务状态::已完成))) {
                实现_->唤醒学习父项已加锁(子->second.定位.来源,查无,定位.执行实例节点);
                子->second.当前=新学习查找管理::阶段::保留原工作;
            } else if (方向表达 && 子==学习进度.end() && 后继任务 && 字段任务) {
                if (已按学习来源准备) return 新自我任务后继接收状态::定位已变化;
                // 同一 Q/T 等待本次 X 交付的 E。首次立即读，覆盖登记之前已经到达的答复。
                实现_->等待表达补问答案.insert_or_assign(后继任务->需求节点,
                    实现::表达补问等待{后继任务->节点,*方向表达,std::chrono::steady_clock::time_point::min(),原窗,双栏,定位.执行实例节点});
            } else if (方向表达) {
                if (子==学习进度.end() || !后继任务 || 子->second.定位.来源.子项
                    || 子->second.定位.来源.D!=后继任务->需求节点
                    || 子->second.定位.来源.Vt!=后继任务->任务虚拟存在节点)
                    return 新自我任务后继接收状态::定位已变化;
                auto& 学=子->second;
                学.定位.用途=新学习查找用途::等待复核;
                学.定位.问答=新学习问答定位{定位.执行实例节点,*方向表达,定位.原工作.工作编号};
                学.已提醒=true;
                学.当前=新学习查找管理::阶段::等待;
            } else if (后继任务 && !是材料)
                实现_->触发父任务条件复核已加锁(后继任务->需求节点, 后继任务->节点);
            if (等待任务 && 等待任务->当前状态 == 新任务状态::等待条件
                && 等待任务->最近执行实例节点 == 定位.执行实例节点)
                实现_->登记等待来源已加锁(*等待任务,
                    新任务等待原因::执行后等待, 定位.原工作);
            实现_->最近任务后继决议[定位.任务节点.值] = 决议;
            if (!是材料 && !方向表达) 实现_->标记贡献复核待触发();
            实现_->调度待触发 = true;
            实现_->待结果反馈任务.erase(定位.任务节点.值);
            // 完成状态先于完成结算发布。完成分支必须保留原结果定位，直到
            // self确认结算已经由task owner正式建立；否则结算资源失败后
            // 无法按原请求恢复。其它后继已经没有待完成的self业务步骤。
            if (是材料 || 方向表达 || 决议.类型 != 新自我任务后继类型::完成) {
                if (const auto 等待 = 实现_->结果等待任务.find(定位.任务节点.值);
                    等待 != 实现_->结果等待任务.end()
                    && 等待->second.执行实例节点 == 定位.执行实例节点
                    && !等待->second.已派发) {
                    实现_->撤销依赖等待已加锁(等待->first, 实现::依赖等待种类::结果);
                    实现_->结果等待任务.erase(等待);
                }
                实现_->阻塞任务.erase(定位.任务节点.值);
                实现_->筹办阻塞任务.erase(定位.任务节点.值);
                实现_->最近筹办结果.erase(定位.任务节点.值);
                实现_->最近自我筹办裁决.erase(定位.任务节点.值);
                实现_->最近执行结果.erase(定位.任务节点.值);
            }
            实现_->变化.notify_all();
        }
        return 状态;
    } catch (const std::bad_alloc&) {
        return 新自我任务后继接收状态::资源失败;
    } catch (...) {
        return 新自我任务后继接收状态::内部错误;
    }
}

新任务完成结算确认状态 新_任务管理线程类::确认任务完成结算(
    const 新任务结果反馈定位& 定位,
    稳定编码 结算节点) noexcept {
    if (!实现_ || !定位.完整() || !有效(结算节点)) {
        return 新任务完成结算确认状态::入口拒绝;
    }
    try {
        const auto 结算 = 实现_->任务服务->读取任务完成结算(定位.任务节点);
        if (!结算) return 新任务完成结算确认状态::尚未结算;
        // 完成的子任务所属需求（锁外读取），用于只触发其父任务的条件子需求复核。
        const auto 完成任务 = 实现_->任务服务->获取任务(定位.任务节点);
        if (结算->节点 != 结算节点
            || 结算->任务节点 != 定位.任务节点
            || 结算->执行实例节点 != 定位.执行实例节点
            || 结算->影响评估节点 != 定位.影响评估节点) {
            return 新任务完成结算确认状态::定位已变化;
        }

        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) {
            return 新任务完成结算确认状态::已停止接收;
        }
        const auto 决议 = 实现_->最近任务后继决议.find(定位.任务节点.值);
        if (决议 == 实现_->最近任务后继决议.end()) {
            return 新任务完成结算确认状态::精确重复;
        }
        if (决议->second.任务节点 != 定位.任务节点
            || 决议->second.执行实例节点 != 定位.执行实例节点
            || 决议->second.影响评估节点 != 定位.影响评估节点
            || 决议->second.类型 != 新自我任务后继类型::完成) {
            return 新任务完成结算确认状态::定位已变化;
        }
        const auto 执行结果 = 实现_->最近执行结果.find(定位.任务节点.值);
        if (执行结果 == 实现_->最近执行结果.end()
            || 执行结果->second.原工作 != 定位.原工作) {
            return 新任务完成结算确认状态::定位已变化;
        }
        if (完成任务) 实现_->触发父任务条件复核已加锁(完成任务->需求节点, 完成任务->节点);
        if (const auto 等待 = 实现_->结果等待任务.find(定位.任务节点.值);
                    等待 != 实现_->结果等待任务.end()
                    && 等待->second.执行实例节点 == 定位.执行实例节点
                    && !等待->second.已派发) {
                    实现_->撤销依赖等待已加锁(等待->first, 实现::依赖等待种类::结果);
                    实现_->结果等待任务.erase(等待);
                }
        实现_->阻塞任务.erase(定位.任务节点.值);
        实现_->筹办阻塞任务.erase(定位.任务节点.值);
        实现_->最近筹办结果.erase(定位.任务节点.值);
        实现_->最近自我筹办裁决.erase(定位.任务节点.值);
        实现_->最近执行结果.erase(定位.任务节点.值);
        实现_->最近任务后继决议.erase(决议);
        实现_->变化.notify_all();
        return 新任务完成结算确认状态::已确认;
    } catch (const std::bad_alloc&) {
        return 新任务完成结算确认状态::资源失败;
    } catch (...) {
        return 新任务完成结算确认状态::内部错误;
    }
}

新任务完成结算确认状态 新_任务管理线程类::确认任务贡献复核(
    const 新任务贡献反馈定位& 定位, const 新任务贡献推进结果& 推进) noexcept {
    if (!实现_) return 新任务完成结算确认状态::入口拒绝;
    return 实现_->确认任务贡献复核内部(定位, 推进, false);
}

新_任务管理线程类::~新_任务管理线程类() noexcept {
    if (!实现_) return;
    (void)请求停止();
    try {
        std::lock_guard 加入锁(实现_->加入互斥);
        if (实现_->线程.joinable()) {
            if (实现_->线程.get_id() == std::this_thread::get_id()) std::terminate();
            实现_->线程.join();
        }
        {
            std::lock_guard 锁(实现_->互斥);
            实现_->自我反馈接收 = {};
            实现_->自我结果反馈接收 = {};
                实现_->自我等待反馈接收 = {};
            实现_->自我贡献反馈接收 = {};
            实现_->自我最终工作唤醒 = {};
            实现_->自我来话结果就绪 = {};
            实现_->自我反馈所有者 = nullptr;
        }
        std::lock_guard 所有者锁(管理所有者互斥);
        if (管理所有者 == this) 管理所有者 = nullptr;
    } catch (...) { std::terminate(); }
}

新任务管理操作结果 新_任务管理线程类::启动(
    const 新任务管理运行配置& 配置, std::uint64_t 等待毫秒) noexcept {
    if (!实现_ || !实现_->工作线程) return {
        新任务管理操作状态::资源失败, 新任务管理生命周期::内部错误};
    try {
        std::lock_guard 加入锁(实现_->加入互斥);
        std::unique_lock 锁(实现_->互斥);
        if (实现_->停止源.stop_requested()) return 实现_->操作结果(新任务管理操作状态::入口拒绝);
        if ((配置.启用直属学习查找 && !配置.启用直属学习激活)
            || (配置.启动时开放直属学习 && !配置.启用直属学习查找)
            || !配置.邮箱容量 || 配置.邮箱容量 > 实现_->活动.max_size()
            || !配置.资源重试间隔毫秒 || !等待毫秒 || !配置.调度复核间隔毫秒
            || static_cast<std::uint64_t>(等待时长(配置.资源重试间隔毫秒).count())
                != 配置.资源重试间隔毫秒
            || static_cast<std::uint64_t>(等待时长(配置.调度复核间隔毫秒).count())
                != 配置.调度复核间隔毫秒)
            return 实现_->操作结果(新任务管理操作状态::入口拒绝);
        if (实现_->创建已尝试) return 实现_->操作结果(
            实现_->已进入 && !实现_->停止 && !实现_->已完成 && 实现_->配置 == 配置
                ? 新任务管理操作状态::已在运行 : 新任务管理操作状态::入口拒绝);
        {
            std::lock_guard 所有者锁(管理所有者互斥);
            if (管理所有者 && 管理所有者 != this)
                return 实现_->操作结果(新任务管理操作状态::所有者冲突);
            管理所有者 = this;
        }
        实现_->创建已尝试 = true;
        实现_->配置 = 配置;
        实现_->生命周期 = 新任务管理生命周期::启动中;
        锁.unlock();
        const bool 就绪 = 实现_->任务服务->初始化治理();
        std::optional<新任务治理承接结果> 服务结算任务承接;
        int 配置回执 = -1;
        bool 服务结算任务就绪 = 就绪;
        if (就绪 && 实现_->服务值结算配置) {
            服务结算任务承接 = 实现_->任务服务->承接启动结算需求任务(
                实现_->服务值结算配置->完成服务需求);
            服务结算任务就绪 = 服务结算任务承接->任务
                && 服务结算任务承接->虚拟存在
                && 服务结算任务承接->任务->需求节点
                    == 实现_->服务值结算配置->完成服务需求
                && 服务结算任务承接->虚拟存在->任务节点
                    == 服务结算任务承接->任务->节点
                && 服务结算任务承接->状态 == 新任务治理承接状态::已读回;
            if (服务结算任务就绪) {
                const auto 状态 = 服务结算任务承接->任务->当前状态;
                const auto& 建立 = 服务结算任务承接->建立结果;
                // 已在筹办的结算任务只接受原 D/T/Vt 的复用回执，任务所有者另核执行材料。
                服务结算任务就绪 = 状态 == 新任务状态::已建立 || 状态 == 新任务状态::等待条件
                    || (状态 == 新任务状态::待查找方法 && 建立 && 建立->状态 == 新任务操作状态::已复用
                        && 建立->任务节点 == 服务结算任务承接->任务->节点
                        && 建立->任务虚拟存在节点 == 服务结算任务承接->虚拟存在->节点);
            }
            if (服务结算任务就绪) {
                const auto& 配 = *实现_->服务值结算配置;
                const auto 配置状态 = 实现_->任务服务->配置自我服务结算({
                    服务结算任务承接->任务->节点, 配.完成服务需求, 配.服务根需求,
                    配.自我存在, 配.自我概念节点, 配.服务值特征,
                    配.服务值特征类型节点, 配.能力});
                配置回执 = static_cast<int>(配置状态);
                服务结算任务就绪 = 配置状态 == 新任务操作状态::已修改
                    || 配置状态 == 新任务操作状态::精确重复;
            }
            if (服务结算任务就绪) {
                锁.lock();
                实现_->服务值结算任务 = 服务结算任务承接->任务->节点;
                实现_->调度待触发 = true;
                锁.unlock();
            }
        }
        const auto 恢复执行 = 就绪
            ? 实现_->任务服务->查询等待结果任务执行()
            : std::optional<std::vector<新任务治理执行读回结果>>{};
        const bool 编号就绪 = 就绪 && 服务结算任务就绪
            && 恢复执行.has_value() && 实现_->保留工作编号();
        bool 恢复完整 = 编号就绪;
        if (就绪 && 恢复执行) {
            锁.lock();
            for (const auto& 读回 : *恢复执行) {
                if (!读回.任务 || !读回.执行
                    || 读回.任务->节点 != 读回.执行->任务节点
                    || 读回.任务->最近执行实例节点 != 读回.执行->节点
                    || (读回.状态 != 新任务治理执行读回状态::已读回等待观察
                        && 读回.状态 != 新任务治理执行读回状态::已读回等待评估
                        && 读回.状态 != 新任务治理执行读回状态::已读回影响评估)) {
                    恢复完整 = false;
                    break;
                }
                实现_->登记结果等待已加锁(读回.任务->节点, 读回.执行->节点, &*读回.执行);
            }
            锁.unlock();
        }
        if (恢复完整 && 实现_->最终消费端口) {
            const auto 绑定 = 实现_->工作线程->绑定最终服务消费端口(*实现_->最终消费端口);
            if (绑定 != 新任务工作操作状态::已完成 && 绑定 != 新任务工作操作状态::无变化)
                throw std::logic_error("最终消费工作池端口装配失败");
        }
        const auto 工作启动 = 恢复完整
            ? 实现_->工作线程->启动({配置.邮箱容量}, 等待毫秒)
            : 新任务工作操作结果{
                新任务工作操作状态::尚未启动, 新任务工作生命周期::未启动};
        锁.lock();
        if (!恢复完整 || 实现_->停止
            || (工作启动.状态 != 新任务工作操作状态::已完成
                && 工作启动.状态 != 新任务工作操作状态::已在运行)) {
            实现_->停止源.request_stop();
            实现_->生命周期 = 新任务管理生命周期::启动失败;
            实现_->已完成 = true;
            实现_->变化.notify_all();
            锁.unlock();
            (void)实现_->工作线程->请求停止();
            (void)实现_->工作线程->等待停止(等待毫秒);
            // 只在启动失败且已释放调度锁后报告各所有者本次返回，不重复承接或读取。
            try {
                std::wostringstream 摘要;
                摘要 << L"治理=" << 就绪 << L" 结算就绪=" << 服务结算任务就绪;
                if (服务结算任务承接) {
                    const auto& r = *服务结算任务承接;
                    摘要 << L" D=" << r.需求节点.值 << L" 承接=" << static_cast<int>(r.状态);
                    if (r.建立结果) 摘要 << L" 建立=" << static_cast<int>(r.建立结果->状态);
                    if (r.任务) 摘要 << L" T=" << r.任务->节点.值
                        << L" 状态=" << static_cast<int>(r.任务->当前状态)
                        << L" X=" << r.任务->最近执行实例节点.value_or(稳定编码{}).值;
                    if (r.虚拟存在) 摘要 << L" Vt=" << r.虚拟存在->节点.值;
                }
                摘要 << L" 配置=" << 配置回执 << L" 等待查询=" << 恢复执行.has_value()
                    << L" 编号就绪=" << 编号就绪 << L" 恢复完整=" << 恢复完整
                    << L" 工作池=" << static_cast<int>(工作启动.状态);
                (void)记录运行日志(L"任务管理线程", L"启动恢复拒绝", 摘要.str());
            } catch (...) { /* 观察失败不改变已判定的启动结果。 */ }
            锁.lock();
            return 实现_->操作结果(新任务管理操作状态::服务未就绪);
        }
        try { 实现_->线程 = std::thread([p = 实现_.get()] { p->运行(); }); }
        catch (...) {
            实现_->停止源.request_stop();
            实现_->生命周期 = 新任务管理生命周期::启动失败;
            实现_->已完成 = true;
            锁.unlock();
            (void)实现_->工作线程->请求停止();
            (void)实现_->工作线程->等待停止(等待毫秒);
            锁.lock();
            return 实现_->操作结果(新任务管理操作状态::资源失败);
        }
        if (!实现_->变化.wait_for(锁, 等待时长(等待毫秒), [this] {
            return 实现_->已进入 || 实现_->已完成;
        })) return 实现_->操作结果(新任务管理操作状态::等待超时);
        return 实现_->操作结果(实现_->已完成
            ? 新任务管理操作状态::内部错误 : 新任务管理操作状态::已完成);
    } catch (...) {
        实现_->停止源.request_stop();
        return {新任务管理操作状态::内部错误, 新任务管理生命周期::内部错误};
    }
}

新任务操作状态 新_任务管理线程类::提交已确认复合子需求(
    const 新任务筹办反馈定位& 定位, const 新任务复合采用请求& 请求) noexcept {
    if (!实现_ || !定位.完整() || 定位.原工作.种类 != 新任务工作种类::查找方法
        || 请求.父任务节点 != 定位.任务节点) return 新任务操作状态::入口拒绝;
    try {
        const auto 定位有效=[&]() {
            const auto 最近=实现_->最近筹办结果.find(定位.任务节点.值);
            return !实现_->停止&&!实现_->已完成&&实现_->已进入
                &&!实现_->复核占用或旧筹办已失效已加锁(定位)
                &&最近!=实现_->最近筹办结果.end()&&最近->second.原工作==定位.原工作
                &&最近->second.复合目标提议
                &&*最近->second.复合目标提议==请求.原提议;
        };
        {std::lock_guard 锁(实现_->互斥);if(!定位有效())return 新任务操作状态::任务状态不允许;}
        const auto 核验 = 实现_->任务服务->核验复合子目标采用(请求);
        if (核验 != 新任务操作状态::已找到) return 核验;
        if (请求.原提议.状态 == 新任务复合分解状态::叶子目标
            && 请求.采用组.empty() && 请求.原提议.子目标组.empty()
            && 请求.原提议.父目标.目标.引用内容定位
            && 请求.原提议.父目标.目标.引用内容定位->正式内容路径.size() == 1) {
            const auto 父 = 实现_->任务服务->获取任务(定位.任务节点);
            if (!父 || !实现_->任务服务->需求属于任务服务集(父->节点, 请求.原提议.父需求节点)
                || 父->当前状态 != 新任务状态::待查找方法) return 新任务操作状态::任务状态不允许;
            // 仅manager控制面软阻塞；与学习失效占用共用同一互斥。
            std::lock_guard 锁(实现_->互斥);
            if (!定位有效()) return 新任务操作状态::任务状态不允许;
            实现_->筹办阻塞任务.insert(定位.任务节点.值);
            实现_->等待目标复核.insert(定位.任务节点.值);
            实现_->登记等待来源已加锁(*父, 新任务等待原因::需求材料未到, 定位.原工作);
            实现_->待反馈任务.erase(定位.任务节点.值);
            实现_->变化.notify_all();
            return 新任务操作状态::已修改;
        }
        // 逐项承接是可重入的正式D→T操作；失败保留已经建立的前缀。
        std::optional<稳定编码> 筹办中补问;
        for (const auto& 项 : 请求.采用组) {
            const auto 承接 = 实现_->任务服务->承接需求任务(项.子需求节点);
            if (承接.状态 == 新任务治理承接状态::资源失败) return 新任务操作状态::资源失败;
            if (承接.状态 != 新任务治理承接状态::已读回
                && 承接.状态 != 新任务治理承接状态::已重新启用
                && 承接.状态 != 新任务治理承接状态::既有终结任务
                && 承接.状态 != 新任务治理承接状态::需求当前已满足)
                return 新任务操作状态::任务状态不允许;
            if (承接.任务 && !实现_->任务服务->需求属于任务服务集(承接.任务->节点, 项.子需求节点))
                throw std::logic_error("复合子需求承接返回与请求不一致");
            const auto& 目标 = 项.原提议.目标.目标;
            if (请求.采用组.size() == 1 && 请求.原提议.子目标组.size() == 1
                && 请求.原提议.子目标组.front() == 项.原提议
                && 目标.引用内容定位 && 目标.引用内容定位->正式内容路径.size() == 1 && 目标.目标值域概念节点
                && 承接.状态 == 新任务治理承接状态::已读回 && 承接.建立结果
                && 承接.建立结果->状态 == 新任务操作状态::已复用 && 承接.任务
                && 承接.建立结果->任务节点 == 承接.任务->节点 && 承接.任务->需求节点 == 项.子需求节点
                && !承接.任务->最近执行实例节点
                && (承接.任务->当前状态 == 新任务状态::待查找方法 || 承接.任务->当前状态 == 新任务状态::待检查条件))
                筹办中补问 = 项.子需求节点;
        }
        const auto 父 = 实现_->任务服务->获取任务(定位.任务节点);
        if (!父) return 新任务操作状态::任务状态不允许;
        if(父->当前状态==新任务状态::待查找方法) {
            std::vector<稳定编码> 采用子需求;
            for(const auto& 项:请求.采用组)采用子需求.push_back(项.子需求节点);
            const auto 推进=实现_->任务服务->迁移任务状态(定位.任务节点,新任务状态::等待条件,
                {新任务状态迁移原因种类::复合子需求提交,std::move(采用子需求)});
            if(推进!=新任务操作状态::已修改&&推进!=新任务操作状态::无变化)return 推进;
        }
        const auto 等待父=实现_->任务服务->获取任务(定位.任务节点);
        if(!等待父)return 新任务操作状态::任务状态不允许;
        std::lock_guard 锁(实现_->互斥);
        if(!定位有效())return 新任务操作状态::任务状态不允许;
        // 首次登记补查覆盖交接间隙。同一未执行补问重复登记不自唤醒，保留已到的真实触发。
        bool 需登记复核 = true;
        if (筹办中补问 && 等待父->当前状态 == 新任务状态::等待条件) {
            const auto 旧 = 实现_->复合子需求父任务.find(筹办中补问->值);
            需登记复核 = 旧 == 实现_->复合子需求父任务.end() || 旧->second != 定位.任务节点.值;
        }
        实现_->筹办阻塞任务.insert(定位.任务节点.值);
        for (const auto& 项 : 请求.采用组)
            实现_->复合子需求父任务.insert_or_assign(项.子需求节点.值, 定位.任务节点.值);
        if (需登记复核) 实现_->等待目标复核.insert(定位.任务节点.值);
        实现_->登记等待来源已加锁(*等待父, 新任务等待原因::需求材料未到, 定位.原工作);
        实现_->待反馈任务.erase(定位.任务节点.值);
        实现_->变化.notify_all();
        return 新任务操作状态::已修改;
    } catch (const std::bad_alloc&) { return 新任务操作状态::资源失败; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"复合子需求承接", L"正式复合采用发生工程错误");
    }
}

新任务承接接收结果 新_任务管理线程类::提交已确认条件子需求(
    const 新任务筹办反馈定位& 父筹办定位,
    const 新任务承接消息& 消息) noexcept {
    新任务承接接收结果 结果;
    if (!实现_) { 结果.状态 = 新任务承接接收状态::资源失败; return 结果; }
    if (!父筹办定位.完整()
        || 父筹办定位.原工作.种类 != 新任务工作种类::检查条件
        || !消息.消息编号 || !有效(消息.需求节点)
        || 消息.依据 != 新任务承接依据::自我条件子需求
        || 消息.来源状态节点 || 消息.外部要求节点 || 消息.行动请求来源) return 结果;
    try {
        // 先分配整个消息，再取得邮箱锁；失败不占用子D交接槽。
        const auto 项 = std::make_shared<实现::消息项>();
        项->消息 = 消息;
        项->父筹办定位 = 父筹办定位;
        项->可处理时点 = std::chrono::steady_clock::now();
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) {
            结果.状态 = 新任务承接接收状态::已停止接收; return 结果;
        }
        if (!实现_->已进入) {
            结果.状态 = 新任务承接接收状态::尚未启动; return 结果;
        }
        if (!实现_->子需求承接定位有效已加锁(*项)) {
            结果.状态 = 新任务承接接收状态::过期决议; return 结果;
        }
        auto& 记录 = 实现_->最近自我筹办裁决.at(父筹办定位.任务节点.值);
        const auto 位置 = std::find_if(记录.已确认子需求组.begin(),
            记录.已确认子需求组.end(), [&](const auto& 子项) {
                return 子项.需求节点 == 消息.需求节点;
            });
        const auto 序号 = static_cast<std::size_t>(
            std::distance(记录.已确认子需求组.begin(), 位置));
        if (序号 >= 记录.子需求承接组.size()) return 结果;
        if (const auto& 已有 = 记录.子需求承接组[序号]) {
            if (已有->消息 == 消息 && 已有->父筹办定位 == 父筹办定位) {
                结果.状态 = 新任务承接接收状态::精确重复;
                结果.处理结果 = 已有->结果;
            } else {
                结果.状态 = 新任务承接接收状态::身份冲突;
            }
            return 结果;
        }
        // 同种消息号不可在另一父任务或另一子D下复义。
        for (const auto& [任务值, 当前] : 实现_->最近自我筹办裁决) {
            (void)任务值;
            for (const auto& 已有 : 当前.子需求承接组) {
                if (已有 && 已有->消息.消息编号 == 消息.消息编号) {
                    结果.状态 = 新任务承接接收状态::身份冲突;
                    return 结果;
                }
            }
        }
        if (实现_->普通消息数量已加锁() >= 实现_->配置.邮箱容量) {
            结果.状态 = 新任务承接接收状态::邮箱已满; return 结果;
        }
        实现_->活动.push_back(项);
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
        项->记入队();
#endif
        记录.子需求承接组[序号] = 项;
        结果.状态 = 新任务承接接收状态::已接收;
        结果.处理结果 = 项->结果;
        实现_->变化.notify_all();
    } catch (const std::bad_alloc&) {
        结果.状态 = 新任务承接接收状态::资源失败;
    } catch (...) {
        结果.状态 = 新任务承接接收状态::内部错误;
    }
    return 结果;
}

新任务承接接收结果 新_任务管理线程类::提交消息(const 新任务承接消息& 消息) noexcept {
    return 提交承接消息内部(消息, 承接入口::普通);
}

新任务承接接收结果 新_任务管理线程类::提交词条学习子需求(const 新任务承接消息& 消息) noexcept {
    return 提交承接消息内部(消息, 承接入口::词条学习子需求);
}

新学习提示接收 新_任务管理线程类::提示学习已承接(const 新学习激活定位& p) noexcept {
    using S = 新学习提示接收;
    if (!实现_) return S::未启用;
    std::unique_lock 锁(实现_->互斥);
    if (!实现_->配置.启用直属学习激活) return S::未启用;
    if (实现_->停止源.stop_requested() || 实现_->停止 || 实现_->已完成) return S::已停止;
    const auto 结果 = 实现_->学习激活.合并(p, 实现_->配置.邮箱容量);
    if (结果 == S::身份冲突) {
        锁.unlock();
        实现_->报告工程停止("独立学习提示的来源或关联身份冲突");
        return 结果;
    }
    if (实现_->学习激活.开放 && (结果 == S::已接收 || 结果 == S::已合并)) {
        实现_->调度待触发 = true;
        锁.unlock();
        实现_->变化.notify_all();
    }
    return 结果;
}

新任务管理操作结果 新_任务管理线程类::开放直属学习激活() noexcept {
    using S = 新任务管理操作状态;
    using L = 新任务管理生命周期;
    if (!实现_) return {};
    std::unique_lock 锁(实现_->互斥);
    if (!实现_->配置.启用直属学习激活 || 实现_->停止源.stop_requested() || 实现_->停止 || 实现_->已完成
        || (实现_->生命周期 != L::等待消息 && 实现_->生命周期 != L::处理消息))
        return 实现_->操作结果(S::入口拒绝);
    if (实现_->学习激活.开放) return 实现_->操作结果(S::无变化);
    实现_->学习激活.开放 = true;
    实现_->调度待触发 = true;
    const auto 回 = 实现_->操作结果(S::已完成);
    锁.unlock();
    实现_->变化.notify_all();
    return 回;
}

新任务承接接收结果 新_任务管理线程类::提交独立学习需求(const 新任务承接消息& 消息) noexcept {
    return 提交承接消息内部(消息, 承接入口::独立学习需求);
}

新任务承接接收结果 新_任务管理线程类::提交承接消息内部(
    const 新任务承接消息& 消息, 承接入口 入口) noexcept {
    新任务承接接收结果 结果;
    if (!实现_) { 结果.状态 = 新任务承接接收状态::资源失败; return 结果; }
    if (!消息.消息编号 || !有效(消息.需求节点)) return 结果;
    const bool 是首次自动 = 消息.依据 == 新任务承接依据::自我首次复核;
    const bool 是状态自动 = 消息.依据 == 新任务承接依据::自我状态变化复核;
    const bool 是前置分界 = 消息.依据 == 新任务承接依据::自我前置分界;
    const bool 词条学习 = 入口 == 承接入口::词条学习子需求;
    const bool 独立学习 = 入口 == 承接入口::独立学习需求;
    if (词条学习 != (消息.依据 == 新任务承接依据::自我词条学习子需求)
        || 独立学习 != (消息.依据 == 新任务承接依据::自我独立学习需求)
        || ((词条学习 || 独立学习) && 消息.来源状态节点)) return 结果;
    if (消息.依据 == 新任务承接依据::外部服务要求 || 消息.外部要求节点 || 消息.行动请求来源) return 结果;
    if (是前置分界!=消息.前置分界来源.has_value())return 结果;
    if (是前置分界 && (!消息.前置分界来源->材料 || !消息.前置分界来源->材料->有效分界缺口
        || 消息.来源状态节点))return 结果;
    if ((消息.依据 == 新任务承接依据::显式请求 && 消息.来源状态节点)
        || (是首次自动 && 消息.来源状态节点)
        || (是状态自动 && (!消息.来源状态节点 || !有效(*消息.来源状态节点)))
        || (消息.依据 != 新任务承接依据::显式请求
            && !是首次自动 && !是状态自动 && !是前置分界
            && !词条学习 && !独立学习)) return 结果;
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) {
            结果.状态 = 新任务承接接收状态::已停止接收; return 结果;
        }
        if (!实现_->已进入) { 结果.状态 = 新任务承接接收状态::尚未启动; return 结果; }
        for (const auto& 项 : 实现_->活动) {
            if (项->消息.依据 != 消息.依据
                || 项->消息.消息编号 != 消息.消息编号) continue;
            if (项->消息 == 消息) {
                结果.状态 = 新任务承接接收状态::精确重复;
                结果.处理结果 = 项->结果;
            } else 结果.状态 = 新任务承接接收状态::身份冲突;
            return 结果;
        }
        if (是首次自动 || 是状态自动) {
            for (const auto& 记录 : 实现_->最近自动决议) {
                if (!记录 || 记录->消息.需求节点 != 消息.需求节点) continue;
                if (记录->消息.依据 == 消息.依据
                    && 记录->消息.来源状态节点 == 消息.来源状态节点) {
                    结果.状态 = 新任务承接接收状态::精确重复;
                    结果.处理结果 = 记录->结果;
                    return 结果;
                }
                if (是首次自动
                    || (记录->消息.来源状态节点 && 消息.来源状态节点
                        && 消息.来源状态节点->值 <= 记录->消息.来源状态节点->值)) {
                    结果.状态 = 新任务承接接收状态::过期决议;
                    return 结果;
                }
                break;
            }
            const auto 已占根数 = static_cast<std::size_t>(std::count_if(
                实现_->最近自动决议.begin(), 实现_->最近自动决议.end(),
                [](const auto& 记录) { return 记录.has_value(); }));
            const bool 已有本根 = std::any_of(
                实现_->最近自动决议.begin(), 实现_->最近自动决议.end(),
                [&](const auto& 记录) {
                    return 记录 && 记录->消息.需求节点 == 消息.需求节点;
                });
            if (!已有本根 && 已占根数 >= 实现_->最近自动决议.size()) {
                return 结果;
            }
        }
        if (实现_->普通消息数量已加锁() >= 实现_->配置.邮箱容量) {
            结果.状态 = 新任务承接接收状态::邮箱已满; return 结果;
        }
        const auto 项 = std::make_shared<实现::消息项>();
        项->消息 = 消息;
        项->可处理时点 = std::chrono::steady_clock::now();
        实现_->活动.push_back(项);
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
        项->记入队();
#endif
        结果.处理结果 = 项->结果;
        结果.状态 = 新任务承接接收状态::已接收;
        实现_->变化.notify_all();
        return 结果;
    } catch (const std::bad_alloc&) { 结果.状态 = 新任务承接接收状态::资源失败; }
    catch (...) { 结果.状态 = 新任务承接接收状态::内部错误; }
    return 结果;
}

新任务承接接收结果 新_任务管理线程类::提交外部服务需求承接(const 新任务承接消息& 消息) noexcept {
    if (!实现_) return {新任务承接接收状态::资源失败, {}};
    if (!消息.消息编号 || !有效(消息.需求节点)
        || 消息.依据 != 新任务承接依据::外部服务要求
        || !消息.外部要求节点 || !有效(*消息.外部要求节点)
        || 消息.来源状态节点 || 消息.行动请求来源) return {};
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) return {新任务承接接收状态::已停止接收, {}};
        if (!实现_->已进入) return {新任务承接接收状态::尚未启动, {}};
        for (const auto& 项 : 实现_->活动) {
            if (项->消息.依据 != 消息.依据 || 项->消息.消息编号 != 消息.消息编号) continue;
            if (项->消息 != 消息) return {新任务承接接收状态::身份冲突, {}};
            return {新任务承接接收状态::精确重复, 项->结果};
        }
        if (实现_->普通消息数量已加锁() >= 实现_->配置.邮箱容量)
            return {新任务承接接收状态::邮箱已满, {}};
        const auto 项 = std::make_shared<实现::消息项>();
        项->消息 = 消息;
        项->可处理时点 = std::chrono::steady_clock::now();
        实现_->活动.push_back(项);
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
        项->记入队();
#endif
        实现_->变化.notify_all();
        return {新任务承接接收状态::已接收, 项->结果};
    } catch (const std::bad_alloc&) { return {新任务承接接收状态::资源失败, {}};
    } catch (...) {
        工程异常终止(L"新_任务管理线程类.cpp", __LINE__, L"提交外部服务需求承接", L"外部需求交接异常");
    }
}

新任务承接接收结果 新_任务管理线程类::提交行动请求需求承接(
    const 新任务承接消息& message) noexcept {
    if(!实现_)return {新任务承接接收状态::资源失败,{}};
    if(!message.消息编号||!有效(message.需求节点)||message.依据!=新任务承接依据::行动请求
        ||!message.行动请求来源||message.外部要求节点||message.来源状态节点)return {};
    const auto& source=*message.行动请求来源;const auto& key=source.需求来源.键;
    if(!有效(key.接收消息节点)||!有效(source.需求来源.采用含义节点)
        ||!有效(source.被认知需求节点)||!有效(source.来源人类节点)||!有效(source.受请求者节点)
        ||key.原文起点>=key.原文终点||key.根出现路径.empty()
        ||std::any_of(key.根出现路径.begin(),key.根出现路径.end(),[](auto n){return n<0;}))return {};
    try {
        std::lock_guard lock(实现_->互斥);
        if(实现_->停止||实现_->已完成)return {新任务承接接收状态::已停止接收,{}};
        if(!实现_->已进入)return {新任务承接接收状态::尚未启动,{}};
        for(const auto& item:实现_->活动) {
            if(item->消息.依据!=message.依据||item->消息.消息编号!=message.消息编号)continue;
            if(item->消息!=message)return {新任务承接接收状态::身份冲突,{}};
            return {新任务承接接收状态::精确重复,item->结果};
        }
        if(实现_->普通消息数量已加锁()>=实现_->配置.邮箱容量)return {新任务承接接收状态::邮箱已满,{}};
        const auto item=std::make_shared<实现::消息项>();
        item->消息=message;item->可处理时点=std::chrono::steady_clock::now();
        实现_->活动.push_back(item);实现_->变化.notify_all();
#ifdef HY_EGO_DEBUG_LOG_MANAGER_REPLY
        item->记入队();
#endif
        return {新任务承接接收状态::已接收,item->结果};
    }catch(const std::bad_alloc&){return {新任务承接接收状态::资源失败,{}};}
    catch(const std::length_error&){return {新任务承接接收状态::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"提交行动请求需求承接",L"正式请求任务邮箱接纳不变量异常。");}
}

std::stop_token 新_任务管理线程类::读取停止令牌() const noexcept {
    if (!实现_) 工程异常终止(L"新_任务管理线程类.cpp", __LINE__, L"读取停止令牌", L"管理线程实现未建立");
    return 实现_->停止源.get_token();
}

新任务管理操作结果 新_任务管理线程类::请求停止() noexcept {
    if (!实现_) return {新任务管理操作状态::资源失败, 新任务管理生命周期::内部错误};
    实现_->停止源.request_stop();
    try {
        std::lock_guard 锁(实现_->互斥);
        if (!实现_->创建已尝试) return 实现_->操作结果(新任务管理操作状态::尚未启动);
        if (实现_->停止 || 实现_->已完成) return 实现_->操作结果(新任务管理操作状态::无变化);
        实现_->停止 = true;
        实现_->生命周期 = 新任务管理生命周期::停止中;
        实现_->变化.notify_all();
        return 实现_->操作结果(新任务管理操作状态::已完成);
    } catch (...) { return {新任务管理操作状态::内部错误, 新任务管理生命周期::内部错误}; }
}

新任务管理操作结果 新_任务管理线程类::等待停止(std::uint64_t 等待毫秒) noexcept {
    if (!实现_) return {新任务管理操作状态::资源失败, 新任务管理生命周期::内部错误};
    try {
        std::lock_guard 加入锁(实现_->加入互斥);
        std::unique_lock 锁(实现_->互斥);
        if (!实现_->线程.joinable()) return 实现_->操作结果(实现_->已加入
            ? 新任务管理操作状态::无变化 : 新任务管理操作状态::尚未启动);
        if (实现_->线程.get_id() == std::this_thread::get_id())
            return 实现_->操作结果(新任务管理操作状态::不能等待自身);
        if (!实现_->变化.wait_for(锁, 等待时长(等待毫秒), [this] { return 实现_->已完成; }))
            return 实现_->操作结果(新任务管理操作状态::等待超时);
        锁.unlock();
        实现_->线程.join();
        锁.lock();
        实现_->已加入 = true;
        return 实现_->操作结果(实现_->生命周期 == 新任务管理生命周期::内部错误
            ? 新任务管理操作状态::内部错误 : 新任务管理操作状态::已完成);
    } catch (...) { return {新任务管理操作状态::内部错误, 新任务管理生命周期::内部错误}; }
}

std::optional<新任务等待复核定位> 新_任务管理线程类::读取等待复核定位(
    std::uint64_t 复核编号) const noexcept {
    if (!实现_ || !复核编号) return std::nullopt;
    try {
        std::lock_guard 锁(实现_->互斥);
        const auto 位置 = 实现_->等待复核组.find(复核编号);
        if (实现_->停止 || 实现_->已完成 || 位置 == 实现_->等待复核组.end()
            || 位置->second.已终结) return std::nullopt;
        return 位置->second.定位;
    } catch (...) { return std::nullopt; }
}

新自我等待复核接收状态 新_任务管理线程类::提交等待复核决议(
    const 新自我等待复核决议& 决议) noexcept {
    if (!实现_ || !决议.定位.完整()
        || 决议.状态 < 新自我等待复核状态::允许重新筹办
        || 决议.状态 > 新自我等待复核状态::需核查)
        return 新自我等待复核接收状态::入口拒绝;
    try {
        if (决议.状态 == 新自我等待复核状态::允许重新筹办) {
            std::lock_guard 锁(实现_->互斥);
            if (实现_->停止 || 实现_->已完成) return 新自我等待复核接收状态::已停止接收;
            const auto p = 实现_->等待复核组.find(决议.定位.复核编号);
            if (p == 实现_->等待复核组.end()) return 新自我等待复核接收状态::定位已变化;
            if (p->second.定位 != 决议.定位) return 新自我等待复核接收状态::身份冲突;
            if (p->second.决议) return *p->second.决议 == 决议
                ? 新自我等待复核接收状态::精确重复 : 新自我等待复核接收状态::身份冲突;
            if (p->second.已终结 || !实现_->等待复核占用.contains(决议.定位.定位.任务节点.值))
                return 新自我等待复核接收状态::定位已变化;
        }
        std::optional<新需求筹办资格结果> fresh;
        if (决议.状态 == 新自我等待复核状态::允许重新筹办) {
            if (!决议.筹办资格 || 决议.筹办资格->状态 != 新需求筹办资格状态::允许筹办
                || !决议.筹办资格->需求 || 决议.筹办资格->需求->节点 != 决议.定位.定位.需求节点
                || !决议.筹办资格->当前满足 || !决议.当前满足状态
                || 决议.筹办资格->当前满足->状态 != *决议.当前满足状态)
                return 新自我等待复核接收状态::入口拒绝;
            fresh = 实现_->任务服务->复核任务筹办资格(决议.定位.定位.任务节点);
        }
        std::lock_guard 锁(实现_->互斥);
        if (实现_->停止 || 实现_->已完成) return 新自我等待复核接收状态::已停止接收;
        const auto 位置 = 实现_->等待复核组.find(决议.定位.复核编号);
        if (位置 == 实现_->等待复核组.end()) return 新自我等待复核接收状态::定位已变化;
        auto& 记录 = 位置->second;
        if (记录.定位 != 决议.定位) return 新自我等待复核接收状态::身份冲突;
        if (记录.知识直接重筹 || 记录.仅登记依赖) return 新自我等待复核接收状态::入口拒绝;
        if (记录.决议) return *记录.决议 == 决议
            ? 新自我等待复核接收状态::精确重复 : 新自我等待复核接收状态::身份冲突;
        if (记录.已终结 || !实现_->等待复核占用.contains(决议.定位.定位.任务节点.值))
            return 新自我等待复核接收状态::定位已变化;
        if (fresh) {
            if (fresh->状态 == 新需求筹办资格状态::资源失败) return 新自我等待复核接收状态::资源失败;
            if (fresh->状态 == 新需求筹办资格状态::结构依赖未就绪
                && 实现_->结构依赖未就绪已停止(L"提交等待复核决议/复核任务筹办资格",
                    static_cast<int>(fresh->状态), 决议.定位.定位.任务节点.值))
                return 新自我等待复核接收状态::已停止接收;
            if (fresh->状态 == 新需求筹办资格状态::结构不一致
                || fresh->状态 == 新需求筹办资格状态::目标定义不合法
                || fresh->状态 == 新需求筹办资格状态::需求不存在) return 新自我等待复核接收状态::内部错误;
            // 后继按实时资格重新筹办；这里只固定同一需求目标，不冻结权重或当前差距。
            if (fresh->状态 != 新需求筹办资格状态::允许筹办 || !fresh->需求
                || fresh->需求->节点 != 决议.筹办资格->需求->节点
                || fresh->需求->目标存在节点 != 决议.筹办资格->需求->目标存在节点
                || fresh->需求->目标 != 决议.筹办资格->需求->目标)
                return 新自我等待复核接收状态::筹办材料已变化;
        }
        记录.决议 = 决议;
        实现_->变化.notify_all();
        return 新自我等待复核接收状态::已接收;
    } catch (const std::bad_alloc&) { return 新自我等待复核接收状态::资源失败; }
    catch (...) { return 新自我等待复核接收状态::内部错误; }
}

新任务管理快照 新_任务管理线程类::读取快照() const noexcept {
    新任务管理快照 结果;
    if (!实现_) { 结果.生命周期 = 新任务管理生命周期::内部错误; return 结果; }
    try {
        std::lock_guard 锁(实现_->互斥);
        结果.生命周期 = 实现_->生命周期;
        结果.活动消息数 = 实现_->活动.size();
        结果.活动工作数 = 实现_->活动工作.size();
        结果.直属学习已开放 = 实现_->学习激活.开放;
        结果.自动学习已开放 = 实现_->配置.启动时开放直属学习 && 结果.直属学习已开放;
        结果.待复核学习任务数 = 实现_->学习激活.待核.size();
        结果.等待复核任务数 = 实现_->等待复核占用.size();
        结果.调度扫描在途 = std::any_of(实现_->活动工作.begin(), 实现_->活动工作.end(),
            [](const auto& 项) { return 项.请求.种类 == 新任务工作种类::读取任务调度材料; });
        for (const auto& [任务值, 项] : 实现_->调度材料) {
            if (项.状态 == 新任务调度项状态::普通可筹办
                && !实现_->筹办阻塞任务.contains(任务值)
                && !实现_->任务有执行保护已加锁(任务值)
                && !实现_->等待复核占用.contains(任务值)) ++结果.就绪工作数;
        }
        for (const auto& [任务值, 项] : 实现_->最近自我筹办裁决) {
            if (项.已完成接收 && 项.执行工作 && !项.执行工作已派发
                && !实现_->复核占用或旧筹办已失效已加锁(项.裁决.定位)
                && !std::any_of(实现_->活动工作.begin(), 实现_->活动工作.end(),
                    [&](const auto& 工作) { return 工作.请求.任务节点.值 == 任务值; })) ++结果.就绪工作数;
        }
        for (const auto& [任务值, 项] : 实现_->结果等待任务) {
            if (!项.已派发 && (项.待检测 || 实现_->结果通知待处理
                    || (项.无依赖键按时复核 && std::chrono::steady_clock::now() >= 项.下次检测时点))
                && !std::any_of(实现_->活动工作.begin(), 实现_->活动工作.end(),
                    [&](const auto& 工作) { return 工作.请求.任务节点.值 == 任务值; })) ++结果.就绪工作数;
        }
        结果.待反馈任务数 = 实现_->待反馈任务.size();
        结果.自我筹办裁决数 = static_cast<std::uint64_t>(std::count_if(
            实现_->最近自我筹办裁决.begin(),
            实现_->最近自我筹办裁决.end(), [](const auto& 项) {
                return 项.second.已完成接收;
            }));
        结果.执行结果数 = 实现_->最近执行结果.size();
        结果.停止已请求 = 实现_->停止;
        结果.线程已完成 = 实现_->已完成;
        if (实现_->服务值结算配置) {
            结果.服务值结算需求 =
                实现_->服务值结算配置->完成服务需求;
        }
        结果.服务值结算任务 = 实现_->服务值结算任务;
        结果.服务值结算方法已配置 = false;
        结果.服务值结算治理已配置 = 实现_->服务值结算配置.has_value()
            && 实现_->服务值结算任务.has_value();
    } catch (...) { 结果.生命周期 = 新任务管理生命周期::内部错误; }
    return 结果;
}

bool 新_任务管理线程类::筹办反馈计算在途(const 新任务筹办反馈定位& 定位) const {
    if (!实现_) return false;
    std::lock_guard 锁(实现_->互斥);
    return std::ranges::any_of(实现_->活动工作,[&](const auto& i){
        return i.请求.任务节点==定位.任务节点 && i.请求.因果计算
            && i.请求.因果计算->原工作号==定位.原工作.工作编号;
    });
}

std::optional<新任务因果提议可停止结果> 新_任务管理线程类::取筹办反馈提议(
    const 新任务筹办反馈定位& 定位,std::stop_token 停) {
    if (!实现_) throw std::logic_error("causal work manager missing");
    return 实现_->取反馈计算(定位,新因果计算用途::反馈取材,实现_->读取因果等待边内部(nullptr,停),停);
}

std::vector<新因果任务等待边> 新_任务管理线程类::读取因果等待边() const {
    if (!实现_) throw std::logic_error("因果等待组织尚未建立");
    return 实现_->读取因果等待边内部();
}

// 诊断责任：向上送出。完整边与工程取消分别返回，不交付部分边。
新因果等待边可停止结果 新_任务管理线程类::读取因果等待边(std::stop_token 停止) const {
    try {
        检查因果提交停止(停止);
        if (!实现_) throw std::logic_error("因果等待组织尚未建立");
        return 实现_->读取因果等待边内部(nullptr, 停止);
    } catch (const 新任务因果读取取消&) {
        return 新任务因果读取取消{};
    }
}

// 和最近筹办结果在同一临界区更新。只交付该工作已核收的选择，不授予执行资格。
std::optional<新任务方法选择结果> 新_任务管理线程类::读取同次交付选择(
    const 新任务筹办反馈定位& 定位) const {
    std::lock_guard 锁(实现_->互斥);
    const auto i=实现_->最近筹办结果.find(定位.任务节点.值);
    if (i==实现_->最近筹办结果.end() || i->second.原工作!=定位.原工作
        || 实现_->复核占用或旧筹办已失效已加锁(定位)) return {};
    for (const auto& x:实现_->待推进表达任务)
        if (x.任务==定位.任务节点) return x.同次选择;
    return {};
}

std::optional<新任务筹办处理结果> 新_任务管理线程类::读取最近筹办结果(
    稳定编码 任务节点) const noexcept {
    if (!实现_ || !有效(任务节点)) return std::nullopt;
    try {
        std::lock_guard 锁(实现_->互斥);
        const auto 位置 = 实现_->最近筹办结果.find(任务节点.值);
        return 位置 == 实现_->最近筹办结果.end()
                || 实现_->复核占用或旧筹办已失效已加锁({任务节点, 位置->second.原工作})
            ? std::nullopt
            : std::optional<新任务筹办处理结果>{位置->second};
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<新自我筹办裁决> 新_任务管理线程类::读取最近自我筹办裁决(
    稳定编码 任务节点) const noexcept {
    if (!实现_ || !有效(任务节点)) return std::nullopt;
    try {
        std::lock_guard 锁(实现_->互斥);
        const auto 位置 = 实现_->最近自我筹办裁决.find(任务节点.值);
        return 位置 == 实现_->最近自我筹办裁决.end()
                || !位置->second.已完成接收
            ? std::nullopt
            : std::optional<新自我筹办裁决>{位置->second.裁决};
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<新任务执行处理结果> 新_任务管理线程类::读取最近执行结果(
    稳定编码 任务节点) const noexcept {
    if (!实现_ || !有效(任务节点)) return std::nullopt;
    try {
        std::lock_guard 锁(实现_->互斥);
        const auto 位置 = 实现_->最近执行结果.find(任务节点.值);
        return 位置 == 实现_->最近执行结果.end()
            ? std::nullopt
            : std::optional<新任务执行处理结果>{位置->second};
    } catch (...) {
        return std::nullopt;
    }
}

新前置语言筹办接收结果 新_任务管理线程类::提交前置语言输入筹办(const 新任务前置语言输入请求& q) noexcept {
    using S=新任务工作接收状态;
    新前置语言筹办接收结果 out;
    if(!实现_||!有效(q.父任务节点)||!有效(q.父需求节点))return out;
    try {
        if(!实现_->任务服务->是前置语言材料父任务(q.父任务节点))return out;
        const auto t=实现_->任务服务->获取任务(q.父任务节点);
        if(!t||t->需求节点!=q.父需求节点)throw std::logic_error("material parent request inconsistent");
        新任务工作请求 w;
        {
            std::lock_guard 锁(实现_->互斥);
            if(实现_->停止||实现_->已完成){out.状态=S::已停止接收;return out;}
            if(!实现_->已进入||!实现_->工作线程){out.状态=S::尚未启动;return out;}
            for(const auto& item:实现_->活动工作) {
                if(item.请求.前置语言输入&&item.请求.前置语言输入->输入.来源==q.输入.来源) {
                    if(*item.请求.前置语言输入!=q){out.状态=S::身份冲突;return out;}
                    out.状态=S::精确重复;out.工作=item.请求;out.处理结果=item.结果;return out;
                }
            }
            for(const auto& 项:实现_->活动工作) {
                if(项.请求.任务节点==q.父任务节点){out.状态=S::任务已占用;return out;}
            }
            if(实现_->普通工作提交中.contains(q.父任务节点.值)
                ||实现_->任务有执行保护已加锁(q.父任务节点.值)
                ||实现_->待反馈任务.contains(q.父任务节点.值)
                ||实现_->等待复核占用.contains(q.父任务节点.值)
                ||实现_->有服务结算来源待处理已加锁(q.父任务节点.值)
                ||std::any_of(实现_->最终工作组.begin(),实现_->最终工作组.end(),[&](const auto& 项){
                    return 项.second.提交中&&项.second.工作.请求.任务节点==q.父任务节点;
                })){out.状态=S::任务已占用;return out;}
            if(实现_->活动工作.size()>=实现_->配置.邮箱容量){out.状态=S::邮箱已满;return out;}
            if(!实现_->下一工作编号||实现_->下一工作编号 >= 实现_->工作编号上界)throw std::logic_error("material work identity exhausted");
            w.工作编号=实现_->下一工作编号++;w.种类=新任务工作种类::筹办前置语言输入;w.任务节点=q.父任务节点;w.前置语言输入=q;
            out.工作=w;
        }
        const auto r=实现_->提交普通工作(w);out.状态=r.状态;
        if(r.状态==S::已接收||r.状态==S::精确重复)out.处理结果=r.处理结果;
        else out.工作.reset();
        return out;
    }catch(const std::bad_alloc&){out.状态=S::资源失败;return out;}
    catch(const std::length_error&){out.状态=S::资源失败;return out;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"接纳前置输入筹办",L"同工作接纳或父域结构异常");}
}
std::optional<新任务工作处理结果> 新_任务管理线程类::读取前置语言输入筹办结果(const 新任务工作请求& q) const noexcept {
    try {
        if(!实现_||q.种类!=新任务工作种类::筹办前置语言输入||!q.前置语言输入)return {};
        std::optional<新任务工作处理结果> r;
        {
            std::lock_guard 锁(实现_->互斥);
            const auto i=std::find_if(实现_->活动工作.begin(),实现_->活动工作.end(),[&](const auto& w){return w.请求.工作编号==q.工作编号;});
            if(i==实现_->活动工作.end()) {
                if(实现_->停止||实现_->已完成)return {};
                throw std::logic_error("accepted material work disappeared before acknowledgement");
            }
            if(i->请求!=q)throw std::logic_error("material readback request conflict");
            r=i->前置已读回;
        }
        if(r&&(!r->前置语言输入||r->原请求!=q||r->前置语言输入->原请求!=*q.前置语言输入
            ||!实现_->任务服务->是前置语言材料父任务(q.任务节点)))throw std::logic_error("material result readback corrupt");
        return r;
    }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取前置输入筹办",L"完整原结果或父域不变量异常");}
}
新任务工作操作状态 新_任务管理线程类::确认前置语言输入筹办已读回(const 新任务工作请求& q) noexcept {
    using S=新任务工作操作状态;
    try {
        if(!实现_||q.种类!=新任务工作种类::筹办前置语言输入||!q.前置语言输入)return S::入口拒绝;
        {
            std::lock_guard 锁(实现_->互斥);
            const auto i=std::find_if(实现_->活动工作.begin(),实现_->活动工作.end(),[&](const auto& w){return w.请求.工作编号==q.工作编号;});
            if(i==实现_->活动工作.end())return S::无变化;
            if(i->请求!=q||!i->前置已读回)throw std::logic_error("unread material work acknowledgement");
        }
        const auto ack=实现_->工作线程->确认结果已接收(q.工作编号,q.任务节点);
        if(ack!=S::已完成&&ack!=S::无变化)throw std::logic_error("material worker acknowledgement failed");
        std::lock_guard 锁(实现_->互斥);
        std::erase_if(实现_->活动工作,[&](const auto& w){return w.请求==q;});
        实现_->调度待触发=true;实现_->变化.notify_all();return S::已完成;
    }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认前置输入筹办",L"只读工作资源释放不变量异常");}
}
新前置语言筹办接收结果 新_任务管理线程类::提交来话模式段(const 新任务来话模式请求& q) noexcept {
    using S=新任务工作接收状态;
    新前置语言筹办接收结果 out;
    if(!实现_||!有效(q.父任务节点)||!有效(q.父需求节点))return out;
    try {
        const auto 有效父域=实现_->任务服务->尝试核来话父域(q);
        if(!有效父域.has_value()){out.状态=S::任务已占用;return out;}
        if(!*有效父域)return out;
        新任务工作请求 w;
        {
            std::unique_lock 锁(实现_->互斥);
            if(实现_->停止||实现_->已完成){out.状态=S::已停止接收;return out;}
            if(!实现_->已进入||!实现_->工作线程){out.状态=S::尚未启动;return out;}
            for(const auto& item:实现_->活动工作) {
                if(item.请求.来话模式段&&item.请求.来话模式段->输入.定位.来源.接收消息节点==q.输入.定位.来源.接收消息节点) {
                    if(*item.请求.来话模式段!=q){out.状态=S::身份冲突;return out;}
                    out.状态=S::精确重复;out.工作=item.请求;out.处理结果=item.结果;return out;
                }
            }
            for(const auto& 项:实现_->活动工作) {
            if(项.请求.任务节点==q.父任务节点){治理分段计时::记(L"来话等活动工作",项.请求.工作编号);out.状态=S::任务已占用;return out;}
            }
            const auto id=q.父任务节点.值;
            if(实现_->待反馈任务.contains(id)) {
            治理分段计时::记(L"来话等反馈",id);
                out.状态=S::任务已占用;
                const auto it=实现_->最近筹办结果.find(id);
                if(it==实现_->最近筹办结果.end())return out;
                const auto& work=it->second.原工作;
                const auto key=std::pair{q.输入.定位.来源.接收消息节点,work.工作编号};
                if (实现_->最近来话反馈占用==key) return out;
                实现_->最近来话反馈占用=key;
                const auto last=实现_->最近自我筹办裁决.find(id);
                const auto old=last!=实现_->最近自我筹办裁决.end() ? last->second.裁决.定位.原工作.工作编号 : 0;
                const auto wait=实现_->因果等待组.find(id);
                const auto prev=wait!=实现_->因果等待组.end() ? wait->second.定位.原工作.工作编号 : 0;
                const auto first=*实现_->待反馈任务.begin();
                const auto busy=实现_->复核占用或旧筹办已失效已加锁({q.父任务节点,work});
                锁.unlock();
                (void)记录运行日志(L"任务管理",L"来话等原筹办反馈",
                    L"T="+std::to_wstring(id)+L" M="+std::to_wstring(key.first.值)
                    +L" work="+std::to_wstring(key.second)+L" first="+std::to_wstring(first)
                    +L" invalid="+std::to_wstring(busy)+L" previous="+std::to_wstring(old)
                    +L" wait="+std::to_wstring(prev));
                return out;
            }
        if(实现_->任务有执行保护已加锁(id)
                ||实现_->等待复核占用.contains(q.父任务节点.值)
                ||实现_->有服务结算来源待处理已加锁(q.父任务节点.值)
                ||std::any_of(实现_->最终工作组.begin(),实现_->最终工作组.end(),[&](const auto& 项){
                    return 项.second.提交中&&项.second.工作.请求.任务节点==q.父任务节点;
            })){
#ifdef HY_EGO_DEBUG_LOG_TASK_TIMELINE
            治理分段计时::记(实现_->普通工作提交中.contains(id) ? L"来话等提交"
                : 实现_->贡献占用任务已加锁(id) ? L"来话等贡献"
                : 实现_->阻塞任务.contains(id) ? L"来话硬阻塞"
                : 实现_->结果等待任务.contains(id) ? L"来话等结果"
                : 实现_->待结果反馈任务.contains(id) ? L"来话等结果反馈"
                : 实现_->本能续接任务.contains(id) ? L"来话等续接"
                : 实现_->等待复核占用.contains(id) ? L"来话等复核"
                : 实现_->有服务结算来源待处理已加锁(id) ? L"来话等结算" : L"来话等最终提交",id);
#endif
            out.状态=S::任务已占用;return out;
        }
            if(实现_->活动工作.size()>=实现_->配置.邮箱容量){out.状态=S::邮箱已满;return out;}
            if(!实现_->下一工作编号||实现_->下一工作编号 >= 实现_->工作编号上界)throw std::logic_error("material work identity exhausted");
            w.工作编号=实现_->下一工作编号++;w.种类=新任务工作种类::筹办来话模式段;w.任务节点=q.父任务节点;w.来话模式段=q;
            out.工作=w;
        }
        const auto r=实现_->提交普通工作(w);out.状态=r.状态;
        if(r.状态==S::已接收||r.状态==S::精确重复)out.处理结果=r.处理结果;
        else out.工作.reset();
        return out;
    }catch(const std::bad_alloc&){out.状态=S::资源失败;return out;}
    catch(const std::length_error&){out.状态=S::资源失败;return out;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"接纳来话模式段",L"同工作接纳或父域结构异常");}
}
std::optional<新任务工作处理结果> 新_任务管理线程类::读取来话模式段结果(const 新任务工作请求& q) const noexcept {
    try {
        if(!实现_||q.种类!=新任务工作种类::筹办来话模式段||!q.来话模式段)return {};
        std::optional<新任务工作处理结果> r;
        {
            std::lock_guard 锁(实现_->互斥);
            const auto i=std::find_if(实现_->活动工作.begin(),实现_->活动工作.end(),[&](const auto& w){return w.请求.工作编号==q.工作编号;});
            if(i==实现_->活动工作.end()) {
                if(实现_->停止||实现_->已完成)return {};
                throw std::logic_error("accepted material work disappeared before acknowledgement");
            }
            if(i->来话停止移交||i->请求!=q)throw std::logic_error("material readback request conflict");
            r=i->前置已读回;
        }
        if(r&&(!r->来话模式段||r->原请求!=q||r->来话模式段->原请求!=*q.来话模式段
            ||r->状态!=新任务工作处理状态::来话模式段已返回||q.任务节点!=q.来话模式段->父任务节点))
            throw std::logic_error("material result readback corrupt");
        return r;
    }catch(const std::bad_alloc&){return {};}
    catch(const std::length_error&){return {};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取来话模式段",L"完整原结果或父域不变量异常");}
}
新任务工作操作状态 新_任务管理线程类::确认来话模式段已读回(const 新任务工作请求& q) noexcept {
    using S=新任务工作操作状态;
    try {
        if(!实现_||q.种类!=新任务工作种类::筹办来话模式段||!q.来话模式段)return S::入口拒绝;
        {
            std::lock_guard 锁(实现_->互斥);
            const auto i=std::find_if(实现_->活动工作.begin(),实现_->活动工作.end(),[&](const auto& w){return w.请求.工作编号==q.工作编号;});
            if(i==实现_->活动工作.end())return S::无变化;
            if(i->来话停止移交||i->请求!=q||!i->前置已读回)throw std::logic_error("unread material work acknowledgement");
        }
        const auto ack=实现_->工作线程->确认结果已接收(q.工作编号,q.任务节点);
        if(ack!=S::已完成&&ack!=S::无变化)throw std::logic_error("material worker acknowledgement failed");
        std::lock_guard 锁(实现_->互斥);
        std::erase_if(实现_->活动工作,[&](const auto& w){return w.请求==q;});
        实现_->调度待触发=true;实现_->变化.notify_all();return S::已完成;
    }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认来话模式段",L"只读工作资源释放不变量异常");}
}
新任务工作操作状态 新_任务管理线程类::移交停止来话模式段(const 新任务工作请求& q) noexcept {
    using S=新任务工作操作状态;
    if(!实现_||q.种类!=新任务工作种类::筹办来话模式段||!q.来话模式段)return S::入口拒绝;
    std::lock_guard 锁(实现_->互斥);
    for(auto& item:实现_->活动工作) {
        if(item.请求.工作编号!=q.工作编号)continue;
        if(item.请求!=q)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"停止来话取材",L"移交工作身份冲突");
        item.来话停止移交=true;
        实现_->变化.notify_all();
        return S::已完成;
    }
    return S::无变化;
}


} // namespace 海中鱼巣

#include "../启动.新库装配.h"
#include "../领域/安全治理.现实执行.h"
#include "../领域/结构.不可变材料.h"
#include "../业务/接收需求认知.服务.h"
#include "../领域/结构.任务承接.h"
#include "../领域/结构.语言.h"
#include "../领域/结构.二次特征概念.h"
namespace 海中鱼巣 {
重构_管理承接结果 新_任务管理线程类::停门承接(const 重构_承接输入& 入) noexcept {
    using 判=重构_结构结论;
    using 码=基础数据::稳定码;
    重构_管理承接结果 回;
    if(入.收.结果状态!=基础数据::结论::已核收 || 入.完成服务==码{} ||
        入.开.已核收!=入.配置.重开已核收库){回.状态=判::停门;return 回;}
    回=入.开.已核收 ? 重构_任务承接::恢复(入.任务,入.需求,入.根,入.配置,入.开)
        : 重构_任务承接::首次承接(入.任务,入.需求,入.根,入.配置,入.开,入.收);
    if(!回.承接)return 回;
    if(入.开.已核收){
        auto 先=核调度范围(入,回);
        if(先.状态!=判::已读){static_cast<重构_结构回执&>(回)=std::move(先);回.承接.reset();return 回;}
        重构_任务承接 办(入.任务,入.需求,入.根,入.配置);
        for(auto& 项:回.调度范围){
            if(项.状态值!=8 || 项.表达需求!=码{})continue;
            auto 续=办.办已答等待(项,入,{});
            if(续.状态==判::已读)continue;
            if(续.状态!=判::新建 || !续.后){
                static_cast<重构_结构回执&>(回)=续;回.承接.reset();return 回;
            }
            项=*续.后;
            回.已续答=true;
        }
    }
    const auto& 链=*回.承接;
    const auto& 属=链.归属;
    const auto& F=链.状态.值史.当前;
    auto* 数=F.当前值 ? std::get_if<std::int64_t>(&*F.当前值) : nullptr;
    if(!数 || 属.建立需求!=入.完成服务 || 链.出处!=入.完成服务 || 属.反指任务!=属.任务 ||
        属.虚拟存在!=F.持有者 || F.特征.编码!=属.状态特征 || 回.服务集合特征==码{} || 回.治理场景==码{}){
        回.状态=判::引用冲突;
    }else{
        const auto 当前=static_cast<新任务状态>(*数);
        // 待查找方法只接受本次同一 T/Vt 的真实复用回执。恢复独读不签发复用。
        if(当前==新任务状态::已建立 || 当前==新任务状态::等待条件 ||
            (当前==新任务状态::待查找方法 && !入.开.已核收 && 回.状态==判::复用))return 回;
        回.状态=判::停门;
    }
    回.承接.reset();
    return 回;
}
}

namespace 海中鱼巣 {
bool 新_任务管理线程类::核交结算承接(重构_结算数据& 出,const 重构_管理承接结果& 原,
    const 重构_服务治理定义& 定义,const 重构_二次定义& 取得,新服务值结算工程报告函数 报告) noexcept {
    using 码=基础数据::稳定码;
    if(!原.承接 || 原.治理场景==码{} || 原.服务集合特征==码{} || 出.完成服务==码{} || 出.任务!=码{})return false;
    const auto& 链=*原.承接;
    const auto& T=链.归属;
    const auto& F=链.状态.值史.当前;
    if(T.建立需求!=出.完成服务 || T.任务==码{} || T.反指任务!=T.任务 || T.虚拟存在==码{} ||
       T.状态持有者!=T.虚拟存在 || F.持有者!=T.虚拟存在 || T.状态特征==码{} ||
       F.特征.编码!=T.状态特征 || !F.当前值 || 链.状态.状态组.empty())return false;
    if(!报告 || 定义.节点==码{} || 定义.完成服务!=出.完成服务 ||
       定义.自我概念!=出.专属 || 定义.服务值类型!=出.服务类型)return false;
    // 核对投影和算法所引用的同一 FT，当前快照不能充作日后某笔需求的冻结基准。
    using 向=重构_二次方向;
    using 源=重构_二次输入源;
    if(原.集合持有者!=出.自我 || 出.自我==码{} || 原.当前快照==码{} || 原.固定状态==码{} ||
       原.集合类型==码{} || 原.集合类型!=取得.输入类型 || 取得.算法!=重构_二次算法::服务任务来源新增数 ||
       取得.规则==码{} || 取得.单位!=码{} || 取得.域.size()!=3 || !取得.离散结果.empty() ||
       取得.输入[0]!=重构_二次输入{0,1,源::特征准确值} || 取得.输入[1]!=重构_二次输入{1,2,源::特征准确值})return false;
    const auto& 根=取得.域[0];
    const auto& 零=取得.域[1];
    const auto& 正=取得.域[2];
    if(根.节点==码{} || 零.节点==码{} || 正.节点==码{} || 根.节点==零.节点 || 根.节点==正.节点 || 零.节点==正.节点 ||
       根.方向!=向::任意 || 根.下界!=0 || 根.上界!=INT64_MAX || 零.方向!=向::零 || 零.下界!=0 || 零.上界!=0 ||
       正.方向!=向::正 || 正.下界!=1 || 正.上界!=INT64_MAX)return false;
    出.集合类型=原.集合类型;出.数量变化量=根.节点;出.未新增=零.节点;出.已新增=正.节点;
    出.治理定义=定义.节点;出.工程报告=报告;
    出.任务=T.任务;出.虚拟存在=T.虚拟存在;出.状态特征=T.状态特征;
    出.治理场景=原.治理场景;出.服务集合=原.服务集合特征;
    return true;
}
}

namespace 海中鱼巣 {
重构_结构回执 新_任务管理线程类::核学习待办(const 重构_学习恢复据& 学,const 重构_双根& 根) noexcept {
    using namespace 定键内部;
    答 回;
    if(学.自我!=根.自我.身份.编码 || 学.队列==基础数据::稳定码{} || 学.登记==基础数据::稳定码{}){
        回.状态=判::引用冲突;return 回;
    }
    // 非空记录仍需原学习所有者的来源进度和任务/执行/结算独读。不能仅凭集合恢复派发。
    if(!学.记录.empty() || !学.需求.empty() || 学.号界!=0){
        回.状态=判::范围未开放;return 回;
    }
    回.状态=判::已读;回.步骤=步::交付;return 回;
}
重构_结构回执 新_任务管理线程类::核调度范围(const 重构_承接输入& 入,const 重构_管理承接结果& 原) noexcept {
    using namespace 定键内部;
    return 受理<答>([&](答& 回){
        if(!原.承接 || 入.收.结果状态!=基础数据::结论::已核收 ||
           原.承接->归属.建立需求!=入.完成服务 || 原.承接->状态.状态组.empty()){
            回.状态=判::停门;return;
        }
        const auto& 属=原.承接->归属;
        bool 已见=false;
        for(const auto& 项:原.调度范围){
            if(项.任务==属.任务){
                if(已见 || 项.需求!=属.建立需求 || 项.虚拟存在!=属.虚拟存在 ||
                   项.状态特征!=属.状态特征 || 项.固定态!=原.承接->状态.状态组.back().状态.编码 ||
                   项.场景!=原.治理场景){回.状态=判::引用冲突;return;}
                已见=true;
            }
            if(入.开.已核收){
                重构_任务承接 主(入.任务,入.需求,入.根,入.配置);
                回=主.核停门续办(项,入);
                if(回.状态!=判::已读){
                    try {
                        std::wostringstream 文;
                        const auto 码=项.任务.转十进制(4096);
                        if(auto* 串=std::get_if<std::string>(&码))文<<L"T="<<std::wstring(串->begin(),串->end());
                        文<<L" 表达="<<(项.表达需求!=基础数据::稳定码{})<<L" 任务态="<<项.状态值
                          <<L" 结构="<<int(回.状态)<<L" 步骤="<<int(回.步骤)
                          <<L" 底座="<<(回.底座 ? int(回.底座->结果状态) : -1);
                        (void)记录运行日志(L"任务管理线程",L"停门续办拒绝",文.str());
                    }catch(...){ /* 保留原失败回执。 */ }
                    return;
                }
            }
            // 仅核可恢复的读取范围。其余状态须由原 X、评估及结算所有者交付。
            const auto 态=static_cast<新任务状态>(项.状态值);
            if(入.开.已核收 && (态==新任务状态::待查找方法 || 态==新任务状态::待检查条件)){
                // 原 T 已完成首迁。核本轮筹办前据，不补建、不复用旧工作号或执行许可。
                重构_任务承接 任务(入.任务,入.需求,入.根,入.配置);
                重构_迁移前据 据;
                回=任务.取筹办迁移前据(项,据);
                if(回.状态!=判::已读)return;
                continue;
            }
            // 仅前述独读已证明 R188 表达收尾或 R187 等待收束。普通结算仍独立续办。
            if(入.开.已核收 && 态==新任务状态::已完成)continue;
            if(态!=新任务状态::已建立 && 态!=新任务状态::等待条件 &&
               !(态==新任务状态::待查找方法 && 项.任务==属.任务 && 原.状态==判::复用 && !入.开.已核收)){
                回.状态=判::范围未开放;return;
            }
            if(入.开.已核收)continue;
            重构_任务现态 实;
            回=新_任务工作线程类::核调度现态(入,项,实);
            if(回.状态!=判::已读)return;
        }
        if(!已见){回.状态=判::材料缺失;return;}
        std::uint64_t 起{},界{};
        回=入.任务.核工作上界(false,false,起,界);
    });
}

// 仅由管理线程在停门独占启动、原待恢复范围已核后调用。停门装配本身不消费号段。
重构_结构回执 新_任务管理线程类::保留调度段(const 重构_承接输入& 入,const 重构_管理承接结果& 原,
    重构_调度工作域& 域) noexcept {
    using namespace 定键内部;
    return 受理<答>([&](答& 回){
        std::lock_guard 锁(域.互斥);
        if(域.所有者 || 域.关闭){回.状态=判::停门;return;}
        回=核调度范围(入,原);
        if(回.状态!=判::已读)return;
        域.关闭=true;
        回=入.任务.核工作上界(false,true,域.首,域.界);
        if(回.状态!=判::新建)return;
        域.下一=域.首;域.所有者=&入.任务;域.关闭=false;
    });
}

重构_结构回执 新_任务管理线程类::签发调度读取(重构_调度工作域& 域,const 重构_承接输入& 入,
    const 重构_任务现态& 原,重构_调度读取& 出) noexcept {
    using namespace 定键内部;
    出={};
    return 受理<答>([&](答& 回){
        重构_任务现态 实;
        回=新_任务工作线程类::核调度现态(入,原,实);
        if(回.状态!=判::已读)return;
        std::lock_guard 锁(域.互斥);
        if(域.关闭 || 域.所有者!=&入.任务){回.状态=判::停门;return;}
        if(域.下一>=域.界){回.状态=判::资源失败;return;}
        出.域=&域;出.定位=实;出.工作编号=域.下一++;
        回.状态=判::就绪;回.步骤=步::交付;
    });
}
}

namespace 海中鱼巣 {
重构_表达承接结果 新_任务管理线程类::承接交往表达(const 重构_承接输入& 入,const 重构_语言类& 语言,
    const 重构_窗口出站环境& 窗,基础数据::稳定码 E) noexcept {
    using namespace 定键内部;
    return 受理<重构_表达承接结果>([&](重构_表达承接结果& 回){
        if(入.收.结果状态!=基础数据::结论::已核收 || 入.开.结果状态!=基础数据::结论::已打开 ||
           入.开.已核收!=入.配置.重开已核收库 || E==基础数据::稳定码{} || E==入.完成服务){
            回.状态=判::停门;return;
        }
        重构_任务承接 任(入.任务,入.需求,入.根,入.配置);
        任.语言_=&语言;任.窗_=&窗;
        回=任.办表达(E);
    });
}
}

#include "../业务/因果.反向查询服务.h"
#include "../业务/初始化.目标比较.h"
#include "../领域/新_因果公共类型.h"
#include "../业务/服务值结算.本能运行服务.h"
#include "../业务/初始化.重构双根.h"
#include "../领域/结构.因果.h"
namespace 海中鱼巣 {
重构_逆推结果 新_任务管理线程类::筹办服务取得(const 重构_前驱环境& 环,重构_调度工作域& 域,
    const 重构_调度读取& 请) noexcept {
    using namespace 定键内部;
    using D=服务值结算本能运行服务;
    return 受理<重构_逆推结果>([&](重构_逆推结果& 回){
        const auto& 入=环.入;
        const auto& 定=环.定位;
        auto 错=[&](答& 取){static_cast<答&>(回)=std::move(取);};
        重构_任务现态 父;
        auto 取=新_任务工作线程类::读取调度工作(入,域,请,父);
        if(取.状态!=判::已读)return 错(取);
        if(父.任务!=定.任务 || 父.需求!=入.完成服务 || 父.虚拟存在!=定.虚拟存在 ||
           父.状态特征!=定.状态特征 || 父.场景!=定.治理场景){回.状态=判::引用冲突;return;}
        const auto 态=static_cast<新任务状态>(父.状态值);
        if(态!=新任务状态::已建立 && 态!=新任务状态::等待条件 && 态!=新任务状态::待查找方法){
            回.状态=判::范围未开放;return;
        }
        auto 需=D::独读完成服务需求(入.需求,入.根,入.配置);
        if(!需.信息)return 错(需);
        auto 治=D::核交治理定义(入.任务,入.需求,入.根,入.配置,false);
        if(!治.信息)return 错(治);
        auto 规=D::核交先天因果(入.任务,入.需求,入.根,入.配置,治,环.动,环.因,false);
        if(!规.信息)return 错(规);
        auto 算=入.根.组成.类型.按码读取二次定义({定.数量变化量});
        if(!算.信息)return 错(算);
        重构_任务承接 交(入.任务,入.需求,入.根,入.配置);
        auto 范=交.办(入.开,nullptr,&入.收);
        if(!范.承接)return 错(范);
        重构_结算数据 核{定.场景,定.自我,定.专属,定.服务特征,定.服务类型,定.服务根,定.完成服务};
        if(!核交结算承接(核,范,*治.信息,*算.信息,定.工程报告) || 核.任务!=定.任务 ||
           核.集合类型!=定.集合类型 || 核.治理场景!=定.治理场景 || 核.数量变化量!=定.数量变化量 ||
           核.未新增!=定.未新增 || 核.已新增!=定.已新增){回.状态=判::前提变化;return;}
        auto 提=因果反向查询服务::逆推服务取得(*需.信息,范,*规.信息,定,父);
        if(!提.提议){回=std::move(提);return;}
        auto 目标=重构_目标比较初始化::办理取得目标(入.根.关系,*算.信息,false);
        if(!目标.信息)return 错(目标);
        提.提议->比较关系=目标.信息->条件.编码;
        提.提议->绑定=目标.信息->固定.身份.编码;
        重构_任务现态 末;
        auto 再=新_任务工作线程类::读取调度工作(入,域,请,末);
        if(再.状态!=判::已读)return 错(再);
        if(末!=父){回.状态=判::前提变化;return;}
        回=std::move(提);
    });
}
}

namespace 海中鱼巣 {
重构_取得承接结果 新_任务管理线程类::承接已确认取得(const 重构_前驱环境& 环,重构_调度工作域& 域,
    const 重构_调度读取& 请,const 重构_取得提议& 原,基础数据::稳定码 D) noexcept {
    using namespace 定键内部;
    return 受理<重构_取得承接结果>([&](重构_取得承接结果& 回){
        if(D==基础数据::稳定码{} || D==原.父.需求 || &环.加工.分类!=&环.动){回.状态=判::输入非法;return;}
        // 原提议不赋予承接资格，先在已成立 D 的事实范围重新筹办。
        auto 新=筹办服务取得(环,域,请);
        if(!新.提议){static_cast<答&>(回)=std::move(新);return;}
        if(*新.提议!=原){回.状态=判::前提变化;return;}
        const auto& 入=环.入;
        重构_任务承接 交(入.任务,入.需求,入.根,入.配置);
        回=交.承接取得(原,D,环.加工);
    });
}
}

#include "新_自我线程类.h"
#include "../装配.网页外设.h"
#include "../业务/初始化.本能声明.h"
#include "../业务/模拟学习.方向询问.h"
#include "../领域/结构.方法登记.h"
#include "../业务/服务需求.本能运行服务.h"
#include "../业务/字段询问.语言服务.h"
#include "../业务/字段询问.本能运行服务.h"
#include <condition_variable>
#include <thread>

namespace 海中鱼巣 {
// 一个工作占用从签发到管理收回。调度锁仅移交轮次，业务结果只由持有该轮次的线程操作。
struct 新_任务管理线程类::取得循环 {
    using 判=重构_结构结论;
    using 答=重构_结构回执;
    enum class 轮 { 未启,保段,待门,派父,筹办,核收,通知,确认,承接,派子,查子,收子,挂起,待交往,来话提示,派读件,查原件,收读件,核回答通知,补问读答,交父复核,父取回答,核收采用,答后复查,核收缺项,联核来话,转告自我,审原需求,收判断,取引述,收引述,单栏通知,确认单栏,承接单栏,筹办询问,核收询问,取实参,核实参,执行通知,自我裁决,管理进入,运行询问,取交付,核交发问,问后通知,问后复核,登记待答,组织表达,核收表达,检查表达,候许可,复核表达,交表达,审表达通知,审表达,表达进入,授权通知,审本次,派表达,取收件,核收件,决议通知,审交付,结交付,确认通知,采用本窗,终结 };
    enum class 岗 { 管理,任务工作,自我消息,自我工作 };
    基础数据::打开结果 开;
    基础数据::核收引导结果 收;
    重构_承接输入 入;
    重构_前驱环境 环;
    const 重构_管理承接结果& 原;
    网页外设运行模块& 页;
    重构_方法登记环境 法;
    bool 有来话{};
    std::vector<基础数据::稳定码> 到件;
    基础数据::稳定码 当前输出{};
    std::array<基础数据::稳定码,5> 决议原据{};
    bool 转收件(轮& 后){
        if(停 || 到件.empty() || (后!=轮::挂起 && 后!=轮::待交往))return false;
        当前输出=到件.front();到件.erase(到件.begin());
        决议原据={};归位=后;后=轮::取收件;return true;
    }
    std::vector<网页对话框目标> 待确认;
    std::optional<网页对话框目标> 当前确认;
    // 只在管理锁内分配通知。通知仅有路由，采用前必须由原所有者重取确认。
    void 转确认(){
        if(停 || 待确认.empty() || (当前!=轮::挂起 && 当前!=轮::待交往))return;
        归位=当前;
        当前确认.emplace(std::move(待确认.front()));
        待确认.erase(待确认.begin());
        当前=轮::确认通知;
    }
    重构_调度读取 读件;
    重构_取得承接结果 本轮父;
    重构_取得工作结果 召回;
    重构_取得承接结果 取父(bool& 待父,基础数据::变化组 联收={},重构_完成服务* 读根=nullptr,重构_完善来源* 完善=nullptr) const noexcept {
        待父=false;
        using 码=基础数据::稳定码;
        using D=服务值结算本能运行服务;
        return 定键内部::受理<重构_取得承接结果>([&](重构_取得承接结果& 回){
            const auto& 定=环.定位;
            auto 错=[&](答& 查){static_cast<答&>(回)=std::move(查);};
            auto 治=D::核交治理定义(入.任务,入.需求,入.根,入.配置,false);
            if(!治.信息)return 错(治);
            auto 规=D::核交先天因果(入.任务,入.需求,入.根,入.配置,治,环.动,环.因,false);
            if(!规.信息)return 错(规);
            const auto& 据=规.信息->据;
            if(据.治理!=定.治理定义 || 据.集合!=定.集合类型 || 据.服务值!=定.服务类型 ||
               据.自我!=定.专属 || 定.完成服务!=入.完成服务){回.状态=判::引用冲突;return;}
            auto 算=入.根.组成.类型.按码读取二次定义({定.数量变化量});
            if(!算.信息)return 错(算);
            auto 目标=重构_目标比较初始化::办理取得目标(入.根.关系,*算.信息,false);
            if(!目标.信息)return 错(目标);
            重构_取得提议 查{};
            查.父.任务=定.任务;查.父.需求=定.完成服务;
            查.自我=定.自我;查.场景=定.场景;查.服务特征=定.服务特征;
            查.集合类型=定.集合类型;查.集合特征=定.服务集合;
            查.数量根=定.数量变化量;查.正域=定.已新增;
            查.比较关系=目标.信息->条件.编码;查.绑定=目标.信息->固定.身份.编码;
            查.规则=规.信息->定义;查.版本=规.信息->版本;
            for(std::size_t i=0;i<据.条件.size();++i){
                const auto& 项=据.条件[i];
                if(项.种类!=static_cast<std::int64_t>(新先天因果条件种类::集合包含角色))continue;
                if(查.成员条件!=码{} || 项.角色!=std::vector<std::int64_t>{0,1} ||
                   项.参数!=std::vector<码>{据.集合,据.任务}){回.状态=判::引用冲突;return;}
                查.成员条件=规.信息->条件[i];
            }
            if(查.成员条件==码{}){回.状态=判::材料缺失;return;}
            重构_任务承接 办理(入.任务,入.需求,入.根,入.配置);
            回=办理.读来话父链(查,待父,std::move(联收),读根,完善);
        });
    }
    std::vector<基础数据::稳定码> 本轮;
    std::size_t 件序{};
    重构_完善候选 当次{};
    // 正式 D 快照只定位当前可承接的必要项。比较仍需正式适用关系，不能由单点推断。
    bool 当前询问信息(const 重构_原需求缺项& 缺,基础数据::稳定码& 项,基础数据::稳定码& 范,
                  基础数据::稳定码& 标) const {
        using 码=基础数据::稳定码;
        if(!环.来话 || !缺.三栏已定 || !缺.许可取材() || 缺.原需求==码{})return false;
        if(缺.重述){
            const auto& D=*缺.重述;
            if(D.需求!=缺.原需求 || !D.可询() || D.确认!=缺.内容确认 || D.求助!=缺.求助 ||
               D.比较!=缺.比较 || D.比较答据!=缺.比较出处 || D.域!=缺.域 || D.域答据!=缺.域出处 ||
               D.形式答据!=缺.形式来源 || D.当前询问().条件==码{})return false;
            项=D.当前询问().类型;范=D.当前询问().域;标=D.当前询问().特征;
        }else if(!缺.已取形式){
            项=环.来话->形式类型;范=环.来话->形式范围;标=缺.形式确定值特征;
        }else{
            if(缺.形式来源==码{} || (缺.域!=码{})!=(缺.域出处!=码{}) || 缺.比较!=码{} || 缺.比较出处!=码{} || *缺.已取形式!=重构_目标形式::值)return false;
            重构_答后复核 读{};
            读.原需求=缺.原需求;读.形式=*缺.已取形式;读.回答=缺.形式来源;
            读.缺域=缺.域==码{};读.缺比较=缺.比较==码{};
            const auto 需=新_本能函数集::补全指定需求必要字段(读);
            if(!需 || (*需!=先天特征类型槽::目标域 && *需!=先天特征类型槽::目标比较))return false;
            const auto& 表=环.来话->补全载荷;
            auto i=std::find_if(表.begin(),表.end(),[&](const auto& 栏){return 栏.槽==*需;});
            if(i==表.end())return false;
            项=i->项目;范=i->范围;标=读.缺域 ? 缺.域确定特征 : 缺.比较确定特征;
        }
        return 项!=码{} && 范!=码{} && 标!=码{} && 标!=项;
    }
    答 联核原需求(bool 自我,bool 承接=false,bool 单=false,bool 首迁=false,const 重构_迁移前据* 复核=nullptr,重构_询问绑定* 取参=nullptr){
        using 码=基础数据::稳定码;
        auto& 记=*账;
        答 核;
        if(!环.来话 || 记.来话工作!=读件.工作编号 || 记.本轮语言.size()!=本轮.size() ||
           件序>=本轮.size() || !记.本轮语言[件序]){核.状态=判::内部不一致;return 核;}
        const auto& 工=*记.本轮语言[件序];
        if(工.来话!=本轮[件序] || 工.需求==码{}){核.状态=判::引用冲突;return 核;}
        基础数据::变化组 联;
        重构_原句结果 认;
        重构_交往内容 原角色{};
        网页外设运行模块::本次原页 原页{};
        const bool 收问=当前==轮::核交发问;
        核=页.重读新库来话(本轮[件序],入,*环.来话,认,法,&工,&联,
            收问 ? &原角色 : nullptr,收问 ? &原页 : nullptr);
        if(核.状态!=判::已读)return 核;
        重构_任务现态 实;
        核=新_任务工作线程类::读取调度工作(入,域,读件,实);
        if(核.状态!=判::已读)return 核;
        bool 待父{};
        重构_完成服务 根;
        重构_完善来源 据{};
        auto 复=取父(待父,std::move(联),&根,(自我 || 承接) ? &据 : nullptr);
        if(!复.任务){
            if(待父){核.状态=判::前提变化;return 核;}
            return std::move(static_cast<答&>(复));
        }
        if(复.任务!=本轮父.任务 || *复.任务!=实 || 复.需求!=本轮父.需求 || 复.基准!=本轮父.基准){
            核.状态=判::前提变化;return 核;
        }
        if(自我 && !单){
            核=新_自我线程类::判断原需求(认,根,环.定位,实,当次);
            if(核.状态!=判::已读 || 当次.判断!=重构_完善判断::合法待正式承接)return 核;
            记.完善交接.emplace_back().原需求=认.需求;
        }else if(!承接 && !单)return 核;
        if(记.完善交接.empty() || 记.完善交接.back().原需求!=认.需求 ||
           当次.判断!=重构_完善判断::合法待正式承接 || 当次.整需求!=认.需求 ||
           当次.采用!=认.采用 || 当次.父任务!=实.任务 || 当次.父需求!=实.需求 ||
           实!=据.取得任务 || !认.缺项.许可取材() || !认.缺项.三栏已定){
            核.状态=判::前提变化;return 核;
        }
        auto& 交=记.完善交接.back();
        据.原需求=认.需求;据.采用=认.采用;据.持有者=认.定位.主体;
        if(承接 || 单){
            据.完善需求=交.自我.需求;
            if(据.完善需求==码{}){核.状态=判::内部不一致;return 核;}
        }
        重构_任务承接 办理(入.任务,入.需求,入.根,入.配置);
        if(单){
            if(!交.管理.任务 || 交.管理.需求!=据.完善需求 || !交.引述 || !交.筹办 ||
               !交.工作 || 交.工作!=引述件.工作编号 || 认.待原问核验 ||
               (自我==承接)){核.状态=判::前提变化;return 核;}
            重构_任务现态 父;
            核=新_任务工作线程类::读取调度工作(入,域,引述件,父);
            if(核.状态!=判::已读)return 核;
            if(父!=*交.管理.任务 || 父.需求!=据.完善需求){核.状态=判::前提变化;return 核;}
            重构_补全筹办据 补;
            核=服务对象新需求本能运行服务::核交补全筹办(法,补);
            if(核.状态!=判::已读)return 核;
            if(补!=*交.筹办){核.状态=判::前提变化;return 核;}
            码 项{},范围{},标{};
            if(!当前询问信息(认.缺项,项,范围,标)){核.状态=判::前提变化;return 核;}
            auto 续=字段询问语言服务::办理同窗引述(页,入,法,*环.来话,认,项,交.引述.get(),&据.保护);
            if(续.状态!=判::已读)return std::move(static_cast<答&>(续));
            if(!续.候选){核.状态=判::内部不一致;return 核;}
            const auto& 文=*续.候选;
            // 仅本人就原发话人的同一未定内容求证，不受理代问或替他人填值。
            if(文.重述){
                if(!认.缺项.重述 || 文.重述->主体!=据.持有者 || 文.双方!=认.定位.角色 ||
                   文.原消息!=认.来话 || 文.采用!=据.采用 || 文.正文.empty() ||
                   文.重述->比较答据!=认.缺项.比较出处 || 文.重述->域答据!=认.缺项.域出处 ||
                   文.重述->形式答据!=认.缺项.形式来源){核.状态=判::引用冲突;return 核;}
                据.回应=认.缺项.重述;
            }else if(文.逻辑[0].身份!=根.原.自我.身份.编码 || 文.逻辑[1].身份!=据.持有者 ||
               文.逻辑[2].身份!=认.需求 || 文.逻辑[3].身份!=项 ||
               文.逻辑[4].查询范围!=范围 || 文.逻辑[4].身份!=码{} ||
               文.双方!=认.定位.角色 || 文.原消息!=认.来话 || 文.采用!=据.采用 ||
               认.缺项.原需求!=认.需求 || 认.缺项.形式确定值特征==码{}){
                核.状态=判::引用冲突;return 核;
            }
            据.字段=项;据.确定特征=标;
            据.查询域=范围;据.原消息=认.来话;据.双方=文.双方;
            据.完善任务=父;
            if(承接){
                据.补问需求=交.单栏.需求;
                if(据.补问需求==码{}){核.状态=判::前提变化;return 核;}
            }
        }
        auto& 收据=单 ? (自我 ? 交.单栏 : 交.询问承接) : (自我 ? 交.自我 : 交.管理);
        if(复核){
            if(首迁 || 自我 || !单 || !承接 || !收据.任务 || 收据.需求!=据.补问需求 ||
               复核->原.任务!=收据.任务->任务 || 复核->原.需求!=收据.需求){
                核.状态=判::引用冲突;return 核;
            }
            重构_迁移前据 现;
            const auto* 后=交.检查迁移 && 交.检查迁移->后 ? &*交.检查迁移->后 : nullptr;
            const bool 待答=当前==轮::问后复核 || 当前==轮::登记待答;
            if(待答 && (!交.评估迁移 || !交.评估迁移->后 || !交.执行 || 交.本问等待)){
                核.状态=判::前提变化;return 核;
            }
            const auto& 定位=待答 ? *交.评估迁移->后 : 交.进入迁移 && 交.进入迁移->后 ? *交.进入迁移->后 :
                交.待执迁移 && 交.待执迁移->后 ? *交.待执迁移->后 : 后 ? *后 : 复核->原;
            if(!办理.核单栏承接(根,定位,据,现,核)){
                if(核.状态==判::已读)核.状态=判::内部不一致;
                return 核;
            }
            if(!办理.核同问(环.来话->语言,现.原,据,*交.引述,交.已有本问,核))return 核;
            if(待答){
                auto& X=*交.执行;
                const auto& a=X.原.绑定;
                核.状态=判::前提变化;
                if(交.已有本问==码{} || 交.已有本问!=X.表达 || !交.表达首迁 || !交.表达首迁->后 ||
                   交.表达首迁->后->表达需求!=X.表达 || 现.因素状态!=码{} || 现.原值)return 核;
                const 重构_本问 问{a.任务,据.补问需求,据.原需求,据.字段,据.查询域,a.参数[1].实际,
                    a.参数[2].实际,据.双方,交.引述->内窗,据.采用,交.引述->语种,交.引述->宿主范围,交.引述->重述};
                if(!办理.办发问(环.加工,环.来话->语言,X,问,据.保护,核,false) ||
                   !办理.评内部交付(根,据,环.加工,X,定位,据.保护,核,false))return 核;
                const std::array 定{定位.任务,定位.需求,X.X,X.评估,X.表达,定位.固定态};
                if(当前==轮::问后复核){
                    核.状态=新_自我线程类::复核本问等待(根,X,定位);
                    if(核.状态==判::已读)交.待答决议=定;
                    return 核;
                }
                if(交.待答决议!=定){核.状态=判::前提变化;return 核;}
                if(!办理.写后继因素(定位,X.结束,据.保护,核)){
                    if(核.状态==判::已读)核.状态=判::停门;
                    return 核;
                }
                据.保护={};
                if(!办理.办发问(环.加工,环.来话->语言,X,问,据.保护,核,false))return 核;
                交.本问等待=办理.办理筹办迁移(定位,据,环.加工,环.因,&*交.评估迁移,X.评估,&X);
                if(!交.本问等待->后){核=*交.本问等待;return 核;}
                基础数据::变化组 后证;
                if(!办理.办发问(环.加工,环.来话->语言,X,问,后证,核,false) ||
                   !办理.核本问等待(*交.本问等待->后,X.表达,后证,核)){
                    if(核.状态==判::已读)核.状态=判::停门;
                    return 核;
                }
                核.状态=判::已读;return 核;
            }
            if(交.已有本问!=码{} && 当前!=轮::核交发问 && 当前!=轮::取交付){
                // 原问题仍由原任务续办。禁止凭 E 重发、补挂 X 或宣称原需求已满足。
                核.状态=判::复用;return 核;
            }
            auto 应=*复核;
            if(交.因素交接){
                if(!交.因素交接->发表 || 交.因素交接->材料==码{}){核.状态=判::停门;return 核;}
                应.因素状态=交.因素交接->材料;
                应.原值=static_cast<std::int64_t>(新任务候选结论值::有候选);
            }
            if((后 ? (!交.首迁 || !交.首迁->后 || *交.首迁->后!=复核->原 || !交.候选交接 || 后->状态值!=3) : 现!=应) || !交.询问 || !交.询问工作号 || 交.询问工作号!=询问件.工作编号){
                核.状态=判::前提变化;return 核;
            }
            重构_询问筹办据 证;
            重构_方法登记 方法主(法);
            核=字段询问本能运行服务::联核询问筹办(法,复核->原,*交.引述,证,&据.保护,&方法主);
            if(核.状态!=判::已读)return 核;
            if(证!=*交.询问){核.状态=判::前提变化;return 核;}
            if(证.仅条件==码{}){
                if(据.回应){核.状态=判::材料缺失;return 核;}
                if(后 || 交.候选交接 || !询问样例){核.状态=判::材料缺失;return 核;}
                auto 样=std::move(询问样例);
                return 方法主.首对(*样,证,环.加工,环.因,根.原.自我.专属.编码,std::move(据.保护));
            }
            auto 候=办理.核交信息候选(复核->原,据,证,!后 && !交.候选交接 && !现.原值);
            if(候.材料==码{}){
                核.状态=候.发表 ? 判::停门 : 候.状态;
                if(!交.候选交接)交.候选交接=std::move(候);
                if(核.状态==判::已读)核.状态=判::内部不一致;
                return 核;
            }
            if(交.候选交接 && 交.候选交接->材料!=候.材料){核.状态=判::前提变化;return 核;}
            if(!交.候选交接)交.候选交接=std::move(候);
            if(后){
                if(!取参 && 交.实例交接){核.状态=判::停门;return 核;}
                auto 新=办理.交付实例(现,据,交.候选交接->材料,证,方法主,!取参,后->固定态);
                if(取参){
                    if(新.状态!=判::已读){核.状态=新.状态;return 核;}
                    if(!交.实例交接 || !检查件.工作编号 || 检查件.定位!=*后 ||
                       !检查件.筹办前据 || 新.发表 ||
                       证.实参!=std::array{据.补问需求,据.原链.自我,据.持有者}){
                        核.状态=判::前提变化;return 核;
                    }
                    const auto& 旧=*交.实例交接;
                    if(新.实例!=旧.实例 || 新.虚拟!=旧.虚拟 || 新.要求!=旧.要求 || 新.分支!=旧.分支 ||
                       新.配对!=旧.配对 || 新.位置!=旧.位置 || 新.位置.size()!=证.实参.size() ||
                       证.动作目标位!=3 || 证.实参.at(证.动作目标位-1)!=据.持有者 ||
                       证.动作==码{} || 证.交付==码{}){核.状态=判::引用冲突;return 核;}
                    重构_询问绑定 参{现.原.任务,后->固定态,新.要求,新.实例,新.虚拟,新.分支,新.配对,
                        证.动作,证.交付,证.原消息,证.双方,据.采用,据.字段,据.查询域};
                    for(size_t i=0;i<证.实参.size();++i)参.参数[i]={新.位置[i],证.实参[i]};
                    if(交.待执迁移){
                        auto 拒=[&](判 错=判::前提变化){核.状态=错;return 核;};
                        if(!交.待执迁移->后 || !交.实参 || *交.实参!=参 ||
                           执行件.定位!=*交.待执迁移->后 || 执行件.定位.任务!=参.任务 ||
                           !执行件.工作编号 || !询问件.筹办前据)return 拒();
                        *取参=参;
                        const bool 回收=当前==轮::核交发问 || 当前==轮::取交付;
                        const bool 工作=当前==轮::运行询问;
                        if(!回收){
                            {std::lock_guard 持(锁);if(停)return 拒(判::停门);}
                            {std::lock_guard 持(域.互斥);
                                if(域.关闭 || 域.所有者!=&入.任务 || 执行件.域!=&域 ||
                                   执行件.工作编号<域.首 || 执行件.工作编号>=域.下一)return 拒(判::停门);}
                        }
                        const auto& 我=根.原.自我;
                        if(!工作 && !回收){
                            重构_任务现态 等;
                            核=新_任务工作线程类::读取调度工作(入,域,执行件,等);
                            if(核.状态!=判::已读)return 核;
                            if(等!=现.原 || 等.状态值!=4 || 交.进入迁移 || 交.执行)return 拒();
                        }
                        std::array<std::uint64_t,2> 幅{};
                        if(!新_自我线程类::核双根当前(根.原,根,幅))return 拒();
                        重构_执行冻结 本次{参,执行件.定位,我.身份.编码,我.所属,
                            我.各项[1].状态组.back().状态.编码,我.各项[2].状态组.back().状态.编码,执行件.工作编号};
                        if(当前==轮::自我裁决){
                            if(交.许可 || 交.进入因素 || 现.原值 || 现.因素状态!=码{})return 拒();
                            核.状态=新_自我线程类::裁决内部询问(根,本次);
                            if(核.状态==判::已读)交.许可=本次;
                            return 核;
                        }
                        if(!交.许可 || (!回收 && *交.许可!=本次))return 拒();
                        if(当前==轮::管理进入){
                            if(!交.进入因素){
                                交.进入因素=办理.写筹办因素(现,据,参.实例,&参,&*交.许可);
                                if(!交.进入因素->发表 || 交.进入因素->材料==码{})return 拒(判::停门);
                                return 联核原需求(false,true,true,false,复核,取参);
                            }
                            if(现.因素状态!=交.进入因素->材料 ||
                               现.原值!=static_cast<std::int64_t>(新任务执行进入结论值::已进入动作))return 拒();
                            auto& 件=交.执行.emplace();
                            件.原=*交.许可;
                            交.进入迁移=办理.办理筹办迁移(现.原,据,环.加工,环.因,&*交.待执迁移,参.实例,&件);
                            if(!交.进入迁移->后 || 交.进入迁移->后->状态值!=5 ||
                               件.X==码{} || 件.执行态!=交.进入迁移->后->固定态)return 拒(判::停门);
                            核.状态=判::已读;return 核;
                        }
                        if((!工作 && !回收) || !交.进入迁移 || !交.进入迁移->后 ||
                           现.原!=*交.进入迁移->后 || !交.执行 || 交.执行->原!=*交.许可)return 拒();
                        重构_本问 问{参.任务,据.补问需求,据.原需求,据.字段,据.查询域,参.参数[1].实际,
                            参.参数[2].实际,据.双方,交.引述->内窗,据.采用,交.引述->语种,交.引述->宿主范围,交.引述->重述};
                        if(工作){
                            重构_询问调用 调{办理,环.加工,环.来话->语言,*交.执行,问,据.保护,核};
                            return 新_任务工作线程类::运行询问(调);
                        }
                        if(交.已有本问==码{} || 交.已有本问!=交.执行->表达)return 拒();
                        if(!办理.办发问(环.加工,环.来话->语言,*交.执行,问,据.保护,核,false))return 核;
                        if(当前==轮::核交发问){
                            // W3-B 已核 X 唯一动作与唯一 E。结束本次执行，不把 E 当答复。
                            if(交.结束迁移)return 拒();
                            交.结束迁移=办理.办理筹办迁移(现.原,据,环.加工,环.因,&*交.进入迁移,交.执行->X,&*交.执行);
                            if(!交.结束迁移->后 || 交.结束迁移->后->状态值!=6 ||
                               交.执行->结束态!=交.结束迁移->后->固定态)return 拒(判::停门);
                            基础数据::变化组 后证;
                            if(!办理.办发问(环.加工,环.来话->语言,*交.执行,问,后证,核,false))return 核;
                            if(交.评估迁移)return 拒();
                            if(!办理.评内部交付(根,据,环.加工,*交.执行,*交.结束迁移->后,后证,核,true))return 核;
                            据.保护={};
                            if(!办理.办发问(环.加工,环.来话->语言,*交.执行,问,据.保护,核,false))return 核;
                            交.评估迁移=办理.办理筹办迁移(*交.结束迁移->后,据,环.加工,环.因,&*交.结束迁移,交.执行->评估,&*交.执行);
                            if(!交.评估迁移->后 || 交.评估迁移->后->状态值!=7)return 拒(判::停门);
                            后证={};
                            if(!办理.办发问(环.加工,环.来话->语言,*交.执行,问,后证,核,false) ||
                               !办理.评内部交付(根,据,环.加工,*交.执行,*交.评估迁移->后,后证,核,false))return 核;
                            if(!原页.消息 || !原页.值 || 交.表达承接)return 拒(判::停门);
                            const 重构_窗口出站环境 窗{*原页.消息,入.根.存在,入.根.组成,*原页.值,环.加工,原页.窗口,0,0};
                            const 重构_任务承接::本问来源 源{*交.执行,原角色,后证};
                            重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
                            接.语言_=&环.来话->语言;接.窗_=&窗;接.加工_=&环.加工;接.本问_=&源;
                            交.表达承接=接.办表达(交.执行->表达);
                            if(!交.表达承接->任务)return 拒(交.表达承接->状态);
                            交.表达首迁=接.办理筹办迁移(*交.表达承接->任务,据,环.加工,环.因);
                            if(!交.表达首迁->后 || 交.表达首迁->后->状态值!=2)return 拒(交.表达首迁->状态);
                        }
                        核.状态=判::已读;return 核;
                    }
                    auto 要求=*检查件.筹办前据;
                    if(交.条件交接){
                        if(!交.条件交接->发表 || 交.条件交接->材料==码{}){核.状态=判::停门;return 核;}
                        要求.原值=static_cast<std::int64_t>(新任务条件结论值::具备);
                        要求.因素状态=交.条件交接->材料;
                    }
                    if(要求!=现 || (交.实参 && *交.实参!=参)){核.状态=判::前提变化;return 核;}
                    *取参=参;
                    // 工作岗交付当次绑定。管理须独立复核，不借工作编号或语句相等作为资格。
                    if(!交.实参){核.状态=判::已读;return 核;}
                    if(!交.条件交接){
                        if(现.原值 || 交.待执迁移){核.状态=判::前提变化;return 核;}
                        交.条件交接=办理.写筹办因素(现,据,参.实例,&参);
                        if(交.条件交接->材料==码{}){
                            核=static_cast<const 答&>(*交.条件交接);
                            if(交.条件交接->发表)核.状态=判::停门;
                            return 核;
                        }
                        return 联核原需求(false,true,true,false,复核,取参);
                    }
                    if(交.待执迁移){核.状态=判::停门;return 核;}
                    交.待执迁移=办理.办理筹办迁移(现.原,据,环.加工,环.因,&*交.检查迁移,参.实例);
                    if(!交.待执迁移->后 || 交.待执迁移->后->状态值!=4){
                        核.状态=交.待执迁移->记录发表 || 交.待执迁移->状态==判::已读 ?
                            判::停门 : 交.待执迁移->状态;return 核;
                    }
                    核.状态=判::已读;return 核;
                }
                交.实例交接=std::move(新);
                auto& 果=*交.实例交接;
                if(果.实例==码{} || 果.位置.size()!=证.规格.size()){
                    核.状态=果.发表 || 果.状态==判::已读 || 果.状态==判::就绪 ? 判::停门 : 果.状态;
                }
                return 核;
            }
            if(!现.原值){
                交.因素交接=办理.写筹办因素(现,据,交.候选交接->材料);
                if(交.因素交接->材料==码{}){
                    核.状态=交.因素交接->发表 ? 判::停门 : 交.因素交接->状态;return 核;
                }
                // 原因素已变。以同一工单重取原来话、T、Q、声明及候选，不重复发表。
                return 联核原需求(false,true,true,false,复核);
            }
            if(!交.首迁 || 交.检查迁移){核.状态=判::停门;return 核;}
            交.检查迁移=办理.办理筹办迁移(现.原,据,环.加工,环.因,&*交.首迁,交.候选交接->材料);
            if(!交.检查迁移->后){
                核.状态=交.检查迁移->记录发表 ? 判::停门 : 交.检查迁移->状态;
                if(核.状态==判::已读)核.状态=判::内部不一致;
                return 核;
            }
            return 联核原需求(false,true,true,false,复核);
        }
        if(首迁){
            if(!单 || 自我 || !承接 || !收据.任务 || 交.首迁 || 收据.需求!=据.补问需求){
                核.状态=判::引用冲突;return 核;
            }
            if(!办理.核同问(环.来话->语言,*收据.任务,据,*交.引述,交.已有本问,核))return 核;
            if(交.已有本问!=码{}){核.状态=判::复用;return 核;}
            交.首迁=办理.办理筹办迁移(*收据.任务,据,环.加工,环.因);
            if(!交.首迁->后){
                核.状态=交.首迁->记录发表 ? 判::停门 :
                    交.首迁->状态==判::已读 ? 判::内部不一致 : 交.首迁->状态;
                return 核;
            }
            if(交.首迁->后->任务!=收据.任务->任务 || 交.首迁->后->需求!=收据.需求 ||
               交.首迁->后->状态值!=static_cast<std::int64_t>(新任务状态::待查找方法)){
                核.状态=判::内部不一致;return 核;
            }
            return 核;
        }
        收据=办理.办完善(根,据,环.加工);
        if(收据.需求==码{} || (承接 && (!收据.任务 || 收据.任务->需求!=(单 ? 据.补问需求 : 据.完善需求)))){
            核.状态=收据.状态;
            if(核.状态==判::已读 || 核.状态==判::复用 || 核.状态==判::新建)核.状态=判::内部不一致;
        }
        return 核;
    }
    答 办收件(轮 步){
        using 码=基础数据::稳定码;
        return 定键内部::受理<答>([&](答& 核){
            核.状态=判::材料缺失;
            if(!环.来话 || 当前输出==码{})return;
            auto& 列=账->完善交接;
            auto 中=列.end();
            for(auto i=列.begin();i!=列.end();++i){
                if(!i->输出 || !i->输出->信息 || i->输出->信息->身份!=当前输出)continue;
                if(中!=列.end()){核.状态=判::重复;return;}
                中=i;
            }
            if(中==列.end())return;
            auto& 交=*中;
            if(!交.执行 || !交.表达执行 || !交.表达实参 || !交.表达进入 || !交.表达进入->后 ||
               !交.交付角色 || !交.表达条件 || !交.引述)return;
            auto& x=*交.表达执行;
            if(!x.原.窗口 || x.原.窗口->表达!=交.执行->表达)return;
            网页外设运行模块::本次原页 原页{};
            核=页.重读收件原页(交.引述->原消息,原页);
            if(核.状态!=判::已读)return;
            核.状态=判::引用冲突;
            if(!原页.消息 || !原页.值)return;
            const 重构_窗口出站环境 窗{*原页.消息,入.根.存在,入.根.组成,*原页.值,环.加工,原页.窗口,0,0};
            基础数据::变化组 联;
            const 重构_任务承接::本问来源 源{*交.执行,*交.交付角色,联};
            重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
            接.语言_=&环.来话->语言;接.窗_=&窗;接.加工_=&环.加工;接.本问_=&源;
            接.外证_=交.表达条件.get();接.冻窗_=&*交.表达实参;接.原输出_=交.输出.get();
            auto 取=[&]{
                联={};重构_交往内容 原;
                return 重构_任务承接::核交往原窗(源.角色,窗,联,核,交.引述->原消息,&法.库,false) &&
                       接.核表达原据(交.执行->表达,原,联,核);
            };
            if(!取())return;
            if(步==轮::取收件){
                if(x.完成态!=码{}){
                    if(交.表达完成 && 交.表达完成->后 && 接.评表达交付(x,*交.表达完成->后,联,核,false))核.状态=判::复用;
                    return;
                }
                std::int64_t 时{};
                if(接.核设备交付(x,联,核,时))核.状态=判::已读;
                return;
            }
            auto 迁=[&](auto& 上,auto& 下,码 材){
                if(!上 || !上->后 || 下){核.状态=判::前提变化;return false;}
                重构_完善来源 据{};
                据.补问需求=交.执行->原.绑定.参数[0].实际;据.保护=联;
                下=接.办理筹办迁移(*上->后,据,环.加工,环.因,&*上,材,&x);
                if(!下->后){核=*下;return false;}
                return 取();
            };
            if(步==轮::核收件){
                if(!迁(交.表达进入,交.表达结束,x.X) ||
                   !接.评表达交付(x,*交.表达结束->后,联,核,true) || !取() ||
                   !迁(交.表达结束,交.表达评估,x.评估))return;
            }
            if(!交.表达评估 || !交.表达评估->后)return;
            const auto& T=*交.表达评估->后;
            if(!接.评表达交付(x,T,联,核,false))return;
            const std::array 证{T.任务,T.表达需求,x.X,x.评估,T.固定态};
            if(步==轮::审交付){
                auto 根=服务值结算本能运行服务::办首子(入.需求,入.根,入.配置,false,&联);
                if(!根.信息){核=std::move(根);return;}
                核.状态=新_自我线程类::复核交付完成(*根.信息,x,T);
                if(核.状态==判::已读)决议原据=证;
                return;
            }
            if(步==轮::结交付){
                if(决议原据!=证){核.状态=判::前提变化;return;}
                if(!接.写表达决议(x,T,联,核) || !取() ||
                   !迁(交.表达评估,交.表达完成,x.评估) ||
                   !接.评表达交付(x,*交.表达完成->后,联,核,false))return;
            }
            核.状态=判::已读;
        });
    }
    bool 等待许可{};
    答 联核表达(bool 收件,bool 检查){
        const bool 已进=当前==轮::审本次 || 当前==轮::派表达;
        const bool 执=已进 || 当前==轮::交表达 || 当前==轮::审表达 || 当前==轮::表达进入;
        using 码=基础数据::稳定码;
        auto& 记=*账;
        return 定键内部::受理<答>([&](答& 核){
            核.状态=判::前提变化;
            if(!环.来话 || 记.完善交接.empty() || 件序>=记.本轮语言.size() || 件序>=本轮.size() ||
               !记.本轮语言[件序] || !表达件.工作编号)return;
            auto& 交=记.完善交接.back();
            if(!交.执行 || !交.表达承接 || !交.表达承接->任务 || !交.引述 ||
               (检查 || 收件)!=bool(交.表达组织) || (检查 || 收件)!=bool(交.表达召回) || (检查 || 收件)!=bool(交.表达条件) ||
               (收件 && ((!执 && 交.表达工作号!=表达件.工作编号) || !交.表达条件->配对 || 交.表达条件->有序实参.size()!=1)))return;
            重构_任务现态 实;
            核=新_任务工作线程类::读取调度工作(入,域,已进 ? 表达派件 : 表达件,实);
            if(核.状态!=判::已读)return;
            核.状态=判::引用冲突;
            const auto& 工=*记.本轮语言[件序];
            if(!交.表达首迁 || !交.表达首迁->后 || (检查 ? (!交.表达检查迁移 || !交.表达检查迁移->后 || (!执 && 实!=*交.表达检查迁移->后) || !交.表达候选) : 实!=*交.表达首迁->后) || 实.任务!=交.表达承接->任务->任务 || 实.表达需求==码{} || 实.表达需求!=交.执行->表达 ||
               实.需求!=码{} || 实.状态值!=(已进 ? 5 : 执 ? 4 : 检查 ? 3 : 2) || 工.来话!=本轮[件序] || 工.来话!=交.引述->原消息)return;
            基础数据::变化组 联;
            重构_原句结果 原句;
            重构_交往内容 角色;
            网页外设运行模块::本次原页 原页{};
            核=页.重读新库来话(工.来话,入,*环.来话,原句,法,&工,&联,&角色,&原页);
            if(核.状态!=判::已读)return;
            if(!原页.消息 || !原页.值){核.状态=判::材料缺失;return;}
            基础数据::变化组* 联收=nullptr;
            if(检查 || 收件)联收=&联;
            auto 文=字段询问语言服务::办理同窗引述(页,入,法,*环.来话,工,交.引述->逻辑[3].身份,
                交.表达组织.get(),联收,实.表达需求);
            if(文.状态!=判::已读){核=std::move(文);return;}
            if(!文.候选){核.状态=判::内部不一致;return;}
            const auto& 组=*文.候选;
            if(组.表达!=实.表达需求 || 组.问题!=交.执行->原.绑定.参数[0].实际 ||
               (组.重述 ? 组.待求位!=0 || 组.重述!=交.引述->重述 : 组.待求位!=4 || 交.引述->重述.has_value()) || 组.双方!=角色.原角色 || 组.内窗!=角色.内部场景 ||
               组.副本!=角色.窗口副本 || 组.逻辑[0].身份!=角色.说话者 ||
               组.逻辑[1].身份!=角色.受话者){核.状态=判::引用冲突;return;}
            重构_窗口出站环境 窗{*原页.消息,入.根.存在,入.根.组成,*原页.值,环.加工,原页.窗口,0,0};
            if(!重构_任务承接::核交往原窗(角色,窗,联,核,工.来话,&法.库))return;
            // 以原交付目标的实际队列 FT 完整召回，沿每个原绑定独读。不以函数名过滤。
            const auto 型=窗.页.特征[8].值史.类型根;
            auto 查=重构_本能声明初始化::独读涉及方法(法,入.需求,入.根,入.配置,型);
            if(查.状态!=判::已读){核=std::move(查);return;}
            if(!查.全部){核.状态=判::内部不一致;return;}
            if((检查 || 收件) && 查.全部!=交.表达召回->全部){核.状态=判::前提变化;return;}
            std::vector<重构_表达条件结果> 合;
            for(const auto& 备:*查.全部){
                if(!备.当前[0]){核.状态=判::材料缺失;return;}
                if(*备.当前[0]==重构_准确值载体{std::int64_t{0}})continue;
                if(*备.当前[0]!=重构_准确值载体{std::int64_t{1}}){核.状态=判::损坏;return;}
                const auto& 头=备.实树;
                using 栏=重构_登记栏;
                if(头.引用.at(栏::登记结果)!=型)continue;
                auto 读=新_任务工作线程类::核表达直接条件(法,备,窗,
                    {角色.内部场景,角色.窗口副本,角色.说话者,角色.受话者},联);
                if(读.状态!=判::已读){核=std::move(读);return;}
                合.emplace_back(std::move(读));
            }
            if(合.empty()){核.状态=判::未找到;return;}
            // 多项成立需要原方法选择，不能以枚举顺序决定许可。
            if(合.size()!=1){核.状态=判::范围未开放;return;}
            auto& 配=合.front();
            if(!配.配对 || 配.有序实参.size()!=1 || 配.外场!=窗.页.场景 || 配.外窗!=窗.页.窗口 ||
               配.有序实参.front().对象!=角色.窗口副本 || 配.外窗==角色.窗口副本){核.状态=判::引用冲突;return;}
            if((检查 || 收件) && (配.配对!=交.表达条件->配对 || 配.队列特征!=交.表达条件->队列特征 ||
               配.标识态!=交.表达条件->标识态 || 配.队列快照!=交.表达条件->队列快照 ||
               配.外场!=交.表达条件->外场 || 配.外窗!=交.表达条件->外窗 ||
               配.有序实参!=交.表达条件->有序实参 || 配.队列固定态!=交.表达条件->队列固定态)){
                核.状态=判::前提变化;return;
            }
            if(!环.安全){核.状态=判::停门;return;}
            if(!环.安全->核同窗覆盖(法.库,*交.执行,角色,组,配,联,核))return;
            if(检查){
                auto 权=页.核隔离单次(环.安全->标识_,组,配,联,收件);
                if(权.状态!=判::已读){等待许可=!收件 && 权.状态==判::未找到;核=std::move(权);return;}
            }
            if(!收件 && !检查){
                auto 组织=std::make_shared<const 重构_引述成文>(std::move(*文.候选));
                auto 召回=std::make_shared<const 重构_候选材料结果>(std::move(查));
                交.表达条件=std::make_shared<const 重构_表达条件结果>(std::move(配));
                交.表达召回=std::move(召回);
                交.表达组织=std::move(组织);交.表达工作号=表达件.工作编号;
            }else{
                核.状态=判::前提变化;
                const auto& 对=*配.配对;
                auto 选=std::find_if(查.全部->begin(),查.全部->end(),[&](const auto& 备){return 备.实树.身份==对.方法;});
                if(选==查.全部->end())return;
                const 重构_任务承接::本问来源 源{*交.执行,角色,联};
                重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
                接.语言_=&环.来话->语言;接.窗_=&窗;接.加工_=&环.加工;接.本问_=&源;接.外证_=交.表达条件.get();
                重构_迁移前据 前;
                auto 验=接.取筹办迁移前据(实,前);
                if(验.状态!=判::已读){核=std::move(验);return;}
                if(!执 && (前.原值 || 前.因素状态!=码{}))return;
                auto 候=接.核交表达候选(*交.表达首迁->后,联,配,组,选->治理状态[0],!检查);
                if(候.材料==码{}){核=std::move(候);return;}
                if(!检查){
                    交.表达候选=std::move(候);
                    重构_完善来源 据{};
                    据.补问需求=组.问题;据.保护=联;
                    交.表达因素=接.写筹办因素(前,据,交.表达候选->材料);
                    if(交.表达因素->状态!=判::新建){核=*交.表达因素;return;}
                    交.表达检查迁移=接.办理筹办迁移(实,据,环.加工,环.因,&*交.表达首迁,交.表达候选->材料);
                    if(!交.表达检查迁移->后){核=*交.表达检查迁移;return;}
                }else{
                    if(候.材料!=交.表达候选->材料)return;
                    重构_方法登记 主(法);
                    auto 原=字段询问本能运行服务::读写窗口声明(法,false,{对.方法},&联,&主);
                    if(!原.信息){核=std::move(原);return;}
                    if(*原.信息!=选->实树)return;
                    auto 实例前=联;
                    auto 正=接.取筹办迁移前据(实,前,&联);
                    if(正.状态!=判::已读){核=std::move(正);return;}
                    if(!执 && (前.原值 || 前.因素状态!=码{}))return;
                    const auto 初=交.表达检查迁移->后->固定态;
                    auto 件=接.办方法实例(前,联,候.材料,*原.信息,对.虚拟存在,对.条件,对.结果,主,!收件,初);
                    if(件.实例==码{}){核=std::move(件);return;}
                    if(件.位置.size()!=1)return;
                    const 重构_窗口绑定 参{实.任务,初,件.要求,件.实例,件.分支,件.配对,
                        实.表达需求,组.双方,{件.位置.front(),配.有序实参.front().对象},对.动作,对.结果,配.标识态,对.队列类型};
                    if(!收件){
                        交.表达实参=参;
                        交.表达实例=std::move(件);交.表达工作号=表达件.工作编号;
                    }else if(!交.表达实例 || 交.表达实例->实例!=件.实例 || 交.表达实例->虚拟!=件.虚拟 ||
                             交.表达实例->要求!=件.要求 || 交.表达实例->位置!=件.位置 ||
                             交.表达实例->分支!=件.分支 || 交.表达实例->配对!=件.配对 || 交.表达实参!=参)return;
                    else if(执){
                        if(!交.表达待执 || !交.表达待执->后 || 交.表达待执->后->状态值!=4 ||
                           (已进 ? !交.表达进入 || !交.表达进入->后 || 实!=*交.表达进入->后 ||
                                !交.表达执行 || !交.表达核准 || 交.表达执行->原!=*交.表达核准 :
                                实!=*交.表达待执->后 || 交.表达进入 || 交.表达执行))return;
                        接.冻窗_=&参;
                        重构_交往内容 交往;
                        if(!接.核窗口预计(参,联,核) || !接.核表达原据(参.表达,交往,联,核))return;
                        auto 根=服务值结算本能运行服务::办首子(入.需求,入.根,入.配置,false,&联);
                        if(!根.信息){核=std::move(根);return;}
                        const auto& 我=根.信息->原.自我;
                        std::array<std::uint64_t,2> 幅{};
                        if(!新_自我线程类::核双根当前(根.信息->原,*根.信息,幅))return;
                        重构_执行冻结 冻{{},*交.表达待执->后,我.身份.编码,我.所属,
                            我.各项[1].状态组.back().状态.编码,我.各项[2].状态组.back().状态.编码,
                            表达件.工作编号,参,入.任务.执行键_[26]};
                        if(已进 && !接.核执行(*交.表达执行,联,核))return;
                        if(!定键内部::同根复核(法.库,联,核))return;
                        核.状态=判::前提变化;
                        {std::lock_guard 持(锁);if(停 || 完成 || 已入!=线程.size() || !待确认.empty())return;}
                        if(当前==轮::交表达){
                            if(前.原值 || 前.因素状态!=码{} || 交.表达送审)return;
                            交.表达送审=冻;交.表达工作号=表达件.工作编号;
                        }else{
                            if(!交.表达送审 || 冻!=*交.表达送审 || 交.表达工作号!=表达件.工作编号)return;
                            if(当前==轮::审表达){
                                if(交.表达核准 || 前.原值 || 前.因素状态!=码{})return;
                                核.状态=新_自我线程类::复核同窗执行(*根.信息,冻,组,配,nullptr);
                                if(核.状态==判::已读)交.表达核准=冻;
                                return;
                            }
                            if(!交.表达核准 || 冻!=*交.表达核准)return;
                            if(当前==轮::表达进入){
                                重构_完善来源 据{};据.补问需求=组.问题;据.保护=联;
                                if(!交.表达进入因素){
                                    交.表达进入因素=接.写筹办因素(前,据,件.实例,nullptr,&冻,&参);
                                    if(交.表达进入因素->状态!=判::新建){核=*交.表达进入因素;return;}
                                    核=联核表达(true,true);return;
                                }
                                if(前.因素状态!=交.表达进入因素->材料 ||
                                   前.原值!=static_cast<std::int64_t>(新任务执行进入结论值::已进入动作))return;
                                auto& X=交.表达执行.emplace();X.原=冻;
                                交.表达进入=接.办理筹办迁移(实,据,环.加工,环.因,&*交.表达待执,件.实例,&X);
                                if(!交.表达进入->后 || 交.表达进入->后->状态值!=5 || X.X==码{} ||
                                   X.执行态!=交.表达进入->后->固定态){核.状态=判::停门;return;}
                            }else{
                                auto& X=*交.表达执行;
                                if(当前==轮::审本次){
                                    核.状态=新_自我线程类::复核同窗执行(*根.信息,冻,组,配,&X);
                                    if(核.状态!=判::已读)return;
                                    核.状态=判::前提变化;
                                    if(!接.核本次授权(X,交.现实授权时刻,联,核,true))return;
                                }else{
                                    if(当前!=轮::派表达 || 交.输出 || 交.现实授权时刻<=X.开始)return;
                                    auto 序=页.预留同窗提交(组.原消息);
                                    if(!序)return;
                                    交.交付角色=std::make_shared<重构_交往内容>(角色);
                                    auto 回执=std::make_shared<重构_窗口消息结果>();
                                    重构_入尾依据 动{};
                                    if(!接.登记入尾动作(X,交.现实授权时刻,联,动,核))return;
                                    auto& 实窗=窗; // 保留承接方已核同的唯一出站环境，仅补本次提交序号与时刻。
                                    实窗.序号=序;
                                    实窗.时间=条文内部::创建时间();
                                    if(实窗.时间<=X.动作时间){核.状态=判::停门;return;}
                                    *回执=字段询问本能运行服务::提交新库出站(页,实窗,入,法,*环.来话,工,组,接,X,动);
                                    交.输出=回执;
                                    if(!回执->信息 || 回执->信息->序号!=序 || 回执->信息->表达需求!=组.表达 ||
                                       回执->信息->正文!=组.正文 || 回执->信息->身份==码{}){
                                        核=*回执;if(核.状态==判::已读)核.状态=判::引用冲突;return;
                                    }
                                }
                            }
                        }
                    }
                    else{
                        重构_完善来源 据{};
                        据.补问需求=组.问题;据.保护=联;
                        接.冻窗_=&*交.表达实参;
                        交.表达条件交接=接.写筹办因素(前,据,件.实例,nullptr,nullptr,&参);
                        if(交.表达条件交接->状态!=判::新建){核=*交.表达条件交接;return;}
                        // 已发表条件的原空域不可复用，回到仍有效的成文、队列与候选联证。
                        联=std::move(实例前);
                        auto 再=接.办方法实例(前,联,候.材料,*原.信息,对.虚拟存在,对.条件,对.结果,主,false,实.固定态);
                        if(再.实例==码{}){核=std::move(再);return;}
                        if(再.实例!=件.实例 || 再.位置!=件.位置 || 再.要求!=件.要求 || 再.分支!=件.分支 || 再.配对!=件.配对)return;
                        据.保护=联;
                        交.表达待执=接.办理筹办迁移(实,据,环.加工,环.因,&*交.表达检查迁移,件.实例);
                        if(!交.表达待执->后){核=*交.表达待执;return;}
                    }
                }
            }
            核.状态=判::已读;
        });
    }
    重构_调度读取 引述件,询问件,检查件,执行件,表达件,表达派件;
    std::shared_ptr<const 重构_询问模拟> 询问样例;
    答 查询问(bool 收){
        using 码=基础数据::稳定码;
        auto& 交=账->完善交接.back();
        答 核;
        if(!交.询问承接.任务 || !交.引述 || !询问件.工作编号 || 收!=bool(交.询问) ||
           交.单栏.需求!=交.询问承接.需求 || 交.询问承接.任务->需求!=交.单栏.需求){
            核.状态=判::引用冲突;return 核;
        }
        const auto& 依据=交.首迁 ? 交.首迁->后 : 交.询问承接.任务;
        if(!依据 || 询问件.定位!=*依据 || !询问件.筹办前据 ||
           (收 ? 交.询问工作号!=询问件.工作编号 : 交.询问工作号!=0)){
            核.状态=判::前提变化;return 核;
        }
        重构_询问筹办据 证;
        if(!收){
            询问样例.reset();
            核=新_任务工作线程类::交付询问筹办(入,域,询问件,法,*交.引述,证);
            if(核.状态==判::已读 && 证.仅条件==码{})核=重构_询问模拟::运行(证,*交.引述,询问样例);
            if(核.状态==判::已读){
                交.询问=std::make_shared<const 重构_询问筹办据>(证);
                交.询问工作号=询问件.工作编号;
            }
            return 核;
        }
        重构_任务现态 实;
        核=新_任务工作线程类::读取调度工作(入,域,询问件,实);
        if(核.状态!=判::已读)return 核;
        if(实!=*依据 || 实.状态值!=static_cast<std::int64_t>(新任务状态::待查找方法)){
            核.状态=判::前提变化;return 核;
        }
        return 联核原需求(false,true,true,false,&*询问件.筹办前据);
    }
    答 取材(bool 收){
        auto& 记=*账;
        auto& 交=记.完善交接.back();
        const auto& 原=*记.本轮语言.at(件序);
        答 核;
        重构_任务现态 实;
        核=新_任务工作线程类::读取调度工作(入,域,引述件,实);
        if(核.状态!=判::已读)return 核;
        if(!环.来话 || !交.工作 || 交.工作!=引述件.工作编号 || 交.管理.任务!=实 ||
           实.需求!=交.自我.需求 || 实.需求!=交.管理.需求 || 交.原需求!=原.需求 ||
           原.需求!=当次.整需求 || 原.采用!=当次.采用 || 原.来话!=当次.消息 ||
           原.缺项.原需求!=原.需求 || !原.缺项.三栏已定 || !原.缺项.许可取材() ||
           原.缺项.形式确定值特征==基础数据::稳定码{} || 收!=bool(交.引述)){
            核.状态=判::前提变化;return 核;
        }
        基础数据::稳定码 项{},范围{},标{};
        if(!当前询问信息(原.缺项,项,范围,标)){核.状态=判::前提变化;return 核;}
        重构_补全筹办据 据;
        核=服务对象新需求本能运行服务::核交补全筹办(法,据);
        if(核.状态!=判::已读)return 核;
        if(收 && (!交.筹办 || *交.筹办!=据)){核.状态=判::前提变化;return 核;}
        auto 文=字段询问语言服务::办理同窗引述(页,入,法,*环.来话,原,项,交.引述.get());
        if(!文.候选 || 文.状态!=判::已读){
            if(文.状态==判::已读)文.状态=判::内部不一致;
            return std::move(static_cast<答&>(文));
        }
        if(!收)交.筹办=std::make_shared<const 重构_补全筹办据>(据);
        if(!收)交.引述=std::make_shared<const 重构_引述成文>(std::move(*文.候选));
        return 核;
    }
    轮 归位=轮::挂起;
    重构_调度工作域 域;
    重构_调度读取 请;
    重构_逆推结果 提;
    std::shared_ptr<重构_调度终结> 账=std::make_shared<重构_调度终结>();
    std::mutex 锁;
    std::condition_variable 变;
    bool 停{},再查{};
    std::size_t 已入{},完成{};
    static bool 合法等待(std::uint64_t 毫秒) noexcept {
        return 毫秒 && 毫秒<=static_cast<std::uint64_t>(
            std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::duration::max()/2).count());
    }
    答 首核;
    bool 绑定停门(const std::function<答()>& 复核){
        const auto& 配=入.配置;
        if(!配.自我线程邮箱容量 || !配.任务管理线程邮箱容量 || !合法等待(配.线程进入等待毫秒) ||
           !合法等待(配.线程停止回收等待毫秒))return false;
        std::unique_lock 持(锁);
        const auto 截止=std::chrono::steady_clock::now()+std::chrono::milliseconds(配.线程进入等待毫秒);
        std::size_t i=0;
        for(auto 位:{岗::管理,岗::任务工作,岗::自我消息,岗::自我工作})
            线程[i++]=std::jthread([this,位,核收=位==岗::自我工作 ? 复核 : std::function<答()>{}]() mutable {
                // 入岗见证之前完成，锁保护已入的移交。其余岗位仍在未启等待。
                if(位==岗::自我工作){
                    try{首核=核收();}
                    catch(const std::bad_alloc&){首核.状态=判::资源失败;}
                    catch(...){首核.状态=判::内部不一致;}
                    核收=nullptr;
                }
                执行(位);
            });
        return 变.wait_until(持,截止,[&]{return 已入==线程.size();});
    }
    重构_调度读取 答件{},答后父件{};
    std::size_t 答序{};
    std::optional<重构_答义> 已核答;
    std::optional<重构_答后复核> 答后;
    std::optional<重构_重述候选> 确认取材;
    std::size_t 恢复游标{};
    std::optional<重构_答后复核> 旧答;
    轮 当前=轮::未启;
    std::array<std::jthread,4> 线程;

    取得循环(const 重构_前驱环境& 源,const 重构_管理承接结果& 初,网页外设运行模块& 网,const 重构_方法登记环境& 登)
        :开(源.入.开),收(源.入.收),
         入{源.入.任务,源.入.需求,源.入.根,源.入.配置,开,收,源.入.完成服务,源.入.消息,源.入.加工,源.入.可读值,源.入.句境,源.入.因果},
         环{源.来话,入,源.定位,源.因,源.动,源.加工,源.安全},原(初),页(网),法(登){}
    static bool 归属(轮 步,岗 位) noexcept {
        switch(步){
        case 轮::未启:case 轮::待门:case 轮::挂起:case 轮::待交往:case 轮::终结:return false;
        case 轮::筹办:case 轮::查子:case 轮::查原件:case 轮::补问读答:case 轮::父取回答:case 轮::答后复查:case 轮::取引述:case 轮::筹办询问:case 轮::取实参:case 轮::运行询问:case 轮::取交付:case 轮::组织表达:case 轮::检查表达:case 轮::交表达:case 轮::取收件:case 轮::派表达:return 位==岗::任务工作;
        case 轮::通知:case 轮::来话提示:case 轮::转告自我:case 轮::单栏通知:case 轮::执行通知:case 轮::审表达通知:case 轮::授权通知:case 轮::问后通知:case 轮::决议通知:case 轮::确认通知:return 位==岗::自我消息;
        case 轮::确认:case 轮::审原需求:case 轮::确认单栏:case 轮::自我裁决:case 轮::审表达:case 轮::审本次:case 轮::问后复核:case 轮::审交付:case 轮::采用本窗:return 位==岗::自我工作;
        default:return 位==岗::管理;
        }
    }
    轮 办(轮 步) {
        auto& 记=*账;
        auto& 末=记.末次;
        switch(步){
        case 轮::保段:
            记.保段=保留调度段(入,原,域);
            记.已收段=true;
            return 记.保段.状态==判::新建 ? 轮::待门 : 轮::终结;
        case 轮::派父:{
            重构_任务承接 任(入.任务,入.需求,入.根,入.配置);
            auto 查=任.办(入.开,nullptr,&入.收);
            if(!查.承接){末=std::move(查);return 轮::终结;}
            const 重构_任务现态* 父=nullptr;
            for(const auto& 项:查.调度范围){
                if(项.任务!=环.定位.任务)continue;
                if(父 || 项.需求!=入.完成服务){末.状态=判::引用冲突;return 轮::终结;}
                父=&项;
            }
            if(!父){末.状态=判::材料缺失;return 轮::终结;}
            末=签发调度读取(域,入,*父,请);
            if(末.状态!=判::就绪)return 轮::终结;
            记.父工作=请.工作编号;
            return 轮::筹办;
        }
        case 轮::筹办:
            提=筹办服务取得(环,域,请);
            return 轮::核收;
        case 轮::核收:{
            if(!记.父工作 || 记.父工作!=请.工作编号){末.状态=判::引用冲突;return 轮::终结;}
            记.待核=std::move(提.待核候选);
            if(!提.提议){
                末=std::move(static_cast<答&>(提));
                // 已有成员仅触发正式父链定位，不按成员身份判定取得或消费。
                if(末.状态==判::材料缺失 && !记.待核.empty())return 轮::派子;
                return 末.状态==判::未找到 ? 轮::挂起 : 轮::终结;
            }
            重构_任务现态 实;
            末=新_任务工作线程类::读取调度工作(入,域,请,实);
            if(末.状态!=判::已读)return 轮::终结;
            if(实!=提.提议->父 || 提.状态!=判::就绪){末.状态=判::前提变化;return 轮::终结;}
            return 轮::通知;
        }
        case 轮::通知:
            // 只转交本轮唤醒，原工作在管理端保持占用，消息不带需求事实。
            return 轮::确认;
        case 轮::确认:
            记.确认=新_自我线程类::确认取得目标(环,域,请,*提.提议);
            记.已收确认=true;
            return 轮::承接;
        case 轮::承接:{
            auto& D=记.确认;
            if(D.状态!=判::新建 && D.状态!=判::复用){末.状态=D.状态;return 轮::终结;}
            if(记.父工作!=请.工作编号 || D.基准!=提.提议->快照 || D.需求==基础数据::稳定码{}){
                末.状态=判::引用冲突;return 轮::终结;
            }
            记.承接=承接已确认取得(环,域,请,*提.提议,D.需求);
            记.已收承接=true;
            if(!记.承接.任务){末.状态=记.承接.状态;return 轮::终结;}
            if(记.承接.任务->需求!=D.需求 || 记.承接.任务->任务==环.定位.任务){
                末.状态=判::引用冲突;return 轮::终结;
            }
            return 轮::派子;
        }
        case 轮::派子:{
            bool 待父{};
            本轮父=取父(待父);
            if(!本轮父.任务){
                末=std::move(static_cast<答&>(本轮父));
                return 待父 || 末.状态==判::前提变化 ? 轮::挂起 : 轮::终结;
            }
            const auto& 子=*本轮父.任务;
            if(记.已收承接){
                if(记.承接.任务!=本轮父.任务 || 记.承接.基准!=本轮父.基准 ||
                   记.承接.需求!=本轮父.需求){末.状态=判::前提变化;return 轮::终结;}
            }else if(std::count(记.待核.begin(),记.待核.end(),子)!=1){
                末.状态=判::前提变化;return 轮::挂起;
            }
            const auto 态=static_cast<新任务状态>(子.状态值);
            if(态!=新任务状态::已建立 && 态!=新任务状态::等待条件 && 态!=新任务状态::待查找方法){
                末.状态=判::范围未开放;return 轮::挂起;
            }
            末=签发调度读取(域,入,子,请);
            if(末.状态!=判::就绪)return 轮::终结;
            记.已核取得.reset();
            记.子工作=请.工作编号;
            return 轮::查子;
        }
        case 轮::查子:
            召回=新_任务工作线程类::读取取得候选(环,法,域,请,*本轮父.任务);
            return 轮::收子;
        case 轮::收子:{
            if(!召回.材料){末=std::move(static_cast<答&>(召回));return 轮::终结;}
            if(!记.子工作 || 记.子工作!=请.工作编号){末.状态=判::引用冲突;return 轮::终结;}
            bool 待父{};
            auto 复=取父(待父);
            if(!复.任务){末=std::move(static_cast<答&>(复));return 待父 ? 轮::挂起 : 轮::终结;}
            if(复.任务!=本轮父.任务 || 复.需求!=本轮父.需求 || 复.基准!=本轮父.基准){
                末.状态=判::前提变化;return 轮::挂起;
            }
            auto 查=新_任务工作线程类::读取取得候选(环,法,域,请,*复.任务);
            if(!查.材料){末=std::move(static_cast<答&>(查));return 轮::终结;}
            if(查.材料->工作编号!=记.子工作 || 查.材料!=召回.材料){末.状态=判::前提变化;return 轮::挂起;}
            using 结=重构_取得召回结论;
            std::size_t 启{},配{};
            bool 未知=false;
            for(const auto& 方:查.材料->全部){
                const auto& 值=方.当前.front();
                if(!值){未知=true;continue;}
                const auto* 数=std::get_if<std::int64_t>(&*值);
                if(!数 || (*数!=0 && *数!=1)){末.状态=判::损坏;return 轮::终结;}
                if(*数==0)continue;
                ++启;
                // 真实 C 下的 R 由登记所有者核实。登记改变和配对计数均不产生 C/R。
                if(!方.分支.empty())++配;
            }
            记.子现态=复.任务;
            记.涉及方法数=查.材料->全部.size();记.启用方法数=启;记.有配对方法数=配;
            记.取得召回=查.材料->全部.empty() ? 结::无直接候选待来源前驱 :
                未知 ? 结::启用未知 : !启 ? 结::全部停用 : !配 ? 结::缺配对 : 结::待核条件;
            记.已核取得=std::move(召回.材料);
            召回.材料.reset();
            末=std::move(static_cast<答&>(查));
            return 轮::待交往;
        }
        case 轮::来话提示:
            return 轮::派读件;
        case 轮::派读件:{
            记.本轮原件=记.本轮核同=件序=0;记.本轮语言.clear();记.本轮完善.clear();记.本轮答后.clear();
            记.来话工作=0;
            记.来话核收.emplace();
            auto& 核=*记.来话核收;
            // 原已答任务只交付恢复依据，不向新窗口注入原消息，也不复用工作号。
            if(入.开.已核收 && 环.来话){
                旧答.reset();
                while(恢复游标<原.调度范围.size()){
                    const auto& 项=原.调度范围[恢复游标++];
                    if(项.状态值!=9 || 项.表达需求!=基础数据::稳定码{})continue;
                    重构_答后复核 据;
                    重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
                    auto 查=接.办已答等待(项,入,{},&据);
                    if(查.状态!=判::已读){末=std::move(static_cast<答&>(查));return 轮::终结;}
                    if(据.回答==基础数据::稳定码{})continue;
                    核=签发调度读取(域,入,项,答件);
                    if(核.状态!=判::就绪)return 轮::终结;
                    核=签发调度读取(域,入,据.两级[1],答后父件);
                    if(核.状态!=判::就绪)return 轮::终结;
                    旧答=据;
                    return 轮::答后复查;
                }
            }
            核=页.读取待核来话(本轮);
            if(核.状态==判::停门 || (核.状态==判::已读 && 本轮.empty()))return 归位;
            if(核.状态!=判::已读)return 轮::终结;
            记.本轮原件=本轮.size();
            // 尚无本次有据取得任务，只保留 M，禁止用完成服务父 T 冒充。
            bool 待父{};
            本轮父=取父(待父);
            if(!本轮父.任务){
                核=std::move(static_cast<答&>(本轮父));
                return 待父 || 核.状态==判::前提变化 ? 归位 : 轮::终结;
            }
            const auto 状=static_cast<新任务状态>(本轮父.任务->状态值);
            if(状!=新任务状态::已建立 && 状!=新任务状态::等待条件 && 状!=新任务状态::待查找方法){
                核.状态=判::范围未开放;return 归位;
            }
            核=签发调度读取(域,入,*本轮父.任务,读件);
            if(核.状态!=判::就绪)return 核.状态==判::前提变化 ? 归位 : 轮::终结;
            记.来话工作=读件.工作编号;
            return 轮::查原件;
        }
        case 轮::查原件:{
            auto& 核=*记.来话核收;
            重构_任务现态 实;
            核=新_任务工作线程类::读取调度工作(入,域,读件,实);
            if(核.状态!=判::已读)return 轮::收读件;
            for(auto M:本轮){
                {std::lock_guard 持(锁);if(停){核.状态=判::停门;break;}}
                if(!环.来话){核.状态=判::未初始化;break;}
                auto 认=std::make_shared<重构_原句结果>();
                记.本轮语言.push_back(认);
                核=页.重读新库来话(M,入,*环.来话,*认,法);
                if(核.状态!=判::已读)break;
                ++记.本轮核同;
            }
            return 轮::收读件;
        }
        case 轮::收读件:{
            auto& 核=*记.来话核收;
            if(核.状态==判::前提变化 || 核.状态==判::停门)return 归位;
            if(核.状态!=判::已读)return 轮::终结;
            if(!记.来话工作 || 记.来话工作!=读件.工作编号 || 记.本轮核同!=本轮.size()){
                核.状态=判::引用冲突;return 轮::终结;
            }
            重构_任务现态 实;
            核=新_任务工作线程类::读取调度工作(入,域,读件,实);
            if(核.状态==判::已读){
                bool 待父{};
                auto 复=取父(待父);
                if(!复.任务){
                    核=std::move(static_cast<答&>(复));
                    return 待父 || 核.状态==判::前提变化 ? 归位 : 轮::终结;
                }
                if(复.任务!=本轮父.任务 || *复.任务!=实 || 复.需求!=本轮父.需求 || 复.基准!=本轮父.基准)
                    核.状态=判::前提变化;
            }
            if(核.状态==判::已读){答序=0;已核答.reset();return 轮::核回答通知;}
            return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
        }
        case 轮::核回答通知:case 轮::交父复核:{
            auto& 核=*记.来话核收;
            const bool 父=步==轮::交父复核;
            while(答序<本轮.size()){
                const auto& 项=记.本轮语言.at(答序);
                if(!项 || 项->来话!=本轮[答序]){核.状态=判::引用冲突;return 轮::终结;}
                if(项->答义)break;
                if(父){核.状态=判::内部不一致;return 轮::终结;}
                ++答序;
            }
            if(答序==本轮.size())return 轮::联核来话;
            const auto& 工=*记.本轮语言.at(答序);
            if(!工.在途 || 工.在途->依据.size()!=1){核.状态=判::内部不一致;return 轮::终结;}
            if(父 && (核.状态!=判::已读 || 已核答!=工.答义))
                return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
            核=签发调度读取(域,入,工.在途->依据[0].两级[父 ? 1 : 0],答件);
            if(核.状态!=判::就绪)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
            return 父 ? 轮::父取回答 : 轮::补问读答;
        }
        case 轮::补问读答:case 轮::父取回答:{
            const bool 父=步==轮::父取回答;
            const auto 后=父 ? 轮::核收采用 : 轮::交父复核;
            auto& 核=*记.来话核收;
            const auto& 工=*记.本轮语言.at(答序);
            重构_任务现态 实;
            核=新_任务工作线程类::读取调度工作(入,域,答件,实);
            if(核.状态!=判::已读)return 后;
            重构_原句结果 复;
            基础数据::变化组 联;
            核=页.重读新库来话(工.来话,入,*环.来话,复,法,&工,&联);
            if(核.状态!=判::已读)return 后;
            if(!复.答义 || 复.答义!=工.答义 || (父 && 已核答!=复.答义)){核.状态=判::前提变化;return 后;}
            重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
            if(!接.核交原答(复,实,父,联,核))return 后;
            已核答=复.答义;核.状态=判::已读;return 后;
        }
        case 轮::核收采用:{
            auto& 核=*记.来话核收;
            if(核.状态!=判::已读)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
            const auto& 工=*记.本轮语言.at(答序);
            if(!工.在途 || 工.在途->依据.size()!=1 || !已核答 || 已核答!=工.答义){
                末.状态=判::内部不一致;return 轮::终结;
            }
            答后.reset();
            核=签发调度读取(域,入,工.在途->依据.front().两级[0],答件);
            if(核.状态!=判::就绪)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
            核=签发调度读取(域,入,工.在途->依据.front().两级[1],答后父件);
            if(核.状态!=判::就绪)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
            return 轮::答后复查;
        }
        case 轮::答后复查:{
            确认取材.reset();
            auto& 核=*记.来话核收;
            重构_任务现态 实;
            核=新_任务工作线程类::读取调度工作(入,域,答件,实);
            if(核.状态!=判::已读)return 轮::核收缺项;
            重构_答后复核 读{};
            重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
            基础数据::变化组 联;
            if(旧答){
                auto 查=接.办已答等待(实,入,旧答->回答,&读);
                if(查.状态!=判::已读 || 读.回答!=旧答->回答 || 读.原需求!=旧答->原需求 ||
                   读.两级!=旧答->两级 || 读.重述!=旧答->重述){核.状态=查.状态==判::已读 ? 判::前提变化 : 查.状态;return 轮::核收缺项;}
            }else{
                const auto& 工=*记.本轮语言.at(答序);
                重构_原句结果 复;
                核=页.重读新库来话(工.来话,入,*环.来话,复,法,&工,&联);
                if(核.状态!=判::已读)return 轮::核收缺项;
                if(!复.答义 || 已核答!=复.答义 || !复.在途 || 复.在途->依据.size()!=1 ||
                   复.在途->依据.front().两级!=工.在途->依据.front().两级){
                    核.状态=判::前提变化;return 轮::核收缺项;
                }
                if(!接.复核答后目标(复,实,联,读,核))return 轮::核收缺项;
                if(读.重述 && 读.重述->下一项()==重构_反馈缺项::内容确认){
                    // 同一轮先取得原 M，后采用答据。只用原 M 定位，当前内容另沿受保护的 D 回读。
                    const auto& D=*读.重述;
                    const auto& 证=复.在途->依据.front();
                    确认取材.emplace().状态=判::材料缺失;
                    const 重构_原句结果* 原件=nullptr;
                    for(const auto& 件:记.本轮语言){
                        if(!件 || 件->需求!=D.需求 || 件->定位.角色!=证.原角色 || 件->采用!=D.原采用)continue;
                        if(原件){确认取材->状态=判::重复;原件=nullptr;break;}
                        原件=件.get();
                    }
                    if(原件 && 原件->原句取材 && 原件->原句取材->语境==复.在途->内场 &&
                       原件->原句取材->说话者==复.在途->发话人 && 原件->原句取材->受话者==复.在途->受话人){
                        确认取材=字段询问语言服务::核原句重述(*环.来话,*原件,D);
                    }
                }
            }
            // 回答只终止本栏待求。原父项另取当前工作，不能沿用采用前的调度件或旧方法启用态。
            重构_任务现态 父;
            核=新_任务工作线程类::读取调度工作(入,域,答后父件,父);
            if(核.状态!=判::已读)return 轮::核收缺项;
            if(父!=读.两级[1] || 父.任务==实.任务 || 父.需求==实.需求 ||
               答后父件.工作编号<=答件.工作编号){核.状态=判::前提变化;return 轮::核收缺项;}
            重构_补全筹办据 现;
            核=服务对象新需求本能运行服务::核交补全筹办(法,现);
            if(核.状态!=判::已读)return 轮::核收缺项;
            // 存量答据已由办已答等待同根核收。实时来话还要复核本次开放窗口的联合前提。
            if(!旧答 && !定键内部::同根复核(法.库,联,核))return 轮::核收缺项;
            读.父工作=答后父件.工作编号;读.方法=现.方法;读.启用态=现.固定态;
            const auto 需=新_本能函数集::补全指定需求必要字段(读);
            if(读.重述){
                const auto& 原据=*读.重述;
                if(需 || 读.缺域 || 读.缺比较 || 读.缺方向 || 读.形式!=重构_目标形式::值 ||
                   原据.需求!=读.原需求 || (原据.确认 ? (旧答 ? 原据.下一项()!=重构_反馈缺项::求助 : (!已核答 || 已核答->肯否!=原据.所求(记.本轮语言.at(答序)->在途->依据.front().字段).当前 || 已核答->回答!=读.回答)) : 原据.比较答据!=读.回答)){
                    核.状态=判::前提变化;return 轮::核收缺项;
                }
            }
            if(需){
                const auto& 表=环.来话->补全载荷;
                const auto 位=std::find_if(表.begin(),表.end(),[&](const auto& p){return p.槽==*需;});
                if(位==表.end() || 位->项目==基础数据::稳定码{} || 位->范围==基础数据::稳定码{} ||
                   位->项目==环.来话->形式类型 || std::count_if(表.begin(),表.end(),[&](const auto& p){
                       return p.槽==位->槽 || p.项目==位->项目;})!=1){
                    核.状态=判::引用冲突;return 轮::核收缺项;
                }
                读.必要项目=位->项目;读.内容范围=位->范围;
            }
            答后=读;核.状态=判::已读;
            return 轮::核收缺项;
        }
        case 轮::核收缺项:{
            auto& 核=*记.来话核收;
            if(核.状态!=判::已读)return 核.状态==判::前提变化 || 核.状态==判::停门 || 核.状态==判::范围未开放 ? 归位 : 轮::终结;
            if(!答后 || (旧答 ? 答后->回答!=旧答->回答 : (!已核答 || 答后->回答!=已核答->回答))){末.状态=判::内部不一致;return 轮::终结;}
            if(答后->父工作!=答后父件.工作编号 || 答后->两级[1]!=答后父件.定位 ||
               答后->两级[0]!=答件.定位){核.状态=判::前提变化;return 归位;}
            重构_补全筹办据 复;
            核=服务对象新需求本能运行服务::核交补全筹办(法,复);
            if(核.状态!=判::已读)return 核.状态==判::范围未开放 || 核.状态==判::前提变化 ? 归位 : 轮::终结;
            if(复.方法!=答后->方法 || 复.固定态!=答后->启用态){核.状态=判::前提变化;return 归位;}
            const auto 必需=新_本能函数集::补全指定需求必要字段(*答后);
            if(必需 && std::none_of(环.来话->补全载荷.begin(),环.来话->补全载荷.end(),
               [&](const auto& 条){return 条.槽==*必需 && 条.项目==答后->必要项目 && 条.范围==答后->内容范围;})){
                核.状态=判::前提变化;return 归位;
            }
            重构_任务承接 办(入.任务,入.需求,入.根,入.配置);
            if(旧答){
                // 只核原父项本轮筹办材料。原窗已关，不能沿用原调度或发送许可。
                try{
                    std::wostringstream 文;
                    文<<L"父工作="<<答后->父工作<<L" 形式="<<static_cast<int>(答后->形式)
                  <<L" 缺域="<<答后->缺域<<L" 缺比较="<<答后->缺比较<<L" 缺方向="<<答后->缺方向
                  <<L" 必要栏="<<必需.value_or(0);
                    if(答后->重述)文<<L" 单值完整=1 内容确认="<<答后->重述->确认<<L" 求助="<<答后->重述->求助
                    <<L" 确认已确定="<<答后->重述->内容目标().已确定()<<L" 求助已确定="<<答后->重述->求助目标().已确定();
                    (void)记录运行日志(L"任务管理线程",L"原答后父项复核",文.str());
                }catch(...){ /* 可选观察不改变正式复核。 */ }
                旧答.reset();答后.reset();
                return 轮::派读件;
            }
            auto 续=办.办已答等待(答后->两级[0],入,答后->回答);
            if(续.状态!=判::已读 && (续.状态!=判::新建 || !续.后)){
                核=std::move(static_cast<答&>(续));return 核.状态==判::前提变化 ? 归位 : 轮::终结;
            }
            // Q 已收束才重新领取本窗仍保留的真实 M。旧的三栏快照、工作号、许可均不沿用。
            if(答后->重述 && 答后->重述->内容目标().已确定()){
                try{
                    std::wostringstream 文;
                    文<<L"父工作="<<答后->父工作<<L" 内容确认="<<答后->重述->确认<<L" 求助="<<答后->重述->求助;
                    (void)记录运行日志(L"任务管理线程",L"整句回应采用独读",文.str());
                }catch(...){ /* 观察不改变原采用 */ }
                if(答后->重述->下一项()==重构_反馈缺项::求助){
                    答后.reset();已核答.reset();return 轮::派读件;
                }
                记.本轮答后.push_back(*答后);
                答后.reset();已核答.reset();++答序;
                return 轮::核回答通知;
            }
            const auto 本栏=记.本轮语言.at(答序)->在途->依据.front().当前.槽;
            if(必需 && ((*必需==先天特征类型槽::目标域 && 答后->缺域 && 本栏==1005) ||
                (*必需==先天特征类型槽::目标比较 && !答后->缺域 && 答后->缺比较 && 本栏==1008))){
                已核答.reset();答后.reset();return 轮::派读件;
            }
            // 只在原问收束后交父项，语言候选不赋予发问或执行资格。缺知不回滚原采用。
            if(确认取材 && 答后->重述){
                const auto& 义=确认取材->读义;
                const auto& D=*答后->重述;
                if(确认取材->版本 && (!义 || 确认取材->版本->比较答据!=答后->回答 ||
                   义->比较!=D.比较 || 义->固定算法!=D.固定算法 || 义->主体!=D.主体 || 义->目标!=D.目标 || 义->类型!=D.类型 ||
                   义->单位!=D.单位 || 义->准确值!=D.准确值)){核.状态=判::引用冲突;return 轮::终结;}
                try{
                    std::wostringstream 文;
                    文<<L"父工作="<<答后->父工作<<L" 结构="<<static_cast<int>(确认取材->状态)
                      <<L" 语言候选="<<义.has_value()<<L" 版本="<<确认取材->版本.has_value()<<L" 内容确认="<<D.确认<<L" 求助="<<D.求助;
                    (void)记录运行日志(L"任务管理线程",L"原答后确认取材",文.str());
                }catch(...){核.状态=判::资源失败;return 轮::终结;}
                const bool 可续=确认取材->版本.has_value() && 义.has_value() && 义->目标域==D.域;
                确认取材.reset();
                if(可续){已核答.reset();答后.reset();return 轮::派读件;}
            }
            记.本轮答后.push_back(*答后);
            答后.reset();已核答.reset();++答序;
            return 轮::核回答通知;
        }
        case 轮::联核来话:{
            auto& 核=*记.来话核收;
            while(件序<本轮.size()){
                const auto& 项=记.本轮语言.at(件序);
                if(!项 || 项->来话!=本轮[件序]){核.状态=判::引用冲突;return 轮::终结;}
                基础数据::稳定码 字{},范{},标{};
                if(项->需求!=基础数据::稳定码{} && 当前询问信息(项->缺项,字,范,标)){
                    // 语言快照早于本轮回答采用。父工作已独读同一 D 的新形式并复核剩余缺项，
                    // 不再按旧快照重办形式询问。其他 D 和下轮新事实仍须独立核验。
                    const bool 已复核=std::any_of(记.本轮答后.begin(),记.本轮答后.end(),
                        [&](const auto& 复){return 复.原需求==项->需求;});
                    if(!已复核)break;
                }
                ++件序;
            }
            if(件序==本轮.size())return 归位;
            当次={};
            核=联核原需求(false);
            if(核.状态==判::已读)return 轮::转告自我;
            return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
        }
        case 轮::确认通知:return 轮::采用本窗;
        case 轮::采用本窗:{
            if(!当前确认){末.状态=判::内部不一致;return 轮::终结;}
            auto 证=页.办理新库参与(*当前确认,入,法,nullptr,nullptr);
            if(!证.信息){
                末=std::move(static_cast<答&>(证));
                if(末.状态!=判::停门 && 末.状态!=判::未找到 && 末.状态!=判::前提变化)return 轮::终结;
            }
            return 归位;
        }
        case 轮::转告自我:
            // 同一占用的通知只唤醒自我工作岗。原件未承接，仍由原窗保留。
            return 轮::审原需求;
        case 轮::审原需求:
            *记.来话核收=联核原需求(true);
            return 轮::收判断;
        case 轮::收判断:{
            auto& 核=*记.来话核收;
            if(核.状态!=判::已读)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
            const auto& 工=*记.本轮语言.at(件序);
            if(当次.判断==重构_完善判断::未核 || 当次.消息!=本轮.at(件序) || 当次.整需求!=工.需求 ||
               当次.采用!=工.采用 || 当次.态度!=工.定位.态度 || 当次.父任务!=读件.定位.任务 ||
               当次.父需求!=本轮父.需求){核.状态=判::引用冲突;return 轮::终结;}
            if(当次.判断==重构_完善判断::合法待正式承接){
                核=联核原需求(false,true);
                if(核.状态!=判::已读)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
                auto& 交=记.完善交接.back();
                const auto& 现=*交.管理.任务;
                const auto 态=static_cast<新任务状态>(现.状态值);
                if(态==新任务状态::已建立 || 态==新任务状态::等待条件 || 态==新任务状态::待查找方法){
                    核=签发调度读取(域,入,现,引述件);
                    if(核.状态!=判::就绪)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
                    交.工作=引述件.工作编号;
                    return 轮::取引述;
                }
            }
            记.本轮完善.push_back(当次);++件序;
            return 轮::联核来话;
        }
        case 轮::取引述:
            *记.来话核收=取材(false);
            return 轮::收引述;
        case 轮::收引述:{
            auto& 核=*记.来话核收;
            // 无声明、停用、歧义分别保留在来话核收，均不得以缺字段直接建立补问。
            if(核.状态==判::已读)核=取材(true);
            if(核.状态==判::未找到 || 核.状态==判::重复)return 归位;
            if(核.状态!=判::已读)return 核.状态==判::前提变化 || 核.状态==判::停门 ||
                核.状态==判::范围未开放 || 核.状态==判::材料缺失 ? 归位 : 轮::终结;
            return 轮::单栏通知;
        }
        case 轮::单栏通知:return 轮::确认单栏;
        case 轮::确认单栏:
            *记.来话核收=联核原需求(true,false,true);
            return 轮::承接单栏;
        case 轮::承接单栏:{
            auto& 核=*记.来话核收;
            if(核.状态==判::已读)核=联核原需求(false,true,true);
            if(核.状态!=判::已读)return 核.状态==判::前提变化 || 核.状态==判::停门 ||
                核.状态==判::范围未开放 || 核.状态==判::材料缺失 ? 归位 : 轮::终结;
            const auto& 交=记.完善交接.back();
            if(!交.询问承接.任务){核.状态=判::材料缺失;return 轮::终结;}
            if(交.询问承接.任务->状态值==static_cast<std::int64_t>(新任务状态::已建立) ||
               交.询问承接.任务->状态值==static_cast<std::int64_t>(新任务状态::待查找方法)){
                // 承接本身已改变服务集合。重取当前父链与单栏真实必要性，不能沿用承接前保护。
                核=联核原需求(false,true,true,true);
                if(核.状态==判::复用 && 交.已有本问!=基础数据::稳定码{})return 归位;
                if(核.状态!=判::已读)return 交.首迁 && 交.首迁->记录发表 ? 轮::终结 :
                    (核.状态==判::前提变化 || 核.状态==判::材料缺失 ? 归位 : 轮::终结);
            }
            const auto& 实=交.首迁 ? *交.首迁->后 : *交.询问承接.任务;
            if(实.状态值!=static_cast<std::int64_t>(新任务状态::待查找方法)){
                核.状态=判::停门;return 归位;
            }
            重构_任务承接 任(入.任务,入.需求,入.根,入.配置);
            重构_迁移前据 前;
            核=任.取筹办迁移前据(实,前);
            if(核.状态!=判::已读)return 核.状态==判::前提变化 ? 归位 : 轮::终结;
            核=签发调度读取(域,入,实,询问件);
            if(核.状态==判::就绪)询问件.筹办前据=前;
            if(核.状态!=判::就绪)return 核.状态==判::前提变化 || 核.状态==判::停门 ? 归位 : 轮::终结;
            return 轮::筹办询问;
        }
        case 轮::筹办询问:
            *记.来话核收=查询问(false);
            return 轮::核收询问;
        case 轮::核收询问:{
            auto& 核=*记.来话核收;
            if(核.状态==判::已读)核=查询问(true);
            if(核.状态==判::复用 && 记.完善交接.back().已有本问!=基础数据::稳定码{})return 归位;
            if(核.状态==判::新建){
                // 只在同一 Vm 配对数前后态与实际发生核收后，释放本轮读据重新取材。
                auto& 旧=记.完善交接.back();
                if(!旧.询问 || 旧.询问->仅条件!=基础数据::稳定码{} || !询问件.筹办前据)return 轮::终结;
                const auto 原=询问件.定位;
                重构_任务承接 任(入.任务,入.需求,入.根,入.配置);
                重构_迁移前据 新;
                核=任.取筹办迁移前据(原,新);
                if(核.状态!=判::已读 || 新!=*询问件.筹办前据){核.状态=判::停门;return 轮::终结;}
                询问件={};
                核=签发调度读取(域,入,原,询问件);
                if(核.状态!=判::就绪)return 轮::终结;
                询问件.筹办前据=新;
                旧.询问.reset();旧.询问工作号=0;
                return 轮::筹办询问;
            }
            const auto& 交=记.完善交接.back();
            if(核.状态!=判::已读 && ((交.检查迁移 && 交.检查迁移->记录发表) ||
               (交.因素交接 && 交.因素交接->发表) || (交.候选交接 && 交.候选交接->发表)))return 轮::终结;
            if(核.状态!=判::已读)return 核.状态==判::前提变化 || 核.状态==判::停门 ||
                核.状态==判::未找到 || 核.状态==判::重复 ||
                核.状态==判::范围未开放 || 核.状态==判::材料缺失 ? 归位 : 轮::终结;
            if(!交.实例交接 || !交.检查迁移 || !交.检查迁移->后){核.状态=判::内部不一致;return 轮::终结;}
            const auto& 实=*交.检查迁移->后;
            重构_任务承接 任(入.任务,入.需求,入.根,入.配置);
            重构_迁移前据 前;
            核=任.取筹办迁移前据(实,前);
            if(核.状态!=判::已读)return 轮::终结;
            检查件={};
            核=签发调度读取(域,入,实,检查件);
            if(核.状态!=判::就绪)return 轮::终结;
            检查件.筹办前据=前;
            return 轮::取实参;
        }
        case 轮::取实参:case 轮::核实参:{
            auto& 交=记.完善交接.back();
            auto& 核=*记.来话核收;
            重构_任务现态 实;
            核=新_任务工作线程类::读取调度工作(入,域,检查件,实);
            if(核.状态!=判::已读)return 轮::终结;
            if(实!=检查件.定位 || 实.状态值!=static_cast<std::int64_t>(新任务状态::待检查条件) ||
               !询问件.筹办前据 || !交.检查迁移 || !交.检查迁移->后 || *交.检查迁移->后!=实){
                核.状态=判::前提变化;return 归位;
            }
            if((当前==轮::取实参)==交.实参.has_value()){
                核.状态=判::内部不一致;return 轮::终结;
            }
            重构_询问绑定 参;
            核=联核原需求(false,true,true,false,&*询问件.筹办前据,&参);
            if(核.状态!=判::已读)return 核.状态==判::复用 || 核.状态==判::前提变化 ? 归位 : 轮::终结;
            if(!交.实参){交.实参=std::move(参);return 轮::核实参;}
            if(!交.待执迁移 || !交.待执迁移->后){核.状态=判::停门;return 轮::终结;}
            if(*交.实参!=参){核.状态=判::前提变化;return 归位;}
            执行件={};
            核=签发调度读取(域,入,*交.待执迁移->后,执行件);
            return 核.状态==判::就绪 ? 轮::执行通知 : 轮::终结;
        }
        case 轮::执行通知:return 轮::自我裁决;
        case 轮::问后通知:return 轮::问后复核;
        case 轮::问后复核:case 轮::登记待答:
        case 轮::自我裁决:case 轮::管理进入:case 轮::运行询问:case 轮::取交付:case 轮::核交发问:{
            auto& 核=*记.来话核收;
            if(!询问件.筹办前据 || 记.完善交接.empty()){核.状态=判::停门;return 轮::终结;}
            重构_询问绑定 参;
            核=联核原需求(false,true,true,false,&*询问件.筹办前据,&参);
            if(核.状态!=判::已读){末=核;return 轮::终结;}
            if(当前==轮::自我裁决)return 轮::管理进入;
            if(当前==轮::管理进入)return 轮::运行询问;
            if(当前==轮::运行询问)return 轮::取交付;
            if(当前==轮::取交付)return 轮::核交发问;
            if(当前==轮::核交发问)return 轮::问后通知;
            if(当前==轮::问后复核)return 轮::登记待答;
            auto& 交=记.完善交接.back();
            if(!交.本问等待 || !交.本问等待->后 || 交.本问等待->后->状态值!=8 ||
               !交.表达首迁 || !交.表达首迁->后){末.状态=判::停门;return 轮::终结;}
            表达件={};
            核=签发调度读取(域,入,*交.表达首迁->后,表达件);
            if(核.状态!=判::就绪){末=核;return 轮::终结;}
            return 轮::组织表达;
        }
        case 轮::审表达通知:return 轮::审表达;
        case 轮::决议通知:return 轮::审交付;
        case 轮::取收件:case 轮::核收件:case 轮::审交付:case 轮::结交付:{
            auto 收=办收件(步);
            if(步==轮::取收件 && 收.状态==判::复用)return 归位;
            if(收.状态!=判::已读){账->末次=std::move(收);return 轮::终结;}
            return 步==轮::取收件 ? 轮::核收件 : 步==轮::核收件 ? 轮::决议通知 :
                   步==轮::审交付 ? 轮::结交付 : 归位;
        }
        case 轮::授权通知:return 轮::审本次;
        case 轮::交表达:case 轮::审表达:case 轮::表达进入:case 轮::审本次:case 轮::派表达:{
            auto& 核=*记.来话核收;
            核=联核表达(true,true);
            if(核.状态!=判::已读){末=核;return 轮::终结;}
            if(步==轮::交表达)return 轮::审表达通知;
            if(步==轮::审表达)return 轮::表达进入;
            if(步==轮::表达进入){
                auto& 交=记.完善交接.back();
                表达派件={};
                核=签发调度读取(域,入,*交.表达进入->后,表达派件);
                if(核.状态!=判::就绪){末=核;return 轮::终结;}
                return 轮::授权通知;
            }
            if(步==轮::审本次)return 轮::派表达;
            return 归位;
        }
        case 轮::候许可:return 页.有许可应答()?轮::检查表达:轮::候许可;
        case 轮::组织表达:case 轮::核收表达:case 轮::检查表达:case 轮::复核表达:{
            auto& 核=*记.来话核收;
            const bool 收件=当前==轮::核收表达 || 当前==轮::复核表达;
            const bool 检查=当前==轮::检查表达 || 当前==轮::复核表达;
            等待许可=false;核=联核表达(收件,检查);
            if(等待许可)return 轮::候许可;
            if(核.状态!=判::已读){末=核;return 轮::终结;}
            if(!收件)return 检查 ? 轮::复核表达 : 轮::核收表达;
            if(!检查){
                auto& 交=记.完善交接.back();
                if(!交.表达检查迁移 || !交.表达检查迁移->后){末.状态=判::停门;return 轮::终结;}
                表达件={};
                核=签发调度读取(域,入,*交.表达检查迁移->后,表达件);
                if(核.状态!=判::就绪){末=核;return 轮::终结;}
                return 轮::检查表达;
            }
            auto& 交=记.完善交接.back();
            if(!交.表达待执 || !交.表达待执->后){末.状态=判::停门;return 轮::终结;}
            表达件={};
            核=签发调度读取(域,入,*交.表达待执->后,表达件);
            if(核.状态!=判::就绪){末=核;return 轮::终结;}
            return 轮::交表达;
        }
        default:末.状态=判::内部不一致;return 轮::终结;
        }
    }

    void 执行(岗 位) noexcept {
        {
            std::lock_guard 持(锁);
            ++已入;
            变.notify_all();
        }
        for(;;){
            std::unique_lock 持(锁);
            变.wait(持,[&]{return 停 || 归属(当前,位);});
            if(停){++完成;变.notify_all();return;}
            const auto 步=当前;
            持.unlock();
            轮 后=轮::终结;
            try{后=办(步);}
            catch(const std::bad_alloc&){账->末次.状态=判::资源失败;}
            catch(...){账->末次.状态=判::内部不一致;}
            持.lock();
            账->最后阶段=static_cast<unsigned>(步);账->后继阶段=static_cast<unsigned>(后);
            if(后==轮::候许可 && !停)变.wait_for(持,std::chrono::milliseconds(100),[&]{return 停;});
            if(后==轮::挂起 && 再查 && !停){再查=false;后=轮::派父;}
            if(后==轮::待交往 && 步==轮::收子)有来话=true;
            if(!转收件(后) && (后==轮::挂起 || 后==轮::待交往) && 有来话 && !停){
                归位=后;有来话=false;后=轮::来话提示;
            }
            if(步==轮::采用本窗)当前确认.reset();
            当前=后;
            转确认();
            持.unlock();
            变.notify_all();
        }
    }
    void 回收() noexcept {
        {
            std::lock_guard 持(锁);
            if(停)return;
            停=true;
        }
        变.notify_all();
        const auto 数=static_cast<std::size_t>(std::count_if(线程.begin(),线程.end(),
            [](const auto& 项){return 项.joinable();}));
        bool 超时=false;
        if(数){
            std::unique_lock 守(锁);
            auto 齐=[&]{return 完成==数;};
            if(!变.wait_for(守,std::chrono::milliseconds(入.配置.线程停止回收等待毫秒),齐)){
                超时=true;
                // 超时不转移租约。保持现场直到真实完成，禁止 detach。
                变.wait(守,齐);
            }
        }
        for(auto& 项:线程)if(项.joinable())项.join();
        std::lock_guard 持(域.互斥);
        域.关闭=true;
        if(当前!=轮::终结 && 当前!=轮::挂起 && 当前!=轮::待交往)账->末次.状态=判::停门;
        if(超时){账->末次.状态=判::资源失败;账->末次.步骤=重构_结构步骤::交付;}
        账->已停收=true;
    }
    ~取得循环(){回收();}
};

重构_结构回执 新_任务管理线程类::绑定取得循环(const 重构_前驱环境& 环,const 重构_管理承接结果& 原,
    网页外设运行模块& 页,const 重构_方法登记环境& 法,
    const std::function<重构_结构回执()>& 复核,std::shared_ptr<取得循环>& 出) noexcept {
    using namespace 定键内部;
    return 受理<答>([&](答& 回){
        if(出 || !原.承接 || 原.承接->归属.任务!=环.定位.任务 ||
           原.承接->归属.建立需求!=环.入.完成服务 || &环.加工.分类!=&环.动){
            回.状态=判::引用冲突;return;
        }
        if(页.来话提示_ || 页.收件提示_){回.状态=判::重复;return;}
        auto 候选=std::make_shared<取得循环>(环,原,页,法);
        try{
            if(!复核){回.状态=判::未初始化;return;}
            if(!候选->绑定停门(复核)){回.状态=判::资源失败;return;}
            if(候选->首核.状态!=判::已读){回=std::move(候选->首核);return;}
        }catch(const std::system_error&){回.状态=判::资源失败;return;}
        页.确认提示_=[弱=std::weak_ptr<取得循环>(候选)](const 网页对话框目标& 目标){
            using 轮=取得循环::轮;
            auto 体=弱.lock();
            if(!体)return false;
            std::lock_guard 持(体->锁);
            if(体->停 || 体->当前==轮::未启 || 体->当前==轮::保段 ||
               体->当前==轮::待门 || 体->当前==轮::终结)return false;
            auto& 列=体->待确认;
            if(体->当前确认==目标 || std::find(列.begin(),列.end(),目标)!=列.end())return true;
            if(列.size()>=体->入.配置.自我线程邮箱容量)return false;
            列.push_back(目标);
            体->转确认();
            体->变.notify_all();
            return true;
        };
        // 只排入正式 O 的通知。收件事实须从设备所有者重新取得。
        页.收件提示_=[弱=std::weak_ptr<取得循环>(候选)](基础数据::稳定码 O) noexcept {
            if(auto 体=弱.lock()){
                std::lock_guard 持(体->锁);
                if(体->停 || 体->当前==取得循环::轮::终结)return false;
                auto& 列=体->到件;
                if(std::find(列.begin(),列.end(),O)!=列.end())return true;
                try{列.push_back(O);}catch(...){return false;}
                if(体->转收件(体->当前))体->变.notify_all();
                return true;
            }
            return false;
        };
        页.来话提示_=[弱=std::weak_ptr<取得循环>(候选)]() noexcept {
            using 轮=取得循环::轮;
            if(auto 体=弱.lock()){
                std::lock_guard 持(体->锁);
                if(体->停 || 体->当前==轮::终结)return;
                if(体->当前==轮::挂起 || 体->当前==轮::待交往){
                    体->归位=体->当前;体->当前=轮::来话提示;体->变.notify_all();
                }else 体->有来话=true;
            }
        };
        出=std::move(候选);
        回.状态=判::就绪;回.步骤=步::交付;
    });
}

重构_结构结论 新_任务管理线程类::准备取得调度(取得循环& 体) noexcept {
    using 判=重构_结构结论;
    using 轮=取得循环::轮;
    // 只由装配单一生命周期线程启动并收回，等待保段时不持有域锁。
    try{
        std::unique_lock 持(体.锁);
        if(体.停 || 体.当前!=轮::未启)return 判::停门;
        if(体.已入!=体.线程.size())return 判::未初始化;
        体.当前=轮::保段;
        体.变.notify_all();
        if(!体.变.wait_for(持,std::chrono::milliseconds(体.入.配置.线程进入等待毫秒),
            [&]{return 体.当前!=轮::保段 || 体.停;})){
            持.unlock();
            体.回收();
            return 判::资源失败;
        }
        if(体.停)return 判::停门;
        if(体.当前==轮::待门)return 判::就绪;
        return 体.账->已收段 ? 体.账->保段.状态 : 体.账->末次.状态;
    }catch(const std::system_error&){体.回收();return 判::资源失败;}
    catch(const std::bad_alloc&){体.回收();return 判::资源失败;}
    catch(...){体.回收();return 判::内部不一致;}
}

重构_结构结论 新_任务管理线程类::唤醒取得调度(取得循环& 体) noexcept {
    using 判=重构_结构结论;
    using 轮=取得循环::轮;
    std::lock_guard 持(体.锁);
    if(体.停 || 体.当前==轮::未启 || 体.当前==轮::保段 || 体.当前==轮::终结)return 判::停门;
    if(体.当前==轮::待门 || 体.当前==轮::挂起){
        体.当前=轮::派父;
        体.变.notify_all();
    }else if(体.当前==轮::待交往){
        体.归位=体.当前;体.当前=轮::来话提示;体.变.notify_all();
    }else 体.再查=true;
    return 判::就绪;
}
std::shared_ptr<const 重构_调度终结> 新_任务管理线程类::停止取得调度(取得循环& 体) noexcept {
    体.回收();
    return 体.账;
}
}
