#include "新_本能函数集.h"
#include "结构.任务承接.h"
#include "本能.询问声明.h"
#include "新_本能函数管理类.h"
#include "特征概念.定义材料.h"
#include "../核心/容错检查.h"
#include "本能交互.运行接口.h"
#include "../业务/本能需求.执行核心.h"
#include "../业务/字段询问.本能运行服务.h"
#include "../业务/初始化.本能声明.h"
#include "../业务/计数.本能运行服务.h"
#include "本能.登记名.h"
#include <stdexcept>
#include <array>
#include <limits>
#include <new>
#include <algorithm>
#include <utility>

namespace 海中鱼巣 {

重构_计数取材结果 新_本能函数集::核直接组成计数材料(const 重构_方法登记环境& 环,重构_需求类& 需,
    const 重构_双根服务& 根,const 普通应用配置& 配,const 重构_登记方法身份& M,
    const 重构_尝试绑定& 绑,const std::array<基础数据::稳定码,4>& 参,基础数据::变化组& 联) noexcept {
    using namespace 基础数据;
    using namespace 定键内部;
    return 受理<重构_计数取材结果>([&](重构_计数取材结果& 回){
        auto 拒=[&]{回.状态=判::引用冲突;};
        const auto& [工作,F,来源,主体]=参;
        if(M.编码==稳定码{} || !联.项.empty() || std::find(参.begin(),参.end(),稳定码{})!=参.end()){
            回.状态=判::输入非法;return;
        }
        if(工作==来源 || &环.场景!=&根.组成.场景 || &环.特征!=&根.组成.特征 ||
            &环.状态!=&根.组成.状态)return 拒();
        auto 读=核交首启声明(新本能函数登记名_计数,环,需,根,配,false,M);
        if(!读.信息){static_cast<答&>(回)=std::move(读);return;}
        if(!读.治理 || 读.信息->身份!=M.编码 || 读.信息->子项.empty())return 拒();
        const auto& 启=读.治理->各项[0];
        const auto& 位=读.信息->子项.front().子项;
        if(位.size()!=参.size() || 启.状态组.empty() || 启.值史.当前.特征.编码!=读.启用或状态特征 ||
            启.状态组.back().固定值!=启.值史.当前.当前值)return 拒();
        if(启.值史.当前.当前值!=重构_准确值载体{std::int64_t{1}}){回.状态=判::范围未开放;return;}
        auto 双=重构_双根初始化::联读(需,根,配,联);
        if(!双.信息){static_cast<答&>(回)=std::move(双);return;}
        if(双.信息->自我.身份.编码!=主体)return 拒();
        using 组合=重构_世界树变化组合;
        auto 量=组合::读取抽象工作量(环.库,根.存在,绑,根.组成,{工作},{F},联);
        if(!量.信息){static_cast<答&>(回)=std::move(量);return;}
        auto& 行=量.信息->front();
        if(位[1].引用.at(重构_登记栏::范围概念)!=行.类型根.编码)return 拒();
        auto 实=组合::读取直接组成全集(根.存在,绑,根.组成,{来源},联);
        if(!实.信息){static_cast<答&>(回)=std::move(实);return;}
        for(const auto& 子:实.信息->成员)if(子.子.编码==工作)return 拒();
        重构_计数前态 据{M.编码,启.状态组.back().状态.编码,参,{},std::move(行),std::move(*实.信息)};
        for(size_t i=0;i<位.size();++i)据.规格[i]=位[i].身份;
        回.信息.emplace(std::move(据));
        回.状态=判::已读;
    });
}

新本能函数本次条件结果对 新_本能函数集::分派语言分界本能(const 方法参数场景& 场景,
    新本能函数本次条件结果对 (新本能语言分界运行接口::*运行)(const 方法参数场景&),
    const wchar_t* 入口) noexcept {
    新本能函数本次条件结果对 返回;
    using 状态 = 新本能函数执行状态;
    const auto 用途 = 场景.用途();
    const auto 模拟 = 用途 == 新方法参数场景用途::模拟;
    if (!模拟 && 用途 != 新方法参数场景用途::登记 && 用途 != 新方法参数场景用途::执行) {
        返回.结果.状态 = 状态::参数不匹配;
        return 返回;
    }
    const auto 正式端口 = 模拟 ? std::shared_ptr<新本能语言分界运行接口>{} : 新_本能函数管理类::租用语言分界端口();
    auto* const 端口 = 模拟 ? 场景.获取语言分界运行接口() : 正式端口.get();
    if (!端口) {
        返回.结果.状态 = 模拟 ? 状态::参数不匹配 : 状态::依赖未装配;
        return 返回;
    }
    try {
        return ((*端口).*运行)(场景);
    } catch (const std::bad_alloc&) {
        // 正式执行按普通 W3 的零动作合同返回；已有 A 由运行端口保留。
        返回.结果.状态 = 用途 == 新方法参数场景用途::执行 ? 状态::入口拒绝 : 状态::资源失败;
        return 返回;
    } catch (const std::exception& 错误) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, 入口, L"语言分界本能工程异常。", 错误.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, 入口, L"未知语言分界本能工程异常。");
    }
}

新本能函数本次条件结果对 新_本能函数集::语言片段分词(const 方法参数场景& 场景) noexcept {
    return 分派语言分界本能(场景, &新本能语言分界运行接口::运行语言片段分词, L"语言片段分词");
}

新本能函数本次条件结果对 新_本能函数集::未登记片段建立或取得词条(const 方法参数场景& 场景) noexcept {
    return 分派语言分界本能(场景, &新本能语言分界运行接口::运行词条准入, L"未登记片段建立或取得词条");
}

