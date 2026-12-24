#include "关系处理服务.外设.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_任务类.h"
#include "新_动态类.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"
#include "新_语言类.h"
#include "新_自然语言世界树类.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断窗口接收数量变化(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* W = std::get_if<统一关系外设窗口>(&左);
    const auto* Δ = std::get_if<统一关系来源保护接收变化>(&右);
    if (!W || !Δ) throw RS::类型不适用;
    if (!有效(W->身份) || !有效(Δ->身份) || !有效(Δ->原消息)) throw RS::输入不合法;
    if (!上下文.外设_) throw RS::依赖未就绪;
    auto 实际 = 上下文.外设_->读取正式接收数量变化窗口保护(Δ->原消息,Δ->身份);
    if (实际.状态 != RS::已读取) throw 实际.状态;
    if (!有效(实际.窗口) || 实际.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(实际.保护));
    if (实际.窗口 == W->身份) return RS::成立;
    auto 其窗 = 上下文.外设_->读取正式窗口关系保护(W->身份,false);
    if (其窗.状态 != RS::已读取) throw 其窗.状态;
    if (其窗.窗口 != W->身份 || 其窗.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(其窗.保护));
    return RS::不成立;
}

RS 判断窗口接收数量状态(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 窗 = std::get_if<统一关系外设窗口>(&左);
    const auto* 状态 = std::get_if<统一关系状态节点>(&右);
    if (!窗 || !状态) throw RS::类型不适用;
    if (!上下文.外设_) throw RS::依赖未就绪;
    auto r = 上下文.外设_->判断正式窗口接收数量状态(窗->身份,状态->身份);
    if (r.状态 != RS::成立 && r.状态 != RS::不成立 && r.状态 != RS::当前值未知) throw r.状态;
    if (r.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.保护));
    return r.状态;
}

RS 判断正式消息材料成员(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 集合 = std::get_if<统一关系正式消息集合>(&左);
    const auto* 消息 = std::get_if<统一关系外设消息>(&右);
    if (!集合 || !消息) throw RS::类型不适用;
    if (!上下文.外设_) throw RS::依赖未就绪;
    auto r = 上下文.外设_->判断正式窗口当前消息(集合->窗口,集合->方向,消息->身份,集合->身份);
    if (r.状态 != RS::成立 && r.状态 != RS::不成立) throw r.状态;
    if (r.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.保护));
    return r.状态;
}

RS 判断原消息参与(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.外设_) throw RS::依赖未就绪;
    const auto* M = std::get_if<统一关系外设消息>(&左);
    const auto* role = std::get_if<统一关系原消息角色>(&右);
    const auto* E = 第三 ? std::get_if<稳定编码>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!M || !role || !E) throw RS::类型不适用;
    if (!有效(M->身份) || !有效(*E)
        || (*role != 统一关系原消息角色::说话者 && *role != 统一关系原消息角色::受话者)) throw RS::输入不合法;
    auto r = 上下文.外设_->读取正式消息关系字段(M->身份,*role == 统一关系原消息角色::说话者
        ? 外设消息关系字段::同窗说话者 : 外设消息关系字段::同窗受话者);
    if (r.状态 != RS::已读取) throw r.状态;
    if (r.保护.empty()) throw RS::范围未完成;
    上下文.核存在资格(*E);
    上下文.并入(std::move(r.保护));
    if (!r.材料) return RS::目标未知;
    const auto* actual = std::get_if<稳定编码>(&*r.材料);
    if (!actual || !有效(*actual)) throw RS::结构不一致;
    上下文.核存在资格(*actual);
    return *actual == *E ? RS::成立 : RS::不成立;
}

RS 判断外设确认临时场景与角色(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.外设_) throw RS::依赖未就绪;
    const auto* C = std::get_if<统一关系外设网页确认>(&左);
    const auto* S = std::get_if<统一关系普通场景>(&右);
    const auto* 自我 = std::get_if<稳定编码>(&右);
    const auto* 对端 = 第三 ? std::get_if<稳定编码>(第三) : nullptr;
    const bool 查场景 = 口 == 登记判断读口::外设确认临时场景;
    if (!查场景 && !第三) throw RS::未绑定;
    if (!C || (查场景 ? !S : !自我 || !对端)) throw RS::类型不适用;
    if (!有效(C->身份) || (查场景 ? !有效(S->身份) : (!有效(*自我) || !有效(*对端))))
        throw RS::输入不合法;
    if (!查场景) {
        上下文.核存在资格(*自我);
        上下文.核存在资格(*对端);
    }
    auto read = 上下文.外设_->读取确认临时场景关系保护(C->身份,S ? std::optional{S->身份} : std::nullopt);
    if (read.状态 != RS::已读取 && read.状态 != RS::目标未知) throw read.状态;
    if (read.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(read.保护));
    if (read.状态 == RS::目标未知) return RS::目标未知;
    if (!有效(read.临时场景) || !有效(read.自我) || !有效(read.本窗对端) || read.自我 == read.本窗对端)
        throw RS::结构不一致;
    if (查场景) return S->身份 == read.临时场景 ? RS::成立 : RS::不成立;
    return *自我 == read.自我 && *对端 == read.本窗对端 ? RS::成立 : RS::不成立;
}

