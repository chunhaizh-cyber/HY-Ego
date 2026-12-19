#include "自检.学习激活.h"
#include "../线程/新_自我线程类.h"
#include "../线程/新_任务管理线程类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/新_词类.h"
#include "../核心/基础数据集.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <thread>

namespace 海中鱼巣 {
namespace {
using S = 新学习治理状态;
using B = 新任务管理操作状态;
using J = 新学习激活判断;
using T态 = 新任务状态;

bool 核迁移(新_任务类& 任务, const 新学习读据服务& 据, 新_学习类& 学习,
    const 新学习激活读据& x, bool 满足) {
    const auto 后 = 满足 ? T态::未执行但目标已满足 : T态::待查找方法;
    const auto T = x.任务, D = x.需求.需求;
    const auto t = 任务.获取任务(T);
    const auto v = 任务.获取任务虚拟存在(T);
    const auto d = 学习.读取正式学习需求(据, D);
    const auto r = 学习.读取(x.需求.记录);
    const auto f = 据.特征.读取特征完整保护(x.状态特征);
    const auto 组 = 任务.读取任务状态迁移身份组(T);
    if (!t || !v || !d.信息 || !r.记录 || !f.信息 || !组 || 组->size() != 1) return false;
    const auto m = 任务.读取任务状态迁移记录(组->front());
    if (!m || !d.信息->活动 || d.信息->记录 != x.需求.记录 || d.信息->词条 != x.需求.词条
        || t->需求节点 != D || v->任务节点 != T || t->任务虚拟存在节点 != x.虚拟存在
        || v->节点 != x.虚拟存在 || v->任务状态特征节点 != x.状态特征
        || t->当前状态 != 后 || v->当前状态 != 后 || t->最近执行实例节点 || t->完成结算节点
        || t->当前候选方法材料节点 || t->方法实例节点 || t->方法执行组织节点
        || f.信息->特征.当前值 != 新特征准确值{std::int64_t(后)}
        || m->任务引用.任务节点 != T || m->任务引用.虚拟存在节点 != v->节点
        || m->任务引用.状态特征节点 != x.状态特征 || m->执行主体节点 != x.需求.自我
        || m->前状态值 != std::int64_t(T态::已建立) || m->后状态值 != std::int64_t(后)
        || m->原因材料引用组 != std::vector<稳定编码>{D}
        || m->原因种类 != (满足 ? 新任务状态迁移原因种类::执行前目标收束 : 新任务状态迁移原因种类::准备查找方法)
        || r.记录->修订 != x.记录修订 || r.记录->来源组.size() != x.已承接来源.size()) return false;
    for (const auto& p : r.记录->来源组) {
        if (p.进度 != 新学习进度::已承接 || p.任务 != T || p.需求 != D) return false;
        std::printf("S7B M=%llu step=%llu handoff=%llu D=%llu T=%llu\n", p.来源.原消息.值, p.步骤, p.交接号, D.值, T.值);
    }
    const auto 单 = 任务.读取任务调度材料(T);
    const auto 全 = 任务.读取任务调度材料();
    const auto 查 = 任务.查询可查找方法任务();
    std::printf("S7B D=%llu T=%llu Vt=%llu F=%llu record=%llu from=%lld to=%lld reason=%d E=%llu count=%zu\n",
        D.值, T.值, v->节点.值, x.状态特征.值, m->节点.值, m->前状态值, m->后状态值,
        int(m->原因种类), m->执行主体节点.值, 组->size());
    return 单.状态 == 新任务调度读取状态::已读取 && 单.项组.empty()
        && 全.状态 == 新任务调度读取状态::已读取 && std::ranges::none_of(全.项组,
            [&](const auto& i) { return i.定位.任务节点 == T; })
        && 查.状态 == 新任务操作状态::已找到 && std::ranges::find(查.任务节点组, T) == 查.任务节点组.end();
}
}

bool 核独立学习激活(新_学习类& 学习, const 新学习读据服务& 据, 新_任务类& 任务,
    新_自我线程类& 自我, 新_任务管理线程类& 管理, 概念_名称关系类& 名称,
    稳定编码 C, 新学习提交 原, const 新学习来源& 另, const 新学习提交& 乙) {
    using namespace std::chrono;
    const auto 截止 = steady_clock::now() + seconds(40);
    const auto 等 = [&](auto 条件) {
        while (steady_clock::now() < 截止) {
            if (条件()) return true;
            std::this_thread::sleep_for(milliseconds(5));
        }
        return false;
    };
    const auto 首 = 学习.登记或补充(原);
    if (首.状态 != S::已建立 || !自我.绑定任务管理(管理).成功()
        || !自我.配置消息处理({16, 10}).成功() || !自我.绑定独立学习交接(学习)
        || 管理.启动({16, 10, 1000, true}, 5000).状态 != B::已完成) return false;
    const auto 启 = 自我.启动(5000);
    新学习激活读取结果 甲证, 乙证;
    const auto 承接 = [&](新学习记录标识 id, std::size_t n) {
        return 等([&] {
            const auto r = 学习.读取(id);
            return r.记录 && r.记录->来源组.size() == n && std::ranges::all_of(r.记录->来源组,
                [](const auto& p) { return p.进度 == 新学习进度::已承接; });
        });
    };
    const bool 完成 = 启.成功() && [&] {
        if (!承接(首.记录, 1)) return false;
        const auto 重 = 学习.登记或补充(原);
        if (重.状态 != S::已复用 || 重.记录 != 首.记录 || 重.来源序号 != 1) return false;
        auto 次 = 原;
        次.来源 = 另;
        const auto 二 = 学习.登记或补充(次);
        if (二.状态 != S::已补充 || 二.记录 != 首.记录 || 二.来源序号 != 2 || !承接(首.记录, 2)) return false;
        const auto 末 = 学习.登记或补充(乙);
        if (末.状态 != S::已建立 || 末.记录 == 首.记录 || !承接(末.记录, 1)) return false;
        if (!等([&] { const auto p = 管理.读取快照(); return !p.直属学习已开放 && p.待复核学习任务数 == 2; })) return false;
        const auto 甲记 = 学习.读取(首.记录), 乙记 = 学习.读取(末.记录);
        if (!甲记.记录 || !乙记.记录) return false;
        const auto& a = 甲记.记录->来源组.front();
        const auto& b = 乙记.记录->来源组.front();
        if (a.需求 == b.需求 || a.任务 == b.任务 || a.来源 != 原.来源 || b.来源 != 乙.来源
            || 甲记.记录->来源组.back().来源 != 另 || 甲记.记录->来源组.back().任务 != a.任务
            || 甲记.记录->来源组.back().需求 != a.需求) return false;
        std::printf("S7B preopen pending=2 A=%llu B=%llu reused=%llu\n", a.任务.值, b.任务.值, 重.来源序号);
        const auto 取 = [&](const auto& p) { return 任务.读取学习激活资格(p.需求, p.任务, {}); };
        const auto 未迁 = [&](const auto& p) {
            const auto ids = 任务.读取任务状态迁移身份组(p.任务);
            return ids && ids->empty() && 任务.读取任务所属需求(p.任务).需求节点 == p.需求;
        };
        const auto 空 = 取(a), 另空 = 取(b);
        if (!空.信息 || !另空.信息 || 空.信息->判断 != J::首次目标未满足 || 另空.信息->判断 != J::首次目标未满足
            || !未迁(a) || !未迁(b) || !空.信息->名称特征) return false;
        const auto 建 = 名称.建立或取得名称关系(C, 原.所求.对象);
        if (建.状态 != 概念名称关系建立状态::已建立 || !建.名称关系节点) return false;
        const auto 名 = 名称.获取名称关系(*建.名称关系节点);
        const auto 特 = 据.特征.读取特征完整保护(*空.信息->名称特征);
        const auto 旧 = 全局基础数据集.核验联合节点预期(空.信息->保护);
        甲证 = 取(a);
        乙证 = 取(b);
        if (!名.信息 || 名.信息->词条节点 != 原.所求.对象 || 名.信息->概念节点 != C
            || !特.信息 || std::ranges::find(特.信息->特征.历史不同值, 新特征准确值{C}) == 特.信息->特征.历史不同值.end()
            || 旧 != 基础节点组追加状态::预期不符 || !甲证.信息 || 甲证.信息->判断 != J::目标已满足
            || 甲证.信息->命中关系与概念.size() != 1 || 甲证.信息->命中关系与概念.front() != std::pair{*建.名称关系节点, C}
            || !乙证.信息 || 乙证.信息->判断 != J::首次目标未满足 || !未迁(a) || !未迁(b)) return false;
        std::printf("S7B W=%llu F=%llu relation=%llu C=%llu prior=%u A=satisfied B=missing\n",
            原.所求.对象.值, 空.信息->名称特征->值, 建.名称关系节点->值, C.值, unsigned(旧));
        if (管理.开放直属学习激活().状态 != B::已完成) return false;
        return 等([&] {
            const auto p = 管理.读取快照();
            return p.直属学习已开放 && !p.待复核学习任务数;
        });
    }();
    const auto 普 = 管理.读取快照();
    学习.停止接单();
    (void)学习.绑定学习提醒({});
    (void)自我.请求停止();
    (void)管理.请求停止();
    const auto 自停 = 自我.等待停止(5000);
    const auto 管停 = 管理.等待停止(5000);
    const auto 终 = 管理.读取快照();
    const bool 收齐 = 自停.成功() && 自停.生命周期 == 新自我线程生命周期::已停止
        && 管停.状态 == B::已完成 && 管停.生命周期 == 新任务管理生命周期::已停止
        && 自我.核收停止前学习交接(管理) && !终.活动工作数 && !终.调度扫描在途
        && !终.直属学习已开放 && !终.待复核学习任务数 && 管理.开放直属学习激活().状态 == B::入口拒绝;
    std::printf("S7B completed=%d pending=%llu drained=%d\n", 完成, 普.待复核学习任务数, 收齐);
    if (!收齐 || !完成 || !普.服务值结算需求 || !普.服务值结算任务 || !甲证.信息 || !乙证.信息) return false;
    const auto T = *普.服务值结算任务;
    const auto 单 = 任务.读取任务调度材料(T);
    const auto 全 = 任务.读取任务调度材料();
    std::printf("S7B ordinary D=%llu T=%llu single=%zu all=%zu\n", 普.服务值结算需求->值, T.值, 单.项组.size(), 全.项组.size());
    return 任务.读取任务所属需求(T).需求节点 == 普.服务值结算需求
        && 单.状态 == 新任务调度读取状态::已读取 && 单.项组.size() == 1
        && 全.状态 == 新任务调度读取状态::已读取
        && std::ranges::any_of(全.项组, [T](const auto& i) { return i.定位.任务节点 == T; })
        && 核迁移(任务, 据, 学习, *甲证.信息, true) && 核迁移(任务, 据, 学习, *乙证.信息, false);
}
} // namespace 海中鱼巣
