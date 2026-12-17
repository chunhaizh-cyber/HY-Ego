#include "自检.当前内存结构.h"

#include "动作概念.方法投影服务.h"
#include "信息参数.读取服务.h"
#include "内部治理.世界.h"
#include "新_世界树类.h"
#include "../领域/新_需求类.h"
#include "../领域/关系概念类.h"
#include "../领域/关系处理服务.h"
#include "../核心/基础数据集.h"
#include "../核心/日志系统.h"
#include "../线程/新_自我线程类.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <thread>
#include <array>
#include <cstdio>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace 海中鱼巣 {

bool 验证普通内存补问任务();
bool 验证隔离教学句式学习();
bool 验证全量关系定义初始化();
bool 验证已登记存在量化求值(bool 验证唯一);
bool 验证已登记需求目标求值();
bool 验证已登记组成需求共享角色();
bool 验证已登记采用需求服务联接();
bool 验证先天句型实际调用();
bool 验证先天句型定向基础调用(std::string_view);
bool 验证先天句型定向语言调用(std::string_view);
bool 验证已登记专属概念求值();

bool 验证底册先天关系句型() {
    using R = 统一关系状态;
    using U = 新表达用途;
    const auto 核 = [](bool 真, const char* 阶段) {
        std::printf("REL-INNATE %s %s\n",真 ? "PASS" : "FAIL",阶段);
        std::fflush(stdout);
        return 真;
    };
    // 只调用组织根与领域结构初始化，不建立中文或任何语种、词条、表达模式。
    新_世界树类 世界;
    const auto 初 = 世界.初始化();
    auto 服务 = 世界.获取事实服务引用();
    if (!核(世界.已初始化() && 初.世界树根场景 && 服务.语言服务.初始化()
        && 有效(自然语言组织根节点), "structure owners and no language seed")) return false;
    const auto 根 = 自然语言组织根节点;
    关系概念类 登记;
    const auto 建成 = [](R s){return s == R::已建立 || s == R::已复用;};
    if (!核(建成(登记.登记存在直接组成关系定义(根).状态)
        && 建成(登记.登记首批特征取值定义(根).状态)
        && 建成(登记.登记语言问题实际答复关系定义(根).状态)
        && 登记.初始化底册关系定义(根) == R::已建立,
        "existing 252 catalog definitions")) return false;
    const auto 读 = [&](std::string_view key) -> 稳定编码 {
        const auto r = 登记.按底册编号读取关系定义(key);
        return r.状态 == R::已读取 && r.闭包.size() == 1 ? r.闭包.front().身份 : 稳定编码{};
    };
    std::vector<std::pair<std::string_view,std::string>> 编号组;
#define 复用(编号, 自键) 编号组.emplace_back(编号, 自键)
#define 声明(编号, ...) 编号组.emplace_back(编号, std::string("HY-Ego/7280/统一关系/底册定义/") + 编号)
#include "../领域/关系概念.底册声明.inc"
#undef 声明
#undef 复用
    const auto B1 = 读("B001-1");
    if (!核(编号组.size() == 252 && 有效(B1)
        && 登记.读取先天句型组(B1).句型组.empty()
        && 登记.初始化底册先天句型(*初.世界树根场景) == R::写入拒绝,
        "catalog size, pre-binding state, invalid root rejected")) return false;
    if (!核(登记.初始化底册先天句型(根) == R::已建立,
        "catalog bindings registered")) return false;
#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
    日志系统内部::函数计时::汇报(L"底册首次登记自检");
#endif
    关系概念类 独立;
    using 行 = std::pair<稳定编码, std::vector<先天关系句型项>>;
    std::vector<行> 首次;
    std::set<稳定编码> 关系身份, 句型身份;
    std::size_t 齐全 = 0;
    std::array<std::size_t,3> 总数{};
    bool 全部有效 = true;
    for (const auto& [编号, 自键] : 编号组) {
        const auto 定义组 = 独立.按底册编号读取关系定义(编号);
        const std::array<std::string_view,1> 键组{自键};
        const auto 键读回 = 读取基础结构自键(全局基础数据集,键组);
        if (定义组.状态 != R::已读取 || 键读回.节点组.size() != 1 || !有效(键读回.节点组.front())) {
            std::printf("REL-INNATE missing %.*s statement question imperative (definition)\n",
                static_cast<int>(编号.size()),编号.data());
            全部有效 = false;
            continue;
        }
        const auto 身份 = 键读回.节点组.front();
        const auto 定义 = std::ranges::find_if(定义组.闭包,[&](const auto& x){return x.身份 == 身份;});
        if (定义 == 定义组.闭包.end() || !关系身份.insert(身份).second) return false;
        const auto 回读 = 独立.读取先天句型组(身份);
        if (回读.状态 != R::已读取
            || 全局基础数据集.核验联合节点预期(回读.读据) != 基础节点组追加状态::已完成) {
            std::printf("REL-INNATE missing %.*s statement question imperative (read)\n",
                static_cast<int>(编号.size()),编号.data());
            全部有效 = false;
            continue;
        }
        std::vector<统一关系角色规格> 对外;
        for (const auto& 位 : 定义->定义.角色)
            if (位.可见性 == 统一关系可见性::对外) 对外.push_back(位);
        bool 槽位正确 = !对外.empty();
        std::array<std::size_t,3> 分项{};
        for (const auto& s : 回读.句型组) {
            if (s.用途 == U::陈述) ++分项[0];
            else if (s.用途 == U::疑问) ++分项[1];
            else if (s.用途 == U::祈使) ++分项[2];
            else 槽位正确 = false;
            槽位正确 &= 有效(s.身份) && s.关系 == 身份
                && 句型身份.insert(s.身份).second && s.对外角色组 == 对外
                && s.输入角色位.size() + s.待求角色位.size() == 对外.size()
                && (s.用途 != U::陈述 || s.待求角色位.empty());
            for (const auto& 位 : 对外) {
                const auto p = 位.逻辑位置;
                槽位正确 &= std::ranges::count(s.输入角色位,p)
                    + std::ranges::count(s.待求角色位,p) == 1;
            }
        }
        const auto 有形状 = [&](U 用途, std::vector<std::int64_t> 待求){
            return std::ranges::any_of(回读.句型组,[&](const auto& s){
                return s.用途 == 用途 && s.待求角色位 == 待求;
            });
        };
        槽位正确 &= 有形状(U::陈述,{}) && 有形状(U::疑问,{}) && 有形状(U::祈使,{});
        if (编号 == "B001-1" || 编号 == "B002-1") 槽位正确 &= 有形状(U::疑问,{1});
        if (编号 == "B062-2") 槽位正确 &= 有形状(U::祈使,{0}) && 有形状(U::疑问,{1});
        if (编号 == "C030-1") 槽位正确 &= 有形状(U::疑问,{2}) && 有形状(U::祈使,{2});
        if (编号 == "C030-2") 槽位正确 &= 分项[1] == 1 && 分项[2] == 1;
        constexpr std::array<const char*,3> 名{"statement","question","imperative"};
        for (std::size_t i = 0; i < 分项.size(); ++i) {
            总数[i] += 分项[i];
            if (!分项[i]) std::printf("REL-INNATE missing %.*s %s\n",
                static_cast<int>(编号.size()),编号.data(),名[i]);
        }
        const auto 完整 = 槽位正确 && std::ranges::all_of(分项,[](auto n){return n > 0;});
        if (完整) ++齐全;
        else {
            全部有效 = false;
            std::printf("REL-INNATE FAIL %.*s slots=%d\n",static_cast<int>(编号.size()),编号.data(),槽位正确 ? 1 : 0);
        }
        首次.emplace_back(身份,回读.句型组);
    }
    std::printf("REL-INNATE SUMMARY catalog=%zu complete=%zu statement=%zu question=%zu imperative=%zu total=%zu\n",
        编号组.size(),齐全,总数[0],总数[1],总数[2],句型身份.size());
    if (!核(全部有效 && 齐全 == 编号组.size() && 总数 == std::array<std::size_t,3>{252,265,265},
        "independent readback of every relation and all three uses")) return false;
    if (!核(独立.初始化底册先天句型(根) == R::已复用
        && 独立.初始化底册关系定义(根) == R::已复用
        && std::ranges::all_of(首次,[&](const auto& x){
            const auto y = 独立.读取先天句型组(x.first);
            return y.状态 == R::已读取 && y.句型组 == x.second;
        }), "repeat initialization preserves all relation-pattern identities and slots")) return false;
    return 核(独立.读取先天句型组({}).状态 == R::输入不合法
        && 独立.读取先天句型组(首次.front().second.front().身份).状态 == R::定义未登记,
        "invalid or non-relation identity rejected");
}

