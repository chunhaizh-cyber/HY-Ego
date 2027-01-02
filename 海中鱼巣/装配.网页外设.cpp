#include "业务/世界树.引用组合.h"
#include "装配.网页外设.h"
#include "业务/接收需求认知.服务.h"
#include "领域/结构.窗口消息.h"
#include "领域/校验.语言文本.h"
#include "核心/容错检查.h"
#include <chrono>
#include <limits>
#include <map>
#include <mutex>
#include <stdexcept>
#include <utility>
#include <atomic>
#include "业务/字段询问.语言服务.h"
#ifdef HY_EGO_ISOLATED_ASSEMBLY
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib,"bcrypt.lib")
#endif

namespace 海中鱼巣 {
namespace {

bool 会话格式有效(std::string_view 标识) {
    return !标识.empty() && 严格语言文本(std::string(标识));
}

bool 目标格式有效(const 网页对话框目标& 目标) {
    const auto& 标识 = 目标.对话框标识;
    if (!会话格式有效(目标.公开会话标识) || 标识.size() != 36 || 标识[14] != '4'
        || (标识[19] != '8' && 标识[19] != '9' && 标识[19] != 'a' && 标识[19] != 'b'))
        return false;
    for (std::size_t 序号 = 0; 序号 < 标识.size(); ++序号) {
        if (序号 == 8 || 序号 == 13 || 序号 == 18 || 序号 == 23) {
            if (标识[序号] != '-') return false;
        } else if (!((标识[序号] >= '0' && 标识[序号] <= '9')
            || (标识[序号] >= 'a' && 标识[序号] <= 'f'))) return false;
    }
    return true;
}

新状态强时间 取得正式发布时间() {
    const auto 计数 = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    if (计数 < 0 || static_cast<std::uintmax_t>(计数)
        > static_cast<std::uintmax_t>((std::numeric_limits<std::int64_t>::max)()))
        throw std::runtime_error("peripheral publication UTC nanoseconds unavailable");
    return {新状态时间语义::实例绝对UTC, static_cast<std::int64_t>(计数)};
}

bool 事实发布完成(新外设事实状态 状态) noexcept {
    return 状态 == 新外设事实状态::已完成 || 状态 == 新外设事实状态::无变化;
}

网页输出队列回执 转换队列回执(新外设输出队列结果 原,
    const 网页对话框目标& 目标, const 新外设对话框定位& 定位) {
    网页输出队列回执 结果;
    switch (原.状态) {
    case 新外设输出队列状态::已入列: 结果.状态 = 网页输出队列状态::已入列; break;
    case 新外设输出队列状态::已复用: 结果.状态 = 网页输出队列状态::已复用; break;
    case 新外设输出队列状态::已领取: 结果.状态 = 网页输出队列状态::已领取; break;
    case 新外设输出队列状态::已移除: 结果.状态 = 网页输出队列状态::已移除; break;
    case 新外设输出队列状态::已清空: 结果.状态 = 网页输出队列状态::已清空; break;
    case 新外设输出队列状态::队列为空: 结果.状态 = 网页输出队列状态::空; break;
    case 新外设输出队列状态::不在队列: 结果.状态 = 网页输出队列状态::不在队列; break;
    default: throw std::runtime_error("peripheral queue formal operation did not complete");
    }
    const bool 必须有消息 = 原.状态 == 新外设输出队列状态::已入列
        || 原.状态 == 新外设输出队列状态::已复用
        || 原.状态 == 新外设输出队列状态::已领取
        || 原.状态 == 新外设输出队列状态::已移除
        || 原.状态 == 新外设输出队列状态::不在队列;
    if (必须有消息 != 原.消息.has_value())
        throw std::runtime_error("peripheral queue receipt payload inconsistent");
    if (原.消息) {
        auto& 消息 = *原.消息;
        if (消息.来源.方向 != 新外设消息方向::输出
            || 消息.来源.公开宿主会话 != 目标.公开会话标识
            || 消息.来源.对话框标识 != 目标.对话框标识
            || 消息.场景节点 != 定位.场景节点 || 消息.窗口节点 != 定位.窗口节点)
            throw std::runtime_error("peripheral queue receipt identity or text invalid");
        结果.项.emplace(网页输出队列项{目标, 消息.来源.来源序号,
            消息.消息节点.值, std::move(消息.UTF8正文), 消息.表达需求.has_value() || 消息.答复原消息.has_value()});
    }
    return 结果;
}

} // namespace

struct 网页外设运行模块::实现 final {
    explicit 实现(新_外设世界树类& 外设世界) : 世界(&外设世界) {}

    // 同锁覆盖全部在途world操作；关闭拿到锁后即可撤销借用。
    std::mutex 互斥;
    新_外设世界树类* 世界{};
    struct 同库借用 {
        const 重构_窗口消息类& 消息;
        const 重构_存在类& 存在;
        const 重构_组成服务& 服务;
        重构_特征值类& 值;
        const 重构_加工服务& 动服;
    };
    explicit 实现(同库借用 环) : 同库(环) {}
    std::optional<同库借用> 同库;
    struct 页码 {
        基础数据::稳定码 场景{},窗口{},对端{};
        std::array<基础数据::稳定码,9> 特征{};
        基础数据::稳定码 在途输出{},领取后态{},领取动态{};
    };
    std::map<std::string,页码,std::less<>> 开放页;
    // 仅保存活跃会话的待重读路由，不缓存正文、语言结论或任务资格。
    struct 待读位置 {
        网页对话框目标 页;
        基础数据::稳定码 场景{},窗口{},角色{};
        bool operator==(const 待读位置&) const = default;
    };
    std::map<基础数据::稳定码,待读位置> 待重读;
    // 本次会话独占的挑战和租约，权威签发及消费均在原 M 上。关闭丢弃，严禁跨进程恢复使用。
    struct 单次交接 {
        重构_引述成文 文;
        待读位置 位置;
        基础数据::稳定码 字{},队列{},队列态{};
        std::string 令,缓冲;
        std::int64_t 时{};
        std::chrono::steady_clock::time_point 截止;
    };
    std::optional<单次交接> 单次;
    std::uint64_t 末输出序{};
    bool 收束中{};
    bool 就绪 = false, 已关闭 = false;
    // S7 同切时由本模块在原会话锁内读取唯一页面目录，停门或撤窗一律拒绝。
    bool 新会话匹配(std::string_view 会话) const noexcept {
        return !已关闭 && !世界 && 同库 && 页面目录.empty() && 活跃会话 && *活跃会话==会话;
    }
    重构_外设窗口结果 读取开放页(const 网页对话框目标& 目标) const noexcept {
        return 定键内部::受理<重构_外设窗口结果>([&](重构_外设窗口结果& 回){
            using 判=重构_结构结论;
            if(!目标格式有效(目标) || !新会话匹配(目标.公开会话标识)){回.状态=判::停门;return;}
            const auto 找=开放页.find(目标.对话框标识);
            if(找==开放页.end()){回.状态=判::未找到;return;}
            const auto& 原=找->second;
            回=重构_世界树引用组合::按场景读取外设窗口(同库->存在,同库->服务,同库->值,原.场景);
            if(!回.信息)return;
            const auto& 页=*回.信息;
            bool 同=页.场景==原.场景 && 页.窗口==原.窗口 && 页.本窗对端==原.对端 &&
                页.来源[0]==目标.公开会话标识 && 页.来源[1]==目标.对话框标识;
            for(std::size_t i=0;i<原.特征.size();++i)
                同=同 && 原.特征[i]==页.特征[i].值史.当前.特征.编码;
            if(!同){回.信息.reset();回.状态=判::引用冲突;}
        });
    }
    std::optional<std::string> 活跃会话;
    std::map<std::string, 新外设对话框定位, std::less<>> 页面目录;
    std::atomic<void (*)(稳定编码) noexcept> 交互场景建立通知{nullptr};
    std::atomic<void (*)(std::string_view, std::string_view) noexcept> 明确交互确认通知{nullptr};