新本能函数本次条件结果对 新_本能函数集::按归类材料挂接词条(const 方法参数场景& 场景) noexcept {
    新本能函数本次条件结果对 r;
    try {
        if (场景.用途() == 新方法参数场景用途::登记) {
            const auto port = 新_本能函数管理类::租用词条归类登记端口();
            const auto config = port ? port->读取登记材料() : std::nullopt;
            if (!config) { r.结果.状态 = 新本能函数执行状态::依赖未装配; return r; }
            if (!场景.全部角色绑定().empty()) { r.结果.状态 = 新本能函数执行状态::参数不匹配; return r; }
            const auto& c = *config;
            const std::array ids{c.词条全域,c.通用存在范围,c.正式概念全域,c.挂接特征类型,
                c.归类范围.材料范围,c.归类范围.明确材料范围,c.归类范围.目标词条FT,c.归类范围.采用概念FT};
            if (std::any_of(ids.begin(),ids.end(),[](基础数据::稳定码 n) { return (n == 基础数据::稳定码{}); }))
                throw std::logic_error("word classification registration configuration incomplete");
            std::vector<新方法有序参数规格> specs{
                {1,新方法参数信息类型::词条,c.词条全域,{c.挂接特征类型},0},
                {2,新方法参数信息类型::特征,c.挂接特征类型,{},1},
                {3,新方法参数信息类型::存在,c.归类范围.材料范围,{},0},
                {4,新方法参数信息类型::存在,c.通用存在范围,{},0}};
            for (auto& spec : specs) spec = 整理有序参数规格(std::move(spec));
            新方法知识建立请求 q;
            q.作用域 = 新方法作用域::普通世界;
            q.实现方式 = 新方法实现方式::本能;
            q.行为 = 新方法行为::改变;
            q.方法头.作用存在概念组 = {c.词条全域};
            q.方法头.涉及特征类型概念组 = 有序规格涉及特征类型(specs);
            q.方法头.可能结果概念组 = {c.正式概念全域};
            q.登记结果组 = {{1,std::nullopt,c.挂接特征类型}};
            新方法初始必要条件定义 necessary;
            necessary.条件.关系规则 = 新方法项关系规则::全部成立;
            for (const auto& spec : specs) {
                新方法参数规格 parameter;
                parameter.有序规格 = spec;
                q.参数规格组.push_back(std::move(parameter));
                if (spec.信息类型 == 新方法参数信息类型::特征) continue;
                新方法条件项定义 object;
                object.参数序号 = spec.序号;
                object.存在概念节点 = spec.范围概念节点;
                necessary.条件.条件项组.push_back(std::move(object));
                for (const auto FT : spec.必需特征类型组) {
                    新方法条件项定义 feature;
                    feature.参数序号 = spec.序号;
                    feature.特征类型概念节点 = FT;
                    necessary.条件.条件项组.push_back(std::move(feature));
                }
            }
            q.初始必要条件 = std::move(necessary);
            const 新方法参数关系 target{新方法参数关系种类::内容引用参数,3,1,{c.归类范围.目标词条FT}};
            q.初始模拟关系组 = {target};
            新方法执行分支定义 branch;
            branch.必要条件.关系规则 = 新方法项关系规则::全部成立;
            新方法条件项定义 material;
            material.参数序号 = 3;
            material.引用内容条件 = 新方法引用内容条件{{},c.归类范围.明确材料范围,新方法内容作用点::参数自身};
            branch.必要条件.条件项组.push_back(std::move(material));
            branch.必要条件.参数关系组.push_back(target);
            q.执行分支组.push_back(std::move(branch));
            const auto registered = port->确保方法登记(q);
            r.结果.状态 = registered.方法节点 ? 新本能函数执行状态::已按合同返回 : 新本能函数执行状态::参数不匹配;
            return r;
        }

        auto* runtime = 场景.获取词条归类运行接口();
        if (!runtime) throw std::logic_error("word classification runtime was not supplied with parameters");
        const auto wait = [&](新词条归类运行状态 state,std::vector<基础数据::稳定码> dependencies) {
            if (state != 新词条归类运行状态::条件未具备 && state != 新词条归类运行状态::需重新组织
                && state != 新词条归类运行状态::已停止)
                throw std::logic_error("word classification provider returned a state from another stage");
            r.结果.词条归类处置 = 新词条归类运行处置{state,std::move(dependencies)};
            r.结果.状态 = state == 新词条归类运行状态::已停止 ? 新本能函数执行状态::工程停止
                : r.结果.动作动态节点 ? 新本能函数执行状态::异步已受理 : 新本能函数执行状态::条件未具备;
            if (r.结果.动作动态节点) {
                r.结果.动作阶段 = 新本能函数动作阶段::部分执行;
                r.结果.结果取得状态 = 新本能函数结果取得状态::待取得;
            }
        };
        auto action = runtime->开始或取得归类动作(场景);
        r.条件.执行分支节点 = 场景.执行分支节点();
        if (action.动作) {
            if (!action.实际条件 || !action.实际输入)
                throw std::logic_error("word classification action lacks its actual conditions or input");
            r.条件 = std::move(*action.实际条件);
            r.结果.词条归类实际输入 = std::move(action.实际输入);
            r.结果.动作动态节点 = action.动作;
            r.结果.动作阶段 = 新本能函数动作阶段::已进入动作;
        }
        if (action.状态 != 新词条归类运行状态::已就绪) {
            wait(action.状态,std::move(action.变化依赖节点组));
            return r;
        }
        if (!r.结果.动作动态节点) throw std::logic_error("ready word classification invocation has no action");
        auto result = runtime->提交或取得归类结果(场景);
        if (result.状态 != 新词条归类运行状态::已完成) {
            if (result.回执) throw std::logic_error("unfinished word classification returned a completed receipt");
            wait(result.状态,std::move(result.变化依赖节点组));
            return r;
        }
        if (!result.回执 || result.回执->动作 != *r.结果.动作动态节点
            || result.回执->实际输入 != *r.结果.词条归类实际输入)
            throw std::logic_error("word classification completion lacks its original action receipt");
        r.结果.词条归类 = std::move(result.回执);
        if (r.结果.词条归类->新状态) r.结果.已形成状态节点组.push_back(*r.结果.词条归类->新状态);
        if (r.结果.词条归类->变化动态) r.结果.已形成动态节点组.push_back(*r.结果.词条归类->变化动态);
        r.结果.建议观察特征节点组 = {r.结果.词条归类->实际输入.挂接特征};
        r.结果.状态 = 新本能函数执行状态::已按合同返回;
        r.结果.动作阶段 = 新本能函数动作阶段::已按函数合同返回;
        r.结果.结果取得状态 = 新本能函数结果取得状态::已取得;
        return r;
    } catch (const std::exception& error) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按归类材料挂接词条",L"归类登记或调用工程异常，保留已发生事实。",error.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按归类材料挂接词条",L"归类登记或调用未知工程异常，保留已发生事实。");
    }
}