RS 判断外设确认场景与窗口(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* C = std::get_if<统一关系外设网页确认>(&左);
    const auto* S = std::get_if<统一关系外设场景>(&右);
    const auto* W = std::get_if<统一关系外设窗口>(&右);
    const bool 检场 = 口 == 登记判断读口::外设确认场景;
    if (!C || (检场 ? !S : !W)) throw RS::类型不适用;
    const auto id = 检场 ? S->身份 : W->身份;
    if (!有效(C->身份) || !有效(id)) throw RS::输入不合法;
    if (!上下文.外设_) throw RS::依赖未就绪;
    auto 原窗 = 上下文.外设_->读取正式网页确认原窗保护(C->身份);
    if (原窗.状态 != RS::已读取) throw 原窗.状态;
    if (原窗.保护.empty()) throw RS::范围未完成;
    const bool same = id == (检场 ? 原窗.场景 : 原窗.窗口);
    上下文.并入(std::move(原窗.保护));
    if (!same) {
        auto 候选 = 上下文.外设_->读取正式窗口关系保护(id,检场);
        if (候选.状态 != RS::已读取) throw 候选.状态;
        if (候选.保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(候选.保护));
    }
    return same ? RS::成立 : RS::不成立;
}

RS 判断外设窗口来源与场景(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 窗 = std::get_if<统一关系外设窗口>(&左);
    const auto* 键 = std::get_if<统一关系宿主窗口键>(&右);
    const auto* 场 = std::get_if<统一关系外设场景>(&右);
    const bool 取来源 = 口 == 登记判断读口::外设窗口来源;
    if (!窗 || (取来源 ? !键 : !场)) throw RS::类型不适用;
    if (!有效(窗->身份) || (场 && !有效(场->身份))
        || (键 && (键->公开宿主会话.empty() || 键->对话框标识.empty()))) throw RS::输入不合法;
    if (!上下文.外设_) throw RS::依赖未就绪;
    auto 取 = [&](稳定编码 id,bool 按场景) {
        auto p = 上下文.外设_->读取正式窗口关系保护(id,按场景);
        if (p.状态 != RS::已读取) throw p.状态;
        if (p.保护.empty() || (按场景 ? p.场景 : p.窗口) != id) throw RS::结构不一致;
        上下文.并入(std::move(p.保护));
        return p;
    };
    const auto p = 取(窗->身份,false);
    if (取来源) return p.键 == *键 ? RS::成立 : RS::不成立;
    if (p.场景 == 场->身份) return RS::成立;
    (void)取(场->身份,true);
    return RS::不成立;
}

RS 判断当前窗口消息(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.外设_) throw RS::依赖未就绪;
    const auto* W = std::get_if<统一关系外设窗口>(&左);
    const auto* D = std::get_if<统一关系当前消息方向>(&右);
    const auto* M = 第三 ? std::get_if<统一关系外设消息>(第三) : nullptr;
    if (!W || !D || !M) throw RS::类型不适用;
    if (!有效(W->身份) || !有效(M->身份)) throw RS::输入不合法;
    auto r = 上下文.外设_->判断正式窗口当前消息(W->身份,*D,M->身份);
    if (r.状态 != RS::成立 && r.状态 != RS::不成立) throw r.状态;
    if (r.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.保护));
    return r.状态;
}

RS 判断外设消息字段(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    using K = 外设消息关系字段;
    const auto 消息字段 = [](登记判断读口 r) -> std::optional<K> {
        switch (r) {
        case 登记判断读口::消息窗口: return K::窗口;
        case 登记判断读口::消息来源: return K::来源;
        case 登记判断读口::消息正文: return K::正文;
        case 登记判断读口::消息场景: return K::场景;
        case 登记判断读口::消息回应: return K::回应输出;
        case 登记判断读口::发送对应输出: return K::发送对应输出;
        default: return {};
        }
    }(口);
    if (!消息字段) throw RS::未支持;
    if (!上下文.外设_) throw RS::依赖未就绪;
    const auto* 消息 = std::get_if<统一关系外设消息>(&左);
    if (!消息) throw RS::类型不适用;
    if (!有效(消息->身份)) throw RS::输入不合法;
    auto r = 上下文.外设_->读取正式消息关系字段(消息->身份,*消息字段);
    if (r.状态 != RS::已读取) throw r.状态;
    if (r.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.保护));
    if (*消息字段 == K::回应输出 || *消息字段 == K::发送对应输出) {
        const auto* 目标 = std::get_if<统一关系外设消息>(&右);
        if (!目标) throw RS::类型不适用;
        if (!有效(目标->身份)) throw RS::输入不合法;
        auto 右读 = 上下文.外设_->核消息字段角色材料(*消息字段,目标->身份);
        if (右读.状态 != RS::已读取) throw 右读.状态;
        if (!右读.材料 || *右读.材料 != 右 || 右读.保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(右读.保护));
        return r.材料 && *r.材料 == 右 ? RS::成立 : RS::不成立;
    }
    if (!r.材料) throw RS::范围未完成;
    if (r.材料->index() != 右.index()) throw RS::类型不适用;
    if (*消息字段 == K::来源) {
        const auto& 键 = std::get<统一关系外设消息来源>(右);
        if (键.公开宿主会话.empty() || 键.对话框标识.empty()
            || 键.方向 < 1 || 键.方向 > 3 || 键.序号 == 0) throw RS::输入不合法;
    } else if (右 != *r.材料) {
        const auto id = *消息字段 == K::窗口 ? std::get<统一关系外设窗口>(右).身份
            : *消息字段 == K::正文 ? std::get<统一关系外设正文>(右).身份
            : std::get<统一关系外设场景>(右).身份;
        if (!有效(id)) throw RS::输入不合法;
        auto 右读 = 上下文.外设_->核消息字段角色材料(*消息字段,id);
        if (右读.状态 != RS::已读取) throw 右读.状态;
        if (!右读.材料 || *右读.材料 != 右 || 右读.保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(右读.保护));
    }
    return 右 == *r.材料 ? RS::成立 : RS::不成立;
}

} // namespace 海中鱼巣::关系处理内部