    void 通知交互场景建立(稳定编码 场景) noexcept {
        if (const auto 通知 = 交互场景建立通知.load(std::memory_order_acquire)) 通知(场景);
    }

    bool 会话匹配(std::string_view 会话) const noexcept {
        return !已关闭 && 就绪 && 世界 && 活跃会话 && *活跃会话 == 会话;
    }

    const 新外设对话框定位& 建立页面(const 网页对话框目标& 目标, bool* 新建 = nullptr) {
        const auto 正式 = 世界->建立或取得对话框场景(目标.公开会话标识, 目标.对话框标识);
        if (新建 && 正式.状态 == 新外设事实状态::已完成) *新建 = true;
        if (!事实发布完成(正式.状态) || !正式.定位
            || !正式.定位->发送数量特征 || !正式.定位->发送内容特征
            || !正式.定位->接收消息特征 || !正式.定位->发送消息特征
            || !正式.定位->输出队列特征)
            throw std::runtime_error("peripheral page formal structure incomplete");
        const auto [位置, 新增] = 页面目录.emplace(目标.对话框标识, *正式.定位);
        if (!新增 && 位置->second != *正式.定位)
            throw std::runtime_error("peripheral registered page identity changed");
        return 位置->second;
    }

    const 新外设对话框定位& 取得页面(const 网页对话框目标& 目标) {
        if (!目标格式有效(目标) || !会话匹配(目标.公开会话标识))
            throw std::runtime_error("peripheral callback outside active session lifetime");
        const auto 页面 = 页面目录.find(目标.对话框标识);
        if (页面 == 页面目录.end())
            throw std::runtime_error("peripheral callback page not registered");
        const auto 正式 = 世界->查找对话框场景(目标.公开会话标识, 目标.对话框标识);
        if (正式.状态 != 新外设事实状态::已完成 || !正式.定位 || *正式.定位 != 页面->second)
            throw std::runtime_error("peripheral registered page formal location unavailable");
        return 页面->second;
    }

    bool 开始会话(std::string_view 标识) noexcept {
        try {
            std::lock_guard 锁(互斥);
            if (已关闭 || !就绪 || !世界 || !会话格式有效(标识)) return false;
            if (活跃会话) return *活跃会话 == 标识;
            活跃会话.emplace(标识);
            return true;
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"开始网页外设会话", L"独立外设会话控制状态建立失败。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"开始网页外设会话", L"独立外设会话控制状态建立失败。");
        }
    }

    void 结束会话(std::string_view 标识) noexcept {
        try {
            std::lock_guard 锁(互斥);
            if (!会话匹配(标识)) return;
            页面目录.clear();
            活跃会话.reset();
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"结束网页外设会话", L"独立外设会话控制状态回收失败。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"结束网页外设会话", L"独立外设会话控制状态回收失败。");
        }
    }

    // S7 唯一替换位置。进入时与确认页面一样持有互斥，原来自本次页面目录。
    // 当前生产回调尚未切换，不允许同时调用两条路径。
    重构_外设窗口结果 核交本次新库页面(const 网页对话框目标& 目标,const 重构_存在类& 存在,
        const 重构_组成服务& 服务,重构_特征值类& 值,const 重构_外设窗口结果* 原) noexcept {
        return 定键内部::受理<重构_外设窗口结果>([&](重构_外设窗口结果& 回){
            if(!目标格式有效(目标)){回.状态=重构_结构结论::输入非法;return;}
            if(!新会话匹配(目标.公开会话标识)){回.状态=重构_结构结论::停门;return;}
            const std::array 来源{目标.公开会话标识,目标.对话框标识};
            if(!原){回=重构_世界树引用组合::建立外设窗口(存在,服务,值,来源);return;}
            if(!原->信息 || 原->信息->来源!=来源){回.状态=重构_结构结论::引用冲突;return;}
            auto 查=重构_世界树引用组合::按场景读取外设窗口(存在,服务,值,原->信息->场景);
            if(!查.信息){回=std::move(查);return;}
            if(查.信息->来源!=来源 || 查.信息->窗口!=原->信息->窗口 || 查.信息->本窗对端!=原->信息->本窗对端){
                回.状态=重构_结构结论::引用冲突;return;
            }
            for(std::size_t i=0;i<查.信息->特征.size();++i)
                if(查.信息->特征[i].值史.当前.特征.编码!=原->信息->特征[i].值史.当前.特征.编码){
                    回.状态=重构_结构结论::引用冲突;return;
                }
            回=std::move(查);
        });
    }

    // S7 同一切换。会话锁内由本窗真实回调传入；只在全帧写出后提交领取回执。
    重构_窗口消息结果 核交本次传输(const 网页对话框目标& 目标,const 重构_窗口消息类& 消息,
        const 重构_存在类& 存在,const 重构_组成服务& 服务,重构_特征值类& 值,const 重构_加工服务& 动服,
        const 重构_外设窗口& 页,const 重构_传输凭据& 入,const 重构_窗口消息结果* 领取) noexcept {
        return 定键内部::受理<重构_窗口消息结果>([&](重构_窗口消息结果& 回){
            using 阶段=重构_传输阶段;
            using 码=基础数据::稳定码;
            if(!目标格式有效(目标) || !新会话匹配(目标.公开会话标识) ||
               页.来源[0]!=目标.公开会话标识 || 页.来源[1]!=目标.对话框标识){
                回.状态=重构_结构结论::停门;return;
            }
            if((入.阶段==阶段::完整写出)!=(领取!=nullptr) ||
               (领取 && (领取->已核阶段!=阶段::领取 || !领取->信息 ||
                领取->状态!=重构_结构结论::新建 || 领取->后态==码{} || 领取->动态==码{} ||
                领取->信息->方向!=重构_消息方向::输出 || 领取->信息->身份!=入.输出 ||
                领取->信息->场景!=页.场景 || 领取->信息->窗口!=页.窗口 ||
                领取->信息->序号!=入.序号 || 领取->信息->正文!=入.正文))){
                回.状态=重构_结构结论::引用冲突;return;
            }
            if(入.时间<=0 || !严格语言文本(入.正文)){回.状态=重构_结构结论::输入非法;return;}
            回=重构_世界树引用组合::签发(消息,存在,服务,值,动服,页,入);
            if(回.信息)回.已核阶段=入.阶段;
            // 会话锁内停收，发布未明不能按未发生处理。
            if(回.状态==重构_结构结论::发布未定 || 回.状态==重构_结构结论::已发表读回失败)
                收束中=true;
        });
    }

    bool 确认页面(const 网页对话框目标& 目标) noexcept {
        try {
            bool 新建 = false;
            稳定编码 新场景{};
            {
                std::lock_guard 锁(互斥);
                if (!目标格式有效(目标) || !会话匹配(目标.公开会话标识)) return false;
                新场景 = 建立页面(目标, &新建).场景节点;
            }
            if (新建) 通知交互场景建立(新场景);
            return true;
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"确认网页外设页面", L"正式外设页面建立或读回失败。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"确认网页外设页面", L"正式外设页面建立或读回失败。");
        }
    }