新本能函数本次条件结果对 新_本能函数集::查词典(const 方法参数场景& 场景) noexcept {
    新本能函数本次条件结果对 r;
    try {
        if (场景.用途() == 新方法参数场景用途::登记) {
            const auto port = 新_本能函数管理类::租用词典登记端口();
            const auto config = port ? port->读取登记材料() : std::nullopt;
            if (!config) { r.结果.状态 = 新本能函数执行状态::依赖未装配; return r; }
            if (!场景.全部角色绑定().empty()) {
                r.结果.状态 = 新本能函数执行状态::参数不匹配; return r;
            }
            新方法知识建立请求 q;
            q.作用域 = 新方法作用域::普通世界;
            q.实现方式 = 新方法实现方式::本能;
            q.行为 = 新方法行为::读取;
            std::vector<新方法有序参数规格> specs{
                {1, 新方法参数信息类型::词条, config->词条全域, {config->材料特征类型}, 0},
                {2, 新方法参数信息类型::特征, config->材料特征类型, {}, 1},
                {3, 新方法参数信息类型::存在, config->通用存在范围,
                    {config->来源包特征类型, config->外设场景标识类型}, 0},
                {4, 新方法参数信息类型::存在, config->通用存在范围, {}, 0},
                {5, 新方法参数信息类型::特征, config->来源包特征类型, {}, 3},
                {6, 新方法参数信息类型::特征, config->外设场景标识类型, {}, 3}};
            for (auto& spec : specs) spec = 整理有序参数规格(std::move(spec));
            q.方法头.作用存在概念组 = {config->词条全域};
            q.方法头.涉及特征类型概念组 = 有序规格涉及特征类型(specs);
            q.方法头.可能结果概念组 = {config->词典材料全域};
            q.登记结果组 = {{1, std::nullopt, config->材料特征类型}};
            for (const auto& spec : specs) {
                新方法参数规格 parameter;
                parameter.有序规格 = spec;
                q.参数规格组.push_back(std::move(parameter));
            }
            新方法初始必要条件定义 necessary;
            necessary.条件.关系规则 = 新方法项关系规则::全部成立;
            for (const auto& spec : specs) {
                if (spec.信息类型 == 新方法参数信息类型::特征) continue;
                新方法条件项定义 object;
                object.参数序号 = spec.序号;
                object.存在概念节点 = spec.范围概念节点;
                necessary.条件.条件项组.push_back(std::move(object));
                for (const auto ft : spec.必需特征类型组) {
                    新方法条件项定义 feature;
                    feature.参数序号 = spec.序号;
                    feature.特征类型概念节点 = ft;
                    necessary.条件.条件项组.push_back(std::move(feature));
                }
            }
            q.初始必要条件 = std::move(necessary);
            新方法执行分支定义 branch;
            branch.必要条件.关系规则 = 新方法项关系规则::全部成立;
            for (const auto ft : {config->来源包特征类型, config->外设场景标识类型}) {
                新方法条件项定义 item;
                item.参数序号 = 3;
                item.特征类型概念节点 = ft;
                item.特征值域概念节点 = ft;
                branch.必要条件.条件项组.push_back(std::move(item));
            }
            q.执行分支组.push_back(std::move(branch));
            const auto method = port->确保方法登记(q);
            r.结果.状态 = method.方法节点 ? 新本能函数执行状态::已按合同返回
                : 新本能函数执行状态::参数不匹配;
            return r;
        }

        auto* runtime = 场景.获取词典运行接口();
        if (!runtime) throw std::logic_error("dictionary runtime was not supplied with parameters");
        // 预读不成为历史输入，也不证明尚未发生A。开始口先恢复原A，再决定能否新建。
        const auto input = runtime->读取查阅输入(场景);
        switch (input.状态) {
        case 新词典运行状态::已就绪:
        case 新词典运行状态::条件未具备:
        case 新词典运行状态::需重新组织:
        case 新词典运行状态::已停止: break;
        default: throw std::logic_error("dictionary input provider returned an engineering failure");
        }
        auto action = runtime->开始或取得查阅动作(场景);
        r.条件.执行分支节点 = 场景.执行分支节点();
        if (action.动作) {
            if (!action.实际条件 || !action.实际输入)
                throw std::logic_error("dictionary action has no actual input or conditions");
            r.条件 = std::move(*action.实际条件);
            r.结果.词典实际输入 = std::move(action.实际输入);
            r.结果.动作动态节点 = action.动作;
            r.结果.动作阶段 = 新本能函数动作阶段::已进入动作;
        }
        const auto stopOrWait = [&](新词典运行状态 state,
            std::vector<新词典学习缺口> gaps, std::vector<基础数据::稳定码> dependencies,
            std::optional<新词典推进收束原因> reason) {
            if (state == 新词典运行状态::已停止) reason = 新词典推进收束原因::主动停止;
            r.结果.词典运行处置 = 新本能词典运行处置{state, std::move(gaps), std::move(dependencies), reason};
            if (state == 新词典运行状态::已停止) r.结果.状态 = 新本能函数执行状态::工程停止;
            else if (state == 新词典运行状态::条件未具备 || state == 新词典运行状态::需重新组织)
                r.结果.状态 = r.结果.动作动态节点 ? 新本能函数执行状态::异步已受理
                    : 新本能函数执行状态::条件未具备;
            else throw std::logic_error("dictionary action or continuation returned an engineering failure");
            if (r.结果.动作动态节点) {
                r.结果.动作阶段 = 新本能函数动作阶段::部分执行;
                if (r.结果.结果取得状态 != 新本能函数结果取得状态::已取得)
                    r.结果.结果取得状态 = 新本能函数结果取得状态::待取得;
            }
        };
        if (action.状态 != 新词典运行状态::已就绪) {
            stopOrWait(action.状态, std::move(action.缺口组), std::move(action.变化依赖节点组), {});
            return r;
        }
        if (!r.结果.动作动态节点) throw std::logic_error("ready dictionary invocation has no action");
        for (;;) {
            // 提供者在阶段边界响应停止；不在此提前丢弃已经发表的查询/采用回执。
            auto progress = runtime->推进本次查阅(场景);
            if (progress.回执) {
                r.结果.词典读取 = std::move(progress.回执);
                const auto& receipt = *r.结果.词典读取;
                r.结果.已形成状态节点组.clear();
                r.结果.已形成动态节点组.clear();
                if (receipt.本次形成新状态 && receipt.后状态)
                    r.结果.已形成状态节点组.push_back(*receipt.后状态);
                if (receipt.变化动态) r.结果.已形成动态节点组.push_back(*receipt.变化动态);
                r.结果.结果取得状态 = receipt.采用阶段 == 新词典材料采用阶段::已采用
                    ? 新本能函数结果取得状态::已取得 : 新本能函数结果取得状态::待取得;
            }
            if (progress.状态 == 新词典运行状态::已推进) {
                // 任务在已发布阶段边界交回工作线程。无任务 X 的直接调用自行推进。
                if (!新_本能函数管理类::读取本次执行实例(场景)) continue;
                r.结果.词典运行处置=新本能词典运行处置{progress.状态,
                    std::move(progress.缺口组),std::move(progress.变化依赖节点组),progress.收束原因};
                r.结果.状态=新本能函数执行状态::异步已受理;
                r.结果.动作阶段=新本能函数动作阶段::部分执行;
                if (r.结果.结果取得状态!=新本能函数结果取得状态::已取得)
                    r.结果.结果取得状态=新本能函数结果取得状态::待取得;
                return r;
            }
            if (progress.状态 == 新词典运行状态::已收束) {
                if (!r.结果.词典读取 && !progress.收束原因)
                    throw std::logic_error("dictionary completion has neither receipt nor termination reason");
                r.结果.词典运行处置 = 新本能词典运行处置{progress.状态,
                    std::move(progress.缺口组), std::move(progress.变化依赖节点组), progress.收束原因};
                r.结果.状态 = 新本能函数执行状态::已按合同返回;
                r.结果.动作阶段 = 新本能函数动作阶段::已按函数合同返回;
                if (r.结果.结果取得状态 != 新本能函数结果取得状态::已取得)
                    r.结果.结果取得状态 = 新本能函数结果取得状态::未取得;
                return r;
            }
            stopOrWait(progress.状态, std::move(progress.缺口组), std::move(progress.变化依赖节点组), progress.收束原因);
            return r;
        }
    } catch (const std::exception& error) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查词典", L"词典登记或调用工程异常；保留已发生事实。", error.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查词典", L"词典登记或调用未知工程异常；保留已发生事实。");
    }
}

