#include "自检.当前内存结构.h"
#include "自检.学习激活.h"
#include "自检.学习查找.h"
#include "自检.学习词典.h"
#include <cstdlib>
#include "新_外设世界树类.h"
#include "服务值结算.本能运行服务.h"
#include "因果.任务筹办服务.h"
#include "../领域/新_自然语言世界树类.h"
#include "../领域/学习.需求治理.h"
#include "../领域/学习.正式需求.h"
#include "../领域/任务.学习来源.h"
#include <limits>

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
#include "../线程/新_任务管理线程类.h"
#include <future>

#include <algorithm>
#include <atomic>
#include <barrier>
#include <chrono>
#include <thread>
#include <array>
#include <cstdio>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace 海中鱼巣 {

bool 验证语言方法取得();
bool 验证隔离帧计量依据();
bool 验证分界前提学习(bool 实际调用,bool 后步=false,bool 核执行=false,bool 组合=false,bool 唤醒=false,bool 运行组合=false);
bool 验证相邻步骤映射();
bool 验证主动动作因果交付(bool 学习);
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
    // 独立验收预期，沿用原 13 个取向及方法说明新增的 8 个取向。
    // 同一位置分别验填项询问与只读核查请求，不按全量外参展开。
    constexpr std::pair<std::string_view,std::int64_t> 取向[] = {
        {"B001-1",1},{"B002-1",1},{"B021-1",1},{"B023-1",1},{"B025-1",1},
        {"B055-1",1},{"B062-2",0},{"B062-2",1},{"B082-1",1},{"B108-3",1},
        {"C030-1",2},{"C061-1",1},{"C082-1",1},
        {"B069-1",2},{"B070-1",1},{"B070-2",1},{"B070-3",1},
        {"B071-1",1},{"B071-2",1},{"B071-3",1},{"B072-1",2}
    };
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
        constexpr std::array<const char*,3> 名{"statement","question","imperative"};
        std::set<std::pair<U,std::vector<std::int64_t>>> 待核{
            {U::陈述,{}},{U::疑问,{}},{U::祈使,{}}
        };
        for (const auto& [关系,位] : 取向) {
            if (关系 != 编号) continue;
            待核.insert({U::疑问,{位}});
            待核.insert({U::祈使,{位}});
        }
        for (const auto& s : 回读.句型组) {
            const auto 命中 = 待核.erase({s.用途,s.待求角色位}) == 1;
            槽位正确 &= 命中;
            std::printf("REL-INNATE ROW %.*s %s relation=%llu pattern=%llu sought=%lld expected=%d\n",
                static_cast<int>(编号.size()),编号.data(),
                s.用途 == U::陈述 ? 名[0] : s.用途 == U::疑问 ? 名[1] : s.用途 == U::祈使 ? 名[2] : "invalid",
                static_cast<unsigned long long>(身份.值),static_cast<unsigned long long>(s.身份.值),
                s.待求角色位.empty() ? -1LL : static_cast<long long>(s.待求角色位.front()),命中 ? 1 : 0);
        }
        槽位正确 &= 待核.empty();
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
    const auto 非陈述数 = 编号组.size() + std::size(取向);
    if (!核(全部有效 && 齐全 == 编号组.size()
        && 总数 == std::array<std::size_t,3>{编号组.size(),非陈述数,非陈述数},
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

// 用局部结构检验调用拓扑，不向方法树发布、登记函数或产生执行实例。
bool 验证组合调用拓扑() {
    using M=新_方法类;
    M::执行结构读取结果 g;
    g.状态=M::执行结构读取状态::已读取;
    g.根方法节点组={{1}};
    g.方法组.resize(3);
    for (std::size_t i=0;i<3;++i) {
        auto& m=g.方法组[i];
        m.节点=稳定编码{i+1};
        m.实现方式=i<2 ? 新方法实现方式::组合 : 新方法实现方式::本能;
        m.条件结果组.resize(1);
        m.条件结果组[0].结果节点=稳定编码{101+i};
    }
    auto& parent=g.方法组[0];
    parent.组合入口步骤节点=稳定编码{11};
    parent.组合步骤组={{{11},{2},1},{{12},{3},2}};
    parent.结果转移组={{{31},{11},{102},{},{12}},{{32},{12},{103},{},{11}}};
    auto& child=g.方法组[1];
    child.组合入口步骤节点=稳定编码{21};
    child.组合步骤组={{{21},{3},1}};
    auto& leaf=g.方法组[2];
    leaf.本能函数登记名="local-structure-only";
    const auto check=[](bool ok,const char* detail) {
        std::printf("%s %s\n",detail,ok ? "PASS" : "FAIL");
        return ok;
    };
    if (!check(!M::组合调用结构闭合(g),"reject transitions without exit")) return false;
    leaf.条件结果组.emplace_back().结果节点=稳定编码{104};
    if (!check(M::组合调用结构闭合(g),"nested calls and shared leaf, internal result loop with exit")) return false;
    auto invalid=[&](const char* reason,auto vary) {
        auto copy=g;
        vary(copy.方法组);
        return check(!M::组合调用结构闭合(copy),reason);
    };
    return invalid("direct method recursion",[](auto& m){m[1].组合步骤组[0].调用方法节点={2};})
        && invalid("indirect method recursion",[](auto& m){m[1].组合步骤组[0].调用方法节点={1};})
        && invalid("unknown method",[](auto& m){m[1].组合步骤组[0].调用方法节点={4};})
        && invalid("missing entry",[](auto& m){m[0].组合入口步骤节点.reset();})
        && invalid("unreachable step",[](auto& m){m[0].结果转移组.clear();})
        && invalid("foreign result",[](auto& m){m[0].结果转移组[0].当前结果节点={103};})
        && invalid("ambiguous result",[](auto& m){m[0].结果转移组.push_back({{33},{11},{102},稳定编码{22},{12}});})
        && invalid("unregistered leaf",[](auto& m){m[2].本能函数登记名.reset();});
}

bool 验证内存真实任务候选(bool 只验动态实现 = false, bool 只验动作 = false, bool 只验反查 = false, bool 只验方向任务 = false, bool 只验组合 = false) {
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
    if (只验动态实现 || 只验动作 || 只验反查 || 只验方向任务 || 只验组合) {
        方法.初始化治理场景组织();
        W.特征概念服务.装配存在成员读取接口(&W.存在服务);
        if (!记录(W.存在服务.装配存在集合成员保护字段(W.特征概念服务.存在集合成员保护字段())
            && W.特征概念服务.建立或取得特征类别根概念().概念节点
            && W.特征概念服务.读取特征类别根概念保护().信息, "membership protection and parameter categories")) return false;
        using S = 动态实现状态;
        using D = 动态概念操作状态;
        auto& C = W.名称关系服务.词典动态概念所有者();
        const auto& read = W.动态概念服务;
        if (!记录(&C == &read, "same world owner")) return false;
        auto& B = W.二次特征概念服务;
        const auto root = W.存在概念服务.读取存在根概念保护();
        const auto type = W.特征服务.建立或取得先天温度类型概念();
        if (!记录(root.信息 && type.信息, "formal subject and feature")) return false;
        const auto E = root.信息->节点, F = type.信息->节点;
        if (只验动作) {
            using R = 统一关系状态;
            关系概念类 rel;
            if (!记录(W.语言服务.初始化() && 有效(自然语言组织根节点),"registry root")) return false;
            const auto rootId = 自然语言组织根节点;
            const auto built = [](R s){return s==R::已建立 || s==R::已复用;};
            if (!记录(built(rel.登记存在直接组成关系定义(rootId).状态)
                && built(rel.登记首批特征取值定义(rootId).状态)
                && built(rel.登记语言问题实际答复关系定义(rootId).状态)
                && built(rel.初始化底册关系定义(rootId)),"formal read relations")) return false;
            const auto op = [&](const char* key,特征取值位置 pos) -> std::optional<动作概念定义> {
                const auto r=rel.按底册编号读取关系定义(key);
                if (r.状态!=R::已读取 || r.闭包.size()!=1) return {};
                return 动作投影.读取先天取材投影({r.闭包.front().身份,E,E,F,pos});
            };
            const auto cur=op("B025-1",特征取值位置::当前值);
            const auto hist=op("B025-4",特征取值位置::历史不同值);
            if (!记录(cur && hist && !cur->抽象方法节点 && !hist->抽象方法节点
                && !op("B025-4",特征取值位置::当前值),"operator and requested position must agree")) return false;
            const auto x=C.建立或取得动作概念(*cur), y=C.建立或取得动作概念(*hist);
            if (!记录(x.概念节点 && y.概念节点 && x.概念节点!=y.概念节点,"distinct operations before M")) return false;
            const auto c=*x.概念节点, h=*y.概念节点;
            const auto before=read.读取动作概念定义保护(c);
            if (!记录(before.信息 && before.信息->动作定义==cur && !before.完整保护组.empty()
                && read.判断动态概念包含(c,h).包含==false && read.判断动态概念包含(h,c).包含==false
                && read.按概念读取实现(c,方法).状态==S::尚无关联,"same roles, distinct operation, empty membership")) return false;

            const auto g=任务.确保服务值治理定义(E,*基础.服务值特征类型根);
            const auto gov=动作投影.读取动作方法投影({g.节点,E,E,*基础.服务值特征类型根});
            const auto gc=C.建立或取得动作概念(gov);
            if (!记录(gc.概念节点 && gov.能力定义节点==g.节点 && !gov.抽象方法节点
                && 动作投影.核验普通治理动作定义(gov),"governance identity")) return false;
            std::array<稳定编码,3> ms{},ps{},frozen{};
            std::array<动作概念定义,3> calls{};
            // 隔离先天声明：两份取当前值、一份取历史不同值，预测值域完全相同，不登记执行函数。
            for (int i=0;i<3;++i) {
                const auto& declaration=i==2?*hist:*cur;
                const auto id=i==2?h:c;
                新方法知识建立请求 req;
                req.行为=新方法行为::读取;
                req.方法头={{E},{F},{F}};
                for (const auto& role:declaration.参数规格组) {
                    新方法参数规格 a;
                    a.有序规格=role.有序规格;
                    req.参数规格组.push_back(a);
                }
                新方法条件结果定义 pair;
                新方法条件项定义 cond;
                cond.参数序号=1; cond.存在概念节点=E;
                pair.条件.条件项组.push_back(cond);
                新方法结果项定义 effect;
                effect.主要结果=true; effect.参数序号=2; effect.特征类型概念节点=F; effect.特征值域概念节点=F;
                effect.取值位置=i==2?特征取值位置::历史不同值:特征取值位置::当前值;
                pair.结果.结果项组.push_back(effect);
                pair.结果.确认要求.最大等待纳秒=30+(i==1);
                req.条件结果组.push_back(pair);
                const auto r=方法.建立方法知识(req);
                std::printf("method status=%u\n",unsigned(r.状态));
                if (!记录(r.方法节点.has_value(),"method declaration")) return false;
                const auto m=方法.获取方法(*r.方法节点);
                if (!记录(m && m->条件结果组.size()==1 && m->行为==req.行为 && m->参数规格组==req.参数规格组
                    && m->条件结果组.front().结果==pair.结果,"same declaration and branch read back")) return false;
                ms[i]=m->节点; ps[i]=m->条件结果组.front().配对节点;
                calls[i]=动作投影.读取动作方法投影({ms[i],E,E,F});
                const auto old=C.建立或取得动作概念(calls[i]);
                if (!记录(old.概念节点 && old.概念节点!=id && calls[i].抽象方法节点==ms[i],
                    "original call projection kept distinct")) return false;
                frozen[i]=*old.概念节点;
                std::printf("C=%llu R=%llu M=%llu Vm=%llu P=%llu original=%llu\n",id.值,declaration.能力定义节点.值,
                    ms[i].值,m->方法虚拟存在节点.值,ps[i].值,frozen[i].值);
                if (!记录(C.关联实现(id,ms[i],ps[i],方法)==S::依据不符
                    && C.关联先天取材实现(id,ms[i],ps[i],i==2?*cur:*hist,方法)==S::依据不符
                    && C.关联先天取材实现(i==2?c:h,ms[i],ps[i],i==2?*cur:*hist,方法)==S::依据不符
                    && C.关联先天取材实现(id,ms[i],ps[i],declaration,方法)==S::已关联
                    && C.关联先天取材实现(id,ms[i],ps[i],declaration,方法)==S::无变化,
                    "explicit operation required, wrong operation rejected, replay stable")) return false;
                const auto rev=read.按方法读取关联概念(ms[i],方法);
                if (!记录(rev.关联组.size()==1 && rev.关联组[0].概念==id && rev.关联组[0].取材特征==req.参数规格组[1].有序规格
                    && rev.关联组[0].分支==m->条件结果组[0],"independent reverse read")) return false;
            }
            const auto all=read.按概念读取实现(c,方法);
            if (!记录(ms[0]!=ms[1] && all.关联组.size()==2 && all.状态==S::全部暂不可用
                && read.按概念读取实现(h,方法).关联组.size()==1
                && C.建立或取得动作概念(*cur).概念节点==c,"two distinct implementations, no invocation")) return false;
            for (int i=0;i<3;++i) {
                if (!记录(C.解除实现(i==2?h:c,ms[i],ps[i],方法)==S::已解除
                    && read.按方法读取关联概念(ms[i],方法).状态==S::尚无关联
                    && read.读取动作概念定义保护(frozen[i]).信息.value().动作定义==calls[i],
                    "unlink preserves original method and ordered parameters")) return false;
            }
            return 记录(C.建立或取得动作概念(*cur).概念节点==c && read.读取动作概念定义保护(c).信息==before.信息
                && read.按概念读取实现(c,方法).状态==S::尚无关联 && read.按概念读取实现(h,方法).状态==S::尚无关联
                && read.获取动态概念(*gc.概念节点).value().动作定义==gov && 动作投影.核验普通治理动作定义(gov),
                "identity after final unlink, governance intact");
        }
        using I = 二次特征输入来源种类;
        using A = 二次特征输入角色;
        const auto diff = B.建立或取得默认二次特征概念(二次特征算法::有向特征差值,
            {{0,A::左输入,I::特征准确值,F}, {1,A::右输入,I::特征准确值,F}});
        if (!记录(diff.概念节点.has_value(), "ordered difference")) return false;
        const auto up = B.建立或取得参照结果域概念(*diff.概念节点, 二次特征结果域种类::大于);
        if (!记录(up.概念节点.has_value(), "positive domain")) return false;
        if (只验反查 || 只验方向任务 || 只验组合) {
            const auto scene=*初始化.世界树根场景;
            const auto subject=W.场景服务.建立成员存在(scene,{{},{{F,15}}},
                新状态强时间{新状态时间语义::实例绝对UTC,1});
            if (!记录(subject.存在节点 && subject.初始状态节点组.size()==1,"isolated subject")) return false;
            const auto e=*subject.存在节点;
            const auto initial=W.状态服务.获取状态(subject.初始状态节点组[0]);
            if (!initial) return false;
            std::array<稳定编码,2> ks{};
            std::int64_t tick=1;
            const auto put=[&](std::int64_t value) {
                return W.场景服务.更新场景内存在特征值(scene,e,initial->来源实例特征节点,value,
                    {新状态时间语义::实例绝对UTC,++tick}).状态节点;
            };
            if (只验组合) {
                // 证据层使用真实内存所有者，不注入动作。重复出现提供同一具体规律，单独核读时间。
                稳定编码 k{},k2{};
                for (int i=0;i<2;++i) {
                    const auto a=put(11),z=put(18),end=put(26);
                    if (!记录(a && z && end,"three formal state endpoints")) return false;
                    auto stage=[&](稳定编码 from,稳定编码 to,稳定编码& rule) {
                        auto d=W.动态服务.建立原子动态(e,from,to);
                        if (!记录(d.动态节点.has_value(),"atomic dynamic")) return false;
                        const auto attached=W.场景服务.添加动态(scene,*d.动态节点);
                        const auto snapshot=W.场景服务.获取场景(scene);
                        if (!记录((attached==新场景操作状态::已完成 || attached==新场景操作状态::无变化)
                            && snapshot && std::ranges::count(snapshot->动态节点组,*d.动态节点)==1,
                            "actual occurrence in the causal scene")) return false;
                        const auto x=W.因果服务.处理结果动态({*d.动态节点,scene,{from},{},to,*d.动态节点});
                        std::printf("sample=%llu S=%llu..%llu status=%u\n",d.动态节点->值,from.值,to.值,unsigned(x.状态));
                        if (!记录(x.状态==(i ? 新因果操作状态::已建立 : 新因果操作状态::已记录首例)
                            && (!i || x.因果节点),"two occurrences establish rule")) return false;
                        if (i) rule=*x.因果节点;
                        return true;
                    };
                    if (!stage(*a,*z,k) || !stage(*z,*end,k2)) return false;
                }
                因果反向查询服务 q(W.因果服务,W.特征服务,W.特征概念服务,W.存在概念服务,
                    W.动态概念服务,W.动态服务,W.存在服务,W.场景服务);
                std::vector<新因果发生时序> samples;
                std::vector<基础联合节点快照> guard;
                auto s=q.读取发生时序(k,W.状态服务,samples,guard);
                std::printf("K=%llu read=%u samples=%zu guards=%zu\n",k.值,unsigned(s),samples.size(),guard.size());
                if (!记录(s==特征概念规则状态::已完成 && samples.size()==2 && !guard.empty()
                    && samples[0].结果动态!=samples[1].结果动态 && std::ranges::all_of(samples,[&](const auto& w){
                        const auto a=W.状态服务.获取状态(w.前状态),b=W.状态服务.获取状态(w.后状态);
                        return a && b && w.动作动态.值==0 && w.来源具体因果==k && a->强时间.纳秒==w.开始纳秒
                            && b->强时间.纳秒==w.结束纳秒 && w.开始纳秒<w.结束纳秒;
                    }),"read actual changes without inventing actions")) return false;

                反向因果查询请求 req;
                req.参与者组.push_back({1,e,{}});
                req.共同场景节点=scene;
                req.目标结果={1,F,反向因果准确约束{新特征准确值{std::int64_t{26}}}};
                const auto graph=q.查询(req);
                const auto second=std::ranges::find(graph.分支组,k2,&反向因果图分支::因果节点);
                const auto first=std::ranges::find(graph.分支组,k,&反向因果图分支::因果节点);
                std::printf("target=%zu K2=%llu branches=%zu coverage=%u\n",graph.目标节点,k2.值,graph.分支组.size(),unsigned(graph.覆盖));
                if (!记录(!graph.材料已变化 && second!=graph.分支组.end() && first!=graph.分支组.end()
                    && second->结果节点==graph.目标节点 && k!=k2 && first->角色映射==second->角色映射
                    && std::ranges::find(second->全部前提节点,first->结果节点)!=second->全部前提节点.end()
                    && second->筹办去向==反向因果筹办去向::动作未知 && first->筹办去向==second->筹办去向,
                    "actual 26 <- 18 <- 11; no invented action")) return false;

                // 下面仅向无副作用的编排核提供结构样本。局部编号不进入世界、方法树、执行或授权。
                using Route=反向因果筹办去向;
                using Kind=反向因果端类型;
                新因果筹办读回 seed;
                seed.状态=新因果筹办读取状态::已逆推;
                auto& g=seed.通用反查图;
                g.覆盖=反向因果覆盖::未指定起点; g.目标节点=1;
                const 反向因果参与者键 role{反向因果参与者键类::实际存在,0,e};
                for (std::size_t i=1;i<=9;++i) {
                    反向因果图节点 n;
                    n.编号=i; n.类型=i<6 ? Kind::状态 : Kind::动作; n.参与者=role;
                    if (i>=6) n.动作概念节点=稳定编码{i+10};
                    g.节点组.push_back(n);
                }
                // 反向给出四段，顺向为主动、主动、被动、被动；最后一项状态为外部条件。
                for (std::size_t i=1;i<=4;++i) {
                    反向因果图分支 b;
                    b.编号=i; b.结果节点=i; b.因果节点=稳定编码{100+i}; b.来源分支=1;
                    b.概念因果=true; b.因果类型=新因果类型::已知动作;
                    b.全部前提节点={i+1,i+5}; b.角色映射.push_back({1,role});
                    const bool active=i>=3;
                    b.动作触发方式=active?新因果动作触发方式::主动调用:新因果动作触发方式::被动触发;
                    b.筹办去向=active?Route::追溯方法及条件:Route::追溯被动触发条件;
                    g.分支组.push_back(b);
                    if (!active) continue;
                    新因果主动方法参考 ref;
                    ref.图分支编号=i; ref.因果节点=b.因果节点; ref.动作概念节点=稳定编码{i+15};
                    ref.来源具体因果=稳定编码{i+200}; ref.角色绑定组=b.角色映射;
                    ref.实现组.push_back({稳定编码{i+300},稳定编码{i+400},稳定编码{i+500}});
                    ref.正式方法节点组.push_back(ref.实现组.front().方法);
                    seed.主动方法参考组.push_back(ref);
                }
                seed.变化候选组.push_back({稳定编码{101},稳定编码{201},{},{},1,1,Route::追溯被动触发条件,1});
                std::vector<新因果发生时序> clockRows{
                    {{203},{53},{63},{73},{72},20,25,30,3},{{204},{54},{64},{74},{73},10,15,20,4},
                    {{204},{55},{65},{78},{77},1,2,3,4}, // 更早但无法延伸
                    {{202},{},{62},{72},{71},30,0,40,2},{{201},{},{61},{71},{70},40,0,50,1}};
                auto test=[&](auto result,const auto& clocks) {
                    因果任务筹办服务::组织组合候选(result,clocks); return result;
                };
                auto missing=seed;
                missing.主动方法参考组.pop_back();
                const auto no=test(missing,clockRows);
                if (!记录(no.组合候选组.empty() && no.能力缺口组.size()==1 &&
                    no.能力缺口组.front().种类==新因果能力缺口种类::主动动作无对应方法,"missing leaf blocks route")) return false;
                const auto good=test(seed,clockRows);
                if (!记录(good.组合候选组.size()==1 && good.能力缺口组.empty(),"controlled planning input")) return false;
                const auto& path=good.组合候选组.front();
                if (!记录(path.核验分支组==std::vector<std::size_t>{4,3,2,1}
                    && path.外部前提组==std::vector<std::size_t>{5} && path.主动步骤组.size()==2
                    && path.核验依据组.size()==4 && path.核验依据组.front().动作动态.值==54
                    && path.核验依据组.back().结果动态.值==61 && path.主动步骤组[1].核验序号==2
                    && path.主动步骤组[0].调用.方法.值==304 && path.主动步骤组[1].调用.方法.值==303
                    && path.主动步骤组[0].调用.结果.值==504 && path.主动步骤组[1].调用.配对.值==403,
                    "call 304 then 303; verify passive branches 2 and 1; retain input 5")) return false;
                auto cycle=seed;
                cycle.通用反查图.分支组.back().全部前提节点[0]=1;
                auto alt=seed;
                auto other=g.分支组.back(); other.编号=7; alt.通用反查图.分支组.push_back(other);
                auto reversed=clockRows; reversed[0].动作纳秒=12;
                auto broken=clockRows; broken[1].后状态=稳定编码{98};
                auto swapped=seed; swapped.主动方法参考组.front().角色绑定组.clear();
                auto passive=clockRows; passive.pop_back();
                auto many=seed;
                many.主动方法参考组[0].实现组.push_back(many.主动方法参考组[1].实现组.front());
                return 记录(test(cycle,clockRows).组合候选组.empty() && test(alt,clockRows).组合候选组.empty()
                    && test(seed,reversed).组合候选组.empty() && test(seed,broken).组合候选组.empty()
                    && test(swapped,clockRows).组合候选组.empty() && test(seed,passive).组合候选组.empty()
                    && test(many,clockRows).组合候选组.empty(),"reject role mismatch, absent passive evidence, cycle, ambiguous source, reversed time, disconnected witnesses, multiple implementations");
            }
            for (int i=0;i<2;++i) {
                const std::int64_t start=i?30:10;
                for (int j=0;j<2;++j) {
                    const auto a=put(start), z=put(20);
                    if (!记录(a && z,"formal before and after")) return false;
                    const auto u=W.状态服务.获取状态(*a),v=W.状态服务.获取状态(*z);
                    if (!记录(u && v && u->来源实例特征节点==initial->来源实例特征节点
                        && v->来源实例特征节点==u->来源实例特征节点 && u->被描述存在节点==e && v->被描述存在节点==e
                        && u->强时间.纳秒<v->强时间.纳秒 && u->固定准确值==新特征准确值{start}
                        && v->固定准确值==新特征准确值{std::int64_t{20}}, "independent ordered state reads")) return false;
                    const auto k=W.因果服务.处理结果状态({*z,scene,{*a},{},*z});
                    std::printf("E=%llu F=%llu start=%lld S=%llu end=20 S=%llu status=%u\n",
                        e.值,u->来源实例特征节点.值,start,a->值,z->值,unsigned(k.状态));
                    if (!记录(k.状态==(j?新因果操作状态::已建立:新因果操作状态::已记录首例)
                        && (!j || k.因果节点),"published occurrence")) return false;
                    if (j) ks[i]=*k.因果节点;
                }
            }
            const auto result=W.因果服务.抽象共同因果({ks[0],ks[1]});
            if (!记录(result.信息 && ks[0]!=ks[1] && result.信息->定义.分支组.size()==2,"two branches")) return false;
            const auto k=W.因果服务.获取概念因果(result.信息->节点);
            if (!记录(k.信息 && k.信息->定义.角色组.size()==1,"independent concept cause read")) return false;
            const auto& branches=k.信息->定义.分支组;
            if (!记录(branches.front().结果状态==branches.back().结果状态,"same final domain")) return false;
            const auto ec=k.信息->定义.角色组.front().存在概念节点;
            const auto end=branches.front().结果状态.值域概念节点;
            const auto down=B.建立或取得参照结果域概念(*diff.概念节点,二次特征结果域种类::小于);
            if (!down.概念节点) return false;
            因果反向查询服务 query(W.因果服务,W.特征服务,W.特征概念服务,W.存在概念服务,
                W.动态概念服务,W.动态服务,W.存在服务,W.场景服务);
            因果任务筹办服务 prepare(query,W.因果服务,方法,read,B,W.特征概念服务,W.特征值服务);
            if (只验方向任务) {
                const auto self=W.场景服务.建立成员存在(scene,
                    {{},{{*基础.安全值特征类型根,0},{*基础.服务值特征类型根,0}}},
                    新状态强时间{新状态时间语义::实例绝对UTC,++tick});
                if (!self.存在节点) return false;
                const auto roots=需求.建立或取得本能双根({
                    {*self.存在节点,{*基础.安全值特征类型根,新需求目标形式::值,
                        *基础.安全值目标概念,*基础.安全值目标比较关系},1},
                    {*self.存在节点,{*基础.服务值特征类型根,新需求目标形式::值,
                        *基础.服务值目标概念,*基础.服务值目标比较关系},1}});
                if (!记录(roots.服务根.has_value(),"formal service root")) return false;
                任务.配置因果筹办读取(prepare);
                任务.初始化任务治理场景组织();
                // 隔离定义只给方向。不指定路径、终值、方法或候选。
                const 新需求目标定义 goal{F,新需求目标形式::变化方向,{},{},新需求变化方向::增加};
                const auto d=需求.建立或取得普通需求({*roots.服务根,e,goal,新需求来源类型::本能定义});
                std::printf("D status=%u\n",unsigned(d.状态));
                if (!记录(d.需求节点.has_value(),"direction demand")) return false;
                const auto t=任务.建立或取得任务(*d.需求节点);
                if (!记录(t.任务节点.has_value(),"direction task")) return false;
                const auto id=*t.任务节点;
                if (!记录(任务.准备任务查找方法(id)==T::已修改,"recall ready")) return false;
                const auto recall=任务.查询任务方法候选并发布(id,{});
                std::printf("T=%llu D=%llu E=%llu FT=%llu recall=%u\n",
                    id.值,d.需求节点->值,e.值,F.值,unsigned(recall.状态));
                if (!记录(recall.状态==R::已发布完整无候选 && recall.候选材料节点,"direct search exhausted")) return false;
                const auto consume=任务.消费任务方法候选(id,*recall.候选材料节点);
                std::printf("consume=%u\n",unsigned(consume.状态));
                if (!记录(consume.状态==新任务治理候选消费状态::已进入等待条件,"original T waiting")) return false;
                const auto concrete=W.因果服务.获取因果(ks.front());
                if (!concrete || concrete->定义.条件状态组.size()!=1) return false;
                for (const auto* s:{&concrete->定义.条件状态组.front(),&concrete->定义.结果状态}) {
                    const auto fc=s->特征类型概念节点;
                    const auto resolved=W.特征概念服务.比较单特征概念(fc,fc);
                    std::printf("source E=%llu FC=%llu root=%llu\n",s->被描述存在节点.值,fc.值,
                        resolved.特征类型根.value_or(稳定编码{}).值);
                    if (!记录(s->被描述存在节点==e && resolved.状态==特征概念规则状态::已完成
                        && resolved.特征类型根==F,"concrete endpoint owner and type root")) return false;
                }
                const auto p=任务.提议任务因果子需求(id,{});
                std::printf("proposal=%u\n",unsigned(p.状态));
                if (!记录(p.依据 && p.依据->请求.父任务节点==id && p.依据->请求.父需求节点==d.需求节点
                    && p.依据->请求.目标存在节点==e && p.依据->请求.目标==goal && !p.依据->请求.结算上下文,
                    "same T D target and direction without terminal value")) return false;
                const auto& r=p.依据->读回;
                std::printf("graph=%zu directed=%zu gaps=%zu\n",r.通用反查图.分支组.size(),
                    r.变化候选组.size(),r.能力缺口组.size());
                if (!记录(r.状态==新因果筹办读取状态::已逆推 && r.变化候选组.size()==1,"directed branch only")) return false;
                const auto& b=r.变化候选组.front();
                const auto& src=branches.at(b.分支-1);
                std::printf("K=%llu branch=%lld role=%lld source=%llu rejected=%llu from=%llu to=%llu\n",
                    b.概念因果.值,b.分支,b.角色,b.来源具体因果.值,ks[1].值,b.前域.值,b.后域.值);
                if (!记录(b.概念因果==k.信息->节点 && b.来源具体因果==ks[0] && b.后域==end
                    && src.条件状态组.size()==1 && src.条件状态组.front().角色==b.角色
                    && src.条件状态组.front().值域概念节点==b.前域 && src.结果状态.角色==b.角色
                    && src.结果状态.特征类型概念节点==F,"same role and feature, opposite branch excluded")) return false;
                const auto gap=[&](新因果能力缺口种类 type) {
                    return std::ranges::any_of(r.能力缺口组,[&](const auto& g) {
                        return g.种类==type && g.目标方向==goal.目标变化方向
                            && g.图分支编号==b.图分支编号 && g.因果节点==b.概念因果;
                    });
                };
                if (!记录(gap(新因果能力缺口种类::未知动作) && gap(新因果能力缺口种类::变化作用次序待证)
                    && r.主动方法参考组.empty() && p.子需求项组.empty() && p.继续推进任务组.empty(),
                    "action and order unresolved, no invented step")) return false;
                const auto after=需求.获取需求(*d.需求节点);
                const auto task=任务.获取任务(id);
                return 记录(after && after->目标==goal && task && task->需求节点==d.需求节点
                    && W.因果服务.获取概念因果(k.信息->节点)==k,"independent T D and causal rule unchanged");
            }
            for (int i=0;i<2;++i) {
                const auto dir=i?*down.概念节点:*up.概念节点;
                const auto dc=C.建立或取得变化模式(ec,{F,{},end},{0,*diff.概念节点,{},dir});
                if (!记录(dc.概念节点.has_value(),"directed change with common end")) return false;
                const auto r=prepare.查询变化候选(*dc.概念节点);
                std::printf("C=%llu RC=%llu K=%llu expected=%llu status=%u candidates=%zu\n",dc.概念节点->值,
                    dir.值,k.信息->节点.值,ks[i].值,unsigned(r.状态),r.候选.size());
                if (!记录(r.状态==因果任务筹办服务::变化反查::进度::已反查 && r.关联配对.empty()
                    && r.候选.size()==1 && r.候选.front().来源具体因果==ks[i]
                    && r.候选.front().概念因果==k.信息->节点 && r.候选.front().后域==end
                    && r.候选.front().去向==反向因果筹办去向::动作未知
                    && read.按概念读取实现(*dc.概念节点,方法).状态==S::尚无关联,
                    "directed candidate only, no method or invocation")) return false;
            }
            return 记录(W.因果服务.获取概念因果(result.信息->节点)==k,"lookup did not change source rule");
        }
        const 动态概念状态项 slot{F};
        const 动态概念特征项 rc{0,*diff.概念节点,{},*up.概念节点};
        const auto first = C.建立或取得变化模式(E, slot, rc);
        if (!记录(first.状态 == D::已建立 && first.概念节点, "definition before method")) return false;
        const auto c = *first.概念节点;
        const auto before = read.获取动态概念(c);
        if (!记录(before && before->主体范围 == E && !before->对应动态节点
            && before->状态变化组 == std::vector{slot} && before->动态特征组 == std::vector{rc}
            && C.按概念读取实现(c, 方法).状态 == S::尚无关联, "zero implementations and no occurrence")) return false;

        // 真实方法所有者发表两份条件结果知识，确认时限有别。不登记函数，不宣称具备加热能力。
        std::array<稳定编码,2> ms{}, ps{};
        for (int i=0; i<2; ++i) {
            新方法知识建立请求 req;
            req.方法头 = {{E},{F},{c}};
            新方法参数规格 spec;
            spec.有序规格 = 新方法有序参数规格{1,新方法参数信息类型::存在,E,{F}};
            req.参数规格组.push_back(spec);
            新方法条件结果定义 pair;
            新方法条件项定义 cond;
            cond.参数序号 = 1;
            cond.存在概念节点 = E;
            pair.条件.条件项组.push_back(cond);
            新方法结果项定义 effect;
            effect.主要结果 = true;
            effect.参数序号 = 1;
            if (i == 0) effect.状态或动态概念节点 = c;
            else {
                effect.特征类型概念节点 = F;
                effect.变化方向概念节点 = *up.概念节点;
            }
            pair.结果.结果项组.push_back(effect);
            pair.结果.确认要求.最大等待纳秒 = 30 + i;
            req.条件结果组.push_back(pair);
            const auto result = 方法.建立方法知识(req);
            std::printf("method[%d] status=%u\n", i, unsigned(result.状态));
            if (!记录(result.方法节点.has_value(), "method published")) return false;
            ms[i] = *result.方法节点;
            const auto m = 方法.获取方法(ms[i]);
            if (!记录(m && 有效(m->方法虚拟存在节点) && m->条件结果组.size()==1, "read M and Vm")) return false;
            ps[i] = m->条件结果组.front().配对节点;
            std::printf("C=%llu M=%llu Vm=%llu P=%llu\n",c.值,ms[i].值,m->方法虚拟存在节点.值,ps[i].值);
            const auto add = C.关联实现(c, ms[i], ps[i], 方法);
            std::printf("associate=%u\n", unsigned(add));
            if (!记录(add == S::已关联 && C.关联实现(c,ms[i],ps[i],方法)==S::无变化,
                "association and idempotent replay")) return false;
        }
        const auto down = B.建立或取得参照结果域概念(*diff.概念节点, 二次特征结果域种类::小于);
        if (!记录(down.概念节点.has_value(), "negative domain")) return false;
        const auto opposite = C.建立或取得变化模式(E,slot,{0,*diff.概念节点,{},*down.概念节点});
        if (!记录(opposite.概念节点 && opposite.概念节点!=c
            && C.关联实现(*opposite.概念节点,ms[1],ps[1],方法)==S::依据不符
            && read.按概念读取实现(*opposite.概念节点,方法).状态==S::尚无关联,
            "reverse direction rejected without linking")) return false;
        const auto all = read.按概念读取实现(c,方法);
        if (!记录(ms[0]!=ms[1] && all.状态 == S::全部暂不可用 && all.关联组.size()==2
            && C.关联实现(c,ms[1],ps[0],方法)==S::依据不符
            && C.按方法读取关联概念(c,方法).状态==S::读取失败
            && C.建立或取得变化模式(E,slot,rc).概念节点 == c
            && C.获取动态概念(c)==before, "two references, wrong owner rejected, unchanged definition")) return false;
        for (int i=0; i<2; ++i) {
            const auto back = read.按方法读取关联概念(ms[i],方法);
            if (!记录(back.状态==S::全部暂不可用 && back.关联组.size()==1
                && back.关联组[0].概念==c && back.关联组[0].方法==ms[i]
                && back.关联组[0].主体.范围概念节点==E && back.关联组[0].分支.配对节点==ps[i]
                && back.关联组[0].分支.结果.确认要求.最大等待纳秒==30+i
                && std::ranges::any_of(all.关联组,[&](const auto& x){
                    return x.方法==ms[i] && x.分支.配对节点==ps[i] && x.主体==back.关联组[0].主体;
                }), "both traversals agree on role, branch and limit")) return false;
            if (!记录(C.解除实现(c,ms[i],ps[i],方法)==S::已解除
                && C.按方法读取关联概念(ms[i],方法).状态==S::尚无关联
                && C.按概念读取实现(c,方法).关联组.size()==std::size_t(1-i), "unlink both directions")) return false;
        }
        return 记录(read.按概念读取实现(c,方法).状态==S::尚无关联 && read.获取动态概念(c)==before
            && C.建立或取得变化模式(E,slot,rc).状态==D::已复用, "last unlink preserved identity and definition");
    }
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

namespace 学习隔离验收 {
using S = 新学习治理状态;
using O = 新学习操作;
using P = 新学习进度;

bool 核(bool 通过, const char* 项, unsigned 状态 = 0) {
    std::printf("learning-gap %s %s status=%u\n", 通过 ? "PASS" : "FAIL", 项, 状态);
    std::fflush(stdout);
    return 通过;
}

// 用隔离外设实际保存的两条材料验证记录级输入，不启动语言生产者或宣称取得来话核收。
bool 核未决(新_学习类& 学习, 新学习提交 原, const 新学习来源& 另, 新学习出生请求& 请求) {
    auto 错 = 原;
    错.已查全且确实未知 = false;
    if (!核(学习.登记或补充(错).状态 == S::输入不合法, "S1 incomplete")) return false;
    错 = 原;
    错.队列 = 原.自我;
    if (!核(学习.登记或补充(错).状态 == S::输入不合法, "S1 wrong queue")) return false;
    错 = 原;
    错.实例号 = 0;
    if (!核(学习.登记或补充(错).状态 == S::前提已变化, "S1 stale instance")) return false;
    错 = 原;
    错.来源.结束标量 = 错.来源.起始标量;
    if (!核(学习.登记或补充(错).状态 == S::输入不合法, "S1 empty span")) return false;
    错 = 原;
    错.来源.查验依据.clear();
    if (!核(学习.登记或补充(错).状态 == S::输入不合法 && 学习.读取待推进项({}, 1).项组.empty(),
        "S1 missing proof no publication")) return false;
    const auto 首 = 学习.登记或补充(原);
    const auto 重 = 学习.登记或补充(原);
    const auto 旧页 = 学习.读取待推进项({}, 1);
    if (!核(首.状态 == S::已建立 && 首.来源序号 == 1 && 首.记录.号 && 重.状态 == S::已复用
        && 重.记录 == 首.记录 && 重.修订 == 首.修订 && 旧页.项组.size() == 1, "S1 exact repeat")) return false;
    auto 次 = 原;
    次.来源 = 另;
    const auto 补 = 学习.登记或补充(次);
    const auto 读 = 学习.读取(首.记录);
    const auto 页 = 学习.读取待推进项({}, 1);
    const auto 续 = 学习.读取待推进项(页.续读, 1);
    if (!核(补.状态 == S::已补充 && 补.记录 == 首.记录 && 补.来源序号 == 2
        && 读.状态 == S::已读取 && 读.记录 && 读.记录->来源组.size() == 2
        && 读.记录->来源组[0].来源 == 原.来源 && 读.记录->来源组[1].来源 == 另
        && 页.还有 && 页.项组.size() == 1 && 页.项组.front().来源序号 == 1
        && !续.还有 && 续.项组.size() == 1 && 续.项组.front().来源序号 == 2
        && 学习.读取待推进项(旧页.续读, 1).状态 == S::前提已变化, "S1 sources and cursor")) return false;
    const 新学习变更 归档{首.记录, 1, 补.修订, 0, O::归档, 页.项组.front().步骤};
    if (!核(学习.核对并更新(归档).状态 == S::已更新, "S1 archive")) return false;
    const auto 档 = 学习.读取(首.记录);
    const auto 再 = 学习.登记或补充(原);
    const auto 新 = 学习.读取(首.记录);
    if (!核(档.记录 && 档.记录->来源组.at(0).进度 == P::已归档 && 再.记录 == 首.记录
        && 再.状态 == S::已补充 && 新.记录 && 新.记录->来源组.at(0).进度 == P::未决
        && 新.记录->来源组.at(0).步骤 == 归档.步骤 + 1 && 新.记录->来源组.size() == 2
        && 学习.核对并更新(归档).状态 == S::前提已变化, "S1 reactivate and reject stale step")) return false;
    新学习变更 领{首.记录, 1, 再.修订, 1, O::认领, 归档.步骤 + 1};
    const auto 初领 = 学习.核对并更新(领);
    新学习变更 退 = 领;
    退.预期修订 = 初领.修订;
    退.操作 = O::明确拒收;
    const auto 退回 = 学习.核对并更新(退);
    if (!核(初领.状态 == S::已更新 && 退回.状态 == S::已更新
        && 学习.核对并更新(退).状态 == S::已复用, "S1 reject once")) return false;
    领.预期修订 = 退回.修订;
    ++领.交接号;
    const auto 认 = 学习.核对并更新(领);
    std::stop_source 停;
    停.request_stop();
    if (!核(认.状态 == S::已更新 && 学习.核对并更新(领).状态 == S::已复用
        && 学习.核对并更新(退).状态 == S::前提已变化
        && 学习.重建待推进项(停.get_token()).状态 == S::已停止
        && 学习.重建待推进项({}).状态 == S::已更新, "S1 claim stale-reply and rebuild")) return false;
    const auto 留 = 学习.读取待推进项({}, 3);
    const auto 独读 = 学习.读取(首.记录);
    if (!核(留.状态 == S::已读取 && 留.项组.size() == 1 && 留.项组.front().来源序号 == 2
        && 独读.记录 && 独读.记录->来源组.at(0).进度 == P::已认领
        && !有效(独读.记录->来源组.at(0).任务), "S1 in-flight not reissued")) return false;
    学习.停止接单();
    if (!核(学习.登记或补充(次).状态 == S::已停止 && 学习.读取待推进项({}, 1).状态 == S::已停止
        && 学习.读取(首.记录).状态 == S::已读取, "S1 stopped intake still readable")) return false;
    请求 = {首.记录, 1, 认.修订, 领.步骤, 领.交接号};
    return true;
}

bool 核学习任务(新_任务类& 任务, 稳定编码 D, 稳定编码 普通D) {
    using R = 新任务操作状态;
    const auto 空 = 任务.读取学习任务(D);
    const auto 拒 = 任务.建立或取得学习任务(普通D);
    const auto 初 = 任务.查询全部任务();
    if (!核(空.状态 == R::任务不存在 && !空.任务节点 && !空.任务虚拟存在节点
        && 拒.状态 == R::结构不一致 && !拒.任务节点 && !拒.任务虚拟存在节点
        && 初.状态 == R::已找到 && 初.任务节点组.empty(),
        "S4 read-only absent and ordinary D rejected", unsigned(拒.状态))) return false;
    新任务建立结果 甲, 乙;
    {
        std::barrier<> 起跑{2};
        std::jthread 并发([&] {
            起跑.arrive_and_wait();
            甲 = 任务.建立或取得学习任务(D);
        });
        起跑.arrive_and_wait();
        乙 = 任务.建立或取得学习任务(D);
    }
    std::printf("S4 publication states %u %u D=%llu T=%llu,%llu Vt=%llu,%llu\n",
        unsigned(甲.状态), unsigned(乙.状态), D.值, 甲.任务节点.value_or(稳定编码{}).值,
        乙.任务节点.value_or(稳定编码{}).值, 甲.任务虚拟存在节点.value_or(稳定编码{}).值,
        乙.任务虚拟存在节点.value_or(稳定编码{}).值);
    if (乙.状态 == R::已建立) std::swap(甲, 乙);
    const auto 同号 = [&](const 新任务建立结果& r) {
        return r.任务节点 == 甲.任务节点 && r.任务虚拟存在节点 == 甲.任务虚拟存在节点;
    };
    if (!核(甲.状态 == R::已建立 && 甲.任务节点 && 有效(*甲.任务节点)
        && 甲.任务虚拟存在节点 && 有效(*甲.任务虚拟存在节点)
        && 乙.状态 == R::已复用 && 同号(乙), "S4 concurrent T created and reused", unsigned(乙.状态))) return false;
    const auto T = *甲.任务节点;
    const auto 再 = 任务.建立或取得学习任务(D);
    const auto 读 = 任务.读取学习任务(D);
    const auto 信息 = 任务.获取任务(T);
    std::vector<基础联合节点快照> 保护;
    const auto 属 = 任务.读取任务所属需求保护(T, 保护);
    const auto 直 = 任务.读取任务所属需求(T);
    const auto 全 = 任务.查询全部任务();
    std::printf("S4 repeat=%u read=%u T->D=%llu protected=%zu registered=%zu\n",
        unsigned(再.状态), unsigned(读.状态), 属.需求节点.value_or(稳定编码{}).值,
        保护.size(), 全.任务节点组.size());
    if (!核(再.状态 == R::已复用 && 同号(再) && 读.状态 == R::已找到 && 同号(读)
        && 信息 && 信息->节点 == T && 信息->需求节点 == D && !信息->表达需求节点
        && 信息->当前状态 == 新任务状态::已建立 && 信息->任务虚拟存在节点 == 甲.任务虚拟存在节点
        && 属.状态 == 特征任务成员读取状态::已读取 && 属.需求节点 == D && !保护.empty()
        && 直.状态 == 特征任务成员读取状态::已读取 && 直.需求节点 == D
        && 全.状态 == R::已找到 && 全.任务节点组 == std::vector<稳定编码>{T},
        "S4 same T Vt, D to T to D and unique registration", unsigned(属.状态))) return false;
    const auto 单 = 任务.读取任务调度材料(T);
    const auto 总 = 任务.读取任务调度材料();
    const auto 查找 = 任务.查询可查找方法任务();
    return 核(单.状态 == 新任务调度读取状态::已读取 && 单.项组.empty()
        && 总.状态 == 新任务调度读取状态::已读取 && 总.项组.empty()
        && 查找.状态 == R::已找到 && 查找.任务节点组.empty(),
        "S4 unactivated T excluded from ordinary scheduling and lookup", unsigned(总.状态));
}

bool 核管理承接(新_任务类& 任务, 稳定编码 D) {
    using A = 新任务承接接收状态;
    using B = 新任务管理操作状态;
    using R = 新任务操作状态;
    std::atomic<unsigned> 提示数{0};
    if (!核(任务.绑定关联检查通知(&提示数, [&] { ++提示数; }), "S5 observe ordinary association")) return false;
    struct 通知范围 final {
        新_任务类& 服务;
        const void* 所有者;
        ~通知范围() { 服务.解除关联检查通知(所有者); }
    } 范围{任务, &提示数};
    新_任务管理线程类 管理(任务);
    新任务承接消息 消息{1, D, 新任务承接依据::自我独立学习需求};
    const auto 未启 = 管理.提交独立学习需求(消息);
    if (!核(未启.状态 == A::尚未启动 && !未启.处理结果.valid(),
        "S5 before start", unsigned(未启.状态))) return false;
    const auto 启 = 管理.启动({4, 10, 1000}, 5000);
    if (!核(启.状态 == B::已完成, "S5 manager started", unsigned(启.状态))) return false;
    auto 混 = 消息;
    混.来源状态节点 = D;
    auto 错 = 消息;
    错.依据 = 新任务承接依据::自我词条学习子需求;
    const auto 拒收 = [](const 新任务承接接收结果& r) {
        return r.状态 == A::入口拒绝 && !r.处理结果.valid();
    };
    if (!核(拒收(管理.提交消息(消息)) && 拒收(管理.提交词条学习子需求(消息))
        && 拒收(管理.提交独立学习需求(错)) && 拒收(管理.提交独立学习需求(混))
        && 任务.读取学习任务(D).状态 == R::任务不存在, "S5 wrong routes rejected and no T")) return false;
    稳定编码 T{}, Vt{};
    const auto 验回执 = [&](R 期望) {
        const auto 收 = 管理.提交独立学习需求(消息);
        if (!核(收.状态 == A::已接收 && 收.处理结果.valid()
            && 收.处理结果.wait_for(std::chrono::seconds(5)) == std::future_status::ready,
            "S5 mailbox reply ready", unsigned(收.状态))) return false;
        const auto& 回 = 收.处理结果.get();
        if (!核(回.原消息 == 消息 && 回.状态 == 新任务承接处理状态::已承接 && 回.承接
            && 回.承接->状态 == 新任务治理承接状态::已读回 && 回.承接->需求节点 == D
            && 回.承接->建立结果 && 回.承接->任务 && 回.承接->虚拟存在,
            "S5 correlated reply", unsigned(回.状态))) return false;
        const auto& 建 = *回.承接->建立结果;
        const auto& 项 = *回.承接->任务;
        const auto& 虚 = *回.承接->虚拟存在;
        std::printf("S5 message=%llu D=%llu T=%llu Vt=%llu creation=%u\n",
            消息.消息编号, D.值, 项.节点.值, 虚.节点.值, unsigned(建.状态));
        if (期望 == R::已建立) { T = 项.节点; Vt = 虚.节点; }
        return 核(建.状态 == 期望 && 有效(T) && 有效(Vt) && 建.任务节点 == T && 建.任务虚拟存在节点 == Vt
            && 项.节点 == T && 项.需求节点 == D && !项.表达需求节点 && 项.任务虚拟存在节点 == Vt
            && 虚.节点 == Vt && 虚.任务节点 == T && 虚.当前状态 == 新任务状态::已建立
            && 项.当前状态 == 虚.当前状态, "S5 T and Vt", unsigned(建.状态));
    };
    if (!验回执(R::已建立)) return false;
    ++消息.消息编号;
    if (!验回执(R::已复用)) return false;
    const auto 停 = 管理.请求停止();
    const auto 等 = 管理.等待停止(5000);
    const auto 终 = 管理.读取快照();
    ++消息.消息编号;
    const auto 后 = 管理.提交独立学习需求(消息);
    if (!核(停.状态 == B::已完成 && 等.状态 == B::已完成 && 终.线程已完成
        && 终.生命周期 == 新任务管理生命周期::已停止 && !终.活动消息数
        && 后.状态 == A::已停止接收 && !后.处理结果.valid(),
        "S5 stopped, joined and closed", unsigned(等.状态))) return false;
    if (!核(提示数.load() == 0, "S5 no ordinary association notification", 提示数.load())) return false;
    const auto 读 = 任务.读取学习任务(D);
    const auto 属 = 任务.读取任务所属需求(T);
    const auto 全 = 任务.查询全部任务();
    const auto 项 = 任务.获取任务(T);
    return 核(读.状态 == R::已找到 && 读.任务节点 == T && 读.任务虚拟存在节点 == Vt
        && 属.状态 == 特征任务成员读取状态::已读取 && 属.需求节点 == D
        && 全.状态 == R::已找到 && 全.任务节点组 == std::vector<稳定编码>{T}
        && 项 && 项->当前状态 == 新任务状态::已建立 && !项->最近执行实例节点,
        "S5 independent D to T to D, unique and inactive", unsigned(读.状态));
}

bool 核建读(新_学习类& 学习, const 新学习读据服务& 据, 新_任务类& 任务, 新_需求类& 需求,
    新学习出生请求 请求, 稳定编码 E, 稳定编码 W, 稳定编码 普通D, const 新需求目标定义& 子目标,
    bool 管理承接) {
    auto 错 = 请求;
    错.目标.取值位置 = 特征取值位置::当前值;
    const auto 位置 = 学习.建立或取得正式学习需求(据, 错);
    错 = 请求;
    // 上一步明确拒收后以递增交接号重领，仅替换为该次真实旧号。
    if (!核(请求.交接号 > 1, "S2 previous handoff exists")) return false;
    --错.交接号;
    const auto 过时 = 学习.建立或取得正式学习需求(据, 错);
    if (!核(位置.状态 == S::输入不合法 && !位置.信息 && 过时.状态 == S::前提已变化 && !过时.信息,
        "S2 wrong target and stale handoff", unsigned(位置.状态))) return false;
    新正式学习结果 甲{}, 乙{};
    {
        std::barrier<> 起跑{2};
        std::jthread 并发([&] {
            起跑.arrive_and_wait();
            甲 = 学习.建立或取得正式学习需求(据, 请求);
        });
        起跑.arrive_and_wait();
        乙 = 学习.建立或取得正式学习需求(据, 请求);
    }
    std::printf("S2 publication states %u %u D=%llu,%llu\n", unsigned(甲.状态), unsigned(乙.状态),
        甲.信息 ? 甲.信息->需求.值 : 0ULL, 乙.信息 ? 乙.信息->需求.值 : 0ULL);
    if (乙.状态 == S::已建立) std::swap(甲, 乙);
    const bool 并发同号 = 核(甲.状态 == S::已建立 && 甲.信息 && 有效(甲.信息->需求)
        && 乙.状态 == S::已复用 && 乙.信息 && 甲.信息->需求 == 乙.信息->需求
        && 乙.信息->记录 == 请求.记录 && 乙.信息->目标 == 请求.目标 && !乙.保护.empty(),
        "S2 concurrent D created and reused", unsigned(乙.状态));
    if (!甲.信息 || !有效(甲.信息->需求)) return false;
    const auto D = 甲.信息->需求;
    const auto 读 = 学习.读取正式学习需求(据, D);
    if (!核(读.状态 == S::已读取 && 读.信息 && 读.信息->需求 == D && 读.信息->自我 == E
        && 读.信息->词条 == W && 读.信息->记录 == 请求.记录 && 读.信息->目标 == 请求.目标
        && !读.信息->子项 && 读.信息->活动 && 读.信息->权重 == 1 && !读.保护.empty(),
        "S2 independent D", unsigned(读.状态))) return false;
    const auto 队 = std::ranges::find_if(读.保护, [&](const auto& n) {
        return n.结构.节点.编码 == 请求.记录.队列;
    });
    if (!核(队 != 读.保护.end() && 队->出向外部关系组.size() == 1
        && 队->出向外部关系组.front().源节点 == 请求.记录.队列
        && 队->出向外部关系组.front().目标节点 == D, "S2 one Q to D edge")) return false;
    const auto 再 = 学习.建立或取得正式学习需求(据, 请求);
    if (!核(再.状态 == S::已复用 && 再.信息 && 再.信息->需求 == D, "S2 same D")) return false;
    const auto 迟到 = 学习.建立或取得正式学习需求(据, 错);
    if (!核(迟到.状态 == S::前提已变化 && !迟到.信息, "S2 stale handoff cannot reuse D",
        unsigned(迟到.状态)) || !并发同号) return false;
    // 无真实父任务、筹办工作号，只能核拒绝，不借普通任务替代。
    auto 子 = 请求;
    子.目标 = 子目标;
    子.子项.emplace();
    子.子项->父需求 = D;
    子.子项->种类 = 新词典学习缺口种类::参数特征未形成;
    const auto 缺父 = 学习.建立或取得正式学习需求(据, 子);
    const auto 父复读 = 学习.读取正式学习需求(据, D);
    if (!核(缺父.状态 == S::输入不合法 && !缺父.信息 && 父复读.信息
        && std::ranges::any_of(父复读.保护, [&](const auto& n) {
            return n.结构.节点.编码 == D && n.出向外部关系组.empty();
        }), "S2 dictionary missing parent task and work", unsigned(缺父.状态))) return false;
    const auto 源 = 读取任务来源需求身份(&学习, 据.存在, 需求, D);
    const auto 错源 = 读取任务来源需求身份(&学习, 据.存在, 需求, 请求.记录.队列);
    if (!核(源.状态 == 特征概念规则状态::已完成 && 源.身份 && 源.身份->需求节点 == D
        && 源.身份->主体存在节点 == E && !源.身份->被认知 && !源.身份保护.empty()
        && 错源.状态 == 特征概念规则状态::内部不一致 && !错源.身份
        && !学习.读取学习来源身份(据.存在, 普通D), "S3 D identity and Q rejection", unsigned(错源.状态))) return false;
    const auto 拒 = 任务.建立或取得任务(D);
    if (!核(!拒.任务节点 && 拒.状态 == 新任务操作状态::需求不存在, "S3 ordinary builder rejects learning D",
        unsigned(拒.状态))) return false;
    if (管理承接) return 核管理承接(任务, D);
    if (!核学习任务(任务, D, 普通D)) return false;
    const auto 真 = 任务.建立或取得任务(普通D);
    if (!核(真.任务节点.has_value(), "S3 ordinary T", unsigned(真.状态))) return false;
    std::vector<基础联合节点快照> 保护, 无关;
    const auto 属 = 任务.读取任务所属需求保护(*真.任务节点, 保护);
    const auto 无保护 = 任务.读取任务所属需求(*真.任务节点);
    const auto 非任务 = 任务.读取任务所属需求保护(D, 无关);
    const auto 学 = 任务.读取学习任务(D);
    const auto 全 = 任务.查询全部任务();
    if (!核(学.状态 == 新任务操作状态::已找到 && 学.任务节点 && 学.任务节点 != 真.任务节点
        && 全.状态 == 新任务操作状态::已找到 && 全.任务节点组.size() == 2
        && std::ranges::count(全.任务节点组, *真.任务节点) == 1
        && std::ranges::count(全.任务节点组, *学.任务节点) == 1,
        "S4 ordinary and learning tasks coexist", unsigned(全.状态))) return false;
    std::printf("record=%llu learning-D=%llu proof=%zu ordinary-T=%llu ordinary-D=%llu\n",
        请求.记录.号, D.值, 源.身份保护.size(), 真.任务节点->值, 普通D.值);
    return 核(属.状态 == 特征任务成员读取状态::已读取 && 属.需求节点 == 普通D && !保护.empty()
        && 无保护.状态 == 特征任务成员读取状态::已读取 && 无保护.需求节点 == 普通D
        && 任务.读取任务所属需求(请求.记录.队列).状态 == 特征任务成员读取状态::结构不一致
        && 非任务.状态 == 特征任务成员读取状态::结构不一致 && !非任务.需求节点,
        "S3 ordinary T to D and non-task rejection", unsigned(属.状态));
}

// 只向学习所有者提供已经核过的同词异消息来源。自我和管理双方走正式邮箱。
bool 核自我交接(新_学习类& 学习, const 新学习读据服务& 据, 新_任务类& 任务,
    新_自我线程类& 自我, 新_任务管理线程类& 管理, 新学习提交 原, const 新学习来源& 另, const 新学习提交& 末项) {
    using namespace std::chrono;
    using R = 新任务操作状态;
    using B = 新任务管理操作状态;
    using H = 新自我消息处理状态;
    auto 错 = 原;
    错.队列 = 原.自我;
    const auto 错队 = 学习.登记或补充(错);
    错 = 原;
    错.来源.查验依据.clear();
    if (!核(错队.状态 == S::输入不合法 && 学习.登记或补充(错).状态 == S::输入不合法
        && 学习.读取待推进项({}, 1).项组.empty(), "S6 wrong queue and missing proof")) return false;
    const auto 首 = 学习.登记或补充(原);
    const auto id = 首.记录;
    if (!核(首.状态 == S::已建立 && id.号 && 首.来源序号 == 1
        && 自我.绑定任务管理(管理).成功() && 自我.配置消息处理({16, 10}).成功()
        && 自我.绑定独立学习交接(学习), "S6 registered before binding")) return false;
    const auto 重 = 学习.登记或补充(原);
    const auto 前 = 学习.读取(id);
    if (!核(重.状态 == S::已复用 && 重.记录 == id && 重.修订 == 首.修订
        && 前.记录 && 前.记录->来源组.size() == 1 && 前.记录->来源组[0].进度 == P::未决
        && 学习.按记录读取直属学习需求(据, id).状态 == S::未找到,
        "S6 repeat while inbox closed, no D")) return false;
    const auto 启管 = 管理.启动({16, 10, 1000}, 5000);
    if (!核(启管.状态 == B::已完成, "S6 manager started", unsigned(启管.状态))) return false;
    const auto 启自 = 自我.启动(5000);
    if (!核(启自.成功(), "S6 self started", unsigned(启自.状态))) return false;
    const auto 截止 = steady_clock::now() + seconds(25);
    std::size_t 历史序 = 0;
    稳定编码 D{}, T{}, Vt{};
    auto 等归档 = [&](std::size_t 数, H 预期) {
        std::uint64_t 旧修订 = 0;
        while (steady_clock::now() < 截止) {
            const auto 读 = 学习.读取(id);
            if (读.状态 != S::已读取 || !读.记录 || 读.记录->来源组.size() != 数) return false;
            const auto& r = *读.记录;
            const auto& p = r.来源组.back();
            if (r.修订 != 旧修订) {
                std::printf("S6 R=%llu rev=%llu M=%llu step=%llu claim=%llu progress=%u D=%llu T=%llu\n",
                    id.号, r.修订, p.来源.原消息.值, p.步骤, p.交接号, unsigned(p.进度), p.需求.值, p.任务.值);
                std::fflush(stdout);
                旧修订 = r.修订;
            }
            while (auto 历史 = 自我.读取历史消息(历史序)) {
                ++历史序;
                const auto& m = 历史->原消息;
                if (m.学习记录 != id) continue;
                std::printf("S6 envelope=%llu state=%u expected=%u\n",
                    m.消息编号, unsigned(历史->状态), unsigned(预期));
                if (!m.消息编号 || m.类型 != 新自我消息类型::学习需求待处理 || 历史->状态 != 预期)
                    return false;
                const auto 终 = 学习.读取(id);
                if (!终.记录 || 终.记录->来源组.size() != 数) return false;
                for (std::size_t i = 0; i < 数; ++i) {
                    const auto& 项 = 终.记录->来源组[i];
                    if (项.来源 != (i ? 另 : 原.来源) || 项.进度 != P::已承接
                        || !项.交接号 || 项.步骤 != 项.交接步骤 || !有效(项.需求) || !有效(项.任务))
                        return false;
                    if (!i && !有效(D)) { D = 项.需求; T = 项.任务; }
                    if (项.需求 != D || 项.任务 != T) return false;
                }
                return true;
            }
            std::this_thread::sleep_for(milliseconds(2));
        }
        const auto 快照 = 自我.读取快照();
        std::printf("S6 timeout activity=%llu history=%zu finished=%u\n",
            快照.活动消息数, 历史序, unsigned(快照.线程已完成));
        return false;
    };
    const auto 核关联 = [&] {
        const auto 属 = 学习.按记录读取直属学习需求(据, id);
        const auto 需 = 学习.读取正式学习需求(据, D);
        const auto 关 = 任务.读取学习任务(D);
        const auto 项 = 任务.获取任务(T);
        const auto 虚 = 任务.获取任务虚拟存在(T);
        std::vector<基础联合节点快照> 保护;
        const auto 反 = 任务.读取任务所属需求保护(T, 保护);
        if (虚 && !有效(Vt)) Vt = 虚->节点;
        std::printf("S6 independent D=%llu T=%llu Vt=%llu byR=%u byD=%u byT=%u reverse=%u\n",
            D.值, T.值, Vt.值, unsigned(属.状态), unsigned(需.状态), unsigned(关.状态), unsigned(反.状态));
        return 属.状态 == S::已读取 && 属.信息 && 属.信息->需求 == D && !属.保护.empty()
            && 需.状态 == S::已读取 && 需.信息 && !需.保护.empty() && 需.信息->记录 == id
            && 需.信息->需求 == D && 需.信息->词条 == 原.所求.对象 && 需.信息->自我 == 原.自我
            && 需.信息->活动 && !需.信息->子项 && 关.状态 == R::已找到 && 关.任务节点 == T
            && 关.任务虚拟存在节点 == Vt && 有效(Vt) && 项 && 项->需求节点 == D
            && 项->任务虚拟存在节点 == Vt && 项->当前状态 == 新任务状态::已建立 && !项->最近执行实例节点
            && 虚 && 虚->节点 == Vt && 虚->任务节点 == T && 虚->当前状态 == 项->当前状态
            && 反.状态 == 特征任务成员读取状态::已读取 && 反.需求节点 == D && !保护.empty();
    };
    const bool 完成 = [&] {
        if (!核(等归档(1, H::任务已承接) && 核关联(), "S6 pre-bind source accepted and inactive")) return false;
        auto 次 = 原;
        次.来源 = 另;
        学习.停止接单();
        const auto 停 = 学习.登记或补充(次);
        const auto 未变 = 学习.读取(id);
        if (!核(停.状态 == S::已停止 && 未变.记录 && 未变.记录->来源组.size() == 1
            && 学习.恢复接单(据.存在, 原.自我) == S::已更新
            && 学习.读取自我学习队列(据.存在, 原.自我).实例号 == 原.实例号,
            "S6 stopped intake and resumed same instance")) return false;
        const auto 增 = 学习.登记或补充(次);
        if (!核(增.状态 == S::已补充 && 增.记录 == id && 增.来源序号 == 2
            && 等归档(2, H::任务已承接) && 核关联(), "S6 second source same D T Vt")) return false;
        const auto 旧 = 学习.读取(id);
        const auto 再 = 学习.登记或补充(次);
        if (!核(旧.记录 && 再.状态 == S::已复用 && 再.记录 == id && 再.修订 == 旧.记录->修订
            && 等归档(2, H::已复核), "S6 repeated notice reviewed")) return false;
        const auto 后 = 学习.读取(id);
        return 核(后.记录 && 后.记录->修订 == 再.修订 && 核关联()
            && !自我.核收停止前学习交接(管理), "S6 unchanged record, early drain refused");
    }();
    // 第二个已核词条提供真实在途请求。只读正式关联，观察到 T 就请求停机，
    // 不暂停线程、不拦截回执，也不把“已经全部处理”判为退出核收命中。
    新学习登记结果 末{};
    稳定编码 末D{}, 末T{}, 末V{};
    const auto 等关联 = [&] {
        末 = 学习.登记或补充(末项);
        if (末.状态 != S::已建立 || 末.记录 == id) return false;
        while (steady_clock::now() < 截止) {
            std::this_thread::sleep_for(milliseconds(2));
            if (!有效(末D)) {
                const auto 读 = 学习.按记录读取直属学习需求(据, 末.记录);
                if (读.状态 == S::未找到 || 读.状态 == S::前提已变化) continue;
                if (读.状态 != S::已读取 || !读.信息 || 读.信息->词条 != 末项.所求.对象) return false;
                末D = 读.信息->需求;
            }
            const auto 关 = 任务.读取学习任务(末D);
            if (关.状态 == R::任务不存在 || 关.状态 == R::预期已变化) continue;
            if (关.状态 != R::已找到 || !关.任务节点 || !关.任务虚拟存在节点) return false;
            末T = *关.任务节点;
            末V = *关.任务虚拟存在节点;
            return 末D != D && 末T != T && 末V != Vt;
        }
        return false;
    };
    const bool 见关联 = 完成 && 等关联();
    学习.停止接单();
    (void)学习.绑定学习提醒({});
    (void)自我.请求停止();
    (void)管理.请求停止();
    const auto 自停 = 自我.等待停止(5000);
    const auto 管停 = 管理.等待停止(5000);
    std::printf("S6 joins self=%u manager=%u\n", unsigned(自停.状态), unsigned(管停.状态));
    const auto 收前 = 学习.读取(末.记录);
    const bool 已加入 = 自停.成功() && 自停.生命周期 == 新自我线程生命周期::已停止
        && 管停.状态 == B::已完成 && 管停.生命周期 == 新任务管理生命周期::已停止;
    const bool 收齐 = 已加入 && 自我.核收停止前学习交接(管理);
    const auto 收后 = 学习.读取(末.记录);
    const bool 再收 = 收齐 && 自我.核收停止前学习交接(管理);
    const auto 收终 = 学习.读取(末.记录);
    if (!核(再收, "S6 joined and repeated drain") || !完成 || !核(见关联, "S6 distinct source T observed")
        || !收前.记录 || !收后.记录 || !收终.记录 || 收前.记录->来源组.size() != 1
        || 收后.记录->来源组.size() != 1 || 收终.记录->来源组.size() != 1) return false;
    const auto& 前项 = 收前.记录->来源组.front();
    const auto& 后项 = 收后.记录->来源组.front();
    const auto& 终项 = 收终.记录->来源组.front();
    auto 终态 = H::内部错误;
    while (auto 历史 = 自我.读取历史消息(历史序++)) {
        if (历史->原消息.学习记录 != 末.记录) continue;
        终态 = 历史->状态;
        std::printf("S6 stop envelope=%llu state=%u\n", 历史->原消息.消息编号, unsigned(终态));
    }
    const bool 命中 = 前项.进度 == P::已认领 && 终态 == H::已交接未收回;
    std::printf("S6 stop R=%llu M=%llu claim=%llu progress=%u/%u/%u rev=%llu/%llu/%llu D=%llu T=%llu Vt=%llu drain_hit=%u\n",
        末.记录.号, 末项.来源.原消息.值, 前项.交接号, unsigned(前项.进度), unsigned(后项.进度), unsigned(终项.进度),
        收前.记录->修订, 收后.记录->修订, 收终.记录->修订, 末D.值, 末T.值, 末V.值, unsigned(命中));
    const auto 末需 = 学习.读取正式学习需求(据, 末D);
    const auto 末关 = 任务.读取学习任务(末D);
    const auto 项 = 任务.获取任务(末T);
    return 核((命中 || 前项.进度 == P::已承接) && 前项.交接号 && 前项.交接号 == 后项.交接号
        && 后项.进度 == P::已承接 && 后项.需求 == 末D && 后项.任务 == 末T && 后项.来源 == 末项.来源
        && 收终.记录->修订 == 收后.记录->修订 && 终项.进度 == P::已承接 && 终项.交接号 == 后项.交接号
        && 终项.需求 == 末D && 终项.任务 == 末T && 末需.状态 == S::已读取 && 末需.信息
        && 末需.信息->记录 == 末.记录 && 末需.信息->词条 == 末项.所求.对象
        && 末关.状态 == R::已找到 && 末关.任务节点 == 末T && 末关.任务虚拟存在节点 == 末V
        && 项 && 项->当前状态 == 新任务状态::已建立 && !项->最近执行实例节点 && 核关联(),
        "S6 final independent read");
}

// S7A 只借用正式线程建立承接事实。停止加入后固定现场，供料与资格读取分开。
bool 核学习资格(新_学习类& 学习, const 新学习读据服务& 据, 新_任务类& 任务,
    新_自我线程类& 自我, 新_任务管理线程类& 管理, 概念_名称关系类& 名称,
    稳定编码 C, 新学习提交 原, const 新学习来源& 另, const 新学习提交& 乙) {
    using namespace std::chrono;
    using B = 新任务管理操作状态;
    using A = 基础节点组追加状态;
    using R = 新学习激活读取状态;
    using J = 新学习激活判断;
    const auto 首 = 学习.登记或补充(原);
    if (!核(首.状态 == S::已建立 && 自我.绑定任务管理(管理).成功()
        && 自我.配置消息处理({16, 10}).成功() && 自我.绑定独立学习交接(学习)
        && 管理.启动({16, 10, 1000}, 5000).状态 == B::已完成, "S7A bind and manager")) return false;
    const auto 启 = 自我.启动(5000);
    const auto 截止 = steady_clock::now() + seconds(25);
    const auto 等 = [&](新学习记录标识 id, std::size_t 数) -> std::optional<新学习来源进度> {
        while (steady_clock::now() < 截止) {
            const auto r = 学习.读取(id);
            if (r.状态 != S::已读取 || !r.记录 || r.记录->来源组.size() != 数) return {};
            const auto& p = r.记录->来源组.back();
            if (p.进度 == P::已承接) return p;
            std::this_thread::sleep_for(milliseconds(2));
        }
        return {};
    };
    新学习登记结果 末{};
    const bool 完成 = 启.成功() && [&] {
        const auto 初 = 等(首.记录, 1);
        const auto 重 = 学习.登记或补充(原);
        if (!核(初 && 重.状态 == S::已复用 && 重.记录 == 首.记录 && 重.来源序号 == 1,
            "S7A same message reused", unsigned(重.状态))) return false;
        auto 次 = 原;
        次.来源 = 另;
        const auto 增 = 学习.登记或补充(次);
        if (增.状态 != S::已补充 || 增.记录 != 首.记录 || 增.来源序号 != 2) return false;
        const auto 二 = 等(首.记录, 2);
        if (!核(二 && 二->需求 == 初->需求 && 二->任务 == 初->任务, "S7A second message same D T")) return false;
        末 = 学习.登记或补充(乙);
        return 核(末.状态 == S::已建立 && 末.记录 != 首.记录 && 等(末.记录, 1), "S7A independent W");
    }();
    const auto 普 = 管理.读取快照();
    学习.停止接单();
    (void)学习.绑定学习提醒({});
    (void)自我.请求停止();
    (void)管理.请求停止();
    const auto 自停 = 自我.等待停止(5000);
    const auto 管停 = 管理.等待停止(5000);
    if (!核(自停.成功() && 自停.生命周期 == 新自我线程生命周期::已停止
        && 管停.状态 == B::已完成 && 管停.生命周期 == 新任务管理生命周期::已停止
        && 自我.核收停止前学习交接(管理), "S7A joined and drained") || !完成) return false;
    if (!核(普.服务值结算需求 && 普.服务值结算任务, "S7A ordinary pair")) return false;
    const auto 普D = *普.服务值结算需求, 普T = *普.服务值结算任务;
    const auto 队 = 学习.读取自我学习队列(据.存在, 原.自我);
    const auto 甲记 = 学习.读取(首.记录), 乙记 = 学习.读取(末.记录);
    if (!核(队.状态 == S::已读取 && 队.实例号 == 原.实例号 && 队.队列 == 原.队列
        && 甲记.记录 && 甲记.记录->来源组.size() == 2 && 乙记.记录 && 乙记.记录->来源组.size() == 1
        && 甲记.记录->来源组[0].来源 == 原.来源 && 甲记.记录->来源组[1].来源 == 另
        && 乙记.记录->来源组[0].来源 == 乙.来源, "S7A independent records")) return false;
    const auto& 甲源 = 甲记.记录->来源组[0];
    const auto& 乙源 = 乙记.记录->来源组[0];
    const auto D = 甲源.需求, T = 甲源.任务, D2 = 乙源.需求, T2 = 乙源.任务;
    const auto 普项 = 任务.获取任务(普T);
    const auto 普虚 = 任务.获取任务虚拟存在(普T);
    const auto 普单 = 任务.读取任务调度材料(普T);
    std::printf("S7A ordinary D=%llu T=%llu single=%u count=%zu\n", 普D.值, 普T.值,
        unsigned(普单.状态), 普单.项组.size());
    if (!核(D != D2 && T != T2 && 普项 && 普项->需求节点 == 普D && 普虚
        && 任务.读取任务所属需求(普T).需求节点 == 普D, "S7A ordinary source")) return false;

    const auto 核未改 = [&](const 新学习记录& 基, const 新正式学习结果& d,
        const std::optional<新任务信息>& t, const std::optional<新任务虚拟存在信息>& v) {
        const auto& p = 基.来源组.front();
        const auto r = 学习.读取(基.标识);
        const auto 后 = 学习.读取正式学习需求(据, p.需求);
        if (!r.记录 || r.记录->修订 != 基.修订 || r.记录->所求 != 基.所求
            || r.记录->来源组.size() != 基.来源组.size() || !t || !v || !d.信息 || !后.信息
            || 后.状态 != S::已读取 || 后.信息->记录 != 基.标识 || 后.信息->需求 != p.需求
            || 后.信息->目标 != d.信息->目标 || 后.信息->权重 != d.信息->权重 || !后.信息->活动
            || t->当前状态 != 新任务状态::已建立 || t->需求节点 != p.需求 || t->完成结算节点
            || t->最近执行实例节点 || 任务.获取任务(p.任务) != t || 任务.获取任务虚拟存在(p.任务) != v
            || 全局基础数据集.核验联合节点预期(d.保护) != A::已完成) return false;
        for (std::size_t i = 0; i < 基.来源组.size(); ++i) {
            const auto& a = 基.来源组[i];
            const auto& b = r.记录->来源组[i];
            if (b.进度 != P::已承接 || b.来源 != a.来源 || b.步骤 != a.步骤 || b.交接号 != a.交接号
                || b.需求 != p.需求 || b.任务 != p.任务) return false;
        }
        const auto 单 = 任务.读取任务调度材料(p.任务);
        const auto 全 = 任务.读取任务调度材料();
        const auto 查 = 任务.查询可查找方法任务();
        return 单.状态 == 新任务调度读取状态::已读取 && 单.项组.empty()
            && 全.状态 == 新任务调度读取状态::已读取 && std::ranges::none_of(全.项组,
                [&](const auto& x) { return x.定位.任务节点 == p.任务; })
            && 查.状态 == 新任务操作状态::已找到 && std::ranges::find(查.任务节点组, p.任务) == 查.任务节点组.end();
    };
    const auto 试读 = [&](稳定编码 d, 稳定编码 t, R 预期, std::stop_token 停,
        std::optional<J> 判 = {}, std::optional<稳定编码> 关系 = {}) -> 新学习激活读取结果 {
        const auto 甲前 = 学习.读取正式学习需求(据, D), 乙前 = 学习.读取正式学习需求(据, D2);
        const auto 甲T = 任务.获取任务(T), 乙T = 任务.获取任务(T2);
        const auto 甲V = 任务.获取任务虚拟存在(T), 乙V = 任务.获取任务虚拟存在(T2);
        const auto 甲账 = 学习.读取(首.记录), 乙账 = 学习.读取(末.记录);
        auto r = 任务.读取学习激活资格(d, t, 停);
        const auto 后单 = 任务.读取任务调度材料(普T);
        const bool 未改 = 甲账.记录 && 乙账.记录 && 甲账.记录->修订 == 甲记.记录->修订
            && 乙账.记录->修订 == 乙记.记录->修订
            && 核未改(*甲记.记录, 甲前, 甲T, 甲V) && 核未改(*乙记.记录, 乙前, 乙T, 乙V)
            && 任务.获取任务(普T) == 普项 && 任务.获取任务虚拟存在(普T) == 普虚
            && 任务.读取任务所属需求(普T).需求节点 == 普D
            && 后单.状态 == 普单.状态 && 后单.项组.size() == 普单.项组.size()
            && std::ranges::equal(后单.项组, 普单.项组, [](const auto& a, const auto& b) {
                return a.定位 == b.定位 && a.状态 == b.状态 && a.等待原因 == b.等待原因;
            });
        const auto 后T = 任务.获取任务(T);
        std::printf("S7A D=%llu T=%llu expected=%u actual=%u before=%u after=%u unchanged+filtered=%d\n",
            d.值, t.值, unsigned(预期), unsigned(r.状态), 甲T ? unsigned(甲T->当前状态) : 0,
            后T ? unsigned(后T->当前状态) : 0, int(未改));
        if (!核(未改 && r.状态 == 预期 && r.信息.has_value() == 判.has_value(), "S7A read-only", unsigned(r.状态))) return {};
        if (!判) return r;
        const auto& x = *r.信息;
        const auto& 记 = d == D ? *甲记.记录 : *乙记.记录;
        const auto& 前 = d == D ? *甲前.信息 : *乙前.信息;
        const auto& v = d == D ? *甲V : *乙V;
        const auto F = 记.来源组.front().来源.查验依据.at(2);
        const auto 头 = 据.特征.读取特征头保护(F);
        const auto 状 = 据.特征.读取特征完整保护(v.任务状态特征节点);
        const auto 同 = 全局基础数据集.核验联合节点预期(x.保护);
        std::printf("S7A Vt=%llu stateF=%llu W=%llu FT=%llu F=%llu weight=%lld rev=%llu judgment=%u hits=%zu nodes=%zu check=%u\n",
            x.虚拟存在.值, x.状态特征.值, x.需求.词条.值, x.所求.特征类型.值, F.值, x.需求.权重,
            x.记录修订, unsigned(x.判断), x.命中关系与概念.size(), x.保护.size(), unsigned(同));
        if (!核(x.判断 == *判 && x.需求.记录 == 记.标识 && x.需求.自我 == 队.自我 && x.实例号 == 队.实例号
            && x.需求.需求 == d && x.需求.目标 == 前.目标 && x.需求.活动 && !x.需求.子项
            && x.需求.权重 == 前.权重 && x.需求.词条 == 记.所求.对象 && x.所求 == 记.所求
            && x.记录修订 == 记.修订 && x.已承接来源.size() == 记.来源组.size()
            && x.任务 == t && x.虚拟存在 == v.节点 && x.状态特征 == v.任务状态特征节点
            && x.当前状态 == v.当前状态 && 状.信息 && 状.信息->特征.当前值 == 新特征准确值{std::int64_t(v.当前状态)}
            && x.名称特征 == F && 头.信息 && 头.信息->特征类型根 == x.所求.特征类型
            && !x.保护.empty() && 同 == A::已完成
            && (关系 ? x.命中关系与概念.size() == 1 && x.命中关系与概念.front() == std::pair{*关系, C}
                : x.命中关系与概念.empty()), "S7A identity and protection")) return {};
        for (std::size_t i = 0; i < x.已承接来源.size(); ++i) {
            const auto& a = x.已承接来源[i];
            const auto& p = 记.来源组[i];
            std::printf("S7A source=%llu M=%llu step=%llu handoff=%llu\n", a.来源序号, a.来源.原消息.值, a.步骤, a.交接号);
            if (a.来源序号 != i + 1 || a.来源 != p.来源 || a.步骤 != p.步骤 || a.交接号 != p.交接号) return {};
        }
        return r;
    };
    const auto 空 = 试读(D, T, R::已读取, {}, J::首次目标未满足);
    std::stop_source 停;
    停.request_stop();
    if (!空.信息 || !试读(D, T, R::已读取, {}, J::首次目标未满足).信息
        || 试读({}, T, R::输入不合法, {}).状态 != R::输入不合法
        || 试读(D, T2, R::关联不符, {}).状态 != R::关联不符
        || 试读(D2, T, R::关联不符, {}).状态 != R::关联不符
        || 试读(普D, 普T, R::来源不适用, {}).状态 != R::来源不适用
        || 试读(D, T, R::已停止, 停.get_token()).状态 != R::已停止) return false;
    const auto W = 原.所求.对象;
    const auto 建 = 名称.建立或取得名称关系(C, W);
    if (!核(建.状态 == 概念名称关系建立状态::已建立 && 建.名称关系节点,
        "S7A owner supplied name", unsigned(建.状态))) return false;
    const auto 名 = 名称.获取名称关系(*建.名称关系节点);
    const auto 特 = 据.特征.读取特征完整保护(*空.信息->名称特征);
    const auto 旧 = 全局基础数据集.核验联合节点预期(空.信息->保护);
    std::printf("S7A relation=%llu C=%llu prior=%u\n", 建.名称关系节点->值, C.值, unsigned(旧));
    return 核(名.信息 && 名.信息->词条节点 == W && 名.信息->概念节点 == C && 旧 == A::预期不符
        && 特.信息 && std::ranges::find(特.信息->特征.历史不同值, 新特征准确值{C}) != 特.信息->特征.历史不同值.end(),
        "S7A independently verified name, history and stale protection")
        && 试读(D, T, R::已读取, {}, J::目标已满足, 建.名称关系节点).信息
        && 试读(D2, T2, R::已读取, {}, J::首次目标未满足).信息;
}

// 同一 W 的两个义项。方向由本用例给定，只验学习登记、结果域称名与独立反查。
bool 核同词跨义(新_世界树类& 世界, 新世界事实服务引用& w, 新_学习类& 学习,
    稳定编码 E, std::array<稳定编码, 2> 基型, const auto& 时) {
    using R = 概念名称关系查询状态;
    using B = 概念名称关系建立状态;
    const auto 队 = 学习.建立或取得自我学习队列(w.存在服务, E, 1);
    const auto 中文 = w.语言服务.建立或取得语言({"zh-CN", {}});
    if (!核(队.状态 == S::已建立 && 中文.语言节点 && 基型[0] != 基型[1], "distinct base types")) return false;
    const auto 词 = w.词服务.建立或取得词条({*中文.语言节点, 严格UTF8字节精确规范化合同节点, "隔离样词", {}});
    if (!核(词.词条节点.has_value(), "single word")) return false;
    const auto W = *词.词条节点;
    新_外设世界树类 外设(世界);
    (void)外设.初始化();
    const auto 窗 = 外设.建立或取得对话框场景("learning-direction-polysemy", "local");
    if (!核(窗.定位.has_value(), "isolated window")) return false;
    const auto 场 = 外设.按场景读取交互场景(窗.定位->场景节点);
    if (!核(场 && 场->交互者节点 && 窗.定位->接收消息特征, "isolated peer")) return false;

    const std::array<std::int64_t, 2> 方向{0, -1};
    std::array<稳定编码, 2> C{}, N{}, 子{};
    std::array<新学习记录标识, 2> 记录{};
    for (std::size_t i = 0; i < C.size(); ++i) {
        const auto 建 = w.二次特征概念服务.建立或取得默认二次特征概念(二次特征算法::有向特征差值,
            {{0, 二次特征输入角色::左输入, 二次特征输入来源种类::特征准确值, 基型[i]},
             {1, 二次特征输入角色::右输入, 二次特征输入来源种类::特征准确值, 基型[i]}}, 基型[i]);
        if (!核(建.概念节点.has_value(), "comparison root", unsigned(建.状态))) return false;
        C[i] = *建.概念节点;
        const std::string 文 = i ? "隔离样词在服务值比较中表示前者小于后者。" : "隔离样词在安全值比较中表示前者等于后者。";
        const auto 接 = 外设.更新接收(*窗.定位, i+1, 文, 时());
        const auto m = 外设.查找消息({"learning-direction-polysemy", "local", 新外设消息方向::接收, i+1});
        if (!核(接 == 新外设事实状态::已完成 && m && m->UTF8正文 == 文 && m->窗口节点 == 窗.定位->窗口节点
            && m->场景节点 == 窗.定位->场景节点, "original message", unsigned(接))) return false;
        const auto 前 = w.名称关系服务.读取词义方向保护(C[i], W);
        if (!核(前.状态 == R::已找到 && !前.当前值 && !有效(前.名称.节点),
            "no inherited binding", unsigned(前.状态))) return false;
        新学习来源 源{m->正文材料节点, m->消息节点, m->窗口节点, *场->交互者节点, E,
            *窗.定位->接收消息特征, 0, 4, {W, C[i]}};
        源.方向 = 新学习方向定位{C[i], W, *中文.语言节点};
        const auto 登 = 学习.登记或补充({E, 队.队列, {新学习缺口::名称方向, W, 前.类型, C[i]}, 源, {}, true, 队.实例号});
        if (!核(登.状态 == S::已建立 && 登.记录.号, "distinct learning record", unsigned(登.状态))) return false;
        记录[i] = 登.记录;
        // 首建子概念可能改变根的保护读集。只允许读取漂移时重新取得两侧正式证据一次。
        for (int 次 = 0; 次 < 2; ++次) {
            const auto 凭 = 外设.读取回复前同窗实发候选(m->消息节点);
            if (!核(凭.状态 == 新外设事实状态::已完成 && 凭.接收 && 凭.接收->消息节点 == m->消息节点
                && 凭.接收->UTF8正文 == 文, "message proof", unsigned(凭.状态))) return false;
            const auto 读 = w.名称关系服务.读取词义方向保护(C[i], W);
            if (!核(读.状态 == R::已找到 && 读.类型 == 前.类型 && !读.当前值 && !有效(读.名称.节点),
                "still unbound", unsigned(读.状态))) return false;
            const auto 发 = w.名称关系服务.确认结果域称名(C[i], W, 方向[i], 读.完整保护, 读.类型, 凭.证据预期);
            if (!次 && 发.状态 == B::读取漂移) continue;
            if (!核(发.状态 == B::已建立 && 发.名称关系节点, "publish name", unsigned(发.状态))) return false;
            N[i] = *发.名称关系节点;
            break;
        }
        std::printf("W=%llu M=%llu base=%llu C=%llu record=%llu N=%llu\n",
            W.值, m->消息节点.值, 基型[i].值, C[i].值, 记录[i].号, N[i].值);
    }
    const auto 反 = w.名称关系服务.读取词条名称候选保护(W);
    if (!核(记录[0] != 记录[1] && C[0] != C[1] && N[0] != N[1] && 反.状态 == R::已找到
        && 反.候选组.size() == 2, "two names coexist", unsigned(反.状态))) return false;
    for (std::size_t i = 0; i < C.size(); ++i) {
        const auto 名 = w.名称关系服务.获取名称关系(N[i]);
        const auto 读 = w.名称关系服务.读取词义方向保护(C[i], W);
        if (!核(名.状态 == R::已找到 && 名.信息 && 名.信息->词条节点 == W && 名.信息->节点 == N[i]
            && 读.状态 == R::已找到 && 读.名称 == *名.信息 && 读.当前值 == 方向[i]
            && std::ranges::count_if(反.候选组, [&](const auto& 项) {
                const auto* p = std::get_if<概念名称关系信息>(&项);
                return p && *p == *名.信息;
            }) == 1, "exact W C N binding")) return false;
        子[i] = 名.信息->概念节点;
        const auto 定 = w.二次特征概念服务.读取二次特征定义保护(子[i]);
        if (!核(定.状态 == 基础结构操作状态::已完成 && !定.前提已变化 && 定.信息
            && 定.信息->二次特征类型根节点 == C[i] && 子[i] != C[i], "child under original root")) return false;
        const auto* 段 = std::get_if<std::vector<特征概念I64闭区间>>(&定.信息->输出特征概念.值域);
        if (!核(段 && 段->size() == 1 && 段->front().上界 == 方向[i]
            && 段->front().下界 == (i ? (std::numeric_limits<std::int64_t>::min)() : 0), "exact interval")) return false;
        std::printf("W=%llu C=%llu N=%llu child=%llu sign=%lld range=[%lld,%lld]\n",
            W.值, C[i].值, N[i].值, 子[i].值, *读.当前值, 段->front().下界, 段->front().上界);
    }
    return 核(子[0] != 子[1], "two distinct result children");
}

bool 验证(bool 管理承接, bool 自我交接 = false, bool 资格读据 = false, bool 首次激活 = false, bool 学习查找 = false,
    bool 同词跨义 = false) {
    新_世界树类 世界;
    const auto 初 = 世界.初始化();
    if (!核(世界.已初始化() && 初.世界树根场景, "fixture world")) return false;
    auto w = 世界.获取事实服务引用();
    auto& 类型 = w.特征概念服务;
    auto& 比较 = w.二次特征概念服务;
    新_自然语言世界树类 语言世界{类型, w.存在概念服务, w.特征服务, w.存在服务, w.状态服务, w.动态服务};
    (void)语言世界.初始化();
    const std::array<const 正式概念身份读取接口*, 4> 提供者{&类型, &比较, &w.存在概念服务, &w.动态概念服务};
    if (!核(语言世界.已初始化() && w.特征服务.装配正式概念引用读取接口(&w.存在概念服务, 提供者)
        && 语言世界.接入词条概念挂接(w.词服务, w.名称关系服务, w.特征值服务), "fixture concepts")) return false;
    新_学习类 学习;
    新_需求类 需求(w.特征值服务, w.存在服务, w.特征服务, 类型, 比较, w.存在概念服务);
    新_方法类 方法(w.存在服务, w.场景服务, w.特征值服务, w.特征服务, w.存在概念服务, 类型, w.状态服务);
    新_任务类 任务(需求, 方法, w.特征值服务, w.特征服务, 类型, w.状态服务, w.场景服务,
        w.存在服务, 比较, w.存在概念服务, &学习, &w.名称关系服务);
    任务.装配词条读取(w.词服务);
    新_内部治理世界类 治理(w.特征值服务, 类型, w.特征服务, w.存在概念服务,
        w.动态概念服务, w.状态服务, w.存在服务, w.动态服务, w.场景服务);
    动作方法投影服务 投影(方法, 任务, w.存在概念服务, 类型);
    w.动态服务.设置动作方法定义提供者(投影, w.特征服务);
    服务值结算本能运行服务 结算(世界, 方法, 任务, 需求, w.场景服务, w.动态服务, w.特征服务,
        类型, 比较, 治理, [](std::string_view 原因) noexcept {
            std::fprintf(stderr, "fixture governance: %.*s\n", int(原因.size()), 原因.data());
        });
    // 真实管理线程还负责普通任务。沿普通应用配置因果查询，禁止用空回执替代。
    std::optional<因果反向查询服务> 反查;
    std::optional<因果任务筹办服务> 筹办;
    std::optional<新_任务管理线程类> 管理;
    if (自我交接 || 资格读据) {
        反查.emplace(w.因果服务, w.特征服务, 类型, w.存在概念服务, w.动态概念服务,
            w.动态服务, w.存在服务, w.场景服务);
        筹办.emplace(*反查, w.因果服务, 方法, w.动态概念服务, 比较, 类型, w.特征值服务);
        任务.配置因果筹办读取(*筹办);
        管理.emplace(任务);
    }
    新_自我线程类 自我(世界, 需求, 方法, 任务);
    const auto 基 = 自我.建立或取得治理基础();
    if (!核(基.成功() && 需求.初始化() && 方法.初始化() && 任务.初始化治理()
        && 治理.装配任务读取(任务) && 任务.装配内部治理世界(治理)
        && 治理.装配方法读取(方法) && 方法.装配内部治理世界(治理) && 治理.初始化()
        && 自我.绑定服务值结算确认端口(结算).成功(), "fixture governance")) return false;
    const auto 时 = [] {
        return 新状态强时间{新状态时间语义::实例绝对UTC, std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count()};
    };
    const auto 人 = 世界.建立场景内存在(*初.世界树根场景, {{}, {{*基.安全值特征类型根, 0}}}, 时());
    if (!核(人.专属存在概念节点.has_value(), "fixture member")) return false;
    const auto 人类 = w.存在概念服务.建立人工抽象存在概念({*人.专属存在概念节点});
    if (!核(人类.概念节点.has_value(), "fixture category")) return false;
    新自我线程初始化请求 启;
    启.新场景父节点 = *初.世界树根场景;
    constexpr auto 初值 = (std::numeric_limits<std::int64_t>::max)() / 2;
    启.自我建立请求.初始特征组 = {{*基.安全值特征类型根, 新特征准确值{初值}},
        {*基.服务值特征类型根, 新特征准确值{初值}}};
    启.初始状态时间 = 时();
    启.人类存在概念节点 = *人类.概念节点;
    启.本能双根 = {{*基.安全值特征类型根, *基.安全值目标概念, *基.安全值目标比较关系, 1},
        {*基.服务值特征类型根, *基.服务值目标概念, *基.服务值目标比较关系, 1}};
    const auto 根 = 自我.初始化(启);
    if (!核(根.成功() && 根.自我存在 && 根.服务根需求 && 根.安全根需求, "fixture self", unsigned(根.状态))) return false;
    任务.初始化任务治理场景组织();
    const auto E = *根.自我存在;
    if (同词跨义) return 核同词跨义(世界, w, 学习, E, {*基.安全值特征类型根, *基.服务值特征类型根}, 时);
    if (学习查找) {
        wchar_t 模式[32]{};
        std::size_t n=0;
        if (_wgetenv_s(&n,模式,32,L"HY_EGO_S7D_FIXTURE")) return false;
        if (std::wstring_view(模式)==L"offline") {
            const auto 中文=w.语言服务.建立或取得语言({"zh-CN",{}});
            const auto 名=类型.读取先天特征类型槽(先天特征类型槽::概念名称挂接);
            if (!中文.语言节点 || !名.类型根) return false;
            新_外设世界树类 外设(世界);
            (void)外设.初始化();
            return 核学习词典登记({世界,语言世界,外设,投影,学习,w,任务,自我,*管理,需求,方法,
                E,*人类.概念节点,*中文.语言节点,*名.类型根});
        }
    }
    const auto 建队 = [&] { return 学习.建立或取得自我学习队列(w.存在服务, E, 1); };
    新学习队列结果 左, 右;
    {
        std::jthread 并发([&] { 左 = 建队(); });
        右 = 建队();
    }
    if (右.状态 == S::已建立) std::swap(左, 右);
    const auto 队 = 学习.读取自我学习队列(w.存在服务, E);
    if (!核(左.状态 == S::已建立 && 右.状态 == S::已复用 && 队.状态 == S::已读取
        && 队.自我 == E && 有效(队.队列) && 队.队列 == 左.队列 && 右.队列 == 左.队列
        && 队.实例号 && 队.实例号 == 左.实例号 && 队.实例号 == 右.实例号 && 队.基础权重 == 1
        && 学习.建立或取得自我学习队列(w.存在服务, E, 2).状态 == S::输入不合法,
        "S1 concurrent Q independent read and weight conflict", unsigned(队.状态))) return false;
    const auto 中文 = w.语言服务.建立或取得语言({"zh-CN", {}});
    const auto 槽 = 类型.读取先天特征类型槽(先天特征类型槽::概念名称挂接);
    if (!核(中文.语言节点 && 槽.类型根, "fixture language and FT")) return false;
    const auto FT = *槽.类型根;
    const std::string 词面 = "隔离样词";
    const auto 词 = w.词服务.建立或取得词条({*中文.语言节点, 严格UTF8字节精确规范化合同节点, 词面, {}});
    if (!核(词.词条节点.has_value(), "fixture W")) return false;
    const auto W = *词.词条节点;
    const auto 定位 = w.词服务.按类型读取词条特征(W, FT);
    if (!核(定位.状态 == 新词条查询状态::已找到 && 定位.特征, "fixture F")) return false;
    const auto F = 定位.特征->特征节点;
    const auto 特征 = w.特征服务.读取特征完整保护(F);
    const auto 名 = w.名称关系服务.读取词条名称候选保护(W);
    if (!核(特征.状态 == 新特征完整读取状态::已读取 && 特征.信息 && 特征.信息->特征类型根 == FT
        && !特征.信息->特征.当前值 && 特征.信息->特征.历史不同值.empty() && 特征.信息->特征.历史值命中信息.empty()
        && 名.状态 == 概念名称关系查询状态::未找到 && 名.候选组.empty(), "fixture empty names")) return false;
    新_外设世界树类 外设(世界);
    (void)外设.初始化();
    const auto 窗 = 外设.建立或取得对话框场景("learning-gap", "local");
    if (!核(窗.定位.has_value(), "fixture local window")) return false;
    const auto 场 = 外设.按场景读取交互场景(窗.定位->场景节点);
    if (!核(场 && 场->交互者节点 && 窗.定位->接收消息特征, "fixture peer")) return false;
    std::array<新学习来源, 2> 来源;
    for (std::size_t i = 0; i < 来源.size(); ++i) {
        const auto 接 = 外设.更新接收(*窗.定位, i+1, 词面, 时());
        const auto m = 外设.查找消息({"learning-gap", "local", 新外设消息方向::接收, i+1});
        if (!核(接 == 新外设事实状态::已完成 && m && m->UTF8正文 == 词面 && m->窗口节点 == 窗.定位->窗口节点
            && m->场景节点 == 窗.定位->场景节点, "fixture isolated source", unsigned(接))) return false;
        来源[i] = {m->正文材料节点, m->消息节点, m->窗口节点, *场->交互者节点, E,
            *窗.定位->接收消息特征, 0, 4, {W, FT, F}};
    }
    std::printf("E=%llu Q=%llu instance=%llu W=%llu FT=%llu F=%llu M=%llu,%llu\n",
        E.值, 队.队列.值, 队.实例号, W.值, FT.值, F.值, 来源[0].原消息.值, 来源[1].原消息.值);
    if (自我交接 || 资格读据) {
        const std::string 另词面 = "另项样词";
        const auto 另词 = w.词服务.建立或取得词条({*中文.语言节点, 严格UTF8字节精确规范化合同节点, 另词面, {}});
        if (!另词.词条节点 || *另词.词条节点 == W) return false;
        const auto 另W = *另词.词条节点;
        const auto 另位 = w.词服务.按类型读取词条特征(另W, FT);
        if (另位.状态 != 新词条查询状态::已找到 || !另位.特征) return false;
        const auto 另F = 另位.特征->特征节点;
        const auto 另特征 = w.特征服务.读取特征完整保护(另F);
        const auto 另名 = w.名称关系服务.读取词条名称候选保护(另W);
        const auto 接 = 外设.更新接收(*窗.定位, 3, 另词面, 时());
        const auto m = 外设.查找消息({"learning-gap", "local", 新外设消息方向::接收, 3});
        if (!核(另特征.状态 == 新特征完整读取状态::已读取 && 另特征.信息 && 另特征.信息->特征类型根 == FT
            && !另特征.信息->特征.当前值 && 另特征.信息->特征.历史不同值.empty()
            && 另特征.信息->特征.历史值命中信息.empty() && 另名.状态 == 概念名称关系查询状态::未找到
            && 另名.候选组.empty() && 接 == 新外设事实状态::已完成 && m && m->UTF8正文 == 另词面
            && m->窗口节点 == 窗.定位->窗口节点 && m->场景节点 == 窗.定位->场景节点,
            "S6 separate stop source with empty names")) return false;
        新学习来源 末源{m->正文材料节点, m->消息节点, m->窗口节点, *场->交互者节点, E,
            *窗.定位->接收消息特征, 0, 4, {另W, FT, 另F}};
        if (学习查找) return 核独立学习查找(学习, w, 任务, 自我, *管理, 需求, 方法, *人类.概念节点,
            {E, 队.队列, {新学习缺口::首次名称, W, FT, *中文.语言节点}, 来源[0], {}, true, 队.实例号}, 来源[1],
            {E, 队.队列, {新学习缺口::首次名称, 另W, FT, *中文.语言节点}, 末源, {}, true, 队.实例号});
        if (资格读据) return (首次激活 ? 核独立学习激活 : 核学习资格)(学习,
            {w.存在服务, w.词服务, w.名称关系服务, w.特征服务, 类型, 比较, 任务}, 任务, 自我, *管理,
            w.名称关系服务, *人类.概念节点,
            {E, 队.队列, {新学习缺口::首次名称, W, FT, *中文.语言节点}, 来源[0], {}, true, 队.实例号}, 来源[1],
            {E, 队.队列, {新学习缺口::首次名称, 另W, FT, *中文.语言节点}, 末源, {}, true, 队.实例号});
        return 核自我交接(学习,
            {w.存在服务, w.词服务, w.名称关系服务, w.特征服务, 类型, 比较, 任务}, 任务, 自我, *管理,
            {E, 队.队列, {新学习缺口::首次名称, W, FT, *中文.语言节点}, 来源[0], {}, true, 队.实例号}, 来源[1],
            {E, 队.队列, {新学习缺口::首次名称, 另W, FT, *中文.语言节点}, 末源, {}, true, 队.实例号});
    }
    新学习出生请求 请求{};
    if (!核未决(学习, {E, 队.队列, {新学习缺口::首次名称, W, FT, *中文.语言节点}, 来源[0], {}, true, 队.实例号},
        来源[1], 请求)) return false;
    if (!核(学习.恢复接单(w.存在服务, E) == S::已更新 && 建队().实例号 == 队.实例号
        && 学习.读取待推进项({}, 3).项组.size() == 1, "S1 resume same instance")) return false;
    const auto 材料范围 = w.存在概念服务.建立或取得词典材料身份范围概念();
    if (!核(材料范围.信息.has_value(), "fixture dictionary range")) return false;
    特征概念定义 材料定义;
    材料定义.材料类型 = 特征概念材料物理类型::信息节点引用;
    材料定义.值域 = 特征概念信息引用值域{信息引用语义::信息对象, 材料范围.信息->节点};
    材料定义.比较规则 = 特征概念比较规则::信息引用身份精确;
    材料定义.聚合规则 = 特征概念聚合规则::不自动聚合;
    const auto 材料 = 类型.建立或取得先天特征类型槽(
        {先天特征类型槽::词典材料, 材料定义}, w.特征值服务, 提供者);
    if (!核(材料.类型根.has_value(), "fixture dictionary FT", unsigned(材料.状态))) return false;
    const auto 未挂 = w.词服务.按类型读取词条特征(W, *材料.类型根);
    if (!核(未挂.状态 == 新词条查询状态::特征未建立 && !未挂.特征,
        "fixture dictionary F absent", unsigned(未挂.状态))) return false;
    const auto 目标 = [&](稳定编码 根型, 特征取值位置 位置) -> std::optional<新需求目标定义> {
        const auto 定义 = 比较.建立或取得默认二次特征概念(二次特征算法::特征材料相似度,
            {{0, 二次特征输入角色::左输入, 二次特征输入来源种类::特征准确值, 根型},
             {1, 二次特征输入角色::右输入, 二次特征输入来源种类::特征准确值, 根型}}, 根型);
        if (!定义.概念节点) return {};
        const auto 域 = 比较.建立或取得参照结果域概念(*定义.概念节点, 二次特征结果域种类::包含于参照值域);
        if (!域.概念节点) return {};
        新需求目标定义 t{根型, 新需求目标形式::值, 根型, 域.概念节点};
        t.取值位置 = 位置;
        return t;
    };
    const auto 主 = 目标(FT, 特征取值位置::历史不同值);
    const auto 子 = 目标(*材料.类型根, 特征取值位置::当前值);
    if (!核(主 && 子, "fixture name and dictionary goals")) return false;
    请求.目标 = *主;
    return 核建读(学习, {w.存在服务, w.词服务, w.名称关系服务, w.特征服务, 类型, 比较, 任务},
        任务, 需求, 请求, E, W, *根.服务根需求, *子, 管理承接);
}
} // namespace 学习隔离验收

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
            : 用例 == "active-language-method" ? 验证语言方法取得()
            : 用例 == "isolated-frame-unit" ? 验证隔离帧计量依据()
            : 用例 == "active-pair-execute" ? 验证分界前提学习(true,true,true,true,true,true)
            : 用例 == "active-pair-wake" ? 验证分界前提学习(true,true,true,true,true)
            : 用例 == "active-pair-compose" ? 验证分界前提学习(true,true,true,true)
            : 用例 == "active-boundary-learning" ? 验证分界前提学习(false)
            : 用例 == "active-boundary-results" ? 验证分界前提学习(true,true,true)
            : 用例 == "active-boundary-chain" ? 验证分界前提学习(true,true)
            : 用例 == "active-boundary-step" ? 验证分界前提学习(true)
            : 用例 == "active-step-bindings" ? 验证相邻步骤映射()
            : 用例 == "active-action-cause" ? 验证主动动作因果交付(false)
            : 用例 == "active-action-learning" ? 验证主动动作因果交付(true)
            : 用例 == "method-composition-control" ? 验证组合调用拓扑()
            : 用例 == "causal-composition" ? 验证内存真实任务候选(false,false,false,false,true)
            : 用例 == "task-change-discovery" ? 验证内存真实任务候选(false,false,false,true)
            : 用例 == "dynamic-causal-direction" ? 验证内存真实任务候选(false,false,true)
            : 用例 == "dynamic-action-semantics" ? 验证内存真实任务候选(false,true)
            : 用例 == "dynamic-concept-methods" ? 验证内存真实任务候选(true)
            : 用例 == "task-candidate" ? 验证内存真实任务候选()
            : 用例 == "learning-direction-polysemy" ? 学习隔离验收::验证(false, false, false, false, false, true)
        : 用例 == "learning-gap" ? 学习隔离验收::验证(false)
            : 用例 == "learning-handoff" ? 学习隔离验收::验证(true)
            : 用例 == "learning-method-lookup" ? 学习隔离验收::验证(false, false, true, true, true)
            : 用例 == "learning-activation" ? 学习隔离验收::验证(false, false, true, true)
            : 用例 == "learning-activation-evidence" ? 学习隔离验收::验证(false, false, true)
            : 用例 == "learning-self-handoff" ? 学习隔离验收::验证(false, true)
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