    网页交互确认结果 交互确认(const 网页对话框目标& 目标, bool 提交) noexcept {
        using S = 网页交互确认状态;
        using F = 新外设事实状态;
        try {
            std::lock_guard 锁(互斥);
            if (!目标格式有效(目标) || !会话匹配(目标.公开会话标识)
                || !页面目录.contains(目标.对话框标识)) return {S::目标无效};
            const auto 场景读据 = 提交 ? 新外设网页临时场景来源结果{}
                : 世界->读取已确认临时场景来源(目标.公开会话标识, 目标.对话框标识, true);
            const auto 事实 = 提交
                ? 世界->明确确认本次网页交互(目标.公开会话标识, 目标.对话框标识)
                : 场景读据.确认;
            if (事实.状态 == F::未找到) {
                if (提交) return {S::目标无效};
                return {S::未确认};
            }
            if (事实.状态 == F::资源失败 || 事实.状态 == F::未就绪 || 事实.状态 == F::未初始化)
                return {S::暂不可用};
            if (事实.状态 == F::入口拒绝) return {S::目标无效};
            if (事实.状态 == F::发布后内部不一致) return {S::发布后内部错误};
            if ((事实.状态 != F::已完成 && 事实.状态 != F::无变化)
                || !事实.确认 || !事实.场景 || !事实.窗口
                || *事实.场景 != 页面目录.at(目标.对话框标识).场景节点
                || *事实.窗口 != 页面目录.at(目标.对话框标识).窗口节点) return {S::结构错误};
            const auto 状态 = !提交 ? S::已读取 : 事实.状态 == F::无变化 ? S::已复用 : S::已记录;
            return {状态, 事实.确认->值, 事实.场景->值, 事实.窗口->值,
                事实.确认UTC纳秒, 场景读据.本窗角色就绪};
        } catch (const std::bad_alloc&) {
            return {S::暂不可用};
        } catch (...) {
            return {S::结构错误};
        }
    }

    bool 接收消息(std::string_view 会话, std::string_view 页面,
        std::uint64_t 序号, std::string_view 正文, std::optional<std::uint64_t> 回应输出编码,
        网页接收会话来源读取 读取来源) noexcept {
        try {
            const auto 来源 = 读取来源 ? 读取来源(会话) : std::optional{网页接收会话来源{}};
            if (!来源) return false;
            bool 新建 = false;
            稳定编码 新场景{};
            {
                std::lock_guard 锁(互斥);
                if (!会话匹配(会话) || !序号 || 正文.empty()
                    || !严格语言文本(std::string(正文))) return false;
                const 网页对话框目标 目标{std::string(会话), std::string(页面)};
                if (!目标格式有效(目标)) return false;
                const auto& 定位 = 建立页面(目标, &新建);
                新场景 = 定位.场景节点;
                const auto 时间 = 取得正式发布时间();
                const auto 回应输出 = 回应输出编码 ? std::optional{稳定编码{*回应输出编码}} : std::nullopt;
                const auto 结果 = 世界->更新接收(定位, 序号, 正文, 时间,
                    回应输出, 来源->接纳会话绑定人);
                if (回应输出 && 结果 == 新外设事实状态::入口拒绝) return false;
                if (!事实发布完成(结果))
                    throw std::runtime_error("peripheral received fact publication incomplete");
            }
            if (新建) 通知交互场景建立(新场景);
            return true;
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"接收网页外设事实", L"真实输入发布或正式读回失败，不返回可重发的正常否定。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"接收网页外设事实", L"真实输入发布或正式读回失败，不返回可重发的正常否定。");
        }
    }

    void 发送完成(const 网页定向发送事实& 事实) noexcept {
        try {
            std::lock_guard 锁(互斥);
            if (!事实.提交序号 || !事实.正式输出消息编码 || 事实.UTF8正文.empty()
                || !严格语言文本(事实.UTF8正文))
                throw std::runtime_error("peripheral completed send fact malformed");
            const auto& 定位 = 取得页面(事实.目标);
            const auto 时间 = 取得正式发布时间();
            if (!事实发布完成(世界->更新发送(定位, 事实.提交序号, 事实.UTF8正文, 时间,
                    稳定编码{std::get<std::uint64_t>(事实.正式输出消息编码.来源)})))
                throw std::runtime_error("peripheral completed send publication incomplete");
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录网页外设发送事实", L"完整写出后寿命、定位或正式发布失败，保留事实，不再次发送。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录网页外设发送事实", L"完整写出后寿命、定位或正式发布失败，保留事实，不再次发送。");
        }
    }

    bool 确认窗口收件(const 网页定向发送事实& 事实) noexcept {
        try {
            std::lock_guard 锁(互斥);
            const auto& 定位=取得页面(事实.目标);
            return 事实发布完成(世界->确认输出窗口收件(定位,稳定编码{std::get<std::uint64_t>(事实.正式输出消息编码.来源)},
                事实.提交序号,事实.UTF8正文,取得正式发布时间()));
        } catch (const std::bad_alloc&) {
            return false;
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认网页外设收件",L"同窗反馈无法完整读回。",异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认网页外设收件",L"同窗反馈无法完整读回。");
        }
    }

    enum class 队列操作 { 入列, 领取, 取消, 清空 };

    网页输出队列回执 操作队列(队列操作 操作, const 网页对话框目标& 目标,
        std::uint64_t 序号 = 0, std::string_view 正文 = {}) noexcept {
        try {
            std::lock_guard 锁(互斥);
            const auto& 定位 = 取得页面(目标);
            新外设输出队列结果 原;
            switch (操作) {
            case 队列操作::入列:
                if (正文.empty() || !严格语言文本(std::string(正文)))
                    throw std::runtime_error("peripheral queued output text invalid");
                原 = 世界->提交输出({定位, std::string(正文)});
                if (原.状态 != 新外设输出队列状态::已入列)
                    throw std::runtime_error("peripheral new output identity not published");
                break;
            case 队列操作::领取:
                原 = 世界->领取输出队首(定位);
                break;
            case 队列操作::取消:
                if (!序号) throw std::runtime_error("peripheral cancellation source sequence invalid");
                原 = 世界->移除待发输出(定位, 序号);
                break;
            case 队列操作::清空:
                原 = 世界->清空待发输出(定位);
                break;
            default: throw std::runtime_error("peripheral queue operation invalid");
            }
            return 转换队列回执(std::move(原), 目标, 定位);
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"操作网页外设输出队列", L"正式队列操作、来源或回调寿命不成立，不伪装空队列。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"操作网页外设输出队列", L"正式队列操作、来源或回调寿命不成立，不伪装空队列。");
        }
    }
};

网页外设运行模块::网页外设运行模块(新_外设世界树类& 世界)
    : 实现_(std::make_shared<实现>(世界)) {}

网页外设运行模块::~网页外设运行模块() { 关闭(); }

新世界初始化结果 网页外设运行模块::初始化() noexcept {
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->已关闭 || !实现_->世界) return {新世界初始化状态::依赖初始化失败};
        const auto 结果 = 实现_->世界->初始化();
        实现_->就绪 = 结果.状态 == 新世界初始化状态::已完成
            || 结果.状态 == 新世界初始化状态::无变化;
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"初始化网页外设模块", L"外设模块初始化发生工程异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"初始化网页外设模块", L"外设模块初始化发生工程异常。");
    }
}