新方法知识建立请求 新_本能函数集::补全指定需求声明(const 新服务对象新需求配置& c) {
    新方法知识建立请求 q;
    q.作用域=新方法作用域::内部治理;
    q.实现方式=新方法实现方式::本能;
    q.行为=新方法行为::读取;
    q.方法头.作用存在概念组={c.需求身份概念};
    q.方法头.可能结果概念组={c.完整被认知需求概念};
    新方法参数规格 D;
    D.有序规格=新方法有序参数规格{1,新方法参数信息类型::存在,c.需求身份概念,{},0};
    q.参数规格组.push_back(std::move(D));
    新方法条件项定义 身份;
    身份.参数序号=1;
    身份.存在概念节点=c.需求身份概念;
    auto& 初始=q.初始必要条件.emplace().条件;
    初始.关系规则=新方法项关系规则::全部成立;
    初始.条件项组.push_back(std::move(身份));
    新方法条件项定义 内容;
    内容.参数序号=1;
    内容.引用内容条件=新方法引用内容条件{{},c.完整被认知需求概念,新方法内容作用点::参数自身,false};
    auto& 分支=q.执行分支组.emplace_back().必要条件;
    分支.关系规则=新方法项关系规则::全部成立;
    分支.条件项组.push_back(std::move(内容));
    return q;
}

bool 新_本能函数集::核同补全指定需求声明(const 新方法信息& m,const 新方法知识建立请求& q) {
    return !m.来源方法节点 && !m.实例根节点 && m.启用状态==新方法启用状态::启用
        && m.本能函数登记名==新本能函数登记名_补全指定需求
        && m.作用域==q.作用域 && m.实现方式==q.实现方式 && m.行为==q.行为
        && m.方法头==q.方法头 && m.参数规格组==q.参数规格组 && m.登记结果组.empty()
        && m.初始必要条件==q.初始必要条件 && m.初始模拟关系组.empty()
        && m.初始模拟输入方案组.empty() && m.初始模拟事件参数组.empty()
        && m.执行分支组.size()==1 && m.执行分支组.front().定义==q.执行分支组.at(0);
}