struct 正式隔离内存关系夹具 final {
    static bool 核对B();
    static bool 核对A() {
        using RS = 统一关系状态;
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
        const auto 基础项 = 登记.登记隔离关系定义(自然语言组织根节点, 基础,
            "HY-Ego/7280/统一关系/定义/直接组成");
        if (基础项.状态 != RS::已建立 || !基础项.身份) return false;
        if (登记.登记隔离关系定义(场景, 基础, {}).状态 != RS::写入拒绝) return false;
        const auto 同义 = 登记.登记隔离关系定义(自然语言组织根节点, 基础,
            "HY-Ego/7280/统一关系/定义/夹具复用对照");
        if (同义.状态 != RS::已复用 || 同义.身份 != 基础项.身份) return false;
        const auto R = *基础项.身份;
        const 统一关系定义 复合{
            {{0, I::存在, V::对外, 1, 1}, {1, I::存在, V::内部, 1, 1},
             {2, I::存在, V::对外, 0, -1}},
            std::vector<统一关系子项>{{R, {{0, 1}, {1, 2}}}, {R, {{0, 0}, {1, 1}}}}};
        const auto 连续 = 登记.登记隔离关系定义(自然语言组织根节点, 复合, {});
        if (连续.状态 != RS::已建立 || !连续.身份) return false;
        if (!核定义(登记.读取关系定义(R), R, &基础)
            || !核定义(登记.读取关系定义(*连续.身份), *连续.身份)) return false;

        关系处理服务 关系(登记, 服务.存在服务, 服务.特征服务);
        const auto 使用 = 关系.形成关系使用(R, {{0, *a.存在节点}});
        if (使用.状态 != RS::已读取 || !使用.使用) return false;
        const auto 枚举 = 关系.补全关系参数(*使用.使用, 1);
        auto 预期 = std::vector<统一关系参数值>{*b.存在节点, *d.存在节点};
        std::sort(预期.begin(), 预期.end());
        if (枚举.状态 != RS::已完整枚举 || 枚举.候选 != 预期 || !正式读据有效(枚举.正式读据))
            return false;
        const auto 真 = 关系.判断关系({R, {{0, *a.存在节点}, {1, *b.存在节点}}});
        const auto 假 = 关系.判断关系({R, {{0, *a.存在节点}, {1, *c.存在节点}}});
        const auto 联接 = 关系.判断关系({*连续.身份, {{0, *a.存在节点}, {2, *c.存在节点}}});
        const auto 无联接 = 关系.判断关系({*连续.身份, {{0, *a.存在节点}, {2, *d.存在节点}}});
        const auto 空 = 关系.读取关系候选({R, {{0, *c.存在节点}}});
        if (真.状态 != RS::成立 || 假.状态 != RS::不成立 || 联接.状态 != RS::成立
            || 无联接.状态 != RS::不成立 || 空.状态 != RS::已完整枚举 || !空.候选.empty()
            || 联接.见证.size() != 1 || !正式读据有效(联接.正式读据)
            || !正式读据有效(真.正式读据) || !正式读据有效(假.正式读据)
            || !正式读据有效(无联接.正式读据) || !正式读据有效(空.正式读据)) return false;

        const auto 逆向 = 关系.判断关系({R, {{0, *b.存在节点}, {1, *a.存在节点}}});
        const auto 错型 = 关系.判断关系({R, {{0, *a.存在节点}, {1, R}}});
        const auto 缺参 = 关系.判断关系({R, {{1, *b.存在节点}}});
        if (逆向.状态 != RS::不成立 || 错型.状态 != RS::类型不适用
            || 缺参.状态 != RS::未绑定 || !错型.正式读据.empty() || !错型.见证.empty())
            return false;

        const auto& 行 = 联接.见证.front();
        return std::find(行.begin(), 行.end(), 统一关系绑定{1, *b.存在节点}) != 行.end();
    }

private:
    static bool 正式读据有效(const std::vector<基础联合节点快照>& 读据) {
        return !读据.empty()
            && 全局基础数据集.核验联合节点预期(读据) == 基础节点组追加状态::已完成;
    }

    static bool 核定义(const 统一关系定义读取& 读, 稳定编码 身份, const 统一关系定义* 预期 = nullptr) {
        if (读.状态 != 统一关系状态::已读取 || !正式读据有效(读.读据)) return false;
        const auto 项 = std::ranges::find(读.闭包, 身份, &统一关系定义项::身份);
        return 项 != 读.闭包.end() && (!预期 || 项->定义 == *预期);
    }
};

