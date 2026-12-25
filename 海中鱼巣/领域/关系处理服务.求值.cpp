#include "关系处理服务.求值.h"
#include "关系概念类.h"
#include "新_特征值类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "服务要求.材料合同.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"
#include "新_词类.h"
#include "新_语言类.h"
#include "新_自然语言世界树类.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

#include "关系处理服务.存在.h"
#include "关系处理服务.特征.h"
#include "关系处理服务.需求.h"
#include "关系处理服务.任务.h"

namespace 海中鱼巣::关系处理内部 {

[[noreturn]] void 读失败(BS s) {
    switch (s) {
    case BS::资源失败: throw RS::资源失败;
    case BS::节点不存在: throw RS::身份不存在;
    case BS::入口拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
}

[[noreturn]] void 特征读失败(FS 状态, bool 是持有引用) {
    switch (状态) {
    case FS::资源失败: throw RS::资源失败;
    case FS::读取接口未装配: throw RS::依赖未就绪;
    case FS::材料类型不相容: throw 是持有引用 ? RS::结构不一致 : RS::类型不适用;
    case FS::规则不支持: throw RS::未支持;
    case FS::值不存在: throw 是持有引用 ? RS::结构不一致 : RS::身份不存在;
    case FS::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
}

[[noreturn]] void 持有读失败(新存在顶层特征定位状态 状态) {
    using ES = 新存在顶层特征定位状态;
    switch (状态) {
    case ES::输入不适用: throw RS::类型不适用;
    case ES::存在不存在: throw RS::身份不存在;
    case ES::依赖未就绪: throw RS::依赖未就绪;
    case ES::前提已变化: throw RS::前提已变化;
    case ES::资源失败: throw RS::资源失败;
    case ES::范围未完成: throw RS::范围未完成;
    case ES::形状未支持: throw RS::未支持;
    default: throw RS::结构不一致;
    }
}

std::optional<统一关系基础体> 定向基础体(const 统一关系定义项& d) {
    if (const auto* 原 = std::get_if<统一关系基础体>(&d.定义.体)) return *原;
    if (const auto* 声明 = std::get_if<统一关系声明体>(&d.定义.体); 声明 && (声明->基础读口 == 选择器::需求目标存在
            || 声明->基础读口 == 选择器::实例专属存在概念
            || 声明->基础读口 == 选择器::确认正式采用需求
            || 声明->基础读口 == 选择器::任务服务需求集))
        return 统一关系基础体{*声明->基础读口, d.输入位, d.输出位};
    return {};
}

类型 可执行角色类型(const 统一关系定义项& d, const 统一关系角色规格& 规格) {
    if (规格.类型 != 类型::声明材料) return 规格.类型;
    const auto 基础 = 定向基础体(d);
    if (基础 && 基础->选择器 == 选择器::需求目标存在)
        return 规格.逻辑位置 == 基础->源位 ? 类型::需求 : 类型::存在;
    if (基础 && 基础->选择器 == 选择器::实例专属存在概念)
        return 规格.逻辑位置 == 基础->源位 ? 类型::存在 : 类型::存在概念;
    if (基础 && (基础->选择器 == 选择器::确认正式采用需求
            || 基础->选择器 == 选择器::任务服务需求集) && 规格.逻辑位置 == 基础->目标位)
        return 类型::需求;
    return 类型::声明材料;
}

void 核验正式读据(const std::vector<基础联合节点快照>& 保护) {
    using A = 基础节点组追加状态;
    switch (全局基础数据集.核验联合节点预期(保护)) {
    case A::已完成: return;
    case A::资源失败: throw RS::资源失败;
    case A::预期不符: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
}

void 关系求值::核单位(稳定编码 u) {
    if (!有效(u)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    const auto s = 特征_.读取关系正式单位保护(u,保护);
    if(s==BS::引用不存在)throw RS::前提已变化;
    if (s != BS::已完成) 读失败(s);
    if (保护.empty()) throw RS::范围未完成;
    并入(std::move(保护));
}

关系求值::关系求值(const 新_存在类& 存在,
        const 新_特征类& 特征, const 新_需求类* 需求, const 新_任务类* 任务, const std::vector<统一关系定义项>& 闭包,
        const 外设消息关系读取接口* 外设, const 新_状态类* 状态, const 新_动态类* 动态, const 新_场景类* 场景, const 概念_名称关系类* 名称, const 新_词类* 词, const 新_方法类* 方法, const 新_场景类* 治理场景, const 自我场景关系读取接口* 自我场景, const 新_因果类* 因果, const 新_特征值类* 特征值, const 正式信息参数读取接口* 正式信息,
        const 概念_二次特征类* 二次定义, const 新_自然语言世界树类* 语言世界, const 新_语言类* 语言, const 新语言分界消息读取接口* 分界消息)
    : 存在_(存在), 特征_(特征), 需求_(需求), 任务_(任务), 外设_(外设), 状态_(状态), 动态_(动态), 场景_(场景), 名称_(名称), 词_(词), 方法_(方法), 治理场景_(治理场景), 自我场景_(自我场景), 因果_(因果), 特征值_(特征值), 正式信息_(正式信息), 二次定义_(二次定义), 语言世界_(语言世界), 语言_(语言), 分界消息_(分界消息), 闭包_(闭包) {}

const 统一关系定义项& 关系求值::定义(稳定编码 R) const {
    const auto i = std::find_if(闭包_.begin(), 闭包_.end(), [&](const auto& d) {return d.身份 == R;});
    if (i == 闭包_.end()) throw RS::定义未登记;
    return *i;
}

void 关系求值::核存在资格(稳定编码 端点) {
    if (!有效(端点)) throw RS::输入不合法;
    if (身份_.contains(端点)) return;
    auto r = 存在_.读取存在身份保护(端点);
    if (r.前提已变化) throw RS::前提已变化;
    if (r.状态 != BS::已完成) 读失败(r.状态);
    if (!r.信息 || r.预期节点组.empty()) throw RS::范围未完成;
    身份_.emplace(端点, true);
    并入(std::move(r.预期节点组));
}

void 关系求值::核资格(类型 类别, const 参数& 值, bool 是持有引用) {
    switch (类别) {
    case 类型::存在:
        if (const auto* E = std::get_if<稳定编码>(&值)) return 核存在资格(*E);
        break;
    case 类型::特征实例:
        if (const auto* F = std::get_if<统一关系特征实例>(&值)) {
            if (!有效(F->身份)) throw RS::输入不合法;
            if (特征身份_.contains(F->身份)) return;
            auto r = 特征_.读取关系特征保护(F->身份, 关系特征读取范围::身份);
            if (r.状态 != FS::已完成) 特征读失败(r.状态, 是持有引用);
            if (!r.信息 || r.保护.empty()) throw RS::范围未完成;
            并入(std::move(r.保护));
            特征身份_.insert(F->身份);
            return;
        }
        break;
    case 类型::正式特征类型:
        if (const auto* FT = std::get_if<统一关系正式特征类型>(&值)) {
            if (!有效(FT->身份)) throw RS::输入不合法;
            auto r = 特征_.读取正式特征类型保护(FT->身份);
            if (r.状态 != FS::已完成) 特征读失败(r.状态);
            if (!r.信息 || r.保护.empty()) throw RS::范围未完成;
            return 并入(std::move(r.保护));
        }
        break;
    case 类型::存在概念:
        if (const auto* EC = std::get_if<统一关系存在概念>(&值)) {
            if (!有效(EC->身份)) throw RS::输入不合法;
            auto r = 存在_.读取关系存在概念身份保护(EC->身份);
            using S = 正式概念读取状态;
            switch (r.状态) {
            case S::已读取: break;
            case S::前提已变化: throw RS::前提已变化;
            case S::依赖未就绪: throw RS::依赖未就绪;
            default: throw RS::类型不适用;
            }
            if (!r.身份 || r.身份->完整保护组.empty()) throw RS::范围未完成;
            return 并入(std::move(r.身份->完整保护组));
        }
        break;
    case 类型::需求:
        if (const auto* D = std::get_if<统一关系需求>(&值)) {
            if (!有效(D->身份)) throw RS::输入不合法;
            if (!需求_) throw RS::依赖未就绪;
            if (需求身份_.contains(D->身份)) return;
            auto r = 需求_->读取需求节点引用身份(D->身份);
            if (r.状态 != FS::已完成) 特征读失败(r.状态);
            if (!r.身份 || r.身份->需求节点 != D->身份 || r.身份保护.empty()) throw RS::范围未完成;
            并入(std::move(r.身份保护));
            需求身份_.insert(D->身份);
            return;
        }
        break;
    case 类型::语言问题:
    case 类型::消息:
    case 类型::声明材料:
        throw RS::未支持;
    case 类型::带单位I64:
        if (const auto* V = std::get_if<统一关系带单位I64>(&值)) {
            if (!有效(V->单位)) throw RS::输入不合法;
            return;
        }
        break;
    }
    throw RS::类型不适用;
}

std::optional<稳定编码> 关系求值::读采用需求(const 参数& 值) {
    const auto* c = std::get_if<统一关系服务确认>(&值);
    if (!c) throw RS::类型不适用;
    if (!有效(c->身份)) throw RS::输入不合法;
    if (!需求_) throw RS::依赖未就绪;
    using S = 新服务要求采用关系状态;
    std::vector<基础联合节点快照> 保护;
    auto r = 需求_->读取服务要求采用保护(c->身份, 保护);
    switch (r.状态) {
    case S::已读取: break;
    case S::未装配: throw RS::依赖未就绪;
    case S::确认不存在: throw RS::身份不存在;
    case S::前提已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (保护.empty() || r.需求节点组.size() > 1) throw RS::范围未完成;
    并入(std::move(保护));
    if (r.需求节点组.empty()) return {};
    return r.需求节点组.front();
}

稳定编码 关系求值::核正式服务任务(const 参数& 值) {
    const auto* t = std::get_if<统一关系任务>(&值);
    if (!t) throw RS::类型不适用;
    if (!有效(t->身份)) throw RS::输入不合法;
    if (!任务_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    const auto r = 任务_->读取任务所属需求保护(t->身份, 保护);
    using S = 特征任务成员读取状态;
    switch (r.状态) {
    case S::已读取: break;
    case S::未装配: throw RS::依赖未就绪;
    case S::节点不存在: throw RS::身份不存在;
    case S::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (!r.需求节点 || 保护.empty()) throw RS::范围未完成;
    并入(std::move(保护));
    return *r.需求节点;
}

正式信息参数读取结果 关系求值::读正式参数投影(稳定编码 宿主,稳定编码 范围) {
    if (!正式信息_) throw RS::依赖未就绪;
    auto 读 = 正式信息_->读取正式信息参数保护(宿主,范围);
    using S = 正式信息参数读取状态;
    switch (读.状态) {
    case S::已读取: break;
    case S::信息不存在: throw RS::身份不存在;
    case S::范围未支持: throw RS::未支持;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::前提已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (!读.信息 || 读.完整保护组.empty()) throw RS::范围未完成;
    if (读.信息->信息节点 != 宿主 || 读.信息->类别概念 != 范围) throw RS::结构不一致;
    return 读;
}

void 关系求值::核角色资格(const 统一关系定义项& d, const 统一关系角色规格& 规格, const 参数& v) {
    if (const auto b = 定向基础体(d); b && 规格.逻辑位置 == b->源位) {
        if (b->选择器 == 选择器::确认正式采用需求) { (void)读采用需求(v); return; }
        if (b->选择器 == 选择器::任务服务需求集) { 核正式服务任务(v); return; }
    }
    // B023 和由持有链接出的类型集合只需证明正式根。唯一取值及量化值仍由原值域读口核验。
    if (规格.类型 == 类型::正式特征类型 && !d.定义.唯一见证位 && 规格.逻辑位置 == d.输出位) {
        const auto* ft = std::get_if<统一关系正式特征类型>(&v);
        if (!ft || !有效(ft->身份)) throw RS::输入不合法;
        auto r = 特征_.读取关系特征概念定义保护(ft->身份);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.信息->定义.节点 != ft->身份 || r.预期节点组.empty()) throw RS::范围未完成;
        if (r.信息->类型根 != ft->身份) throw RS::类型不适用;
        return 并入(std::move(r.预期节点组));
    }
    核资格(可执行角色类型(d,规格),v);
}

std::optional<稳定编码> 关系求值::反查唯一服务任务(稳定编码 D, bool 允许未入列表) {
    if (!任务_) throw RS::依赖未就绪;
    using S = 新需求服务任务状态;
    std::vector<基础联合节点快照> 保护;
    const auto r = 任务_->读取需求唯一服务任务保护(D, 保护, 允许未入列表);
    switch (r.状态) {
    case S::无任务: case S::唯一任务: break;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    并入(std::move(保护));
    if (r.状态 == S::无任务) return {};
    return r.任务节点;
}

RS 关系求值::判断已发布直属需求贡献(const 参数& 父,const 参数& 子,const 参数& 接收, std::vector<统一关系绑定>& 候选) {
    if (!任务_ || !需求_) throw RS::依赖未就绪;
    const auto* P = std::get_if<统一关系任务>(&父);
    const auto* C = std::get_if<统一关系任务>(&子);
    const auto* R = std::get_if<统一关系任务贡献接收>(&接收);
    if (!P || !C || !R) throw RS::类型不适用;
    if (!有效(R->身份)) throw RS::输入不合法;
    核正式服务任务(父);
    核正式服务任务(子);
    std::optional<新任务直接子结算接收信息> 接收事实;
    std::vector<基础联合节点快照> 接收保护;
    const auto rr = 任务_->读取正式接收及来源结算保护(R->身份,接收事实,接收保护);
    if (rr != FS::已完成) 特征读失败(rr);
    if (!接收事实 || 接收保护.empty()) throw RS::范围未完成;
    并入(std::move(接收保护));
    if (接收事实->父任务节点 != P->身份 || 接收事实->子任务节点 != C->身份) return RS::不成立;
    const auto K = 接收事实->来源完成结算节点;
    std::optional<稳定编码> 当前;
    稳定编码 子需{};
    std::vector<基础联合节点快照> 结算保护;
    const auto s = 任务_->读取任务完成结算关系保护(C->身份,K,当前,子需,结算保护);
    if (s != FS::已完成) 特征读失败(s);
    if (结算保护.empty() || !有效(子需)) throw RS::范围未完成;
    并入(std::move(结算保护));
    // 组合含“当前完成结算”叶。更晚的 K 不能拿来代替原接收 K，也不据此否定历史交接。
    if (当前 != K) return RS::目标未知;
    const auto 治理 = 需求_->读取需求治理信息(子需);
    if (!治理) throw RS::范围未完成;
    if (!治理->父需求节点) return RS::目标未知;
    const auto 父需 = *治理->父需求节点;
    const 参数 kp = 统一关系任务完成结算{K};
    const 参数 dp = 统一关系需求{父需}, dc = 统一关系需求{子需};
    const auto 直属 = 判断需求直接父子(*this, {登记判断读口::需求直接父子,dp,dc});
    if (直属 != RS::成立) return 直属 == RS::不成立 ? RS::目标未知 : 直属;
    const auto 交接 = 判断子任务交接(*this, {登记判断读口::已发布交接需求,子,kp,&dp,&dc});
    if (交接 != RS::成立) return 交接;
    std::vector<基础联合节点快照> 服务保护;
    auto 服务 = 任务_->读取任务服务需求集保护(P->身份,服务保护);
    using T = 新任务服务需求集状态;
    if (服务.状态 == T::资源失败) throw RS::资源失败;
    if (服务.状态 != T::已读取 || 服务保护.empty()) throw RS::范围未完成;
    并入(std::move(服务保护));
    if (std::ranges::find(服务.服务需求组,父需) == 服务.服务需求组.end()) return RS::不成立;
    候选 = {{0,父},{1,子},{2,接收},{3,dp},{4,dc},{5,kp}};
    return RS::成立;
}

std::optional<参数> 关系求值::读正式问题答复(const 参数& 问题, const 参数* 候选) {
    if (!外设_ || !语言_) throw RS::依赖未就绪;
    const auto* Q = std::get_if<统一关系正式问题>(&问题);
    const auto* M = 候选 ? std::get_if<统一关系外设消息>(候选) : nullptr;
    if (!Q || (候选 && !M)) throw RS::类型不适用;
    if (!有效(Q->身份) || (M && !有效(M->身份))) throw RS::输入不合法;
    const auto 取消息 = [&](稳定编码 id, 新外设消息方向 方向) {
        auto m = 外设_->读取消息保护(id);
        using E = 新外设事实状态;
        if (m.状态 == E::资源失败) throw RS::资源失败;
        if (m.状态 == E::未初始化) throw RS::依赖未就绪;
        if (m.状态 != E::已完成 || !m.消息 || m.完整保护.empty()) throw RS::范围未完成;
        if (m.消息->来源.方向 != 方向) throw RS::类型不适用;
        并入(std::move(m.完整保护));
        return *m.消息;
    };
    新正式发送原提问信息 原问{};
    std::optional<稳定编码> 回复;
    std::vector<基础联合节点快照> 保护;
    using S = 新正式发送原提问状态;
    switch (语言_->读取问题实际答复保护(Q->身份,原问,回复,保护)) {
    case S::已完成: break;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    case S::未找到: throw RS::范围未完成;
    case S::范围未支持: throw RS::未支持;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::结构不一致;
    const auto Send = 取消息(原问.发送M,新外设消息方向::发送);
    if (Send.对应输出消息节点 != 原问.对应O || Send.场景节点 != 原问.外设场景 ||
        Send.窗口节点 != 原问.外设窗口 || Send.正式记录时间.纳秒 != 原问.发送UTC ||
        Send.UTF8正文 != 原问.原提问.候选话语原文) throw RS::前提已变化;
    if (M && (!回复 || M->身份 != *回复)) (void)取消息(M->身份,新外设消息方向::接收);
    if (回复) {
        const auto R = 取消息(*回复,新外设消息方向::接收);
        if (R.场景节点 != Send.场景节点 || R.窗口节点 != Send.窗口节点 ||
            R.正式记录时间.纳秒 <= Send.正式记录时间.纳秒 ||
            (R.回应消息节点 && R.回应消息节点 != 原问.对应O)) throw RS::前提已变化;
        if (原问.所求项.所求角色 == 新正式所求项角色::整条需求确认) {
            auto 正式 = 语言_->读取正式整条需求确认答复(*回复);
            if (!正式 || 正式->原问题 != Q->身份 || 正式->原提问 != 原问.原提问.节点 ||
                正式->发送 != 原问.发送M || 正式->输出 != 原问.对应O || 正式->回复 != *回复 ||
                正式->完整保护.empty()) throw RS::前提已变化;
            并入(std::move(正式->完整保护));
        }
    }
    并入(std::move(保护));
    if (!回复) return {};
    return 参数{统一关系外设消息{*回复}};
}

void 关系求值::并入(std::vector<基础联合节点快照> 快照) {
    for (auto& s : 快照) {
        const auto id = s.结构.节点.编码;
        const auto [it, 新] = 快照_.try_emplace(id, std::move(s));
        if (!新) {
            const auto& p = it->second;
            if (p.结构.节点 != s.结构.节点 || p.结构.字段组 != s.结构.字段组
                || p.入向字段组 != s.入向字段组 || p.入向外部关系组 != s.入向外部关系组
                || p.出向外部关系组 != s.出向外部关系组) throw RS::前提已变化;
        }
    }
}

std::vector<基础联合节点快照> 关系求值::读据() {
    std::vector<基础联合节点快照> r;
    r.reserve(快照_.size());
    for (auto& [_, s] : 快照_) r.push_back(std::move(s));
    return r;
}

std::vector<行> 关系求值::枚举(const 统一关系定义项& d, const 参数& 整体,
        const std::optional<参数>& 目标) {
    if (const auto b = 定向基础体(d)) {
        std::vector<行> 结果;
        for (auto& 值 : 基础候选(b->选择器, 整体, 目标))
            结果.push_back({{d.输入位, 整体}, {d.输出位, std::move(值)}});
        return 结果;
    }
    const auto& 子项 = std::get<std::vector<统一关系子项>>(d.定义.体);
    std::vector<行> 当前{{{d.输入位, 整体}}};
    for (const auto idx : d.执行次序) {
        const auto& 子 = 子项.at(idx);
        const auto& 子定义 = 定义(子.子关系);
        const auto 源位 = 本位(子, 子定义.输入位);
        const auto 目标位 = 本位(子, 子定义.输出位);
        std::vector<行> 下一批;
        for (const auto& h : 当前) {
            const auto 值 = 取值(h, 源位);
            for (const auto& 子行 : 枚举(子定义, 值)) {
                auto 新行 = h;
                新行.push_back({目标位, 取值(子行, 子定义.输出位)});
                下一批.push_back(std::move(新行));
            }
        }
        当前 = std::move(下一批);
    }
    return 当前;
}

std::pair<RS,std::vector<行>> 关系求值::存在当前值(
        const 参数& 宿主, const 参数& 特征类型, const 参数& 待比值) {
    const auto FT = 核取值类型(特征类型, 待比值);
    const auto 候选 = 唯一化持有候选(宿主);
    bool 有缺值 = false;
    for (const auto& f : 候选) {
        if (!候选属于类型(f, FT)) continue;
        try {
            const auto 值 = 基础候选(选择器::直接I64当前准确值, f, 待比值);
            if (值.size() != 1) throw RS::结构不一致;
            if (值.front() == 待比值)
                return {RS::成立, {{{0,宿主},{1,特征类型},{2,待比值},{3,f}}}};
        } catch (RS s) {
            if (s != RS::当前值未知) throw;
            有缺值 = true;
        }
    }
    return {有缺值 ? RS::当前值未知 : RS::不成立, {}};
}

std::pair<RS,std::vector<行>> 关系求值::唯一当前值(
        const 参数& 宿主, const 参数& 特征类型, const std::optional<参数>& 待比值) {
    const auto FT = 核取值类型(特征类型, 待比值);
    const auto 候选 = 唯一化持有候选(宿主);
    std::optional<参数> 唯一F;
    bool 多义 = false;
    for (const auto& f : 候选) {
        if (!候选属于类型(f, FT)) continue;
        if (!唯一F) 唯一F = f;
        else 多义 = true;
    }
    if (多义) return {RS::候选多义,{}};
    if (!唯一F) return {RS::无对应特征,{}};
    try {
        const auto 实际 = 基础候选(选择器::直接I64当前准确值, *唯一F, 待比值);
        if (实际.size() != 1) throw RS::结构不一致;
        if (待比值 && *待比值 != 实际.front()) return {RS::不成立,{}};
        return {待比值 ? RS::成立 : RS::已完整枚举,
            {{{0,宿主},{1,特征类型},{2,实际.front()},{3,*唯一F}}}};
    } catch (RS s) {
        if (s == RS::当前值未知) return {s,{}};
        throw;
    }
}

const 参数& 关系求值::取值(const 行& r, std::int64_t p) {
    const auto it = std::find_if(r.begin(), r.end(), [&](const auto& x) {return x.逻辑位置 == p;});
    if (it == r.end()) throw RS::结构不一致;
    return it->值;
}

稳定编码 关系求值::核取值类型(const 参数& 特征类型,const std::optional<参数>& 待比值) {
    auto FT = 特征_.读取正式特征类型保护(std::get<统一关系正式特征类型>(特征类型).身份);
    if (FT.状态 != FS::已完成) 特征读失败(FT.状态);
    if (!FT.信息 || FT.保护.empty() || !FT.信息->完整域.单位) throw RS::范围未完成;
    if (待比值 && *FT.信息->完整域.单位 != std::get<统一关系带单位I64>(*待比值).单位)
        throw RS::单位不适用;
    并入(std::move(FT.保护));
    return FT.信息->节点;
}

std::vector<参数> 关系求值::唯一化持有候选(const 参数& 宿主) {
    auto 候选 = 基础候选(选择器::顶层特征持有, 宿主, {});
    std::sort(候选.begin(), 候选.end());
    候选.erase(std::unique(候选.begin(), 候选.end()), 候选.end());
    return 候选;
}

bool 关系求值::候选属于类型(const 参数& f, 稳定编码 FT) {
    using S = 新特征头保护状态;
    const auto 身份 = std::get<统一关系特征实例>(f).身份;
    auto 头 = 特征_.读取特征头保护(身份);
    switch (头.状态) {
    case S::已读取: break;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (!头.信息 || 头.信息->特征节点 != 身份 || 头.完整保护.empty()) throw RS::范围未完成;
    并入(std::move(头.完整保护));
    return 头.信息->特征类型根 == FT;
}

std::int64_t 关系求值::本位(const 统一关系子项& 项, std::int64_t 位) {
    const auto it = std::find_if(项.映射.begin(), 项.映射.end(), [&](const auto& m) {return m.子位 == 位;});
    if (it == 项.映射.end()) throw RS::结构不一致;
    return it->本位;
}

std::vector<参数> 关系求值::基础候选(选择器 契约, const 参数& 输入, const std::optional<参数>& 目标) {
    switch (契约) {
    case 选择器::存在直接组成: return 取得直接组成(*this, std::get<稳定编码>(输入));
    case 选择器::实例专属存在概念: return 取得专属存在概念(*this, 输入);
    case 选择器::确认正式采用需求: return 取得确认采用需求(*this, 输入);
    case 选择器::任务服务需求集: return 取得任务服务需求集(*this, 输入);
    case 选择器::需求目标存在: return 取得需求目标存在(*this, 输入);
    case 选择器::顶层特征持有: return 取得顶层特征(*this, 输入);
    case 选择器::实例正式类型:
    case 选择器::直接I64当前准确值: return 取得特征类型或当前值(*this, 契约, 输入, 目标);
    default: throw RS::未支持;
    }
}

} // namespace 海中鱼巣::关系处理内部