网页外设运行回调组 网页外设运行模块::取得运行回调(网页接收会话来源读取 读取来源) {
    try {
        std::lock_guard 锁(实现_->互斥);
        if (实现_->已关闭) return {};
        if (!实现_->就绪 || !实现_->世界)
            throw std::runtime_error("peripheral callbacks requested before initialization");
        const auto 当前 = 实现_;
        网页外设运行回调组 结果;
        结果.会话开始 = [当前](std::string_view 会话) { return 当前->开始会话(会话); };
        结果.会话结束 = [当前](std::string_view 会话) { 当前->结束会话(会话); };
        结果.确认页面 = [当前](const 网页对话框目标& 目标) { return 当前->确认页面(目标); };
        结果.接收消息 = [当前, 读取来源](std::string_view 会话, std::string_view 页面,
            std::uint64_t 序号, std::string_view 正文, std::optional<网页事实码> 回应输出) {
            std::optional<std::uint64_t> 号;
            if(回应输出){
                auto p=std::get_if<std::uint64_t>(&回应输出->来源);
                if(!p)return false;
                号=*p;
            }
            return 当前->接收消息(会话, 页面, 序号, 正文, 号, 读取来源);
        };
        结果.交互确认 = [当前](const 网页对话框目标& 目标, bool 提交) {
            const auto 回执 = 当前->交互确认(目标, 提交);
            using S = 网页交互确认状态;
            if (提交 && (回执.状态 == S::已记录 || 回执.状态 == S::已复用)) {
                if (const auto 通知 = 当前->明确交互确认通知.load(std::memory_order_acquire))
                    通知(目标.公开会话标识, 目标.对话框标识);
            }
            return 回执;
        };
        结果.发送完成 = [当前](const 网页定向发送事实& 事实) { 当前->发送完成(事实); };
        结果.窗口收件 = [当前](const 网页定向发送事实& 事实) { return 当前->确认窗口收件(事实); };
        结果.输出队列.入列 = [当前](const 网页输出入列请求& 请求) {
            return 当前->操作队列(实现::队列操作::入列, 请求.目标, 0, 请求.UTF8正文);
        };
        结果.输出队列.领取 = [当前](const 网页对话框目标& 目标) {
            return 当前->操作队列(实现::队列操作::领取, 目标);
        };
        结果.输出队列.取消 = [当前](const 网页对话框目标& 目标, std::uint64_t 序号) {
            return 当前->操作队列(实现::队列操作::取消, 目标, 序号);
        };
        结果.输出队列.清空 = [当前](const 网页对话框目标& 目标) {
            return 当前->操作队列(实现::队列操作::清空, 目标);
        };
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"取得网页外设运行回调", L"模块尚未就绪或回调构造失败。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"取得网页外设运行回调", L"模块尚未就绪或回调构造失败。");
    }
}

void 网页外设运行模块::设置交互场景建立通知(void (*通知)(稳定编码) noexcept) noexcept {
    if (实现_) 实现_->交互场景建立通知.store(通知, std::memory_order_release);
}

void 网页外设运行模块::设置明确交互确认通知(
    void (*通知)(std::string_view, std::string_view) noexcept) noexcept {
    if (实现_) 实现_->明确交互确认通知.store(通知, std::memory_order_release);
}

void 网页外设运行模块::关闭() noexcept {
    try {
        std::lock_guard 锁(实现_->互斥);
        实现_->已关闭 = true;
        实现_->就绪 = false;
        实现_->开放页.clear();
        实现_->同库.reset();
        实现_->页面目录.clear();
        实现_->活跃会话.reset();
        实现_->世界 = nullptr;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭网页外设模块", L"在途回调收束或world借用解除失败。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭网页外设模块", L"在途回调收束或world借用解除失败。");
    }
}

} // namespace 海中鱼巣

namespace 海中鱼巣 {
重构_窗口消息结果 网页外设运行模块::提交新库出站(const 重构_窗口出站环境& 环,
    const 重构_传输凭据& 入) noexcept {
    return 定键内部::受理<重构_窗口消息结果>([&](重构_窗口消息结果& 回) {
        using 判 = 重构_结构结论;
        if (!实现_ || 入.阶段 != 重构_传输阶段::入队 || !入.原据 || !入.序号 || 入.时间 <= 0) {
            回.状态 = 判::输入非法; return;
        }
        网页对话框目标 目标{环.页.来源[0], 环.页.来源[1]};
        std::lock_guard 锁(实现_->互斥);
        if (实现_->收束中 || !实现_->新会话匹配(目标.公开会话标识) || &实现_->同库->消息!=&环.消息 ||
            &实现_->同库->存在!=&环.存在 || &实现_->同库->值!=&环.值) {
            回.状态 = 判::停门; return;
        }
        auto 本次 = 实现_->读取开放页(目标);
        if (!本次.信息) { static_cast<重构_结构回执&>(回) = std::move(本次); return; }
        const auto& 页 = *本次.信息;
        if (页.场景 != 环.页.场景 || 页.窗口 != 环.页.窗口 || 页.本窗对端 != 环.页.本窗对端 ||
            页.来源 != 环.页.来源) { 回.状态 = 判::引用冲突; return; }
        const auto& 原=*实现_->同库;
        auto& 批=实现_->单次;
        const auto* 因=入.原据->入尾_;
        if(!批 || 入.序号!=实现_->末输出序 || 批->字==基础数据::稳定码{} || !因 || 批->位置.页!=目标 ||
           批->位置.窗口!=页.窗口 || 批->位置.场景!=页.场景 || 批->文.表达!=入.表达需求 ||
           批->文.正文!=入.正文 || 批->文.逻辑[0].身份!=因->实际.主体 || 批->文.逻辑[1].身份!=因->受话者 ||
           批->文.副本!=因->实际.目标 || 批->文.内窗!=因->内部场景 || 批->队列态!=因->队列前态 ||
           批->队列!=页.特征.at(8).值史.当前.特征.编码 || 批->时>=因->实际.时间 ||
           std::chrono::steady_clock::now()>=批->截止){回.状态=判::停门;return;}
        auto 带证=入;
        带证.许可原件=批->文.原消息;带证.许可字段=批->字;
        批.reset(); // 只有一次提交尝试。结果不明亦不重放。
        回 = 实现_->核交本次传输(目标, 原.消息, 原.存在, 原.服务, 原.值, 原.动服, 页, 带证, nullptr);
    });
}
}