bool 正式隔离内存关系夹具::核对B() {
    using RS = 统一关系状态;
    using I = 统一关系信息类型;
    using C = 统一关系选择器;
    using V = 统一关系可见性;
    using 参数 = 统一关系参数值;
    const auto 核验 = [](bool 成立, const char* 位置) {
        if (!成立) std::fprintf(stderr, "relation-b assertion failed: %s\n", 位置);
        return 成立;
    };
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
    auto 建定义 = [&](C 选择器, I 入, I 出, std::int64_t 最小, std::int64_t 最大, std::optional<std::string_view> 自键) -> 统一关系登记结果 {
        const 统一关系定义 定义{
            {{0, 入, V::对外, 1, 1}, {1, 出, V::对外, 最小, 最大}}, 统一关系基础体{选择器, 0, 1}};
        const auto 结果 = 登记.登记隔离关系定义(自然语言组织根节点, 定义, 自键);
        if (结果.身份 && !核定义(登记.读取关系定义(*结果.身份), *结果.身份, &定义))
            return {RS::结构不一致};
        return 结果;
    };
    const auto 持有 = 建定义(C::顶层特征持有, I::存在, I::特征实例, 0, -1,
        "HY-Ego/7280/统一关系/定义/顶层特征持有");
    const auto 类型 = 建定义(C::实例正式类型, I::特征实例, I::正式特征类型, 1, 1,
        "HY-Ego/7280/统一关系/定义/实例正式类型");
    const auto 当前 = 建定义(C::直接I64当前准确值, I::特征实例, I::带单位I64, 0, 1,
        "HY-Ego/7280/统一关系/定义/直接I64当前准确值");
    for (const auto* 项 : {&持有, &类型, &当前})
        if (!核验(项->状态 == RS::已建立 && 项->身份, "definition establishment and independent readback"))
            return false;

    关系处理服务 关系(登记, 服务.存在服务, 特征);
    const 统一关系特征实例 F{状态->来源实例特征节点};
    const 统一关系特征实例 未知F{*缺值F.特征节点};
    const auto 判断 = [&](稳定编码 R, 参数 左, 参数 右) {
        return 关系.判断关系({R, {{0, std::move(左)}, {1, std::move(右)}}});
    };
    const auto 持有使用 = 关系.形成关系使用(*持有.身份, {{0, *有值.存在节点}});
    if (!核验(持有使用.状态 == RS::已读取 && 持有使用.使用, "typed use")) return false;
    const auto 全部 = 关系.补全关系参数(*持有使用.使用, 1);
    auto 预期 = std::vector<参数>{F, 统一关系特征实例{*非I64.特征节点}};
    std::sort(预期.begin(), 预期.end());
    const auto 空持有 = 关系.读取关系候选({*持有.身份, {{0, *空.存在节点}}});
    if (!核验(全部.状态 == RS::已完整枚举 && 全部.候选 == 预期 && 正式读据有效(全部.正式读据)
            && 空持有.状态 == RS::已完整枚举 && 空持有.候选.empty() && 正式读据有效(空持有.正式读据)
            && 判断(*持有.身份, *无值.存在节点, 未知F).状态 == RS::成立
            && 判断(*持有.身份, *有值.存在节点, 未知F).状态 == RS::不成立, "B021 complete holdings"))
        return false;
    const auto 读类型 = 关系.读取关系候选({*类型.身份, {{0, F}}});
    const auto 核状态 = [&](RS 实际, RS 应为, const char* 位置) {
        if (实际 == 应为) return true;
        std::fprintf(stderr, "relation-b state: %s expected=%u actual=%u\n",
            位置, static_cast<unsigned>(应为), static_cast<unsigned>(实际));
        return false;
    };
    if (!核状态(读类型.状态, RS::已完整枚举, "B023 return formal type")
        || !核验(读类型.候选 == std::vector<参数>{统一关系正式特征类型{FT}} && 正式读据有效(读类型.正式读据),
            "B023 identity and proof")
        || !核状态(判断(*类型.身份, F, 统一关系正式特征类型{FT}).状态, RS::成立, "B023 matching FT")
        || !核状态(判断(*类型.身份, 未知F, 统一关系正式特征类型{FT}).状态, RS::成立, "B023 type without value"))
        return false;
    const 统一关系带单位I64 温度值{温值, 单位};
    const auto 读值 = 关系.读取关系候选({*当前.身份, {{0, F}}});
    const auto 读未知 = 关系.读取关系候选({*当前.身份, {{0, 未知F}}});
    return 核验(读值.状态 == RS::已完整枚举 && 读值.候选 == std::vector<参数>{温度值}
        && 正式读据有效(读值.正式读据)
        && 读未知.状态 == RS::当前值未知 && 读未知.候选.empty()
        && 读未知.见证.empty() && 正式读据有效(读未知.正式读据)
        && 判断(*当前.身份, F, 温度值).状态 == RS::成立
        && 判断(*当前.身份, F, 统一关系带单位I64{温值 + 1, 单位}).状态 == RS::不成立
        && 判断(*当前.身份, F, 统一关系带单位I64{温值, 其他单位}).状态 == RS::单位不适用
        && 判断(*当前.身份, 未知F, 温度值).状态 == RS::当前值未知
        && 判断(*当前.身份, F, FT).状态 == RS::类型不适用
        && 关系.判断关系({*当前.身份, {{1, 温度值}}}).状态 == RS::未绑定,
        "B025 current I64, absence and non-success");
}