// 5380 §3.10。两类调用都只交付实际必要栏，不用结构次序推断子任务。
namespace {
std::optional<std::uint32_t> 必要载荷栏(bool 方向,bool 值,bool 缺方向,bool 缺域) noexcept {
    if(方向 && 缺方向)return 先天特征类型槽::目标方向;
    if(值 && 缺域)return 先天特征类型槽::目标域;
    // 是否可询问由任务筹办按取材、在途与答义能力另核。
    return {};
}
}
std::optional<std::uint32_t> 新_本能函数集::补全指定需求必要字段(const 新部分服务要求目标& t) noexcept {
    if (!t.目标存在节点 || !t.目标特征类型概念节点) return {};
    if (!t.目标形式) return 先天特征类型槽::需求目标形式;
    return 必要载荷栏(*t.目标形式==新需求目标形式::变化方向,*t.目标形式==新需求目标形式::值,
        !t.目标变化方向,!t.目标值域概念节点);
}
std::optional<std::uint32_t> 新_本能函数集::补全指定需求必要字段(const 重构_答后复核& t) noexcept {
    if(t.原需求==基础数据::稳定码{} || t.回答==基础数据::稳定码{})return {};
    auto 栏=必要载荷栏(t.形式==重构_目标形式::变化方向,t.形式==重构_目标形式::值,t.缺方向,t.缺域);
    if(!栏 && t.形式==重构_目标形式::值 && t.缺比较)return 先天特征类型槽::目标比较;
    return 栏;
}

新本能函数本次条件结果对 新_本能函数集::补全指定需求(const 方法参数场景& 场景) noexcept {
    using S=新本能函数执行状态;
    新本能函数本次条件结果对 r;
    try {
        if (场景.用途()==新方法参数场景用途::模拟) return r;
        const auto 端口=新_本能函数管理类::租用服务对象新需求端口();
        if (!端口) { r.结果.状态=S::依赖未装配; return r; }
        if (场景.用途()==新方法参数场景用途::执行) return 端口->读取补全指定需求(场景);
        if (场景.用途()!=新方法参数场景用途::登记 || !场景.全部角色绑定().empty()) return r;
        const auto c=端口->读取登记材料();
        if (!c) { r.结果.状态=S::依赖未装配; return r; }
        const auto m=端口->确保补全指定需求登记(补全指定需求声明(*c));
        if (m.方法节点) r.结果.状态=S::已按合同返回;
        else if (m.状态==新方法操作状态::资源失败) r.结果.状态=S::资源失败;
        return r;
    } catch (const std::bad_alloc&) { r.结果.状态=S::资源失败; return r; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"补全指定需求",L"方法声明或只读复核异常。"); }
}

新本能函数本次条件结果对 新_本能函数集::获取服务对象新需求(
    const 方法参数场景& 场景) noexcept {
    新本能函数本次条件结果对 运行;
    try {
        if(场景.用途()!=新方法参数场景用途::登记) {
            auto* 操作=场景.获取需求运行接口();
            if(!操作)throw std::logic_error("demand operation provider was not supplied with parameters");
            return 执行服务对象新需求核心(场景,*操作);
        }
        const auto 端口=新_本能函数管理类::租用服务对象新需求端口();
        if(!端口)throw std::logic_error("demand declaration provider unavailable");
        const auto 配置 = 端口->读取登记材料();
        if (!配置) { 运行.结果.状态 = 新本能函数执行状态::依赖未装配; return 运行; }
        新方法知识建立请求 声明;
        声明.作用域 = 新方法作用域::普通世界;
        声明.实现方式 = 新方法实现方式::本能;
        声明.行为 = 新方法行为::改变;
        // R97：1人类{对象需求}、2对象需求特征/1、3需求身份{}。
        const auto 规格 = 服务对象新需求有序规格(*配置);
        声明.方法头.作用存在概念组 = {配置->人类概念节点};
        声明.方法头.涉及特征类型概念组 = 有序规格涉及特征类型(规格);
        声明.方法头.可能结果概念组 = {配置->完整被认知需求概念};
        // 登记结果组（R110，5380 §3.5）：参数1（人类）的对象需求特征。
        声明.登记结果组 = {{1, std::nullopt, 规格.at(1).范围概念节点}};
        for (const auto& 项 : 规格) {
            新方法参数规格 参数;
            参数.有序规格 = 项;
            声明.参数规格组.push_back(std::move(参数));
        }
        声明.初始模拟关系组 = {};
        新方法初始必要条件定义 必要;
        必要.条件.关系规则 = 新方法项关系规则::全部成立;
        新方法条件项定义 对象;
        对象.参数序号 = 1;
        对象.存在概念节点 = 配置->人类概念节点;
        必要.条件.条件项组.push_back(std::move(对象));
        声明.初始必要条件 = std::move(必要);
        const auto 登记 = 端口->确保方法登记(声明);
        if (!登记.方法节点) { 运行.结果.状态 = 新本能函数执行状态::入口拒绝; return 运行; }
        运行.结果.状态 = 场景.全部角色绑定().empty()
            ? 新本能函数执行状态::已按合同返回 : 新本能函数执行状态::参数不匹配;
        return 运行;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"获取服务对象新需求", L"新本能登记或执行工程异常。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"获取服务对象新需求", L"新本能登记或执行未知工程异常。");
    }
}