namespace 海中鱼巣 {
网页外设运行模块::网页外设运行模块(const 重构_窗口消息类& 消息,const 重构_存在类& 存在,
    const 重构_组成服务& 服务,重构_特征值类& 值,const 重构_加工服务& 动服)
    : 实现_(std::make_shared<实现>(实现::同库借用{消息,存在,服务,值,动服})) {}

重构_结构回执 网页外设运行模块::新库会话(std::string_view 标识,bool 开始) noexcept {
    return 定键内部::受理<重构_结构回执>([&](重构_结构回执& 回){
        using 判=重构_结构结论;
        std::lock_guard 锁(实现_->互斥);
        if(!实现_->同库 || 实现_->世界 || 实现_->已关闭){回.状态=判::停门;return;}
        if(!会话格式有效(标识)){回.状态=判::输入非法;return;}
        if(实现_->活跃会话 && !实现_->新会话匹配(标识)){回.状态=判::引用冲突;return;}
        if(开始){
            if(实现_->收束中){回.状态=判::停门;return;}
            if(实现_->活跃会话){回.状态=判::复用;return;}
            实现_->活跃会话.emplace(标识);
        }else{
            if(!实现_->活跃会话){回.状态=判::未找到;return;}
            实现_->收束中=true;
            for(const auto& 项:实现_->开放页)if(项.second.在途输出!=基础数据::稳定码{}){
                回.状态=判::并发冲突;return;
            }
            实现_->单次.reset();
            实现_->待重读.clear();
            实现_->开放页.clear();
            实现_->收束中=false;
            实现_->活跃会话.reset();
        }
        回.状态=判::就绪;
    });
}

重构_外设窗口结果 网页外设运行模块::新库确认页面(const 网页对话框目标& 目标) noexcept {
    return 定键内部::受理<重构_外设窗口结果>([&](重构_外设窗口结果& 回){
        using 判=重构_结构结论;
        std::lock_guard 锁(实现_->互斥);
        if(!目标格式有效(目标) || !实现_->新会话匹配(目标.公开会话标识)){回.状态=判::停门;return;}
        if(实现_->收束中){回.状态=判::停门;return;}
        auto [位,新]=实现_->开放页.try_emplace(目标.对话框标识);
        if(!新){回=实现_->读取开放页(目标);return;}
        const auto& 环=*实现_->同库;
        回=实现_->核交本次新库页面(目标,环.存在,环.服务,环.值,nullptr);
        // 未定发表后禁止同会话重建。只允许读取已有窗口。
        if(!回.信息){实现_->已关闭=true;return;}
        const auto& 页=*回.信息;
        auto& 码=位->second;
        码.场景=页.场景;码.窗口=页.窗口;码.对端=页.本窗对端;
        for(std::size_t i=0;i<码.特征.size();++i)码.特征[i]=页.特征[i].值史.当前.特征.编码;
    });
}

重构_窗口消息结果 网页外设运行模块::新库传输(const 网页对话框目标& 目标,重构_传输凭据 入) noexcept {
    return 定键内部::受理<重构_窗口消息结果>([&](重构_窗口消息结果& 回){
        using 阶段=重构_传输阶段;
        using 码=基础数据::稳定码;
        using 判=重构_结构结论;
        const bool 确=入.阶段==阶段::窗口确认;
        if(入.原据 || (!确 && 入.阶段!=阶段::来话) || (确 && (入.输出==码{} || !入.序号))){
            回.状态=判::输入非法;return;
        }
        std::lock_guard 锁(实现_->互斥);
        if(实现_->收束中){回.状态=判::停门;return;}
        auto 查=实现_->读取开放页(目标);
        if(!查.信息){static_cast<重构_结构回执&>(回)=std::move(查);return;}
        const auto& 环=*实现_->同库;
        if(确){
            auto 据=重构_世界树引用组合::联取出站(环.消息,环.存在,环.服务,环.值,*查.信息,入.输出,入.序号);
            if(!据.信息){static_cast<重构_结构回执&>(回)=std::move(据);return;}
            if(!入.正文.empty() && 入.正文!=据.信息->正文){
                回.状态=判::引用冲突;return;
            }
            入.正文=std::move(据.信息->正文);
        }
        else{
            // 本层只复核已成立的外设来源。首提交与内部角色就绪由宿主和自我先行办理。
            auto 据=重构_世界树引用组合::办理交互确认(环.消息,环.存在,环.服务,环.值,*查.信息,std::nullopt);
            if(!据.信息){static_cast<重构_结构回执&>(回)=std::move(据);return;}
            if(入.时间<据.信息->确认UTC纳秒){回.状态=判::前提变化;return;}
        }
        // 来话选中的 O 由签发原子组核原输出、同窗 S 和发送史，禁止用提交序号反推。
        if(!确){
            if(!来话提示_){回.状态=判::停门;return;}
            // 在发表前分配节点，发表后转移所有权无需再分配。
            decltype(实现_->待重读) 备;
            备.emplace(码{},实现::待读位置{目标,查.信息->场景,查.信息->窗口,{}});
            auto 路=备.extract(备.begin());
            回=实现_->核交本次传输(目标,环.消息,环.存在,环.服务,环.值,环.动服,*查.信息,入,nullptr);
            if(!回.信息)return;
            const auto& 件=*回.信息;
            if(件.方向!=重构_消息方向::接收 || 件.身份==码{} || 件.场景!=路.mapped().场景 ||
               件.窗口!=路.mapped().窗口 || 件.序号!=入.序号 || 回.原角色==码{}){
                回.信息.reset();回.状态=判::引用冲突;实现_->已关闭=true;return;
            }
            路.key()=件.身份;路.mapped().角色=回.原角色;
            auto 交=实现_->待重读.insert(std::move(路));
            if(!交.inserted && 交.position->second!=交.node.mapped()){
                回.信息.reset();回.状态=判::引用冲突;实现_->已关闭=true;
            }
            return;
        }
        回=实现_->核交本次传输(目标,环.消息,环.存在,环.服务,环.值,环.动服,*查.信息,入,nullptr);
    });
}

重构_窗口消息结果 网页外设运行模块::新库领取(const 网页对话框目标& 目标) noexcept {
    return 定键内部::受理<重构_窗口消息结果>([&](重构_窗口消息结果& 回){
        using 判=重构_结构结论;
        using 码=基础数据::稳定码;
        std::lock_guard 锁(实现_->互斥);
        if(实现_->收束中){回.状态=判::停门;return;}
        auto 查=实现_->读取开放页(目标);
        if(!查.信息){static_cast<重构_结构回执&>(回)=std::move(查);return;}
        auto& 页=实现_->开放页.at(目标.对话框标识);
        if(页.在途输出!=码{}){回.状态=判::并发冲突;return;}
        const auto& 环=*实现_->同库;
        auto 首=重构_世界树引用组合::读取队首(环.消息,环.存在,环.服务,环.值,*查.信息);
        if(!首.信息){回=std::move(首);return;}
        重构_传输凭据 入{};
        入.阶段=重构_传输阶段::领取;
        入.输出=首.信息->身份;入.序号=首.信息->序号;
        入.正文=std::move(首.信息->正文);入.时间=取得正式发布时间().纳秒;
        回=实现_->核交本次传输(目标,环.消息,环.存在,环.服务,环.值,环.动服,*查.信息,入,nullptr);
        if(!回.信息)return;
        if(回.状态!=判::新建 || 回.已核阶段!=入.阶段 || 回.信息->身份!=入.输出 ||
           回.后态==码{} || 回.动态==码{}){
            实现_->收束中=true;回.信息.reset();定键内部::失败(回,判::内部不一致);return;
        }
        页.在途输出=入.输出;页.领取后态=回.后态;页.领取动态=回.动态;
    });
}

重构_窗口消息结果 网页外设运行模块::新库收口(const 网页对话框目标& 目标,
    const 重构_窗口消息结果& 领取,bool 完整写出) noexcept {
    return 定键内部::受理<重构_窗口消息结果>([&](重构_窗口消息结果& 回){
        using 判=重构_结构结论;
        using 码=基础数据::稳定码;
        std::lock_guard 锁(实现_->互斥);
        if(!目标格式有效(目标) || !实现_->新会话匹配(目标.公开会话标识)){回.状态=判::停门;return;}
        auto 位=实现_->开放页.find(目标.对话框标识);
        if(位==实现_->开放页.end() || 领取.状态!=判::新建 || !领取.信息 ||
           领取.已核阶段!=重构_传输阶段::领取){回.状态=判::引用冲突;return;}
        auto& 页=位->second;
        const auto& 件=*领取.信息;
        if(页.在途输出==码{} || 件.身份!=页.在途输出 || 件.场景!=页.场景 || 件.窗口!=页.窗口 ||
           领取.后态!=页.领取后态 || 领取.动态!=页.领取动态){回.状态=判::引用冲突;return;}
        // HTTP 已得到最终写出结果，同一领取只能收口一次。未完整时绝不补发、回队或记为发送。
        页.在途输出={};页.领取后态={};页.领取动态={};
        if(!完整写出){回.状态=判::停门;return;}
        const bool 原收束=实现_->收束中;
        实现_->收束中=true;
        auto 查=实现_->读取开放页(目标);
        if(!查.信息){static_cast<重构_结构回执&>(回)=std::move(查);return;}
        const auto& 环=*实现_->同库;
        重构_传输凭据 入{};
        入.阶段=重构_传输阶段::完整写出;
        入.输出=件.身份;入.序号=件.序号;入.正文=件.正文;入.时间=取得正式发布时间().纳秒;
        回=实现_->核交本次传输(目标,环.消息,环.存在,环.服务,环.值,环.动服,*查.信息,入,&领取);
        if(回.信息 && 回.已核阶段==入.阶段 && 回.信息->方向==重构_消息方向::发送 &&
           回.信息->关联输出==件.身份 && 回.出站对件 && 回.出站对件->身份==件.身份 &&
           回.出站对件->表达需求==件.表达需求 && 回.出站对件->关联问题==件.关联问题 &&
           回.出站对件->答复原消息==件.答复原消息 && 回.出站对件->答复正式表达==件.答复正式表达)
            实现_->收束中=原收束;
        else if(回.信息){回.信息.reset();回.出站对件.reset();定键内部::失败(回,判::内部不一致);}
    });
}
}