namespace {

bool 核验(bool 成立, const char* 描述) {
    std::printf("%s %s\n", 描述, 成立 ? "PASS" : "FAIL");
    std::fflush(stdout);
    return 成立;
}


bool 验证内存指代引用() {
    using A = 基础节点组追加状态;
    using C = 特征概念规则状态;
    using S = 新接收指代调用状态;
    using F = 新特征类型读取状态;
    const auto 核验 = [](bool 成功, const char* 步骤) {
        std::printf("%s %s\n", 步骤, 成功 ? "PASS" : "FAIL");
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
    const auto 类别根 = 概念.建立或取得特征类别根概念();
    if (!核验((类别根.状态 == C::已完成 || 类别根.状态 == C::无变化) && 类别根.概念节点,
            "reference-feature-category-root")) return false;
    const auto 根身份 = 概念.读取正式概念身份保护(*类别根.概念节点);
    const auto 类型身份 = 概念.读取正式概念身份保护(类型);
    const auto 其他身份 = 概念.读取正式概念身份保护(范围.信息->节点);
    if (!核验(根身份.状态 == 正式概念读取状态::已读取 && 根身份.身份
            && 根身份.身份->概念节点 == *类别根.概念节点 && !根身份.身份->完整保护组.empty()
            && 类型身份.状态 == 正式概念读取状态::已读取 && 类型身份.身份
            && 类型身份.身份->概念节点 == 类型 && !类型身份.身份->完整保护组.empty()
            && 其他身份.状态 == 正式概念读取状态::非本提供者概念 && !其他身份.身份,
            "reference-feature-identity-routing")) return false;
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

bool 验证语言登记依赖() {
    using S = 新语言知识状态;
    using P = 新语言知识发布种类;
    using A = 基础节点组追加状态;
    新_语言类 语言;
    新_词类 词(语言);
    if (!核验(语言.初始化() && 词.初始化() && 语言.初始化语言知识结构() == S::已完成,
        "language registry owners")) return false;
    const auto 中文 = 语言.建立或取得语言({"zh-CN", {}});
    if (!中文.语言节点) return false;
    const auto lang = *中文.语言节点;
    const std::string 版本 = "registry-v1";
    新语言语法规则定义 规则;
    规则.编号 = "order-A";
    规则.种类 = 新语言语法种类::一致;
    规则.条件 = "陈述";
    规则.结果文本 = "主体在前";
    const auto 建规则 = [&] { return 语言.建立或取得语法规则(lang, 规则, 版本); };
    const auto 初 = 建规则();
    if (!核验(初.状态 == S::已完成 && 初.发布种类 == P::已建立 && 初.信息
        && 初.信息->定义 == 规则, "grammar registered and independently read")) return false;

    新语言结构概念定义 概念;
    概念.种子标识 = "SC-registry";
    概念.操作 = 新语言知识含义操作::特征描述;
    概念.含义角色组 = {{"E", 新语言知识角色种类::领域对象引用,
        新语言知识参数角色::主体, {新语言知识角色类别::存在}, false}};
    const auto 结构 = 语言.建立或取得结构概念(概念, 版本);
    if (!核验(结构.状态 == S::已完成 && 结构.信息, "registry structure")) return false;
    新语言表达模式定义 模式;
    模式.模式标识 = "pattern-A";
    模式.槽位表 = {{"E"}};
    模式.组成项组 = {{新语言表达组成种类::模式槽位, {}, "E"}};
    模式.映射组 = {{"E","E"}};
    模式.适用语法编号组 = {"missing"};
    const auto 建模式 = [&] { return 语言.建立或取得表达模式(lang, 结构.信息->节点, 模式, 版本, 词); };
    const auto 缺 = 建模式();
    if (!核验(缺.状态 == S::引用不可读 && !缺.发布种类 && !缺.信息, "missing grammar blocks pattern")) return false;
    模式.适用语法编号组 = {规则.编号};
    const auto 首 = 建模式();
    if (!核验(首.状态 == S::已完成 && 首.发布种类 == P::已建立 && 首.信息
        && 首.信息->定义 == 模式, "pattern registered and independently read")) return false;

    const std::string 另批 = "registry-v2";
    const auto 跨批规则 = 语言.建立或取得语法规则(lang,规则,另批);
    const auto 跨批结构 = 语言.建立或取得结构概念(概念,另批);
    const auto 跨批模式 = 语言.建立或取得表达模式(lang,结构.信息->节点,模式,另批,词);
    if (!核验(跨批规则.发布种类 == P::已复用 && 跨批规则.信息 && 跨批规则.信息->节点 == 初.信息->节点
        && 跨批结构.发布种类 == P::已复用 && 跨批结构.信息 && 跨批结构.信息->节点 == 结构.信息->节点
        && 跨批模式.发布种类 == P::已复用 && 跨批模式.信息 && 跨批模式.信息->节点 == 首.信息->节点,
        "cross-batch declarations reuse three formal identities")) return false;
    const auto 读规则 = 语言.获取语法规则(初.信息->节点);
    const auto 读结构 = 语言.获取结构概念(结构.信息->节点);
    const auto 读模式 = 语言.获取表达模式(首.信息->节点,词);
    if (!核验(读规则.信息 && 读规则.信息->种子版本 == 版本 && 读规则.信息->定义 == 规则
        && 读结构.信息 && 读结构.信息->种子版本 == 版本 && 读结构.信息->定义 == 结构.信息->定义
        && 读模式.信息 && 读模式.信息->种子版本 == 版本 && 读模式.信息->定义 == 模式
        && 读模式.信息->结构概念节点 == 结构.信息->节点 && !读模式.完整保护.empty(),
        "independent reads keep original provenance and structure")) return false;
    auto 引用规则 = 规则;
    引用规则.编号 = "role-count";
    引用规则.依据语法规则 = 初.信息->节点;
    引用规则.角色出现数 = 新语法角色出现数约束{"E",1,1};
    const auto 派生 = 语言.建立或取得语法规则(lang,引用规则,另批);
    if (!派生.信息) return false;
    const auto 依据读回 = 语言.获取语法规则(派生.信息->节点);
    if (!核验(依据读回.信息 && 依据读回.信息->定义 == 引用规则,
        "formal grammar reference across batches")) return false;
    auto 同名概念 = 概念;
    同名概念.种子标识 += "-other";
    const auto 另一结构 = 语言.建立或取得结构概念(同名概念,另批);
    if (!另一结构.信息) return false;
    const auto 同名模式 = 语言.建立或取得表达模式(lang,另一结构.信息->节点,模式,{},词);
    if (!核验(同名模式.发布种类 == P::已建立 && 同名模式.信息 && 同名模式.信息->节点 != 首.信息->节点
        && 同名模式.信息->结构概念节点 == 另一结构.信息->节点,
        "same pattern name under another structure is distinct")) return false;

    // 仅在此独立内存用例中按正式回读的键构造缺项与冲突，不使用私有句柄或编号顺序。
    auto& 数据 = 全局基础数据集;
    const auto 原 = 数据.查询完整节点结构(初.信息->节点);
    if (!原.结构) return false;
    稳定编码 语种键{}, 编号键{}, 版本键{}, 版本关系{}, 结果关系{};
    for (const auto& 项 : 原.结构->字段组) {
        if (const auto* 引用 = std::get_if<稳定编码>(&项.内容); 引用 && *引用 == lang)
            语种键 = 项.字段节点;
        const auto* 值 = std::get_if<基础值>(&项.内容);
        const auto* 文本 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
        if (!文本) continue;
        if (*文本 == 规则.编号) 编号键 = 项.字段节点;
        if (*文本 == 版本) { 版本键 = 项.字段节点; 版本关系 = 项.编码; }
        if (*文本 == 规则.结果文本) 结果关系 = 项.编码;
    }
    const auto 另 = 数据.新建节点();
    const auto 编号关系 = 数据.添加字段值(另, 编号键, 基础值{std::string("unrelated")});
    if (!有效(编号关系) || !有效(版本键) || !有效(结果关系)
        || !有效(数据.添加字段节点(另, 语种键, lang))) return false;
    const auto 复 = 建规则();
    const auto 重用 = 建模式();
    if (!核验(复.发布种类 == P::已复用 && 复.信息 && 复.信息->节点 == 初.信息->节点
        && 重用.发布种类 == P::已复用 && 重用.信息 && 重用.信息->节点 == 首.信息->节点,
        "unrelated incomplete grammar allows both original identities")) return false;
    模式.槽位表.front().字母 = "X";
    模式.组成项组.front().槽位字母 = "X";
    模式.映射组.front().槽位字母 = "X";
    const auto 模式冲突 = 语言.建立或取得表达模式(lang,结构.信息->节点,模式,另批,词);
    if (!核验(模式冲突.状态 == S::输入拒绝 && !模式冲突.发布种类,
        "same pattern key different slots")) return false;
    模式 = 首.信息->定义;
    auto 变化 = 规则;
    变化.结果文本 = "主体在后";
    const auto 冲突 = 语言.建立或取得语法规则(lang, 变化, 另批);
    if (!核验(冲突.状态 == S::输入拒绝 && !冲突.发布种类, "same key different definition")) return false;
    变化.编号 = "order-B";
    if (!核验(语言.建立或取得语法规则(lang, 变化, 版本).发布种类 == P::已建立,
        "unrelated incomplete grammar allows new key")) return false;
    if (!数据.修改字段值(编号关系, 基础值{规则.编号})) return false;
    const auto 未定 = 建规则();
    const auto 引用未定 = 建模式();
    if (!核验(未定.状态 == S::内部不一致 && !未定.发布种类
        && 引用未定.状态 == S::内部不一致 && !引用未定.发布种类,
        "duplicate without provenance blocks registration and use")) return false;
    if (!有效(数据.添加字段值(另, 版本键, 基础值{另批}))) return false;
    const auto 重键 = 建规则();
    const auto 引用重键 = 建模式();
    if (!核验(重键.状态 == S::内部不一致 && !重键.发布种类
        && 引用重键.状态 == S::内部不一致 && !引用重键.发布种类
        && 数据.查询目标字段(lang, 语种键).size() == 4, "duplicate blocks registration and use")) return false;

    基础节点组追加请求 请求;
    请求.只读预期.节点组.push_back(原.结构->节点);
    请求.只读预期.字段集合组.push_back({初.信息->节点, {}, {}, 原.结构->字段组});
    请求.新节点组.resize(1);
    if (数据.核验只读预期(请求.只读预期) != A::已完成
        || !数据.修改字段值(结果关系, 基础值{变化.结果文本})) return false;
    const auto 过期 = 数据.原子追加节点组(请求);
    if (!核验(过期.状态 == A::预期不符 && 过期.新节点组.empty(),
        "atomic append rejects changed definition")) return false;
    if (!数据.修改字段值(编号关系,基础值{std::string("unrelated")})
        || !数据.修改字段值(结果关系,基础值{规则.结果文本}) || !数据.删除字段(版本关系)) return false;
    const auto 无批次 = 建规则();
    const auto 依赖无批次 = 建模式();
    if (!核验(无批次.发布种类 == P::已复用 && 无批次.信息 && 无批次.信息->节点 == 初.信息->节点
        && 无批次.信息->种子版本.empty() && 依赖无批次.发布种类 == P::已复用
        && 依赖无批次.信息 && 依赖无批次.信息->节点 == 首.信息->节点,
        "missing provenance alone does not remove a formal grammar")) return false;

    // 两份声明只改变约束所指的局部角色。模式槽字母相同不代表角色相同。
    新语言语法规则定义 次数;
    次数.编号 = "网.角色出现一次";
    次数.种类 = 新语言语法种类::一致;
    次数.条件 = "局部角色出现数";
    次数.结果文本 = "出现数须在声明区间内";
    次数.角色出现数 = 新语法角色出现数约束{"P",1,1};
    const auto 先登 = 语言.建立或取得语法规则(lang,次数,"M12-含义网-v3");
    if (!先登.信息 || 先登.发布种类 != P::已建立) return false;
    auto 引文 = 次数;
    引文.角色出现数->局部角色 = "原文";
    const auto 异义 = 语言.建立或取得语法规则(lang,引文,"M12-显式引文-v1");
    const auto 原规则 = 语言.获取语法规则(先登.信息->节点);
    const auto 再查 = 语言.建立或取得语法规则(lang,次数,另批);
    if (!核验(异义.状态 == S::输入拒绝 && !异义.发布种类 && !异义.信息
        && 原规则.信息 && 原规则.信息->定义 == 次数 && 原规则.信息->种子版本 == "M12-含义网-v3"
        && 再查.发布种类 == P::已复用 && 再查.信息 && 再查.信息->节点 == 先登.信息->节点,
        "role-name conflict rejected without overwriting or duplicating the original")) return false;

    // 只在本自检的独立数据内改变已读标识，验证命中后仍核同目录的其它来源。
    auto 异定义 = 概念;
    异定义.含义角色组.front().局部编号 = "Other";
    const auto 结构冲突 = 语言.建立或取得结构概念(异定义,另批);
    if (!核验(结构冲突.状态 == S::输入拒绝 && !结构冲突.发布种类 && !结构冲突.信息,
        "same structure key with a different role is rejected")) return false;
    const auto 另一节点 = 另一结构.信息->节点;
    const auto 材料 = 数据.查询完整节点结构(另一节点);
    if (!材料.结构) return false;
    稳定编码 标识关系{}, 标识键{};
    for (const auto& 项 : 材料.结构->字段组) {
        const auto* 值 = std::get_if<基础值>(&项.内容);
        const auto* 文本 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
        if (!文本 || *文本 != 同名概念.种子标识) continue;
        if (有效(标识关系)) return false;
        标识关系 = 项.编码;
        标识键 = 项.字段节点;
    }
    if (!有效(标识关系) || !数据.修改字段值(标识关系,基础值{概念.种子标识})) return false;
    const auto 同键 = 语言.建立或取得结构概念(概念,另批);
    if (!核验(同键.状态 == S::内部不一致 && !同键.发布种类 && !同键.信息,
        "duplicate concept after a valid match blocks reuse")) return false;
    if (!数据.删除字段(标识关系)) return false;
    const auto 缺键 = 语言.建立或取得结构概念(概念,版本);
    if (!核验(缺键.状态 == S::内部不一致 && !缺键.发布种类 && !缺键.信息,
        "unresolved concept key blocks reuse")) return false;
    if (!有效(数据.添加字段值(另一节点,标识键,基础值{同名概念.种子标识}))) return false;
    const auto 复核 = 语言.建立或取得结构概念(概念,另批);
    return 核验(复核.发布种类 == P::已复用 && 复核.信息 && 复核.信息->节点 == 结构.信息->节点
        && 复核.信息->定义 == 结构.信息->定义, "restored directory reuses original concept");
}

bool 验证节点组自有结构() {
    using 状态 = 基础结构操作状态;
    using 批次 = std::vector<std::pair<稳定编码, std::optional<基础节点结构>>>;
    基础数据集 数据;
    const auto 键 = 数据.新建节点(), 甲 = 数据.新建节点(), 乙 = 数据.新建节点();
    const auto 空 = 数据.新建节点(), 缺 = 数据.新建节点();
    const auto 首项 = 数据.添加字段值(甲, 键, 基础值{std::int64_t{1}});
    if (!核验(有效(首项) && 数据.删除节点(缺) && 有效(数据.添加字段节点(甲, 键, 乙))
        && 有效(数据.添加关系(乙, 空, 基础外部关系类型::父子, 0)), "own batch setup")) return false;
    for (std::int64_t i = 0; i < 20; ++i)
        if (!有效(数据.添加字段值(甲, 键, 基础值{std::vector<std::int64_t>{i, i}}))) return false;
    const std::vector<稳定编码> 请求{缺, 空, 乙, 甲};
    批次 批;
    const auto 核同 = [&](const 基础联合节点查询结果& 全) {
        if (全.状态 != 状态::已完成 || 全.节点组.size() != 批.size()) return false;
        for (std::size_t i = 0; i < 批.size(); ++i) {
            const auto& 项 = 全.节点组[i];
            const auto& [编码, 自有] = 批[i];
            if (项.查询节点 != 编码 || 项.快照.has_value() != 自有.has_value()) return false;
            if (自有 && (自有->节点 != 项.快照->结构.节点 || 自有->字段组 != 项.快照->结构.字段组)) return false;
        }
        return true;
    };
    const auto 原 = 数据.查询节点组完整结构(请求);
    if (!核验(数据.查询节点组自有结构(请求, 批) == 状态::已完成 && 核同(原)
        && 批.size() == 4 && 批[0].first == 甲 && 批[0].second && 批[0].second->字段组.size() == 22
        && 批[1].second && 批[1].second->字段组.empty() && 批[2].second && !批[3].second
        && 原.节点组[1].快照->入向字段组.size() == 1 && 原.节点组[1].快照->出向外部关系组.size() == 1
        && 原.节点组[2].快照->入向外部关系组.size() == 1, "own batch ordered projection and absence")) return false;
    const auto 前批 = 批;
    if (!核验(数据.修改字段值(首项, 基础值{std::int64_t{2}})
        && 数据.查询节点组自有结构(请求, 批) == 状态::已完成 && !核同(原)
        && 核同(数据.查询节点组完整结构(请求)) && 前批[0].second->字段组 == 原.节点组[0].快照->结构.字段组
        && 数据.删除字段(首项) && 数据.查询节点组自有结构(请求, 批) == 状态::已完成
        && 批[0].second && 批[0].second->字段组.size() == 21, "own batch changes and deletion")) return false;
    for (const auto& 非法 : std::vector<std::vector<稳定编码>>{{}, {乙, {}}, {乙, 甲, 乙}}) {
        批 = 前批;
        const auto 全 = 数据.查询节点组完整结构(非法);
        if (!核验(数据.查询节点组自有结构(非法, 批) == 状态::入口拒绝 && 批.empty()
            && 全.状态 == 状态::入口拒绝 && 全.节点组.empty(), "own batch invalid input")) return false;
    }

    const auto 左 = 数据.新建节点(), 右 = 数据.新建节点();
    const auto 左值 = 数据.添加字段值(左, 键, 基础值{std::int64_t{0}});
    const auto 右值 = 数据.添加字段值(右, 键, 基础值{std::int64_t{0}});
    if (!有效(左值) || !有效(右值)) return false;
    std::atomic<bool> 就绪{false}, 结束{false}, 写成功{true};
    std::jthread 写者([&] {
        就绪.wait(false);
        for (std::int64_t i = 1; i <= 64; ++i) {
            auto 全 = 数据.查询节点组完整结构({左, 右});
            if (全.状态 != 状态::已完成 || 全.节点组.size() != 2 || !全.节点组[0].快照 || !全.节点组[1].快照) {
                写成功 = false; break;
            }
            基础字段组合变化请求 变更;
            for (auto& 项 : 全.节点组) 变更.预期节点组.push_back(std::move(*项.快照));
            变更.替换字段组 = {{左值, 基础值{i}}, {右值, 基础值{i}}};
            if (数据.原子比较变更字段组(变更).状态 != 基础字段组合变化状态::已完成) {
                写成功 = false; break;
            }
        }
        结束 = true;
    });
    就绪 = true;
    就绪.notify_one();
    std::size_t 读取次数 = 0;
    do {
        if (数据.查询节点组自有结构({右, 左}, 批) != 状态::已完成 || 批.size() != 2
            || !批[0].second || !批[1].second || 批[0].second->字段组.size() != 1
            || 批[1].second->字段组.size() != 1 || 批[0].second->字段组.front().内容 != 批[1].second->字段组.front().内容)
            return 核验(false, "own batch shared view");
        ++读取次数;
        std::this_thread::yield();
    } while (!结束);
    写者.join();
    if (!核验(写成功 && 数据.查询节点组自有结构({左, 右}, 批) == 状态::已完成 && 批.size() == 2
        && 批[0].second && !批[0].second->字段组.empty()
        && 批[0].second->字段组.front().内容 == 基础字段内容{基础值{std::int64_t{64}}}, "own batch shared view")) return false;
    std::printf("reads=%zu writes=64\n", 读取次数);

    // 用相同请求逐次比较值副本。计时不包含造数、结果判等和输出。
    using 时钟 = std::chrono::steady_clock;
    for (const int 新增 : {0, 512}) {
        for (int i = 0; i < 新增; ++i)
            if (!有效(数据.添加字段节点(数据.新建节点(), 键, 乙))) return false;
        时钟::duration 联合耗时{}, 自有耗时{};
        for (int i = 0; i < 128; ++i) {
            基础联合节点查询结果 全;
            状态 读 = 状态::入口拒绝;
            批.clear();
            const auto 联合读 = [&] {
                const auto 起 = 时钟::now();
                全 = 数据.查询节点组完整结构(请求);
                联合耗时 += 时钟::now() - 起;
            };
            const auto 自有读 = [&] {
                const auto 起 = 时钟::now();
                读 = 数据.查询节点组自有结构(请求, 批);
                自有耗时 += 时钟::now() - 起;
            };
            if (i % 2) { 联合读(); 自有读(); } else { 自有读(); 联合读(); }
            if (读 != 状态::已完成 || !核同(全)) return 核验(false, "own batch paired");
        }
        std::printf("incoming=%d pairs=128 full_us=%.3f own_us=%.3f\n", 新增 + 1,
            std::chrono::duration<double, std::micro>(联合耗时).count(),
            std::chrono::duration<double, std::micro>(自有耗时).count());
    }
    return 核验(true, "own batch paired");
}

bool 验证内存组合发表() {
    using P = 基础组合发表状态;
    using A = 基础结构操作状态;
    基础数据集 数据;
    const auto 字段键 = 数据.新建节点();
    const auto 宿主 = 数据.新建节点();
    const auto 原字段 = 数据.添加字段值(宿主, 字段键, 基础值{std::int64_t{10}});
    if (!核验(有效(字段键) && 有效(宿主) && 有效(原字段), "memory fixture seed")) return false;
    const auto 读据 = 数据.查询节点组完整结构({宿主});
    if (!核验(读据.状态 == A::已完成 && 读据.节点组.size() == 1 && 读据.节点组.front().快照,
            "memory fixture complete premise")) return false;
    const auto& 原结构 = *读据.节点组.front().快照;
    const auto 原字段内容 = 数据.查询字段关系(原字段);
    const 稳定编码 预期新节点{原字段.值 + 1};

    基础节点组追加请求 请求;
    请求.预期联合节点组.push_back(原结构);
    请求.新节点组.push_back({{{字段键, 宿主}}});
    请求.替换字段组.push_back({原字段, 基础值{std::int64_t{30}}});

    auto 旧请求 = 请求;
    旧请求.预期联合节点组.front().结构.字段组.front().内容 = 基础值{std::int64_t{20}};
    const auto 拒旧 = 数据.提交结构变化(旧请求);
    if (!核验(拒旧.状态 == P::前提已变化 && 拒旧.回执组.empty() && !数据.查询节点(预期新节点)
            && 数据.查询字段关系(原字段) == 原字段内容, "stale memory premise leaves zero publication"))
        return false;

    基础数据集 另一数据;
    const auto 外部 = 另一数据.封存原子追加片段(请求);
    if (!核验(外部.片段.has_value(), "foreign fragment can be sealed in its own dataset")) return false;
    const auto 拒外部 = 数据.提交结构变化(std::vector<基础封存追加片段>{*外部.片段});
    if (!核验(拒外部.状态 == P::入口拒绝 && 拒外部.回执组.empty() && !数据.查询节点(预期新节点)
            && 数据.查询字段关系(原字段) == 原字段内容, "foreign fragment leaves zero publication"))
        return false;

    const auto 片段 = 数据.封存原子追加片段(请求);
    if (!核验(片段.片段.has_value(), "seal complete memory change")) return false;
    const auto 发表 = 数据.提交结构变化(std::vector<基础封存追加片段>{*片段.片段});
    if (!核验(发表.状态 == P::已发表 && 发表.回执组.size() == 1
            && 发表.回执组.front().对应片段(*片段.片段)
            && 发表.回执组.front().新节点组() == std::vector<稳定编码>{预期新节点},
            "grouped memory publication and stable allocated identity")) return false;
    const auto 新字段组 = 数据.查询字段(预期新节点, 字段键);
    const auto 后字段内容 = 数据.查询字段关系(原字段);
    if (!核验(后字段内容 && 后字段内容->编码 == 原字段
            && 后字段内容->内容 == 基础字段内容{基础值{std::int64_t{30}}}
            && 新字段组.size() == 1 && 新字段组.front().内容 == 基础字段内容{宿主},
            "independent owner readback and preserved field identity")) return false;

    const auto 后证据 = 数据.查询节点组完整结构({宿主});
    if (后证据.状态 != A::已完成 || 后证据.节点组.size() != 1 || !后证据.节点组.front().快照) return false;
    基础节点组追加请求 无变化;
    无变化.预期联合节点组.push_back(*后证据.节点组.front().快照);
    无变化.替换字段组 = 请求.替换字段组;
    const auto 无改 = 数据.提交结构变化(无变化);
    const auto 新码 = 数据.新建节点();
    if (!核验(无改.状态 == P::无变化 && 数据.查询字段关系(原字段) == 后字段内容
            && 数据.查询字段(预期新节点, 字段键) == 新字段组 && 新码.值 == 新字段组.front().编码.值 + 1,
        "no-change memory commit preserves fields and allocator")) return false;

    // 纯追加既要保留旧入向字段，又要同时提供新字段、外部关系及各自的双向索引。
    基础节点组追加请求 追加;
    追加.预期联合节点组.push_back(*后证据.节点组.front().快照);
    追加.新节点组.push_back({{{字段键, 宿主}}});
    constexpr auto 父子 = 基础外部关系类型::父子;
    追加.追加外部关系组.push_back({宿主, 基础组内节点引用{0}, 父子});
    const auto 新增 = 数据.提交结构变化(追加);
    if (!核验(新增.状态 == P::已发表 && 新增.回执组.size() == 1,
        "append-only publication")) return false;
    const auto& 回执 = 新增.回执组.front();
    if (!核验(回执.新节点组().size() == 1 && 回执.新节点初始字段关系组().size() == 1
            && 回执.新节点初始字段关系组().front().size() == 1 && 回执.追加外部关系组().size() == 1,
        "append-only receipt")) return false;
    const auto 子 = 回执.新节点组().front();
    const auto 字段 = 数据.查询字段(子, 字段键);
    const auto 反向 = 数据.查询目标字段(宿主, 字段键);
    const auto 关系 = 数据.查询源关系(宿主, 父子);
    const auto 联合 = 数据.查询节点组完整结构({宿主});
    if (!核验(子.值 == 新码.值 + 1 && 字段.size() == 1
            && 字段.front().编码 == 回执.新节点初始字段关系组().front().front()
            && 字段.front().内容 == 基础字段内容{宿主}
            && 反向 == std::vector<基础字段关系>{新字段组.front(), 字段.front()}
            && 关系.size() == 1 && 关系.front().编码 == 回执.追加外部关系组().front()
            && 关系.front().目标节点 == 子 && 数据.查询目标关系(子, 父子) == 关系
            && 联合.状态 == A::已完成 && 联合.节点组.size() == 1 && 联合.节点组.front().快照
            && 联合.节点组.front().快照->入向字段组 == 反向
            && 联合.节点组.front().快照->出向外部关系组 == 关系,
        "append-only forward reverse and joint readback")) return false;
    const auto 重复 = 数据.提交结构变化(追加);
    if (!核验(重复.状态 == P::前提已变化 && 重复.回执组.empty()
            && 数据.查询目标字段(宿主, 字段键) == 反向 && 数据.查询源关系(宿主, 父子) == 关系
            && 数据.新建节点().值 == 关系.front().编码.值 + 1,
        "stale append-only premise keeps indexes and allocator")) return false;

    // 交错两个字段键，独立按关系编码读回，覆盖空组、短组边界及长组。
    const auto 目标 = 数据.新建节点();
    const auto 另一键 = 数据.新建节点();
    std::vector<基础字段关系> 预期;
    const auto 核入向 = [&] {
        const auto 批 = 数据.查询节点组完整结构({目标});
        return 批.状态 == A::已完成 && 批.节点组.size() == 1 && 批.节点组.front().快照
            && 批.节点组.front().快照->结构.节点.编码 == 目标
            && 批.节点组.front().快照->入向字段组 == 预期;
    };
    if (!核验(核入向(), "empty incoming field group")) return false;
    for (std::size_t 数量 : {1, 31, 32, 33, 96}) {
        while (预期.size() < 数量) {
            const auto 键 = 预期.size() % 2 ? 另一键 : 字段键;
            const auto 码 = 数据.添加字段节点(子, 键, 目标);
            const auto 单项 = 数据.查询字段关系(码);
            if (!单项 || 单项->所属节点 != 子 || 单项->字段节点 != 键
                || 单项->内容 != 基础字段内容{目标}) return false;
            预期.push_back(*单项);
        }
        if (数量 < 96 && !核入向()) return false;
    }
    return 核验(预期.size() == 96 && 核入向(), "joint incoming fields match independent reads at 1/31/32/33/96");
}

bool 验证内存真实任务候选() {
    using T = 新任务操作状态;
    using R = 新任务治理方法召回状态;
    const auto 记录 = [](bool 条件, const char* 名称) {
        std::printf("%s %s\n", 名称, 条件 ? "PASS" : "FAIL");
        std::fflush(stdout);
        return 条件;
    };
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

    const auto& D号 = *真根.服务根;
    const auto 捕获 = [&] { return 全局基础数据集.查询节点组完整结构({T号, C号, D号}); };
    const auto 发表快照 = 捕获();
    if (!记录(发表快照.状态 == 基础结构操作状态::已完成 && 发表快照.节点组.size() == 3
            && std::ranges::all_of(发表快照.节点组, [](const auto& 项) { return 项.快照.has_value(); }),
            "task published structure independently readable")) return false;
    const auto 仍相同 = [&] {
        const auto 当前 = 捕获();
        if (当前.状态 != 基础结构操作状态::已完成 || 当前.节点组.size() != 发表快照.节点组.size()) return false;
        return std::ranges::equal(发表快照.节点组, 当前.节点组, [](const auto& 旧, const auto& 新) {
            if (旧.查询节点 != 新.查询节点 || !旧.快照 || !新.快照) return false;
            const auto& 左 = *旧.快照;
            const auto& 右 = *新.快照;
            return 左.结构.节点 == 右.结构.节点 && 左.结构.字段组 == 右.结构.字段组
                && 左.入向字段组 == 右.入向字段组 && 左.入向外部关系组 == 右.入向外部关系组
                && 左.出向外部关系组 == 右.出向外部关系组;
        });
    };

    const auto 读回 = 任务.读回任务方法候选(T号, C号);
    if (!记录((读回.状态 == 新任务治理候选读回状态::已读回有候选
            || 读回.状态 == 新任务治理候选读回状态::已读回完整无候选)
            && 读回.材料 && 读回.材料->需求节点 == D号 && 读回.材料->任务节点 == T号,
            "formal task candidate readback")) return false;

    const auto 重复 = 任务.查询任务方法候选并发布(T号, {});
    if (!记录(重复.候选材料节点 == C号 && 重复.发布结果 && 重复.发布结果->状态 == T::精确重复
            && 仍相同(), "real task repeated without publication")) return false;

    auto 窄查 = 读材料->查询;
    窄查.作用域 = 新方法作用域::普通世界;
    const auto 窄候选 = 方法.查询候选方法(窄查);
    if (!记录(窄候选.状态 == 新方法操作状态::已找到 && 窄候选.方法节点组.empty(),
            "task alternate scope authoritative recall")) return false;
    const auto 不允许 = 任务.发布候选方法材料(
        {T号, D号, 读材料->需求目标, 窄查, 窄候选.状态, true, 窄候选.方法节点组});
    if (!记录(不允许.状态 == T::入口拒绝 && !不允许.材料节点 && 仍相同(),
            "task noncanonical query rejected without publication")) return false;

    const auto 取唯一引用 = [](稳定编码 宿主, 稳定编码 目标) -> std::optional<基础字段关系> {
        const auto 读回 = 全局基础数据集.查询完整节点结构(宿主);
        if (!读回.结构) return {};
        std::optional<基础字段关系> 字段;
        for (const auto& 项 : 读回.结构->字段组) {
            if (项.内容 != 基础字段内容{目标}) continue;
            if (字段) return {};
            字段 = 项;
        }
        if (!字段 || 全局基础数据集.查询字段关系(字段->编码) != 字段) return {};
        return 字段;
    };
    return 记录(取唯一引用(T号, C号) && 取唯一引用(C号, T号) && 取唯一引用(C号, D号),
        "task candidate reference identities retained in live memory");
}

} // namespace

bool 运行当前内存结构工程验证(std::string_view 用例) noexcept {
    try {
        // 全局 owner 的具名用例各自使用独立进程；一个调用只分派一个用例。
        constexpr std::string_view 定向前缀="relation-innate-pattern-call-base:";
        constexpr std::string_view 语言前缀="relation-innate-pattern-call-language:";
        const bool 成功 = 用例.starts_with(语言前缀) ? 验证先天句型定向语言调用(用例.substr(语言前缀.size()))
            : 用例.starts_with(定向前缀) ? 验证先天句型定向基础调用(用例.substr(定向前缀.size()))
            : 用例 == "owned-fields" ? 验证节点组自有结构()
            : 用例 == "language-registration" ? 验证语言登记依赖()
            : 用例 == "reference" ? 验证内存指代引用()
            : 用例 == "task-candidate" ? 验证内存真实任务候选()
            : 用例 == "nl-question" ? 验证普通内存补问任务()
            : 用例 == "nl-learn-structure" ? 验证隔离教学句式学习()
            : 用例 == "relation-catalog" ? 验证全量关系定义初始化()
            : 用例 == "relation-exists" ? 验证已登记存在量化求值(false)
            : 用例 == "relation-quantifiers" ? 验证已登记存在量化求值(true)
            : 用例 == "relation-demand-target" ? 验证已登记需求目标求值()
            : 用例 == "relation-shared-target" ? 验证已登记组成需求共享角色()
            : 用例 == "relation-adopted-service" ? 验证已登记采用需求服务联接()
            : 用例 == "relation-innate-pattern-call" ? 验证先天句型实际调用()
            : 用例 == "relation-exclusive-concept" ? 验证已登记专属概念求值()
            : 用例 == "relation-innate-pattern" ? 验证底册先天关系句型()
            : 用例 == "relation-a" ? 正式隔离内存关系夹具::核对A()
            : 用例 == "relation-b" ? 正式隔离内存关系夹具::核对B()
            : 用例 == "compound-publication" && 验证内存组合发表();
        std::puts(成功 ? "current memory structures verification passed"
                     : "current memory structures verification failed");
        return 成功;
    } catch (...) {
        return false;
    }
}

} // namespace 海中鱼巣