namespace {
// 模拟样例零动作判定（R122）：返回入口拒绝或目标已满足时本能按合同不执行；空表示入口要求满足。
using 模拟零动作判定 = std::optional<新本能函数执行状态> (*)(const 方法参数场景&, 新本能交互运行接口&);
// 仅条件模拟返回（5370 §5.3，R96）：核验参数形状，记录条件实参（特征当前值），不进入动作，结果未取得。
// R122：先按样例世界做与真实路径一致的零动作判定（入口拒绝 / 目标已满足），只有入口要求满足而模拟执行不了时
// 才返回仅条件（已按合同返回 + 未取得）。
新本能函数本次条件结果对 仅条件模拟返回(const 方法参数场景& 场景,
    const std::vector<新方法参数信息类型>& 类型组, 模拟零动作判定 零动作判定 = nullptr) {
    新本能函数本次条件结果对 运行;
    运行.结果.状态 = 新本能函数执行状态::参数不匹配;
    auto* 后端 = 场景.获取交互运行接口();
    if (!后端) { 运行.结果.状态 = 新本能函数执行状态::依赖未装配; return 运行; }
    if (场景.全部角色绑定().size() != 类型组.size()) return 运行;
    for (std::uint32_t i = 0; i < 类型组.size(); ++i) {
        const auto* p = 场景.查询参数(i + 1);
        if (!p || p->信息类型 != 类型组[i] || (p->信息节点 == 基础数据::稳定码{})) return 运行;
    }
    if (零动作判定) if (const auto 不执行 = 零动作判定(场景, *后端)) {
        // 零动作：未进入动作、未取得，不记录条件实参（与真实路径入口拒绝/目标已满足返回一致）。
        运行.结果.状态 = *不执行;
        运行.结果.动作阶段 = 新本能函数动作阶段::未进入动作;
        运行.结果.结果取得状态 = 新本能函数结果取得状态::未取得;
        return 运行;
    }
    运行.条件.执行分支节点 = 场景.执行分支节点();
    for (const auto& 项 : 场景.全部角色绑定()) {
        新本能函数条件角色材料 条件;
        条件.有序引用 = 项.有序引用; 条件.世界场景节点 = 项.世界场景节点;
        if (项.有序引用 && 项.有序引用->信息类型 == 新方法参数信息类型::特征) {
            const auto F = 后端->读取交互者(项.有序引用->信息节点);
            if (!F) return 运行;
            条件.实际特征组.push_back({F->节点, F->当前值});
        }
        运行.条件.参数角色组.push_back(std::move(条件));
    }
    运行.结果.状态 = 新本能函数执行状态::已按合同返回;
    运行.结果.动作阶段 = 新本能函数动作阶段::未进入动作;
    运行.结果.结果取得状态 = 新本能函数结果取得状态::未取得;
    return 运行;
}

// 特征参数当前值是否引用指定存在（样例世界读取）。
bool 模拟特征引用(新本能交互运行接口& 后端, 基础数据::稳定码 特征, 基础数据::稳定码 存在) {
    const auto F = 后端.读取交互者(特征);
    return F && F->当前值 == std::optional<新特征准确值>{新特征准确值{存在}};
}
// 进入场景（与真实路径一致）：自我即目标、或自我已在目标场景 → 入口拒绝。
std::optional<新本能函数执行状态> 进入场景模拟零动作判定(const 方法参数场景& 场景, 新本能交互运行接口& 后端) {
    const auto 自我 = 场景.查询参数(1)->信息节点, F = 场景.查询参数(2)->信息节点, 目标 = 场景.查询参数(3)->信息节点;
    if (自我 == 目标 || 模拟特征引用(后端, F, 目标)) return 新本能函数执行状态::入口拒绝;
    return std::nullopt;
}
// 获取服务对象 v5（与真实路径一致）：交互对象（参数5）等于自我 → 入口拒绝；参与交互者（参数4）、
// 自我.交互者（参数6）未引用参数5（初始模拟关系与执行分支必要条件不成立）→ 入口拒绝；
// 服务对象（参数2）已引用参数5 → 目标已满足（5380 §2.4）。
std::optional<新本能函数执行状态> 获取服务对象模拟零动作判定(const 方法参数场景& 场景, 新本能交互运行接口& 后端) {
    const auto 参 = [&](std::uint32_t i) { return 场景.查询参数(i)->信息节点; };
    if (参(5) == 参(1) || !模拟特征引用(后端, 参(4), 参(5)) || !模拟特征引用(后端, 参(6), 参(5)))
        return 新本能函数执行状态::入口拒绝;
    if (模拟特征引用(后端, 参(2), 参(5))) return 新本能函数执行状态::目标已满足;
    return std::nullopt;
}
}


新本能函数本次条件结果对 新_本能函数集::模拟通用询问(const 方法参数场景& 场景) noexcept {
    using P=新方法参数信息类型;
    using S=新本能函数执行状态;
    新本能函数本次条件结果对 拒绝;
    拒绝.结果.状态=S::入口拒绝;
    if(场景.隔离条件_){
        using 码=基础数据::稳定码;
        const auto& 样=*场景.隔离条件_;
        if(场景.用途()!=新方法参数场景用途::模拟 || 样.方法==码{} || 样.分支==码{} ||
           样.方法==样.分支 || 样.位置.size()!=通用询问原据::规格.size() ||
           样.字段==码{} || 样.查询范围==码{} || !样.被问需求 ||
           样.询问者!=样.实例[1] || 样.受询者!=样.实例[2] || 样.需求主体!=样.受询者)return 拒绝;
        for(std::size_t i=0;i<样.实例.size();++i){
            if(!样.实例[i] || 样.实例[i]==样.被问需求)return 拒绝;
            for(std::size_t j=0;j<i;++j)if(样.实例[j]==样.实例[i])return 拒绝;
        }
        for(const auto& 位:通用询问原据::规格){
            const auto& 项=样.位置[位.序号-1];
            if(项.序号!=位.序号 || 项.规格==码{} || 项.类型==码{} || 项.范围==码{} ||
               项.分支必核!=位.分支必核 || 项.类型!=样.位置[0].类型 ||
               位.需求范围!=(项.范围==样.位置[0].范围) ||
               (!位.需求范围 && 项.范围!=样.位置[1].范围))return 拒绝;
            for(std::size_t i=0;i+1<位.序号;++i)if(样.位置[i].规格==项.规格)return 拒绝;
        }
        新本能函数本次条件结果对 运行;
        运行.条件.本次模拟条件=样;
        运行.结果.状态=S::已按合同返回;
        运行.结果.动作阶段=新本能函数动作阶段::未进入动作;
        运行.结果.结果取得状态=新本能函数结果取得状态::未取得;
        return 运行;
    }
    if (!场景.执行分支节点()) return 拒绝;
    try {
        return 仅条件模拟返回(场景,{P::存在,P::存在,P::存在});
    } catch (const std::bad_alloc&) { 拒绝.结果.状态=S::资源失败; return 拒绝; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"模拟通用询问",L"条件实参读取异常。"); }
}