namespace 海中鱼巣 {
重构_交互确认结果 网页外设运行模块::新库交互确认(const 网页对话框目标& 目标,bool 提交) noexcept {
    return 定键内部::受理<重构_交互确认结果>([&](重构_交互确认结果& 回){
        using 判=重构_结构结论;
        if(!实现_){回.状态=判::未初始化;return;}
        std::lock_guard 锁(实现_->互斥);
        if(实现_->收束中){回.状态=判::停门;return;}
        auto 查=实现_->读取开放页(目标);
        if(!查.信息){static_cast<重构_结构回执&>(回)=std::move(查);return;}
        const auto& 环=*实现_->同库;
        回=重构_世界树引用组合::办理交互确认(环.消息,环.存在,环.服务,环.值,*查.信息,提交 ? std::optional{取得正式发布时间().纳秒} : std::nullopt);
        // 未定时保全原现场，避免同会话重试。管理方只能在锁外凭已核实来源推进。
        if(回.状态==判::发布未定 || 回.状态==判::已发表读回失败)实现_->已关闭=true;
    });
}
}

#include "线程/新_自我线程类.h"
namespace 海中鱼巣 {
重构_内窗结果 网页外设运行模块::办理新库参与(const 网页对话框目标& 目标,const 重构_承接输入& 入,
    const 重构_方法登记环境& 法,重构_传输凭据* 来话,const 重构_交互确认* 轮询) noexcept {
    using namespace 定键内部;
    return 受理<重构_内窗结果>([&](重构_内窗结果& 回){
        if(!实现_){回.状态=判::未初始化;return;}
        std::lock_guard 锁(实现_->互斥);
        if(实现_->收束中){回.状态=判::停门;return;}
        auto 查=实现_->读取开放页(目标);
        if(!查.信息){static_cast<答&>(回)=std::move(查);return;}
        const auto& 环=*实现_->同库;
        const 重构_窗口出站环境 窗{环.消息,环.存在,环.服务,环.值,环.动服,*查.信息,
            来话 ? 来话->序号 : 0,来话 ? 来话->时间 : 0};
        回=新_自我线程类::办理新库本窗(窗,入,法,来话,轮询);
        if(回.状态==判::发布未定 || 回.状态==判::已发表读回失败)实现_->已关闭=true;
    });
}
重构_内窗结果 网页外设运行模块::新库本窗角色(const 网页对话框目标& 目标,const 重构_承接输入& 入,
    const 重构_方法登记环境& 法,const 重构_交互确认& 指定) noexcept {
    return 办理新库参与(目标,入,法,nullptr,&指定);
}
重构_窗口消息结果 网页外设运行模块::新库来话(const 网页对话框目标& 目标,const 重构_承接输入& 入,
    const 重构_方法登记环境& 法,重构_传输凭据 话) noexcept {
    auto 内=办理新库参与(目标,入,法,&话,nullptr);
    if(!内.信息){
        重构_窗口消息结果 回;
        static_cast<重构_结构回执&>(回)=std::move(内);
        return 回;
    }
    // 提交时重新核会话及同窗角色，关闭或换窗不得沿用先前取材。
    auto 正=新库传输(目标,std::move(话));
    // 原 M 已经成立。提示不携带业务参数，不在模块锁内反向等待管理线程。
    if(正.信息 && 正.信息->方向==重构_消息方向::接收)来话提示_();
    return 正;
}
}

namespace 海中鱼巣 {
重构_结构回执 网页外设运行模块::读取待核来话(std::vector<基础数据::稳定码>& 出) noexcept {
    using namespace 定键内部;
    return 受理<答>([&](答& 回){
        std::lock_guard 持(实现_->互斥);
        出.clear();
        if(实现_->已关闭 || 实现_->收束中 || !实现_->同库 || !实现_->活跃会话){回.状态=判::停门;return;}
        出.reserve(实现_->待重读.size());
        for(const auto& 项:实现_->待重读)出.push_back(项.first);
        回.状态=判::已读;
    });
}
重构_结构回执 网页外设运行模块::重读收件原页(基础数据::稳定码 M,本次原页& 出) noexcept {
    using namespace 定键内部;
    return 受理<答>([&](答& 回){
        std::unique_lock 持(实现_->互斥);
        auto 位=实现_->待重读.find(M);
        if(实现_->收束中 || 位==实现_->待重读.end()){回.状态=判::停门;return;}
        const auto& 原=位->second;
        auto 查=实现_->读取开放页(原.页);
        if(!查.信息){回=std::move(查);return;}
        if(查.信息->场景!=原.场景 || 查.信息->窗口!=原.窗口){回.状态=判::引用冲突;return;}
        const auto& 环=*实现_->同库;
        出={std::move(*查.信息),&环.消息,&环.值};
        回.状态=判::已读;
    });
}
重构_结构回执 网页外设运行模块::重读新库来话(基础数据::稳定码 M,const 重构_承接输入& 入,
    const 重构_原句环境& 语言,重构_原句结果& 认,
    const 重构_方法登记环境& 法,const 重构_原句结果* 工作,基础数据::变化组* 联收,
    重构_交往内容* 原窗,本次原页* 读页) noexcept {
    using namespace 定键内部;
    return 受理<答>([&](答& 回){
        std::unique_lock 持(实现_->互斥);
        auto 位=实现_->待重读.find(M);
        if(实现_->收束中 || 位==实现_->待重读.end()){回.状态=判::停门;return;}
        const auto& 原=位->second;
        auto 查=实现_->读取开放页(原.页);
        if(!查.信息){回=std::move(查);return;}
        if(查.信息->场景!=原.场景 || 查.信息->窗口!=原.窗口){回.状态=判::引用冲突;return;}
        const auto& 环=*实现_->同库;
        const 重构_窗口出站环境 窗{环.消息,环.存在,环.服务,环.值,环.动服,*查.信息,0,0};
        重构_交往内容 引{};
        回=新_自我线程类::核原来话(窗,入,法,M,原.角色,引);
        if(回.状态!=判::已读)return;
        持.unlock();
        // 由接收所有者在原角色保护下联取 M/O/S，不跨读取拼装实发依据。
        认=接收需求认知服务::办理原句(入,语言,窗,引,M,工作,联收);
        if(认.状态!=判::已读 && 认.状态!=判::新建 && 认.状态!=判::复用)
            回=static_cast<const 答&>(认);
        else if(原窗 && 工作 && 联收 && 认.状态==判::已读){
            *原窗=std::move(引);
            if(读页)*读页={std::move(*查.信息),&环.消息,&环.值};
        }
    });
}
}

