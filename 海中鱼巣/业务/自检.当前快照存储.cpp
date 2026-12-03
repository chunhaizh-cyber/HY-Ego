#include "自检.当前快照存储.h"
#include "../核心/基础数据集.持久运行包.h"

#include "新_世界树类.h"
#include "内部治理.世界.h"
#include "动作概念.方法投影服务.h"
#include "../线程/新_自我线程类.h"
#include "信息参数.读取服务.h"
#include "../领域/新_需求类.h"
#include <array>
#include "../领域/关系概念类.h"
#include "../领域/关系处理服务.h"

#include <algorithm>

#include <bit>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <string_view>
#include <thread>

namespace 海中鱼巣 {

struct 正式隔离快照关系夹具 final {
    static bool 核对B(const std::filesystem::path& 根);
    static bool 核对指代();
    static bool 核对(const std::filesystem::path& 根) {
        using RS = 统一关系状态;
        using PS = 基础持久状态;
        auto [打开, 独占会话] = 基础持久运行包::打开(根);
        if (打开 != PS::空仓 || !独占会话 || 独占会话->读取()
            || !基础持久运行包::可开始首份(全局基础数据集)) return false;
        // 已由快照验证入口限定临时路径。使用同一个正式世界及全局数据服务，
        // 由当前隔离进程独占其未绑定阶段，再由同一个持久会话生成并认定正式视图。
        std::shared_ptr<基础持久运行包> 会话(std::move(独占会话));
        新_世界树类 世界;
        const auto 初始化 = 世界.初始化();
        if (!世界.已初始化() || !初始化.世界树根场景) return false;
        auto 服务 = 世界.获取事实服务引用();
        if (!服务.语言服务.初始化() || !有效(自然语言组织根节点)) return false;
        const auto 场景 = *初始化.世界树根场景;
        const auto a = 服务.场景服务.建立区间成员存在(场景, {});
        if (!a.存在节点) return false;
        const auto b = 服务.场景服务.建立区间成员存在(场景, {a.存在节点, {}});
        if (!b.存在节点) return false;
        const auto c = 服务.场景服务.建立区间成员存在(场景, {b.存在节点, {}});
        const auto d = 服务.场景服务.建立区间成员存在(场景, {a.存在节点, {}});
        if (!c.存在节点 || !d.存在节点) return false;

        关系概念类 登记;
        using I = 统一关系信息类型;
        using V = 统一关系可见性;
        const 统一关系定义 基础{
            {{0, I::存在, V::对外, 1, 1}, {1, I::存在, V::对外, 0, -1}},
            统一关系基础体{统一关系选择器::存在直接组成, 0, 1}};
        const auto 基础项 = 登记.登记隔离关系定义(*会话, 自然语言组织根节点, 基础,
            "HY-Ego/7280/统一关系/定义/直接组成");
        if (基础项.状态 != RS::已建立 || !基础项.身份) return false;
        const auto 同义 = 登记.登记隔离关系定义(*会话, 自然语言组织根节点, 基础,
            "HY-Ego/7280/统一关系/定义/夹具复用对照");
        if (同义.状态 != RS::已复用 || 同义.身份 != 基础项.身份) return false;
        const auto R = *基础项.身份;
        const 统一关系定义 复合{
            {{0, I::存在, V::对外, 1, 1}, {1, I::存在, V::内部, 1, 1},
             {2, I::存在, V::对外, 0, -1}},
            std::vector<统一关系子项>{{R, {{0, 1}, {1, 2}}}, {R, {{0, 0}, {1, 1}}}}};
        const auto 连续 = 登记.登记隔离关系定义(*会话, 自然语言组织根节点, 复合, {});
        if (连续.状态 != RS::已建立 || !连续.身份) return false;
        const auto [准备, 候选] = 会话->准备首份(全局基础数据集);
        if (准备 != PS::已读取 || !候选 || 会话->提交首份(*候选) != PS::已提交
            || 全局基础数据集.认定已提交首份并绑定恢复权威(会话) != PS::已读取) return false;
        if (登记.登记隔离关系定义(*会话, 自然语言组织根节点, 基础, {}).状态 != RS::写入拒绝)
            return false;

        const auto 视图 = 会话->读取();
        if (!视图 || 登记.读取关系定义(*视图, R).状态 != RS::已读取) return false;
        const 统一关系只读上下文 上下文{*视图, *会话};
        关系处理服务 关系(登记, 服务.存在服务, 服务.特征服务);
        const auto 使用 = 关系.形成关系使用(上下文, R, {{0, *a.存在节点}});
        if (使用.状态 != RS::已读取 || !使用.使用) return false;
        const auto 枚举 = 关系.补全关系参数(上下文, *使用.使用, 1);
        auto 预期 = std::vector<统一关系参数值>{*b.存在节点, *d.存在节点};
        std::sort(预期.begin(), 预期.end());
        if (枚举.状态 != RS::已完整枚举 || 枚举.候选 != 预期 || 枚举.正式读据.empty())
            return false;
        const auto 真 = 关系.判断关系(上下文, {R, {{0, *a.存在节点}, {1, *b.存在节点}}});
        const auto 假 = 关系.判断关系(上下文, {R, {{0, *a.存在节点}, {1, *c.存在节点}}});
        const auto 联接 = 关系.判断关系(上下文, {*连续.身份, {{0, *a.存在节点}, {2, *c.存在节点}}});
        const auto 无联接 = 关系.判断关系(上下文, {*连续.身份, {{0, *a.存在节点}, {2, *d.存在节点}}});
        const auto 空 = 关系.读取关系候选(上下文, {R, {{0, *c.存在节点}}});
        if (真.状态 != RS::成立 || 假.状态 != RS::不成立 || 联接.状态 != RS::成立
            || 无联接.状态 != RS::不成立 || 空.状态 != RS::已完整枚举 || !空.候选.empty()
            || 联接.见证.size() != 1) return false;

        const auto 逆向 = 关系.判断关系(上下文, {R, {{0, *b.存在节点}, {1, *a.存在节点}}});
        const auto 错型 = 关系.判断关系(上下文, {R, {{0, *a.存在节点}, {1, R}}});
        const auto 缺参 = 关系.判断关系(上下文, {R, {{1, *b.存在节点}}});
        if (逆向.状态 != RS::不成立 || 错型.状态 != RS::类型不适用
            || 缺参.状态 != RS::未绑定 || !错型.正式读据.empty() || !错型.见证.empty())
            return false;

        const auto& 行 = 联接.见证.front();
        return std::find(行.begin(), 行.end(), 统一关系绑定{1, *b.存在节点}) != 行.end();
    }
};

bool 正式隔离快照关系夹具::核对B(const std::filesystem::path& 根) {
    using RS = 统一关系状态;
    using PS = 基础持久状态;
    using I = 统一关系信息类型;
    using C = 统一关系选择器;
    using V = 统一关系可见性;
    using 参数 = 统一关系参数值;
    const auto 核验 = [](bool 成立, const char* 位置) {
        if (!成立) std::fprintf(stderr, "pack-unified-relation-b assertion failed: %s\n", 位置);
        return 成立;
    };
    auto [打开, 独占] = 基础持久运行包::打开(根);
    if (!核验(打开 == PS::空仓 && 独占 && !独占->读取()
            && 基础持久运行包::可开始首份(全局基础数据集), "empty store and write qualification")) return false;
    auto 会话 = std::shared_ptr<基础持久运行包>(std::move(独占));
    新_世界树类 世界;
    const auto 初始化 = 世界.初始化();
    if (!核验(世界.已初始化() && 初始化.世界树根场景.has_value(), "world")) return false;
    auto 服务 = 世界.获取事实服务引用();
    if (!核验(服务.语言服务.初始化() && 有效(自然语言组织根节点), "registry owner")) return false;
    auto& 概念 = 服务.特征概念服务;
    auto& 特征 = 服务.特征服务;
    const auto 温度 = 特征.建立或取得先天温度类型概念();
    if (!核验(温度.信息 && 温度.信息->完整域.单位, "formal FT")) return false;
    const auto FT = 温度.信息->节点;
    const auto 单位 = *温度.信息->完整域.单位;
    const auto FC根 = FT;
    const auto 场景 = *初始化.世界树根场景;
    constexpr std::int64_t 温值 = 23;
    const auto 有值 = 服务.场景服务.建立成员存在(场景, {{}, {{FC根, 温值}}},
        新状态强时间{新状态时间语义::实例绝对UTC, 1});
    const auto 无值 = 服务.场景服务.建立区间成员存在(场景, {});
    const auto 空 = 服务.场景服务.建立区间成员存在(场景, {});
    if (!核验(有值.存在节点 && 有值.初始状态节点组.size() == 1 && 无值.存在节点 && 空.存在节点,
            "existence fixture members")) return false;
    const auto 状态 = 服务.状态服务.获取状态(有值.初始状态节点组.front());
    const auto 缺值F = 服务.存在服务.添加无当前值特征(*无值.存在节点, FC根);
    const auto 先天 = 概念.获取先天特征概念();
    if (!核验(状态 && 缺值F.特征节点 && 先天, "feature instance preparation")) return false;
    const auto 坐标 = 概念.获取特征概念(先天->三维空间坐标);
    const auto* 坐标域 = 坐标 ? std::get_if<特征概念结构化I64值域>(&坐标->值域) : nullptr;
    if (!核验(坐标域 && !坐标域->分量.empty() && 坐标域->分量.front().单位
            && *坐标域->分量.front().单位 != 单位, "independent nonmatching unit")) return false;
    const auto 其他单位 = *坐标域->分量.front().单位;
    const auto 非I64 = 服务.存在服务.添加无当前值特征(*有值.存在节点, 先天->RGB颜色);
    if (!核验(非I64.特征节点.has_value(), "out-of-scope material still held")) return false;

    关系概念类 登记;
    auto 建定义 = [&](C 选择器, I 入, I 出, std::int64_t 最小, std::int64_t 最大, std::optional<std::string_view> 自键) {
        const 统一关系定义 定义{
            {{0, 入, V::对外, 1, 1}, {1, 出, V::对外, 最小, 最大}}, 统一关系基础体{选择器, 0, 1}};
        return 登记.登记隔离关系定义(*会话, 自然语言组织根节点, 定义, 自键);
    };
    const auto 持有 = 建定义(C::顶层特征持有, I::存在, I::特征实例, 0, -1,
        "HY-Ego/7280/统一关系/定义/顶层特征持有");
    const auto 类型 = 建定义(C::实例正式类型, I::特征实例, I::正式特征类型, 1, 1,
        "HY-Ego/7280/统一关系/定义/实例正式类型");
    const auto 当前 = 建定义(C::直接I64当前准确值, I::特征实例, I::带单位I64, 0, 1,
        "HY-Ego/7280/统一关系/定义/直接I64当前准确值");
    for (const auto* 项 : {&持有, &类型, &当前})
        if (!核验(项->状态 == RS::已建立 && 项->身份, "definition establishment")) return false;
    const auto [准备, 候选] = 会话->准备首份(全局基础数据集);
    if (!核验(准备 == PS::已读取 && 候选 && 会话->提交首份(*候选) == PS::已提交
            && 全局基础数据集.认定已提交首份并绑定恢复权威(会话) == PS::已读取, "snapshot commit and bind"))
        return false;
    if (!核验(建定义(C::实例正式类型, I::特征实例, I::正式特征类型, 1, 1, {}).状态 == RS::写入拒绝,
            "bound definition write refusal")) return false;
    const auto 视图 = 会话->读取();
    if (!核验(static_cast<bool>(视图), "fixed official view")) return false;
    for (const auto* 项 : {&持有, &类型, &当前})
        if (!核验(登记.读取关系定义(*视图, *项->身份).状态 == RS::已读取, "definition readback")) return false;
    const 统一关系只读上下文 上下文{*视图, *会话};
    关系处理服务 关系(登记, 服务.存在服务, 特征);
    const 统一关系特征实例 F{状态->来源实例特征节点};
    const 统一关系特征实例 未知F{*缺值F.特征节点};
    const auto 判断 = [&](稳定编码 R, 参数 左, 参数 右) {
        return 关系.判断关系(上下文, {R, {{0, std::move(左)}, {1, std::move(右)}}});
    };
    const auto 持有使用 = 关系.形成关系使用(上下文, *持有.身份, {{0, *有值.存在节点}});
    if (!核验(持有使用.状态 == RS::已读取 && 持有使用.使用, "typed use")) return false;
    const auto 全部 = 关系.补全关系参数(上下文, *持有使用.使用, 1);
    auto 预期 = std::vector<参数>{F, 统一关系特征实例{*非I64.特征节点}};
    std::sort(预期.begin(), 预期.end());
    const auto 空持有 = 关系.读取关系候选(上下文, {*持有.身份, {{0, *空.存在节点}}});
    if (!核验(全部.状态 == RS::已完整枚举 && 全部.候选 == 预期 && !全部.正式读据.empty()
            && 空持有.状态 == RS::已完整枚举 && 空持有.候选.empty() && !空持有.正式读据.empty()
            && 判断(*持有.身份, *无值.存在节点, 未知F).状态 == RS::成立
            && 判断(*持有.身份, *有值.存在节点, 未知F).状态 == RS::不成立, "B021 complete holdings"))
        return false;
    const auto 读类型 = 关系.读取关系候选(上下文, {*类型.身份, {{0, F}}});
    const auto 核状态 = [&](RS 实际, RS 应为, const char* 位置) {
        if (实际 == 应为) return true;
        std::fprintf(stderr, "pack-unified-relation-b state: %s expected=%u actual=%u\n",
            位置, static_cast<unsigned>(应为), static_cast<unsigned>(实际));
        return false;
    };
    if (!核状态(读类型.状态, RS::已完整枚举, "B023 return formal type")
        || !核验(读类型.候选 == std::vector<参数>{统一关系正式特征类型{FT}} && !读类型.正式读据.empty(),
            "B023 identity and proof")
        || !核状态(判断(*类型.身份, F, 统一关系正式特征类型{FT}).状态, RS::成立, "B023 matching FT")
        || !核状态(判断(*类型.身份, 未知F, 统一关系正式特征类型{FT}).状态, RS::成立, "B023 type without value"))
        return false;
    const 统一关系带单位I64 温度值{温值, 单位};
    const auto 读值 = 关系.读取关系候选(上下文, {*当前.身份, {{0, F}}});
    const auto 读未知 = 关系.读取关系候选(上下文, {*当前.身份, {{0, 未知F}}});
    return 核验(读值.状态 == RS::已完整枚举 && 读值.候选 == std::vector<参数>{温度值}
        && 读未知.状态 == RS::当前值未知 && 读未知.候选.empty()
        && 读未知.见证.empty() && !读未知.正式读据.empty()
        && 判断(*当前.身份, F, 温度值).状态 == RS::成立
        && 判断(*当前.身份, F, 统一关系带单位I64{温值 + 1, 单位}).状态 == RS::不成立
        && 判断(*当前.身份, F, 统一关系带单位I64{温值, 其他单位}).状态 == RS::单位不适用
        && 判断(*当前.身份, 未知F, 温度值).状态 == RS::当前值未知
        && 判断(*当前.身份, F, FT).状态 == RS::类型不适用
        && 关系.判断关系(上下文, {*当前.身份, {{1, 温度值}}}).状态 == RS::未绑定,
        "B025 current I64, absence and non-success");
}

bool 正式隔离快照关系夹具::核对指代() {
    using A = 基础节点组追加状态;
    using C = 特征概念规则状态;
    using S = 新接收指代调用状态;
    using F = 新特征类型读取状态;
    const auto 核验 = [](bool 成功, const char* 步骤) {
        std::printf("%s %s\\n", 步骤, 成功 ? "PASS" : "FAIL");
        return 成功;
    };
    新_世界树类 世界;
    const auto 初始化 = 世界.初始化();
    if (!核验(世界.已初始化() && 初始化.世界树根场景.has_value(), "reference-world")) return false;
    auto 服务 = 世界.获取事实服务引用();
    auto& 概念 = 服务.特征概念服务;
    auto& 特征 = 服务.特征服务;
    auto& 值 = 服务.特征值服务;
    新_需求类 需求(值, 服务.存在服务, 特征, 概念, 服务.二次特征概念服务, 服务.存在概念服务);
    const std::array<const 正式概念身份读取接口*, 2> 提供者{&概念, &服务.存在概念服务};
    const auto 范围 = 服务.存在概念服务.读取存在根概念保护();
    if (!核验(范围.状态 == 正式概念读取状态::已读取 && 范围.信息.has_value(), "reference-content-owner")) return false;
    const 特征概念定义 定义{特征概念材料物理类型::信息节点引用,
        特征概念信息引用值域{信息引用语义::信息对象, 范围.信息->节点}, {},
        特征概念比较规则::信息引用身份精确, 特征概念聚合规则::不自动聚合};
    const auto 槽 = 概念.建立或取得先天特征类型槽({先天特征类型槽::指代关系, 定义}, 值, 提供者);
    if (!核验(槽.状态 == C::已完成 && 槽.类型根 && !槽.完整保护组.empty(), "reference-concept-slot")) return false;
    const auto 类型 = *槽.类型根;
    const auto 槽读 = 概念.读取先天特征类型槽(先天特征类型槽::指代关系);
    const auto 概念读 = 概念.读取特征概念定义保护(类型);
    if (!核验(槽读.状态 == C::已完成 && 槽读.类型根 == 类型 && 概念读.信息
            && 概念读.信息->类型根 == 类型 && 概念读.信息->定义.值域 == 定义.值域,
            "reference-concept-independent-readback")) return false;
    指代目标保护读取服务 保护(服务.存在服务, 需求, 值, 提供者);
    服务.语言服务.初始化表达组织知识结构();
    if (!核验(服务.语言服务.配置指代关系(类型, 特征, 值, 服务.状态服务,
            [&](const auto& 候选) { return 保护.读取指代目标保护(候选); }) == S::已完成,
            "reference-language-owner-binding")) return false;

    const auto 场景 = *初始化.世界树根场景;
    const auto 甲 = 服务.场景服务.建立区间成员存在(场景, {});
    const auto 乙 = 服务.场景服务.建立区间成员存在(场景, {});
    if (!核验(甲.存在节点 && 乙.存在节点, "reference-targets")) return false;
    const auto E = *甲.存在节点;
    const auto 集合 = 值.保存或取得特征值(材料物理类型::U64数组,
        std::vector<std::uint64_t>{E.值, 乙.存在节点->值});
    if (!核验(有效(集合), "reference-collection-material")) return false;
    const auto 直接 = 保护.读取指代目标保护(新接收指代直接目标{新绑定指称{新指称类别::存在, E, 范围.信息->节点}});
    const auto 成员 = 保护.读取指代目标保护(新接收指代集合值{集合, {E, *乙.存在节点}});
    const auto 错组 = 保护.读取指代目标保护(新接收指代集合值{集合, {E}});
    if (!核验(直接.状态 == S::已完成 && 直接.信息 && 直接.信息->目标() == E
            && 成员.状态 == S::已完成 && 成员.信息 && 成员.信息->目标() == 集合
            && 错组.状态 == S::输入拒绝, "reference-target-qualification")) return false;

    const auto 持有键 = 全局基础数据集.新建节点();
    基础节点组追加请求 请求;
    请求.新节点组.resize(2);
    auto 准备 = 特征.准备指代关系实例初建组(类型, std::move(请求),
        {{基础组内节点引用{0}, 持有键, *直接.信息},
         {基础组内节点引用{1}, 持有键, *成员.信息}});
    if (!核验(准备.状态 == A::已完成 && 准备.准备, "reference-prepare-instances")) return false;
    const auto 状态绑定 = 服务.状态服务.取得特征状态构造绑定();
    const auto 场景绑定 = 服务.场景服务.取得场景状态参与绑定(场景);
    if (!核验(服务.状态服务.准备指代关系状态组(状态绑定, *准备.准备,
            {新状态时间语义::实例绝对UTC, 1}) == A::已完成
            && 服务.场景服务.封存指代关系状态组挂接(场景绑定, *准备.准备) == A::已完成,
            "reference-state-scene-seal")) return false;
    const auto 提交 = 特征.提交指代关系初建组(*准备.准备);
    if (!核验(提交.状态 == A::已完成 && 提交.片段回执组.size() == 2
            && 提交.片段回执组.front().新节点组().size() == 8, "reference-instance-publication")) return false;
    const auto& 节点 = 提交.片段回执组.front().新节点组();
    const auto 读直接 = 特征.读取特征直接引用当前值(节点[2], 类型, 节点[0]);
    const auto 读集合 = 特征.读取特征直接引用当前值(节点[4], 类型, 节点[1]);
    const auto 错型 = 特征.读取特征直接引用当前值(节点[2], 范围.信息->节点, 节点[0]);
    return 核验(读直接.状态 == F::已读取 && 读直接.当前引用 == E
            && 读集合.状态 == F::已读取 && 读集合.当前引用 == 集合
            && 错型.状态 == F::特征不存在
            && 特征.读取当前特征类型(节点[2]).特征类型根 == 类型
            && 特征.读取当前特征类型(节点[4]).特征类型根 == 类型,
            "reference-current-values-and-type");
}

namespace {
using S = 基础持久状态;

基础快照映像 示例(bool 第二版) {
    基础快照映像 r;
    r.数据集身份[0] = 42;
    r.下一个编码 = 第二版 ? 12 : 11;
    r.节点组 = {{{1}}, {{2}}, {{3}}};
    r.外部关系组 = {{{4}, {1}, {2}, 基础外部关系类型::父子, -1}};
    r.字段关系组 = {
        {{5}, {1}, {3}, 稳定编码{2}},
        {{6}, {1}, {3}, 基础值{第二版 ? std::int64_t{30} : (std::numeric_limits<std::int64_t>::min)()}},
        {{7}, {1}, {3}, 基础值{std::vector<std::int64_t>{-1, 0, 1}}},
        {{8}, {1}, {3}, 基础值{std::vector<std::uint64_t>{0, (std::numeric_limits<std::uint64_t>::max)()}}},
        {{9}, {2}, {3}, 基础值{std::string{"A\0B", 3}}}
    };
    return r;
}

bool 验证编解码() {
    const auto 原文 = 示例(false);
    const auto [编码状态, 字节] = 编码基础快照(原文);
    if (编码状态 != S::已读取 || 字节.size() < 4 || 字节[0] != 1 || 字节[1] || 字节[2] || 字节[3])
        return false;
    const auto [状态, 映像] = 解码基础快照(字节);
    if (状态 != S::已读取 || 映像 != 原文) return false;
    auto 破坏 = 字节;
    破坏[0] = 2;
    if (解码基础快照(破坏).first != S::格式不支持) return false;
    破坏 = 字节;
    破坏.pop_back();
    if (解码基础快照(破坏).first != S::材料不完整) return false;
    auto 不合法 = 原文;
    不合法.节点组[1] = 不合法.节点组[0];
    if (编码基础快照(不合法).first != S::结构冲突) return false;
    不合法 = 原文;
    不合法.外部关系组[0].目标节点 = {10};
    if (编码基础快照(不合法).first != S::结构冲突) return false;
    不合法 = 原文;
    不合法.字段关系组[0].内容 = 稳定编码{10};
    if (编码基础快照(不合法).first != S::结构冲突) return false;
    return true;
}

bool 核对运行视图(const 基础持久运行包::视图& 视图, bool 第二版) {
    if (!视图) return false;
    const auto 映像 = 示例(第二版);
    const auto& 结构 = 视图->结构();
    return 视图->数据集身份() == 映像.数据集身份 && 视图->下一个编码() == 映像.下一个编码
        && 结构.查询节点({1}) == 映像.节点组[0]
        && 结构.查询源关系({1}, 基础外部关系类型::父子) == 映像.外部关系组
        && 结构.查询目标关系({2}, 基础外部关系类型::父子) == 映像.外部关系组
        && 结构.查询字段({1}, {3}) == std::vector<基础字段关系>(
            映像.字段关系组.begin(), 映像.字段关系组.begin() + 4)
        && 结构.查询字段({2}, {3}) == std::vector<基础字段关系>{映像.字段关系组.back()}
        && 结构.查询目标字段({2}, {3}) == std::vector<基础字段关系>{映像.字段关系组.front()}
        && 结构.有入向字段引用({2});
}

bool 核对组合视图(const 基础持久运行包::视图& 视图) {
    if (!视图 || 视图->下一个编码() != 13) return false;
    const auto& 结构 = 视图->结构();
    const auto 值 = 结构.查询字段关系({6});
    const auto 关联 = 结构.查询字段({11}, {3});
    return 值 && 值->内容 == 基础字段内容{基础值{std::int64_t{30}}}
        && 结构.查询节点({11}).has_value() && 关联.size() == 1
        && 关联.front().编码 == 稳定编码{12} && 关联.front().内容 == 基础字段内容{稳定编码{1}};
}

bool 验证持久组合(const std::shared_ptr<基础持久运行包>& 会话, std::string_view 操作) {
    using A = 基础节点组追加状态;
    auto& 运行 = *会话;
    const auto 前 = 运行.读取();
    基础数据集 入口, 旧活动;
    if (!有效(旧活动.新建节点()) || 基础持久运行包::绑定恢复权威(旧活动, 会话) != S::入口拒绝
        || 基础持久运行包::绑定恢复权威(入口, 会话) != S::已读取
        || 基础持久运行包::绑定恢复权威(入口, 会话) != S::已读取
        || 入口.查询节点({1}) != std::optional{基础节点{{1}}}
        || 入口.查询字段({1}, {3}) != 前->结构().查询字段({1}, {3})
        || 有效(入口.新建节点()) || 有效(入口.新建节点({1}))
        || 入口.原子建立节点({}).状态 != 基础结构操作状态::入口拒绝
        || 入口.原子建立节点组({基础组内新节点{}}).状态 != 基础结构操作状态::入口拒绝
        || 入口.删除字段({6}) || 入口.删除关系({4})
        || 有效(入口.添加字段节点({1}, {3}, {2}))
        || 入口.修改字段值({6}, 基础值{std::int64_t{999}})) return false;
    if (操作 == "pack-composite-read")
        return 核对组合视图(前) && 入口.查询节点({11}).has_value()
            && 入口.查询字段关系({6}) == 前->结构().查询字段关系({6});
    if (!核对运行视图(前, false)) return false;
    基础节点组追加请求 请求;
    请求.新节点组.push_back({{{{3}, 稳定编码{1}}}});
    const auto 核验 = 前->结构().查询节点组完整结构({{1}});
    if (核验.状态 != 基础结构操作状态::已完成 || 核验.节点组.size() != 1 || !核验.节点组.front().快照)
        return false;
    请求.预期联合节点组.push_back(*核验.节点组.front().快照);
    请求.替换字段组.push_back({{6}, 基础值{std::int64_t{30}}});
    const auto 封存 = 入口.封存原子追加片段(请求);
    if (封存.状态 != A::已完成 || !封存.片段) return false;
    const std::vector<基础封存追加片段> 片段组{*封存.片段};
    if (入口.原子追加节点组(请求).状态 != A::入口拒绝
        || 入口.原子追加封存片段组(片段组).状态 != A::入口拒绝 || 运行.读取() != 前)
        return false;
    if (操作 == "pack-composite-unknown") {
        const auto 不明 = 运行.提交追加(前, 片段组);
        if (不明.持久状态 != S::发布结果未知 || !不明.回执组.empty() || 运行.读取() != 前)
            return false;
        const auto 禁止 = 运行.提交追加(前, 片段组);
        return 禁止.持久状态 == S::发布结果未知 && 禁止.回执组.empty()
            && 运行.提交(前, 示例(false)) == S::发布结果未知;
    }
    if (操作 != "pack-composite-write") return false;
    基础数据集 外部;
    const auto 外部封存 = 外部.封存原子追加片段(请求);
    if (外部封存.状态 != A::已完成 || !外部封存.片段) return false;
    const auto 拒绝外部 = 运行.提交追加(前, {*外部封存.片段});
    if (拒绝外部.持久状态 != S::结构拒绝 || !拒绝外部.回执组.empty()) return false;

    请求.预期联合节点组.front().结构.字段组.back().内容 = 基础值{std::int64_t{88}};
    const auto 旧封存 = 运行.封存追加(请求);
    if (旧封存.状态 != A::已完成 || !旧封存.片段) return false;
    const auto 拒绝旧值 = 运行.提交追加(前, {*旧封存.片段});
    if (拒绝旧值.持久状态 != S::结构拒绝 || 拒绝旧值.结构状态 != A::预期不符
        || !拒绝旧值.回执组.empty() || 运行.读取() != 前) return false;

    const auto 成功 = 运行.提交追加(前, 片段组);
    if (成功.持久状态 != S::已提交 || 成功.结构状态 != A::已完成 || 成功.回执组.size() != 1
        || !成功.回执组.front().对应片段(*封存.片段)
        || 成功.回执组.front().新节点组() != std::vector<稳定编码>{{11}}
        || !核对组合视图(运行.读取()) || !核对运行视图(前, false)
        || !入口.查询节点({11}) || 入口.查询字段关系({6}) != 运行.读取()->结构().查询字段关系({6}))
        return false;
    const auto 旧视图 = 运行.提交追加(前, 片段组);
    return 旧视图.持久状态 == S::前提已变化 && 旧视图.回执组.empty();
}

bool 验证基础组合发表首片(const std::filesystem::path& 根, std::string_view 案例) {
    using A = 基础结构操作状态;
    using P = 基础组合发表状态;
    const auto 记录 = [](bool 条件, const char* 名称) {
        std::printf("%s %s\n", 名称, 条件 ? "PASS" : "FAIL");
        std::fflush(stdout);
        return 条件;
    };
    const auto 目录 = 根 / L"l1";
    if (案例 == "-") {
        if (!std::filesystem::is_empty(根) || !std::filesystem::create_directory(目录)) return false;
    } else if (案例 != "reopen") return false;
    auto [打开, 包] = 基础持久运行包::打开(目录);
    if (案例 == "reopen")
        return 记录(打开 == S::已读取 && 包 && 核对组合视图(包->读取()),
            "L1 cross-process reopen and stable identities");
    if (!记录(打开 == S::空仓 && 包 && 包->提交({}, 示例(false)) == S::已提交,
            "L1 isolated seed")) return false;
    const auto 会话 = std::shared_ptr<基础持久运行包>(std::move(包));
    基础数据集 数据;
    if (!记录(基础持久运行包::绑定恢复权威(数据, 会话) == S::已读取,
            "L1 bound authority")) return false;
    const auto 清单 = [&] {
        std::ifstream 文件(目录 / L"current.manifest", std::ios::binary);
        return std::string(std::istreambuf_iterator<char>{文件}, {});
    };
    const auto 前清单 = 清单();
    const auto 前视图 = 会话->读取();
    const auto 保护 = 数据.查询节点组完整结构({{1}});
    if (保护.状态 != A::已完成 || 保护.节点组.size() != 1 || !保护.节点组.front().快照) return false;
    基础节点组追加请求 请求;
    请求.新节点组.push_back({{{{3}, 稳定编码{1}}}});
    请求.预期联合节点组.push_back(*保护.节点组.front().快照);
    请求.替换字段组.push_back({{6}, 基础值{std::int64_t{30}}});
    auto 旧请求 = 请求;
    旧请求.预期联合节点组.front().结构.字段组.back().内容 = 基础值{std::string{"stale"}};
    if (!记录(!前清单.empty() && 数据.提交结构变化(旧请求).状态 == P::前提已变化
            && 会话->读取() == 前视图 && 清单() == 前清单, "L1 stale precondition zero publication"))
        return false;
    const auto 阻断槽 = 目录 / L"snapshot-b.bin";
    if (!std::filesystem::create_directory(阻断槽)) return false;
    const auto 失败 = 数据.提交结构变化(请求);
    if (!记录(失败.状态 == P::资源失败 && 失败.回执组.empty() && 会话->读取() == 前视图
            && 清单() == 前清单 && !数据.查询节点({11}), "L1 inactive-slot write failure zero publication"))
        return false;
    if (!std::filesystem::remove(阻断槽)) return false;
    const auto 已发 = 数据.提交结构变化(请求);
    if (!记录(已发.状态 == P::已发表 && 已发.回执组.size() == 1
            && 已发.回执组.front().新节点组() == std::vector<稳定编码>{{11}}
            && 核对组合视图(会话->读取()) && 核对运行视图(前视图, false) && 清单() != 前清单,
            "L1 grouped publication and independent readback")) return false;

    const auto 后清单 = 清单();
    const auto 后视图 = 会话->读取();
    基础节点组追加请求 无变化;
    const auto 已有 = 数据.查询节点组完整结构({{1}});
    if (已有.状态 != A::已完成 || 已有.节点组.size() != 1 || !已有.节点组.front().快照) return false;
    无变化.预期联合节点组.push_back(*已有.节点组.front().快照);
    无变化.替换字段组.push_back(请求.替换字段组.front());
    return 记录(数据.提交结构变化(无变化).状态 == P::无变化 && 会话->读取() == 后视图
        && 清单() == 后清单 && 后视图->下一个编码() == 13, "L1 no change, no write, stable high-water");
}

bool 验证真实任务候选首片(const std::filesystem::path& 根, bool 重开) {
    using T = 新任务操作状态;
    using R = 新任务治理方法召回状态;
    const auto 记录 = [](bool 条件, const char* 名称) {
        std::printf("%s %s\n", 名称, 条件 ? "PASS" : "FAIL");
        std::fflush(stdout);
        return 条件;
    };
    const auto 目录 = 根 / L"task";
    if (!重开 && !std::filesystem::create_directory(目录)) return false;
    auto [打开, 包] = 基础持久运行包::打开(目录);
    if (!包) return false;
    if (重开) {
        std::ifstream 预期(根 / L"task-identities.txt");
        std::uint64_t T码{}, D码{}, C码{}, 高水位{}, 链接码{}, 所属码{}, 来源码{};
        if (!(预期 >> T码 >> D码 >> C码 >> 高水位 >> 链接码 >> 所属码 >> 来源码)) return false;
        const auto 视图 = 包->读取();
        if (打开 != S::已读取 || !视图) return false;
        const auto 引用相符 = [&](稳定编码 宿主, 稳定编码 字段码, 稳定编码 目标) {
            const auto 字段 = 视图->结构().查询字段关系(字段码);
            if (!字段 || 字段->所属节点 != 宿主 || 字段->内容 != 基础字段内容{目标}) return false;
            return 视图->结构().查询字段(宿主, 字段->字段节点) == std::vector<基础字段关系>{*字段};
        };
        return 记录(视图->下一个编码() == 高水位 && 引用相符({T码}, {链接码}, {C码})
            && 引用相符({C码}, {所属码}, {T码}) && 引用相符({C码}, {来源码}, {D码}),
            "task candidate links reopened in independent process");
    }
    if (打开 != S::空仓 || !基础持久运行包::可开始首份(全局基础数据集)) return false;
    auto 会话 = std::shared_ptr<基础持久运行包>(std::move(包));
    新_世界树类 世界;
    const auto 初始化 = 世界.初始化();
    if (!记录(世界.已初始化() && 初始化.世界树根场景, "task fixture world")) return false;
    auto W = 世界.获取事实服务引用();
    新_需求类 需求(W.特征值服务, W.存在服务, W.特征服务, W.特征概念服务, W.二次特征概念服务, W.存在概念服务);
    新_方法类 方法(W.存在服务, W.场景服务, W.特征值服务, W.特征服务, W.存在概念服务, W.特征概念服务, W.状态服务);
    新_任务类 任务(需求, 方法, W.特征值服务, W.特征服务, W.特征概念服务, W.状态服务, W.场景服务,
        W.存在服务, W.二次特征概念服务, W.存在概念服务);
    新_内部治理世界类 治理(W.特征值服务, W.特征概念服务, W.特征服务, W.存在概念服务,
        W.动态概念服务, W.状态服务, W.存在服务, W.动态服务, W.场景服务);
    新_自我线程类 自我(世界, 需求, 方法, 任务);
    动作方法投影服务 动作投影(方法, 任务, W.存在概念服务, W.特征概念服务);
    W.动态服务.设置动作方法定义提供者(动作投影, W.特征服务);
    const auto 基础 = 自我.建立或取得治理基础();
    if (!记录(基础.成功() && 需求.初始化() && 方法.初始化() && 任务.初始化治理()
            && 治理.装配任务读取(任务) && 任务.装配内部治理世界(治理)
            && 治理.装配方法读取(方法) && 方法.装配内部治理世界(治理) && 治理.初始化(),
            "task fixture owners and governance")) return false;
    const auto 主体 = W.场景服务.建立成员存在(*初始化.世界树根场景,
        {{}, {{*基础.安全值特征类型根, 0}, {*基础.服务值特征类型根, 0}}},
        新状态强时间{新状态时间语义::实例绝对UTC, 1});
    if (!记录(主体.存在节点.has_value(), "task fixture subject")) return false;
    const auto 真根 = 需求.建立或取得本能双根({
        {*主体.存在节点, {*基础.安全值特征类型根, 新需求目标形式::值,
            *基础.安全值目标概念, *基础.安全值目标比较关系}, 1},
        {*主体.存在节点, {*基础.服务值特征类型根, 新需求目标形式::值,
            *基础.服务值目标概念, *基础.服务值目标比较关系}, 1}});
    if (!记录(真根.服务根.has_value(), "task fixture formal demand")) return false;
    任务.初始化任务治理场景组织();
    const auto 真任务 = 任务.建立或取得任务(*真根.服务根);
    if (!记录(真任务.任务节点.has_value(), "task fixture formal task")) return false;
    const auto T号 = *真任务.任务节点;
    if (!记录(任务.准备任务查找方法(T号) == T::已修改, "task fixture ready for recall")) return false;
    const auto [准备, 候选] = 会话->准备首份(全局基础数据集);
    if (!记录(准备 == S::已读取 && 候选 && 会话->提交首份(*候选) == S::已提交
            && 全局基础数据集.认定已提交首份并绑定恢复权威(会话) == S::已读取,
            "task fixture first snapshot and bind")) return false;

    const auto 首次 = 任务.查询任务方法候选并发布(T号, {});
    std::printf("task recall status=%u publication=%u\n", static_cast<unsigned>(首次.状态),
        首次.发布结果 ? static_cast<unsigned>(首次.发布结果->状态) : 0u);
    if (!记录((首次.状态 == R::已发布完整无候选 || 首次.状态 == R::已发布有候选)
            && 首次.候选材料节点 && 首次.发布结果 && 首次.发布结果->状态 == T::已建立,
            "real task recall and publication")) return false;
    const auto C号 = *首次.候选材料节点;
    const auto 读任务 = 任务.获取任务(T号);
    const auto 读材料 = 任务.获取候选方法材料(C号);
    if (!记录(读任务 && 读任务->当前候选方法材料节点 == C号 && 读材料
            && 读材料->需求节点 == *真根.服务根 && 读材料->任务节点 == T号
            && 首次.方法查询 && 读材料->候选方法节点组 == 首次.方法查询->方法节点组,
            "task owner independent readback")) return false;
    const auto 首次视图 = 会话->读取();
    const auto 重复 = 任务.查询任务方法候选并发布(T号, {});
    if (!记录(重复.候选材料节点 == C号 && 重复.发布结果 && 重复.发布结果->状态 == T::精确重复
            && 会话->读取() == 首次视图, "real task repeated without publication")) return false;
    const auto 取唯一引用 = [&](const 基础持久运行包::视图& 视图, 稳定编码 宿主,
            稳定编码 目标) -> std::optional<稳定编码> {
        const auto 读回 = 视图->结构().查询完整节点结构(宿主);
        if (!读回.结构) return {};
        std::optional<稳定编码> 字段;
        for (const auto& 项 : 读回.结构->字段组) {
            if (项.内容 != 基础字段内容{目标}) continue;
            if (字段) return {};
            字段 = 项.编码;
        }
        return 字段;
    };
    // 此任务的正式发布请求固定使用无附加作用域召回。核对异义请求不会改写链接。
    auto 窄查 = 读材料->查询;
    窄查.作用域 = 新方法作用域::普通世界;
    const auto 窄候选 = 方法.查询候选方法(窄查);
    if (!记录(窄候选.状态 == 新方法操作状态::已找到 && 窄候选.方法节点组.empty(),
            "task alternate scope authoritative recall")) return false;
    const auto 不允许 = 任务.发布候选方法材料(
        {T号, *真根.服务根, 读材料->需求目标, 窄查, 窄候选.状态, true, 窄候选.方法节点组});
    const auto 发表视图 = 会话->读取();
    if (!记录(不允许.状态 == T::入口拒绝 && !不允许.材料节点 && 发表视图 == 首次视图,
            "task noncanonical query rejected without publication")) return false;
    const auto 链接 = 取唯一引用(发表视图, T号, C号);
    const auto 所属 = 取唯一引用(发表视图, C号, T号);
    const auto 来源 = 取唯一引用(发表视图, C号, *真根.服务根);
    if (!记录(链接 && 所属 && 来源, "task field identities prepared for reopening")) return false;
    std::ofstream 预期(根 / L"task-identities.txt");
    预期 << T号.值 << ' ' << 真根.服务根->值 << ' ' << C号.值 << ' ' << 发表视图->下一个编码()
         << ' ' << 链接->值 << ' ' << 所属->值 << ' ' << 来源->值 << '\n';
    预期.close();
    return static_cast<bool>(预期);
}

bool 验证运行包(const std::filesystem::path& 根, std::string_view 操作, std::string_view 案例) {
    if (操作 == "pack-l1-task-candidate-publication")
        return 验证基础组合发表首片(根, 案例) && 验证真实任务候选首片(根, 案例 == "reopen");
    if (操作 == "pack-feature-concept-reference")
        return 案例 == "-" && 正式隔离快照关系夹具::核对指代();
    if (操作 == "pack-unified-relation-a")
        return 案例 == "-" && 正式隔离快照关系夹具::核对(根);
    if (操作 == "pack-unified-relation-b")
        return 案例 == "-" && 正式隔离快照关系夹具::核对B(根);

    if (操作 == "pack-seed-unsupported") {
        auto [状态, 存储] = 基础持久存储::打开(根);
        if (状态 != S::空仓 || !存储) return false;
        auto 输入 = 示例(false);
        输入.技术材料 = {42};
        const auto [格式, 字节] = 编码基础快照(输入);
        return 格式 == S::已读取 && 存储->提交(字节) == S::已提交;
    }
    auto [状态, 运行] = 基础持久运行包::打开(根);
    if (操作 == "pack-reject-format") return 状态 == S::格式不支持 && !运行;
    if (操作 == "pack-reject-digest") return 状态 == S::摘要不一致 && !运行;
    if (!运行) return false;
    if (操作.starts_with("pack-composite-"))
        return 验证持久组合(std::shared_ptr<基础持久运行包>(std::move(运行)), 操作);
    const auto 前 = 运行->读取();
    if (操作 == "pack-empty") return 状态 == S::空仓 && !前;
    if (操作 == "pack-read") return 状态 == S::已读取 && 核对运行视图(前, 案例 == "2");
    if (操作 == "pack-write" && 案例 == "1")
        return 状态 == S::空仓 && !前 && 运行->提交(前, 示例(false)) == S::已提交
            && 核对运行视图(运行->读取(), false);
    if (状态 != S::已读取 || !核对运行视图(前, false)) return false;
    if (操作 == "pack-write" && 案例 == "2") {
        return 运行->提交(前, 示例(true)) == S::已提交
            && 核对运行视图(运行->读取(), true) && 核对运行视图(前, false)
            && 运行->提交(前, 示例(true)) == S::前提已变化;
    }
    if (操作 == "pack-fail") {
        return 运行->提交(前, 示例(true)) == S::资源失败
            && 运行->读取() == 前 && 核对运行视图(前, false);
    }
    if (操作 != "pack-invalid") return false;
    auto 改写 = 示例(false);
    改写.数据集身份[0] = 43;
    if (运行->提交(前, 改写) != S::结构冲突) return false;
    改写 = 示例(false);
    改写.下一个编码 = 10;
    if (运行->提交(前, 改写) != S::结构冲突) return false;
    改写 = 示例(false);
    改写.节点组.push_back({{10}});
    if (运行->提交(前, 改写) != S::结构冲突) return false;
    改写 = 示例(false);
    改写.技术材料 = {42};
    return 运行->提交(前, 改写) == S::格式不支持
        && 运行->提交({}, 示例(false)) == S::前提已变化
        && 运行->提交(前, 示例(false)) == S::无变化
        && 运行->读取() == 前;
}

bool 验证载体(const std::filesystem::path& 根, std::string_view 操作, std::string_view 案例) {
    const auto [状态, 会话] = 基础持久存储::打开(根);
    if (操作 == "reject") {
        if (会话) return false;
        if (案例 == "occupied") return 状态 == S::存储占用;
        if (案例 == "missing") return 状态 == S::材料不完整;
        if (案例 == "digest") return 状态 == S::摘要不一致;
        if (案例 == "format") return 状态 == S::格式不支持;
        return false;
    }
    if (!会话) return false;
    if ((操作 == "hold" || 操作 == "empty") && 案例 == "-") {
        if (状态 != S::空仓 || 会话->读取().first != S::空仓) return false;
        if (操作 == "hold") {
            std::puts("snapshot session held");
            std::fflush(stdout);
            std::this_thread::sleep_for(std::chrono::seconds(8));
        }
        return true;
    }
    if (案例 != "1" && 案例 != "2") return false;
    const bool 第二版 = 案例 == "2";
    const auto 映像 = 示例(第二版);
    const auto 读回 = [&](const 基础快照映像& 预期) {
        const auto [存储状态, 字节] = 会话->读取();
        if (存储状态 != S::已读取) return false;
        const auto [解码状态, 实际] = 解码基础快照(字节);
        return 解码状态 == S::已读取 && 实际 == 预期;
    };
    if (操作 == "read") return 状态 == S::已读取 && 读回(映像);
    if (操作 != "write") return false;
    if (第二版 ? (状态 != S::已读取 || !读回(示例(false))) : (状态 != S::空仓)) return false;
    const auto [编码状态, 字节] = 编码基础快照(映像);
    return 编码状态 == S::已读取 && 会话->提交(字节) == S::已提交 && 读回(映像);
}
}

bool 运行当前快照存储工程验证(const std::array<std::string, 3>& 参数) noexcept {
    try {
        const auto& [操作, 路径, 案例] = 参数;
        const std::filesystem::path 输入{std::u8string(路径.begin(), 路径.end())};
        if (!输入.is_absolute() || 输入 != 输入.lexically_normal()) return false;
        const auto 根 = std::filesystem::canonical(输入);
        const auto 临时 = std::filesystem::canonical(std::filesystem::temp_directory_path());
        if (根.parent_path() != 临时 || !根.filename().wstring().starts_with(L"HY-EGO-CURRENT-SNAPSHOT-VERIFY-"))
            return false;
        const bool 通过 = 操作.starts_with("pack-") ? 验证运行包(根, 操作, 案例)
            : (操作 == "codec" && 案例 == "-" ? 验证编解码() : 验证载体(根, 操作, 案例));
        std::puts(通过 ? "current snapshot verification passed" : "current snapshot verification failed");
        return 通过;
    } catch (...) {
        return false;
    }
}
}