// 通用本能“进入场景”（6220 §2，R94/R95）：1自我、2自我的“所在场景”特征、3目标场景。
新本能函数本次条件结果对 新_本能函数集::进入场景(const 方法参数场景& 场景) noexcept {
    新本能函数本次条件结果对 运行;
    运行.结果.状态 = 新本能函数执行状态::参数不匹配;
    if (场景.用途() == 新方法参数场景用途::任务贡献治理) return 运行;
    // 进入场景在模拟中不迁移（本地迁移未实现）：只记录条件实参，结果未取得（R96）。
    if (场景.用途() == 新方法参数场景用途::模拟) {
        try { return 仅条件模拟返回(场景, {新方法参数信息类型::存在, 新方法参数信息类型::特征,
            新方法参数信息类型::存在}, &进入场景模拟零动作判定); }
        catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"进入场景模拟", L"条件实参读取异常。"); }
    }
    const auto 端口 = 新_本能函数管理类::租用进入场景端口();
    if (!端口) { 运行.结果.状态 = 新本能函数执行状态::依赖未装配; return 运行; }
    try {
        const auto 配置 = 端口->读取登记配置();
        if (!配置) { 运行.结果.状态 = 新本能函数执行状态::依赖未装配; return 运行; }
        新方法知识建立请求 声明;
        声明.作用域 = 新方法作用域::普通世界;
        声明.实现方式 = 新方法实现方式::本能;
        声明.行为 = 新方法行为::改变;
        // R97：1自我{所在场景}、2所在场景特征/1、3目标场景{}。
        const std::vector<新方法有序参数规格> 规格{
            {1, 新方法参数信息类型::存在, 配置->自我概念, {配置->所在场景类型}, 0},
            {2, 新方法参数信息类型::特征, 配置->所在场景类型, {}, 1},
            {3, 新方法参数信息类型::存在, 配置->通用存在概念, {}, 0}};
        声明.方法头.作用存在概念组 = {配置->自我概念};
        声明.方法头.涉及特征类型概念组 = 有序规格涉及特征类型(规格);
        声明.方法头.可能结果概念组 = {配置->所在场景类型};
        // 登记结果组（R110，5380 §3.1）：参数1（自我）的所在场景。
        声明.登记结果组 = {{1, std::nullopt, 配置->所在场景类型}};
        for (const auto& 项 : 规格) {
            新方法参数规格 p;
            p.有序规格 = 项;
            声明.参数规格组.push_back(std::move(p));
        }
        声明.初始模拟关系组 = {{新方法参数关系种类::不同, 1, 3}};
        const auto 登记 = 端口->确保方法登记(声明);
        if (!登记.方法节点) return 运行;
        if (场景.用途() == 新方法参数场景用途::登记) {
            运行.结果.状态 = 场景.全部角色绑定().empty()
                ? 新本能函数执行状态::已按合同返回 : 新本能函数执行状态::参数不匹配;
            return 运行;
        }
        if (const auto X = 新_本能函数管理类::读取本次执行实例(场景))
            return 端口->执行任务(场景, *X);
        运行.结果.状态 = 新本能函数执行状态::入口拒绝;
        return 运行;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"进入场景本能", L"声明或执行入口异常。");
    }
}