#include "启动.新库装配.h"
#include "领域/结构.方法登记.h"
namespace 海中鱼巣 {
// R183 唯一设备来源。两标识、会话、窗口和实际持有队列在同一次读取中核同。
bool 网页外设运行模块::核对应队列(const 重构_窗口出站环境& 端,const 重构_内窗参与& 内,
    const 重构_表达配对& 实,基础数据::变化组& 联,重构_表达条件结果& 回){
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    auto 查=重构_世界树引用组合::核外窗投影(端.存在,端.服务,端.值,端.页.场景,&联);
    if(!查.信息){static_cast<答&>(回)=std::move(查);return false;}
    const auto& 页=*查.信息;
    if(!重构_世界树引用组合::核内窗参与(端.存在,端.服务,页,内,false,联,回,&回.标识态))return false;
    const auto& 队=页.特征[8].值史;
    const auto& F=队.当前;
    if(页.场景!=端.页.场景 || 页.窗口!=端.页.窗口 || 页.来源!=端.页.来源 ||
       页.本窗对端!=端.页.本窗对端 || F.持有者!=页.窗口 || 队.类型根!=实.队列类型 ||
       F.特征.编码!=端.页.特征[8].值史.当前.特征.编码){回.状态=判::引用冲突;return false;}
    const auto* 快=F.当前值 ? std::get_if<码>(&*F.当前值) : nullptr;
    if(!快 || *快==码{}){回.状态=判::材料缺失;return false;}
    const auto& 史=页.特征[8].状态组;
    if(史.empty()){回.状态=判::材料缺失;return false;}
    const auto& 定=史.back();
    if(定.状态.编码==码{} || 定.特征.编码!=F.特征.编码 || 定.固定值!=F.当前值){
        回.状态=判::引用冲突;return false;
    }
    回.外场=页.场景;回.外窗=页.窗口;回.队列特征=F.特征.编码;
    回.队列快照=*快;回.队列固定态=定.状态.编码;
    return true;
}
网页外设运行回调组 网页外设运行模块::绑定完整码(const 重构_承接输入& 入,const 重构_方法登记环境& 法) {
    using 判=重构_结构结论;
    using 码=基础数据::稳定码;
    using 确=网页交互确认状态;
    using 队=网页输出队列状态;
    using 阶=重构_传输阶段;
    if(!实现_ || !实现_->同库 || 实现_->世界 || !来话提示_ || !收件提示_ || !确认提示_)return {};
    // 宿主串行处理一帧，只借用本次领取回执；会话结束后不用于恢复。
    struct 在途 { 网页对话框目标 目标;重构_窗口消息结果 领取; };
    auto 帧=std::make_shared<在途>();
    网页外设运行回调组 端;
    端.会话开始=[this](std::string_view id){return 新库会话(id,true).状态==判::就绪;};
    端.会话结束=[this,帧](std::string_view id){
        if(帧->领取.信息)(void)新库收口(帧->目标,帧->领取,false);
        if(新库会话(id,false).状态!=判::就绪){
            std::lock_guard 持(实现_->互斥);实现_->已关闭=true;
        }
    };
    端.确认页面=[this](const 网页对话框目标& 页){return 新库确认页面(页).信息.has_value();};
    端.交互确认=[this,入,法](const 网页对话框目标& 页,bool 提交)->网页交互确认结果{
        auto 据=新库交互确认(页,提交);
        if(!据.信息){
            if(!提交 && 据.状态==判::未找到)return {确::未确认};
            if(据.状态==判::已发表读回失败 || 据.状态==判::发布未定)return {确::发布后内部错误};
            if(据.状态==判::停门 || 据.状态==判::资源失败 || 据.状态==判::前提变化)return {确::暂不可用};
            return {确::结构错误};
        }
        const auto& 记=*据.信息;
        bool 就绪=false;
        if(提交){
            if(!确认提示_(页))return {确::暂不可用};
        }else{
            auto 角色=新库本窗角色(页,入,法,记);
            就绪=角色.信息.has_value();
            if(!就绪 && 角色.状态!=判::未找到 && 角色.状态!=判::材料缺失 &&
               角色.状态!=判::前提变化)return {角色.状态==判::资源失败 ? 确::暂不可用 : 确::结构错误};
        }
        return {提交 ? (据.状态==判::新建 ? 确::已记录 : 确::已复用) : 确::已读取,
            记.确认,记.场景,记.窗口,记.确认UTC纳秒,就绪};
    };
    端.接收消息=[this,入,法](std::string_view 会话,std::string_view 页面,std::uint64_t 序,
        std::string_view 文,std::optional<网页事实码> 回应){
        重构_传输凭据 话{};
        话.阶段=阶::来话;话.序号=序;话.时间=取得正式发布时间().纳秒;话.正文=文;
        if(回应){
            auto p=std::get_if<码>(&回应->来源);
            if(!p || *p==码{})return false;
            话.回应输出=*p;
        }
        auto M=新库来话({std::string(会话),std::string(页面)},入,法,std::move(话));
        return M.信息 && M.已核阶段==阶::来话 && M.信息->方向==重构_消息方向::接收;
    };
    端.输出队列.领取=[this,帧](const 网页对话框目标& 页)->网页输出队列回执{
        if(帧->领取.信息)throw std::logic_error("pending outbound frame");
        帧->目标=页;
        帧->领取=新库领取(页);
        if(!帧->领取.信息){
            if(帧->领取.状态==判::已读)return {队::空,{}};
            throw std::runtime_error("outbound queue read failed");
        }
        const auto& O=*帧->领取.信息;
        return {队::已领取,网页输出队列项{页,O.序号,O.身份,O.正文,O.表达需求!=码{} || O.答复原消息!=码{}}};
    };
    端.领取收口=[this,帧](const 网页定向发送事实& 件,bool 完整){
        if(!帧->领取.信息 || 帧->目标!=件.目标)return false;
        const auto& O=*帧->领取.信息;
        if(件.正式输出消息编码!=网页事实码{O.身份} || 件.提交序号!=O.序号 || 件.UTF8正文!=O.正文)return false;
        auto 证=新库收口(件.目标,帧->领取,完整);
        帧->领取={};
        return 完整 && 证.信息 && 证.已核阶段==阶::完整写出 && 证.信息->方向==重构_消息方向::发送;
    };
    端.窗口收件=[this](const 网页定向发送事实& 件){
        const auto* p=std::get_if<码>(&件.正式输出消息编码.来源);
        if(!p || *p==码{})return false;
        重构_传输凭据 证{};
        证.阶段=阶::窗口确认;证.输出=*p;证.序号=件.提交序号;
        证.正文=件.UTF8正文;证.时间=取得正式发布时间().纳秒;
        auto 读=新库传输(件.目标,std::move(证));
        if(读.已核阶段!=阶::窗口确认 || !读.信息 || !读.出站对件)return false;
        const auto& O=*读.信息;
        const auto& S=*读.出站对件;
        return O.方向==重构_消息方向::输出 && O.身份==*p && O.序号==件.提交序号 &&
            S.方向==重构_消息方向::发送 && S.关联输出==O.身份 && S.身份!=码{} && 读.实发身份==S.身份 &&
            S.序号==O.序号 && S.原文==O.原文 &&
            S.窗口==O.窗口 && S.场景==O.场景 && O.时间>0 && O.时间<=S.时间 && S.时间<=O.收件时间 &&
            收件提示_(O.身份);
    };
    端.输出队列.清空=[this](const 网页对话框目标& 目标)->网页输出队列回执{
        std::lock_guard 持(实现_->互斥);
        实现_->收束中=true;
        auto 页=实现_->读取开放页(目标);
        if(!页.信息 || 实现_->开放页.at(目标.对话框标识).在途输出!=码{})
            throw std::runtime_error("cannot close active dialogue");
        const auto& 环=*实现_->同库;
        auto 首=重构_世界树引用组合::读取队首(环.消息,环.存在,环.服务,环.值,*页.信息);
        if(首.状态!=判::已读 || 首.信息)throw std::runtime_error("outbound queue not drained");
        return {队::空,{}};
    };
    return 端;
}
}