namespace {
// 获取交互者 / 获取服务对象共用：真实外设监听与概念归入不能重定向到模拟信息（R96口径），模拟只记录条件实参。
template<class 端口类型>
新本能函数本次条件结果对 执行服务对象族本能(const 方法参数场景& 场景, bool 交互者,
    const wchar_t* 入口, const 端口类型& 端口) noexcept {
    新本能函数本次条件结果对 运行;
    运行.结果.状态 = 新本能函数执行状态::参数不匹配;
    if (场景.用途() == 新方法参数场景用途::模拟) {
        try {
            return 交互者 ? 仅条件模拟返回(场景, {})
                : 仅条件模拟返回(场景, {新方法参数信息类型::存在, 新方法参数信息类型::特征, 新方法参数信息类型::存在,
                    新方法参数信息类型::特征, 新方法参数信息类型::存在, 新方法参数信息类型::特征},
                    &获取服务对象模拟零动作判定);
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,入口,L"模拟条件实参读取异常。");
        }
    }
    if (场景.用途() == 新方法参数场景用途::任务贡献治理) return 运行;
    if (!端口) { 运行.结果.状态 = 新本能函数执行状态::依赖未装配; return 运行; }
    try {
        const auto 配置 = 端口->读取登记材料();
        if (!配置) { 运行.结果.状态 = 新本能函数执行状态::依赖未装配; return 运行; }
        const auto& 定义 = *配置;
        新方法知识建立请求 声明;
        声明.作用域 = 新方法作用域::普通世界;
        声明.实现方式 = 新方法实现方式::本能;
        声明.行为 = 新方法行为::改变;
        const auto 规格 = 交互者 ? 获取交互者有序规格(定义) : 获取服务对象有序规格(定义);
        声明.方法头.作用存在概念组 = {定义.自我概念节点};
        // 获取交互者无参数：涉及特征类型直接声明为交互者类型（供按目标特征类型召回）。
        声明.方法头.涉及特征类型概念组 = 交互者 ? std::vector<基础数据::稳定码>{定义.交互者特征类型节点} : 有序规格涉及特征类型(规格);
        声明.方法头.可能结果概念组 = {交互者 ? 定义.交互者特征类型节点 : 定义.服务对象特征类型节点};
        // 登记结果组（R110，5380 §3.3/§3.4）：获取交互者不依附参数，作用对象为自我；获取服务对象为参数1（自我）。
        if (交互者) 声明.登记结果组 = {{0, 定义.自我概念节点, 定义.交互者特征类型节点}};
        else 声明.登记结果组 = {{1, std::nullopt, 定义.服务对象特征类型节点}};
        for (const auto& 项 : 规格) {
            新方法参数规格 参数;
            参数.有序规格 = 项;
            声明.参数规格组.push_back(std::move(参数));
        }
        // 获取交互者无参数、无条件：不设关系、初始必要条件与执行分支。
        if (!交互者) {
            声明.初始模拟关系组 = 获取服务对象初始模拟关系();
            声明.初始必要条件 = 获取服务对象初始必要条件(定义);
            声明.执行分支组.push_back(获取服务对象执行分支(定义));
        }
        const auto 登记 = 交互者 ? 端口->确保交互者方法登记(声明) : 端口->确保方法登记(声明);
        if (!登记.方法节点) return 运行;
        if (场景.用途() == 新方法参数场景用途::登记) {
            if (!场景.全部角色绑定().empty()) return 运行;
            运行.结果.状态 = 新本能函数执行状态::已按合同返回;
            return 运行;
        }
        const auto 执行 = 新_本能函数管理类::读取本次执行实例(场景);
        if (!执行 || 场景.方法节点() != *登记.方法节点) return 运行;
        return 交互者 ? 端口->执行交互者任务(场景, *执行) : 端口->执行任务(场景, *执行);
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, 入口, L"本能观察异常。", 异常.what());
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, 入口, L"本能观察未知异常。"); }
}
} // namespace
新本能函数本次条件结果对 新_本能函数集::获取交互者(const 方法参数场景& 场景) noexcept {
    return 执行服务对象族本能(场景, true, L"获取交互者",
        场景.用途() == 新方法参数场景用途::模拟 ? decltype(新_本能函数管理类::租用服务对象获取端口()){}
            : 新_本能函数管理类::租用服务对象获取端口());
}
新本能函数本次条件结果对 新_本能函数集::获取服务对象(const 方法参数场景& 场景) noexcept {
    return 执行服务对象族本能(场景, false, L"获取服务对象",
        场景.用途() == 新方法参数场景用途::模拟 ? decltype(新_本能函数管理类::租用服务对象获取端口()){}
            : 新_本能函数管理类::租用服务对象获取端口());
}
新本能函数本次条件结果对 新_本能函数集::向交互窗口表达(const 方法参数场景& 场景) noexcept {
    新本能函数本次条件结果对 结果;
    try {
        if (场景.用途()==新方法参数场景用途::登记) {
            const auto 端口=新_本能函数管理类::租用字段询问端口();
            const auto 配置=端口 ? 端口->读取登记材料() : std::nullopt;
            if (!配置) {
                结果.结果.状态=新本能函数执行状态::依赖未装配;
                return 结果;
            }
            新方法知识建立请求 声明;
            声明.作用域=新方法作用域::普通世界;
            声明.实现方式=新方法实现方式::本能;
            声明.行为=新方法行为::改变;
            声明.方法头.作用存在概念组={配置->通用存在概念};
            声明.方法头.涉及特征类型概念组={配置->输出队列类型};
            声明.方法头.可能结果概念组={配置->输出队列类型};
            新方法参数规格 窗口;
            窗口.有序规格=新方法有序参数规格{1,新方法参数信息类型::存在,配置->通用存在概念,
                {配置->输出队列类型},0};
            声明.参数规格组.push_back(std::move(窗口));
            声明.登记结果组={{1,std::nullopt,配置->输出队列类型}};
            // 正式交付配对只承诺输出材料的作用位置。发送和收件另取当次事实。
            新方法条件结果定义 交付;
            新方法条件项定义 前提;
            前提.参数序号=声明.参数规格组.front().有序规格->序号;
            前提.特征类型概念节点=配置->输出队列类型;
            交付.条件.条件项组.push_back(前提);
            新方法结果项定义 输出;
            输出.参数序号=前提.参数序号;
            输出.特征类型概念节点=前提.特征类型概念节点;
            输出.主要结果=true;
            交付.结果.结果项组.push_back(输出);
            声明.条件结果组.push_back(std::move(交付));
            const auto 登记=端口->确保窗口表达方法登记(声明);
            if (登记.方法节点 && 场景.全部角色绑定().empty())
                结果.结果.状态=新本能函数执行状态::已按合同返回;
            return 结果;
        }
        if (场景.用途()!=新方法参数场景用途::执行
            || !新_本能函数管理类::读取本次执行实例(场景)) return 结果;
        auto* 服务=场景.获取字段询问运行接口();
        if (!服务) {
            结果.结果.状态=新本能函数执行状态::依赖未装配;
            return 结果;
        }
        return 服务->执行窗口表达(场景);
    } catch (const std::bad_alloc&) {
        结果.结果.状态=新本能函数执行状态::资源失败;
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"向交互窗口表达",L"表达方法登记或执行工程异常。",异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"向交互窗口表达",L"表达方法登记或执行工程异常。");
    }
}

新字段询问答案读回 新_本能函数集::读取字段询问执行问题答案(基础数据::稳定码 出站来源) noexcept {
    try {
        const auto p=新_本能函数管理类::租用字段询问端口();
        if (!p) throw std::logic_error("field question port unavailable");
        return p->读取执行问题答案(出站来源);
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取字段询问执行问题答案",L"字段询问端口未装配或读取工程异常。"); }
}
新字段询问答案读回 新_本能函数集::取得字段询问执行问题答案(基础数据::稳定码 出站来源) noexcept {
    try {
        const auto p=新_本能函数管理类::租用字段询问端口();
        if (!p) throw std::logic_error("field question port unavailable");
        return p->取得执行问题答案(出站来源);
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"取得字段询问执行问题答案",L"字段询问端口未装配或登记工程异常。"); }
}
} // namespace 海中鱼巣