namespace 海中鱼巣 {
std::uint64_t 网页外设运行模块::预留同窗提交(基础数据::稳定码 原) noexcept {
    std::lock_guard 锁(实现_->互斥);
    const auto& 票=实现_->单次;
    if(!票 || 票->文.原消息!=原 || 票->字==基础数据::稳定码{} ||
       实现_->收束中 || !实现_->新会话匹配(票->位置.页.公开会话标识) ||
       实现_->末输出序==UINT64_MAX || std::chrono::steady_clock::now()>=票->截止)return 0;
    return ++实现_->末输出序;
}
bool 网页外设运行模块::有许可应答() noexcept {
#ifdef HY_EGO_ISOLATED_ASSEMBLY
    std::lock_guard 锁(实现_->互斥);
    if(!实现_->单次 || 实现_->收束中 || 实现_->已关闭 ||
       std::chrono::steady_clock::now()>=实现_->单次->截止)return true;
    DWORD n{};
    return !PeekNamedPipe(GetStdHandle(STD_INPUT_HANDLE),nullptr,0,nullptr,&n,nullptr) || n;
#else
    return false;
#endif
}
重构_结构回执 网页外设运行模块::核隔离单次(const 基础数据::库标识& 库号,const 重构_引述成文& 文,
    const 重构_表达条件结果& 配,基础数据::变化组& 联,bool 只读) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<答>([&](答& 回){
        回.状态=判::停门;
#ifdef HY_EGO_ISOLATED_ASSEMBLY
        if(!实现_ || 库号==基础数据::库标识{} || 联.前提.empty() || !联.项.empty() ||
           文.原消息==码{} || 文.问题==码{} || 文.表达==码{} || !文.原问用途齐() || 文.正文.empty() ||
           文.逻辑[0].身份==码{} || 文.逻辑[1].身份==码{} || 文.逻辑[0].身份==文.逻辑[1].身份)return;
        std::lock_guard 锁(实现_->互斥);
        auto& 主=*实现_;
        auto& 批=主.单次;
        auto it=主.待重读.find(文.原消息);
        if(主.收束中 || it==主.待重读.end() || !主.新会话匹配(it->second.页.公开会话标识))return;
        const auto& 路=it->second;
        auto 读=主.读取开放页(路.页);
        if(!读.信息){回=std::move(读);return;}
        const auto& 页=*读.信息;
        const auto& 队=页.特征.at(8);
        if(路.角色!=文.双方 || 路.场景!=配.外场 || 路.窗口!=配.外窗 || 页.场景!=路.场景 ||
           页.窗口!=路.窗口 || 队.值史.当前.特征.编码!=配.队列特征 || 队.状态组.empty() ||
           队.状态组.back().状态.编码!=配.队列固定态)return;
        const auto 现在=std::chrono::steady_clock::now();
        if(批 && 现在>=批->截止){批.reset();return;}
        auto 入=GetStdHandle(STD_INPUT_HANDLE),出=GetStdHandle(STD_OUTPUT_HANDLE);
        if(GetFileType(入)!=FILE_TYPE_PIPE || GetFileType(出)!=FILE_TYPE_PIPE || 入==出)return;
        DWORD 待{};
        if(!PeekNamedPipe(入,nullptr,0,nullptr,&待,nullptr))return;
        if(!批){
            if(只读 || 待)return;
            std::array<unsigned char,24> 随{};
            if(BCryptGenRandom(nullptr,随.data(),static_cast<ULONG>(随.size()),BCRYPT_USE_SYSTEM_PREFERRED_RNG)!=0)return;
            auto 印=[](const auto& 串){
                std::string r;
                for(unsigned char b:串){r+="0123456789abcdef"[b>>4];r+="0123456789abcdef"[b&15];}
                return r;
            };
            实现::单次交接 请{文,路,{},配.队列特征,配.队列固定态,印(随),{},0,现在+std::chrono::minutes(2)};
            // 只给继承私管道，公开会话和页标识均按字节成帧。不向网页或日志发布挑战。
            std::string 帧="HY-ASK-ONCE/1 "+请.令+" "+印(库号)+" "+印(页.来源[0])+" "+印(页.来源[1]);
            for(auto 点:{文.原消息,路.场景,路.窗口,文.双方,文.逻辑[0].身份,文.逻辑[1].身份,文.问题,文.表达}){
                auto 编=点.转十进制(4096);
                auto* 数=std::get_if<std::string>(&编);
                if(!数)return;
                帧+=" "+*数;
            }
            帧+=" "+印(文.正文)+"\n";
            if(帧.size()>4096)return;
            DWORD n{};
            if(!WriteFile(出,帧.data(),static_cast<DWORD>(帧.size()),&n,nullptr) || n!=帧.size())return;
            批.emplace(std::move(请));回.状态=判::未找到;return;
        }
        if(批->位置!=路 || 批->文!=文 || 批->队列!=配.队列特征 || 批->队列态!=配.队列固定态){
            批.reset();回.状态=判::前提变化;return;
        }
        const std::string 令="ALLOW-HY-ASK-ONCE/1 "+批->令;
        if(批->字==码{}){
            if(只读)return;
            const std::string 应=令+"\n";
            if(待>应.size()-批->缓冲.size()){批.reset();return;}
            if(待){
                std::array<char,128> 串{};
                DWORD 实{};
                if(待>串.size() || !ReadFile(入,串.data(),待,&实,nullptr) || !实){批.reset();return;}
                批->缓冲.append(串.data(),实);
            }
            if(!应.starts_with(批->缓冲)){批.reset();return;}
            if(应!=批->缓冲){回.状态=判::未找到;return;}
            批->时=取得正式发布时间().纳秒;
        }
        if(!主.同库->消息.核单次(文.原消息,批->字,令,批->时,联,回)){批.reset();return;}
        回.状态=判::已读;
#endif
    });
}
}
