#include "新_需求类.h"
#include "需求.完整投影.h"
#include "结构键.绑定.h"
#include "新_任务类.h"
#include "概念_存在类.h"
#include "新_语言类.h"
#include "新_自然语言世界树类.h"
#include "新_词类.h"
#include "语言含义图.数据.h"
#include "../核心/容错检查.h"
#include "../核心/日志系统.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <condition_variable>
#include <cwchar>
#include <limits>
#include <map>
#include <mutex>
#include <new>
#include <set>
#include <sstream>
#include <tuple>
#include <thread>
#include <utility>
#include <source_location>
#ifdef HY_EGO_DEBUG_LOG_DEMAND_SOURCE_GUARD
#include <cstdio>
#endif

namespace 海中鱼巣::领域同步内部 { extern std::recursive_mutex 存在特征互斥; }

namespace 海中鱼巣 {
void 实时并保护(std::vector<基础联合节点快照>&,const std::vector<基础联合节点快照>&);
#ifdef HY_EGO_DEBUG_LOG_DEMAND_SOURCE_GUARD
namespace 需求守卫诊断内部 {
thread_local char 最近故障[256]{};
}
#endif
struct 新_需求类::接收认知来源保护结果 final {
    新需求操作状态 状态=新需求操作状态::认知来源不合法;
    std::vector<基础联合节点快照> 完整保护;
};
namespace {
// 只判目标身份，主体及服务对象仍由普通存在owner读取。
std::optional<新词条特征信息> 读取需求词条目标(const 新_词类* 词, 稳定编码 节点) {
    if (!词) throw 新需求目标定义核验状态::依赖未就绪;
    const auto r = 词->读取词条特征信息(节点);
    if (r.状态 == 新词条查询状态::资源失败) throw std::bad_alloc{};
    if (r.状态 == 新词条查询状态::未找到 || r.状态 == 新词条查询状态::输入不合法) return {};
    if (r.状态 != 新词条查询状态::已找到 || !r.信息)
        throw std::runtime_error("demand word target read failed");
    return r.信息;
}
struct 需求目标分类 final {
    std::optional<正式内容值种类> 类别;
    std::optional<新语言范围特征信息> 语言范围;
    bool 语言材料未就绪 = false;
};

需求目标分类 读取需求目标类别(
    const 新_存在类& 存在, const 新_词类* 词, const 新_语言类* 语言, 稳定编码 节点) {
    using K = 正式内容值种类;
    using R = 新语言分界工程状态;
    if (存在.是存在节点(节点)) return {K::存在引用, {}};
    if (读取需求词条目标(词, 节点)) return {K::词条引用, {}};
    if (!语言) return {};
    auto 读 = 语言->读取材料范围特征(节点);
    switch (读.状态) {
    case R::未找到: return {};
    case R::未初始化:
    case R::材料未就绪: return {{}, {}, true};
    case R::资源失败: throw std::bad_alloc{};
    case R::已完成:
        if (读.信息) return {K::信息对象引用, std::move(读.信息)};
        break;
    default: break;
    }
    throw std::logic_error("language demand range read failed");
}

std::optional<稳定编码> 定位语言目标特征(const 新语言范围特征信息& 范围, 稳定编码 FT) {
    const auto& 类型组 = 范围.特征类型组;
    const auto 位置 = std::find(类型组.begin(), 类型组.end(), FT);
    if (位置 == 类型组.end()) return {};
    return 范围.范围.特征节点组[static_cast<std::size_t>(位置 - 类型组.begin())];
}
bool 词条目标特征类型有效(const 概念_特征类& 特征, 稳定编码 FT) {
    for (const auto 槽 : {先天特征类型槽::概念名称挂接, 先天特征类型槽::词典材料}) {
        const auto r = 特征.读取当前先天特征类型槽(槽);
        if (r.状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
        if (r.状态 == 特征概念规则状态::读取接口未装配)
            throw 新需求目标定义核验状态::依赖未就绪;
        if (r.状态 == 特征概念规则状态::值不存在) continue;
        if (r.状态 != 特征概念规则状态::已完成 || !r.类型根)
            throw std::runtime_error("demand word feature type unavailable");
        if (*r.类型根 == FT) return true;
    }
    return false;
}

template<class 类型读取器>
bool 比较关系适用纯判据(const 二次特征概念信息& 比较,稳定编码 FT,稳定编码 域,类型读取器&& 读取类型) {
    if(比较.参照特征概念节点!=std::optional{域})return false;
    bool exact=false;
    for(const auto& input:比较.输入定义组)if(input.来源种类==二次特征输入来源种类::特征准确值) {
        if(!input.特征类型概念节点)return false;
        const auto 类型=读取类型(*input.特征类型概念节点);if(!类型||*类型!=FT)return false;exact=true;
    }return exact;
}
}

I64已知值成员读取结果 读取首次需求开放单点准入(
    const 概念_特征类& 概念, 稳定编码 类型, std::optional<std::int64_t> 准确整数,
    std::optional<稳定编码> 单位) noexcept {
    using M=特征概念规则状态;
    if(!准确整数)return {M::材料类型不相容};
    auto 结果=概念.读取I64已知值成员状态(类型,准确整数,单位);
    if(结果.状态==M::已完成 && 结果.成员状态==I64已知值成员状态::已收录
        && (!结果.依据 || 结果.保护组.empty()))return {M::内部不一致};
    return 结果;
}

新需求目标定义核验结果 核验需求目标定义保护(const 新需求目标定义& t,
    const 概念_特征类& fc,const 概念_二次特征类& rc) {
    using S=新需求目标定义核验状态;
    新需求目标定义核验结果 result;
    if(t.引用内容定位)return result;
    const bool 扩展=t.新增成员来源见证.has_value();
    std::map<稳定编码,基础联合节点快照> protectedNodes;
    const auto merge=[&](const auto& read) {
        if(read.前提已变化){result.状态=S::前提已变化;return false;}
        if(read.状态==基础结构操作状态::资源失败){result.状态=S::资源失败;return false;}
        if(read.状态==基础结构操作状态::入口拒绝||read.状态==基础结构操作状态::节点不存在){result.状态=S::输入不合法;return false;}
        if(read.状态!=基础结构操作状态::已完成||!read.信息||read.预期节点组.empty()){result.状态=S::内部不一致;return false;}
        for(const auto& n:read.预期节点组) {
            const auto [it,added]=protectedNodes.emplace(n.结构.节点.编码,n);
            if(!added&&(it->second.结构.字段组!=n.结构.字段组||it->second.入向字段组!=n.入向字段组
                ||it->second.入向外部关系组!=n.入向外部关系组||it->second.出向外部关系组!=n.出向外部关系组)) {
                result.状态=S::前提已变化;return false;
            }
        }return true;
    };
    const auto f=fc.读取特征概念定义保护(t.目标特征类型概念节点);
    if(!merge(f)||f.信息->实例所属特征类型!=t.目标特征类型概念节点)return result;
    if(t.目标形式==新需求目标形式::变化方向) {
        if(t.目标值域概念节点||t.目标比较关系概念节点||!t.目标变化方向
            ||(*t.目标变化方向!=新需求变化方向::增加&&*t.目标变化方向!=新需求变化方向::减少))return result;
    } else if(t.目标形式==新需求目标形式::值) {
        if(t.目标变化方向||!t.目标值域概念节点||!t.目标比较关系概念节点)return result;
        const auto d=fc.读取特征概念定义保护(*t.目标值域概念节点);
        const auto b=rc.读取二次特征定义保护(*t.目标比较关系概念节点);
        if(!merge(d)||!merge(b)||d.信息->实例所属特征类型!=f.信息->实例所属特征类型
            ||b.信息->参照特征概念节点!=t.目标值域概念节点)return result;
        std::map<稳定编码,稳定编码> 输入类型;
        for(const auto& i:b.信息->输入定义组) {
            if(!i.特征类型概念节点) {
                if(i.来源种类==二次特征输入来源种类::特征准确值)return result;
                continue;
            }
            const auto in=fc.读取特征概念定义保护(*i.特征类型概念节点);
            if(!merge(in))return result;
            输入类型.emplace(*i.特征类型概念节点,in.信息->实例所属特征类型);
        }
        if(!比较关系适用纯判据(*b.信息,f.信息->实例所属特征类型,*t.目标值域概念节点,[&](稳定编码 C)->std::optional<稳定编码> {
            const auto it=输入类型.find(C);return it==输入类型.end()?std::nullopt:std::optional{it->second};
        }))return result;
        if(!merge(fc.读取特征概念定义保护(b.信息->输出特征概念.节点)))return result;
    } else return result;
    std::vector<稳定编码> ids;for(const auto& [id,n]:protectedNodes)ids.push_back(id);
    const auto fresh=全局基础数据集.查询节点组完整结构(ids);
    if(fresh.状态!=基础结构操作状态::已完成){
        if(fresh.状态==基础结构操作状态::资源失败)result.状态=S::资源失败;
        else result.状态=S::内部不一致;
        return result;
    }
    if(fresh.节点组.size()!=ids.size()){result.状态=S::内部不一致;return result;}
    for(const auto& n:fresh.节点组) {
        if(!n.快照){result.状态=S::前提已变化;return result;}
        const auto& old=protectedNodes.at(n.查询节点);const auto& x=*n.快照;
        if(old.结构.字段组!=x.结构.字段组||old.入向字段组!=x.入向字段组
            ||old.入向外部关系组!=x.入向外部关系组||old.出向外部关系组!=x.出向外部关系组) {
            result.状态=S::前提已变化;return result;
        }result.完整保护.push_back(x);
    }
    result.状态=扩展 ? S::未支持 : S::已完成;return result;
}

新需求当前满足结果 映射新增成员目标满足(const 新需求新增成员判定结果& r) {
    using S=新需求新增成员读取状态; using R=新需求当前满足状态;
    if(r.状态!=S::已读取 && (r.当前集合||r.原始新增数量||!r.见证组.empty()||!r.完整保护.empty()))
        throw std::logic_error("新增成员技术非成功携带成功载荷");
    switch(r.状态) {
    case S::已读取:
        if(!r.当前集合||!r.原始新增数量||r.完整保护.empty()||*r.原始新增数量<0
            ||(*r.原始新增数量==0&&!r.见证组.empty()))
            throw std::logic_error("新增成员成功判定载荷不完整");
        if(*r.原始新增数量==0)return {R::需增加,{},1};
        if(r.见证组.empty())return {R::未满足但无有向差值,{},{}};
        return {R::已满足,{},0};
    case S::前提已变化:return {R::目标引用前提已变化,{},{}};
    case S::依赖未就绪:return {R::目标内容依赖未就绪,{},{}};
    case S::未支持:return {R::目标内容未支持,{},{}};
    case S::资源失败:return {R::资源失败,{},{}};
    }
    throw std::logic_error("未知新增成员读取状态");
}

稳定编码 需求树根节点{};
稳定编码 安全根需求节点{};
稳定编码 服务根需求节点{};

namespace {

std::recursive_mutex 新需求互斥;

// 向上送出：取消仅结束本次读取，不产生部分全集或业务否定。
void 检查需求读取停止(std::stop_token 停止) {
    if (停止.stop_requested()) throw 新需求读取取消{};
}

std::unique_lock<std::recursive_mutex> 获取需求读取锁(std::stop_token 停止) {
    检查需求读取停止(停止);
    std::unique_lock<std::recursive_mutex> 锁(新需求互斥, std::defer_lock);
    if (!停止.stop_possible()) {
        锁.lock();
    } else {
        std::mutex 停车互斥;
        std::condition_variable_any 停车;
        while (!锁.try_lock()) {
            std::unique_lock 停车锁(停车互斥);
            (void)停车.wait_for(停车锁, 停止, std::chrono::milliseconds(10), [] { return false; });
            检查需求读取停止(停止);
        }
    }
    检查需求读取停止(停止);
    return 锁;
}

// 持有原回调引用，不复制function。必须在owner锁之后构造，先通知后释放锁。
struct 关联检查离域通知 final {
    const std::function<void()>& 通知;
    ~关联检查离域通知() noexcept {
        try { if (通知) 通知(); } catch (...) {}
    }
};

稳定编码 节点类型字段{};
稳定编码 需求树根节点类型{};
稳定编码 需求节点类型{};
稳定编码 需求列表项节点类型{};
稳定编码 目标存在字段{};
稳定编码 目标特征类型字段{};
稳定编码 目标形式字段{};
稳定编码 目标值域字段{};
稳定编码 目标比较关系字段{};
稳定编码 目标变化方向字段{};
稳定编码 目标取值位置字段{};
稳定编码 需求目标承载格式字段{};

struct 需求目标读取上下文 final {
    新_特征类& 特征;
    概念_特征类& 概念;
};
bool 需求保护相同(const 基础联合节点快照&, const 基础联合节点快照&);
bool 并需求保护(std::vector<基础联合节点快照>&, const std::vector<基础联合节点快照>&);
bool 需求内容保护未变(const std::vector<基础联合节点快照>&);
bool 加需求存在保护(稳定编码, 新_存在类&, std::vector<基础联合节点快照>&);
新需求信息 读取需求完整物理(const 需求目标读取上下文&, 稳定编码);
稳定编码 来源类型字段{}, 同源原需求字段{};
稳定编码 来源承接字段{};
稳定编码 服务要求确认字段{};
稳定编码 服务需求取得执行字段{};
稳定编码 外部服务要求字段{};
稳定编码 活动状态字段{};
稳定编码 需求权重字段{};
稳定编码 根角色字段{};
稳定编码 需求列表项字段{};
稳定编码 列表成员字段{};
稳定编码 安全根登记字段{};
稳定编码 服务根登记字段{};
稳定编码 需求主体字段{}, 需求执行域字段{}, 认知理解字段{}, 认知内容确认字段{};
稳定编码 认知来源要求字段{}, 被认知需求登记字段{}, 需求归属格式字段{};
稳定编码 首次接收消息字段{}, 首次接收范围字段{}, 首次接收路径字段{}, 首次采用含义字段{};
稳定编码 场景后答首次来源字段{};
稳定编码 现代场景后答来源字段{}, 现代场景后答来源类型{};
稳定编码 后答原场景条目字段{}, 后答首次采用字段{};
稳定编码 场景需求确认版本字段{}, 场景需求确认内容字段{}, 场景需求确认答复字段{};
稳定编码 首次主体采用字段{}, 首次主体认知消息字段{};
稳定编码 行动请求消息字段{}, 行动请求含义字段{}, 行动请求原需求字段{}, 行动请求人类字段{};
稳定编码 行动请求受话者字段{}, 行动请求范围字段{}, 行动请求路径字段{}, 行动请求发生状态字段{};
稳定编码 集合发布场景字段{}, 集合发布动作字段{};
稳定编码 需求首次发布首状态字段{};
稳定编码 需求发生关联类型{}, 发生场景字段{}, 发生主体字段{}, 发生特征字段{}, 发生需求字段{};
稳定编码 发生动作字段{}, 发生来源字段{}, 发生状态字段{}, 发生方式字段{};
稳定编码 需求信息完善阶段字段{};
// ASK-READ-SCENE v0.5：补问需求“答案”项（答案信息引用＋来源）；被认知需求目标形式及载荷的字段内容来源。
稳定编码 补问答案信息字段{}, 补问答案来源字段{}, 目标形式内容来源字段{};
// R121：被认知需求目标存在/目标特征类型两栏的字段内容来源；首次接收认知需求的需求信息来源。
稳定编码 目标栏内容来源字段{}, 需求信息来源字段{};
稳定编码 词典归类来源字段{}, 词典归类来源类型{}, 词典归类用途字段{};
稳定编码 词典归类Q字段{}, 词典归类组字段{}, 词典归类行字段{};
稳定编码 词典归类W字段{}, 词典归类N字段{};
稳定编码 前置归类来源字段{}, 前置归类来源类型{}, 前置归类定位字段{}, 前置归类文本字段{};
稳定编码 前置归类语言字段{}, 前置归类说话者字段{}, 前置归类自我字段{}, 前置归类场景字段{};
稳定编码 前置归类会话字段{}, 前置归类词条字段{}, 前置归类范围字段{};
稳定编码 前置归类正式范围字段{};
稳定编码 需求迁移记录类型{}, 需求迁移来源项类型{}, 需求迁移登记字段{};
稳定编码 迁移场景字段{}, 迁移主体字段{}, 迁移原特征字段{}, 迁移新特征字段{}, 迁移当前需求字段{}, 迁移当前状态字段{};
稳定编码 迁移来源项字段{}, 迁移项需求字段{}, 迁移项动作字段{}, 迁移项前状态字段{}, 迁移项后状态字段{}, 迁移项序号字段{};
稳定编码 引用内容需求字段{}, 引用内容路径字段{}, 复合分解来源字段{}, 复合分解来源类型{};
稳定编码 目标新增成员见证字段{}, 新增成员见证登记字段{}, 新增成员见证类型{};
稳定编码 新增成员格式字段{}, 新增成员来源种类字段{}, 新增成员源类型字段{};
稳定编码 新增成员基准字段{}, 新增成员指定主体字段{}, 新增成员指定需求字段{};
稳定编码 复合父任务字段{}, 复合父需求字段{}, 复合结构概念字段{}, 复合择一约束字段{}, 复合所选分支字段{};
稳定编码 复合子路径字段{}, 复合子要求字段{};

稳定编码 服务取得实例登记字段{},服务取得实例来源字段{},服务取得实例记录类型{},实例原父目标类型{};
稳定编码 实例格式字段{},实例父任务字段{},实例目标槽字段{},实例根路径字段{},实例主体字段{};
稳定编码 实例父需求字段{},实例原父目标字段{},实例人类概念字段{},实例需求身份概念字段{};
稳定编码 实例完整内容概念字段{},实例需求字段{},实例复用指定字段{},所属实例记录字段{};

// 本owner物理校验不取需求锁，也不反入D业务解码，供F持锁身份回调使用。
新服务取得目标实例信息 解码服务取得实例记录物理(稳定编码,std::vector<基础联合节点快照>&);
void 核验服务取得D来源物理(const 基础节点结构&,std::vector<基础联合节点快照>&);

constexpr std::int64_t 需求父子关系角色 = 1;

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

constexpr std::array<结构键内部::键定义, 144> 需求结构键{{
    {"HY-Ego/3100/节点类型字段/v1", &节点类型字段},
    {"HY-Ego/3100/需求树根节点类型/v1", &需求树根节点类型},
    {"HY-Ego/3100/需求节点类型/v1", &需求节点类型},
    {"HY-Ego/3100/需求列表项节点类型/v1", &需求列表项节点类型},
    {"HY-Ego/3100/目标存在字段/v1", &目标存在字段},
    {"HY-Ego/3100/目标特征类型字段/v1", &目标特征类型字段},
    {"HY-Ego/3100/目标形式字段/v1", &目标形式字段},
    {"HY-Ego/3100/目标值域字段/v1", &目标值域字段},
    {"HY-Ego/3100/目标比较关系字段/v1", &目标比较关系字段},
    {"HY-Ego/3100/目标变化方向字段/v1", &目标变化方向字段},
    {"HY-Ego/3100/目标取值位置字段/v1", &目标取值位置字段},
    {"HY-Ego/3100/需求目标承载格式字段/v1", &需求目标承载格式字段},
    {"HY-Ego/3100/来源类型字段/v1", &来源类型字段},
    {"HY-Ego/3100/来源承接字段/v1", &来源承接字段},
    {"HY-Ego/3100/服务要求确认字段/v1", &服务要求确认字段},
    {"HY-Ego/3100/服务需求取得执行字段/v1", &服务需求取得执行字段},
    {"HY-Ego/3100/外部服务要求字段/v1", &外部服务要求字段},
    {"HY-Ego/3100/活动状态字段/v1", &活动状态字段},
    {"HY-Ego/3100/需求权重字段/v1", &需求权重字段},
    {"HY-Ego/3100/根角色字段/v1", &根角色字段},
    {"HY-Ego/3100/需求列表项字段/v1", &需求列表项字段},
    {"HY-Ego/3100/列表成员字段/v1", &列表成员字段},
    {"HY-Ego/3100/安全根登记字段/v1", &安全根登记字段},
    {"HY-Ego/3100/服务根登记字段/v1", &服务根登记字段},
    {"HY-Ego/3100/需求主体字段/v1", &需求主体字段},
    {"HY-Ego/3100/需求执行域字段/v1", &需求执行域字段},
    {"HY-Ego/3100/认知理解字段/v1", &认知理解字段},
    {"HY-Ego/3100/认知内容确认字段/v1", &认知内容确认字段},
    {"HY-Ego/3100/认知来源要求字段/v1", &认知来源要求字段},
    {"HY-Ego/3100/被认知需求登记字段/v1", &被认知需求登记字段},
    {"HY-Ego/3100/需求归属格式字段/v1", &需求归属格式字段},
    {"HY-Ego/3100/首次接收消息字段/v1", &首次接收消息字段},
    {"HY-Ego/3100/首次接收范围字段/v1", &首次接收范围字段},
    {"HY-Ego/3100/首次接收路径字段/v1", &首次接收路径字段},
    {"HY-Ego/3100/首次采用含义字段/v1", &首次采用含义字段},
    {"HY-Ego/3100/场景后答首次来源字段/v1", &场景后答首次来源字段},
    {"HY-Ego/3100/场景需求确认版本字段/v1", &场景需求确认版本字段},
    {"HY-Ego/3100/场景需求确认内容字段/v1", &场景需求确认内容字段},
    {"HY-Ego/3100/场景需求确认答复字段/v1", &场景需求确认答复字段},
    {"HY-Ego/3100/首次主体采用字段/v1", &首次主体采用字段},
    {"HY-Ego/3100/首次主体认知消息字段/v1", &首次主体认知消息字段},
    {"HY-Ego/3100/行动请求消息字段/v1", &行动请求消息字段},
    {"HY-Ego/3100/行动请求含义字段/v1", &行动请求含义字段},
    {"HY-Ego/3100/行动请求原需求字段/v1", &行动请求原需求字段},
    {"HY-Ego/3100/行动请求人类字段/v1", &行动请求人类字段},
    {"HY-Ego/3100/行动请求受话者字段/v1", &行动请求受话者字段},
    {"HY-Ego/3100/行动请求范围字段/v1", &行动请求范围字段},
    {"HY-Ego/3100/行动请求路径字段/v1", &行动请求路径字段},
    {"HY-Ego/3100/行动请求发生状态字段/v1", &行动请求发生状态字段},
    {"HY-Ego/3100/集合发布场景字段/v1", &集合发布场景字段},
    {"HY-Ego/3100/集合发布动作字段/v1", &集合发布动作字段},
    {"HY-Ego/3100/需求首次发布首状态字段/v1", &需求首次发布首状态字段},
    {"HY-Ego/3100/需求信息完善阶段字段/v1", &需求信息完善阶段字段},
    {"HY-Ego/3100/补问答案信息字段/v1", &补问答案信息字段},
    {"HY-Ego/3100/补问答案来源字段/v1", &补问答案来源字段},
    {"HY-Ego/3100/目标形式内容来源字段/v1", &目标形式内容来源字段},
    {"HY-Ego/3100/目标栏内容来源字段/v1", &目标栏内容来源字段},
    {"HY-Ego/3100/需求信息来源字段/v1", &需求信息来源字段},
    {"HY-Ego/3100/需求发生关联类型/v1", &需求发生关联类型},
    {"HY-Ego/3100/发生场景字段/v1", &发生场景字段},
    {"HY-Ego/3100/发生主体字段/v1", &发生主体字段},
    {"HY-Ego/3100/发生特征字段/v1", &发生特征字段},
    {"HY-Ego/3100/发生需求字段/v1", &发生需求字段},
    {"HY-Ego/3100/发生动作字段/v1", &发生动作字段},
    {"HY-Ego/3100/发生来源字段/v1", &发生来源字段},
    {"HY-Ego/3100/发生状态字段/v1", &发生状态字段},
    {"HY-Ego/3100/发生方式字段/v1", &发生方式字段},
    {"HY-Ego/3100/需求迁移记录类型/v1", &需求迁移记录类型},
    {"HY-Ego/3100/需求迁移来源项类型/v1", &需求迁移来源项类型},
    {"HY-Ego/3100/需求迁移登记字段/v1", &需求迁移登记字段},
    {"HY-Ego/3100/迁移场景字段/v1", &迁移场景字段},
    {"HY-Ego/3100/迁移主体字段/v1", &迁移主体字段},
    {"HY-Ego/3100/迁移原特征字段/v1", &迁移原特征字段},
    {"HY-Ego/3100/迁移新特征字段/v1", &迁移新特征字段},
    {"HY-Ego/3100/迁移当前需求字段/v1", &迁移当前需求字段},
    {"HY-Ego/3100/迁移当前状态字段/v1", &迁移当前状态字段},
    {"HY-Ego/3100/迁移来源项字段/v1", &迁移来源项字段},
    {"HY-Ego/3100/迁移项需求字段/v1", &迁移项需求字段},
    {"HY-Ego/3100/迁移项动作字段/v1", &迁移项动作字段},
    {"HY-Ego/3100/迁移项前状态字段/v1", &迁移项前状态字段},
    {"HY-Ego/3100/迁移项后状态字段/v1", &迁移项后状态字段},
    {"HY-Ego/3100/迁移项序号字段/v1", &迁移项序号字段},
    {"HY-Ego/3100/目标新增成员见证字段/v1", &目标新增成员见证字段},
    {"HY-Ego/3100/新增成员见证登记字段/v1", &新增成员见证登记字段},
    {"HY-Ego/3100/新增成员见证类型/v1", &新增成员见证类型},
    {"HY-Ego/3100/新增成员格式字段/v1", &新增成员格式字段},
    {"HY-Ego/3100/新增成员来源种类字段/v1", &新增成员来源种类字段},
    {"HY-Ego/3100/新增成员源类型字段/v1", &新增成员源类型字段},
    {"HY-Ego/3100/新增成员基准字段/v1", &新增成员基准字段},
    {"HY-Ego/3100/新增成员指定主体字段/v1", &新增成员指定主体字段},
    {"HY-Ego/3100/新增成员指定需求字段/v1", &新增成员指定需求字段},
    {"HY-Ego/3100/引用内容需求字段/v1", &引用内容需求字段},
    {"HY-Ego/3100/引用内容路径字段/v1", &引用内容路径字段},
    {"HY-Ego/3100/复合分解来源字段/v1", &复合分解来源字段},
    {"HY-Ego/3100/复合分解来源类型/v1", &复合分解来源类型},
    {"HY-Ego/3100/复合父任务字段/v1", &复合父任务字段},
    {"HY-Ego/3100/复合父需求字段/v1", &复合父需求字段},
    {"HY-Ego/3100/复合结构概念字段/v1", &复合结构概念字段},
    {"HY-Ego/3100/复合择一约束字段/v1", &复合择一约束字段},
    {"HY-Ego/3100/复合所选分支字段/v1", &复合所选分支字段},
    {"HY-Ego/3100/复合子路径字段/v1", &复合子路径字段},
    {"HY-Ego/3100/复合子要求字段/v1", &复合子要求字段},
    {"HY-Ego/3100/服务取得实例登记字段/v1", &服务取得实例登记字段},
    {"HY-Ego/3100/服务取得实例来源字段/v1", &服务取得实例来源字段},
    {"HY-Ego/3100/服务取得实例记录类型/v1", &服务取得实例记录类型},
    {"HY-Ego/3100/实例原父目标类型/v1", &实例原父目标类型},
    {"HY-Ego/3100/实例格式字段/v1", &实例格式字段},
    {"HY-Ego/3100/实例父任务字段/v1", &实例父任务字段},
    {"HY-Ego/3100/实例目标槽字段/v1", &实例目标槽字段},
    {"HY-Ego/3100/实例根路径字段/v1", &实例根路径字段},
    {"HY-Ego/3100/实例主体字段/v1", &实例主体字段},
    {"HY-Ego/3100/实例父需求字段/v1", &实例父需求字段},
    {"HY-Ego/3100/实例原父目标字段/v1", &实例原父目标字段},
    {"HY-Ego/3100/实例人类概念字段/v1", &实例人类概念字段},
    {"HY-Ego/3100/实例需求身份概念字段/v1", &实例需求身份概念字段},
    {"HY-Ego/3100/实例完整内容概念字段/v1", &实例完整内容概念字段},
    {"HY-Ego/3100/实例需求字段/v1", &实例需求字段},
    {"HY-Ego/3100/实例复用指定字段/v1", &实例复用指定字段},
    {"HY-Ego/3100/所属实例记录字段/v1", &所属实例记录字段},
    {"HY-Ego/3100/词典归类来源字段/v1", &词典归类来源字段},
    {"HY-Ego/3100/词典归类来源类型/v1", &词典归类来源类型},
    {"HY-Ego/3100/词典归类用途字段/v1", &词典归类用途字段},
    {"HY-Ego/3100/词典归类Q字段/v1", &词典归类Q字段},
    {"HY-Ego/3100/词典归类组字段/v1", &词典归类组字段},
    {"HY-Ego/3100/词典归类行字段/v1", &词典归类行字段},
    {"HY-Ego/3100/词典归类W字段/v1", &词典归类W字段},
    {"HY-Ego/3100/词典归类N字段/v1", &词典归类N字段},
    {"HY-Ego/3100/前置归类来源字段/v1", &前置归类来源字段},
    {"HY-Ego/3100/前置归类来源类型/v1", &前置归类来源类型},
    {"HY-Ego/3100/前置归类定位字段/v1", &前置归类定位字段},
    {"HY-Ego/3100/前置归类文本字段/v1", &前置归类文本字段},
    {"HY-Ego/3100/前置归类语言字段/v1", &前置归类语言字段},
    {"HY-Ego/3100/前置归类说话者字段/v1", &前置归类说话者字段},
    {"HY-Ego/3100/前置归类自我字段/v1", &前置归类自我字段},
    {"HY-Ego/3100/前置归类场景字段/v1", &前置归类场景字段},
    {"HY-Ego/3100/前置归类词条字段/v1", &前置归类词条字段},
    {"HY-Ego/3100/前置归类会话字段/v1", &前置归类会话字段},
    {"HY-Ego/3100/前置归类范围字段/v1", &前置归类范围字段},
    {"HY-Ego/3100/前置归类正式范围字段/v1", &前置归类正式范围字段},
    {"HY-Ego/3100/同源原需求字段/v1", &同源原需求字段},
    {"HY-Ego/3100/现代场景后答来源字段/v1", &现代场景后答来源字段},
    {"HY-Ego/3100/现代场景后答来源类型/v1", &现代场景后答来源类型},
    {"HY-Ego/3100/后答原场景条目字段/v1", &后答原场景条目字段},
    {"HY-Ego/3100/后答首次采用字段/v1", &后答首次采用字段},
}};

std::vector<稳定编码> 需求结构固定节点组() {
    std::vector<稳定编码> 结果;
    结果.reserve(需求结构键.size() + 1);
    结果.push_back(需求树根节点);
    for (const auto& 键 : 需求结构键) 结果.push_back(*键.节点);
    return 结果;
}

bool 结构已初始化() {
    const auto 节点组=需求结构固定节点组();
    return std::all_of(节点组.begin(), 节点组.end(), [](稳定编码 节点) {
        return 有效(节点);
    });
}

bool 结构仍存在() {
    if (!结构已初始化()) return false;
    const auto 节点组=需求结构固定节点组();
    if (!std::all_of(节点组.begin(), 节点组.end(), 节点仍存在)) return false;
    const auto 根类型组 = 全局基础数据集.查询字段(
        需求树根节点, 节点类型字段);
    if (根类型组.size() != 1) return false;
    const auto* 根类型 = std::get_if<稳定编码>(&根类型组.front().内容);
    return 根类型 && *根类型 == 需求树根节点类型;
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 ? std::optional<稳定编码>{*目标} : std::nullopt;
}

std::optional<std::int64_t> 读取唯一I64字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return std::nullopt;
    const auto* I64 = std::get_if<std::int64_t>(&值->材料);
    return I64 ? std::optional<std::int64_t>{*I64} : std::nullopt;
}

std::vector<稳定编码> 读取多节点字段(稳定编码 节点, 稳定编码 字段) {
    std::vector<稳定编码> 结果;
    for (const auto& 关系 : 全局基础数据集.查询字段(节点, 字段)) {
        const auto* 目标 = std::get_if<稳定编码>(&关系.内容);
        if (目标) 结果.push_back(*目标);
    }
    std::sort(结果.begin(), 结果.end());
    结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
    return 结果;
}

bool 是活动状态值(std::int64_t 值) noexcept {
    return 值 >= static_cast<std::int64_t>(新需求活动状态::活动)
        && 值 <= static_cast<std::int64_t>(新需求活动状态::失活);
}

std::optional<新需求来源类型> 转换来源类型(std::int64_t 值) noexcept {
    if (值 == static_cast<std::int64_t>(新需求来源类型::本能定义)) {
        return 新需求来源类型::本能定义;
    }
    if (值 == static_cast<std::int64_t>(新需求来源类型::任务子目标)) {
        return 新需求来源类型::任务子目标;
    }
    if (值 == static_cast<std::int64_t>(新需求来源类型::外部服务要求)) return 新需求来源类型::外部服务要求;
    if (值 == static_cast<std::int64_t>(新需求来源类型::行动请求)) return 新需求来源类型::行动请求;
    if (值 == static_cast<std::int64_t>(新需求来源类型::同源对方需求)) return 新需求来源类型::同源对方需求;
    return std::nullopt;
}

std::vector<基础外部关系> 查询父需求关系(稳定编码 需求节点) {
    std::vector<基础外部关系> 结果;
    for (const auto& 关系 : 全局基础数据集.查询目标关系(
        需求节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 == 需求父子关系角色) 结果.push_back(关系);
    }
    return 结果;
}

std::vector<基础外部关系> 查询子需求关系(稳定编码 需求节点) {
    std::vector<基础外部关系> 结果;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        需求节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 == 需求父子关系角色) 结果.push_back(关系);
    }
    return 结果;
}

bool 是需求类型节点(稳定编码 节点) {
    const auto 类型 = 读取唯一节点字段(节点, 节点类型字段);
    return 类型 && *类型 == 需求节点类型;
}

bool 是列表项类型节点(稳定编码 节点) {
    const auto 类型 = 读取唯一节点字段(节点, 节点类型字段);
    return 类型 && *类型 == 需求列表项节点类型;
}

std::optional<新需求根角色> 转换根角色(std::int64_t 值) noexcept {
    if (值 == static_cast<std::int64_t>(新需求根角色::安全)) {
        return 新需求根角色::安全;
    }
    if (值 == static_cast<std::int64_t>(新需求根角色::服务)) {
        return 新需求根角色::服务;
    }
    return std::nullopt;
}

bool 目标相同(const 新需求目标定义& 左, const 新需求目标定义& 右) {
    return 左 == 右;
}

std::optional<新需求目标形式> 转换目标形式(std::int64_t 值) noexcept {
    if (值 == static_cast<std::int64_t>(新需求目标形式::值)) {
        return 新需求目标形式::值;
    }
    if (值 == static_cast<std::int64_t>(新需求目标形式::变化方向)) {
        return 新需求目标形式::变化方向;
    }
    return std::nullopt;
}

std::optional<新需求变化方向> 转换目标变化方向(std::int64_t 值) noexcept {
    if (值 == static_cast<std::int64_t>(新需求变化方向::增加)) {
        return 新需求变化方向::增加;
    }
    if (值 == static_cast<std::int64_t>(新需求变化方向::减少)) {
        return 新需求变化方向::减少;
    }
    return std::nullopt;
}

bool 目标形状合法(const 新需求目标定义& 目标) noexcept {
    if (目标.取值位置 != 特征取值位置::当前值 && 目标.取值位置 != 特征取值位置::历史不同值) return false;
    if (目标.取值位置 == 特征取值位置::历史不同值
        && (目标.目标形式 != 新需求目标形式::值 || 目标.引用内容定位 || 目标.新增成员来源见证)) return false;
    if(目标.新增成员来源见证) {
        const auto& c=*目标.新增成员来源见证;
        if(目标.引用内容定位||目标.目标形式!=新需求目标形式::值||目标.目标变化方向
            ||!有效(c.基准材料节点)||!有效(c.要求.源特征类型概念节点)
            ||(c.要求.指定被认知需求&&!c.要求.指定来源主体)
            ||(c.要求.指定来源主体&&!有效(*c.要求.指定来源主体))
            ||(c.要求.指定被认知需求&&!有效(*c.要求.指定被认知需求)))return false;
    }
    if (!有效(目标.目标特征类型概念节点)) return false;
    if(目标.引用内容定位)return 目标.目标形式==新需求目标形式::值
        &&目标.目标值域概念节点&&有效(*目标.目标值域概念节点)
        &&!目标.目标比较关系概念节点&&!目标.目标变化方向
        &&有效(目标.引用内容定位->引用需求节点)&&目标.引用内容定位->正式内容路径.size()<=1
        &&std::all_of(目标.引用内容定位->正式内容路径.begin(),目标.引用内容定位->正式内容路径.end(),[](auto n){return 有效(n);});
    if (目标.目标形式 == 新需求目标形式::值) {
        return 目标.目标值域概念节点.has_value()
            && 有效(*目标.目标值域概念节点)
            && 目标.目标比较关系概念节点.has_value()
            && 有效(*目标.目标比较关系概念节点)
            && !目标.目标变化方向.has_value();
    }
    if (目标.目标形式 == 新需求目标形式::变化方向) {
        return !目标.目标值域概念节点.has_value()
            && !目标.目标比较关系概念节点.has_value()
            && 目标.目标变化方向.has_value()
            && 转换目标变化方向(static_cast<std::int64_t>(
                *目标.目标变化方向)).has_value();
    }
    return false;
}

std::optional<新需求新增成员见证约束> 读取新增成员约束(稳定编码);
std::optional<新需求目标定义> 读取目标定义(稳定编码 节点) {
    const auto 特征类型 = 读取唯一节点字段(节点, 目标特征类型字段);
    const auto 形式值 = 读取唯一I64字段(节点, 目标形式字段);
    const auto 形式 = 形式值 ? 转换目标形式(*形式值) : std::nullopt;
    if (!特征类型 || !形式) return std::nullopt;

    新需求目标定义 目标;
    const auto 位置组 = 全局基础数据集.查询字段(节点, 目标取值位置字段);
    if (位置组.size() > 1) return {};
    if (!位置组.empty()) {
        const auto 值 = 读取唯一I64字段(节点, 目标取值位置字段);
        if (!值 || (*值 != 1 && *值 != 2)) return {};
        目标.取值位置 = static_cast<特征取值位置>(*值);
    }
    目标.新增成员来源见证=读取新增成员约束(节点);
    目标.目标特征类型概念节点 = *特征类型;
    目标.目标形式 = *形式;
    const auto 固定D=读取唯一节点字段(节点,引用内容需求字段);
    const auto 路径=读取多节点字段(节点,引用内容路径字段);
    if(路径.size()>1||(!固定D&&!路径.empty()))return {};
    if(固定D)目标.引用内容定位=新需求引用内容定位{*固定D,路径};
    const auto 值域组 = 全局基础数据集.查询字段(节点, 目标值域字段);
    const auto 关系组 = 全局基础数据集.查询字段(节点, 目标比较关系字段);
    const auto 方向组 = 全局基础数据集.查询字段(节点, 目标变化方向字段);
    if (值域组.size() > 1 || 关系组.size() > 1 || 方向组.size() > 1) {
        return std::nullopt;
    }
    if (!值域组.empty()) 目标.目标值域概念节点 = 读取唯一节点字段(
        节点, 目标值域字段);
    if (!关系组.empty()) 目标.目标比较关系概念节点 = 读取唯一节点字段(
        节点, 目标比较关系字段);
    if (!方向组.empty()) {
        const auto 方向值 = 读取唯一I64字段(节点, 目标变化方向字段);
        目标.目标变化方向 = 方向值
            ? 转换目标变化方向(*方向值) : std::nullopt;
    }
    return 目标形状合法(目标)
        ? std::optional<新需求目标定义>{目标} : std::nullopt;
}



std::optional<新需求信息> 读取需求信息(const 需求目标读取上下文& 上下文, 稳定编码 节点) {
    if (!结构已初始化()
        || 读取唯一节点字段(需求树根节点,节点类型字段) != 需求树根节点类型
        || !节点仍存在(节点) || !是需求类型节点(节点)) return {};
    const auto d = 读取需求完整物理(上下文, 节点);
    return d.执行域 == 新需求执行域::自我执行 ? std::optional{d} : std::nullopt;
}
std::optional<新需求列表项信息> 读取列表项信息(稳定编码 节点) {
    if (!结构已初始化()
        || 读取唯一节点字段(需求树根节点,节点类型字段) != 需求树根节点类型
        || !节点仍存在(节点) || !是列表项类型节点(节点)) {
        return std::nullopt;
    }
    const auto 成员 = 读取多节点字段(节点, 列表成员字段);
    if (成员.empty() || std::any_of(成员.begin(), 成员.end(), [](稳定编码 需求) {
        return !是需求类型节点(需求);
    })) {
        return std::nullopt;
    }

    新需求列表项信息 结果;
    结果.节点 = 节点;
    结果.需求节点组 = 成员;
    const auto 目标存在 = 读取唯一节点字段(节点, 目标存在字段);
    const auto 目标 = 读取目标定义(节点);
    if (!目标存在 || !目标) return std::nullopt;
    结果.目标存在节点 = *目标存在;
    结果.目标 = *目标;
    const auto 根角色组 = 全局基础数据集.查询字段(节点, 根角色字段);
    if (!根角色组.empty()) {
        if (根角色组.size() != 1 || 成员.size() != 1) return std::nullopt;
        const auto 根角色值 = 读取唯一I64字段(节点, 根角色字段);
        const auto 根角色 = 根角色值 ? 转换根角色(*根角色值) : std::nullopt;
        if (!根角色) return std::nullopt;
        结果.根角色 = *根角色;
        return 结果;
    }

    return 结果;
}

// 仅使用冻结schema与L1。概念比较持锁回调本段时，不得取得任何领域锁。
struct 需求物理读取失败 final {
    基础结构操作状态 原因;
    unsigned 诊断行=0;
    explicit 需求物理读取失败(基础结构操作状态 状态,
        const std::source_location& 位置=std::source_location::current()) noexcept
        : 原因(状态),诊断行(位置.line()) {}
};
void 要求需求物理(bool 成立,
    const std::source_location& 位置=std::source_location::current()) {
    if (!成立) throw 需求物理读取失败{基础结构操作状态::内部不一致,位置};
}
基础节点结构 读取需求物理节点(稳定编码 节点) {
    auto r = 全局基础数据集.查询完整节点结构(节点);
    if (r.状态 != 基础结构操作状态::已完成) throw 需求物理读取失败{r.状态};
    要求需求物理(r.结构 && r.结构->节点.编码 == 节点);
    return std::move(*r.结构);
}
std::array<稳定编码, 6> 需求目标字段键() {
    return {目标特征类型字段, 目标形式字段, 目标值域字段, 目标比较关系字段, 目标变化方向字段, 目标取值位置字段};
}
std::array<std::uint32_t, 6> 需求目标字段槽() {
    using namespace 先天特征类型槽;
    return {需求目标FT, 需求目标形式, 目标域, 目标比较, 目标方向, 需求目标取值位置};
}
bool 是F承载需求(const 基础节点结构& raw) {
    const 基础字段内容* marker = nullptr;
    for (const auto& f : raw.字段组) if (f.字段节点 == 需求目标承载格式字段) {
        要求需求物理(!marker); marker = &f.内容;
    }
    if (!marker) return false;
    const auto* v = std::get_if<基础值>(marker);
    const auto* n = v ? std::get_if<std::int64_t>(&v->材料) : nullptr;
    要求需求物理(n && *n == 2); return true;
}

// 只用于提议源：目标/来源/活动及父归属保持，权重由采用时的当前写集负责。
基础只读预期 构造需求提议源前提(const 基础联合节点快照& raw) {
    基础只读预期 out;
    out.节点组 = {raw.结构.节点, {需求权重字段}};
    基础只读字段集合预期 fields{raw.结构.节点.编码, {}, {需求权重字段}, {}};
    for (const auto& f : raw.结构.字段组)
        if (f.字段节点 != 需求权重字段) fields.字段组.push_back(f);
    out.字段集合组.push_back(std::move(fields));
    基础只读外部关系集合预期 parent{raw.结构.节点.编码, false,
        基础外部关系类型::父子, 需求父子关系角色, {}, {}};
    for (const auto& r : raw.入向外部关系组)
        if (r.类型 == parent.类型 && r.角色或顺序 == *parent.角色或顺序)
            parent.关系组.push_back(r);
    out.外部关系集合组.push_back(std::move(parent));
    return out;
}
bool 需求提议源未变(const 基础只读预期& p) {
    const auto s = 全局基础数据集.核验只读预期(p);
    if (s == 基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (s == 基础节点组追加状态::预期不符 || s == 基础节点组追加状态::节点不存在
        || s == 基础节点组追加状态::引用不存在) return false;
    要求需求物理(s == 基础节点组追加状态::已完成); return true;
}

// 仅为旧逻辑解码构造调用期投影。真实raw和保护永远不被此投影替换。
基础节点结构 投影需求目标实例(const 需求目标读取上下文& ctx, const 基础节点结构& raw,
    std::vector<基础联合节点快照>* 完整保护 = nullptr,bool 来源枚举读取 = false,
    const 基础只读预期* 提议源 = nullptr) {
    if (!是F承载需求(raw)) return raw;
    // 普通投影由槽组、各 F 的所有者分别加锁。末尾联合核同 D、类型根和每个 F，
    // 任一读据变化都须丢弃投影。来源枚举和提议源仍保留原跨项同步。
    std::unique_lock 特征同步(领域同步内部::存在特征互斥,std::defer_lock);
    if (来源枚举读取 || 提议源) 特征同步.lock();
    std::vector<基础联合节点快照> protect;
    if (提议源) {
        if (!需求提议源未变(*提议源)) throw 新需求目标定义核验状态::前提已变化;
    } else {
        const auto captured = 全局基础数据集.查询节点组完整结构({raw.节点.编码});
        if (captured.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        要求需求物理(captured.状态 == 基础结构操作状态::已完成 && captured.节点组.size() == 1);
        if (!captured.节点组.front().快照 || captured.节点组.front().快照->结构.字段组 != raw.字段组)
            throw 新需求目标定义核验状态::前提已变化;
        protect.push_back(*captured.节点组.front().快照);
    }
    const auto 合并来源读取保护 = [&](const std::vector<基础联合节点快照>& 组) {
        if (!并需求保护(protect, 组) || (完整保护 && !并需求保护(*完整保护, 组)))
            throw 新需求目标定义核验状态::前提已变化;
    };
    if (来源枚举读取) 合并来源读取保护(protect);
    const auto keys = 需求目标字段键(); const auto slots = 需求目标字段槽();
    std::set<稳定编码> used;
    基础节点结构 projected = raw;
    std::erase_if(projected.字段组, [](const auto& f) { return f.字段节点 == 需求目标承载格式字段; });
    std::array<先天特征类型槽结果,6> 槽组{};
    const auto 数 = std::ranges::any_of(raw.字段组,[](const auto& f){return f.字段节点==目标取值位置字段;})
        ? slots.size() : slots.size()-1;
    ctx.概念.读取先天特征类型槽组(std::span{slots}.first(数),std::span{槽组}.first(数));
    for (std::size_t i = 0; i < keys.size(); ++i) {
        auto it = std::find_if(projected.字段组.begin(), projected.字段组.end(), [&](const auto& f) { return f.字段节点 == keys[i]; });
        if (it == projected.字段组.end() && keys[i] == 目标取值位置字段) {
            projected.字段组.push_back({{}, raw.节点.编码, 目标取值位置字段, 基础值{std::int64_t{1}}});
            continue;
        }
        要求需求物理(it != projected.字段组.end()
            && std::count_if(raw.字段组.begin(), raw.字段组.end(), [&](const auto& f) { return f.字段节点 == keys[i]; }) == 1);
        const auto* F = std::get_if<稳定编码>(&it->内容);
        要求需求物理(F && 有效(*F) && used.insert(*F).second);
        const auto& root=槽组[i];
        if (root.状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
        if (root.状态 == 特征概念规则状态::前提已变化) throw 新需求目标定义核验状态::前提已变化;
        if (root.状态 == 特征概念规则状态::读取接口未装配 || root.状态 == 特征概念规则状态::值不存在)
            throw 新需求目标定义核验状态::依赖未就绪;
        if (来源枚举读取) {
            要求需求物理(root.状态 == 特征概念规则状态::已完成 && !root.完整保护组.empty());
            合并来源读取保护(root.完整保护组);
        }
        要求需求物理(root.状态 == 特征概念规则状态::已完成 && root.类型根);
        if (来源枚举读取) {
            // 先证明本F确属固定槽，再把实际值reader的未装配作为依赖，
            // 不能用值读取覆盖缺口掩盖稳定的F身份/类型错配。
            const auto head = ctx.特征.读取特征头保护(*F);
            if (head.状态 == 新特征头保护状态::资源失败) throw std::bad_alloc{};
            if (head.状态 == 新特征头保护状态::前提已变化 || head.状态 == 新特征头保护状态::特征不存在)
                throw 新需求目标定义核验状态::前提已变化;
            if (head.状态 == 新特征头保护状态::依赖未就绪) throw 新需求目标定义核验状态::依赖未就绪;
            要求需求物理(head.状态 == 新特征头保护状态::已读取 && head.信息 && !head.完整保护.empty());
            // 实际头先碰撞调用者预采批，再判断固定槽身份，避免瞬时变化被误判为稳定损坏。
            合并来源读取保护(head.完整保护);
            要求需求物理(head.信息->特征节点 == *F && head.信息->特征类型根 == *root.类型根
                && !head.信息->上级特征节点);
        }
        const auto read = ctx.特征.读取特征完整保护(*F);
        if (read.状态 == 新特征完整读取状态::资源失败) throw std::bad_alloc{};
        if (read.状态 == 新特征完整读取状态::前提已变化) throw 新需求目标定义核验状态::前提已变化;
        if (read.状态 == 新特征完整读取状态::特征不存在) throw 新需求目标定义核验状态::前提已变化;
        if (read.状态 == 新特征完整读取状态::依赖未就绪) throw 新需求目标定义核验状态::依赖未就绪;
        if (来源枚举读取 && read.状态 == 新特征完整读取状态::已读取 && read.信息)
            合并来源读取保护(read.信息->完整保护组);
        要求需求物理(read.状态 == 新特征完整读取状态::已读取 && read.信息
            && read.信息->特征.节点 == *F && read.信息->特征类型根 == *root.类型根
            && !read.信息->特征.上级特征节点);
        const auto own = std::find_if(read.信息->完整保护组.begin(), read.信息->完整保护组.end(), [&](const auto& p) { return p.结构.节点.编码 == *F; });
        要求需求物理(own != read.信息->完整保护组.end());
        std::size_t holders = 0;
        for (const auto& f : own->入向字段组) if (std::find(keys.begin(), keys.end(), f.字段节点) != keys.end()) {
            要求需求物理(f.所属节点 == raw.节点.编码 && f.字段节点 == keys[i]); ++holders;
        }
        要求需求物理(holders == 1);
        if (!来源枚举读取 && (!并需求保护(protect, root.完整保护组) || !并需求保护(protect, read.信息->完整保护组)))
            throw 新需求目标定义核验状态::前提已变化;
        if (!read.信息->特征.当前值) projected.字段组.erase(it);
        else std::visit([&](const auto& v) {
            using T = std::decay_t<decltype(v)>;
            if constexpr (std::is_same_v<T, std::int64_t>) it->内容 = 基础值{v};
            else it->内容 = v;
        }, *read.信息->特征.当前值);
    }
    if (!需求内容保护未变(protect) || (提议源 && !需求提议源未变(*提议源)))
        throw 新需求目标定义核验状态::前提已变化;
    if (!来源枚举读取 && 完整保护 && !并需求保护(*完整保护, protect)) throw 新需求目标定义核验状态::前提已变化;
    return projected;
}

struct 需求物理游标 final {
    const 基础节点结构& 结构;
    std::set<稳定编码> 已读;
    std::vector<const 基础字段内容*> 内容组(稳定编码 字段) {
        要求需求物理(已读.insert(字段).second);
        std::vector<const 基础字段内容*> r;
        for (const auto& f : 结构.字段组) {
            要求需求物理(f.所属节点 == 结构.节点.编码);
            if (f.字段节点 == 字段) r.push_back(&f.内容);
        }
        return r;
    }
    std::optional<稳定编码> 引用(稳定编码 字段, bool 必填 = true) {
        const auto r = 内容组(字段);
        要求需求物理(r.size() <= 1 && (!必填 || !r.empty()));
        if (r.empty()) return {};
        const auto* p = std::get_if<稳定编码>(r.front());
        要求需求物理(p && 有效(*p)); return *p;
    }
    std::optional<std::int64_t> 数值(稳定编码 字段, bool 必填 = true) {
        const auto r = 内容组(字段);
        要求需求物理(r.size() <= 1 && (!必填 || !r.empty()));
        if (r.empty()) return {};
        const auto* p = std::get_if<基础值>(r.front());
        const auto* n = p ? std::get_if<std::int64_t>(&p->材料) : nullptr;
        要求需求物理(n != nullptr); return *n;
    }
    std::vector<稳定编码> 引用组(稳定编码 字段) {
        std::vector<稳定编码> r;
        for (const auto* v : 内容组(字段)) {
            const auto* p = std::get_if<稳定编码>(v);
            要求需求物理(p && 有效(*p)); r.push_back(*p);
        }
        std::sort(r.begin(), r.end());
        要求需求物理(std::adjacent_find(r.begin(), r.end()) == r.end()); return r;
    }
    新需求目标定义 目标() {
        新需求目标定义 r;
        if (const auto 位置 = 数值(目标取值位置字段, false)) {
            要求需求物理(*位置 == 1 || *位置 == 2);
            r.取值位置 = static_cast<特征取值位置>(*位置);
        }
        const auto cw=引用(目标新增成员见证字段,false);
        if(cw)r.新增成员来源见证=读取新增成员约束(结构.节点.编码);
        r.目标特征类型概念节点 = *引用(目标特征类型字段);
        const auto 形式 = 转换目标形式(*数值(目标形式字段));
        要求需求物理(形式.has_value()); r.目标形式 = *形式;
        r.目标值域概念节点 = 引用(目标值域字段, false);
        r.目标比较关系概念节点 = 引用(目标比较关系字段, false);
        const auto 固定D=引用(引用内容需求字段,false);
        const auto 路径=引用组(引用内容路径字段);
        要求需求物理(路径.size()<=1&&(固定D||路径.empty()));
        if(固定D)r.引用内容定位=新需求引用内容定位{*固定D,路径};
        const auto 方向 = 数值(目标变化方向字段, false);
        if (方向) { r.目标变化方向 = 转换目标变化方向(*方向); 要求需求物理(r.目标变化方向.has_value()); }
        要求需求物理(目标形状合法(r)); return r;
    }
    void 完成() const {
        for (const auto& f : 结构.字段组) 要求需求物理(已读.contains(f.字段节点));
    }
};
std::optional<新需求新增成员见证约束> 解码新增成员约束值(稳定编码 节点) {
    const auto raw=读取需求物理节点(节点);需求物理游标 v{raw,{}};
    要求需求物理(v.引用(节点类型字段)==新增成员见证类型
        &&v.数值(新增成员格式字段)==1&&v.数值(新增成员来源种类字段)==1);
    新需求新增成员见证约束 r;
    r.要求.源特征类型概念节点=*v.引用(新增成员源类型字段);
    r.基准材料节点=*v.引用(新增成员基准字段);
    r.要求.指定来源主体=v.引用(新增成员指定主体字段,false);
    r.要求.指定被认知需求=v.引用(新增成员指定需求字段,false);v.完成();
    要求需求物理(!r.要求.指定被认知需求||r.要求.指定来源主体);
    const auto 登记=全局基础数据集.查询字段(需求树根节点,新增成员见证登记字段);
    要求需求物理(std::count_if(登记.begin(),登记.end(),[&](const auto& f){
        const auto* p=std::get_if<稳定编码>(&f.内容);return p&&*p==节点;
    })==1);
    return r;
}
std::optional<新需求新增成员见证约束> 读取新增成员约束(稳定编码 节点) {
    const auto f=全局基础数据集.查询字段(节点,目标新增成员见证字段);
    要求需求物理(f.size()<=1);if(f.empty())return {};
    const auto* p=std::get_if<稳定编码>(&f.front().内容);要求需求物理(p&&有效(*p));
    return 解码新增成员约束值(*p);
}

基础联合节点快照 取得服务实例物理保护(稳定编码 节点,std::vector<基础联合节点快照>& 保护) {
    const auto r=全局基础数据集.查询节点组完整结构({节点});
    if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1
        &&r.节点组.front().查询节点==节点);
    // 节点被并发删除属内部世界的正常变化，不是结构损坏。
    if(!r.节点组.front().快照.has_value())throw 新需求目标定义核验状态::前提已变化;
    要求需求物理(r.节点组.front().快照->结构.节点.编码==节点);
    const auto& n=*r.节点组.front().快照;
    if(!并需求保护(保护,{n}))throw 新需求目标定义核验状态::前提已变化;
    return n;
}

void 追加服务取得原父目标快照字段(std::vector<基础组内初始字段>& 字段,
    稳定编码 父需求,const 新需求完整目标& g,std::vector<基础联合节点快照>& 保护) {
    try {
    (void)取得服务实例物理保护(父需求,保护);
    const auto& t=g.目标;
    const auto refs=全局基础数据集.查询字段(父需求,目标新增成员见证字段);
    要求需求物理(refs.size()<=1);
    if(t.新增成员来源见证.has_value()!=!refs.empty())throw 新服务取得目标实例状态::前提已变化;
    字段.push_back({目标存在字段,g.目标存在节点});
    字段.push_back({目标特征类型字段,t.目标特征类型概念节点});
    字段.push_back({目标形式字段,基础值{static_cast<std::int64_t>(t.目标形式)}});
    if(t.目标值域概念节点)字段.push_back({目标值域字段,*t.目标值域概念节点});
    if(t.目标比较关系概念节点)字段.push_back({目标比较关系字段,*t.目标比较关系概念节点});
    if(t.目标变化方向)字段.push_back({目标变化方向字段,基础值{static_cast<std::int64_t>(*t.目标变化方向)}});
    字段.push_back({目标取值位置字段,基础值{static_cast<std::int64_t>(t.取值位置)}});
    if(t.引用内容定位) {
        字段.push_back({引用内容需求字段,t.引用内容定位->引用需求节点});
        for(const auto FT:t.引用内容定位->正式内容路径)字段.push_back({引用内容路径字段,FT});
    }
    if(!refs.empty()) {
        const auto* cw=std::get_if<稳定编码>(&refs.front().内容);要求需求物理(cw&&有效(*cw));
        (void)取得服务实例物理保护(*cw,保护);
        if(解码新增成员约束值(*cw)!=t.新增成员来源见证)throw 新服务取得目标实例状态::前提已变化;
        (void)取得服务实例物理保护(t.新增成员来源见证->基准材料节点,保护);
        字段.push_back({目标新增成员见证字段,*cw});
    }
    if(!需求内容保护未变(保护))throw 新服务取得目标实例状态::前提已变化;
    } catch(新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::前提已变化)throw 新服务取得目标实例状态::前提已变化;
        throw;
    }
}

新服务取得目标实例信息 解码服务取得实例记录物理(稳定编码 R,std::vector<基础联合节点快照>& 保护) {
    const auto raw=取得服务实例物理保护(R,保护);需求物理游标 c{raw.结构,{}};
    要求需求物理(c.引用(节点类型字段)==服务取得实例记录类型&&c.数值(实例格式字段)==1
        &&raw.入向外部关系组.empty()&&raw.出向外部关系组.empty());
    新服务取得目标实例信息 out;out.出生记录=R;
    out.键.父取得任务=*c.引用(实例父任务字段);out.键.目标槽类型=*c.引用(实例目标槽字段);
    out.键.服务对象=*c.引用(实例主体字段);
    const auto paths=c.内容组(实例根路径字段);要求需求物理(paths.size()==1);
    const auto* bv=std::get_if<基础值>(paths.front());
    const auto* path=bv ? std::get_if<std::vector<std::uint64_t>>(&bv->材料) : nullptr;
    要求需求物理(path&&path->empty());
    out.父需求=*c.引用(实例父需求字段);const auto original=*c.引用(实例原父目标字段);
    out.人类概念=*c.引用(实例人类概念字段);out.需求身份概念=*c.引用(实例需求身份概念字段);
    out.完整内容概念=*c.引用(实例完整内容概念字段);out.需求节点=*c.引用(实例需求字段);
    const auto reuse=c.数值(实例复用指定字段);要求需求物理(reuse==0||reuse==1);c.完成();
    out.复用指定已有需求=reuse==1;
    const auto saved=取得服务实例物理保护(original,保护);需求物理游标 v{saved.结构,{}};
    要求需求物理(v.引用(节点类型字段)==实例原父目标类型&&v.引用(所属实例记录字段)==R
        &&saved.入向外部关系组.empty()&&saved.出向外部关系组.empty());
    out.原父目标.目标存在节点=*v.引用(目标存在字段);out.原父目标.目标=v.目标();v.完成();
    要求需求物理(std::count_if(saved.入向字段组.begin(),saved.入向字段组.end(),[&](const auto& f){
        return f.所属节点==R&&f.字段节点==实例原父目标字段;})==1);
    if(out.原父目标.目标.新增成员来源见证) {
        const auto cw=读取唯一节点字段(original,目标新增成员见证字段);要求需求物理(cw.has_value());
        (void)取得服务实例物理保护(*cw,保护);
        (void)取得服务实例物理保护(out.原父目标.目标.新增成员来源见证->基准材料节点,保护);
    }
    const auto d=取得服务实例物理保护(out.需求节点,保护);
    需求物理游标 dc{d.结构,{}};
    要求需求物理(dc.引用(节点类型字段)==需求节点类型&&dc.引用(需求主体字段)==out.键.服务对象
        &&dc.数值(需求执行域字段)==static_cast<std::int64_t>(新需求执行域::被认知));
    const auto sources=dc.引用组(服务取得实例来源字段);
    要求需求物理(std::binary_search(sources.begin(),sources.end(),R));
    要求需求物理(读取唯一节点字段(需求树根节点,节点类型字段)==需求树根节点类型);
    const auto count=[&](const auto& fields,稳定编码 owner,稳定编码 key,稳定编码 target) {
        return std::count_if(fields.begin(),fields.end(),[&](const auto& f){
            const auto* p=std::get_if<稳定编码>(&f.内容);
            return f.所属节点==owner&&f.字段节点==key&&p&&*p==target;});
    };
    要求需求物理(count(raw.入向字段组,需求树根节点,服务取得实例登记字段,R)==1
        &&count(raw.入向字段组,original,所属实例记录字段,R)==1
        &&count(d.结构.字段组,out.需求节点,服务取得实例来源字段,R)==1
        &&count(raw.入向字段组,out.需求节点,服务取得实例来源字段,R)==1
        &&count(d.入向字段组,R,实例需求字段,out.需求节点)==1
        &&count(d.入向字段组,需求树根节点,被认知需求登记字段,out.需求节点)==1
        &&count(d.结构.字段组,out.需求节点,节点类型字段,需求节点类型)==1
        &&count(d.结构.字段组,out.需求节点,需求主体字段,out.键.服务对象)==1);
    for(const auto& f:raw.入向字段组)if(f.字段节点==服务取得实例登记字段||f.字段节点==服务取得实例来源字段)
        要求需求物理((f.字段节点==服务取得实例登记字段&&f.所属节点==需求树根节点)
            ||(f.字段节点==服务取得实例来源字段&&f.所属节点==out.需求节点));
    for(const auto& f:saved.入向字段组)if(f.字段节点==实例原父目标字段)要求需求物理(f.所属节点==R);
    for(const auto& f:raw.入向字段组)if(f.字段节点==所属实例记录字段)要求需求物理(f.所属节点==original);
    return out;
}

void 核验服务取得D来源物理(const 基础节点结构& raw,std::vector<基础联合节点快照>& 保护) {
    std::set<稳定编码> seen;
    for(const auto& f:raw.字段组)if(f.字段节点==服务取得实例来源字段) {
        const auto* ref=std::get_if<稳定编码>(&f.内容);
        要求需求物理(ref&&有效(*ref)&&seen.insert(*ref).second);
        const auto record=解码服务取得实例记录物理(*ref,保护);
        要求需求物理(record.需求节点==raw.节点.编码);
    }
}

新需求复合分解来源 解码复合来源(const 基础节点结构& 结构) {
    需求物理游标 c{结构, {}};
    要求需求物理(c.引用(节点类型字段)==复合分解来源类型);
    新需求复合分解来源 来源;
    来源.父任务节点=*c.引用(复合父任务字段);来源.父需求节点=*c.引用(复合父需求字段);
    来源.父目标存在节点=*c.引用(目标存在字段);来源.父目标=c.目标();
    来源.结构概念节点=*c.引用(复合结构概念字段);
    来源.择一约束节点=c.引用(复合择一约束字段,false);来源.所选分支概念=c.引用(复合所选分支字段,false);
    来源.子目标内容路径=c.引用组(复合子路径字段);来源.子目标要求概念=*c.引用(复合子要求字段);c.完成();
    if(是存在归属分解(来源))
        要求需求物理(!来源.子目标内容路径.empty()&&!来源.择一约束节点&&!来源.所选分支概念);
    else 要求需求物理(来源.子目标内容路径.size()==1&&来源.父目标.引用内容定位
        &&来源.择一约束节点.has_value()==来源.所选分支概念.has_value());
    return 来源;
}
基础组内新节点 构造词典归类来源记录(const 新词典归类需求来源& 来源) {
    基础组内新节点 记录;
    记录.字段组 = {{节点类型字段, 词典归类来源类型},
        {词典归类用途字段, 基础值{static_cast<std::int64_t>(来源.用途)}},
        {词典归类Q字段, 来源.材料Q}, {词典归类组字段, 来源.材料组},
        {词典归类行字段, 来源.行节点}, {词典归类W字段, 来源.词条W},
        {词典归类N字段, 来源.词条N}};
    return 记录;
}

新词典归类需求来源 读取词典归类来源记录(稳定编码 节点) {
    const auto 结构 = 读取需求物理节点(节点);
    需求物理游标 c{结构, {}};
    要求需求物理(c.引用(节点类型字段) == 词典归类来源类型);
    新词典归类需求来源 来源;
    来源.用途 = static_cast<新词典归类需求来源用途>(*c.数值(词典归类用途字段));
    要求需求物理(来源.用途 == 新词典归类需求来源用途::词条挂接
        || 来源.用途 == 新词典归类需求来源用途::中心词归类);
    来源.材料Q = *c.引用(词典归类Q字段);
    来源.材料组 = *c.引用(词典归类组字段);
    来源.行节点 = *c.引用(词典归类行字段);
    来源.词条W = *c.引用(词典归类W字段);
    来源.词条N = *c.引用(词典归类N字段);
    c.完成();
    return 来源;
}

bool 前置归类来源形状合法(const 新前置词条归类需求来源& 来源) {
    const auto& p = 来源.输入;
    for (const auto n : {p.来源.接收消息节点, p.前置来源节点, p.固定文本材料,
        p.语言节点, p.来源人类节点, p.自我存在节点, p.现实根场景, 来源.词条})
        if (!有效(n)) return false;
    return p.正式原文范围 && 有效(*p.正式原文范围)
        && !p.公开宿主会话.empty() && p.来源.原文起点 <= 来源.起始标量
        && 来源.起始标量 < 来源.结束标量 && 来源.结束标量 <= p.来源.原文终点;
}

基础组内新节点 构造前置归类来源记录(const 新前置词条归类需求来源& 来源) {
    const auto& p = 来源.输入;
    基础组内新节点 记录;
    记录.字段组 = {{节点类型字段, 前置归类来源类型},
        {首次接收消息字段, p.来源.接收消息节点}, {前置归类定位字段, p.前置来源节点},
        {前置归类文本字段, p.固定文本材料}, {前置归类语言字段, p.语言节点},
        {前置归类说话者字段, p.来源人类节点}, {前置归类自我字段, p.自我存在节点},
        {前置归类场景字段, p.现实根场景}, {前置归类词条字段, 来源.词条},
        {前置归类正式范围字段, *p.正式原文范围},
        {前置归类会话字段, 基础值{p.公开宿主会话}},
        {首次接收路径字段, 基础值{p.来源.根出现路径}},
        {前置归类范围字段, 基础值{std::vector<std::uint64_t>{
            p.来源.原文起点, p.来源.原文终点, 来源.起始标量, 来源.结束标量}}}};
    return 记录;
}

新前置词条归类需求来源 读取前置归类来源记录(稳定编码 节点) {
    const auto 结构 = 读取需求物理节点(节点);
    需求物理游标 c{结构, {}};
    要求需求物理(c.引用(节点类型字段) == 前置归类来源类型);
    新前置词条归类需求来源 来源;
    auto& p = 来源.输入;
    p.来源.接收消息节点 = *c.引用(首次接收消息字段);
    p.前置来源节点 = *c.引用(前置归类定位字段);
    p.固定文本材料 = *c.引用(前置归类文本字段);
    p.语言节点 = *c.引用(前置归类语言字段);
    p.来源人类节点 = *c.引用(前置归类说话者字段);
    p.自我存在节点 = *c.引用(前置归类自我字段);
    p.现实根场景 = *c.引用(前置归类场景字段);
    来源.词条 = *c.引用(前置归类词条字段);
    p.正式原文范围 = c.引用(前置归类正式范围字段);
    const auto 唯一材料 = [&](稳定编码 字段) -> const 基础值& {
        const auto 组 = c.内容组(字段);
        要求需求物理(组.size() == 1);
        const auto* 值 = std::get_if<基础值>(组.front());
        要求需求物理(值 != nullptr);
        return *值;
    };
    p.公开宿主会话 = std::get<std::string>(唯一材料(前置归类会话字段).材料);
    p.来源.根出现路径 = std::get<std::vector<std::int64_t>>(唯一材料(首次接收路径字段).材料);
    const auto& 范围 = std::get<std::vector<std::uint64_t>>(唯一材料(前置归类范围字段).材料);
    要求需求物理(范围.size() == 4);
    p.来源.原文起点 = 范围[0]; p.来源.原文终点 = 范围[1];
    来源.起始标量 = 范围[2]; 来源.结束标量 = 范围[3];
    要求需求物理(前置归类来源形状合法(来源));
    c.完成();
    return 来源;
}

bool 部分需求目标形状合法(const 新部分服务要求目标& t) {
    if (t.取值位置 != 特征取值位置::当前值 && t.取值位置 != 特征取值位置::历史不同值) return false;
    if (t.取值位置 == 特征取值位置::历史不同值 && t.目标形式 == 新需求目标形式::变化方向) return false;
    for(const auto& n:{t.目标存在节点,t.目标特征类型概念节点,t.目标值域概念节点,t.目标比较关系概念节点})if(n&&!有效(*n))return false;
    if(t.目标形式&&*t.目标形式!=新需求目标形式::值&&*t.目标形式!=新需求目标形式::变化方向)return false;
    if(t.目标变化方向&&!转换目标变化方向(static_cast<std::int64_t>(*t.目标变化方向)))return false;
    if(t.目标变化方向&&(t.目标值域概念节点||t.目标比较关系概念节点))return false;
    if(t.目标形式==新需求目标形式::值&&t.目标变化方向)return false;
    if(t.目标形式==新需求目标形式::变化方向&&(t.目标值域概念节点||t.目标比较关系概念节点))return false;
    return true;
}
std::optional<新需求完整目标> 投影已知需求目标(const 新部分服务要求目标& t) {
    if(!部分需求目标形状合法(t)||!t.目标存在节点||!t.目标特征类型概念节点||!t.目标形式)return {};
    新需求目标定义 g{*t.目标特征类型概念节点,*t.目标形式,t.目标值域概念节点,t.目标比较关系概念节点,t.目标变化方向};
    g.取值位置 = t.取值位置;
    if(!目标形状合法(g))return {};
    return 新需求完整目标{*t.目标存在节点,g};
}
新部分服务要求目标 转已知需求目标(const 新需求完整目标& t) {
    return {t.目标存在节点,t.目标.目标特征类型概念节点,t.目标.目标形式,t.目标.目标值域概念节点,t.目标.目标比较关系概念节点,t.目标.目标变化方向,t.目标.取值位置};
}
新需求治理信息 解码需求治理物理(const 需求目标读取上下文& 上下文,
    const 基础节点结构& 原始结构, bool 仅迁移旧形状 = false,
    std::vector<基础联合节点快照>* 完整保护 = nullptr,bool 来源枚举读取 = false,
    const 基础只读预期* 提议源 = nullptr) {
    const auto 结构 = 投影需求目标实例(上下文, 原始结构,完整保护,来源枚举读取,提议源);
    需求物理游标 c{结构, {}};
    要求需求物理(c.引用(节点类型字段) == 需求节点类型);
    新需求治理信息 d;
    d.节点 = 结构.节点.编码;
    const auto 主体 = c.引用(需求主体字段, !仅迁移旧形状);
    const auto 域 = c.数值(需求执行域字段, !仅迁移旧形状);
    要求需求物理(主体.has_value() == 域.has_value());
    if (主体) {
        要求需求物理(*域 == 1 || *域 == 2);
        d.需求主体存在节点 = *主体;
        d.执行域 = static_cast<新需求执行域>(*域);
    }
    const auto 理解 = c.引用(认知理解字段, false);
    const auto 确认 = c.引用(认知内容确认字段, false);
    const auto 要求 = c.引用(认知来源要求字段, false);
    const auto 首次消息 = c.引用(首次接收消息字段, false);
    const auto 首次含义 = c.引用(首次采用含义字段, false);
    const auto 首次范围 = c.内容组(首次接收范围字段);
    const auto 首次路径 = c.内容组(首次接收路径字段);
    const auto 请求消息=c.引用(行动请求消息字段,false),请求含义=c.引用(行动请求含义字段,false);
    const auto 原需求=c.引用(行动请求原需求字段,false),请求人类=c.引用(行动请求人类字段,false);
    const auto 受话者=c.引用(行动请求受话者字段,false);
    const auto 请求发生=c.引用(行动请求发生状态字段,false);
    const auto 请求范围=c.内容组(行动请求范围字段),请求路径=c.内容组(行动请求路径字段);
    if(请求消息||请求含义||原需求||请求人类||受话者||请求发生||!请求范围.empty()||!请求路径.empty()) {
        要求需求物理(请求消息&&请求含义&&原需求&&请求人类&&受话者&&请求范围.size()==1&&请求路径.size()==1);
        const auto* r=std::get_if<基础值>(请求范围.front());
        const auto* p=std::get_if<基础值>(请求路径.front());
        const auto* range=r?std::get_if<std::vector<std::uint64_t>>(&r->材料):nullptr;
        const auto* path=p?std::get_if<std::vector<std::int64_t>>(&p->材料):nullptr;
        要求需求物理(range&&range->size()==2&&range->front()<range->back()&&path&&!path->empty()
            &&std::all_of(path->begin(),path->end(),[](auto n){return n>=0;}));
        d.行动请求来源=新行动请求承接来源{{{*请求消息,range->front(),range->back(),*path},*请求含义},*原需求,*请求人类,*受话者,请求发生};
    }
    if (首次消息 || 首次含义 || !首次范围.empty() || !首次路径.empty()) {
        要求需求物理(首次消息 && 首次含义 && 首次范围.size()==1 && 首次路径.size()==1);
        const auto* 范围材料=std::get_if<基础值>(首次范围.front());
        const auto* 路径材料=std::get_if<基础值>(首次路径.front());
        const auto* 范围 = 范围材料 ? std::get_if<std::vector<std::uint64_t>>(&范围材料->材料) : nullptr;
        const auto* 路径 = 路径材料 ? std::get_if<std::vector<std::int64_t>>(&路径材料->材料) : nullptr;
        要求需求物理(范围&&范围->size()==2&&范围->front()<范围->back()&&路径
            &&(路径->empty() ? 范围->front()==0
                : std::all_of(路径->begin(),路径->end(),[](auto n){return n>=0;})));
        d.首次接收认知来源=新接收认知来源{{*首次消息,范围->front(),范围->back(),*路径},*首次含义};
    }
    const auto 场景需求确认版本组 = c.引用组(场景需求确认版本字段);
    const auto 场景后答 = c.内容组(场景后答首次来源字段);
    const auto 现代后答 = c.引用(现代场景后答来源字段,false);
    要求需求物理(场景需求确认版本组.empty() || !场景后答.empty());
    if (!场景后答.empty()) {
        要求需求物理(场景后答.size()==1);
        const auto* 材料=std::get_if<基础值>(场景后答.front());
        const auto* v=材料 ? std::get_if<std::vector<std::uint64_t>>(&材料->材料) : nullptr;
        要求需求物理(v && v->size()==16 && std::all_of(v->begin(),v->begin()+12,[](auto n){return n!=0;})
            && (*v)[12]<(*v)[13] && (*v)[12]<=(*v)[14] && (*v)[14]<(*v)[15] && (*v)[15]<=(*v)[13]);
        d.场景后答首次来源=新场景后答首次来源{{(*v)[0]},{(*v)[1]},{(*v)[2]},{(*v)[3]},
            {(*v)[4]},{(*v)[5]},{(*v)[6]},{(*v)[7]},{(*v)[8]},{(*v)[9]},{(*v)[10]},{(*v)[11]},
            (*v)[12],(*v)[13],(*v)[14],(*v)[15]};
        要求需求物理(d.执行域==新需求执行域::被认知);
    }
    if (现代后答) {
        要求需求物理(d.执行域==新需求执行域::被认知 && !d.首次接收认知来源
            && !d.场景后答首次来源 && *现代后答!=d.节点);
        std::vector<基础联合节点快照> 局部保护;
        const auto 来源快照=取得服务实例物理保护(*现代后答,完整保护 ? *完整保护 : 局部保护);
        需求物理游标 读源{来源快照.结构,{}};
        要求需求物理(读源.引用(节点类型字段)==现代场景后答来源类型);
        const auto 条目=*读源.引用(后答原场景条目字段);
        const auto A=*读源.引用(后答首次采用字段);
        读源.完成();
        要求需求物理(条目!=A && 条目!=*现代后答 && A!=*现代后答 && 条目!=d.节点 && A!=d.节点);
        const auto& 入向=来源快照.入向字段组;
        要求需求物理(std::ranges::count(入向,现代场景后答来源字段,&基础字段关系::字段节点)==1
            && std::ranges::any_of(入向,[&](const auto& f) {
                return f.字段节点==现代场景后答来源字段 && f.所属节点==d.节点
                    && f.内容==基础字段内容{*现代后答};
            }));
        d.现代场景后答首次来源=新现代场景后答首次来源{条目,A};
    }
    const auto 发布场景 = c.引用(集合发布场景字段, false);
    const auto 发布动作 = c.引用(集合发布动作字段, false);
    const auto 首状态 = c.引用(需求首次发布首状态字段, false);
    要求需求物理(!首状态 || (发布场景 && 发布动作));
    if (首状态) (void)读取需求物理节点(*首状态);
    要求需求物理(发布场景.has_value() == 发布动作.has_value());
    if (发布场景) {
        要求需求物理(d.执行域 == 新需求执行域::被认知);
        (void)读取需求物理节点(*发布场景);
        (void)读取需求物理节点(*发布动作);
    }
    if (理解 || 确认 || 要求) {
        要求需求物理(理解 && 确认);
        d.认知来源 = 新需求认知来源{*理解, *确认, 要求};
    }
    const auto 阶段=c.数值(需求信息完善阶段字段,false);
    const auto 答案信息=c.引用(补问答案信息字段,false);
    const auto 答案来源=c.数值(补问答案来源字段,false);
    要求需求物理(答案信息.has_value()==答案来源.has_value());
    if(答案信息) {
        要求需求物理(*答案来源==static_cast<std::int64_t>(新补问答案来源::消息转换)
            ||*答案来源==static_cast<std::int64_t>(新补问答案来源::自我写入));
        d.补问答案=新补问需求答案{*答案信息,static_cast<新补问答案来源>(*答案来源)};
    }
    d.目标形式内容来源=c.引用(目标形式内容来源字段,false);
    d.目标栏内容来源=c.引用(目标栏内容来源字段,false);
    d.需求信息来源=c.引用(需求信息来源字段,false);
    const auto 认知采用 = c.引用(首次主体采用字段,false);
    const auto 认知消息 = c.引用(首次主体认知消息字段,false);
    要求需求物理(认知采用.has_value() == 认知消息.has_value());
    if (认知采用) {
        要求需求物理(d.首次接收认知来源 && d.执行域 == 新需求执行域::被认知);
        d.首次主体来源 = 新同窗需求主体来源{*认知采用,*认知消息};
    }
    const auto 目标存在 = c.引用(目标存在字段, false);
    if(阶段) {
        要求需求物理(d.执行域==新需求执行域::被认知&&(*阶段==1||*阶段==2));
        d.信息完善阶段=static_cast<新需求信息完善阶段>(*阶段);
        新部分服务要求目标 t;t.目标存在节点=目标存在;t.目标特征类型概念节点=c.引用(目标特征类型字段,false);
        if(const auto f=c.数值(目标形式字段,false)){t.目标形式=转换目标形式(*f);要求需求物理(t.目标形式.has_value());}
        t.目标值域概念节点=c.引用(目标值域字段,false);t.目标比较关系概念节点=c.引用(目标比较关系字段,false);
        if(const auto f=c.数值(目标变化方向字段,false)){t.目标变化方向=转换目标变化方向(*f);要求需求物理(t.目标变化方向.has_value());}
        if (const auto 位置 = c.数值(目标取值位置字段, false)) {
            要求需求物理(*位置 == 1 || *位置 == 2);
            t.取值位置 = static_cast<特征取值位置>(*位置);
        }
        要求需求物理(部分需求目标形状合法(t));d.已知目标=t;d.完整目标=投影已知需求目标(t);
    } else if (目标存在) d.完整目标 = 新需求完整目标{*目标存在, c.目标()};
    const auto 活动 = *c.数值(活动状态字段); d.权重 = *c.数值(需求权重字段);
    要求需求物理(是活动状态值(活动) && d.权重 >= 0);
    d.活动状态 = static_cast<新需求活动状态>(活动);
    const auto 根 = c.数值(根角色字段, false), 来源 = c.数值(来源类型字段, false);
    d.来源承接节点 = c.引用(来源承接字段, false);
    d.同源原需求节点 = c.引用(同源原需求字段, false);
    d.服务要求确认组 = c.引用组(服务要求确认字段);
    d.服务需求取得执行节点 = c.引用(服务需求取得执行字段, false);
    d.外部要求节点 = c.引用(外部服务要求字段, false);
    const auto 复合=c.引用(复合分解来源字段,false);
    if (复合) {
        const auto 来源结构 = 完整保护
            ? 取得服务实例物理保护(*复合, *完整保护).结构
            : 读取需求物理节点(*复合);
        d.复合来源 = 解码复合来源(来源结构);
    }
    const auto 实例来源=c.引用组(服务取得实例来源字段);
    (void)c.引用组(词典归类来源字段);
    (void)c.引用组(前置归类来源字段);
    if(!实例来源.empty()) {
        要求需求物理(d.执行域==新需求执行域::被认知);
        std::vector<基础联合节点快照> 保护;
        核验服务取得D来源物理(原始结构,保护);
        if(!需求内容保护未变(保护))throw 新需求目标定义核验状态::前提已变化;
        if(完整保护&&!并需求保护(*完整保护,保护))throw 新需求目标定义核验状态::前提已变化;
    }
    if (d.服务需求取得执行节点) {
        要求需求物理(!d.服务要求确认组.empty());
        (void)读取需求物理节点(*d.服务需求取得执行节点);
    }
    c.完成();
    const auto 父 = 查询父需求关系(d.节点);
    if (d.执行域 == 新需求执行域::被认知) {
        要求需求物理(!d.行动请求来源&&!d.复合来源&&(!d.完整目标||(!d.完整目标->目标.引用内容定位&&!d.完整目标->目标.新增成员来源见证)));
        要求需求物理(!(d.首次接收认知来源&&d.认知来源)&&!d.补问答案);
        // 首次接收认知的D也可经补问答案补字段（5170 §2.2），不再要求出生时目标完整。
        if(d.首次接收认知来源)要求需求物理(阶段.has_value());
        if(d.需求信息来源)要求需求物理(d.首次接收认知来源.has_value());
        if(d.场景后答首次来源)要求需求物理(阶段 && d.完整目标 && !d.首次接收认知来源 && !d.认知来源);
        if(d.现代场景后答首次来源)要求需求物理(阶段.has_value());
        if(!阶段){要求需求物理(d.完整目标&&d.认知来源);d.信息完善阶段=新需求信息完善阶段::已完善;d.已知目标=转已知需求目标(*d.完整目标);}
        // 信息完善阶段按必需字段是否全部确定由owner维护（R110）：已完善⇔目标完整。
        if(d.信息完善阶段==新需求信息完善阶段::已完善)要求需求物理(d.完整目标.has_value());
        else 要求需求物理(!d.认知来源);
        要求需求物理(!根 && !来源 && !d.来源承接节点 && !d.同源原需求节点
            && !d.外部要求节点 && d.服务要求确认组.empty() && !d.服务需求取得执行节点
            && d.权重 == 0 && 父.empty() && 查询子需求关系(d.节点).empty());
        return d;
    }
    要求需求物理(!d.认知来源&&!d.首次接收认知来源&&!d.目标形式内容来源&&!d.目标栏内容来源&&!d.需求信息来源);
    if (根) {
        d.根角色 = 转换根角色(*根);
        要求需求物理(d.根角色 && d.完整目标 && !d.外部要求节点 && !来源 && !d.来源承接节点
            && d.服务要求确认组.empty() && !d.服务需求取得执行节点 && 父.empty());
        要求需求物理(d.节点 == (*d.根角色 == 新需求根角色::服务 ? 服务根需求节点 : 安全根需求节点));
    } else {
        要求需求物理(来源.has_value()); d.来源类型 = 转换来源类型(*来源);
        要求需求物理(d.来源类型 && 父.size() == 1 && 父.front().目标节点 == d.节点
            && 有效(父.front().源节点) && 父.front().源节点 != d.节点);
        d.父需求节点 = 父.front().源节点;
        要求需求物理((*d.来源类型 == 新需求来源类型::任务子目标) == d.来源承接节点.has_value());
        if (d.来源类型 == 新需求来源类型::外部服务要求)
            要求需求物理(d.外部要求节点
                && d.完整目标 && d.服务要求确认组.size() == 1);
        else 要求需求物理(d.完整目标 && !d.外部要求节点);
        要求需求物理(d.服务要求确认组.empty() || d.来源类型 != 新需求来源类型::本能定义);
    }
    要求需求物理((d.来源类型==新需求来源类型::行动请求)==d.行动请求来源.has_value());
    要求需求物理((d.来源类型==新需求来源类型::同源对方需求)==d.同源原需求节点.has_value());
    if(d.同源原需求节点) {
        要求需求物理(*d.同源原需求节点 != d.节点 && d.完整目标 && !d.复合来源
            && d.服务要求确认组.empty() && !d.服务需求取得执行节点);
        const auto& 定位=d.完整目标->目标.引用内容定位;
        if(定位)要求需求物理(定位->引用需求节点==*d.同源原需求节点 && 定位->正式内容路径.empty());
    }
    if(d.完整目标&&d.完整目标->目标.新增成员来源见证)
        要求需求物理(!d.根角色&&!d.行动请求来源&&!d.复合来源&&!d.外部要求节点
            &&d.服务要求确认组.empty()&&!d.服务需求取得执行节点
            &&d.来源类型==新需求来源类型::任务子目标&&d.来源承接节点&&d.父需求节点);
    if(d.行动请求来源)要求需求物理(!d.根角色&&d.执行域==新需求执行域::自我执行
        &&d.需求主体存在节点==d.行动请求来源->受请求者节点&&d.完整目标&&!阶段
        &&!d.外部要求节点&&d.服务要求确认组.empty()&&!d.服务需求取得执行节点
        &&!d.来源承接节点&&!d.复合来源&&!d.完整目标->目标.引用内容定位);
    if(d.完整目标&&d.完整目标->目标.引用内容定位) {
        要求需求物理(!d.根角色&&!d.外部要求节点&&d.服务要求确认组.empty()&&!d.服务需求取得执行节点);
    }
    要求需求物理(!d.补问答案||(d.复合来源&&!是存在归属分解(*d.复合来源)));
    if(d.复合来源&&是存在归属分解(*d.复合来源)) {
        const auto& s=*d.复合来源;
        要求需求物理(d.完整目标&&!d.完整目标->目标.引用内容定位
            &&d.来源类型==新需求来源类型::任务子目标&&d.父需求节点==s.父需求节点
            &&d.来源承接节点==s.父任务节点&&d.完整目标->目标.目标形式==新需求目标形式::值
            &&!s.子目标内容路径.empty()&&d.完整目标->目标.目标特征类型概念节点==s.子目标内容路径.back()
            &&d.完整目标->目标.目标值域概念节点==s.子目标要求概念);
    } else if(d.复合来源) {
        const auto& s=*d.复合来源;
        要求需求物理(!d.补问答案||(d.完整目标&&d.完整目标->目标.引用内容定位
            &&d.完整目标->目标.引用内容定位->正式内容路径.size()==1));
        要求需求物理(d.完整目标&&d.完整目标->目标.引用内容定位
            &&d.来源类型==新需求来源类型::任务子目标&&d.父需求节点==s.父需求节点
            &&d.来源承接节点==s.父任务节点&&s.父目标.引用内容定位
            &&d.完整目标->目标存在节点==s.父目标存在节点
            &&d.完整目标->目标.引用内容定位->引用需求节点==s.父目标.引用内容定位->引用需求节点
            &&d.完整目标->目标.引用内容定位->正式内容路径==s.子目标内容路径
            &&d.完整目标->目标.目标值域概念节点==s.子目标要求概念
            &&s.结构概念节点==s.父目标.目标值域概念节点);
    }
    return d;
}
新需求信息 投影完整需求(const 新需求治理信息& d) {
    要求需求物理(d.完整目标.has_value());
    return 需求内部::投影已具目标(d);
}
新需求信息 解码需求物理(const 需求目标读取上下文& 上下文, const 基础节点结构& 结构) {
    return 投影完整需求(解码需求治理物理(上下文, 结构));
}
新需求治理信息 读取需求治理物理(const 需求目标读取上下文& 上下文, 稳定编码 节点) {
    return 解码需求治理物理(上下文, 读取需求物理节点(节点));
}
新需求信息 读取需求完整物理(const 需求目标读取上下文& 上下文, 稳定编码 节点) {
    return 解码需求物理(上下文, 读取需求物理节点(节点));
}
新需求列表项信息 解码需求列表物理(const 基础节点结构& 结构) {
    需求物理游标 c{结构, {}};
    要求需求物理(c.引用(节点类型字段) == 需求列表项节点类型);
    新需求列表项信息 l;
    l.节点 = 结构.节点.编码; l.目标存在节点 = *c.引用(目标存在字段); l.目标 = c.目标();
    const auto 根 = c.数值(根角色字段, false);
    if (根) { l.根角色 = 转换根角色(*根); 要求需求物理(l.根角色.has_value()); }
    l.需求节点组 = c.引用组(列表成员字段); c.完成();
    要求需求物理(!l.需求节点组.empty() && (!根 || l.需求节点组.size() == 1)); return l;
}
std::vector<稳定编码> 读取需求根登记物理() {
    std::vector<基础联合节点快照> 保护;
    const auto 根快照=取得服务实例物理保护(需求树根节点,保护);
    需求物理游标 c{根快照.结构, {}};
    要求需求物理(c.引用(节点类型字段) == 需求树根节点类型);
    要求需求物理(有效(安全根需求节点) && 有效(服务根需求节点) && 安全根需求节点 != 服务根需求节点);
    要求需求物理(c.引用(安全根登记字段) == 安全根需求节点
        && c.引用(服务根登记字段) == 服务根需求节点);
    auto 列表 = c.引用组(需求列表项字段);
    (void)c.引用组(被认知需求登记字段);
    (void)c.引用组(新增成员见证登记字段);
    const auto 实例组=c.引用组(服务取得实例登记字段);
    要求需求物理(c.数值(需求归属格式字段) == 1);
    c.完成();
    std::set<稳定编码> 类型全集;
    for(const auto& f:全局基础数据集.查询目标字段(服务取得实例记录类型,节点类型字段))
        要求需求物理(类型全集.insert(f.所属节点).second);
    要求需求物理(std::vector<稳定编码>(类型全集.begin(),类型全集.end())==实例组);
    std::set<std::tuple<稳定编码,稳定编码,std::vector<稳定编码>,稳定编码>> 实例键组;
    std::set<稳定编码> 快照组;
    for(const auto R:实例组) {
        const auto i=解码服务取得实例记录物理(R,保护);
        要求需求物理(实例键组.emplace(i.键.父取得任务,i.键.目标槽类型,i.键.正式根路径,i.键.服务对象).second);
        const auto saved=读取唯一节点字段(R,实例原父目标字段);要求需求物理(saved&&快照组.insert(*saved).second);
    }
    std::set<稳定编码> 快照类型全集;
    for(const auto& f:全局基础数据集.查询目标字段(实例原父目标类型,节点类型字段))
        要求需求物理(快照类型全集.insert(f.所属节点).second);
    要求需求物理(快照类型全集==快照组);
    // 枚举范围由本函数自身的根快照负责，不再隐含借用局部R解码的保护。
    if(!实例组.empty()) {
        要求需求物理(!保护.empty());
        if(!需求内容保护未变(保护))throw 新需求目标定义核验状态::前提已变化;
    }
    return 列表;
}
稳定编码 核验需求列表物理(const 需求目标读取上下文& 上下文, const 新需求信息& d,
    std::vector<基础联合节点快照>* 保护 = nullptr) {
    if (保护) {
        const auto 节点 = 取得服务实例物理保护(d.节点, *保护);
        std::vector<基础字段关系> 反查;
        for (const auto& f : 节点.入向字段组) if (f.字段节点 == 列表成员字段) 反查.push_back(f);
        要求需求物理(反查.size() == 1 && 反查.front().内容 == 基础字段内容{d.节点});
        const auto 列表 = 取得服务实例物理保护(反查.front().所属节点, *保护);
        const auto l = 解码需求列表物理(列表.结构);
        要求需求物理(l.目标存在节点 == d.目标存在节点 && l.目标 == d.目标 && l.根角色 == d.根角色
            && std::binary_search(l.需求节点组.begin(), l.需求节点组.end(), d.节点));
        const auto 根 = 取得服务实例物理保护(需求树根节点, *保护);
        需求物理游标 c{根.结构, {}};
        要求需求物理(c.引用(节点类型字段) == 需求树根节点类型
            && c.数值(需求归属格式字段) == 1
            && c.引用(安全根登记字段) == 安全根需求节点
            && c.引用(服务根登记字段) == 服务根需求节点);
        const auto 登记 = c.引用组(需求列表项字段);
        要求需求物理(std::binary_search(登记.begin(), 登记.end(), l.节点));
        std::size_t 次数 = 0;
        for (const auto& f : 列表.入向字段组) if (f.字段节点 == 需求列表项字段) {
            要求需求物理(f.所属节点 == 需求树根节点 && f.内容 == 基础字段内容{l.节点});
            ++次数;
        }
        要求需求物理(次数 == 1);
        for (const auto 成员 : l.需求节点组) {
            if (成员 == d.节点) continue;
            const auto n = 取得服务实例物理保护(成员, *保护);
            const auto m = 投影完整需求(解码需求治理物理(上下文, n.结构, false, 保护));
            要求需求物理(m.目标存在节点 == l.目标存在节点 && m.目标 == l.目标 && m.根角色 == l.根角色);
        }
        return l.节点;
    }
    const auto 反查 = 全局基础数据集.查询字段引用节点结构(d.节点, 列表成员字段);
    if (反查.状态 != 基础结构操作状态::已完成) throw 需求物理读取失败{反查.状态};
    要求需求物理(反查.引用字段组.size() == 1 && 反查.来源节点组.size() == 1);
    const auto l = 解码需求列表物理(反查.来源节点组.front());
    const auto& f = 反查.引用字段组.front();
    要求需求物理(f.所属节点 == l.节点 && f.字段节点 == 列表成员字段
        && std::get_if<稳定编码>(&f.内容) && std::get<稳定编码>(f.内容) == d.节点);
    要求需求物理(l.目标存在节点 == d.目标存在节点 && l.目标 == d.目标 && l.根角色 == d.根角色
        && std::binary_search(l.需求节点组.begin(), l.需求节点组.end(), d.节点));
    const auto 登记 = 读取需求根登记物理();
    要求需求物理(std::binary_search(登记.begin(), 登记.end(), l.节点));
    const auto 回指 = 全局基础数据集.查询字段引用节点结构(l.节点, 需求列表项字段);
    if (回指.状态 != 基础结构操作状态::已完成) throw 需求物理读取失败{回指.状态};
    要求需求物理(回指.引用字段组.size() == 1
        && 回指.引用字段组.front().所属节点 == 需求树根节点);
    for (const auto 成员 : l.需求节点组) {
        const auto m = 成员 == d.节点 ? d : 读取需求完整物理(上下文, 成员);
        要求需求物理(m.目标存在节点 == l.目标存在节点 && m.目标 == l.目标 && m.根角色 == l.根角色);
    }
    return l.节点;
}

// 双根引用和列表成员只使用组内引用，整组交给同一个结构追加入口。
struct 待建根材料 final {
    基础组内节点引用 需求, 列表项;
};

待建根材料 准备根材料(基础节点组追加请求& 组, 新需求根角色 角色, const 新根需求定义& 定义) {
    const auto 目标字段 = [&](稳定编码 类型) {
        基础组内新节点 项;
        项.字段组 = {
            {节点类型字段, 类型},
            {根角色字段, 基础值{static_cast<std::int64_t>(角色)}},
            {目标存在字段, 定义.目标存在节点},
            {目标特征类型字段, 定义.目标.目标特征类型概念节点},
            {目标形式字段, 基础值{static_cast<std::int64_t>(定义.目标.目标形式)}},
            {目标取值位置字段, 基础值{static_cast<std::int64_t>(定义.目标.取值位置)}}
        };
        if (定义.目标.目标值域概念节点)
            项.字段组.push_back({目标值域字段, *定义.目标.目标值域概念节点});
        if (定义.目标.目标比较关系概念节点)
            项.字段组.push_back({目标比较关系字段, *定义.目标.目标比较关系概念节点});
        if (定义.目标.目标变化方向)
            项.字段组.push_back({目标变化方向字段, 基础值{static_cast<std::int64_t>(*定义.目标.目标变化方向)}});
        return 项;
    };
    const 基础组内节点引用 需求{组.新节点组.size()};
    auto 根 = 目标字段(需求节点类型);
    根.字段组.push_back({需求主体字段, 定义.目标存在节点});
    根.字段组.push_back({需求执行域字段, 基础值{static_cast<std::int64_t>(新需求执行域::自我执行)}});
    根.字段组.push_back({需求权重字段, 基础值{定义.初始权重}});
    根.字段组.push_back({活动状态字段, 基础值{static_cast<std::int64_t>(新需求活动状态::活动)}});
    组.新节点组.push_back(std::move(根));
    const 基础组内节点引用 列表项{组.新节点组.size()};
    auto 项 = 目标字段(需求列表项节点类型);
    项.字段组.push_back({列表成员字段, 需求});
    组.新节点组.push_back(std::move(项));
    return {需求, 列表项};
}

std::optional<稳定编码> 取得特征类型根(
    稳定编码 概念节点, const 概念_特征类& 服务) {
    const auto 关系 = 服务.比较单特征概念(概念节点, 概念节点);
    if (关系.状态 != 特征概念规则状态::已完成 || !关系.特征类型根) {
        return std::nullopt;
    }
    return 关系.特征类型根;
}

bool 比较关系适用于目标(
    const 二次特征概念信息& 比较关系,
    稳定编码 特征类型,
    稳定编码 目标值域,
    const 概念_特征类& 特征概念服务) {
    return 比较关系适用纯判据(比较关系,特征类型,目标值域,[&](稳定编码 C) {
        return 特征概念服务.读取所属类型根概念(C);
    });
}

enum class 准确值目标位置 : std::uint8_t {
    低于 = 1,
    命中 = 2,
    高于 = 3,
    域外但无单一方向 = 4
};

struct 准确值定位结果 final {
    bool 结构有效 = false;
    准确值目标位置 位置 = 准确值目标位置::域外但无单一方向;
    std::optional<std::int64_t> 准确差异;
    // CONCEPT-INFO-MEMBERSHIP R-1：存在引用值的归属无法判定（认知不足），位置无效。
    bool 认知不足 = false, 前提已变化 = false;
    std::vector<存在概念认知缺口> 认知缺口组;
};

std::int64_t 饱和差(std::int64_t 目标, std::int64_t 当前) noexcept {
    const auto 最大 = (std::numeric_limits<std::int64_t>::max)();
    const auto 最小 = (std::numeric_limits<std::int64_t>::min)();
    if (当前 < 0 && 目标 > 最大 + 当前) {
        return (std::numeric_limits<std::int64_t>::max)();
    }
    if (当前 > 0 && 目标 < 最小 + 当前) {
        return (std::numeric_limits<std::int64_t>::min)();
    }
    return 目标 - 当前;
}

bool I64命中区间(std::int64_t 值,
    const std::vector<特征概念I64闭区间>& 区间组) noexcept {
    return std::any_of(区间组.begin(), 区间组.end(), [&](const auto& 区间) {
        return 区间.下界 <= 值 && 值 <= 区间.上界;
    });
}

准确值定位结果 定位准确值(
    const 新特征准确值& 当前值,
    const 特征概念信息& 目标概念,
    const 新_特征值类& 特征值服务,
    const 新_存在类& 存在服务) {
    准确值定位结果 结果;
    if (目标概念.材料类型 == 特征概念材料物理类型::I64标量) {
        const auto* 当前I64 = std::get_if<std::int64_t>(&当前值);
        const auto* 区间组 = std::get_if<std::vector<特征概念I64闭区间>>(
            &目标概念.值域);
        if (!当前I64 || !区间组 || 区间组->empty()) return 结果;
        结果.结构有效 = true;
        if (I64命中区间(*当前I64, *区间组)) {
            结果.位置 = 准确值目标位置::命中;
            结果.准确差异 = 0;
        } else if (*当前I64 < 区间组->front().下界) {
            结果.位置 = 准确值目标位置::低于;
            结果.准确差异 = 饱和差(区间组->front().下界, *当前I64);
        } else if (*当前I64 > 区间组->back().上界) {
            结果.位置 = 准确值目标位置::高于;
            结果.准确差异 = 饱和差(区间组->back().上界, *当前I64);
        } else {
            结果.位置 = 准确值目标位置::域外但无单一方向;
        }
        return 结果;
    }

    const auto* 当前节点 = std::get_if<稳定编码>(&当前值);
    if (!当前节点 || !有效(*当前节点)) return 结果;
    if (目标概念.材料类型 == 特征概念材料物理类型::存在节点引用) {
        const auto* 引用域 = std::get_if<特征概念存在引用值域>(
            &目标概念.值域);
        if (!引用域 || !存在服务.是存在节点(*当前节点)
            || !存在服务.是存在概念节点(引用域->存在概念节点)) {
            return 结果;
        }
        // CONCEPT-INFO-MEMBERSHIP：属于为命中，不属于为域外；未知是认知不足，不是未满足。
        const auto 判定 = 存在服务.比较存在与概念信息(*当前节点, 引用域->存在概念节点);
        if (判定.状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
        if (判定.状态 == 特征概念规则状态::前提已变化) { 结果.结构有效 = true; 结果.前提已变化 = true; return 结果; }
        if (判定.状态 != 特征概念规则状态::已完成) return 结果;
        结果.结构有效 = true;
        if (判定.归属 == 特征成员概念归属::未知) {
            结果.认知不足 = true;
            结果.认知缺口组 = 判定.认知缺口组;
            return 结果;
        }
        结果.位置 = 判定.归属 == 特征成员概念归属::属于
            ? 准确值目标位置::命中 : 准确值目标位置::域外但无单一方向;
        return 结果;
    }
    const auto 当前信息 = 特征值服务.获取特征值(*当前节点);
    if (!当前信息) return 结果;

    if (std::holds_alternative<特征概念全材料值域>(目标概念.值域)) {
        结果.结构有效 = true;
        结果.位置 = 准确值目标位置::命中;
        return 结果;
    }
    if (const auto* 枚举 = std::get_if<std::vector<稳定编码>>(&目标概念.值域)) {
        结果.结构有效 = true;
        结果.位置 = std::binary_search(枚举->begin(), 枚举->end(), *当前节点)
            ? 准确值目标位置::命中 : 准确值目标位置::域外但无单一方向;
        return 结果;
    }
    const auto* 结构域 = std::get_if<特征概念结构化I64值域>(&目标概念.值域);
    const auto* 当前分量 = std::get_if<std::vector<std::int64_t>>(&当前信息->材料);
    if (!结构域 || !当前分量 || 当前分量->size() != 结构域->分量.size()) {
        return 结果;
    }
    结果.结构有效 = true;
    结果.位置 = 准确值目标位置::命中;
    for (std::size_t i = 0; i < 当前分量->size(); ++i) {
        if (!I64命中区间((*当前分量)[i], 结构域->分量[i].值域)) {
            结果.位置 = 准确值目标位置::域外但无单一方向;
            break;
        }
    }
    return 结果;
}

bool 关系接受位置(
    二次特征结果域种类 关系, 准确值目标位置 位置) noexcept {
    switch (关系) {
    case 二次特征结果域种类::任意:
        return true;
    case 二次特征结果域种类::小于:
    case 二次特征结果域种类::低于参照值域:
        return 位置 == 准确值目标位置::低于;
    case 二次特征结果域种类::小于等于:
        return 位置 == 准确值目标位置::低于
            || 位置 == 准确值目标位置::命中;
    case 二次特征结果域种类::等于:
    case 二次特征结果域种类::包含于参照值域:
        return 位置 == 准确值目标位置::命中;
    case 二次特征结果域种类::大于等于:
        return 位置 == 准确值目标位置::高于
            || 位置 == 准确值目标位置::命中;
    case 二次特征结果域种类::大于:
    case 二次特征结果域种类::高于参照值域:
        return 位置 == 准确值目标位置::高于;
    case 二次特征结果域种类::不包含于参照值域:
        return 位置 != 准确值目标位置::命中;
    }
    return false;
}

enum class 所需方向 : std::uint8_t { 无 = 0, 增加 = 1, 减少 = 2, 冲突 = 3 };

所需方向 关系所需方向(
    二次特征结果域种类 关系, 准确值目标位置 位置) noexcept {
    if (关系接受位置(关系, 位置)) return 所需方向::无;
    switch (关系) {
    case 二次特征结果域种类::小于:
    case 二次特征结果域种类::小于等于:
    case 二次特征结果域种类::低于参照值域:
        return 所需方向::减少;
    case 二次特征结果域种类::等于:
    case 二次特征结果域种类::包含于参照值域:
        if (位置 == 准确值目标位置::低于) return 所需方向::增加;
        if (位置 == 准确值目标位置::高于) return 所需方向::减少;
        return 所需方向::冲突;
    case 二次特征结果域种类::大于:
    case 二次特征结果域种类::大于等于:
    case 二次特征结果域种类::高于参照值域:
        return 所需方向::增加;
    case 二次特征结果域种类::任意:
        return 所需方向::无;
    case 二次特征结果域种类::不包含于参照值域:
        return 所需方向::冲突;
    }
    return 所需方向::冲突;
}

所需方向 合并方向(所需方向 左, 所需方向 右) noexcept {
    if (左 == 所需方向::无) return 右;
    if (右 == 所需方向::无 || 左 == 右) return 左;
    return 所需方向::冲突;
}

struct 需求权重修改项 final {
    稳定编码 字段关系;
    std::int64_t 原权重;
    std::int64_t 新权重;
};

enum class 需求权重写入状态 : std::uint8_t {
    成功 = 1,
    资源失败 = 2,
    回滚失败 = 3
};

bool 追加需求权重修改(
    稳定编码 需求节点,
    std::int64_t 新权重,
    std::vector<需求权重修改项>& 修改组) {
    if (新权重 < 0) return false;
    const auto 字段组 = 全局基础数据集.查询字段(需求节点, 需求权重字段);
    if (字段组.size() != 1) return false;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return false;
    const auto* 原权重 = std::get_if<std::int64_t>(&值->材料);
    if (!原权重 || *原权重 < 0) return false;
    if (*原权重 != 新权重) {
        修改组.push_back({字段组.front().编码, *原权重, 新权重});
    }
    return true;
}

bool 构建子树权重修改(
    const 需求目标读取上下文& 上下文,
    稳定编码 父需求节点,
    std::int64_t 父权重,
    const std::optional<std::pair<稳定编码, 新需求活动状态>>& 活动状态覆盖,
    std::set<稳定编码>& 已访问,
    std::vector<需求权重修改项>& 修改组) {
    auto 子关系组 = 查询子需求关系(父需求节点);
    std::sort(子关系组.begin(), 子关系组.end(), [](const auto& 左, const auto& 右) {
        return 左.目标节点 < 右.目标节点;
    });
    if (std::adjacent_find(子关系组.begin(), 子关系组.end(),
            [](const auto& 左, const auto& 右) {
                return 左.目标节点 == 右.目标节点;
            }) != 子关系组.end()) {
        return false;
    }

    struct 子需求材料 final {
        稳定编码 节点;
        新需求活动状态 活动状态;
        std::int64_t 新权重 = 0;
    };
    std::vector<子需求材料> 子需求组;
    子需求组.reserve(子关系组.size());
    std::size_t 参与数量 = 0;
    for (const auto& 关系 : 子关系组) {
        if (关系.源节点 != 父需求节点 || !已访问.insert(关系.目标节点).second) {
            return false;
        }
        const auto 子需求 = std::optional{读取需求治理物理(上下文, 关系.目标节点)};
        if (子需求->根角色 || !子需求->父需求节点
            || *子需求->父需求节点 != 父需求节点) {
            return false;
        }
        auto 活动状态 = 子需求->活动状态;
        if (活动状态覆盖 && 活动状态覆盖->first == 关系.目标节点) {
            活动状态 = 活动状态覆盖->second;
        }
        if (活动状态 != 新需求活动状态::失活) ++参与数量;
        子需求组.push_back({关系.目标节点, 活动状态, 0});
    }

    const auto 基础份额 = 参与数量 == 0
        ? 0 : 父权重 / static_cast<std::int64_t>(参与数量);
    auto 余数 = 参与数量 == 0
        ? 0 : 父权重 % static_cast<std::int64_t>(参与数量);
    for (auto& 子需求 : 子需求组) {
        if (子需求.活动状态 != 新需求活动状态::失活) {
            子需求.新权重 = 基础份额;
            if (余数 > 0) {
                ++子需求.新权重;
                --余数;
            }
        }
        if (!追加需求权重修改(子需求.节点, 子需求.新权重, 修改组)
            || !构建子树权重修改(上下文, 子需求.节点, 子需求.新权重,
                活动状态覆盖, 已访问, 修改组)) {
            return false;
        }
    }
    return true;
}

需求权重写入状态 应用需求权重修改(
    const std::vector<需求权重修改项>& 修改组) noexcept {
    std::size_t 已应用数量 = 0;
    for (; 已应用数量 < 修改组.size(); ++已应用数量) {
        const auto& 修改 = 修改组[已应用数量];
        if (!全局基础数据集.修改字段值(
                修改.字段关系, 基础值{修改.新权重})) {
            bool 回滚成功 = true;
            while (已应用数量 > 0) {
                --已应用数量;
                const auto& 已应用 = 修改组[已应用数量];
                if (!全局基础数据集.修改字段值(
                        已应用.字段关系, 基础值{已应用.原权重})) {
                    回滚成功 = false;
                }
            }
            return 回滚成功
                ? 需求权重写入状态::资源失败
                : 需求权重写入状态::回滚失败;
        }
    }
    return 需求权重写入状态::成功;
}

} // namespace

新_需求类::新_需求类(
    新_特征值类& 特征值服务,
    新_存在类& 存在服务,
    新_特征类& 特征服务,
    概念_特征类& 特征概念服务,
    概念_二次特征类& 二次特征概念服务,
    概念_存在类& 存在概念服务) noexcept
    : 特征值服务_(特征值服务),
      存在服务_(存在服务),
      特征服务_(特征服务),
      特征概念服务_(特征概念服务),
      二次特征概念服务_(二次特征概念服务),
      存在概念服务_(存在概念服务) {}

bool 新_需求类::绑定关联检查通知(
    const void* 所有者, std::function<void()> 通知) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (!所有者 || !通知) return false;
        if (关联检查通知所有者_) return 关联检查通知所有者_ == 所有者;
        关联检查通知_ = std::move(通知);
        关联检查通知所有者_ = 所有者;
        return true;
    } catch (...) { return false; }
}

void 新_需求类::解除关联检查通知(const void* 所有者) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (!所有者 || 关联检查通知所有者_ != 所有者) return;
        关联检查通知_ = {};
        关联检查通知所有者_ = nullptr;
    } catch (...) {}
}

bool 新_需求类::绑定需求就绪通知(
    const void* 所有者, std::function<void(稳定编码)> 通知) noexcept {
    try {
        std::lock_guard 锁(需求就绪通知互斥_);
        if (!所有者 || !通知) return false;
        if (需求就绪通知所有者_) return 需求就绪通知所有者_ == 所有者;
        需求就绪通知_ = std::move(通知);
        需求就绪通知所有者_ = 所有者;
        return true;
    } catch (...) { return false; }
}

void 新_需求类::解除需求就绪通知(const void* 所有者) noexcept {
    try {
        std::lock_guard 锁(需求就绪通知互斥_);
        if (!所有者 || 需求就绪通知所有者_ != 所有者) return;
        需求就绪通知_ = {};
        需求就绪通知所有者_ = nullptr;
    } catch (...) {}
}

// 调用者不持需求owner锁；投递期间持端口互斥，解除绑定等待在途投递结束。
void 新_需求类::发出需求就绪通知(稳定编码 需求节点) noexcept {
    try {
        std::lock_guard 锁(需求就绪通知互斥_);
        if (需求就绪通知_) 需求就绪通知_(需求节点);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"发出需求就绪通知", L"端口互斥或投递发生工程故障。");
    }
}

新被认知需求信息更新结果 新_需求类::更新被认知需求信息(const 新被认知需求信息更新请求& q) noexcept {
    auto 结果 = 更新被认知需求信息内部(q);
    if (结果.状态 == 新需求操作状态::已修改) 发出需求就绪通知(q.需求节点);
    return 结果;
}

void 新_需求类::装配主体需求特征类型(稳定编码 类型) noexcept {
    if(有效(主体需求特征类型_)&&类型!=主体需求特征类型_)
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"装配主体需求特征类型",L"不得替换已装配的需求特征类型");
    主体需求特征类型_=类型;
}
// 5380 §3.5：被认知需求的主体须有一个顶层“需求”特征（无当前值）；已有则无变化。未装配类型（非生产装配）时不处理。
// 在需求owner锁外调用（存在owner自行加锁）；与D出生不在同一原子发布内，失败时D不出生。
新需求操作状态 新_需求类::确保主体需求特征(稳定编码 E) noexcept {
    using S=新需求操作状态;
    try {
        if(!有效(主体需求特征类型_))return S::无变化;
        if(!存在服务_.是存在节点(E))return S::目标存在不合法;
        const auto 找=[&]()->std::optional<稳定编码> {
            const auto e=存在服务_.获取存在(E);
            if(!e)throw std::logic_error("recognized demand subject unreadable");
            std::optional<稳定编码> found;
            for(const auto F:e->特征节点组) {
                const auto f=特征服务_.获取特征(F);
                const auto t=f ? 特征服务_.捕获特征匹配定义(f->特征概念节点) : std::nullopt;
                if(!f||!t)throw std::logic_error("subject feature unreadable");
                if(t->特征类型根!=主体需求特征类型_)continue;
                if(found||f->上级特征节点)throw std::logic_error("subject demand feature not unique or not top level");
                found=F;
            }
            return found;
        };
        if(找())return S::无变化;
        const auto add=存在服务_.添加无当前值特征(E,主体需求特征类型_);
        if(add.状态==新存在操作状态::资源失败)return S::资源失败;
        if(add.状态!=新存在操作状态::已完成){
            if(找())return S::无变化; // 并发已建
            return S::前提已变化;
        }
        if(!找())throw std::logic_error("subject demand feature readback missing");
        return S::已修改;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(const std::exception& e){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确保主体需求特征",L"主体需求特征读取或建立工程故障",e.what());}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确保主体需求特征",L"主体需求特征读取或建立工程故障");}
}
namespace {
bool 是补问需求形状(const 新需求治理信息& Q) {
    return Q.执行域==新需求执行域::自我执行&&Q.复合来源&&!是存在归属分解(*Q.复合来源)&&Q.完整目标
        &&Q.完整目标->目标.引用内容定位&&Q.完整目标->目标.引用内容定位->正式内容路径.size()==1;
}
std::optional<std::int64_t> 读取补问单选成员(
    const 新提问回答& 回答, 稳定编码 D, 稳定编码 字段类型, 稳定编码 值域) {
    if (回答.含义.内容项组.size()!=1) return {};
    const auto* 单元=std::get_if<新静态含义单元>(&回答.含义.内容项组.front().内容);
    const auto* 主体=单元 ? std::get_if<新绑定指称>(&单元->主体) : nullptr;
    const auto* 谓项=单元 ? std::get_if<新特征值谓项>(&单元->谓项) : nullptr;
    const auto* 类型=谓项 ? std::get_if<新绑定指称>(&谓项->特征类型) : nullptr;
    const auto* 值=谓项 ? std::get_if<新类型化表达值>(&谓项->值) : nullptr;
    const auto* 整数=值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
    if (!主体 || 主体->类别!=新指称类别::需求 || 主体->节点!=D || !类型
        || 类型->类别!=新指称类别::特征类型 || 类型->节点!=字段类型 || !整数
        || 值->类型!=值域 || 有效(值->单位)) return {};
    return *整数;
}
新补问答案来源 转补问答案来源(新问题答案来源 v) {
    switch(v){
    case 新问题答案来源::消息转换:return 新补问答案来源::消息转换;
    case 新问题答案来源::自我写入:return 新补问答案来源::自我写入;
    default:throw std::logic_error("question answer source undefined");
    }
}
std::int64_t 答案整数(const std::string& s,bool& ok) {
    std::int64_t v=0;const auto r=std::from_chars(s.data(),s.data()+s.size(),v);
    ok=r.ec==std::errc{}&&r.ptr==s.data()+s.size();return v;
}
bool 答案值相同(const 新问题答案信息& a,const 新问题答案信息& b) {
    return a.值种类==b.值种类&&a.准确整数==b.准确整数&&a.区间下界==b.区间下界&&a.区间上界==b.区间上界
        &&a.单位==b.单位&&a.特征概念==b.特征概念&&a.方向==b.方向;
}
}
新需求操作状态 新_需求类::写入补问需求答案(稳定编码 Qn,稳定编码 出站来源) noexcept {
    using S=新需求操作状态;
    try {
        if(!接收认知语言读取接口_)throw std::logic_error("demand owner language reader not installed");
        if(!有效(Qn)||!有效(出站来源))return S::入口拒绝;
        using L=新正式整数补问答复状态;
        const auto 正式=接收认知语言读取接口_->按出站来源读取正式整数补问答复(出站来源);
        if(正式.状态==L::资源失败)return S::资源失败;
        if(正式.状态==L::等待)return S::前提已变化;
        if(正式.状态==L::正式材料暂不可用)return S::正式材料暂不可用;
        if(正式.状态==L::结构不一致)throw std::logic_error("formal integer question read is inconsistent");
        要求需求物理(正式.信息.has_value()==(正式.状态==L::已读取));
        新补问需求答案 want{};
        稳定编码 被问需求;
        if(正式.信息) {
            want={正式.信息->答复.答复,新补问答案来源::消息转换};
            被问需求=正式.信息->被问信息;
        } else {
            要求需求物理(正式.状态==L::非本类);
            const auto q=接收认知语言读取接口_->按出站来源读取问题(出站来源);
            if(!q||!q->答案)return S::入口拒绝;
            if(q->定义.被问种类!=新问题被问种类::载荷栏
                &&q->定义.被问种类!=新问题被问种类::目标栏)return S::入口拒绝;
            want={q->答案->答案信息,转补问答案来源(q->答案->来源)};
            被问需求=q->定义.被认知需求;
        }
        std::lock_guard lock(新需求互斥);
        if(!结构仍存在())return S::尚未初始化;
        const auto Q=读取需求治理信息(Qn);
        if(!Q)return S::需求不存在;
        if(!是补问需求形状(*Q))return S::入口拒绝;
        const auto& 定位=*Q->完整目标->目标.引用内容定位;
        if(定位.引用需求节点!=被问需求)return S::入口拒绝;
        if(正式.信息 && 定位.正式内容路径.front()!=正式.信息->规格.待完善字段)return S::入口拒绝;
        if(Q->补问答案) {
            if(*Q->补问答案==want)return S::无变化;
            if(!正式.信息 || Q->补问答案->来源!=新补问答案来源::消息转换)return S::同来源目标冲突;
            const auto 历史=接收认知语言读取接口_->按历史答复读取正式整数补问答复(Q->补问答案->答案信息);
            if(历史.状态==L::资源失败)return S::资源失败;
            if(历史.状态==L::正式材料暂不可用)return S::正式材料暂不可用;
            if(历史.状态==L::结构不一致)throw std::logic_error("formal integer question receipt is inconsistent");
            return 历史.信息&&历史.信息->原提问==正式.信息->原提问 ? S::无变化 : S::前提已变化;
        }
        const auto captured=全局基础数据集.查询节点组完整结构({Qn,want.答案信息});
        if(captured.状态==基础结构操作状态::资源失败)return S::资源失败;
        要求需求物理(captured.状态==基础结构操作状态::已完成&&captured.节点组.size()==2);
        基础节点组追加请求 r;
        for(const auto& x:captured.节点组){if(!x.快照)return S::前提已变化;r.预期联合节点组.push_back(*x.快照);}
        if(读取需求治理信息(Qn)!=Q)return S::前提已变化;
        if(正式.信息)r.只读预期=正式.信息->有效预期;
        r.追加字段组.push_back({Qn,补问答案信息字段,want.答案信息});
        r.追加字段组.push_back({Qn,补问答案来源字段,基础值{static_cast<std::int64_t>(want.来源)}});
        const auto commit=全局基础数据集.原子追加节点组(r);
        if(commit.状态==基础节点组追加状态::预期不符)return S::前提已变化;
        if(commit.状态==基础节点组追加状态::资源失败)return S::资源失败;
        要求需求物理(commit.状态==基础节点组追加状态::已完成);
        const auto back=读取需求治理信息(Qn);
        要求需求物理(back&&back->补问答案==std::optional{want});
        return S::已修改;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(const std::length_error&){return S::资源失败;}
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return S::资源失败;
        if(e.原因==基础结构操作状态::节点不存在)return S::前提已变化;
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"写入补问需求答案",L"需求结构损坏");}
    catch(const std::exception& e){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"写入补问需求答案",L"补问答案写入工程故障",e.what());}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"写入补问需求答案",L"补问答案写入工程故障");}
}
新需求操作状态 新_需求类::取得表达补问答案(稳定编码 Qn,稳定编码 E) noexcept {
    using S=新需求操作状态;
    using R=新需求目标定义核验状态;
    try {
        if (!接收认知语言读取接口_) throw std::logic_error("demand owner language reader not installed");
        const auto 答复=接收认知语言读取接口_->读取提问回答(Qn);
        if (!答复) return S::正式材料暂不可用;
        if (答复->表达需求!=E) return S::入口拒绝;
        const auto 表达=接收认知语言读取接口_->读取正式表达需求(E);
        const auto* 字段=表达 ? std::get_if<正式表达信息字段>(&表达->表达对象) : nullptr;
        if (!字段 || 表达->来源关联.触发需求节点!=Qn) return S::入口拒绝;
        std::lock_guard 锁(新需求互斥);
        const auto Q=读取当前需求治理信息(Qn);
        if (!Q) return S::需求不存在;
        if (!是补问需求形状(*Q)) return S::入口拒绝;
        const auto& 位置=*Q->完整目标->目标.引用内容定位;
        if (位置.引用需求节点!=字段->定位.信息节点 || 位置.正式内容路径!=字段->定位.正式内容路径)
            return S::入口拒绝;
        const 新补问需求答案 本次{答复->节点,新补问答案来源::消息转换};
        if (Q->补问答案) return *Q->补问答案==本次 ? S::无变化 : S::同来源目标冲突;
        基础节点组追加请求 请求;
        请求.预期联合节点组=答复->完整保护;
        const auto 现场=全局基础数据集.查询节点组完整结构({Qn});
        if (现场.状态==基础结构操作状态::资源失败) return S::资源失败;
        要求需求物理(现场.状态==基础结构操作状态::已完成 && 现场.节点组.size()==1
            && 现场.节点组.front().查询节点==Qn);
        if (!现场.节点组.front().快照) return S::需求不存在;
        if (读取当前需求治理信息(Qn)!=Q || !并需求保护(请求.预期联合节点组,{*现场.节点组.front().快照}))
            return S::前提已变化;
        请求.追加字段组.push_back({Qn,补问答案信息字段,本次.答案信息});
        请求.追加字段组.push_back({Qn,补问答案来源字段,基础值{static_cast<std::int64_t>(本次.来源)}});
        const auto P=全局基础数据集.原子追加节点组(请求);
        if (P.状态==基础节点组追加状态::预期不符 || P.状态==基础节点组追加状态::节点不存在)
            return S::前提已变化;
        if (P.状态==基础节点组追加状态::资源失败) return S::资源失败;
        要求需求物理(P.状态==基础节点组追加状态::已完成);
        const auto 回读=读取当前需求治理信息(Qn);
        要求需求物理(回读 && 回读->补问答案==本次);
        return S::已修改;
    } catch (const std::bad_alloc&) {return S::资源失败;}
    catch (const std::length_error&) {return S::资源失败;}
    catch (R 状态) {
        if (状态==R::资源失败) return S::资源失败;
        if (状态==R::前提已变化) return S::前提已变化;
        if (状态==R::依赖未就绪) return S::目标内容依赖未就绪;
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"取得表达补问答案",L"补问需求定义核验失败");
    }
    catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"取得表达补问答案",L"正式回答写入补问需求失败",e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"取得表达补问答案",L"正式回答写入补问需求失败");
    }
}

struct 新_需求类::双栏答复核对 final {
    std::optional<新补问答案写入状态> 失败;
    std::wstring 原因;
    std::optional<双栏原问所求> 问;
    新接收指代调用结果<新正式消息角色材料> 发,回;
    新同窗需求主体读取结果 H;
    新接收统一含义结果 U;
    新语言需求目标投影结果 P;
    std::vector<基础联合节点快照> 保护;
};

新_需求类::双栏答复核对 新_需求类::复核双栏答复原据(
    const 新需求治理信息& 原问,const 新需求治理信息& 原需求,
    const 新提问回答& 回答,const 正式表达需求& 表达) const {
    using W=新补问答案写入状态;
    using S=新需求操作状态;
    双栏答复核对 out;
    const auto 结束=[&](W s,std::wstring why={}) {
        out.失败=s;
        out.原因=std::move(why);
        return std::move(out);
    };
    const auto *Q=&原问,*D=&原需求;
    const auto Qn=Q->节点,Dn=D->节点;
    const auto* 答复=&回答;
    const auto* 已发=&表达;
    const auto* 被问=std::get_if<正式表达信息字段>(&已发->表达对象);
    if (!是补问需求形状(*Q) || !Q->补问答案 || !被问 || 被问->角色!=正式表达字段角色::目标栏)
        return 结束(W::答案不可用);
    const auto& 读者=*接收认知语言读取接口_;
    using L=新语言分界工程状态;
    using R=新接收指代调用状态;
    using A=新语言含义采用状态;
    if (Q->补问答案->来源!=新补问答案来源::消息转换 || 答复->节点!=Q->补问答案->答案信息
        || 已发->来源关联.触发需求节点!=Qn || 被问->定位.信息节点!=Dn
        || 被问->定位.正式内容路径!=Q->完整目标->目标.引用内容定位->正式内容路径
        || !Q->复合来源 || Q->复合来源->父需求节点!=Q->父需求节点
        || Q->复合来源->父任务节点!=Q->来源承接节点 || Q->复合来源->子目标内容路径!=被问->定位.正式内容路径
        || Q->复合来源->父目标存在节点!=D->需求主体存在节点 || D->首次接收认知来源
        || D->行动请求来源 || D->场景后答首次来源 || D->现代场景后答首次来源)
        return 结束(W::答案不可用,L"双栏问与原需求或父项不符");
    const auto 反查=读者.按答案节点读取提问回答(答复->节点);
    if (反查.状态==L::资源失败) return 结束(W::资源失败);
    if (反查.状态==L::前提已变化) return 结束(W::前提已变化);
    if (反查.状态!=L::已完成 || !反查.信息 || 反查.信息->补问需求!=Qn
        || 反查.信息->答复.表达需求!=答复->表达需求 || 反查.信息->答复.含义!=答复->含义
        || 反查.信息->答复.发送消息!=答复->发送消息 || 反查.信息->答复.接收消息!=答复->接收消息)
        return 结束(W::答案不可用,L"双栏答复反查不一致");
    auto& 保护=out.保护;
    const auto 原网=读者.读取提问原含义(答复->表达需求,保护);
    const auto& 问=out.问=原网 ? 读取双栏原问所求(*原网) : std::nullopt;
    if (!问 || 问->需求主体!=D->需求主体存在节点 || 问->询问者!=已发->说话者.节点
        || 问->受询者!=已发->受话者.节点 || 问->目标存在.待求类型概念==问->目标特征类型.待求类型概念)
        return 结束(W::答案不可用,L"原问主体或两个所求位置不一致");
    const auto& 发=out.发=读者.读取正式消息角色(答复->发送消息,新外设消息方向::发送);
    const auto& 回=out.回=读者.读取正式消息角色(答复->接收消息,新外设消息方向::接收);
    for (const auto* r:{&发,&回}) {
        if (r->状态==R::资源失败) return 结束(W::资源失败);
        if (r->状态==R::结构不一致 || r->状态==R::发布未知)
            throw std::logic_error("dual answer roles inconsistent");
        if (r->状态!=R::已完成 || !r->信息 || !r->信息->事实 || !r->信息->内部交互场景)
            return 结束(W::前提已变化);
    }
    const auto& S发=发.信息->消息;
    const auto& M=回.信息->消息;
    const auto& O=发.信息->对应待发输出;
    if (!O || O->表达需求!=答复->表达需求 || S发.对应输出消息节点!=O->消息节点
        || (M.回应消息节点 && M.回应消息节点!=O->消息节点)
        || S发.消息节点!=答复->发送消息 || M.消息节点!=答复->接收消息
        || S发.正式记录时间.纳秒>=M.正式记录时间.纳秒
        || S发.窗口节点!=M.窗口节点 || M.窗口节点!=已发->成文参数.交互窗口
        || S发.场景节点!=M.场景节点 || M.场景节点!=已发->成文参数.交互作用域
        || S发.来源.公开宿主会话!=M.来源.公开宿主会话 || S发.来源.对话框标识!=M.来源.对话框标识
        || 发.信息->内部交互场景!=回.信息->内部交互场景
        || 发.信息->说话者!=问->询问者 || 发.信息->受话者!=问->受询者
        || 回.信息->说话者!=问->受询者 || 回.信息->受话者!=问->询问者)
        return 结束(W::答案不可用,L"原问发送和来话未核同窗及原角色");
    const auto& H=out.H=读取双栏答复主体(M.消息节点);
    if (H.状态==S::资源失败) return 结束(W::资源失败);
    if (H.状态==S::前提已变化) return 结束(W::前提已变化);
    if (H.状态!=S::已找到 || H.主体!=问->需求主体 || H.自我!=问->询问者)
        return 结束(W::答案不可用,L"答复同窗主体未核同");
    const 新接收认知来源键 k{M.消息节点,0,static_cast<std::uint64_t>(std::ranges::count_if(
        M.UTF8正文,[](unsigned char b){return (b&0xc0)!=0x80;})),{}};
    auto& U=out.U=读者.读取接收需求含义(k);
    if (U.状态==A::资源失败) return 结束(W::资源失败);
    if (U.状态==A::前提已变化) return 结束(W::前提已变化);
    if (U.状态!=A::已采用 || !U.信息 || U.信息->来源!=k || U.信息->网.身份!=U.信息->节点
        || U.信息->说话者!=问->受询者 || U.信息->受话者!=问->询问者
        || U.信息->语言!=已发->成文参数.语言节点 || U.信息->原文材料!=M.正文材料节点)
        return 结束(W::答案不可用,L"未读到原回答的正式需求含义");
    const auto 来源=U.信息->节点;
    auto 比较网=U.信息->网;
    比较网.身份=答复->节点;
    if (比较网!=答复->含义) return 结束(W::答案不可用,L"答网与原陈述不一致");
    const auto& P=out.P=读者.读取采用指定需求目标(来源,k,特征服务_);
    if (P.状态==A::资源失败) return 结束(W::资源失败);
    if (P.状态==A::前提已变化) return 结束(W::前提已变化);
    if (P.状态!=A::已采用 || !P.信息 || P.信息->采用含义节点!=来源 || P.信息->需求来源!=k
        || P.信息->需求主体!=问->受询者 || !有效(P.信息->目标存在) || !有效(P.信息->目标特征类型))
        return 结束(W::答案不可用,L"未取得同源完整目标");
    return out;
}

std::optional<新补问答案写入状态> 新_需求类::核同单选问答消息(稳定编码 问,
    const 新提问回答& 回答,const 正式表达需求& 发表,const 新正式消息角色材料& 原角色,
    std::int64_t& 前次时间,基础只读预期& 消息预期) const {
    using W=新补问答案写入状态;
    using R=新接收指代调用状态;
    const auto& 语言=*接收认知语言读取接口_;
    const auto& 原消息=原角色.消息;
    const auto 发=语言.读取正式消息角色(回答.发送消息,新外设消息方向::发送);
    const auto 回=语言.读取正式消息角色(回答.接收消息,新外设消息方向::接收);
    for (const auto* 读:{&发,&回}) {
        if (读->状态==R::资源失败) return W::资源失败;
        if (读->状态==R::结构不一致) throw std::logic_error("choice answer message roles inconsistent");
        if (读->状态!=R::已完成 || !读->信息 || !读->信息->事实) return W::前提已变化;
        const auto& 消息=读->信息->消息;
        if (读->信息->内部交互场景!=原角色.内部交互场景
            || 消息.窗口节点!=原消息.窗口节点 || 消息.场景节点!=原消息.场景节点
            || 消息.来源.公开宿主会话!=原消息.来源.公开宿主会话
            || 消息.来源.对话框标识!=原消息.来源.对话框标识) return W::答案不可用;
    }
    const auto& Send=发.信息->消息;
    const auto& Reply=回.信息->消息;
    if (发表.表达用途!=新表达用途::疑问 || 发表.来源关联.触发需求节点!=问
        || 发表.说话者.节点!=原角色.受话者 || 发表.受话者.节点!=原角色.说话者
        || 发表.成文参数.交互窗口!=原消息.窗口节点 || 发表.成文参数.交互作用域!=原消息.场景节点
        || 发.信息->说话者!=原角色.受话者 || 发.信息->受话者!=原角色.说话者
        || 回.信息->说话者!=原角色.说话者 || 回.信息->受话者!=原角色.受话者
        || Send.正式记录时间.纳秒<前次时间 || Send.正式记录时间.纳秒>=Reply.正式记录时间.纳秒
        || !发.信息->对应待发输出 || 发.信息->对应待发输出->表达需求!=回答.表达需求
        || Send.对应输出消息节点!=发.信息->对应待发输出->消息节点
        || (Reply.回应消息节点 && Reply.回应消息节点!=Send.对应输出消息节点))
        return W::答案不可用;
    合并提议源前提(消息预期,发.信息->证据预期);
    合并提议源前提(消息预期,回.信息->证据预期);
    前次时间=Reply.正式记录时间.纳秒;
    return {};
}

新需求操作状态 新_需求类::读取主动形式补问来源(稳定编码 Qf,稳定编码 Dn,
    新正式消息角色材料& 回,新接收统一含义& 义,
    std::vector<基础联合节点快照>& 保护,基础只读预期& 预期) const {
    return 读取主动单选补问来源内部(Qf,Dn,false,std::nullopt,回,义,保护,预期,nullptr);
}

新需求操作状态 新_需求类::读取主动方向补问来源(稳定编码 Qd,稳定编码 Dn,
    新正式消息角色材料& 回,新接收统一含义& 义,
    std::vector<基础联合节点快照>& 保护,基础只读预期& 预期) const {
    return 读取主动单选补问来源内部(Qd,Dn,true,std::nullopt,回,义,保护,预期,nullptr);
}

新需求操作状态 新_需求类::读取主动单选补问来源内部(稳定编码 Qn,稳定编码 Dn,bool 方向问,
    std::optional<稳定编码> 本次答案,新正式消息角色材料& 回,新接收统一含义& 义,
    std::vector<基础联合节点快照>& 保护,基础只读预期& 预期,std::int64_t* 形式回复时间) const try {
    using S=新需求操作状态;
    using R=来源准备治理读取状态;
    using W=新补问答案写入状态;
    constexpr auto 无效=S::认知来源不合法,未齐=S::目标内容依赖未就绪;
    if (!接收认知语言读取接口_) return S::尚未初始化;
    if (!有效(Qn) || !有效(Dn)) return 无效;
    // 发表前只能是未答，采用时只能是同一正式单选答复。
    std::optional<新补问需求答案> 预期答案;
    if (本次答案) {
        if (!有效(*本次答案)) return 无效;
        预期答案=新补问需求答案{*本次答案,新补问答案来源::消息转换};
    }
    std::vector<基础联合节点快照> 批;
    const auto 取=[&](稳定编码 n,新需求治理信息& 值) {
        auto 读=std::get<来源准备单需求治理保护结果>(读取来源准备单需求治理保护(n,{}));
        if (读.状态==R::资源失败) return S::资源失败;
        if (读.状态==R::尚未初始化) return S::尚未初始化;
        if (读.状态==R::依赖未就绪) return 未齐;
        if (读.状态==R::需求不存在) return 无效;
        if (读.状态!=R::已读取 || !读.信息 || !并需求保护(批,读.完整保护))
            return S::前提已变化;
        值=std::move(*读.信息);
        return S::已找到;
    };
    新需求治理信息 本问,D,父;
    if (auto s=取(Qn,本问);s!=S::已找到) return s;
    if (auto s=取(Dn,D);s!=S::已找到) return s;
    if (!是补问需求形状(本问) || 本问.补问答案!=预期答案 || !本问.父需求节点 || !本问.来源承接节点
        || D.执行域!=新需求执行域::被认知 || D.首次接收认知来源 || D.行动请求来源
        || D.场景后答首次来源 || D.现代场景后答首次来源) return 无效;
    if (!D.已知目标 || !D.已知目标->目标存在节点 || !D.已知目标->目标特征类型概念节点
        || !D.目标栏内容来源) return 未齐;
    if (!有效(*D.目标栏内容来源)) return 无效;
    if (方向问) {
        const auto& t=*D.已知目标;
        if (D.活动状态!=新需求活动状态::活动 || D.信息完善阶段!=新需求信息完善阶段::待完善
            || t.目标形式!=新需求目标形式::变化方向 || !D.目标形式内容来源 || !有效(*D.目标形式内容来源)
            || t.目标变化方向 || t.目标值域概念节点 || t.目标比较关系概念节点) return 无效;
    } else if (D.已知目标->目标形式) return 无效;
    if (auto s=取(*本问.父需求节点,父);s!=S::已找到) return s;
    const auto 父据=std::ranges::find_if(批,[&](const auto& x){return x.结构.节点.编码==父.节点;});
    if (父据==批.end()) throw std::logic_error("missing protected content parent");
    const auto 子项=从父需求保护读取直接子项(父.节点,*父据);
    constexpr std::array 槽{先天特征类型槽::需求目标存在,先天特征类型槽::需求目标FT,
        先天特征类型槽::需求目标形式,先天特征类型槽::目标方向};
    std::array<稳定编码,4> 栏{},命中{};
    const size_t 本栏=方向问 ? 3 : 2;
    for (size_t i=0;i<=本栏;++i) {
        const auto 类=特征概念服务_.读取先天特征类型槽(槽[i]);
        if (类.状态==特征概念规则状态::资源失败) return S::资源失败;
        if (类.状态==特征概念规则状态::前提已变化) return S::前提已变化;
        if (!类.类型根) return 未齐;
        if (!并需求保护(批,类.完整保护组)) return S::前提已变化;
        栏[i]=*类.类型根;
    }
    std::optional<新需求治理信息> Q;
    for (auto n:子项) {
        新需求治理信息 子;
        if (auto s=取(n,子);s!=S::已找到) return s;
        if (!是补问需求形状(子)) continue;
        const auto& 定位=*子.完整目标->目标.引用内容定位;
        if (定位.引用需求节点!=Dn) continue;
        const auto 末=栏.begin()+本栏+1;
        const auto it=std::find(栏.begin(),末,定位.正式内容路径.front());
        if (it==末) continue;
        const auto i=static_cast<size_t>(it-栏.begin());
        const auto& 源=*子.复合来源;
        if (有效(命中[i]) || 子.父需求节点!=父.节点 || 源.父需求节点!=父.节点
            || 子.来源承接节点!=本问.来源承接节点 || 源.父任务节点!=本问.来源承接节点
            || 源.父目标存在节点!=D.需求主体存在节点 || 源.子目标内容路径!=定位.正式内容路径) return 无效;
        if (方向问 && (源.父目标.引用内容定位!=新需求引用内容定位{Dn,{}}
            || 父.完整目标!=新需求完整目标{源.父目标存在节点,源.父目标})) return 无效;
        命中[i]=n;
        if (i==本栏) {
            if (n!=Qn || 子.补问答案!=预期答案 || 子.复合来源!=本问.复合来源) return 无效;
            continue;
        }
        if (i==2) {
            if (子.补问答案!=新补问需求答案{*D.目标形式内容来源,新补问答案来源::消息转换}) return 无效;
            continue;
        }
        if (子.补问答案) {
            if (Q || 子.补问答案->来源!=新补问答案来源::消息转换) return 无效;
            Q=std::move(子);
        }
    }
    if (命中[本栏]!=Qn || !有效(命中[0]) || !有效(命中[1]) || !有效(命中[2]) || !Q) return 无效;
    const auto& 读者=*接收认知语言读取接口_;
    const auto 答复=读者.读取提问回答(Q->节点);
    if (!答复) return 无效;
    const auto 已发=读者.读取正式表达需求(答复->表达需求);
    if (!已发) return 无效;
    auto 核=复核双栏答复原据(*Q,D,*答复,*已发);
    if (核.失败==W::资源失败) return S::资源失败;
    if (核.失败==W::前提已变化) return S::前提已变化;
    if (核.失败 || 核.U.信息->节点!=D.目标栏内容来源
        || 核.P.信息->目标存在!=D.已知目标->目标存在节点
        || 核.P.信息->目标特征类型!=D.已知目标->目标特征类型概念节点) return 无效;
    if (!并需求保护(批,核.保护) || !并需求保护(批,核.U.完整保护)
        || !并需求保护(批,核.P.完整保护) || !并需求保护(批,答复->完整保护)
        || !并需求保护(批,核.H.完整保护)) return S::前提已变化;
    基础只读预期 据;
    合并提议源前提(据,核.发.信息->证据预期);
    合并提议源前提(据,核.回.信息->证据预期);
    auto 上次时间=核.回.信息->消息.正式记录时间.纳秒;
    if (方向问) {
        const auto 定义=存在概念服务_.读取先天需求任务方法概念();
        using C=正式结构操作状态;
        if (定义.状态==C::前提已变化) return S::前提已变化;
        if (定义.状态!=C::已读取 || !定义.信息) return 未齐;
        稳定编码 分支{},形式域{},方向域{};
        for (const auto& [槽号,节点]:定义.信息->子类与支持定义) {
            auto* 目标=槽号==205 ? &分支 : 槽号==412 ? &形式域 : 槽号==414 ? &方向域 : nullptr;
            if (!目标) continue;
            if (有效(*目标)) return 无效;
            *目标=节点;
        }
        if (!有效(分支) || !有效(形式域) || !有效(方向域)) return 未齐;
        const auto& 源=*本问.复合来源;
        if (!源.择一约束节点 || !有效(*源.择一约束节点) || 源.所选分支概念!=分支
            || 源.子目标要求概念!=方向域 || 本问.完整目标->目标.目标值域概念节点!=方向域) return 无效;
        const auto 结构=存在概念服务_.读取正式结构有效内容保护(分支);
        using V=正式结构有效内容读取状态;
        if (结构.状态==V::资源失败) return S::资源失败;
        if (结构.状态==V::前提已变化) return S::前提已变化;
        if (结构.状态==V::依赖未就绪 || 结构.状态==V::未找到) return 未齐;
        if (结构.状态!=V::已读取 || !结构.信息) return 无效;
        const 正式结构有效内容项* 方向项=nullptr;
        for (const auto& 项:结构.信息->内容项组) if (项.特征类型==栏[3]) {
            if (方向项) return 无效;
            方向项=&项;
        }
        if (!方向项 || 方向项->内容概念!=方向域) return 无效;
        const auto 范围=存在概念服务_.读取正式结构概念保护(形式域);
        if (范围.状态==C::前提已变化) return S::前提已变化;
        if (范围.状态!=C::已读取 || !范围.信息) return 未齐;
        const auto* 枚举=std::get_if<基础范围概念定义>(&范围.信息->定义);
        constexpr auto 变化=static_cast<std::int64_t>(新需求目标形式::变化方向);
        if (!枚举 || 枚举->原语!=基础概念原语::I64有限枚举
            || std::ranges::find(枚举->整数参数,变化)==枚举->整数参数.end()) return 无效;
        if (!并需求保护(批,结构.完整保护组) || !并需求保护(批,范围.完整保护组)) return S::前提已变化;

        using L=新语言分界工程状态;
        const auto 反查=读者.按答案节点读取提问回答(*D.目标形式内容来源);
        if (反查.状态==L::资源失败) return S::资源失败;
        if (反查.状态==L::未初始化) return S::尚未初始化;
        if (反查.状态==L::材料未就绪) return 未齐;
        if (反查.状态==L::前提已变化) return S::前提已变化;
        if (反查.状态!=L::已完成 || !反查.信息 || 反查.信息->补问需求!=命中[2]) return 无效;
        const auto& 前答=反查.信息->答复;
        const auto 正查=读者.读取提问回答(命中[2]);
        if (!正查 || 前答.节点!=D.目标形式内容来源 || 正查->节点!=前答.节点
            || 正查->表达需求!=前答.表达需求 || 正查->发送消息!=前答.发送消息
            || 正查->接收消息!=前答.接收消息 || 正查->含义!=前答.含义
            || 读取补问单选成员(前答,Dn,栏[2],形式域)!=变化) return 无效;
        const auto 发表=读者.读取正式表达需求(前答.表达需求);
        const auto* 字段=发表 ? std::get_if<正式表达信息字段>(&发表->表达对象) : nullptr;
        if (!字段 || 字段->定位!=正式内容引用定位{Dn,{栏[2]}} || 字段->角色!=正式表达字段角色::载荷栏
            || 字段->范围概念!=定义.信息->需求 || 发表->成文参数.语言节点!=核.U.信息->语言) return 无效;
        if (!并需求保护(批,前答.完整保护) || !并需求保护(批,正查->完整保护)) return S::前提已变化;
        if (const auto 失败=核同单选问答消息(命中[2],前答,*发表,*核.回.信息,上次时间,据)) {
            if (*失败==W::资源失败) return S::资源失败;
            return *失败==W::前提已变化 ? S::前提已变化 : 无效;
        }
    }
    if (!需求内容保护未变(批) || !需求提议源未变(据)) return S::前提已变化;
    if (方向问 && 形式回复时间) *形式回复时间=上次时间;
    回=std::move(*核.回.信息);
    义=std::move(*核.U.信息);
    保护=std::move(批);
    预期=std::move(据);
    return S::已找到;
} catch (const std::bad_alloc&) {
    return 新需求操作状态::资源失败;
}

新补问答案写入结果 新_需求类::按补问答案写入被认知需求(稳定编码 Qn) noexcept {
    using W=新补问答案写入状态;
    新补问答案写入结果 out;
    const auto 结束=[&](W s,std::wstring why={}){out.状态=s;out.原因=std::move(why);return out;};
    try {
        if(!接收认知语言读取接口_)throw std::logic_error("demand owner language reader not installed");
        const auto Q=读取需求治理信息(Qn);
        if(!Q)return 结束(W::前提已变化);
        if(!是补问需求形状(*Q))throw std::logic_error("answer write requested for a non field-question demand");
        if(!Q->补问答案)return 结束(W::无答案);
        const auto Dn=Q->完整目标->目标.引用内容定位->引用需求节点;
        const auto 栏=Q->完整目标->目标.引用内容定位->正式内容路径.front();
        out.被认知需求=Dn;out.答案信息=Q->补问答案->答案信息;
        const auto D=读取需求治理信息(Dn);
        if(!D||D->执行域!=新需求执行域::被认知||!D->已知目标)return 结束(W::前提已变化);
        const auto& t=*D->已知目标;
        const auto 答复=接收认知语言读取接口_->读取提问回答(Qn);
        // 先按原问的正式角色分流。需求陈述也能含取值关系，不能据此当作数值短答。
        const auto& 读者=*接收认知语言读取接口_;
        const auto 已发=答复 ? 读者.读取正式表达需求(答复->表达需求) : std::nullopt;
        const auto* 被问=已发 ? std::get_if<正式表达信息字段>(&已发->表达对象) : nullptr;
        if (答复 && 被问 && 被问->角色==正式表达字段角色::目标栏) {
            using S=新需求操作状态;
            auto 核=复核双栏答复原据(*Q,*D,*答复,*已发);
            if (核.失败) return 结束(*核.失败,std::move(核.原因));
            const auto& 问=核.问;
            const auto& 发=核.发;
            const auto& 回=核.回;
            const auto& H=核.H;
            const auto& U=核.U;
            const auto& P=核.P;
            auto& 保护=核.保护;
            const auto 来源=U.信息->节点;
            if (D->目标栏内容来源==来源)
                return 结束(t.目标存在节点==P.信息->目标存在 && t.目标特征类型概念节点==P.信息->目标特征类型
                    ? W::答案已被采用 : W::答案冲突);
            if (t.目标存在节点 || t.目标特征类型概念节点 || D->目标栏内容来源) return 结束(W::栏已有值);
            if (D->活动状态!=新需求活动状态::活动 || D->信息完善阶段!=新需求信息完善阶段::待完善)
                return 结束(W::前提已变化);
            if (!并需求保护(保护,U.完整保护) || !并需求保护(保护,P.完整保护)
                || !并需求保护(保护,答复->完整保护) || !并需求保护(保护,H.完整保护))
                return 结束(W::前提已变化);
            const auto 根=存在概念服务_.读取先天需求任务方法概念();
            if (根.状态==正式结构操作状态::前提已变化) return 结束(W::前提已变化);
            if (根.状态!=正式结构操作状态::已读取 || !根.信息 || 根.信息->需求!=被问->范围概念)
                return 结束(W::目标内容依赖未就绪);
            const auto 结构=存在概念服务_.读取正式结构有效内容保护(根.信息->需求);
            if (结构.状态==正式结构有效内容读取状态::前提已变化) return 结束(W::前提已变化);
            if (结构.状态!=正式结构有效内容读取状态::已读取 || !结构.信息) return 结束(W::目标内容依赖未就绪);
            if (!并需求保护(保护,结构.完整保护组)) return 结束(W::前提已变化);
            bool 触发=false;
            for (auto 槽:{先天特征类型槽::需求目标存在,先天特征类型槽::需求目标FT}) {
                const auto 类=特征概念服务_.读取先天特征类型槽(槽);
                if (类.状态==特征概念规则状态::资源失败) return 结束(W::资源失败);
                if (类.状态==特征概念规则状态::前提已变化) return 结束(W::前提已变化);
                if (!类.类型根) return 结束(W::目标内容依赖未就绪);
                触发|=栏==*类.类型根;
                const auto& 求=槽==先天特征类型槽::需求目标存在 ? 问->目标存在 : 问->目标特征类型;
                const auto& 组=结构.信息->内容项组;
                const auto 项=std::ranges::find(组,*类.类型根,&正式结构有效内容项::特征类型);
                if (项==组.end() || 项->内容概念!=求.待求类型概念
                    || std::ranges::count(组,*类.类型根,&正式结构有效内容项::特征类型)!=1)
                    return 结束(W::答案不可用,L"原问所求范围已变化");
                const std::array<const 正式概念身份读取接口*,2> 提供者{&存在概念服务_,&特征概念服务_};
                const auto 域=存在概念服务_.读取结构项概念保护(*类.类型根,项->内容概念,提供者);
                if (域.状态==结构项概念保护状态::前提已变化) return 结束(W::前提已变化);
                if (域.状态!=结构项概念保护状态::已读取 || 域.内容概念!=求.待求类型概念)
                    return 结束(W::目标内容依赖未就绪);
                if (!并需求保护(保护,类.完整保护组) || !并需求保护(保护,域.完整保护组))
                    return 结束(W::前提已变化);
            }
            if (!触发) return 结束(W::答案不可用,L"原补问路径不在两栏内");
            const auto 现场=全局基础数据集.查询节点组完整结构({Qn});
            if (现场.状态==基础结构操作状态::资源失败) return 结束(W::资源失败);
            if (现场.状态!=基础结构操作状态::已完成 || 现场.节点组.size()!=1 || !现场.节点组.front().快照
                || 读取需求治理信息(Qn)!=Q) return 结束(W::前提已变化);
            基础只读预期 预期;
            合并提议源前提(预期,发.信息->证据预期);
            合并提议源前提(预期,回.信息->证据预期);
            const 原所求项首次采用准备 采用{
                *现场.节点组.front().快照,std::move(保护),std::move(预期),答复->节点};
            auto 新目标=t;
            新目标.目标存在节点=P.信息->目标存在;
            新目标.目标特征类型概念节点=P.信息->目标特征类型;
            const auto 写=更新被认知需求信息内部({Dn,*D,新目标,std::nullopt},std::nullopt,来源,&采用);
            if (写.状态==S::资源失败) return 结束(W::资源失败);
            if (写.状态==S::目标内容依赖未就绪) return 结束(W::目标内容依赖未就绪);
            if (写.状态==S::同来源目标冲突) return 结束(W::答案已被采用);
            if (写.状态==S::前提已变化 || 写.状态==S::需求不存在) return 结束(W::前提已变化);
            if (写.状态!=S::已修改) return 结束(W::答案不可用,L"原需求未采用完整目标");
            const auto 回读=读取需求治理信息(Dn);
            const auto 重读Q=读取需求治理信息(Qn);
            if (!回读 || 回读->已知目标!=新目标 || 回读->目标栏内容来源!=来源
                || !重读Q || 重读Q->补问答案!=Q->补问答案) return 结束(W::前提已变化);
            发出需求就绪通知(Dn);
            return 结束(W::已写入);
        }
        const bool 关系数值答复=答复 && std::ranges::any_of(答复->含义.内容项组,[](const auto& 项) {
            return std::holds_alternative<新定义关系实例>(项.内容);
        });
        if (答复 && !关系数值答复) {
            if (Q->补问答案->来源!=新补问答案来源::消息转换 || 答复->节点!=*out.答案信息)
                return 结束(W::前提已变化);
            const bool 主动单选=!D->首次接收认知来源;
            if (主动单选 && (D->行动请求来源 || D->场景后答首次来源 || D->现代场景后答首次来源
                || !D->目标栏内容来源 || !有效(*D->目标栏内容来源))) return 结束(W::前提已变化);
            const auto 表达=接收认知语言读取接口_->读取正式表达需求(答复->表达需求);
            const auto* 字段=表达 ? std::get_if<正式表达信息字段>(&表达->表达对象) : nullptr;
            if (!字段 || 字段->定位.信息节点!=Dn
                || 字段->定位.正式内容路径!=Q->完整目标->目标.引用内容定位->正式内容路径)
                return 结束(W::答案不可用,L"正式表达需求和补问目标定位不一致");
            const auto 类型=特征概念服务_.读取先天特征类型槽(先天特征类型槽::需求目标形式);
            if (类型.状态==特征概念规则状态::资源失败) return 结束(W::资源失败);
            if (类型.状态==特征概念规则状态::前提已变化) return 结束(W::前提已变化);
            if (!类型.类型根) return 结束(W::目标内容依赖未就绪);
            先天特征类型槽结果 方向类型;
            const bool 方向问=栏!=*类型.类型根;
            if (主动单选 && (表达->表达用途!=新表达用途::疑问 || 表达->来源关联.触发需求节点!=Qn
                || 字段->角色!=正式表达字段角色::载荷栏))
                return 结束(W::答案不可用,L"主动单选答复与原补问不一致");
            if (方向问) {
                方向类型=特征概念服务_.读取先天特征类型槽(先天特征类型槽::目标方向);
                if (方向类型.状态==特征概念规则状态::资源失败) return 结束(W::资源失败);
                if (方向类型.状态==特征概念规则状态::前提已变化) return 结束(W::前提已变化);
                if (!方向类型.类型根) return 结束(W::目标内容依赖未就绪);
                if (栏!=*方向类型.类型根) return 结束(W::答案不可用,L"正式单选栏未支持");
                if (t.目标变化方向) return 结束(W::栏已有值);
                if (t.目标形式!=新需求目标形式::变化方向 || !t.目标存在节点 || !t.目标特征类型概念节点
                    || t.目标值域概念节点 || t.目标比较关系概念节点 || !D->目标形式内容来源)
                    return 结束(W::答案不可用,L"原需求没有可采用具体方向的正式前态");
            } else if (t.目标形式) {
                return 结束(W::栏已有值);
            }
            if (主动单选 && (D->活动状态!=新需求活动状态::活动
                || D->信息完善阶段!=新需求信息完善阶段::待完善 || (!方向问 && D->目标形式内容来源)
                || t.目标值域概念节点 || t.目标比较关系概念节点 || t.目标变化方向))
                return 结束(W::前提已变化);
            const auto 定义=存在概念服务_.读取先天需求任务方法概念();
            if (定义.状态==正式结构操作状态::前提已变化) return 结束(W::前提已变化);
            if (定义.状态!=正式结构操作状态::已读取 || !定义.信息) return 结束(W::目标内容依赖未就绪);
            const auto& 支持=定义.信息->子类与支持定义;
            const auto 形式范围=std::ranges::find_if(支持,[](const auto& 项){return 项.first==412;});
            const auto 范围=方向问 ? std::ranges::find_if(支持,[](const auto& 项){return 项.first==414;}) : 形式范围;
            if (范围==支持.end() || 形式范围==支持.end()) return 结束(W::目标内容依赖未就绪);
            const auto 材料=读取补问单选成员(*答复,Dn,栏,范围->second);
            if (!材料) return 结束(W::答案不可用,L"答复没有同一字段的正式单选成员");
            auto 新目标=t;
            if (方向问) {
                新目标.目标变化方向=转换目标变化方向(*材料);
                if (!新目标.目标变化方向) return 结束(W::答案不可用,L"正式变化方向成员不合法");
            } else {
                新目标.目标形式=转换目标形式(*材料);
                if (!新目标.目标形式) return 结束(W::答案不可用,L"正式目标形式成员不合法");
            }
            const auto 现场=全局基础数据集.查询节点组完整结构({Qn});
            if (现场.状态==基础结构操作状态::资源失败) return 结束(W::资源失败);
            if (现场.状态!=基础结构操作状态::已完成 || 现场.节点组.size()!=1 || !现场.节点组.front().快照
                || 读取需求治理信息(Qn)!=Q) return 结束(W::前提已变化);
            auto 保护=答复->完整保护;
            const auto 正式域=存在概念服务_.读取正式结构概念保护(范围->second);
            if (正式域.状态==正式结构操作状态::前提已变化) return 结束(W::前提已变化);
            if (正式域.状态!=正式结构操作状态::已读取 || !正式域.信息) return 结束(W::目标内容依赖未就绪);
            const auto* 枚举=std::get_if<基础范围概念定义>(&正式域.信息->定义);
            if (!枚举 || 枚举->原语!=基础概念原语::I64有限枚举
                || std::ranges::find(枚举->整数参数,*材料)==枚举->整数参数.end())
                return 结束(W::答案不可用,L"答案不在字段的当前正式允许范围");
            if (!并需求保护(保护,类型.完整保护组) || !并需求保护(保护,正式域.完整保护组))
                return 结束(W::前提已变化);
            基础只读预期 消息预期;
            const auto& 语言=*接收认知语言读取接口_;
            using R=新接收指代调用状态;
            if (方向问) {
                constexpr std::array 方向成员{
                    static_cast<std::int64_t>(新需求变化方向::增加),
                    static_cast<std::int64_t>(新需求变化方向::减少)};
                if (!std::ranges::is_permutation(枚举->整数参数,方向成员))
                    return 结束(W::答案不可用,L"正式方向域的成员不一致");
                if (!并需求保护(保护,方向类型.完整保护组)) return 结束(W::前提已变化);
            }
            if (方向问 && !主动单选) {
                const auto 首答=语言.按答案节点读取提问回答(*D->目标形式内容来源);
                using L=新语言分界工程状态;
                if (首答.状态==L::资源失败) return 结束(W::资源失败);
                if (首答.状态==L::未初始化 || 首答.状态==L::材料未就绪)
                    return 结束(W::正式材料暂不可用);
                if (首答.状态==L::前提已变化 || 首答.状态==L::未找到) return 结束(W::前提已变化);
                if (首答.状态!=L::已完成 || !首答.信息) return 结束(W::答案不可用,L"首答来源无法核同");
                const auto& 前答=首答.信息->答复;
                const auto 首节点=首答.信息->补问需求;
                if (首节点==Qn || 前答.节点!=*D->目标形式内容来源
                    || 读取补问单选成员(前答,Dn,*类型.类型根,形式范围->second)
                        !=static_cast<std::int64_t>(新需求目标形式::变化方向))
                    return 结束(W::答案不可用,L"首答不是同一原需求已采用的变化方向形式");
                const auto 首问读取=读取来源准备单需求治理保护(首节点,{});
                const auto& 首问=std::get<来源准备单需求治理保护结果>(首问读取);
                using Q状态=来源准备治理读取状态;
                if (首问.状态==Q状态::资源失败) return 结束(W::资源失败);
                if (首问.状态==Q状态::尚未初始化 || 首问.状态==Q状态::依赖未就绪)
                    return 结束(W::目标内容依赖未就绪);
                if (首问.状态!=Q状态::已读取 || !首问.信息) return 结束(W::前提已变化);
                if (!是补问需求形状(*首问.信息)
                    || 首问.信息->完整目标->目标.引用内容定位!=新需求引用内容定位{Dn,{*类型.类型根}}
                    || 首问.信息->补问答案!=新补问需求答案{前答.节点,新补问答案来源::消息转换})
                    return 结束(W::答案不可用,L"首问缺少同一原需求及其正式首答");
                const auto 首表达=语言.读取正式表达需求(前答.表达需求);
                const auto* 首字段=首表达 ? std::get_if<正式表达信息字段>(&首表达->表达对象) : nullptr;
                if (!首字段 || 首字段->定位!=正式内容引用定位{Dn,{*类型.类型根}})
                    return 结束(W::答案不可用,L"首问的表达需求字段与原需求不一致");
                if (!并需求保护(保护,前答.完整保护) || !并需求保护(保护,首问.完整保护))
                    return 结束(W::前提已变化);

                const auto& 来源=*D->首次接收认知来源;
                新部分服务要求目标 原请求目标;
                原请求目标.目标存在节点=t.目标存在节点;
                原请求目标.目标特征类型概念节点=t.目标特征类型概念节点;
                auto 原请求=读取接收认知需求来源保护(语言,特征服务_,来源,
                    D->需求主体存在节点,原请求目标,false,D->首次主体来源);
                using S=新需求操作状态;
                if (原请求.状态==S::资源失败) return 结束(W::资源失败);
                if (原请求.状态==S::目标内容依赖未就绪) return 结束(W::目标内容依赖未就绪);
                if (原请求.状态!=S::已找到 || !并需求保护(保护,原请求.完整保护))
                    return 结束(W::前提已变化);

                const auto 原=语言.读取正式消息角色(来源.键.接收消息节点,新外设消息方向::接收);
                if (原.状态==R::资源失败) return 结束(W::资源失败);
                if (原.状态==R::结构不一致) throw std::logic_error("direction answer original message roles inconsistent");
                if (原.状态!=R::已完成 || !原.信息 || !原.信息->事实 || !原.信息->内部交互场景
                    || !原.信息->说话者 || !原.信息->受话者) return 结束(W::前提已变化);
                const auto& 原消息=原.信息->消息;
                合并提议源前提(消息预期,原.信息->证据预期);
                auto 前次时间=原消息.正式记录时间.纳秒;
                if (const auto 问答=核同单选问答消息(首节点,前答,*首表达,*原.信息,前次时间,消息预期)) return 结束(*问答,L"首问的实际消息或角色未核同");
                if (const auto 问答=核同单选问答消息(Qn,*答复,*表达,*原.信息,前次时间,消息预期)) return 结束(*问答,L"方向问的实际消息或角色未核同");
            } else if (主动单选) {
                using L=新语言分界工程状态;
                using G=新需求操作状态;
                if (字段->范围概念!=定义.信息->需求) return 结束(W::答案不可用,L"原问需求范围变化");
                const auto 反查=语言.按答案节点读取提问回答(答复->节点);
                if (反查.状态==L::资源失败) return 结束(W::资源失败);
                if (反查.状态==L::前提已变化) return 结束(W::前提已变化);
                if (反查.状态==L::未初始化) throw std::logic_error("active choice answer reader unavailable");
                if (反查.状态==L::未找到 || 反查.状态==L::材料未就绪) return 结束(W::正式材料暂不可用);
                if (反查.状态!=L::已完成 || !反查.信息 || 反查.信息->补问需求!=Qn)
                    return 结束(W::答案不可用,L"单选答案未反查到原问");
                const auto& 核=反查.信息->答复;
                if (核.节点!=答复->节点 || 核.表达需求!=答复->表达需求 || 核.发送消息!=答复->发送消息
                    || 核.接收消息!=答复->接收消息 || 核.含义!=答复->含义)
                    return 结束(W::答案不可用,L"单选答复正反查不符");
                if (!并需求保护(保护,核.完整保护)) return 结束(W::前提已变化);
                新正式消息角色材料 原角色;
                新接收统一含义 义;
                std::vector<基础联合节点快照> 双栏保护;
                std::int64_t 形式回复时间{};
                const auto r=读取主动单选补问来源内部(Qn,Dn,方向问,答复->节点,原角色,义,
                    双栏保护,消息预期,方向问 ? &形式回复时间 : nullptr);
                if (r==G::资源失败) return 结束(W::资源失败);
                if (r==G::尚未初始化) throw std::logic_error("active form source reader unavailable");
                if (r==G::目标内容依赖未就绪) return 结束(W::目标内容依赖未就绪);
                if (r==G::前提已变化) return 结束(W::前提已变化);
                if (r!=G::已找到 || 义.节点!=D->目标栏内容来源 || 义.语言!=表达->成文参数.语言节点)
                    return 结束(W::答案不可用,L"原双栏答复的来源或语种不一致");
                if (!并需求保护(保护,双栏保护)) return 结束(W::前提已变化);
                auto 前次时间=方向问 ? 形式回复时间 : 原角色.消息.正式记录时间.纳秒;
                if (const auto 问答=核同单选问答消息(Qn,*答复,*表达,原角色,前次时间,消息预期))
                    return 结束(*问答,L"单选问的实际消息或角色未核同");
            }
            const 原所求项首次采用准备 采用{
                *现场.节点组.front().快照,std::move(保护),std::move(消息预期),答复->节点};
            const auto 写=更新被认知需求信息内部({Dn,*D,新目标,std::nullopt},答复->节点,std::nullopt,&采用);
            using S=新需求操作状态;
            switch (写.状态) {
            case S::已修改:发出需求就绪通知(Dn);return 结束(W::已写入);
            case S::前提已变化:case S::需求不存在:return 结束(W::前提已变化);
            case S::资源失败:return 结束(W::资源失败);
            case S::目标内容依赖未就绪:return 结束(W::目标内容依赖未就绪);
            default:return 结束(W::答案不可用,L"需求所有者未采用本次字段答案");
            }
        }
        using L=新正式整数补问答复状态;
        auto 正式=关系数值答复 ? 新正式整数补问答复结果{}
            : 接收认知语言读取接口_->按历史答复读取正式整数补问答复(Q->补问答案->答案信息);
        if(正式.状态==L::资源失败)return 结束(W::资源失败);
        if(正式.状态==L::等待)return 结束(W::前提已变化);
        if(正式.状态==L::正式材料暂不可用)return 结束(W::正式材料暂不可用,L"无法独立核验原所求项答复关系身份");
        if(正式.状态==L::结构不一致)throw std::logic_error("formal integer answer history is inconsistent");
        要求需求物理(正式.信息.has_value()==(正式.状态==L::已读取));
        if(正式.信息) {
            const auto& a=*正式.信息;
            if(Q->补问答案->来源!=新补问答案来源::消息转换
                ||a.被问信息!=Dn||a.规格.待完善字段!=栏||a.规格.目标存在!=t.目标存在节点
                ||a.规格.特征类型!=t.目标特征类型概念节点||!D->首次接收认知来源)
                return 结束(W::答案不可用,L"原正式所求项与首次被认知需求的正式目标不一致");
            out.答案信息=a.答复.答复;
        }
        // 被问栏：目标形式或其载荷（先天槽：需求目标形式、目标域、目标比较、目标方向）。
        const auto slots=需求目标字段槽();
        std::array<稳定编码,4> roots{};
        for(std::size_t i=0;i<4;++i) {
            const auto root=特征概念服务_.读取先天特征类型槽(slots[i+1]);
            if(root.状态==特征概念规则状态::资源失败)return 结束(W::资源失败);
            if(root.状态==特征概念规则状态::前提已变化)return 结束(W::前提已变化);
            if(root.状态==特征概念规则状态::值不存在||root.状态==特征概念规则状态::读取接口未装配)return 结束(W::目标内容依赖未就绪);
            要求需求物理(root.状态==特征概念规则状态::已完成&&root.类型根);
            roots[i]=*root.类型根;
        }
        const auto 栏位=std::find(roots.begin(),roots.end(),栏);
        // R121（7240 §5.5第3项）：目标栏（目标存在或目标特征类型）补问的答案是需求信息节点；父任务只取其
        // 目标存在与目标特征类型写入D对应栏，节点带出的值或方向不在此写入（留待载荷栏补问按结构比对取用）。
        if(栏位==roots.end()) {
            if(正式.信息 || 关系数值答复)return 结束(W::答案不可用,L"正式整数答复不适用于目标存在或类型栏");
            const auto 存在根=特征概念服务_.读取先天特征类型槽(先天特征类型槽::需求目标存在);
            const auto FT根=特征概念服务_.读取先天特征类型槽(先天特征类型槽::需求目标FT);
            for(const auto* x:{&存在根,&FT根}) {
                if(x->状态==特征概念规则状态::资源失败)return 结束(W::资源失败);
                if(x->状态==特征概念规则状态::前提已变化)return 结束(W::前提已变化);
                if(x->状态==特征概念规则状态::值不存在||x->状态==特征概念规则状态::读取接口未装配)return 结束(W::目标内容依赖未就绪);
                要求需求物理(x->状态==特征概念规则状态::已完成&&x->类型根);
            }
            if(栏!=*存在根.类型根&&栏!=*FT根.类型根)return 结束(W::答案不可用,L"被问栏不是目标栏、目标形式或其载荷");
            if((栏==*存在根.类型根&&t.目标存在节点)||(栏==*FT根.类型根&&t.目标特征类型概念节点))return 结束(W::栏已有值);
            const auto 先天=存在概念服务_.读取先天需求任务方法概念();
            if(先天.状态==正式结构操作状态::前提已变化)return 结束(W::前提已变化);
            if(先天.状态!=正式结构操作状态::已读取||!先天.信息)return 结束(W::目标内容依赖未就绪);
            for(const auto other:读取多节点字段(需求树根节点,被认知需求登记字段)) {
                const auto o=读取需求治理信息(other);
                if(!o)return 结束(W::前提已变化);
                if(o->目标栏内容来源==out.答案信息)return 结束(W::答案已被采用);
            }
            std::optional<新语言问题信息> 问题;
            for(auto& x:接收认知语言读取接口_->查询同结构问题(Dn,D->需求主体存在节点,先天.信息->需求))
                if(x.答案&&x.答案->答案信息==*out.答案信息&&转补问答案来源(x.答案->来源)==Q->补问答案->来源)问题=std::move(x);
            if(!问题)throw std::logic_error("target field answer has no matching outbound question");
            std::vector<新问题答案信息> 全部;
            for(const auto& a:接收认知语言读取接口_->查找问题答案(问题->问题节点).答案组) {
                auto v=接收认知语言读取接口_->读取问题答案信息(a.答案信息);
                if(!v||!v->需求信息)throw std::logic_error("target field answer is not readable demand information");
                全部.push_back(std::move(*v));
            }
            const auto 本答案=std::find_if(全部.begin(),全部.end(),[&](const auto& v){return v.信息节点==*out.答案信息;});
            if(本答案==全部.end())throw std::logic_error("registered target answer not among structure-matched answers");
            const auto v=*本答案;
            if(std::any_of(全部.begin(),全部.end(),[&](const auto& x){return x.目标存在!=v.目标存在||x.特征类型!=v.特征类型;}))
                return 结束(W::答案冲突,L"同一目标栏问题有多条目标不同的需求信息 条数="+std::to_wstring(全部.size()));
            // R121：需求信息的目标存在、目标特征类型可为未知；能写的写、未知的不写，已知栏只核一致不改写。
            const bool 有存在=v.目标存在.has_value(),有FT=有效(v.特征类型);
            if((t.目标存在节点&&有存在&&t.目标存在节点!=v.目标存在)||(t.目标特征类型概念节点&&有FT&&*t.目标特征类型概念节点!=v.特征类型))
                return 结束(W::答案不可用,L"需求信息与D已知目标存在或目标特征类型不一致");
            auto 新目标=t;
            if(!t.目标存在节点&&有存在)新目标.目标存在节点=v.目标存在;
            if(!t.目标特征类型概念节点&&有FT)新目标.目标特征类型概念节点=v.特征类型;
            if(新目标.目标存在节点==t.目标存在节点&&新目标.目标特征类型概念节点==t.目标特征类型概念节点)
                return 结束(W::答案不可用,L"需求信息未带D目标栏可写入的目标存在或目标特征类型");
            const auto 写=更新被认知需求信息内部({Dn,*D,新目标,std::nullopt},std::nullopt,*out.答案信息);
            using S=新需求操作状态;
            switch(写.状态) {
            case S::已修改:发出需求就绪通知(Dn);return 结束(W::已写入);
            case S::前提已变化:case S::需求不存在:return 结束(W::前提已变化);
            case S::资源失败:return 结束(W::资源失败);
            case S::目标内容依赖未就绪:return 结束(W::目标内容依赖未就绪);
            default:return 结束(W::答案不可用,L"需求owner拒绝写入 状态="+std::to_wstring(static_cast<int>(写.状态)));
            }
        }
        const bool 栏已知[4]{t.目标形式.has_value(),t.目标值域概念节点.has_value(),
            t.目标比较关系概念节点.has_value(),t.目标变化方向.has_value()};
        if(栏已知[栏位-roots.begin()])return 结束(W::栏已有值);
        if(!t.目标存在节点||!t.目标特征类型概念节点)return 结束(W::答案不可用,L"被认知需求目标存在或目标特征类型未知");
        if(正式.信息&&栏位!=roots.begin()&&栏位!=roots.begin()+1)
            return 结束(W::答案不可用,L"正式整数答复只补目标形式或值域");
        std::optional<原所求项首次采用准备> 首次采用;
        新问题答案信息 v;
        if(关系数值答复) {
            if (栏位!=roots.begin()+1 || t.目标形式!=新需求目标形式::值 || !D->首次接收认知来源
                || t.取值位置!=特征取值位置::当前值
                || Q->补问答案->来源!=新补问答案来源::消息转换 || 答复->节点!=out.答案信息)
                return 结束(W::答案不可用,L"数值答复不对应本次目标值域补问");
            const auto 表达=接收认知语言读取接口_->读取正式表达需求(答复->表达需求);
            const auto* 字段=表达 ? std::get_if<正式表达信息字段>(&表达->表达对象) : nullptr;
            if (!字段 || 表达->来源关联.触发需求节点!=Qn || 字段->定位.信息节点!=Dn
                || 字段->定位.正式内容路径!=Q->完整目标->目标.引用内容定位->正式内容路径)
                return 结束(W::答案不可用,L"原表达需求定位与数值答复不一致");
            const auto& 网=答复->含义;
            const auto 根=std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
            const auto* 期望=std::get_if<新内容算子>(&根->内容);
            if (!期望 || 期望->态度种类!=新态度种类::期望 || 期望->内容引用组.size()!=1
                || 期望->角色组.size()!=1 || 期望->角色组.front().名称!="持有者")
                return 结束(W::答案不可用,L"数值答复缺少原需求的期望取值含义");
            const auto* H=std::get_if<新绑定指称>(&期望->角色组.front().指称);
            const auto 项=std::ranges::find(网.内容项组,期望->内容引用组.front(),&新关系出现::编号);
            const auto* 关系=std::get_if<新定义关系实例>(&项->内容);
            const auto 参数=关系 ? 读取特征取值外参(*关系) : std::nullopt;
            const auto* 值=参数 ? std::get_if<新类型化表达值>(&参数->值->取值) : nullptr;
            const auto* 整数=值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
            if (!H || H->类别!=新指称类别::存在 || H->节点!=D->需求主体存在节点 || !整数
                || 参数->对象->节点!=t.目标存在节点 || 参数->类型->节点!=t.目标特征类型概念节点
                || 值->类型!=参数->类型->节点 || !有效(值->单位))
                return 结束(W::答案不可用,L"数值答复的对象、主体、类型或单位不一致");
            const auto& 来源=*D->首次接收认知来源;
            const auto 首消息=接收认知语言读取接口_->读取正式消息角色(来源.键.接收消息节点,新外设消息方向::接收);
            const auto 发问=接收认知语言读取接口_->读取正式消息角色(答复->发送消息,新外设消息方向::发送);
            const auto 来话=接收认知语言读取接口_->读取正式消息角色(答复->接收消息,新外设消息方向::接收);
            using R=新接收指代调用状态;
            for (const auto* 读:{&首消息,&发问,&来话}) {
                if (读->状态==R::资源失败) return 结束(W::资源失败);
                if (读->状态==R::结构不一致) throw std::logic_error("numeric answer message role evidence inconsistent");
                if (读->状态!=R::已完成 || !读->信息 || !读->信息->事实) return 结束(W::前提已变化);
            }
            if (首消息.信息->内部交互场景!=发问.信息->内部交互场景
                || 首消息.信息->内部交互场景!=来话.信息->内部交互场景
                || 首消息.信息->说话者!=来话.信息->说话者 || 首消息.信息->受话者!=来话.信息->受话者
                || 发问.信息->说话者!=来话.信息->受话者 || 发问.信息->受话者!=来话.信息->说话者)
                return 结束(W::答案不可用,L"数值答复缺少同窗原请求及正式双方依据");
            新部分服务要求目标 原请求目标;
            原请求目标.目标存在节点=t.目标存在节点;
            原请求目标.目标特征类型概念节点=t.目标特征类型概念节点;
            auto 原请求=读取接收认知需求来源保护(*接收认知语言读取接口_,特征服务_,来源,
                D->需求主体存在节点,原请求目标,false,D->首次主体来源);
            using S=新需求操作状态;
            if (原请求.状态==S::资源失败) return 结束(W::资源失败);
            if (原请求.状态==S::目标内容依赖未就绪) return 结束(W::目标内容依赖未就绪);
            if (原请求.状态!=S::已找到 || !并需求保护(原请求.完整保护,答复->完整保护))
                return 结束(W::前提已变化);
            const auto 补问=全局基础数据集.查询节点组完整结构({Qn});
            if (补问.状态==基础结构操作状态::资源失败) return 结束(W::资源失败);
            if (补问.状态!=基础结构操作状态::已完成 || 补问.节点组.size()!=1
                || !补问.节点组.front().快照 || 读取需求治理信息(Qn)!=Q) return 结束(W::前提已变化);
            基础只读预期 预期;
            for (const auto* 读:{&首消息,&发问,&来话}) {
                const auto& 角色保护=读->信息->证据预期;
                预期.节点组.insert(预期.节点组.end(),角色保护.节点组.begin(),角色保护.节点组.end());
                预期.字段集合组.insert(预期.字段集合组.end(),角色保护.字段集合组.begin(),角色保护.字段集合组.end());
                预期.外部关系集合组.insert(预期.外部关系集合组.end(),角色保护.外部关系集合组.begin(),角色保护.外部关系集合组.end());
            }
            首次采用.emplace(原所求项首次采用准备{*补问.节点组.front().快照,std::move(原请求.完整保护),
                std::move(预期),答复->节点});
            v={答复->节点,新问题答案来源::消息转换,参数->对象->节点,值->类型,
                新值陈述值种类::准确整数,std::to_string(*整数),{},{},值->单位,{},{}};
        } else if(正式.信息) {
            const auto& a=*正式.信息;
            v={a.答复.答复,新问题答案来源::消息转换,a.规格.目标存在,a.规格.特征类型,
                新值陈述值种类::准确整数,std::to_string(a.答复.准确整数),{},{},a.规格.单位,{},{}};
        } else {
            // 旧式问题的答案采用判定沿现行治理。
            for(const auto other:读取多节点字段(需求树根节点,被认知需求登记字段)) {
                const auto o=读取需求治理信息(other);
                if(!o)return 结束(W::前提已变化);
                if(o->目标形式内容来源==out.答案信息)return 结束(W::答案已被采用);
            }
            // 同问题的全部答案（7240 §5.5第4项）：值不同不写。
            std::optional<新语言问题信息> 问题;
            for(auto& x:接收认知语言读取接口_->查询同结构问题(Dn,*t.目标存在节点,*t.目标特征类型概念节点))
                if(x.答案&&x.答案->答案信息==*out.答案信息&&转补问答案来源(x.答案->来源)==Q->补问答案->来源)问题=std::move(x);
            if(!问题)throw std::logic_error("field question answer has no matching outbound question");
            std::vector<新问题答案信息> 全部;
            for(const auto& a:接收认知语言读取接口_->查找问题答案(问题->问题节点).答案组) {
                auto v=接收认知语言读取接口_->读取问题答案信息(a.答案信息);
                if(!v)throw std::logic_error("structure-matched answer information unreadable");
                全部.push_back(std::move(*v));
            }
            const auto 本答案=std::find_if(全部.begin(),全部.end(),[&](const auto& v){return v.信息节点==*out.答案信息;});
            if(本答案==全部.end())throw std::logic_error("registered answer not among structure-matched answers");
            v=*本答案;
            if(std::any_of(全部.begin(),全部.end(),[&](const auto& x){return !答案值相同(x,v);}))
                return 结束(W::答案冲突,L"同一问题有多条值不同的答案 条数="+std::to_wstring(全部.size()));
        }
        std::optional<std::pair<std::int64_t,稳定编码>> 已知域采用;
        // 目标形式由值陈述推出（计划 v0.5 §3.5第2项）：具体值/闭区间→值，方向→变化方向；形式与载荷同次写入。
        auto 新目标=t;
        if(v.值种类==新值陈述值种类::变化方向) {
            if(!v.方向)throw std::logic_error("direction answer without direction");
            if((t.目标形式&&*t.目标形式!=新需求目标形式::变化方向)||t.目标值域概念节点||t.目标比较关系概念节点)
                return 结束(W::答案不可用,L"方向答案与已知目标形式或载荷不相容");
            新目标.目标形式=新需求目标形式::变化方向;
            新目标.目标变化方向=*v.方向==新语言知识特征方向::增加 ? 新需求变化方向::增加 : 新需求变化方向::减少;
        } else if(v.值种类==新值陈述值种类::准确整数||v.值种类==新值陈述值种类::整数闭区间) {
            if((t.目标形式&&*t.目标形式!=新需求目标形式::值)||t.目标变化方向)
                return 结束(W::答案不可用,L"值答案与已知目标形式或载荷不相容");
            const auto FT=*t.目标特征类型概念节点;
            const auto r=特征概念服务_.读取特征概念定义保护(FT);
            if(r.前提已变化)return 结束(W::前提已变化);
            if(r.状态==基础结构操作状态::资源失败)return 结束(W::资源失败);
            if(r.状态!=基础结构操作状态::已完成||!r.信息)throw std::logic_error("demand target FT unreadable");
            const auto& def=r.信息->定义;
            if(r.信息->实例所属特征类型!=FT||def.材料类型!=特征概念材料物理类型::I64标量||def.单位!=v.单位)
                return 结束(W::答案不可用,L"目标特征类型不是同单位I64标量");
            if (关系数值答复 && !并需求保护(首次采用->原请求保护,r.预期节点组))
                return 结束(W::前提已变化);
            bool ok1=true,ok2=true;
            const auto lo=答案整数(v.准确整数 ? *v.准确整数 : *v.区间下界,ok1);
            const auto hi=v.准确整数 ? lo : 答案整数(*v.区间上界,ok2);
            if(!ok1||!ok2)return 结束(W::答案不可用,L"答案整数超出I64");
            auto 目标值域上位 = FT;
            if(正式.信息 && !正式.信息->规格.已知成员版本.empty()) {
                if(!v.准确整数||lo!=hi)
                    return 结束(W::答案不可用,L"开放值域只采用原所求项的正式准确整数");
                using C=特征概念规则状态;
                const auto& 规格=正式.信息->规格;
                const auto 读=特征概念服务_.读取I64已知值域版成员状态(
                    FT,规格.已知成员版本,规格.规范来源,lo,规格.单位);
                if(读.状态==C::资源失败)return 结束(W::资源失败);
                if(读.状态==C::前提已变化)return 结束(W::前提已变化);
                if(读.状态==C::材料类型不相容)return 结束(W::答案不可用,L"开放值域类型或单位不相容");
                if(读.状态!=C::已完成||!读.成员状态)throw std::logic_error("known integer membership read failed");
                if(读.定义来源!=规格.规范来源||读.已知成员节点组!=规格.已知成员版本)
                    return 结束(W::前提已变化,L"原所求项的开放值域版本已过期");
                if(读.成员状态==I64已知值成员状态::未覆盖)
                    return 结束(W::答案不可用,L"开放值域未覆盖该准确值");
                if(读.成员状态==I64已知值成员状态::父域明确排除)
                    return 结束(W::答案不可用,L"正式父域排除了该准确值");
                if(!读.依据 || !读.值域概念)
                    throw std::logic_error("known integer member has no qualified owner or source");
                目标值域上位 = *读.值域概念;
                已知域采用.emplace(lo,*读.依据);
            } else {
                if(正式.信息 && (lo<正式.信息->规格.下界 || hi>正式.信息->规格.上界))
                    return 结束(W::答案不可用,L"答案值不在原所求项的封闭区间内");
                const auto* ranges=std::get_if<std::vector<特征概念I64闭区间>>(&def.值域);
                if(!ranges||lo>hi||std::none_of(ranges->begin(),ranges->end(),[&](const auto& x){return x.下界<=lo&&x.上界>=hi;}))
                    return 结束(W::答案不可用,L"答案值不在目标特征类型准入值域内");
            }
            特征概念定义 target{def.材料类型,std::vector<特征概念I64闭区间>{{lo,hi}},def.单位,def.比较规则,def.聚合规则,{}};
            const auto tc=特征概念服务_.建立或取得特征概念强类型(target,特征值服务_,目标值域上位);
            if(tc.状态==特征概念规则状态::资源失败)return 结束(W::资源失败);
            if(tc.状态==特征概念规则状态::前提已变化)return 结束(W::前提已变化);
            if(tc.状态!=特征概念规则状态::已完成&&tc.状态!=特征概念规则状态::无变化)return 结束(W::目标内容依赖未就绪);
            if(!tc.概念节点)throw std::logic_error("target domain creation returned no node");
            if (t.目标值域概念节点 && t.目标值域概念节点 != tc.概念节点)
                return 结束(W::答案不可用,L"值答案与已知目标载荷不一致");
            新目标.目标形式 = 新需求目标形式::值;
            新目标.目标值域概念节点 = tc.概念节点;
            const std::vector<二次特征概念输入定义> 比较输入{
                {0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,FT},
                {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,FT}};
            if (关系数值答复 && t.目标比较关系概念节点) {
                const auto 读取 = 二次特征概念服务_.读取二次特征定义保护(*t.目标比较关系概念节点);
                if (读取.前提已变化 || 读取.状态 == 基础结构操作状态::节点不存在)
                    return 结束(W::前提已变化);
                if (读取.状态 == 基础结构操作状态::资源失败) return 结束(W::资源失败);
                if (读取.状态 != 基础结构操作状态::已完成 || !读取.信息)
                    throw std::logic_error("existing demand comparison is unreadable");
                const auto& 比较 = *读取.信息;
                if (比较.算法 != 二次特征算法::有向特征差值 || 比较.输入定义组 != 比较输入
                    || 比较.参照特征概念节点 != tc.概念节点
                    || std::ranges::find(比较.结果域种类组,二次特征结果域种类::包含于参照值域) == 比较.结果域种类组.end())
                    return 结束(W::答案不可用,L"单点值与已经采用的比较合同不一致");
                if (!并需求保护(首次采用->原请求保护,读取.预期节点组)) return 结束(W::前提已变化);
            } else {
                const auto 比较 = 二次特征概念服务_.建立或取得默认二次特征概念(
                    二次特征算法::有向特征差值,比较输入,*tc.概念节点);
                const auto 结果域 = 比较.概念节点
                    ? 二次特征概念服务_.建立或取得参照结果域概念(
                        *比较.概念节点,二次特征结果域种类::包含于参照值域)
                    : 比较;
                using C = 二次特征概念操作状态;
                if (结果域.状态 == C::资源失败) return 结束(W::资源失败);
                if (结果域.概念节点) {
                    if (t.目标比较关系概念节点 && t.目标比较关系概念节点 != 结果域.概念节点)
                        return 结束(W::答案不可用,L"值答案与已知目标载荷不一致");
                    新目标.目标比较关系概念节点 = 结果域.概念节点;
                } else {
                    if (!关系数值答复) return 结束(W::目标内容依赖未就绪);
                    if (结果域.状态 == C::特征概念不存在 || 结果域.状态 == C::概念不存在)
                        return 结束(W::前提已变化);
                    if (结果域.状态 == C::值域不合法 && 比较.概念节点) {
                        // 旧结果域入口也可能把更新失败归为值域不合法。只有正式定义明确排除单点才保留部分目标。
                        const auto 读取 = 二次特征概念服务_.读取二次特征定义保护(*比较.概念节点);
                        if (读取.前提已变化 || 读取.状态 == 基础结构操作状态::节点不存在)
                            return 结束(W::前提已变化);
                        if (读取.状态 == 基础结构操作状态::资源失败) return 结束(W::资源失败);
                        if (读取.状态 != 基础结构操作状态::已完成 || !读取.信息)
                            throw std::logic_error("comparison output definition is unreadable");
                        if (读取.信息->算法 != 二次特征算法::有向特征差值 || 读取.信息->输入定义组 != 比较输入
                            || 读取.信息->参照特征概念节点 != tc.概念节点)
                            return 结束(W::前提已变化);
                        const auto* 允许域 = std::get_if<std::vector<特征概念I64闭区间>>(&读取.信息->输出特征概念.值域);
                        if (!允许域 || std::ranges::any_of(*允许域,[&](const auto& 区间) {
                            return 区间.下界 <= lo && lo <= 区间.上界;
                        })) throw std::logic_error("comparison result domain failed with a covered demand value");
                        if (!并需求保护(首次采用->原请求保护,读取.预期节点组)) return 结束(W::前提已变化);
                    } else if (结果域.状态 != C::未找到 && 结果域.状态 != C::算法不适用) {
                        throw std::logic_error("default comparison creation failed for a qualified demand value");
                    }
                    // 比较材料尚不能覆盖本目标，需求事务仍采用已核准的单点值和答复来源。
                }
            }
        } else return 结束(W::答案不可用,L"答案值种类不能推出目标形式 种类="+std::to_wstring(static_cast<int>(v.值种类)));
        if(正式.信息) {
            const auto& a=*正式.信息;
            const auto& 来源=*D->首次接收认知来源;
            const auto 角色=接收认知语言读取接口_->读取正式消息角色(来源.键.接收消息节点,新外设消息方向::接收);
            using R=新接收指代调用状态;
            if(角色.状态==R::资源失败)return 结束(W::资源失败);
            if(角色.状态==R::结构不一致)throw std::logic_error("original request scene evidence is inconsistent");
            if(角色.状态!=R::已完成||!角色.信息||!角色.信息->事实)return 结束(W::前提已变化);
            if(角色.信息->内部交互场景!=a.内部交互场景||角色.信息->说话者!=a.受询者
                ||角色.信息->受话者!=a.询问者||(!D->首次主体来源 && D->需求主体存在节点!=a.受询者))
                return 结束(W::答案不可用,L"答复与原请求的内部交互场景或双端不一致");
            新部分服务要求目标 原请求目标;
            原请求目标.目标存在节点=t.目标存在节点;
            原请求目标.目标特征类型概念节点=t.目标特征类型概念节点;
            auto 原请求=读取接收认知需求来源保护(*接收认知语言读取接口_,特征服务_,来源,
                D->需求主体存在节点,原请求目标,false,D->首次主体来源);
            using S=新需求操作状态;
            if(原请求.状态==S::资源失败)return 结束(W::资源失败);
            if(原请求.状态==S::前提已变化)return 结束(W::前提已变化);
            if(原请求.状态==S::目标内容依赖未就绪)return 结束(W::目标内容依赖未就绪);
            if(原请求.状态!=S::已找到)return 结束(W::答案不可用,L"原已采用请求未通过首次补全核验");
            const auto 补问=全局基础数据集.查询节点组完整结构({Qn});
            if(补问.状态==基础结构操作状态::资源失败)return 结束(W::资源失败);
            if(补问.状态!=基础结构操作状态::已完成||补问.节点组.size()!=1
                ||!补问.节点组.front().快照||读取需求治理信息(Qn)!=Q)return 结束(W::前提已变化);
            if(已知域采用) {
                using C=特征概念规则状态;
                const auto& [值,依据]=*已知域采用;
                const auto 复核=特征概念服务_.读取I64已知值域版成员状态(
                    a.规格.特征类型,a.规格.已知成员版本,a.规格.规范来源,值,a.规格.单位);
                if(复核.状态==C::资源失败)return 结束(W::资源失败);
                if(复核.状态==C::前提已变化||复核.状态==C::材料类型不相容)return 结束(W::前提已变化);
                if(复核.状态!=C::已完成)throw std::logic_error("known integer membership recheck failed");
                if(复核.定义来源!=a.规格.规范来源||复核.已知成员节点组!=a.规格.已知成员版本
                    ||复核.成员状态!=I64已知值成员状态::已收录||复核.依据!=依据
                    ||!并需求保护(原请求.完整保护,复核.保护组))
                    return 结束(W::前提已变化,L"写回前开放值域版本或成员依据已变化");
            }
            auto 预期=std::move(正式.信息->有效预期);
            const auto& 角色保护=角色.信息->证据预期;
            预期.节点组.insert(预期.节点组.end(),角色保护.节点组.begin(),角色保护.节点组.end());
            预期.字段集合组.insert(预期.字段集合组.end(),角色保护.字段集合组.begin(),角色保护.字段集合组.end());
            预期.外部关系集合组.insert(预期.外部关系集合组.end(),
                角色保护.外部关系集合组.begin(),角色保护.外部关系集合组.end());
            首次采用.emplace(原所求项首次采用准备{*补问.节点组.front().快照,std::move(原请求.完整保护),
                std::move(预期),a.答复.答复});
        }
        const auto 写=更新被认知需求信息内部({Dn,*D,新目标,std::nullopt},*out.答案信息,std::nullopt,
            首次采用 ? &*首次采用 : nullptr);
        using S=新需求操作状态;
        switch(写.状态) {
        case S::已修改:发出需求就绪通知(Dn);return 结束(W::已写入);
        case S::前提已变化:case S::需求不存在:return 结束(W::前提已变化);
        case S::资源失败:return 结束(W::资源失败);
        case S::目标内容依赖未就绪:return 结束(W::目标内容依赖未就绪);
        default:return 结束(W::答案不可用,L"需求owner拒绝写入 状态="+std::to_wstring(static_cast<int>(写.状态)));
        }
    }catch(const std::bad_alloc&){return 结束(W::资源失败);}
    catch(const std::length_error&){return 结束(W::资源失败);}
    catch(const std::exception& e){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按补问答案写入被认知需求",L"答案读取或写入工程故障",e.what());}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按补问答案写入被认知需求",L"答案读取或写入工程故障");}
}


namespace {
// 仅凭本进程实际建树成功回执，容许后续首次建根。重开的空树不能证明尚未建过自我。
稳定编码 本进程新建空需求树{};

基础结构操作状态 定位需求树已加锁(bool 允许建立) {
    using S = 基础结构操作状态;
    if (!结构键内部::绑定字段键(全局基础数据集, 需求结构键, 允许建立)) return S::内部不一致;
    const auto 读取 = [] {
        return 全局基础数据集.查询字段引用节点结构(需求树根节点类型, 节点类型字段);
    };
    auto 读 = 读取();
    if (读.状态 != S::已完成) return 读.状态 == S::资源失败 ? S::资源失败 : S::内部不一致;
    auto 预期 = 需求树根节点;
    if (读.引用字段组.empty() && 读.来源节点组.empty() && !有效(预期) && 允许建立) {
        const auto 建 = 全局基础数据集.原子建立节点({std::nullopt, {{节点类型字段, 需求树根节点类型}}});
        if (建.状态 != S::已完成 || !建.节点) return 建.状态 == S::资源失败 ? S::资源失败 : S::内部不一致;
        预期 = *建.节点;
        本进程新建空需求树 = 预期;
        读 = 读取();
    }
    if (读.状态 == S::资源失败) return S::资源失败;
    if (读.状态 != S::已完成 || 读.引用字段组.size() != 1 || 读.来源节点组.size() != 1)
        return S::内部不一致;
    const auto 根 = 读.来源节点组.front().节点.编码;
    if (!有效(根) || (有效(预期) && 根 != 预期) || 读.引用字段组.front().所属节点 != 根
        || 读取唯一节点字段(根, 节点类型字段) != 需求树根节点类型) return S::内部不一致;
    需求树根节点 = 根;
    return S::已完成;
}
}

基础结构操作状态 新_需求类::定位既有本能双根(稳定编码& 自我) noexcept {
    using S = 基础结构操作状态;
    自我 = {};
    try {
        std::lock_guard 锁(新需求互斥);
        const bool 树在本进程 = 有效(需求树根节点);
        if (!树在本进程) {
            const std::array 首键{需求结构键.front().标记};
            const auto 读 = 读取基础结构自键(全局基础数据集, 首键);
            if (读.状态 != S::已完成) {
                if (读.状态 == S::节点不存在 && (有效(安全根需求节点) || 有效(服务根需求节点)
                    || std::ranges::any_of(需求结构键, [](const auto& 键) { return 有效(*键.节点); })))
                    return S::内部不一致;
                return 读.状态;
            }
        }
        const auto 状态 = 定位需求树已加锁(false);
        if (状态 != S::已完成) return 状态;
        const auto 安全 = 读取唯一节点字段(需求树根节点, 安全根登记字段);
        const auto 服务 = 读取唯一节点字段(需求树根节点, 服务根登记字段);
        if (!安全 && !服务 && 本进程新建空需求树 == 需求树根节点 && !有效(安全根需求节点) && !有效(服务根需求节点)) {
            const auto 树 = 全局基础数据集.查询完整节点结构(需求树根节点);
            if (树.状态 == S::资源失败) return S::资源失败;
            if (树.状态 == S::已完成 && 树.结构 && 树.结构->字段组.size() == 1) return S::节点不存在;
        }
        if (!安全 || !服务 || *安全 == *服务 || 读取唯一I64字段(需求树根节点, 需求归属格式字段) != 1
            || (有效(安全根需求节点) && *安全 != 安全根需求节点)
            || (有效(服务根需求节点) && *服务 != 服务根需求节点)) return S::内部不一致;
        const auto 主体 = 读取唯一节点字段(*安全, 目标存在字段);
        if (!主体 || !有效(*主体) || 读取唯一节点字段(*服务, 目标存在字段) != 主体) return S::内部不一致;
        for (const auto 根 : {*安全, *服务}) {
            const auto 角色 = 根 == *安全 ? 新需求根角色::安全 : 新需求根角色::服务;
            if (读取唯一节点字段(根, 节点类型字段) != 需求节点类型
                || 读取唯一节点字段(根, 需求主体字段) != 主体
                || 读取唯一I64字段(根, 根角色字段) != static_cast<std::int64_t>(角色)
                || 读取唯一I64字段(根, 需求执行域字段) != static_cast<std::int64_t>(新需求执行域::自我执行))
                return S::内部不一致;
        }
        const auto 安全类型 = 读取唯一节点字段(*安全, 目标特征类型字段);
        const auto 服务类型 = 读取唯一节点字段(*服务, 目标特征类型字段);
        if (!安全类型 || !服务类型 || 安全类型 == 服务类型) return S::内部不一致;
        安全根需求节点 = *安全;
        服务根需求节点 = *服务;
        自我 = *主体;
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

bool 新_需求类::初始化() noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (结构已初始化()) return 结构仍存在();
        return 定位需求树已加锁(true) == 基础结构操作状态::已完成;
    } catch (...) {
        return false;
    }
}

新需求操作状态 新_需求类::确保目标特征实例承载内部(稳定编码 D) noexcept {
    using S = 新需求操作状态;
    try { return 确保目标特征实例承载可抛内部(D); }
    // 已挂接事实保留；重入时得无变化。内部不一致等真实结构错误仍终止。
    catch (新需求目标定义核验状态 s) {
        if (s == 新需求目标定义核验状态::前提已变化) return S::前提已变化;
        if (s == 新需求目标定义核验状态::依赖未就绪) return S::目标内容依赖未就绪;
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求目标实例迁移", L"五字段迁移核验工程故障；不回滚已挂接需求。");
    }
    catch (const 需求物理读取失败& e) {
        if (e.原因 == 基础结构操作状态::资源失败) return S::资源失败;
        if (e.原因 == 基础结构操作状态::节点不存在) return S::前提已变化;
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求目标实例迁移", L"五字段迁移物理读取工程故障；不回滚已挂接需求。");
    }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求目标实例迁移", L"五字段迁移工程故障；不回滚已挂接需求。"); }
}

新需求操作状态 新_需求类::确保目标特征实例承载可抛内部(稳定编码 D) {
    using S = 新需求操作状态;
    std::vector<稳定编码> 私有F;
    bool 已挂接 = false;
    const auto 清理 = [&]() noexcept {
        if (已挂接 || 私有F.empty()) return;
        auto p = 特征服务_.准备特征组清理(私有F, {});
        if (p.状态 != 新特征清理准备状态::已准备 || !p.准备)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求目标实例迁移", L"未挂接特征不能安全清理，保留现场。");
        特征服务_.执行已准备特征组清理(*p.准备); 私有F.clear();
    };
    try {
        std::lock_guard demandLock(新需求互斥);
        std::lock_guard featureLock(领域同步内部::存在特征互斥);
        const 需求目标读取上下文 ctx{特征服务_, 特征概念服务_};
        const auto 原始 = 全局基础数据集.查询节点组完整结构({D});
        if (原始.状态 == 基础结构操作状态::资源失败) return S::资源失败;
        要求需求物理(原始.状态 == 基础结构操作状态::已完成 && 原始.节点组.size() == 1);
        if (!原始.节点组.front().快照) return S::需求不存在;
        const auto raw = *原始.节点组.front().快照;
        const auto before = 解码需求治理物理(ctx, raw.结构);
        const bool 已有F承载 = 是F承载需求(raw.结构);
        if (已有F承载 && std::any_of(raw.结构.字段组.begin(), raw.结构.字段组.end(),
                [](const auto& f) { return f.字段节点 == 目标取值位置字段; })) return S::无变化;
        const std::size_t 首项 = 已有F承载 ? 5 : 0;
        const auto keys = 需求目标字段键(); const auto slots = 需求目标字段槽();
        私有F.reserve(keys.size());
        for (std::size_t i = 首项; i < keys.size(); ++i) {
            const auto root = 特征概念服务_.读取先天特征类型槽(slots[i]);
            if (root.状态 == 特征概念规则状态::资源失败) { 清理(); return S::资源失败; }
            if (root.状态 == 特征概念规则状态::前提已变化) { 清理(); return S::前提已变化; }
            if (root.状态 == 特征概念规则状态::值不存在 || root.状态 == 特征概念规则状态::读取接口未装配) {
                清理(); return S::目标内容依赖未就绪;
            }
            要求需求物理(root.状态 == 特征概念规则状态::已完成 && root.类型根);
            const auto f = 特征服务_.建立特征强类型(*root.类型根, std::nullopt);
            if (f.状态 == 新特征写入状态::资源失败) { 清理(); return S::资源失败; }
            要求需求物理(f.状态 == 新特征写入状态::已完成 && f.特征节点);
            私有F.push_back(*f.特征节点);
            const auto it = std::find_if(raw.结构.字段组.begin(), raw.结构.字段组.end(), [&](const auto& v) { return v.字段节点 == keys[i]; });
            if (it != raw.结构.字段组.end()) {
                新特征准确值 value;
                if (const auto* ref = std::get_if<稳定编码>(&it->内容)) value = *ref;
                else {
                    const auto* v = std::get_if<基础值>(&it->内容);
                    const auto* n = v ? std::get_if<std::int64_t>(&v->材料) : nullptr;
                    要求需求物理(n); value = *n;
                }
                const auto added = 特征服务_.添加特征值(*f.特征节点, value);
                if (added.状态 == 新特征写入状态::资源失败) { 清理(); return S::资源失败; }
                要求需求物理(added.状态 == 新特征写入状态::已完成 || added.状态 == 新特征写入状态::无变化);
            } else if (keys[i] == 目标取值位置字段) {
                const auto added = 特征服务_.添加特征值(*f.特征节点, 新特征准确值{std::int64_t{1}});
                if (added.状态 == 新特征写入状态::资源失败) { 清理(); return S::资源失败; }
                要求需求物理(added.状态 == 新特征写入状态::已完成 || added.状态 == 新特征写入状态::无变化);
            }
        }
        // F全部建立后才捕获依赖，避免本次合法FC引用计数变化使旧预期失效。
        基础节点组追加请求 request; request.预期联合节点组.push_back(raw);
        for (std::size_t i = 首项; i < keys.size(); ++i) {
            const auto f = 特征服务_.读取特征完整保护(私有F[i - 首项]);
            if (f.状态 == 新特征完整读取状态::资源失败) { 清理(); return S::资源失败; }
            if (f.状态 == 新特征完整读取状态::前提已变化) { 清理(); return S::前提已变化; }
            要求需求物理(f.状态 == 新特征完整读取状态::已读取 && f.信息);
            if (!并需求保护(request.预期联合节点组, f.信息->完整保护组)) { 清理(); return S::前提已变化; }
            const auto it = std::find_if(raw.结构.字段组.begin(), raw.结构.字段组.end(), [&](const auto& v) { return v.字段节点 == keys[i]; });
            if (it == raw.结构.字段组.end()) request.追加字段组.push_back({D, keys[i], 私有F[i - 首项]});
            else request.替换字段组.push_back({it->编码, 私有F[i - 首项]});
        }
        if (!已有F承载) request.追加字段组.push_back({D, 需求目标承载格式字段, 基础值{std::int64_t{2}}});
        const auto commit = 全局基础数据集.原子追加节点组(request);
        if (commit.状态 == 基础节点组追加状态::预期不符) { 清理(); return S::前提已变化; }
        if (commit.状态 == 基础节点组追加状态::资源失败) { 清理(); return S::资源失败; }
        要求需求物理(commit.状态 == 基础节点组追加状态::已完成); 已挂接 = true;
        要求需求物理(读取需求治理物理(ctx, D) == before);
        return S::已修改;
    } catch (const std::bad_alloc&) {
        if (已挂接) throw;
        清理(); return S::资源失败;
    } catch (const std::length_error&) {
        if (已挂接) throw;
        清理(); return S::资源失败;
    }
    catch (新需求目标定义核验状态 s) {
        if(s!=新需求目标定义核验状态::前提已变化) { 清理(); throw; }
        if (已挂接) throw;
        清理(); return S::前提已变化;
    }
    catch (...) { 清理(); throw; }
}

新需求操作状态 新_需求类::要求目标特征实例承载(稳定编码 D) noexcept {
    // 需求已成立且旧五字段形状可读：非已修改/无变化原样上抛，不回滚；下次出生或启动迁移重做。
    if (!目标特征实例承载已启用_) return 新需求操作状态::无变化;
    return 确保目标特征实例承载内部(D);
}

新需求操作状态 新_需求类::启用目标特征实例承载() noexcept {
    try {
        std::lock_guard lock(新需求互斥);
        if (!结构仍存在()) return 新需求操作状态::尚未初始化;
        const auto all = 查询全部需求记录();
        if (all.状态 != 新需求操作状态::已找到) return all.状态;
        std::set<稳定编码> ids;
        for (const auto& d : all.需求组) ids.insert(d.节点);
        for (const auto& d : all.待完善需求组) ids.insert(d.节点);
        bool changed = false;
        for (const auto D : ids) {
            const auto s = 确保目标特征实例承载内部(D);
            if (s != 新需求操作状态::已修改 && s != 新需求操作状态::无变化) return s;
            changed = changed || s == 新需求操作状态::已修改;
        }
        目标特征实例承载已启用_ = true;
        return changed ? 新需求操作状态::已修改 : 新需求操作状态::无变化;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"启用需求目标实例承载", L"迁移读取工程故障，禁止开放线程。"); }
}

新需求操作状态 新_需求类::迁移既有自我需求归属(稳定编码 唯一自我) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (!存在服务_.是存在节点(唯一自我)) return 新需求操作状态::目标存在不合法;
        const auto 格式组 = 全局基础数据集.查询字段(需求树根节点, 需求归属格式字段);
        if (!格式组.empty()) {
            if (读取唯一I64字段(需求树根节点, 需求归属格式字段) != 1)
                return 新需求操作状态::结构不一致;
            const auto 全集 = 查询全部需求记录();
            if (全集.状态 != 新需求操作状态::已找到) return 全集.状态;
            const auto 列表全集 = 查询全部需求列表();
            if (列表全集.状态 != 新需求操作状态::已找到) return 列表全集.状态;
            for (const auto& d : 全集.需求组)
                if (d.执行域 == 新需求执行域::自我执行 && d.需求主体存在节点 != 唯一自我)
                    return 新需求操作状态::结构不一致;
            return 新需求操作状态::无变化;
        }
        if (!全局基础数据集.查询字段(需求树根节点, 被认知需求登记字段).empty())
            return 新需求操作状态::结构不一致;
        std::vector<稳定编码> 节点组{需求树根节点};
        for (const auto& f : 全局基础数据集.查询目标字段(需求节点类型, 节点类型字段))
            节点组.push_back(f.所属节点);
        for (const auto& f : 全局基础数据集.查询目标字段(需求列表项节点类型, 节点类型字段))
            节点组.push_back(f.所属节点);
        std::sort(节点组.begin(), 节点组.end());
        if (std::adjacent_find(节点组.begin(), 节点组.end()) != 节点组.end())
            return 新需求操作状态::结构不一致;
        const auto 快照 = 全局基础数据集.查询节点组完整结构(节点组);
        要求需求物理(快照.状态 == 基础结构操作状态::已完成 && 快照.节点组.size() == 节点组.size());
        基础节点组追加请求 发布;
        std::map<稳定编码, 新需求治理信息> 需求;
        std::map<稳定编码, 新需求列表项信息> 列表;
        for (const auto& 项 : 快照.节点组) {
            要求需求物理(项.快照.has_value());
            const auto& s = *项.快照;
            发布.预期联合节点组.push_back(s);
            if (s.结构.节点.编码 == 需求树根节点) {
                需求物理游标 根游标{s.结构, {}};
                要求需求物理(根游标.引用(节点类型字段) == 需求树根节点类型
                    && 根游标.引用(安全根登记字段) == 安全根需求节点
                    && 根游标.引用(服务根登记字段) == 服务根需求节点);
                (void)根游标.引用组(需求列表项字段);
                要求需求物理(根游标.引用组(服务取得实例登记字段).empty());
                要求需求物理(根游标.引用组(被认知需求登记字段).empty()
                    && !根游标.数值(需求归属格式字段, false));
                根游标.完成();
                continue;
            }
            if (是需求类型节点(s.结构.节点.编码)) {
                const auto d = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, s.结构, true);
                if (d.认知来源 || (有效(d.需求主体存在节点)
                    && (d.需求主体存在节点 != 唯一自我 || d.执行域 != 新需求执行域::自我执行)))
                    return 新需求操作状态::结构不一致;
                if (!有效(d.需求主体存在节点)) {
                    发布.追加字段组.push_back({d.节点, 需求主体字段, 唯一自我});
                    发布.追加字段组.push_back({d.节点, 需求执行域字段,
                        基础值{static_cast<std::int64_t>(新需求执行域::自我执行)}});
                }
                需求.emplace(d.节点, d);
            } else 列表.emplace(s.结构.节点.编码, 解码需求列表物理(s.结构));
        }
        if (!需求.contains(安全根需求节点) || !需求.contains(服务根需求节点))
            return 新需求操作状态::结构不一致;
        const auto& 安全 = 需求.at(安全根需求节点); const auto& 服务 = 需求.at(服务根需求节点);
        if (安全.根角色 != 新需求根角色::安全 || 服务.根角色 != 新需求根角色::服务
            || !安全.完整目标 || !服务.完整目标 || 安全.完整目标->目标存在节点 != 唯一自我
            || 服务.完整目标->目标存在节点 != 唯一自我
            || 读取唯一节点字段(需求树根节点, 安全根登记字段) != 安全根需求节点
            || 读取唯一节点字段(需求树根节点, 服务根登记字段) != 服务根需求节点)
            return 新需求操作状态::结构不一致;
        for (const auto& [编码, d] : 需求) {
            std::set<稳定编码> 访问;
            auto 当前 = 编码;
            while (true) {
                if (!访问.insert(当前).second || !需求.contains(当前)) return 新需求操作状态::结构不一致;
                const auto& p = 需求.at(当前);
                if (p.根角色) break;
                if (!p.父需求节点) return 新需求操作状态::结构不一致;
                当前 = *p.父需求节点;
            }
            if (当前 != 安全根需求节点 && 当前 != 服务根需求节点) return 新需求操作状态::结构不一致;
        }
        const auto 登记 = 读取多节点字段(需求树根节点, 需求列表项字段);
        if (登记.size() != 列表.size()) return 新需求操作状态::结构不一致;
        std::set<稳定编码> 覆盖;
        using 迁移列表键 = std::tuple<std::optional<新需求根角色>, 稳定编码,
            稳定编码, 新需求目标形式, std::optional<稳定编码>,
            std::optional<稳定编码>, std::optional<新需求变化方向>>;
        std::set<迁移列表键> 列表键组;
        for (const auto& [编码, l] : 列表) {
            if (!列表键组.emplace(l.根角色, l.目标存在节点, l.目标.目标特征类型概念节点,
                    l.目标.目标形式, l.目标.目标值域概念节点, l.目标.目标比较关系概念节点,
                    l.目标.目标变化方向).second) return 新需求操作状态::结构不一致;
            if (std::count(登记.begin(), 登记.end(), 编码) != 1) return 新需求操作状态::结构不一致;
            const auto 列表反查 = 全局基础数据集.查询目标字段(编码, 需求列表项字段);
            if (列表反查.size() != 1 || 列表反查.front().所属节点 != 需求树根节点)
                return 新需求操作状态::结构不一致;
            for (const auto 成员 : l.需求节点组) {
                if (!需求.contains(成员) || !覆盖.insert(成员).second) return 新需求操作状态::结构不一致;
                const auto 成员反查 = 全局基础数据集.查询目标字段(成员, 列表成员字段);
                if (成员反查.size() != 1 || 成员反查.front().所属节点 != 编码)
                    return 新需求操作状态::结构不一致;
                const auto& d = 需求.at(成员);
                if (!d.完整目标 || d.完整目标->目标存在节点 != l.目标存在节点
                    || d.完整目标->目标 != l.目标 || d.根角色 != l.根角色)
                    return 新需求操作状态::结构不一致;
            }
        }
        if (覆盖.size() != 需求.size()) return 新需求操作状态::结构不一致;
        发布.追加字段组.push_back({需求树根节点, 需求归属格式字段, 基础值{std::int64_t{1}}});
        const auto 写入 = 全局基础数据集.原子追加节点组(发布);
        if (写入.状态 != 基础节点组追加状态::已完成)
            return 写入.状态 == 基础节点组追加状态::资源失败 ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
        const auto 回读 = 查询全部需求记录();
        要求需求物理(回读.状态 == 新需求操作状态::已找到);
        return 新需求操作状态::已修改;
    } catch (const 需求物理读取失败&) { return 新需求操作状态::结构不一致; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"迁移需求归属", L"需求归属迁移工程异常"); }
}

新需求双根初始化结果 新_需求类::建立或取得本能双根(
    const 新需求双根初始化请求& 请求) noexcept {
    新需求双根初始化结果 结果;
    try {
        std::lock_guard 锁(新需求互斥);
        if (!结构仍存在()) {
            结果.状态 = 新需求操作状态::尚未初始化;
            return 结果;
        }
        if (请求.安全根.初始权重 < 0 || 请求.服务根.初始权重 < 0) {
            结果.状态 = 新需求操作状态::权重不合法;
            return 结果;
        }

        const auto 核验根定义 = [&](const 新根需求定义& 定义)
            -> std::optional<稳定编码> {
            if (定义.目标.引用内容定位 || 定义.目标.新增成员来源见证 || !存在服务_.是存在节点(定义.目标存在节点)
                || !目标形状合法(定义.目标)
                || 定义.目标.目标形式 != 新需求目标形式::值 || 定义.目标.目标变化方向) {
                return std::nullopt;
            }
            const auto 目标存在 = 存在服务_.获取存在(定义.目标存在节点);
            const auto 目标根 = 取得特征类型根(
                定义.目标.目标特征类型概念节点, 特征概念服务_);
            if (!目标存在 || !目标根
                || *目标根 != 定义.目标.目标特征类型概念节点) {
                return std::nullopt;
            }
            const auto 目标值域 = 特征概念服务_.获取特征概念(*定义.目标.目标值域概念节点);
            const auto 比较关系 = 二次特征概念服务_.获取二次特征概念(*定义.目标.目标比较关系概念节点);
            const auto 域类型根=取得特征类型根(*定义.目标.目标值域概念节点,特征概念服务_);
            constexpr auto 最大值=(std::numeric_limits<std::int64_t>::max)();
            const auto* 区间组=目标值域 ? std::get_if<std::vector<特征概念I64闭区间>>(&目标值域->值域) : nullptr;
            const std::vector<二次特征概念输入定义> 必要输入{
                {0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,*目标根},
                {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,*目标根}};
            if (!目标值域 || 目标值域->材料类型!=特征概念材料物理类型::I64标量
                || !域类型根 || *域类型根!=*目标根 || !区间组 || 区间组->size()!=1
                || 区间组->front().下界!=最大值 || 区间组->front().上界!=最大值
                || !比较关系 || 比较关系->算法!=二次特征算法::有向特征差值
                || 比较关系->输入定义组!=必要输入 || 比较关系->结果域种类组.empty()
                || !std::all_of(比较关系->结果域种类组.begin(),比较关系->结果域种类组.end(),[](auto 关系){
                    return 关系==二次特征结果域种类::等于||关系==二次特征结果域种类::包含于参照值域;
                }) || !比较关系适用于目标(*比较关系,*目标根,*定义.目标.目标值域概念节点,特征概念服务_))
                return std::nullopt;
            std::size_t 命中数量 = 0;
            for (const auto 特征节点 : 目标存在->特征节点组) {
                const auto 特征 = 特征服务_.获取特征(特征节点);
                const auto 实际根 = 特征
                    ? 取得特征类型根(特征->特征概念节点, 特征概念服务_)
                    : std::nullopt;
                if (!特征 || !实际根) return std::nullopt;
                if (*实际根 == *目标根) ++命中数量;
            }
            return 命中数量 == 1 ? 目标根 : std::nullopt;
        };

        const auto 安全类型根 = 核验根定义(请求.安全根);
        const auto 服务类型根 = 核验根定义(请求.服务根);
        if (!安全类型根 || !服务类型根) {
            结果.状态 = 新需求操作状态::双根定义冲突;
            return 结果;
        }
        if (请求.安全根.目标存在节点 != 请求.服务根.目标存在节点
            || 请求.安全根.目标.目标特征类型概念节点
                == 请求.服务根.目标.目标特征类型概念节点) {
            结果.状态 = 新需求操作状态::双根定义冲突;
            return 结果;
        }

        const bool 已有安全 = 有效(安全根需求节点);
        const bool 已有服务 = 有效(服务根需求节点);
        if (已有安全 || 已有服务) {
            if (!已有安全 || !已有服务) {
                结果.状态 = 新需求操作状态::结构不一致;
                return 结果;
            }
            // 迁移也不能让冲突初始化请求产生写入。只在这条私有入口允许
            // 按旧形状读回，先核对两个原定义，再进入一次原子补字段。
            const auto 旧安全 = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 读取需求物理节点(安全根需求节点), true);
            const auto 旧服务 = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 读取需求物理节点(服务根需求节点), true);
            if (旧安全.根角色 != 新需求根角色::安全 || 旧服务.根角色 != 新需求根角色::服务
                || !旧安全.完整目标 || !旧服务.完整目标
                || 旧安全.完整目标->目标存在节点 != 请求.安全根.目标存在节点
                || 旧服务.完整目标->目标存在节点 != 请求.服务根.目标存在节点
                || 旧安全.完整目标->目标 != 请求.安全根.目标 || 旧服务.完整目标->目标 != 请求.服务根.目标
                || 旧安全.权重 != 请求.安全根.初始权重 || 旧服务.权重 != 请求.服务根.初始权重) {
                结果.状态 = 新需求操作状态::双根定义冲突; return 结果;
            }
            const auto 迁移 = 迁移既有自我需求归属(请求.安全根.目标存在节点);
            if (迁移 != 新需求操作状态::已修改 && 迁移 != 新需求操作状态::无变化) {
                结果.状态 = 迁移; return 结果;
            }
            const auto 安全信息 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 安全根需求节点);
            const auto 服务信息 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 服务根需求节点);
            if (!安全信息 || !服务信息
                || 安全信息->根角色 != 新需求根角色::安全
                || 服务信息->根角色 != 新需求根角色::服务
                || 安全信息->目标存在节点 != 请求.安全根.目标存在节点
                || 服务信息->目标存在节点 != 请求.服务根.目标存在节点
                || 安全信息->目标 != 请求.安全根.目标
                || 服务信息->目标 != 请求.服务根.目标
                || 安全信息->权重 != 请求.安全根.初始权重
                || 服务信息->权重 != 请求.服务根.初始权重) {
                结果.状态 = 新需求操作状态::双根定义冲突;
                return 结果;
            }
            const auto 安全列表字段组 = 全局基础数据集.查询目标字段(
                安全根需求节点, 列表成员字段);
            const auto 服务列表字段组 = 全局基础数据集.查询目标字段(
                服务根需求节点, 列表成员字段);
            const auto 安全登记 = 读取唯一节点字段(
                需求树根节点, 安全根登记字段);
            const auto 服务登记 = 读取唯一节点字段(
                需求树根节点, 服务根登记字段);
            const auto 安全列表项 = 安全列表字段组.size() == 1
                ? 读取列表项信息(安全列表字段组.front().所属节点)
                : std::nullopt;
            const auto 服务列表项 = 服务列表字段组.size() == 1
                ? 读取列表项信息(服务列表字段组.front().所属节点)
                : std::nullopt;
            if (安全列表字段组.size() != 1 || 服务列表字段组.size() != 1
                || !安全登记 || *安全登记 != 安全根需求节点
                || !服务登记 || *服务登记 != 服务根需求节点
                || !安全列表项 || !服务列表项
                || 安全列表项->根角色 != 新需求根角色::安全
                || 服务列表项->根角色 != 新需求根角色::服务
                || 安全列表项->目标存在节点 != 请求.安全根.目标存在节点
                || 服务列表项->目标存在节点 != 请求.服务根.目标存在节点
                || 安全列表项->目标 != 请求.安全根.目标
                || 服务列表项->目标 != 请求.服务根.目标
                || 安全列表项->需求节点组.size() != 1
                || 服务列表项->需求节点组.size() != 1
                || 安全列表项->需求节点组.front() != 安全根需求节点
                || 服务列表项->需求节点组.front() != 服务根需求节点) {
                结果.状态 = 新需求操作状态::结构不一致;
                return 结果;
            }
            结果.状态 = 新需求操作状态::已复用;
            结果.安全根 = 安全根需求节点;
            结果.服务根 = 服务根需求节点;
            结果.安全根列表项 = 安全列表字段组.front().所属节点;
            结果.服务根列表项 = 服务列表字段组.front().所属节点;
            for (const auto 根 : {安全根需求节点, 服务根需求节点}) {
                const auto 承载 = 要求目标特征实例承载(根);
                if (承载 != 新需求操作状态::已修改 && 承载 != 新需求操作状态::无变化) {
                    结果.状态 = 承载; return 结果;
                }
            }
            return 结果;
        }

        if (!全局基础数据集.查询字段(需求树根节点, 安全根登记字段).empty()
            || !全局基础数据集.查询字段(需求树根节点, 服务根登记字段).empty()) {
            结果.状态 = 新需求操作状态::结构不一致;
            return 结果;
        }

        const 关联检查离域通知 变更通知{关联检查通知_};
        const auto 根结构 = 全局基础数据集.查询完整节点结构(需求树根节点);
        if (根结构.状态 != 基础结构操作状态::已完成 || !根结构.结构
            || std::ranges::any_of(根结构.结构->字段组, [](const auto& 字段) {
                return 字段.字段节点 == 安全根登记字段 || 字段.字段节点 == 服务根登记字段
                    || 字段.字段节点 == 需求归属格式字段;
            })) {
            结果.状态 = 根结构.状态 == 基础结构操作状态::资源失败
                ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        基础节点组追加请求 组;
        组.预期既有节点组.push_back(*根结构.结构);
        const auto 安全材料 = 准备根材料(组, 新需求根角色::安全, 请求.安全根);
        const auto 服务材料 = 准备根材料(组, 新需求根角色::服务, 请求.服务根);
        组.追加字段组 = {
            {需求树根节点, 安全根登记字段, 安全材料.需求},
            {需求树根节点, 服务根登记字段, 服务材料.需求},
            {需求树根节点, 需求列表项字段, 安全材料.列表项},
            {需求树根节点, 需求列表项字段, 服务材料.列表项},
            {需求树根节点, 需求归属格式字段, 基础值{std::int64_t{1}}}
        };
        const auto 发表 = 全局基础数据集.原子追加节点组(组);
        if (发表.状态 != 基础节点组追加状态::已完成) {
            结果.状态 = 发表.状态 == 基础节点组追加状态::资源失败
                ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        要求需求物理(发表.新节点组.size() == 组.新节点组.size());
        本进程新建空需求树 = {};
        安全根需求节点 = 发表.新节点组[安全材料.需求.索引];
        服务根需求节点 = 发表.新节点组[服务材料.需求.索引];
        结果.状态 = 新需求操作状态::已建立;
        结果.安全根 = 安全根需求节点;
        结果.服务根 = 服务根需求节点;
        结果.安全根列表项 = 发表.新节点组[安全材料.列表项.索引];
        结果.服务根列表项 = 发表.新节点组[服务材料.列表项.索引];
        for (const auto 根 : {安全根需求节点, 服务根需求节点}) {
            const auto 承载 = 要求目标特征实例承载(根);
            if (承载 != 新需求操作状态::已修改 && 承载 != 新需求操作状态::无变化) {
                结果.状态 = 承载; return 结果;
            }
        }
        return 结果;
    } catch (const std::bad_alloc&) {
        结果.状态 = 新需求操作状态::资源失败;
        return 结果;
    } catch(const std::length_error&){结果.状态=新需求操作状态::资源失败;return 结果;}
    catch(const std::exception& 异常){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立或取得本能双根",L"双根完整M目标建立或读回工程异常，保留已发表事实",异常.what());}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立或取得本能双根",L"双根完整M目标建立发生未知工程异常，保留已发表事实");}
}

新需求建立结果 新_需求类::建立或取得新增成员见证需求已核验(
    const 新普通需求建立请求& q,const 新需求新增成员见证要求& requirement) {
    using S=新需求操作状态;
    新需求建立结果 prefix;
    try {
        if(q.目标.新增成员来源见证||q.目标.引用内容定位||q.复合来源
            ||q.来源类型!=新需求来源类型::任务子目标||!q.来源承接节点)return {S::入口拒绝,{},{}};
        const 新需求新增成员读取接口* reader=nullptr;
        const 特征任务成员读取接口* taskReader=nullptr;
        const auto lookup=[&]()->std::optional<新需求信息>{
            std::optional<新需求信息> found;
            for(const auto& edge:查询子需求关系(q.父需求节点)){
                const auto d=获取需求(edge.目标节点);要求需求物理(d.has_value());
                auto target=d->目标;target.新增成员来源见证.reset();
                if(d->目标存在节点!=q.目标存在节点||target!=q.目标||d->来源类型!=q.来源类型||d->来源承接节点!=q.来源承接节点)continue;
                if(d->目标.新增成员来源见证&&d->目标.新增成员来源见证->要求!=requirement)continue;
                要求需求物理(!found);found=d;
            }return found;
        };
        std::optional<新需求信息> old;
        {std::lock_guard lock(新需求互斥);reader=新增成员读取_;taskReader=服务要求任务读取接口_;old=lookup();}
        if(old&&!old->目标.新增成员来源见证)return {S::目标内容未支持,{},{}}; // 旧目标需重新形成，不静默富化。
        if(!reader||!taskReader)return {S::目标内容依赖未就绪,{},{}};
        const auto taskSnapshot=全局基础数据集.查询节点组完整结构({*q.来源承接节点});
        if(taskSnapshot.状态==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        要求需求物理(taskSnapshot.状态==基础结构操作状态::已完成&&taskSnapshot.节点组.size()==1);
        if(!taskSnapshot.节点组.front().快照)return {S::前提已变化,{},{}};
        const auto taskIdentity=taskReader->读取任务所属需求(*q.来源承接节点);
        if(taskIdentity.状态==特征任务成员读取状态::资源失败)return {S::资源失败,{},{}};
        if(taskIdentity.状态==特征任务成员读取状态::未装配)return {S::目标内容依赖未就绪,{},{}};
        // R108：新生子需求的父为来源任务当前满足需求（∈ S(T)），不再限于建立需求。
        if(taskIdentity.状态!=特征任务成员读取状态::已读取||!taskReader->需求属于任务服务需求集(*q.来源承接节点,q.父需求节点))return {S::任务来源未接通,{},{}};
        新普通需求建立请求 request=q;std::vector<基础联合节点快照> protect;
        if(old)request.目标=old->目标;
        else {
            auto baseline=reader->读取新增成员目标基准(q.目标存在节点,requirement.源特征类型概念节点);
            switch(baseline.状态){
            case 新需求新增成员读取状态::已读取:要求需求物理(baseline.基准.has_value());break;
            case 新需求新增成员读取状态::前提已变化:return {S::前提已变化,{},{}};
            case 新需求新增成员读取状态::资源失败:return {S::资源失败,{},{}};
            case 新需求新增成员读取状态::依赖未就绪:return {S::目标内容依赖未就绪,{},{}};
            case 新需求新增成员读取状态::未支持:return {S::目标内容未支持,{},{}};
            default:要求需求物理(false);
            }
            request.目标.新增成员来源见证=新需求新增成员见证约束{requirement,baseline.基准->材料节点};protect=std::move(baseline.完整保护);
        }
        auto definition=核验新增成员目标定义保护({request.目标存在节点,request.目标});
        if(definition.状态==新需求目标定义核验状态::资源失败)return {S::资源失败,{},{}};
        if(definition.状态==新需求目标定义核验状态::前提已变化)return {S::前提已变化,{},{}};
        if(definition.状态!=新需求目标定义核验状态::已完成)return {S::目标内容未支持,{},{}};
        if(!并需求保护(protect,definition.完整保护))return {S::前提已变化,{},{}};
        if(!并需求保护(protect,{*taskSnapshot.节点组.front().快照})||!需求内容保护未变(protect))return {S::前提已变化,{},{}};
        std::lock_guard lock(新需求互斥);
        const auto fresh=lookup();
        if(fresh){
            if(!fresh->目标.新增成员来源见证)return {S::目标内容未支持,{},{}};
            if(old&&fresh!=old)return {S::前提已变化,{},{}};
            const auto list=核验需求列表物理(需求目标读取上下文{特征服务_,特征概念服务_},*fresh);
            prefix={S::已复用,fresh->节点,list};
            if(目标特征实例承载已启用_){
                const auto ready=确保目标特征实例承载可抛内部(fresh->节点);
                if(ready==S::资源失败)throw std::bad_alloc{};
                if(ready==S::前提已变化)throw 新需求目标定义核验状态::前提已变化;
                if(ready==S::目标内容依赖未就绪){auto r=prefix;r.状态=ready;return r;}
                要求需求物理(ready==S::已修改||ready==S::无变化);
            }
            return prefix;
        }
        if(old)return {S::前提已变化,{},{}};
        return 建立或取得普通需求来源可抛内部(request,true,{},{},prefix,protect);
    }catch(const std::bad_alloc&){auto r=prefix;r.状态=S::资源失败;return r;}
    catch(const std::length_error&){auto r=prefix;r.状态=S::资源失败;return r;}
    catch(const 新需求目标定义核验状态 s){
        auto r=prefix;
        if(s==新需求目标定义核验状态::依赖未就绪){r.状态=S::目标内容依赖未就绪;return r;}
        要求需求物理(s==新需求目标定义核验状态::前提已变化);r.状态=S::前提已变化;return r;
    }
    catch(const 需求物理读取失败& e){if(e.原因==基础结构操作状态::资源失败){auto r=prefix;r.状态=S::资源失败;return r;}throw;}
}
新需求建立结果 新_需求类::建立或取得普通需求(
    const 新普通需求建立请求& 请求) noexcept {
    return 建立或取得普通需求已核验(请求, false);
}

新需求建立结果 新_需求类::建立或取得集成验证补问叶子(
    const 新普通需求建立请求& 请求) noexcept {
    // 仅允许单字段补问形状：任务子目标 + 复合来源 + 单栏引用内容定位。
    if (请求.来源类型 != 新需求来源类型::任务子目标 || !请求.来源承接节点
        || !请求.复合来源 || 是存在归属分解(*请求.复合来源)
        || !请求.目标.引用内容定位
        || 请求.目标.引用内容定位->正式内容路径.size() != 1)
        return {新需求操作状态::入口拒绝, {}, {}};
    std::vector<基础联合节点快照> 保护;
    try {
        std::lock_guard lock(新需求互斥);
        if (!结构仍存在()) return {新需求操作状态::尚未初始化, {}, {}};
        const auto 当前 = 全局基础数据集.查询节点组完整结构({请求.父需求节点});
        if (当前.状态 == 基础结构操作状态::资源失败)
            return {新需求操作状态::资源失败, {}, {}};
        if (当前.状态 != 基础结构操作状态::已完成 || 当前.节点组.size() != 1
            || !当前.节点组.front().快照)
            return {新需求操作状态::前提已变化, {}, {}};
        保护.push_back(*当前.节点组.front().快照);
    } catch (const std::bad_alloc&) {
        return {新需求操作状态::资源失败, {}, {}};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立集成验证补问叶子",
            L"父需求保护读取工程故障");
    }
    return 建立或取得普通需求已核验(请求, true, 保护);
}

struct 新_需求类::服务取得角色核验批 final {
    enum class 状态值 : std::uint8_t { 已核验=1,输入不适用,前提已变化,依赖未就绪,资源失败 };
    状态值 状态=状态值::输入不适用;
    std::vector<基础联合节点快照> 完整保护;
};

新_需求类::服务取得角色核验批 新_需求类::读取服务取得角色核验批(
    稳定编码 H,稳定编码 human,稳定编码 demand,稳定编码 complete) const {
    using S=服务取得角色核验批::状态值;
    服务取得角色核验批 out;
    try {
        if(!有效(H)||!有效(human)||!有效(demand)||!有效(complete))return out;
        const auto merge=[&](const auto& p) {
            if(!并需求保护(out.完整保护,p))throw S::前提已变化;
        };
        const auto concepts=存在概念服务_.读取先天需求任务方法概念();
        const auto content=存在概念服务_.读取引用内容筹办概念();
        const auto structureStatus=[&](正式结构操作状态 s) {
            if(s==正式结构操作状态::依赖未就绪||s==正式结构操作状态::未找到)throw S::依赖未就绪;
            if(s==正式结构操作状态::前提已变化)throw S::前提已变化;
            要求需求物理(s==正式结构操作状态::已读取);
        };
        structureStatus(concepts.状态);structureStatus(content.状态);
        要求需求物理(concepts.信息&&content.信息);
        if(concepts.信息->需求!=demand||content.信息->完整被认知需求!=complete)return out;
        merge(content.完整保护组);
        for(const auto C:{demand,complete}) {
            const auto r=存在概念服务_.读取正式概念身份保护(C);
            if(r.状态==正式概念读取状态::依赖未就绪)throw S::依赖未就绪;
            if(r.状态==正式概念读取状态::前提已变化)throw S::前提已变化;
            要求需求物理(r.状态==正式概念读取状态::已读取&&r.身份&&r.身份->概念节点==C);
            merge(r.身份->完整保护组);
        }
        const auto ordinary=[&](稳定编码 C) {
            auto r=存在概念服务_.读取普通存在概念定义保护(C);
            if(r.状态==正式概念读取状态::依赖未就绪)throw S::依赖未就绪;
            if(r.状态==正式概念读取状态::前提已变化)throw S::前提已变化;
            要求需求物理(r.状态==正式概念读取状态::已读取&&r.信息&&r.信息->节点==C);
            merge(r.完整保护组);return *r.信息;
        };
        const auto humanDefinition=ordinary(human);
        if(humanDefinition.种类!=存在概念种类::抽象||humanDefinition.对应存在节点)return out;
        const auto e=存在服务_.读取存在身份保护(H);
        if(e.前提已变化)throw S::前提已变化;
        if(e.状态==基础结构操作状态::资源失败)throw S::资源失败;
        if(e.状态==基础结构操作状态::节点不存在||e.状态==基础结构操作状态::入口拒绝)return out;
        要求需求物理(e.状态==基础结构操作状态::已完成&&e.信息&&e.信息->存在节点==H);
        merge(e.预期节点组);
        // CONCEPT-INFO-MEMBERSHIP：H属于人类调用唯一归属算法，并入依据保护；未证明属于则不核验。
        const auto 判定=存在服务_.比较存在与概念信息(H,human,true);
        if(判定.状态==特征概念规则状态::资源失败)throw S::资源失败;
        if(判定.状态==特征概念规则状态::前提已变化)throw S::前提已变化;
        要求需求物理(判定.状态==特征概念规则状态::已完成);
        merge(判定.依据保护);
        if(判定.归属!=特征成员概念归属::属于)return out;
        if(!需求内容保护未变(out.完整保护))throw S::前提已变化;
        out.状态=S::已核验;return out;
    } catch(S s) {out.状态=s;out.完整保护.clear();return out;}
    catch(const std::bad_alloc&){out.状态=S::资源失败;out.完整保护.clear();return out;}
    catch(const std::length_error&){out.状态=S::资源失败;out.完整保护.clear();return out;}
}

新服务取得目标实例结果 新_需求类::读取服务取得目标实例可抛内部(
    const 新服务取得目标实例键& key,新服务取得目标实例结果& out) const {
    return 读取服务取得目标实例核心可抛内部(key.父取得任务,key.目标槽类型,key.正式根路径,key.服务对象,out);
}

新服务取得目标实例结果 新_需求类::按原父目标读取服务取得实例保护(稳定编码 来源) const noexcept {
    using S = 新服务取得目标实例状态;
    using B = 基础结构操作状态;
    using V = 基础节点组追加状态;
    if (!有效(来源)) return {S::输入不适用};
    try {
        std::lock_guard 锁(新需求互斥);
        if (!有效(实例原父目标类型) || !有效(服务取得实例登记字段)) return {S::依赖未就绪};
        const auto r = 全局基础数据集.查询节点组完整结构({来源});
        if (r.状态 == B::资源失败) return {S::资源失败};
        if (r.状态 == B::节点不存在) return {S::未找到};
        if (r.状态 != B::已完成 || r.节点组.size() != 1 || !r.节点组.front().快照)
            return {S::前提已变化};
        const auto& s = *r.节点组.front().快照;
        const auto 类型 = std::ranges::find(s.结构.字段组,节点类型字段,&基础字段关系::字段节点);
        if (类型 == s.结构.字段组.end() || 类型->内容 != 基础字段内容{实例原父目标类型})
            return {S::输入不适用};
        const auto 链 = std::ranges::find(s.结构.字段组,所属实例记录字段,&基础字段关系::字段节点);
        if (链 == s.结构.字段组.end() ||
            std::ranges::count(s.结构.字段组,所属实例记录字段,&基础字段关系::字段节点) != 1)
            return {S::绑定冲突};
        const auto* R = std::get_if<稳定编码>(&链->内容);
        if (!R || !有效(*R)) return {S::绑定冲突};
        std::vector<基础联合节点快照> 保护{s};
        auto i = 解码服务取得实例记录物理(*R,保护);
        const auto 核验 = 全局基础数据集.核验联合节点预期(保护);
        if (核验 == V::资源失败) return {S::资源失败};
        if (核验 != V::已完成) return {S::前提已变化};
        return {S::已复用,std::move(i),std::move(保护)};
    } catch (const 需求物理读取失败& e) {
        return {e.原因 == B::资源失败 ? S::资源失败 : S::前提已变化};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::绑定冲突}; }
}

新服务取得目标实例结果 新_需求类::读取服务取得目标实例(const 新服务取得目标实例键& key) const noexcept {
    using S=新服务取得目标实例状态;
    新服务取得目标实例结果 out;
    try {return 读取服务取得目标实例可抛内部(key,out);}
    catch(S s){
        if(s!=S::前提已变化)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取服务取得目标实例",L"未知实例读取控制状态。");
        out.状态=s;
    }
    catch(新需求目标定义核验状态 s){
        if(s!=新需求目标定义核验状态::前提已变化)
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取服务取得目标实例",L"未知目标读取状态。");
        out.状态=S::前提已变化;
    }
    catch(const 需求物理读取失败& e){
        if(e.原因!=基础结构操作状态::资源失败)
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取服务取得目标实例",L"正式出生记录或需求结构损坏。");
        out.状态=S::资源失败;
    }
    catch(const std::bad_alloc&){out.状态=S::资源失败;}
    catch(const std::length_error&){out.状态=S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取服务取得目标实例",L"实例正式读取工程故障；保留已出生事实。");}
    if(!out.信息)out.完整保护.clear();return out;
}

thread_local int 服务取得出生失败行 = 0;
新服务取得目标实例结果 新_需求类::建立或取得服务取得目标实例(
    const 新服务取得目标实例请求& q) noexcept {
    using S=新服务取得目标实例状态;
    using R=服务取得角色核验批::状态值;
    服务取得出生失败行=0;
    新服务取得目标实例结果 out;
    const auto 返回=[&](S 当前状态) {
        out.状态=当前状态;
        if(!out.信息)out.完整保护.clear();
        return out;
    };
    try {
        std::lock_guard lock(新需求互斥);
        if(!结构仍存在()){out.状态=S::依赖未就绪;return out;}
        if(!有效(q.键.父取得任务)||!有效(q.键.目标槽类型)||!有效(q.键.服务对象)
            ||!q.键.正式根路径.empty()||!有效(q.父需求)||!有效(q.人类概念)
            ||!有效(q.需求身份概念)||!有效(q.完整内容概念)||q.正式前驱保护.empty()
            ||(q.指定已有需求&&!有效(*q.指定已有需求)))
            {out.状态=S::输入不适用;return out;}
        auto 槽实例=读取服务取得目标实例核心可抛内部(q.键.父取得任务,q.键.目标槽类型,q.键.正式根路径,std::nullopt,out);
        out=std::move(槽实例);
        if(out.状态!=S::未找到&&out.状态!=S::已复用&&out.状态!=S::已出生待补骨架)return out;
        要求需求物理(!out.完整保护.empty());
        if(out.信息) {
            const auto& old=*out.信息;
            if(old.键!=q.键||old.父需求!=q.父需求||old.原父目标!=q.原父目标||old.人类概念!=q.人类概念
                ||old.需求身份概念!=q.需求身份概念||old.完整内容概念!=q.完整内容概念
                ||old.复用指定已有需求!=q.指定已有需求.has_value()||(q.指定已有需求&&old.需求节点!=q.指定已有需求))
                {out.状态=S::绑定冲突;return out;}
        }
        const auto roles=读取服务取得角色核验批(q.键.服务对象,q.人类概念,q.需求身份概念,q.完整内容概念);
        switch(roles.状态) {
        case R::已核验:break;
        case R::输入不适用:return 返回(out.信息 ? S::前提已变化 : S::输入不适用);
        case R::前提已变化:return 返回(S::前提已变化);
        case R::依赖未就绪:return 返回(S::依赖未就绪);
        case R::资源失败:return 返回(S::资源失败);
        default:要求需求物理(false);
        }
        基础节点组追加请求 request;request.预期联合节点组=roles.完整保护;
        // 同一无H槽读取的完整范围进入出生CAS；旧H记录不能被完整key过滤掉。
        if(!并需求保护(request.预期联合节点组,out.完整保护)){服务取得出生失败行=__LINE__;throw S::前提已变化;}
        // 正式前驱保护为本步依据（交互者特征、H属于人类的依据、本槽实例）；按容许新增入向预期
        // （2026-11-08用户裁决：采用只复核要采用的这一步；本体改变或原引用删除即前提已变化，无关新增引用不影响）。
        request.容许新增入向预期组.insert(request.容许新增入向预期组.end(),q.正式前驱保护.begin(),q.正式前驱保护.end());
        const auto parentRaw=取得服务实例物理保护(q.父需求,request.预期联合节点组);
        (void)投影需求目标实例(需求目标读取上下文{特征服务_,特征概念服务_},parentRaw.结构,&request.预期联合节点组);
        const auto parent=读取需求治理信息可抛内部(q.父需求);
        if(!parent||parent->执行域!=新需求执行域::自我执行||parent->完整目标!=std::optional{q.原父目标})
            {服务取得出生失败行=__LINE__;throw S::前提已变化;}
        const auto slot=特征概念服务_.读取特征概念定义保护(q.键.目标槽类型);
        if(slot.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        if(slot.前提已变化){服务取得出生失败行=__LINE__;throw S::前提已变化;}
        要求需求物理(slot.状态==基础结构操作状态::已完成&&slot.信息&&slot.信息->类型根==q.键.目标槽类型);
        if(!并需求保护(request.预期联合节点组,slot.预期节点组)){服务取得出生失败行=__LINE__;throw S::前提已变化;}
        std::vector<基础组内初始字段> savedFields{{节点类型字段,实例原父目标类型}};
        追加服务取得原父目标快照字段(savedFields,q.父需求,q.原父目标,request.预期联合节点组);
        bool created=false;
        if(out.信息) {
            const auto saved=*读取唯一节点字段(out.信息->出生记录,实例原父目标字段);
            if(读取唯一节点字段(saved,目标新增成员见证字段)!=读取唯一节点字段(q.父需求,目标新增成员见证字段))
                {服务取得出生失败行=__LINE__;throw S::前提已变化;}
        } else {
            (void)取得服务实例物理保护(需求树根节点,request.预期联合节点组);
            (void)取得服务实例物理保护(q.键.父取得任务,request.预期联合节点组);
            if(q.指定已有需求) {
                const auto old=读取需求治理信息可抛内部(*q.指定已有需求);
                if(!old||old->需求主体存在节点!=q.键.服务对象||old->执行域!=新需求执行域::被认知)
                    return 返回(S::输入不适用);
                const auto check=判定被认知需求内容保护(*q.指定已有需求,q.键.服务对象,q.完整内容概念);
                switch(check.状态) {
                case 新引用内容目标状态::已满足:
                case 新引用内容目标状态::未满足:
                case 新引用内容目标状态::分支待定:break;
                case 新引用内容目标状态::资源失败:throw std::bad_alloc{};
                case 新引用内容目标状态::引用前提已变化:{服务取得出生失败行=__LINE__;throw S::前提已变化;}
                case 新引用内容目标状态::依赖未就绪:return 返回(S::依赖未就绪);
                case 新引用内容目标状态::未支持:
                case 新引用内容目标状态::定义不合法:return 返回(S::输入不适用);
                default:要求需求物理(false);
                }
                要求需求物理(!check.完整保护组.empty());
                if(!并需求保护(request.预期联合节点组,check.完整保护组)){服务取得出生失败行=__LINE__;throw S::前提已变化;}
                (void)取得服务实例物理保护(*q.指定已有需求,request.预期联合节点组);
            }
            // 先分配值式前缀的所有动态存储，原子提交后只填新身份并move。
            新服务取得目标实例信息 info;
            info.键=q.键;info.父需求=q.父需求;info.原父目标=q.原父目标;
            info.人类概念=q.人类概念;info.需求身份概念=q.需求身份概念;info.完整内容概念=q.完整内容概念;
            info.复用指定已有需求=q.指定已有需求.has_value();
            if(q.指定已有需求)info.需求节点=*q.指定已有需求;
            基础组内新节点 record;
            record.字段组={{节点类型字段,服务取得实例记录类型},{实例格式字段,基础值{std::int64_t{1}}},
                {实例父任务字段,q.键.父取得任务},{实例目标槽字段,q.键.目标槽类型},
                {实例根路径字段,基础值{std::vector<std::uint64_t>{}}},{实例主体字段,q.键.服务对象},
                {实例父需求字段,q.父需求},{实例原父目标字段,基础组内节点引用{1}},
                {实例人类概念字段,q.人类概念},{实例需求身份概念字段,q.需求身份概念},
                {实例完整内容概念字段,q.完整内容概念},{实例复用指定字段,基础值{std::int64_t{q.指定已有需求 ? 1 : 0}}}};
            if(q.指定已有需求)record.字段组.push_back({实例需求字段,*q.指定已有需求});
            else record.字段组.push_back({实例需求字段,基础组内节点引用{2}});
            request.新节点组.push_back(std::move(record));
            savedFields.push_back({所属实例记录字段,基础组内节点引用{0}});
            基础组内新节点 saved;saved.字段组=std::move(savedFields);request.新节点组.push_back(std::move(saved));
            if(q.指定已有需求)request.追加字段组.push_back({*q.指定已有需求,服务取得实例来源字段,基础组内节点引用{0}});
            else {
                基础组内新节点 d;
                d.字段组={{节点类型字段,需求节点类型},{需求主体字段,q.键.服务对象},
                    {需求执行域字段,基础值{static_cast<std::int64_t>(新需求执行域::被认知)}},
                    {活动状态字段,基础值{static_cast<std::int64_t>(新需求活动状态::活动)}},
                    {需求权重字段,基础值{std::int64_t{0}}},
                    {需求信息完善阶段字段,基础值{static_cast<std::int64_t>(新需求信息完善阶段::待完善)}},
                    {服务取得实例来源字段,基础组内节点引用{0}}};
                request.新节点组.push_back(std::move(d));
                request.追加字段组.push_back({需求树根节点,被认知需求登记字段,基础组内节点引用{2}});
            }
            request.追加字段组.push_back({需求树根节点,服务取得实例登记字段,基础组内节点引用{0}});
            const auto commit=全局基础数据集.原子追加节点组(request);
            if(commit.状态==基础节点组追加状态::预期不符){
                服务取得出生失败行=__LINE__;
#ifdef HY_EGO_DEBUG_LOG_SIMULATION_PROGRESS
                try {
                    std::wostringstream t;
                    auto 依据组=联合快照组节点(request.容许新增入向预期组);
                    {const auto 严格=联合快照组节点(request.预期联合节点组);依据组.insert(严格.begin(),严格.end());}
                    const auto 查=[&](const std::vector<基础联合节点快照>& 组,bool 严格,const wchar_t* 名){
                        for(const auto& 预期:组){
                            const auto 今=全局基础数据集.查询节点组完整结构({预期.结构.节点.编码});
                            if(今.状态!=基础结构操作状态::已完成||今.节点组.size()!=1||!今.节点组[0].快照){t<<名<<L"节点="<<预期.结构.节点.编码.值<<L"(不可读)；";continue;}
                            const auto& 当前=*今.节点组[0].快照;
                            const bool 同=严格 ? (当前.结构.字段组==预期.结构.字段组&&当前.入向字段组==预期.入向字段组&&当前.入向外部关系组==预期.入向外部关系组&&当前.出向外部关系组==预期.出向外部关系组)
                                : 联合快照容许变化判定(当前,预期,依据组);
                            if(同)continue;
                            t<<名<<L"节点="<<预期.结构.节点.编码.值<<L"本体"<<预期.结构.字段组.size()<<L"->"<<当前.结构.字段组.size()
                             <<L"入向"<<预期.入向字段组.size()<<L"->"<<当前.入向字段组.size()<<L"；";
                        }
                    };
                    查(request.预期联合节点组,true,L"严格");查(request.容许新增入向预期组,false,L"容许");
                    (void)调试日志<调试切片::SIMULATION_PROGRESS>(L"服务取得目标实例出生",L"预期不符明细",t.str());
                } catch(...) {}
#endif
                throw S::前提已变化;}
            if(commit.状态==基础节点组追加状态::资源失败)throw std::bad_alloc{};
            要求需求物理(commit.状态==基础节点组追加状态::已完成&&commit.新节点组.size()==(q.指定已有需求 ? 2u : 3u));
            info.出生记录=commit.新节点组[0];if(!q.指定已有需求)info.需求节点=commit.新节点组[2];
            out.信息=std::move(info);out.状态=S::已出生待补骨架;out.完整保护.clear();created=true;
        }
        if(!created&&!需求内容保护未变(request.预期联合节点组)){服务取得出生失败行=__LINE__;throw S::前提已变化;}
        // 复用/补骨架同样受本步依据（正式前驱保护，容许新增入向）约束：本体改变或原引用删除即前提已变化。
        if(!created&&!request.容许新增入向预期组.empty()) {
            std::vector<稳定编码> 依据节点;for(const auto& 项:request.容许新增入向预期组)依据节点.push_back(项.结构.节点.编码);
            const auto 当前=全局基础数据集.查询节点组完整结构(依据节点);
            if(当前.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(当前.状态!=基础结构操作状态::已完成||当前.节点组.size()!=依据节点.size()){服务取得出生失败行=__LINE__;throw S::前提已变化;}
            auto 依据组=联合快照组节点(request.容许新增入向预期组);
            {const auto 严格=联合快照组节点(request.预期联合节点组);依据组.insert(严格.begin(),严格.end());}
            for(const auto& 预期:request.容许新增入向预期组){
                const auto 今=std::find_if(当前.节点组.begin(),当前.节点组.end(),[&](const auto& x){return x.查询节点==预期.结构.节点.编码;});
                if(今==当前.节点组.end()||!今->快照||!联合快照容许变化判定(*今->快照,预期,依据组))
                    {服务取得出生失败行=__LINE__;throw S::前提已变化;}
            }
        }
        const auto skeleton=确保目标特征实例承载可抛内部(out.信息->需求节点);
        if(skeleton==新需求操作状态::资源失败)throw std::bad_alloc{};
        if(skeleton==新需求操作状态::前提已变化){服务取得出生失败行=__LINE__;throw S::前提已变化;}
        if(skeleton==新需求操作状态::目标内容依赖未就绪){out.状态=S::依赖未就绪;return out;}
        要求需求物理(skeleton==新需求操作状态::已修改||skeleton==新需求操作状态::无变化);
        新服务取得目标实例结果 fresh;
        (void)读取服务取得目标实例可抛内部(q.键,fresh);
        if(fresh.信息)out=std::move(fresh);
        else {
            // 末次读回可能在再次取得R之前遇到具名资源/依赖/变化，不能丢已出生前缀。
            要求需求物理(fresh.状态==S::资源失败||fresh.状态==S::依赖未就绪||fresh.状态==S::前提已变化);
            out.状态=fresh.状态;
        }
        if(out.状态==S::已复用&&created)out.状态=S::已建立;
        return out;
    } catch(S s){
        if(s!=S::前提已变化)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立服务取得目标实例",L"未知实例控制状态。");
#ifdef HY_EGO_DEBUG_LOG_SIMULATION_PROGRESS
        try{(void)调试日志<调试切片::SIMULATION_PROGRESS>(L"服务取得目标实例出生",L"前提已变化",L"行="+std::to_wstring(服务取得出生失败行));}catch(...){}
#endif
        out.状态=s;
    }
    catch(新需求目标定义核验状态 s){
        if(s==新需求目标定义核验状态::依赖未就绪){out.状态=S::依赖未就绪;if(!out.信息)out.完整保护.clear();return out;}
        if(s!=新需求目标定义核验状态::前提已变化)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立服务取得目标实例",L"未知目标控制状态。");
#ifdef HY_EGO_DEBUG_LOG_SIMULATION_PROGRESS
        try{(void)调试日志<调试切片::SIMULATION_PROGRESS>(L"服务取得目标实例出生",L"目标定义前提已变化",L"行="+std::to_wstring(服务取得出生失败行));}catch(...){}
#endif
        out.状态=S::前提已变化;
    }
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::节点不存在)out.状态=S::前提已变化;
        else {
            if(e.原因!=基础结构操作状态::资源失败)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立服务取得目标实例",L"正式结构损坏；保留已出生事实。");
            out.状态=S::资源失败;
        }
    }
    catch(const std::bad_alloc&){out.状态=S::资源失败;}
    catch(const std::length_error&){out.状态=S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立服务取得目标实例",L"需求出生工程故障；不回滚真实前缀。");}
    if(!out.信息)out.完整保护.clear();return out;
}

新需求建立结果 新_需求类::建立或取得词典归类需求已核验(
    const 新普通需求建立请求& 请求, const 新词典归类需求来源& 来源) noexcept {
    if (!请求.来源承接节点 || !有效(*请求.来源承接节点))
        return {新需求操作状态::入口拒绝, {}, {}};
    for (const auto 节点 : {请求.父需求节点, 来源.材料Q, 来源.材料组,
        来源.行节点, 来源.词条W, 来源.词条N})
        if (!有效(节点)) return {新需求操作状态::入口拒绝, {}, {}};
    for (;;) {
        const auto 结果 = 建立或取得组合发布需求内部(请求, true, {}, nullptr, &来源);
        if (!结果.需求节点 && 结果.状态 == 新需求操作状态::父需求不合法
            && !节点仍存在(请求.父需求节点)) return {新需求操作状态::无变化, {}, {}};
        if (结果.状态 != 新需求操作状态::前提已变化 || 结果.需求节点) return 结果;
        for (const auto 节点 : {请求.父需求节点, *请求.来源承接节点,
            来源.材料Q, 来源.材料组, 来源.行节点, 来源.词条W, 来源.词条N})
            if (!节点仍存在(节点)) return {新需求操作状态::无变化, {}, {}};
        std::this_thread::yield();
    }
}

新需求建立结果 新_需求类::建立或取得前置词条归类需求已核验(
    const 新普通需求建立请求& 请求, const 新前置词条归类需求来源& 来源) noexcept {
    if (!前置归类来源形状合法(来源) || !有效(请求.父需求节点)
        || !请求.来源承接节点 || !有效(*请求.来源承接节点))
        return {新需求操作状态::入口拒绝, {}, {}};
    for (;;) {
        const auto 结果 = 建立或取得组合发布需求内部(请求, true, {}, nullptr, nullptr, &来源);
        if (!结果.需求节点 && 结果.状态 == 新需求操作状态::父需求不合法
            && !节点仍存在(请求.父需求节点)) return {新需求操作状态::无变化, {}, {}};
        if (结果.状态 != 新需求操作状态::前提已变化 || 结果.需求节点) return 结果;
        const auto& p = 来源.输入;
        for (const auto n : {请求.父需求节点, *请求.来源承接节点, 来源.词条,
            p.来源.接收消息节点, p.前置来源节点, p.固定文本材料, p.语言节点,
            p.来源人类节点, p.自我存在节点, p.现实根场景, *p.正式原文范围})
            if (!节点仍存在(n)) return {新需求操作状态::无变化, {}, {}};
        std::this_thread::yield();
    }
}

新需求建立结果 新_需求类::建立或取得普通需求已核验(
    const 新普通需求建立请求& 请求,
    bool 允许任务子目标, const std::vector<基础联合节点快照>& 复合采用保护) noexcept {
    if(请求.目标.新增成员来源见证)return {新需求操作状态::入口拒绝,{},{}};
    if(请求.目标.引用内容定位)
        return 建立或取得组合发布需求内部(请求,允许任务子目标,复合采用保护);
    if(!复合采用保护.empty())return {新需求操作状态::入口拒绝,{},{}};
    return 建立或取得普通需求内部(请求, 允许任务子目标, std::nullopt);
}

新需求建立结果 新_需求类::建立或取得词条材料子需求已核验(const 新普通需求建立请求& 请求) noexcept {
    if (!有效(请求.父需求节点) || !有效(请求.目标存在节点)
        || !请求.来源承接节点 || !有效(*请求.来源承接节点))
        return {新需求操作状态::入口拒绝, {}, {}};
    for (;;) {
        const auto 结果 = 建立或取得组合发布需求内部(请求, true, {}, nullptr, nullptr, nullptr, true);
        if (!结果.需求节点 && 结果.状态 == 新需求操作状态::父需求不合法
            && !节点仍存在(请求.父需求节点)) return {新需求操作状态::无变化, {}, {}};
        if (结果.状态 != 新需求操作状态::前提已变化 || 结果.需求节点) return 结果;
        for (const auto n : {请求.父需求节点, *请求.来源承接节点, 请求.目标存在节点})
            if (!节点仍存在(n)) return {新需求操作状态::无变化, {}, {}};
        std::this_thread::yield();
    }
}

新需求建立结果 新_需求类::建立或取得复合提议需求已核验(
    const 新普通需求建立请求& q, const 引用内容提议读取& 批) noexcept {
    if(!批.需求 || !q.复合来源 || !q.目标.引用内容定位 || q.目标.新增成员来源见证
        || 批.需求->节点!=q.父需求节点
        || 批.需求->目标存在节点!=q.复合来源->父目标存在节点
        || 批.需求->目标!=q.复合来源->父目标
        || 批.源前提.字段集合组.empty())return {新需求操作状态::入口拒绝,{},{}};
    return 建立或取得组合发布需求内部(q,true,批.判定.完整保护组,&批.源前提);
}

新需求建立结果 新_需求类::建立或取得归属分解需求已核验(const 新普通需求建立请求& q) noexcept {
    if(!q.复合来源||!是存在归属分解(*q.复合来源)||q.目标.引用内容定位||q.目标.新增成员来源见证
        ||q.目标.目标形式!=新需求目标形式::值)return {新需求操作状态::入口拒绝,{},{}};
    return 建立或取得组合发布需求内部(q,true,{},nullptr);
}

新需求建立结果 新_需求类::建立或取得普通需求内部(
    const 新普通需求建立请求& 请求, bool 允许任务子目标,
    std::optional<稳定编码> 初始服务要求确认,
    std::optional<稳定编码> 初始服务需求取得执行节点) noexcept {
    新需求建立结果 已成立前缀;
    // 前缀已成立：保留已成立需求节点/列表项，仅改状态；空前缀：不带节点返回。
    const auto 带前缀 = [&](新需求操作状态 s) {
        if(!已成立前缀.需求节点)return 新需求建立结果{s,{},{}};
        auto r=已成立前缀; r.状态=s; return r;
    };
    try { return 建立或取得普通需求来源可抛内部(请求,允许任务子目标,
        初始服务要求确认,初始服务需求取得执行节点,已成立前缀); }
    catch (const 需求物理读取失败& e) {
        if(e.原因==基础结构操作状态::资源失败)return 带前缀(新需求操作状态::资源失败);
        if(e.原因==基础结构操作状态::节点不存在)return 带前缀(新需求操作状态::前提已变化);
    } catch (const std::bad_alloc&) {
        return 带前缀(新需求操作状态::资源失败);
    } catch (const std::length_error&) {
        return 带前缀(新需求操作状态::资源失败);
    } catch (新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::依赖未就绪)return 带前缀(新需求操作状态::目标内容依赖未就绪);
        if(s==新需求目标定义核验状态::前提已变化){
            // 旧普通消费者仍由原入口消费：仅空前缀保留旧资源返回的兼容债。
            if(!已成立前缀.需求节点)return {新需求操作状态::资源失败,{},{}};
            return 带前缀(新需求操作状态::前提已变化);
        }
    } catch (...) {}
    工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立普通需求",L"普通出生工程故障或已成立后读回失败；保留事实。");
}

新需求建立结果 新_需求类::建立或取得普通需求来源可抛内部(
    const 新普通需求建立请求& 请求,bool 允许任务子目标,
    std::optional<稳定编码> 初始服务要求确认,
    std::optional<稳定编码> 初始服务需求取得执行节点,新需求建立结果& 已成立前缀,
    const std::vector<基础联合节点快照>& 新增目标保护) {
    if(请求.目标.新增成员来源见证&&(新增目标保护.empty()||初始服务要求确认||初始服务需求取得执行节点))
        return {新需求操作状态::入口拒绝,{},{}};
    if(请求.目标.引用内容定位) {
        if(初始服务要求确认||初始服务需求取得执行节点)return {新需求操作状态::入口拒绝,{},{}};
        return 建立或取得组合发布需求内部(请求,允许任务子目标);
    }
    if(请求.复合来源)return {新需求操作状态::入口拒绝,{},{}};
    新需求建立结果 结果;
    std::unique_lock<std::recursive_mutex> 锁;
    稳定编码 需求节点;
    std::vector<稳定编码> 需求字段组;
    std::optional<稳定编码> 父子关系, 列表成员关系, 新列表节点, 新列表登记字段;
    std::vector<稳定编码> 新列表字段组;
    std::vector<需求权重修改项> 权重修改组;
    std::optional<稳定编码> 同次已有;
    bool 权重已尝试 = false;
    const auto 清理节点 = [](稳定编码 节点) noexcept {
        if (!有效(节点)) return true;
        const auto 结构 = 全局基础数据集.查询完整节点结构(节点);
        if (结构.状态 == 基础结构操作状态::节点不存在) return true;
        if (结构.状态 != 基础结构操作状态::已完成 || !结构.结构) return false;
        bool 成功 = true;
        for (const auto& f : 结构.结构->字段组)
            if (!全局基础数据集.删除字段(f.编码)) 成功 = false;
        if (!全局基础数据集.删除节点(节点)) 成功 = false;
        return 成功;
    };
    const auto 回滚 = [&]() noexcept {
        bool 成功 = true;
        if (权重已尝试) for (auto i = 权重修改组.rbegin(); i != 权重修改组.rend(); ++i)
            if (!全局基础数据集.修改字段值(i->字段关系, 基础值{i->原权重})) 成功 = false;
        if (列表成员关系 && !全局基础数据集.删除字段(*列表成员关系)) 成功 = false;
        if (父子关系 && !全局基础数据集.删除关系(*父子关系)) 成功 = false;
        if (新列表登记字段 && !全局基础数据集.删除字段(*新列表登记字段)) 成功 = false;
        if (!清理节点(需求节点)) 成功 = false;
        if (新列表节点 && !清理节点(*新列表节点)) 成功 = false;
        if (!成功)
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立普通需求",L"成立边界前安全清理失败，保留现场。");
        return 成功;
    };
    const auto 补齐目标实例 = [&](稳定编码 D) {
        if(!目标特征实例承载已启用_)return;
        const auto s=确保目标特征实例承载可抛内部(D);
        if(s==新需求操作状态::资源失败)throw 需求物理读取失败{基础结构操作状态::资源失败};
        if(s==新需求操作状态::前提已变化)throw 新需求目标定义核验状态::前提已变化;
        if(s==新需求操作状态::目标内容依赖未就绪)throw 新需求目标定义核验状态::依赖未就绪;
        要求需求物理(s==新需求操作状态::已修改||s==新需求操作状态::无变化);
    };
    try {
        锁 = std::unique_lock<std::recursive_mutex>{新需求互斥};
        if (!结构仍存在()) {
            结果.状态 = 新需求操作状态::尚未初始化;
            return 结果;
        }
        if (初始服务需求取得执行节点) {
            要求需求物理(初始服务要求确认.has_value()
                && 有效(*初始服务需求取得执行节点)
                && 请求.来源类型 == 新需求来源类型::任务子目标);
            (void)读取需求物理节点(*初始服务需求取得执行节点);
            const auto 来源=查询服务需求取得来源可抛内部(*初始服务需求取得执行节点);
            if(来源.状态==新服务要求采用关系状态::资源失败)
                throw 需求物理读取失败{基础结构操作状态::资源失败};
            要求需求物理(来源.状态==新服务要求采用关系状态::已读取&&来源.需求节点组.size()<=1);
            if(!来源.需求节点组.empty())同次已有=来源.需求节点组.front();
        }
        const auto 来源类型值 = static_cast<std::int64_t>(请求.来源类型);
        if (!转换来源类型(来源类型值)
            || 请求.来源类型 == 新需求来源类型::外部服务要求
            || 请求.来源类型 == 新需求来源类型::行动请求
            || 请求.来源类型 == 新需求来源类型::同源对方需求
            || (请求.来源类型 == 新需求来源类型::本能定义
                && 请求.来源承接节点)
            || (请求.来源类型 == 新需求来源类型::任务子目标
                && (!请求.来源承接节点
                    || !有效(*请求.来源承接节点)))) {
            结果.状态 = 新需求操作状态::入口拒绝;
            return 结果;
        }
        const auto 父需求 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 请求.父需求节点);
        if (!父需求) {
            结果.状态 = 新需求操作状态::父需求不合法;
            return 结果;
        }
        const auto 目标读取 = 读取需求目标类别(存在服务_,词条读取_,接收认知语言读取接口_,请求.目标存在节点);
        const auto 目标类别 = 目标读取.类别;
        if (目标读取.语言材料未就绪) {
            结果.状态 = 新需求操作状态::目标内容依赖未就绪;
            return 结果;
        }
        if (目标读取.语言范围) {
            if (请求.目标.目标形式 != 新需求目标形式::值 || 请求.目标.取值位置 != 特征取值位置::当前值) {
                结果.状态 = 新需求操作状态::目标形式不合法;
                return 结果;
            }
            if (!定位语言目标特征(*目标读取.语言范围, 请求.目标.目标特征类型概念节点)) {
                结果.状态 = 新需求操作状态::目标特征类型不合法;
                return 结果;
            }
        }
        if (!目标类别) {
            结果.状态 = 新需求操作状态::目标存在不合法;
            return 结果;
        }
        if (*目标类别 == 正式内容值种类::词条引用
            && !词条目标特征类型有效(特征概念服务_,请求.目标.目标特征类型概念节点)) {
            结果.状态 = 新需求操作状态::目标特征类型不合法;
            return 结果;
        }
        if (!目标形状合法(请求.目标)) {
            结果.状态 = 新需求操作状态::目标形式不合法;
            return 结果;
        }
        if (!特征概念服务_.是特征概念节点(
                请求.目标.目标特征类型概念节点)) {
            结果.状态 = 新需求操作状态::目标特征类型不合法;
            return 结果;
        }
        if (请求.目标.目标形式 == 新需求目标形式::值) {
            if (!特征概念服务_.是特征概念节点(
                    *请求.目标.目标值域概念节点)) {
                结果.状态 = 新需求操作状态::目标值域不合法;
                return 结果;
            }
            if (!二次特征概念服务_.是二次特征概念(
                    *请求.目标.目标比较关系概念节点)) {
                结果.状态 = 新需求操作状态::比较关系不合法;
                return 结果;
            }
            const auto 类型根 = 特征概念服务_.读取所属类型根概念(*请求.目标.目标值域概念节点);
            if (!类型根 || *类型根 != 请求.目标.目标特征类型概念节点) {
                结果.状态 = 新需求操作状态::目标值域不合法;
                return 结果;
            }
            const auto 比较关系 = 二次特征概念服务_.获取二次特征概念(
                *请求.目标.目标比较关系概念节点);
            if (!比较关系 || !比较关系适用于目标(*比较关系, *类型根,
                    *请求.目标.目标值域概念节点, 特征概念服务_)) {
                结果.状态 = 新需求操作状态::比较关系不合法;
                return 结果;
            }
        }

        if (请求.来源类型 == 新需求来源类型::任务子目标
            && !允许任务子目标) {
            结果.状态 = 新需求操作状态::任务来源未接通;
            return 结果;
        }

        std::optional<新需求列表项信息> 列表项;
        for (const auto 候选 : 读取多节点字段(
            需求树根节点, 需求列表项字段)) {
            const auto 信息 = 读取列表项信息(候选);
            if (!信息) {
                结果.状态 = 新需求操作状态::结构不一致;
                return 结果;
            }
            if (信息->根角色) continue;
            if (信息->目标存在节点 == 请求.目标存在节点
                && 目标相同(信息->目标, 请求.目标)) {
                if (列表项) {
                    结果.状态 = 新需求操作状态::结构不一致;
                    return 结果;
                }
                列表项 = *信息;
            }
        }
        if (列表项) {
            for (const auto 候选 : 列表项->需求节点组) {
                const auto 信息 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 候选);
                if (!信息 || 信息->根角色 || !信息->父需求节点
                    || !信息->来源类型) {
                    结果.状态 = 新需求操作状态::结构不一致;
                    return 结果;
                }
                if (*信息->父需求节点 == 请求.父需求节点
                    && *信息->来源类型 == 请求.来源类型
                    && 信息->来源承接节点 == 请求.来源承接节点) {
                    结果.状态 = 新需求操作状态::已复用;
                    结果.需求节点 = 信息->节点;
                    结果.需求列表项节点 = 列表项->节点;
                    要求需求物理(!同次已有||同次已有==信息->节点);
                    已成立前缀=结果;
                    补齐目标实例(信息->节点);
                    return 结果;
                }
            }
        }

        要求需求物理(!同次已有);
        if(请求.目标.新增成员来源见证) {
            using S=新需求操作状态;
            const auto& c=*请求.目标.新增成员来源见证;
            基础节点组追加请求 batch;batch.预期联合节点组=新增目标保护;
            if(!需求内容保护未变(batch.预期联合节点组))return {S::前提已变化,{},{}};
            std::optional<稳定编码> cw;
            for(const auto id:读取多节点字段(需求树根节点,新增成员见证登记字段))
                if(解码新增成员约束值(id)==请求.目标.新增成员来源见证){要求需求物理(!cw);cw=id;}
            std::set<稳定编码> ids{需求树根节点,请求.父需求节点,*请求.来源承接节点};
            if(列表项)ids.insert(列表项->节点);if(cw)ids.insert(*cw);
            auto children=查询子需求关系(请求.父需求节点);
            std::sort(children.begin(),children.end(),[](const auto& a,const auto& b){return a.目标节点<b.目标节点;});
            std::vector<新需求信息> ds;std::size_t active=1;
            for(const auto& edge:children){const auto d=读取需求信息(需求目标读取上下文{特征服务_,特征概念服务_},edge.目标节点);
                要求需求物理(d&&d->父需求节点==请求.父需求节点);ds.push_back(*d);if(d->活动状态!=新需求活动状态::失活)++active;}
            const auto share=父需求->权重/static_cast<std::int64_t>(active);
            auto rem=父需求->权重%static_cast<std::int64_t>(active);
            std::vector<需求权重修改项> changes;
            for(const auto& d:ds){要求需求物理(ids.insert(d.节点).second);
                const auto weight=d.活动状态==新需求活动状态::失活 ? 0 : share+(rem>0?(--rem,1):0);
                要求需求物理(追加需求权重修改(d.节点,weight,changes)
                    &&构建子树权重修改(需求目标读取上下文{特征服务_,特征概念服务_},d.节点,weight,{},ids,changes));}
            for(const auto& w:changes)batch.替换字段组.push_back({w.字段关系,基础值{w.新权重}});
            const auto snapshots=全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
            if(snapshots.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            要求需求物理(snapshots.状态==基础结构操作状态::已完成&&snapshots.节点组.size()==ids.size());
            for(const auto& n:snapshots.节点组){if(!n.快照||!并需求保护(batch.预期联合节点组,{*n.快照}))return {S::前提已变化,{},{}};}
            const auto addTarget=[&](auto& fields){fields.push_back({目标存在字段,请求.目标存在节点});
                fields.push_back({目标特征类型字段,请求.目标.目标特征类型概念节点});
                fields.push_back({目标形式字段,基础值{static_cast<std::int64_t>(请求.目标.目标形式)}});
                fields.push_back({目标值域字段,*请求.目标.目标值域概念节点});
                fields.push_back({目标比较关系字段,*请求.目标.目标比较关系概念节点});};
            基础组内新节点 node;node.字段组={{节点类型字段,需求节点类型},{需求主体字段,父需求->需求主体存在节点},
                {需求执行域字段,基础值{static_cast<std::int64_t>(新需求执行域::自我执行)}},
                {来源类型字段,基础值{static_cast<std::int64_t>(请求.来源类型)}},{来源承接字段,*请求.来源承接节点},
                {活动状态字段,基础值{static_cast<std::int64_t>(新需求活动状态::活动)}},{需求权重字段,基础值{share+(rem>0?1:0)}}};
            addTarget(node.字段组);batch.新节点组.push_back(std::move(node));
            std::optional<std::size_t> listIndex;
            if(列表项)batch.追加字段组.push_back({列表项->节点,列表成员字段,基础组内节点引用{0}});
            else {listIndex=batch.新节点组.size();基础组内新节点 list;
                list.字段组={{节点类型字段,需求列表项节点类型},{列表成员字段,基础组内节点引用{0}}};addTarget(list.字段组);
                batch.新节点组.push_back(std::move(list));batch.追加字段组.push_back({需求树根节点,需求列表项字段,基础组内节点引用{*listIndex}});}
            const auto addCw=[&](auto value){batch.新节点组[0].字段组.push_back({目标新增成员见证字段,value});
                if(listIndex)batch.新节点组[*listIndex].字段组.push_back({目标新增成员见证字段,value});};
            if(cw)addCw(*cw);
            else {const auto index=batch.新节点组.size();基础组内新节点 value;
                value.字段组={{节点类型字段,新增成员见证类型},{新增成员格式字段,基础值{std::int64_t{1}}},
                    {新增成员来源种类字段,基础值{std::int64_t{1}}},{新增成员源类型字段,c.要求.源特征类型概念节点},{新增成员基准字段,c.基准材料节点}};
                if(c.要求.指定来源主体)value.字段组.push_back({新增成员指定主体字段,*c.要求.指定来源主体});
                if(c.要求.指定被认知需求)value.字段组.push_back({新增成员指定需求字段,*c.要求.指定被认知需求});
                batch.新节点组.push_back(std::move(value));addCw(基础组内节点引用{index});
                batch.追加字段组.push_back({需求树根节点,新增成员见证登记字段,基础组内节点引用{index}});}
            batch.追加外部关系组.push_back({请求.父需求节点,基础组内节点引用{0},基础外部关系类型::父子,需求父子关系角色});
            const auto committed=全局基础数据集.原子追加节点组(batch);
            if(committed.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{},{}};
            if(committed.状态==基础节点组追加状态::资源失败)throw std::bad_alloc{};
            要求需求物理(committed.状态==基础节点组追加状态::已完成&&committed.新节点组.size()==batch.新节点组.size());
            已成立前缀={S::已建立,committed.新节点组.front(),列表项 ? std::optional{列表项->节点} : std::optional{committed.新节点组[*listIndex]}};
            补齐目标实例(*已成立前缀.需求节点);
            const auto read=获取需求(*已成立前缀.需求节点);要求需求物理(read&&read->目标==请求.目标);
            const 关联检查离域通知 notice{关联检查通知_};return 已成立前缀;
        }
        基础节点建立请求 初始请求;
        if (初始服务要求确认) {
            初始请求.字段组 = {
                {节点类型字段, 需求节点类型}, {目标存在字段, 请求.目标存在节点},
                {需求主体字段, 父需求->需求主体存在节点},
                {需求执行域字段, 基础值{static_cast<std::int64_t>(新需求执行域::自我执行)}},
                {目标特征类型字段, 请求.目标.目标特征类型概念节点},
                {目标形式字段, 基础值{static_cast<std::int64_t>(请求.目标.目标形式)}},
                {来源类型字段, 基础值{来源类型值}},
                {活动状态字段, 基础值{static_cast<std::int64_t>(新需求活动状态::活动)}},
                {需求权重字段, 基础值{std::int64_t{0}}},
                {服务要求确认字段, *初始服务要求确认}};
            if (初始服务需求取得执行节点)
                初始请求.字段组.push_back({服务需求取得执行字段, *初始服务需求取得执行节点});
            if (请求.目标.目标值域概念节点) 初始请求.字段组.push_back({目标值域字段, *请求.目标.目标值域概念节点});
            if (请求.目标.目标比较关系概念节点) 初始请求.字段组.push_back({目标比较关系字段, *请求.目标.目标比较关系概念节点});
            if (请求.目标.目标变化方向) 初始请求.字段组.push_back({目标变化方向字段, 基础值{static_cast<std::int64_t>(*请求.目标.目标变化方向)}});
            初始请求.字段组.push_back({目标取值位置字段,基础值{static_cast<std::int64_t>(请求.目标.取值位置)}});
            if (请求.来源承接节点) 初始请求.字段组.push_back({来源承接字段, *请求.来源承接节点});
        }
        const auto 原子出生 = 初始服务要求确认 ? 全局基础数据集.原子建立节点(初始请求)
            : 基础节点建立结果{};
        需求节点 = 初始服务要求确认 ? 原子出生.节点.value_or(稳定编码{})
            : 全局基础数据集.新建节点();
        if (!有效(需求节点)) {
            结果.状态 = !初始服务要求确认 || 原子出生.状态 == 基础结构操作状态::资源失败
                ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        const auto 加需求节点字段 = [&](稳定编码 字段, 稳定编码 目标) {
            if (初始服务要求确认) return true; // 完整身份及确认来源已一次出生。
            const auto 关系 = 全局基础数据集.添加字段节点(
                需求节点, 字段, 目标);
            if (有效(关系)) 需求字段组.push_back(关系);
            return 有效(关系);
        };
        const auto 加需求I64字段 = [&](稳定编码 字段, std::int64_t 值) {
            if (初始服务要求确认) return true;
            const auto 关系 = 全局基础数据集.添加字段值(
                需求节点, 字段, 基础值{值});
            if (有效(关系)) 需求字段组.push_back(关系);
            return 有效(关系);
        };
        if (!加需求节点字段(节点类型字段, 需求节点类型)
            || !加需求节点字段(需求主体字段, 父需求->需求主体存在节点)
            || !加需求I64字段(需求执行域字段, static_cast<std::int64_t>(新需求执行域::自我执行))
            || !加需求节点字段(目标存在字段, 请求.目标存在节点)
            || !加需求节点字段(目标特征类型字段,
                请求.目标.目标特征类型概念节点)
            || !加需求I64字段(目标形式字段,
                static_cast<std::int64_t>(请求.目标.目标形式))
                || !加需求I64字段(目标取值位置字段, static_cast<std::int64_t>(请求.目标.取值位置))
            || !加需求I64字段(来源类型字段, 来源类型值)
            || !加需求I64字段(活动状态字段,
                static_cast<std::int64_t>(新需求活动状态::活动))
            || !加需求I64字段(需求权重字段, 0)) {
            结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        if (请求.目标.目标值域概念节点
            && !加需求节点字段(目标值域字段,
                *请求.目标.目标值域概念节点)) {
            结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        if (请求.目标.目标比较关系概念节点
            && !加需求节点字段(目标比较关系字段,
                *请求.目标.目标比较关系概念节点)) {
            结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        if (请求.目标.目标变化方向
            && !加需求I64字段(目标变化方向字段,
                static_cast<std::int64_t>(*请求.目标.目标变化方向))) {
            结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        if (请求.来源承接节点
            && !加需求节点字段(
                来源承接字段, *请求.来源承接节点)) {
            结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        const auto 已建父子关系 = 全局基础数据集.添加关系(
            请求.父需求节点, 需求节点,
            基础外部关系类型::父子, 需求父子关系角色);
        if (!有效(已建父子关系)) {
            结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        父子关系 = 已建父子关系;

        稳定编码 列表节点{};
        if (列表项) {
            列表节点 = 列表项->节点;
        } else {
            列表节点 = 全局基础数据集.新建节点();
            if (!有效(列表节点)) {
                结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                return 结果;
            }
            新列表节点 = 列表节点;
            const auto 加列表节点字段 = [&](稳定编码 字段, 稳定编码 目标) {
                const auto 关系 = 全局基础数据集.添加字段节点(
                    列表节点, 字段, 目标);
                if (有效(关系)) 新列表字段组.push_back(关系);
                return 有效(关系);
            };
            if (!加列表节点字段(节点类型字段, 需求列表项节点类型)
                || !加列表节点字段(目标存在字段, 请求.目标存在节点)
                || !加列表节点字段(目标特征类型字段,
                    请求.目标.目标特征类型概念节点)) {
                结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                return 结果;
            }
            const auto 形式关系 = 全局基础数据集.添加字段值(
                列表节点, 目标形式字段,
                基础值{static_cast<std::int64_t>(请求.目标.目标形式)});
            if (!有效(形式关系)) {
                结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                return 结果;
            }
            新列表字段组.push_back(形式关系);
            const auto 位置关系 = 全局基础数据集.添加字段值(列表节点, 目标取值位置字段,
                基础值{static_cast<std::int64_t>(请求.目标.取值位置)});
            if (!有效(位置关系)) {
                结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                return 结果;
            }
            新列表字段组.push_back(位置关系);
            if (请求.目标.目标值域概念节点
                && !加列表节点字段(目标值域字段,
                    *请求.目标.目标值域概念节点)) {
                结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                return 结果;
            }
            if (请求.目标.目标比较关系概念节点
                && !加列表节点字段(目标比较关系字段,
                    *请求.目标.目标比较关系概念节点)) {
                结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                return 结果;
            }
            if (请求.目标.目标变化方向) {
                const auto 方向关系 = 全局基础数据集.添加字段值(
                    列表节点, 目标变化方向字段,
                    基础值{static_cast<std::int64_t>(
                        *请求.目标.目标变化方向)});
                if (!有效(方向关系)) {
                    结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                    return 结果;
                }
                新列表字段组.push_back(方向关系);
            }
            const auto 登记 = 全局基础数据集.添加字段节点(
                需求树根节点, 需求列表项字段, 列表节点);
            if (!有效(登记)) {
                结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
                return 结果;
            }
            新列表登记字段 = 登记;
        }
        const auto 成员 = 全局基础数据集.添加字段节点(
            列表节点, 列表成员字段, 需求节点);
        if (!有效(成员)) {
            结果.状态 = 回滚() ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
            return 结果;
        }
        列表成员关系 = 成员;

        if (!读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 需求节点) || !读取列表项信息(列表节点)) {
            回滚();
            结果.状态 = 新需求操作状态::结构不一致;
            return 结果;
        }
        if (初始服务要求确认) {
            const auto 读回 = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 需求节点);
            要求需求物理(读回.服务要求确认组 == std::vector<稳定编码>{*初始服务要求确认}
                && 读回.目标存在节点 == 请求.目标存在节点 && 读回.目标 == 请求.目标
                && 读回.父需求节点 == 请求.父需求节点 && 读回.来源类型 == 请求.来源类型
                && 读回.来源承接节点 == 请求.来源承接节点
                && 读回.服务需求取得执行节点 == 初始服务需求取得执行节点);
            要求需求物理(核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 读回) == 列表节点);
        }
        std::set<稳定编码> 已访问{请求.父需求节点};
        if (!构建子树权重修改(需求目标读取上下文{特征服务_, 特征概念服务_}, 请求.父需求节点, 父需求->权重,
                std::nullopt, 已访问, 权重修改组)) {
            回滚();
            结果.状态 = 新需求操作状态::结构不一致;
            return 结果;
        }
        权重已尝试 = true;
        const auto 权重状态 = 应用需求权重修改(权重修改组);
        if (权重状态 != 需求权重写入状态::成功) {
            const auto 已回滚 = 回滚();
            结果.状态 = 已回滚 && 权重状态 == 需求权重写入状态::资源失败
                ? 新需求操作状态::资源失败
                : 新需求操作状态::结构不一致;
            return 结果;
        }

        结果.状态 = 新需求操作状态::已建立;
        结果.需求节点 = 需求节点;
        结果.需求列表项节点 = 列表节点;
        已成立前缀=结果; // D/list/父子/来源与权重均已成立，随后失败不得回滚。
        if (初始服务要求确认) {
            const auto 读回 = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 需求节点);
            要求需求物理(读回.服务需求取得执行节点 == 初始服务需求取得执行节点);
            要求需求物理(核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 读回) == 列表节点);
        }

        const 关联检查离域通知 变更通知{关联检查通知_};
        补齐目标实例(需求节点);
        return 结果;
    } catch (...) {
        if(!已成立前缀.需求节点&&!回滚())
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立普通需求",L"成立边界前安全清理失败，保留现场。");
        throw;
    }
}

void 新_需求类::装配服务要求确认读取接口(
    const 新服务要求确认读取接口* 接口) noexcept {
    // 调用方保证启动前/全部join后的生命周期边界；禁止运行期替换。
    if (!接口 || !服务要求确认读取接口_ || 服务要求确认读取接口_ == 接口)
        服务要求确认读取接口_ = 接口;
}

std::optional<新部分服务要求读取结果> 新_需求类::读取部分服务要求关系保护(
    稳定编码 要求) const noexcept {
    if (!部分服务要求读取接口_) return std::nullopt;
    return 部分服务要求读取接口_->读取部分服务要求(要求);
}

新部分服务要求读取结果 新_需求类::读取部分服务要求(
    稳定编码 要求节点) const noexcept {
    using S = 新部分服务要求读取状态;
    try {
        if (!有效(要求节点)) return {S::材料不存在, {}, {}};
        要求需求物理(部分服务要求读取接口_ != nullptr);
        auto 结果 = 部分服务要求读取接口_->读取部分服务要求(要求节点);
        if (结果.状态 == S::材料不存在) {
            要求需求物理(!结果.材料);
            return 结果;
        }
        要求需求物理(结果.状态 == S::已读取 && 结果.材料
            && 结果.材料->要求节点 == 要求节点 && 有效(结果.材料->来源人类节点)
            && !结果.发布预期节点组.empty());
        return 结果;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取部分服务要求", L"正式来源材料读取或身份核验故障");
    }
}

新服务要求确认读取结果 新_需求类::读取服务要求确认身份(
    稳定编码 确认节点) const noexcept {
    using S = 新服务要求确认状态;
    try {
        if (!服务要求确认读取接口_) return {S::未装配, {}};
        const auto 结果 = 服务要求确认读取接口_->读取服务要求确认身份(确认节点);
        if (结果.状态 == S::已读取) {
            要求需求物理(结果.确认 && 有效(确认节点) && 结果.确认->确认节点 == 确认节点
                && 有效(结果.确认->理解节点) && 有效(结果.确认->来源人类节点)
                && 有效(结果.确认->目标存在节点) && 目标形状合法(结果.确认->目标));
        } else {
            要求需求物理(结果.状态 == S::未装配 || 结果.状态 == S::确认不存在
                || 结果.状态 == S::结构不一致 || 结果.状态 == S::资源失败);
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构不一致, {}}; }
}

新服务要求确认保护结果 新_需求类::准备服务要求确认语义保护(
    稳定编码 确认节点,std::optional<稳定编码> 额外来源人类) const noexcept {
    if (!服务要求确认读取接口_)
        return {新服务要求确认保护状态::未装配, {}};
    return 服务要求确认读取接口_->准备服务要求确认语义保护(确认节点,额外来源人类);
}

新服务要求确认读取结果 新_需求类::复核服务要求确认语义(
    稳定编码 确认节点) const noexcept {
    using S = 新服务要求确认状态;
    try {
        if (!服务要求确认读取接口_) return {S::未装配, {}};
        const auto 结果 = 服务要求确认读取接口_->复核服务要求确认语义(确认节点);
        if (结果.状态 == S::当前有效) {
            要求需求物理(结果.确认 && 有效(确认节点) && 结果.确认->确认节点 == 确认节点
                && 有效(结果.确认->理解节点) && 有效(结果.确认->来源人类节点)
                && 有效(结果.确认->目标存在节点) && 目标形状合法(结果.确认->目标));
        } else {
            要求需求物理(结果.状态 == S::需重新确认 || 结果.状态 == S::未装配
                || 结果.状态 == S::确认不存在 || 结果.状态 == S::结构不一致
                || 结果.状态 == S::资源失败);
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构不一致, {}}; }
}

新需求操作状态 新_需求类::配置服务要求采用来源已核验(
    稳定编码 结算需求, 稳定编码 结算任务,
    const 特征任务成员读取接口& 任务读取) noexcept {
    try { return 配置服务要求采用来源可抛内部(结算需求,结算任务,任务读取); }
    catch (const 需求物理读取失败& e) {
        return e.原因 == 基础结构操作状态::资源失败 ? 新需求操作状态::资源失败 : 新需求操作状态::结构不一致;
    } catch (const std::bad_alloc&) { return 新需求操作状态::资源失败; }
    catch (...) { return 新需求操作状态::结构不一致; }
}

新需求操作状态 新_需求类::配置服务要求采用来源可抛内部(
    稳定编码 结算需求, 稳定编码 结算任务,
    const 特征任务成员读取接口& 任务读取) {
    {
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化()) return 新需求操作状态::尚未初始化;
        if (!有效(结算需求) || !有效(结算任务)) return 新需求操作状态::入口拒绝;
        if (服务要求任务读取接口_ && (服务要求任务读取接口_ != &任务读取
            || 服务要求结算需求_ != 结算需求 || 服务要求结算任务_ != 结算任务))
            return 新需求操作状态::入口拒绝;
        const auto 父 = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 结算需求), 根 = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 服务根需求节点);
        (void)核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 父); (void)核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 根);
        if (父.根角色 || 父.父需求节点 != 服务根需求节点 || 根.根角色 != 新需求根角色::服务)
            return 新需求操作状态::父需求不合法;
        const auto 对应 = 任务读取.读取任务所属需求(结算任务);
        if (对应.状态 == 特征任务成员读取状态::资源失败) return 新需求操作状态::资源失败;
        if (对应.状态 != 特征任务成员读取状态::已读取 || 对应.需求节点 != 结算需求)
            return 新需求操作状态::任务来源未接通;
        // 重复核验可能发生在运行期采用中；冻结配置不能再次写入，
        // 否则即使写回相同值，也会与无锁来源读取产生数据竞争。
        if (服务要求任务读取接口_) return 新需求操作状态::无变化;
        服务要求结算需求_ = 结算需求; 服务要求结算任务_ = 结算任务;
        服务要求任务读取接口_ = &任务读取;
        return 新需求操作状态::已修改;
    }
}

新服务要求采用关系结果 新_需求类::查询服务要求采用关系(稳定编码 确认节点) const noexcept {
    using S = 新服务要求采用关系状态;
    try { return 查询服务要求采用关系可抛内部(确认节点); }
    catch (const 需求物理读取失败& e) {
        return {e.原因 == 基础结构操作状态::资源失败 ? S::资源失败 : S::结构不一致, {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构不一致, {}}; }
}

新服务要求采用关系结果 新_需求类::读取服务要求采用保护(
    稳定编码 确认节点, std::vector<基础联合节点快照>& 输出) const noexcept {
    using S = 新服务要求采用关系状态;
    try {
        std::vector<基础联合节点快照> 保护;
        auto r = 查询服务要求采用关系可抛内部(确认节点, &保护);
        if (r.状态 == S::已读取) 输出 = std::move(保护);
        return r;
    } catch (新需求目标定义核验状态 s) {
        using V = 新需求目标定义核验状态;
        return {s == V::前提已变化 ? S::前提已变化 : s == V::依赖未就绪 ? S::未装配
            : s == V::资源失败 ? S::资源失败 : S::结构不一致};
    } catch (const 需求物理读取失败& e) {
        return {e.原因 == 基础结构操作状态::资源失败 ? S::资源失败 : S::结构不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (...) { return {S::结构不一致}; }
}

新服务要求采用关系结果 新_需求类::查询服务要求采用关系可抛内部(
    稳定编码 确认节点, std::vector<基础联合节点快照>* 保护) const {
    using S = 新服务要求采用关系状态;
    using C = 新服务要求确认状态;
    {
        if (!结构已初始化() || !服务要求确认读取接口_) return {S::未装配, {}};
        const auto 固定确认 = [&](稳定编码 n) {
            auto r = 服务要求确认读取接口_->读取服务要求确认固定保护(确认节点, n);
            if (r.前提已变化 || (r.状态 == C::已读取 && !并需求保护(*保护, r.完整保护)))
                throw 新需求目标定义核验状态::前提已变化;
            if (r.状态 == C::已读取)
                要求需求物理(!r.完整保护.empty() && r.同义 && *r.同义);
            return 新服务要求确认读取结果{r.状态, std::move(r.确认)};
        };
        const auto 确认 = 保护 ? 固定确认(确认节点) : 服务要求确认读取接口_->读取服务要求确认身份(确认节点);
        if (确认.状态 == C::未装配) return {S::未装配, {}};
        if (确认.状态 == C::确认不存在) return {S::确认不存在, {}};
        if (确认.状态 == C::资源失败) return {S::资源失败, {}};
        要求需求物理(确认.状态 == C::已读取 && 确认.确认
            && 确认.确认->确认节点 == 确认节点);
        const auto 来源 = [&] {
            if (!保护) return 全局基础数据集.查询字段引用节点结构(确认节点, 服务要求确认字段);
            基础引用节点结构结果 r{基础结构操作状态::已完成};
            const auto anchor = 取得服务实例物理保护(确认节点, *保护);
            for (const auto& f : anchor.入向字段组) if (f.字段节点 == 服务要求确认字段) {
                要求需求物理(f.内容 == 基础字段内容{确认节点});
                auto d = 取得服务实例物理保护(f.所属节点, *保护);
                要求需求物理(std::ranges::find(d.结构.字段组, f) != d.结构.字段组.end());
                r.引用字段组.push_back(f);
                r.来源节点组.push_back(std::move(d.结构));
            }
            return r;
        }();
        if (来源.状态 != 基础结构操作状态::已完成) throw 需求物理读取失败{来源.状态};
        要求需求物理(来源.引用字段组.size() == 来源.来源节点组.size()
            && 来源.来源节点组.size() <= 1);
        if (来源.来源节点组.empty()) return {S::已读取, {}};
        if (!服务要求任务读取接口_ || !有效(服务要求结算需求_) || !有效(服务要求结算任务_))
            return {S::未装配, {}};
        const 需求目标读取上下文 上下文{特征服务_, 特征概念服务_};
        const auto 治理 = 解码需求治理物理(上下文, 来源.来源节点组.front(), false, 保护);
        const auto d = 投影完整需求(治理);
        要求需求物理(来源.引用字段组.front().所属节点 == d.节点
            && 来源.引用字段组.front().字段节点 == 服务要求确认字段
            && std::get_if<稳定编码>(&来源.引用字段组.front().内容)
            && std::get<稳定编码>(来源.引用字段组.front().内容) == 确认节点);
        const bool 合法来源 = (d.来源类型 == 新需求来源类型::任务子目标 && d.来源承接节点 == 服务要求结算任务_)
            || (d.来源类型 == 新需求来源类型::外部服务要求 && 治理.外部要求节点
                && 确认.确认->来源要求节点 == 治理.外部要求节点 && !d.来源承接节点);
        要求需求物理(!d.根角色 && d.父需求节点 == 服务要求结算需求_
            && 合法来源
            && std::binary_search(d.服务要求确认组.begin(), d.服务要求确认组.end(), 确认节点));
        (void)核验需求列表物理(上下文, d, 保护);
        const auto 读需求 = [&](稳定编码 n) {
            if (!保护) return 读取需求完整物理(上下文, n);
            const auto raw = 取得服务实例物理保护(n, *保护);
            return 投影完整需求(解码需求治理物理(上下文, raw.结构, false, 保护));
        };
        const auto 父 = 读需求(服务要求结算需求_), 根 = 读需求(服务根需求节点);
        要求需求物理(!父.根角色 && 父.父需求节点 == 服务根需求节点 && 根.根角色 == 新需求根角色::服务);
        (void)核验需求列表物理(上下文, 父, 保护);
        (void)核验需求列表物理(上下文, 根, 保护);
        std::vector<基础联合节点快照> 任务保护;
        const auto 对应 = 保护 ? 服务要求任务读取接口_->读取任务所属需求保护(服务要求结算任务_, 任务保护)
            : 服务要求任务读取接口_->读取任务所属需求(服务要求结算任务_);
        if (对应.状态 == 特征任务成员读取状态::资源失败) return {S::资源失败, {}};
        if (对应.状态 == 特征任务成员读取状态::未装配) return {S::未装配, {}};
        要求需求物理(对应.状态 == 特征任务成员读取状态::已读取
            && 对应.需求节点 == 服务要求结算需求_);
        if (保护) {
            要求需求物理(!任务保护.empty());
            if (!并需求保护(*保护, 任务保护)) throw 新需求目标定义核验状态::前提已变化;
        }
        // 每个引用都必须是完整正式确认；只比较固定含义，不捕获当前概念。
        for (const auto c : d.服务要求确认组) {
            const auto r = 保护 ? 固定确认(c) : 服务要求确认读取接口_->读取服务要求确认身份(c);
            if (r.状态 == C::资源失败) return {S::资源失败, {}};
            if (r.状态 == C::未装配) return {S::未装配, {}};
            要求需求物理(r.状态 == C::已读取 && r.确认 && r.确认->确认节点 == c
                && r.确认->来源人类节点 == d.目标存在节点
                && r.确认->目标存在节点 == d.目标存在节点 && r.确认->目标 == d.目标);
            if (保护) continue; // 同义已由同一份固定材料判定。
            const auto 同义 = 服务要求确认读取接口_->比较服务要求确认固定语义(确认节点, c);
            if (同义.状态 == C::资源失败) return {S::资源失败, {}};
            if (同义.状态 == C::未装配) return {S::未装配, {}};
            要求需求物理(同义.状态 == C::已读取 && 同义.同义 && *同义.同义);
        }
        return {S::已读取, {d.节点}};
    }
}

新服务要求采用关系结果 新_需求类::查询服务需求取得来源(
    稳定编码 取得执行节点) const noexcept {
    using S = 新服务要求采用关系状态;
    try { return 查询服务需求取得来源可抛内部(取得执行节点); }
    catch (const 需求物理读取失败& e) {
        return {e.原因 == 基础结构操作状态::资源失败 ? S::资源失败 : S::结构不一致, {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构不一致, {}}; }
}

新服务要求采用关系结果 新_需求类::查询服务需求取得来源可抛内部(
    稳定编码 取得执行节点) const {
    using S = 新服务要求采用关系状态;
    {
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化() || !服务要求确认读取接口_ || !服务要求任务读取接口_
            || !有效(服务要求结算需求_) || !有效(服务要求结算任务_)) return {S::未装配, {}};
        要求需求物理(有效(取得执行节点));
        (void)读取需求物理节点(取得执行节点);
        auto 全集读取 = 查询全部需求列表可抛内部(std::stop_token{});
        const auto* 全集结果 = std::get_if<新需求列表全集结果>(&全集读取);
        要求需求物理(全集结果);
        const auto& 全集 = *全集结果;
        if (全集.状态 != 新需求操作状态::已找到)
            return {全集.状态 == 新需求操作状态::资源失败 ? S::资源失败 : S::结构不一致, {}};
        std::vector<稳定编码> 结果;
        for (const auto& 投影 : 全集.需求组) {
            if (投影.服务需求取得执行节点 != 取得执行节点) continue;
            const auto d = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 投影.节点);
            const bool 合法来源 = (d.来源类型 == 新需求来源类型::任务子目标
                && d.来源承接节点 == 服务要求结算任务_)
                || (d.来源类型 == 新需求来源类型::外部服务要求
                    && 投影.外部要求节点 && !d.来源承接节点);
            要求需求物理(投影.完整目标 && d == 投影完整需求(投影) && !d.根角色 && d.父需求节点 == 服务要求结算需求_
                && 合法来源
                && !d.服务要求确认组.empty());
            (void)核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, d);
            for (const auto 确认 : d.服务要求确认组) {
                const auto 采用 = 查询服务要求采用关系可抛内部(确认);
                if (采用.状态 == S::资源失败 || 采用.状态 == S::未装配) return 采用;
                要求需求物理(采用.状态 == S::已读取 && 采用.需求节点组 == std::vector<稳定编码>{d.节点});
            }
            结果.push_back(d.节点);
        }
        要求需求物理(结果.size() <= 1);
        // 只检查此强类型字段的入向闭包，防止半发布D被正式全集遗漏后盲建第二D。
        const auto 引用 = 全局基础数据集.查询字段引用节点结构(取得执行节点, 服务需求取得执行字段);
        if (引用.状态 != 基础结构操作状态::已完成) throw 需求物理读取失败{引用.状态};
        要求需求物理(引用.引用字段组.size() == 结果.size() && 引用.来源节点组.size() == 结果.size());
        if (!结果.empty()) {
            const auto& 字段 = 引用.引用字段组.front();
            const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
            要求需求物理(字段.字段节点 == 服务需求取得执行字段 && 字段.所属节点 == 结果.front()
                && 目标 && *目标 == 取得执行节点
                && 引用.来源节点组.front().节点.编码 == 结果.front());
        }
        return {S::已读取, std::move(结果)};
    }
}

新服务要求执行守卫结果 新_需求类::复核需求服务要求语义(稳定编码 需求节点) const noexcept {
    return 复核需求服务要求语义内部(需求节点,nullptr);
}
新服务要求执行守卫结果 新_需求类::复核需求服务要求语义内部(
    稳定编码 需求节点,提议源收集批* 源) const noexcept {
    调试内部::筹办计时 分段耗时(L"复核需求服务要求语义内部", 需求节点.值);
    using S = 新服务要求执行守卫状态;
    using C = 新服务要求确认状态;
#ifdef HY_EGO_DEBUG_LOG_DEMAND_SOURCE_GUARD
    bool 有行动请求=false;
    const char* 诊断步骤="ENTER";
    auto 诊断需求=需求节点;
    std::size_t 诊断链深=0;
    需求守卫诊断内部::最近故障[0]=0;
    const auto 记录守卫故障=[&](const char* 分类,int 物理原因,unsigned 物理行) noexcept {
        (void)_snprintf_s(需求守卫诊断内部::最近故障,_TRUNCATE,
            ";guardOrigin=%s;step=%s;initialD=%llu;currentD=%llu;depth=%llu;requestSeen=%u;physical=%d;physicalLine=%u",
            分类,诊断步骤,static_cast<unsigned long long>(需求节点.值),
            static_cast<unsigned long long>(诊断需求.值),static_cast<unsigned long long>(诊断链深),
            有行动请求 ? 1u : 0u,物理原因,物理行);
    };
#define HY_EGO_DEMAND_GUARD_STEP(步骤,节点) do { 诊断步骤=步骤;诊断需求=节点; } while(false)
#define HY_EGO_DEMAND_GUARD_FAILURE(分类,原因,行) 记录守卫故障(分类,原因,行)
#define HY_EGO_DEMAND_GUARD_DEPTH() (++诊断链深)
#else
#define HY_EGO_DEMAND_GUARD_STEP(步骤,节点) ((void)0)
#define HY_EGO_DEMAND_GUARD_FAILURE(分类,原因,行) ((void)0)
#define HY_EGO_DEMAND_GUARD_DEPTH() ((void)0)
#endif
    try {
        if (!结构已初始化()) return {S::未装配, {}, {}};
        std::set<稳定编码> 已读, 确认集合;
        std::optional<稳定编码> 阻塞;
        std::vector<新需求信息> chain;
        std::vector<基础联合节点快照> protect;
        std::vector<新行动请求承接来源> requests;
        {
            // 只在本域锁内冻结父链及原始预期；一切语言/确认owner调用在此作用域之后。
            分段耗时.记(L"等守卫需求锁");
            std::lock_guard lock(新需求互斥);
            分段耗时.记(L"取得守卫需求锁");
            auto id=需求节点;
            for(;;) {
                HY_EGO_DEMAND_GUARD_STEP("RAW_READ",id);
                分段耗时.记(L"读父链节点");
                const auto raw=全局基础数据集.查询节点组完整结构({id});
                if(raw.状态==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
                要求需求物理(raw.状态==基础结构操作状态::已完成&&raw.节点组.size()==1);
                if(!raw.节点组.front().快照) {
                    if(chain.empty())return {S::需求不存在,{},{}};
                    // 本域锁内读取到子D仍引用缺失的父D是断链，不是重读能够消除的并发变化。
                    return {S::结构不一致,{},{}};
                }
                const auto& n=*raw.节点组.front().快照;
                分段耗时.记(L"辨别来源");
                HY_EGO_DEMAND_GUARD_STEP("SOURCE_KIND",id);
#ifdef HY_EGO_DEBUG_LOG_DEMAND_SOURCE_GUARD
                for(const auto& 字段:n.结构.字段组) {
                    if(字段.字段节点!=来源类型字段)continue;
                    if(const auto* 值=std::get_if<基础值>(&字段.内容))
                        if(const auto* 类别=std::get_if<std::int64_t>(&值->材料))
                            if(*类别==static_cast<std::int64_t>(新需求来源类型::行动请求))有行动请求=true;
                }
#endif
                HY_EGO_DEMAND_GUARD_STEP("MERGE_RAW",id);
                if(!源&&!并需求保护(protect,{n})){
                    return {S::前提已变化,{},{}};
                }
                const auto 本源=源 ? 构造需求提议源前提(n) : 基础只读预期{};
                HY_EGO_DEMAND_GUARD_STEP("PROJECT_TARGET",id);
                分段耗时.记(L"投影需求目标实例");
                const auto 目标投影=投影需求目标实例(需求目标读取上下文{特征服务_,特征概念服务_},n.结构,&protect,false,源 ? &本源 : nullptr);
                HY_EGO_DEMAND_GUARD_STEP("DECODE_DEMAND",id);
                分段耗时.记(L"解码需求治理物理");
                const auto d=解码需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},目标投影);
                if(源) {
                    if(d.执行域==新需求执行域::自我执行) {
                        合并提议源前提(源->前提,本源);源->需求节点组.insert(id);
                    } else if(!并需求保护(protect,{n}))return {S::前提已变化,{},{}};
                }
                if(!d.完整目标||d.信息完善阶段==新需求信息完善阶段::待完善)return {S::需求信息待完善,id,{}};
                HY_EGO_DEMAND_GUARD_STEP("CHECK_CHAIN",id);
                要求需求物理(已读.insert(id).second);
                auto full=投影完整需求(d);
                HY_EGO_DEMAND_GUARD_STEP("CHECK_LIST",id);
                分段耗时.记(L"核验需求列表物理");
                (void)核验需求列表物理(需求目标读取上下文{特征服务_,特征概念服务_},full);
                chain.push_back(std::move(full));
                HY_EGO_DEMAND_GUARD_DEPTH();
                if(d.根角色)break;
                分段耗时.记(L"检查父链");
                HY_EGO_DEMAND_GUARD_STEP("PARENT_LINK",id);
                要求需求物理(d.父需求节点.has_value());id=*d.父需求节点;
            }
        }
        分段耗时.记(L"核对行动请求");
        for(const auto& d:chain) {
            HY_EGO_DEMAND_GUARD_STEP("REQUEST_SOURCE",d.节点);
            if(d.行动请求来源) {
                const auto fresh=读取行动请求承接来源保护(*d.行动请求来源);
                if(fresh.状态==新行动请求来源读取状态::资源失败)return {S::资源失败,{},{}};
                if(fresh.状态==新行动请求来源读取状态::前提已变化)return {S::前提已变化,d.节点,{}};
                if(fresh.状态==新行动请求来源读取状态::依赖未就绪)return {S::未装配,{},{}};
                要求需求物理(fresh.状态==新行动请求来源读取状态::已读取&&fresh.信息
                    &&fresh.信息->目标==新需求完整目标{d.目标存在节点,d.目标}
                    &&d.父需求节点==服务要求结算需求_&&d.需求主体存在节点==d.行动请求来源->受请求者节点);
                // 同U的唯一Ds也纳入保护；后代的目标无需等于祖先Ds的目标。
                const auto adopted=查询行动请求自我需求内部(*d.行动请求来源,源);
                if(adopted.状态==新需求操作状态::资源失败)return {S::资源失败,{},{}};
                if(adopted.状态==新需求操作状态::前提已变化)return {S::前提已变化,d.节点,{}};
                要求需求物理(adopted.状态==新需求操作状态::已找到&&adopted.信息&&adopted.信息->节点==d.节点);
                if(!并需求保护(protect,fresh.完整保护)||!并需求保护(protect,adopted.完整保护))return {S::前提已变化,d.节点,{}};
                requests.push_back(*d.行动请求来源);
            }
            for (const auto c : d.服务要求确认组) {
                HY_EGO_DEMAND_GUARD_STEP("OLD_CONFIRMATION",d.节点);
                if (!服务要求确认读取接口_) return {S::未装配, {}, {}};
                const auto 采用 = 查询服务要求采用关系可抛内部(c);
                if (采用.状态 == 新服务要求采用关系状态::资源失败) return {S::资源失败, {}, {}};
                if (采用.状态 == 新服务要求采用关系状态::未装配) return {S::未装配, {}, {}};
                要求需求物理(采用.状态 == 新服务要求采用关系状态::已读取
                    && 采用.需求节点组 == std::vector<稳定编码>{d.节点});
                const auto r = 服务要求确认读取接口_->复核服务要求确认语义(c);
                if (r.状态 == C::资源失败) return {S::资源失败, {}, {}};
                if (r.状态 == C::未装配) return {S::未装配, {}, {}};
                要求需求物理((r.状态 == C::当前有效 || r.状态 == C::需重新确认) && r.确认
                    && r.确认->确认节点 == c && r.确认->来源人类节点 == d.目标存在节点
                    && r.确认->目标存在节点 == d.目标存在节点 && r.确认->目标 == d.目标);
                确认集合.insert(c);
                if (r.状态 == C::需重新确认 && !阻塞) 阻塞 = d.节点;
            }
        }
        HY_EGO_DEMAND_GUARD_STEP("DEDUP_REQUESTS",需求节点);
        std::sort(requests.begin(),requests.end(),[](const auto& a,const auto& b){return a.需求来源.采用含义节点<b.需求来源.采用含义节点;});
        for(std::size_t i=1;i<requests.size();++i)if(requests[i-1].需求来源.采用含义节点==requests[i].需求来源.采用含义节点)
            要求需求物理(requests[i-1]==requests[i]);
        requests.erase(std::unique(requests.begin(),requests.end()),requests.end());
        if(!核同提议源(源))return {S::前提已变化,{},{}};
        if(requests.empty()) {
            if(确认集合.empty())return {S::不涉及,{},{}};
            // 旧确认的语义owner未提供联合保护，不能把父链快照伪装成其完整保护。
            return {阻塞 ? S::需重新确认 : S::当前有效,阻塞,{确认集合.begin(),确认集合.end()}};
        }
        if(!需求内容保护未变(protect))return {S::前提已变化,{},{}};
        return {阻塞 ? S::需重新确认 : S::当前有效, 阻塞,
            std::vector<稳定编码>(确认集合.begin(), 确认集合.end()),std::move(requests),std::move(protect)};
    } catch (新需求目标定义核验状态 s) {
        // 依赖未就绪沿用本守卫行动请求来源依赖未就绪的既有口径归入未装配。
        if(s==新需求目标定义核验状态::依赖未就绪)return {S::未装配,{},{}};
        if(s==新需求目标定义核验状态::资源失败)return {S::资源失败,{},{}};
        if(s!=新需求目标定义核验状态::前提已变化)
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求服务来源",L"未知目标核验异常。");
        return {S::前提已变化,{},{}};
    } catch (const 需求物理读取失败& e) {
        if(e.原因!=基础结构操作状态::资源失败)
            HY_EGO_DEMAND_GUARD_FAILURE("PHYSICAL_READ_FAILURE",static_cast<int>(e.原因),e.诊断行);
        return {e.原因 == 基础结构操作状态::资源失败 ? S::资源失败 : S::结构不一致, {}, {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求服务来源",L"正式父链或来源结构损坏"); }
}
#undef HY_EGO_DEMAND_GUARD_STEP
#undef HY_EGO_DEMAND_GUARD_FAILURE
#undef HY_EGO_DEMAND_GUARD_DEPTH

新服务要求需求建立结果 新_需求类::建立或取得服务要求需求已核验(
    稳定编码 确认节点) noexcept {
    return 建立或取得服务要求需求内部(确认节点, std::nullopt);
}

新服务要求需求建立结果 新_需求类::建立或取得服务要求需求已核验(
    稳定编码 确认节点, 稳定编码 取得执行节点) noexcept {
    if (!有效(取得执行节点)) return {新服务要求需求建立状态::结构不一致, {}};
    return 建立或取得服务要求需求内部(确认节点, 取得执行节点);
}

新服务要求需求建立结果 新_需求类::建立或取得服务要求需求内部(
    稳定编码 确认节点, std::optional<稳定编码> 取得执行节点) noexcept {
    using S = 新服务要求需求建立状态;
    using C = 新服务要求确认状态;
    新服务要求需求建立结果 结果;
    结果.建立结果.emplace();
    auto& 前缀=*结果.建立结果;
    const auto 返回=[&](S s) { 结果.状态=s;return 结果; };
    try {
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化() || !服务要求确认读取接口_ || !服务要求任务读取接口_) return 结果;
        std::optional<新需求信息> 同次已有;
        if (取得执行节点) {
            // 唯一合法调用方self已核验X返回和动作；本owner只核验节点与出生来源闭包。
            (void)读取需求物理节点(*取得执行节点);
            const auto 来源 = 查询服务需求取得来源可抛内部(*取得执行节点);
            if (来源.状态 == 新服务要求采用关系状态::资源失败)return 返回(S::资源失败);
            if (来源.状态 == 新服务要求采用关系状态::未装配)return 返回(S::未装配);
            要求需求物理(来源.状态==新服务要求采用关系状态::已读取);
            要求需求物理(来源.需求节点组.size() <= 1);
            if (!来源.需求节点组.empty()) {
                前缀.需求节点=来源.需求节点组.front();
                同次已有 = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 来源.需求节点组.front());
                要求需求物理(同次已有->服务需求取得执行节点 == 取得执行节点
                    && std::binary_search(同次已有->服务要求确认组.begin(),
                        同次已有->服务要求确认组.end(), 确认节点));
            }
        }
        const auto 映射确认 = [](C 状态) {
            if (状态 == C::需重新确认) return S::需重新确认;
            if (状态 == C::未装配) return S::未装配;
            if (状态 == C::资源失败) return S::资源失败;
            if (状态 == C::确认不存在) return S::确认不合法;
            return S::结构不一致;
        };
        const auto 新确认 = 服务要求确认读取接口_->复核服务要求确认语义(确认节点);
        if (新确认.状态 != C::当前有效) {
            要求需求物理(映射确认(新确认.状态)!=S::结构不一致);
            return 返回(映射确认(新确认.状态));
        }
        要求需求物理(新确认.确认 && 新确认.确认->确认节点 == 确认节点
            && 新确认.确认->来源人类节点 == 新确认.确认->目标存在节点);
        if (新确认.确认->来源要求节点) {
            const 新外部服务需求采用结果 已知{新外部服务需求采用状态::工程故障,
                前缀.需求节点,前缀.需求列表项节点};
            const auto 外部 = 建立或取得外部服务需求已核验({
                *新确认.确认->来源要求节点, 新确认.确认->理解节点, 确认节点}, 取得执行节点,&已知);
            using E = 新外部服务需求采用状态;
            if(外部.需求节点)前缀.需求节点=外部.需求节点;
            if(外部.需求列表项节点)前缀.需求列表项节点=外部.需求列表项节点;
            if(外部.状态==E::前提已变化||外部.状态==E::资源失败) {
                if(外部.状态==E::前提已变化) {
                    前缀.状态=新需求操作状态::前提已变化;
                    return 返回(S::前提已变化);
                }
                前缀.状态=新需求操作状态::资源失败;
                return 返回(S::资源失败);
            }
            // 目标内容依赖未就绪属合法等待，与本函数其它依赖未就绪路径同口径。
            if (外部.状态 == E::依赖未就绪) return 返回(S::未装配);
            if (外部.状态 == E::材料待完善 || 外部.状态 == E::需重新确认)
                return 返回(S::需重新确认);
            if (外部.状态 == E::来源不符 || 外部.状态 == E::要求不存在)
                return 返回(S::确认不合法);
            要求需求物理((外部.状态 == E::已建立 || 外部.状态 == E::已复用)
                && 外部.需求节点 && 外部.需求列表项节点);
            // 仅新建D记录本次X；复用的历史R/D不补写或转移取得来源。
            const bool 新建 = 外部.状态 == E::已建立;
            return {新建 ? S::已建立 : S::已复用,
                新需求建立结果{新建 ? 新需求操作状态::已建立 : 新需求操作状态::已复用,
                    外部.需求节点, 外部.需求列表项节点}};
        }
        const auto 配置 = 配置服务要求采用来源可抛内部(
            服务要求结算需求_, 服务要求结算任务_, *服务要求任务读取接口_);
        if(配置==新需求操作状态::资源失败)return 返回(S::资源失败);
        要求需求物理(配置==新需求操作状态::无变化||配置==新需求操作状态::已修改);
        // 即使是新同义确认，也须先拒绝已有的异D/半发布来源，不能先追加再发现损坏。
        const auto 已采用关系 = 查询服务要求采用关系可抛内部(确认节点);
        if(已采用关系.状态==新服务要求采用关系状态::资源失败)return 返回(S::资源失败);
        if(已采用关系.状态==新服务要求采用关系状态::未装配)return 返回(S::未装配);
        要求需求物理(已采用关系.状态==新服务要求采用关系状态::已读取);
        if(!已采用关系.需求节点组.empty()) {
            要求需求物理(已采用关系.需求节点组.size()==1
                &&(!前缀.需求节点||前缀.需求节点==已采用关系.需求节点组.front()));
            前缀.需求节点=已采用关系.需求节点组.front();
        }
        const 新普通需求建立请求 请求{服务要求结算需求_, 新确认.确认->目标存在节点,
            新确认.确认->目标, 新需求来源类型::任务子目标, 服务要求结算任务_};
        if (同次已有) 要求需求物理(同次已有->目标存在节点 == 请求.目标存在节点
            && 同次已有->目标 == 请求.目标 && 同次已有->父需求节点 == 请求.父需求节点
            && 同次已有->来源类型 == 请求.来源类型 && 同次已有->来源承接节点 == 请求.来源承接节点);
        auto 列表读取=查询全部需求列表可抛内部(std::stop_token{});
        const auto* 列表结果=std::get_if<新需求列表全集结果>(&列表读取);
        要求需求物理(列表结果);
        const auto& 列表=*列表结果;
        if(列表.状态==新需求操作状态::资源失败)return 返回(S::资源失败);
        要求需求物理(列表.状态==新需求操作状态::已找到);
        std::optional<新需求信息> 已有;
        for (const auto& d : 列表.需求组) if (!d.根角色 && d.完整目标 && d.完整目标->目标存在节点 == 请求.目标存在节点
            && d.完整目标->目标 == 请求.目标 && d.父需求节点 == 请求.父需求节点
            && d.来源类型 == 请求.来源类型 && d.来源承接节点 == 请求.来源承接节点) {
            要求需求物理(!已有&&(!前缀.需求节点||前缀.需求节点==d.节点));
            前缀.需求节点=d.节点;
            已有 = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, d.节点);
        }
        要求需求物理(!同次已有 || (已有 && 已有->节点 == 同次已有->节点));
        if (已有) {
            要求需求物理(已采用关系.需求节点组.empty()
                || 已采用关系.需求节点组 == std::vector<稳定编码>{已有->节点});
            if (已有->服务要求确认组.empty()) return 返回(S::既有需求来源冲突);
            const auto 列表节点 = 核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, *已有);
            前缀.需求列表项节点=列表节点;
            for (const auto c : 已有->服务要求确认组) {
                const auto 旧确认 = 服务要求确认读取接口_->复核服务要求确认语义(c);
                if (旧确认.状态 != C::当前有效) {
                    要求需求物理(映射确认(旧确认.状态)!=S::结构不一致);
                    return 返回(映射确认(旧确认.状态));
                }
                要求需求物理(旧确认.确认 && 旧确认.确认->确认节点 == c
                    && 旧确认.确认->来源人类节点 == 已有->目标存在节点
                    && 旧确认.确认->目标存在节点 == 已有->目标存在节点 && 旧确认.确认->目标 == 已有->目标);
                const auto 同义 = 服务要求确认读取接口_->比较服务要求确认固定语义(c, 确认节点);
                if (同义.状态 != C::已读取) {
                    要求需求物理(映射确认(同义.状态)!=S::结构不一致);
                    return 返回(映射确认(同义.状态));
                }
                要求需求物理(同义.同义.has_value());
                if (!*同义.同义) return 返回(S::既有需求来源冲突);
            }
            结果.建立结果 = 新需求建立结果{新需求操作状态::已复用, 已有->节点, 列表节点};
            if (!std::binary_search(已有->服务要求确认组.begin(), 已有->服务要求确认组.end(), 确认节点)) {
                const auto 字段 = 全局基础数据集.添加字段节点(已有->节点, 服务要求确认字段, 确认节点);
                if (!有效(字段)) { 结果.状态 = S::资源失败; return 结果; }
                auto 预期 = 已有->服务要求确认组; 预期.push_back(确认节点); std::sort(预期.begin(), 预期.end());
                const auto 读回 = 读取需求完整物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 已有->节点);
                要求需求物理(读回.服务要求确认组 == 预期 && 读回.目标 == 已有->目标
                    && 读回.服务需求取得执行节点 == 已有->服务需求取得执行节点);
                (void)核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 读回);
            }
            结果.状态 = S::已复用;
            if(目标特征实例承载已启用_) {
                const auto s=确保目标特征实例承载可抛内部(已有->节点);
                if(s==新需求操作状态::资源失败)return 返回(S::资源失败);
                if(s==新需求操作状态::前提已变化)return 返回(S::前提已变化);
                if(s==新需求操作状态::目标内容依赖未就绪)return 返回(S::未装配);
                要求需求物理(s==新需求操作状态::已修改||s==新需求操作状态::无变化);
            }
        } else {
            要求需求物理(已采用关系.需求节点组.empty()&&!前缀.需求节点);
            const auto 建立 = 建立或取得普通需求来源可抛内部(请求, true, 确认节点, 取得执行节点,前缀);
            if (建立.状态 != 新需求操作状态::已建立) {
                if(建立.状态==新需求操作状态::资源失败)return 返回(S::资源失败);
                if(建立.状态==新需求操作状态::前提已变化)return 返回(S::前提已变化);
                if(建立.状态==新需求操作状态::目标内容依赖未就绪)return 返回(S::未装配);
                要求需求物理(false);
            }
            要求需求物理(建立.需求节点 && 建立.需求列表项节点);
            结果.状态 = S::已建立;
        }
        // 发布后fresh失败保留已发生的正式D及来源，不回滚、覆盖或盲建第二D。
        const auto 守卫 = 复核需求服务要求语义(*结果.建立结果->需求节点);
        if (守卫.状态 == 新服务要求执行守卫状态::需重新确认) 结果.状态 = S::需重新确认;
        else if (守卫.状态 == 新服务要求执行守卫状态::前提已变化) 结果.状态 = S::前提已变化;
        else if (守卫.状态 == 新服务要求执行守卫状态::资源失败) 结果.状态 = S::资源失败;
        else if (守卫.状态 == 新服务要求执行守卫状态::未装配) 结果.状态 = S::未装配;
        else 要求需求物理(守卫.状态 == 新服务要求执行守卫状态::当前有效);
        return 结果;
    } catch (const 需求物理读取失败& e) {
        if(e.原因==基础结构操作状态::节点不存在)结果.状态=S::前提已变化;
        else {
            if(e.原因!=基础结构操作状态::资源失败)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"采用服务要求需求",L"正式来源或需求结构损坏，保留事实。");
            结果.状态 = S::资源失败;
        }
    } catch (const std::bad_alloc&) { 结果.状态 = S::资源失败; }
    catch (const std::length_error&) { 结果.状态 = S::资源失败; }
    catch (新需求目标定义核验状态 s) {
        // 枚举无依赖未就绪，沿用守卫/采用链把依赖未就绪归入未装配的既有口径。
        if(s==新需求目标定义核验状态::依赖未就绪)结果.状态=S::未装配;
        else if(s==新需求目标定义核验状态::资源失败)结果.状态=S::资源失败;
        else {
            if(s!=新需求目标定义核验状态::前提已变化)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"采用服务要求需求",L"未知目标核验异常。");
            结果.状态=S::前提已变化;
        }
    }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"采用服务要求需求",L"采用工程故障，保留已成立前缀。"); }
    return 结果;
}

新行动请求来源读取结果 新_需求类::读取行动请求承接来源保护(
    const 新行动请求承接来源& s) const noexcept {
    using S=新行动请求来源读取状态;
    try {
        const auto& k=s.需求来源.键;
        if(!有效(k.接收消息节点)||!有效(s.需求来源.采用含义节点)||!有效(s.被认知需求节点)
            ||!有效(s.来源人类节点)||!有效(s.受请求者节点)||k.原文起点>=k.原文终点
            ||k.根出现路径.empty()||!std::all_of(k.根出现路径.begin(),k.根出现路径.end(),[](auto n){return n>=0;}))
            return {S::输入不适用,{},{}};
        // 装配只在线程启动前/最终join后变动；语言调用不持需求锁。
        const auto* language=接收认知语言读取接口_;
        if(!language||!结构已初始化())return {S::依赖未就绪,{},{}};
        const auto request=language->读取采用行动请求保护(s.需求来源.采用含义节点,s.受请求者节点,特征服务_,存在服务_);
        if(request.状态==新语言含义采用状态::资源失败)return {S::资源失败,{},{}};
        if(request.状态==新语言含义采用状态::前提已变化||request.状态==新语言含义采用状态::未找到)
            return {S::前提已变化,{},{}};
        if(request.状态!=新语言含义采用状态::已采用&&request.状态!=新语言含义采用状态::精确重复)
            return {S::输入不适用,{},{}};
        要求需求物理(request.信息&&!request.完整保护.empty());
        const auto& r=*request.信息;
        if(r.采用含义节点!=s.需求来源.采用含义节点
            ||r.受请求者E!=s.受请求者节点||r.需求来源!=k||r.请求来源.接收消息节点!=k.接收消息节点)
            return {S::输入不适用,{},{}};
        const auto found=查询接收认知来源需求(s.需求来源,*language,特征服务_);
        if(found.状态==新需求操作状态::资源失败)return {S::资源失败,{},{}};
        if(found.状态==新需求操作状态::前提已变化||found.状态==新需求操作状态::需求不存在)
            return {S::前提已变化,{},{}};
        if(found.状态==新需求操作状态::尚未初始化)return {S::依赖未就绪,{},{}};
        if(found.状态!=新需求操作状态::已找到)return {S::输入不适用,{},{}};
        要求需求物理(found.信息.has_value());
        if(found.信息->节点!=s.被认知需求节点)return {S::输入不适用,{},{}};
        const auto qualification=读取被认知需求完整资格保护(s.被认知需求节点,s.来源人类节点);
        if(qualification.状态==新被认知需求资格状态::资源失败)return {S::资源失败,{},{}};
        if(qualification.状态==新被认知需求资格状态::前提已变化)return {S::前提已变化,{},{}};
        if(qualification.状态==新被认知需求资格状态::依赖未就绪)return {S::依赖未就绪,{},{}};
        if(qualification.状态!=新被认知需求资格状态::已读取)return {S::输入不适用,{},{}};
        要求需求物理(qualification.信息.has_value());
        const auto& d=qualification.信息->需求;
        if(d!=*found.信息)return {S::前提已变化,{},{}};
        要求需求物理(d.完整目标&&d.已知目标&&d.执行域==新需求执行域::被认知&&!d.父需求节点
            &&d.需求主体存在节点==s.来源人类节点&&d.首次接收认知来源==std::optional{s.需求来源});
        // 原目标核验精确检查FT/值域/比较与U的期望需求映射，不只比较非零身份。
        const auto target=读取接收认知需求来源保护(*language,特征服务_,s.需求来源,s.来源人类节点,*d.已知目标,true,d.首次主体来源);
        if(target.状态==新需求操作状态::资源失败)return {S::资源失败,{},{}};
        if(target.状态==新需求操作状态::前提已变化)return {S::前提已变化,{},{}};
        if(target.状态==新需求操作状态::目标内容依赖未就绪)return {S::依赖未就绪,{},{}};
        要求需求物理(target.状态==新需求操作状态::已找到);
        auto protect=request.完整保护;
        if(!并需求保护(protect,found.完整保护)||!并需求保护(protect,qualification.完整保护)
            ||!并需求保护(protect,target.完整保护))return {S::前提已变化,{},{}};
        for(const auto id:{s.来源人类节点,s.受请求者节点,d.完整目标->目标存在节点}) {
            if(!加需求存在保护(id,存在服务_,protect))return {S::前提已变化,{},{}};
        }
        if (s.本次发生状态) {
            const auto 发生 = 读取主体需求发生关联按状态(*s.本次发生状态);
            if (!发生.关联 || !发生.记录节点 || 发生.关联->状态节点 != *s.本次发生状态
                || 发生.关联->定位.需求节点 != s.被认知需求节点
                || 发生.关联->定位.主体存在节点 != s.来源人类节点)
                return {S::输入不适用,{},{}};
            const auto 批 = 全局基础数据集.查询节点组完整结构(
                {*发生.记录节点, *s.本次发生状态, 发生.关联->定位.动作节点, 发生.关联->动作来源节点});
            if (批.状态 == 基础结构操作状态::资源失败) return {S::资源失败,{},{}};
            要求需求物理(批.状态 == 基础结构操作状态::已完成 && 批.节点组.size() == 4);
            for (const auto& 项 : 批.节点组) {
                if (!项.快照 || !并需求保护(protect, {*项.快照})) return {S::前提已变化,{},{}};
            }
            const auto 重读 = 读取主体需求发生关联按状态(*s.本次发生状态);
            if (重读.关联 != 发生.关联 || 重读.记录节点 != 发生.记录节点) return {S::前提已变化,{},{}};
        }
        if(!需求内容保护未变(protect))return {S::前提已变化,{},{}};
        return {S::已读取,新行动请求来源材料{s,*d.完整目标},std::move(protect)};
    }catch(const 新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{}};}
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        if(e.原因==基础结构操作状态::节点不存在)return {S::前提已变化,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取行动请求来源",L"正式来源结构损坏");
    }catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取行动请求来源",L"正式来源保护读取工程故障");}
}

新接收认知需求读取结果 新_需求类::查询行动请求自我需求已加锁(
    const 新行动请求承接来源& s,const std::vector<基础联合节点快照>& source,提议源收集批* 源) const {
    using S=新需求操作状态;
    auto protect=source;
    const auto capture=[&](稳定编码 id) {
        const auto r=全局基础数据集.查询节点组完整结构({id});
        if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1);
        if(!r.节点组.front().快照)throw 新需求目标定义核验状态::前提已变化;
        const auto n=*r.节点组.front().快照;
        需求物理游标 c{n.结构,{}};
        const bool 自我源=源&&c.引用(节点类型字段,false)==需求节点类型
            &&c.数值(需求执行域字段,false)==static_cast<std::int64_t>(新需求执行域::自我执行);
        if(自我源) {
            const auto p=构造需求提议源前提(n);
            合并提议源前提(源->前提,p);源->需求节点组.insert(id);
            (void)投影需求目标实例(需求目标读取上下文{特征服务_,特征概念服务_},n.结构,&protect,false,&p);
        } else {
            if(!并需求保护(protect,{n}))throw 新需求目标定义核验状态::前提已变化;
            if(读取唯一节点字段(id,节点类型字段)==需求节点类型)
                (void)投影需求目标实例(需求目标读取上下文{特征服务_,特征概念服务_},n.结构,&protect);
        }
        return n;
    };
    const auto 查重节点 = s.本次发生状态.value_or(s.需求来源.采用含义节点);
    (void)capture(查重节点); // 入向查重闭包与发布共用同一个正式节点保护。
    const auto refs = 全局基础数据集.查询字段引用节点结构(查重节点,
        s.本次发生状态 ? 行动请求发生状态字段 : 行动请求含义字段);
    if(refs.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    要求需求物理(refs.状态==基础结构操作状态::已完成&&refs.引用字段组.size()==refs.来源节点组.size());
    std::optional<稳定编码> 候选;
    for (const auto& 项 : refs.来源节点组) {
        const auto 编码 = 项.节点.编码;
        if (!s.本次发生状态 && !全局基础数据集.查询字段(编码, 行动请求发生状态字段).empty()) continue;
        要求需求物理(!候选);
        候选 = 编码;
    }
    std::optional<新需求治理信息> result;
    if (候选) {
        const auto raw=capture(*候选);
        const auto p=源 ? 构造需求提议源前提(raw) : 基础只读预期{};
        const auto projected=投影需求目标实例(需求目标读取上下文{特征服务_,特征概念服务_},raw.结构,&protect,false,源 ? &p : nullptr);
        auto d=解码需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},源 ? projected : raw.结构);
        要求需求物理(d.来源类型==新需求来源类型::行动请求&&d.行动请求来源&&d.完整目标);
        if(d.行动请求来源!=std::optional{s}||d.执行域!=新需求执行域::自我执行
            ||d.需求主体存在节点!=s.受请求者节点||d.父需求节点!=服务要求结算需求_)
            return {S::同来源目标冲突,{},{}};
        const auto list=核验需求列表物理(需求目标读取上下文{特征服务_,特征概念服务_},投影完整需求(d));
        (void)capture(list);(void)capture(*d.父需求节点);(void)capture(需求树根节点);
        const auto father=读取需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},*d.父需求节点);
        const auto service=读取需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},服务根需求节点);
        (void)capture(服务根需求节点);
        要求需求物理(!father.根角色&&father.父需求节点==服务根需求节点&&father.完整目标
            &&father.执行域==新需求执行域::自我执行&&father.需求主体存在节点==s.受请求者节点
            &&service.根角色==新需求根角色::服务&&service.需求主体存在节点==s.受请求者节点);
        result=std::move(d);
    }
    if(!需求内容保护未变(protect)||!核同提议源(源))return {S::前提已变化,{},{}};
    return {result?S::已找到:S::需求不存在,std::move(result),std::move(protect)};
}

新接收认知需求读取结果 新_需求类::查询行动请求自我需求(const 新行动请求承接来源& s) const noexcept {
    return 查询行动请求自我需求内部(s,nullptr);
}
新接收认知需求读取结果 新_需求类::查询行动请求自我需求内部(
    const 新行动请求承接来源& s,提议源收集批* 源) const noexcept {
    using S=新需求操作状态;using R=新行动请求来源读取状态;
    try {
        const auto source=读取行动请求承接来源保护(s);
        switch(source.状态) {
        case R::输入不适用:return {S::认知来源不合法,{},{}};
        case R::前提已变化:return {S::前提已变化,{},{}};
        case R::依赖未就绪:return {S::尚未初始化,{},{}};
        case R::资源失败:return {S::资源失败,{},{}};
        default:要求需求物理(source.状态==R::已读取&&source.信息);
        }
        std::lock_guard lock(新需求互斥);
        auto found=查询行动请求自我需求已加锁(s,source.完整保护,源);
        if(found.状态==S::已找到&&found.信息->完整目标!=std::optional{source.信息->目标})
            return {S::同来源目标冲突,{},{}};
        return found;
    }catch(const 新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::目标内容依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{}};}
    catch(const 需求物理读取失败& e){if(e.原因==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        if(e.原因==基础结构操作状态::节点不存在)return {S::前提已变化,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"查询行动请求自我需求",L"正式需求结构损坏");}
    catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"查询行动请求自我需求",L"同源查询工程故障");}
}

新行动请求采用结果 新_需求类::建立或取得行动请求需求已核验(
    const 新行动请求承接来源& s,稳定编码 parent,
    const std::vector<基础联合节点快照>& 发生采用保护) noexcept {
    using S=新行动请求采用状态;using R=新行动请求来源读取状态;
    try {
        const auto source=读取行动请求承接来源保护(s);
        switch(source.状态) {
        case R::输入不适用:return {S::来源不适用,{},{}};
        case R::前提已变化:return {S::前提已变化,{},{}};
        case R::依赖未就绪:return {S::依赖未就绪,{},{}};
        case R::资源失败:return {S::资源失败,{},{}};
        default:要求需求物理(source.状态==R::已读取&&source.信息&&!source.完整保护.empty());
        }
        std::optional<关联检查离域通知> notify;
        std::unique_lock lock(新需求互斥);
        if(!结构仍存在()||!有效(服务要求结算需求_))return {S::依赖未就绪,{},{}};
        if(parent!=服务要求结算需求_)return {S::父域不符,{},{}};
        const auto ctx=需求目标读取上下文{特征服务_,特征概念服务_};
        const auto father=读取需求治理物理(ctx,parent);
        const auto service=读取需求治理物理(ctx,服务根需求节点);
        if(father.父需求节点!=服务根需求节点||father.根角色||!father.完整目标
            ||father.执行域!=新需求执行域::自我执行||father.需求主体存在节点!=s.受请求者节点
            ||service.根角色!=新需求根角色::服务||service.需求主体存在节点!=s.受请求者节点)
            return {S::父域不符,{},{}};
        const auto found=查询行动请求自我需求已加锁(s,source.完整保护);
        if(found.状态==新需求操作状态::前提已变化)return {S::前提已变化,{},{}};
        if(found.状态==新需求操作状态::同来源目标冲突)return {S::同源冲突,{},{}};
        基础节点组追加请求 publish;publish.预期联合节点组=found.完整保护;
        const auto capture=[&](稳定编码 id) {
            const auto r=全局基础数据集.查询节点组完整结构({id});
            if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1);
            if(!r.节点组.front().快照||!并需求保护(publish.预期联合节点组,{*r.节点组.front().快照}))
                throw 新需求目标定义核验状态::前提已变化;
            if(读取唯一节点字段(id,节点类型字段)==需求节点类型)
                (void)投影需求目标实例(ctx,r.节点组.front().快照->结构,&publish.预期联合节点组);
        };
        const auto finish=[&](稳定编码 id,S status)->新行动请求采用结果 {
            const auto complete=确保目标特征实例承载内部(id);
            if(complete==新需求操作状态::资源失败)return {S::资源失败,id,{}};
            if(complete==新需求操作状态::前提已变化)return {S::前提已变化,id,{}};
            if(complete==新需求操作状态::目标内容依赖未就绪)return {S::依赖未就绪,id,{}};
            要求需求物理(complete==新需求操作状态::已修改||complete==新需求操作状态::无变化);
            // 五F补齐会改变来源读集中的FT引用闭包；成功仅在新读回后给出。
            const auto read=查询行动请求自我需求已加锁(s,{});
            if(read.状态==新需求操作状态::前提已变化)return {S::前提已变化,id,{}};
            要求需求物理(read.状态==新需求操作状态::已找到&&read.信息&&read.信息->节点==id
                &&read.信息->完整目标==std::optional{source.信息->目标});
            const auto list=核验需求列表物理(ctx,投影完整需求(*read.信息));
            lock.unlock();
            const auto fresh=查询行动请求自我需求(s);
            if(fresh.状态==新需求操作状态::资源失败)return {S::资源失败,id,list};
            if(fresh.状态==新需求操作状态::前提已变化)return {S::前提已变化,id,list};
            if(fresh.状态==新需求操作状态::尚未初始化)return {S::依赖未就绪,id,list};
            要求需求物理(fresh.状态==新需求操作状态::已找到&&fresh.信息&&fresh.信息->节点==id
                &&fresh.信息->完整目标==std::optional{source.信息->目标});
            return {status,id,list};
        };
        if(found.状态==新需求操作状态::已找到) {
            要求需求物理(found.信息.has_value());
            if(found.信息->完整目标!=std::optional{source.信息->目标})return {S::同源冲突,{},{}};
            return finish(found.信息->节点,S::已复用);
        }
        要求需求物理(found.状态==新需求操作状态::需求不存在);
        capture(parent);capture(需求树根节点);capture(服务根需求节点);
        std::vector<新需求治理信息> children;
        std::size_t count=1;
        for(const auto& edge:查询子需求关系(parent)) {
            auto child=读取需求治理物理(ctx,edge.目标节点);
            要求需求物理(child.父需求节点==parent&&!child.根角色&&child.完整目标);
            if(child.活动状态!=新需求活动状态::失活)++count;
            children.push_back(std::move(child));
        }
        std::sort(children.begin(),children.end(),[](const auto& a,const auto& b){return a.节点<b.节点;});
        const auto share=father.权重/static_cast<std::int64_t>(count);
        auto remainder=father.权重%static_cast<std::int64_t>(count);
        std::vector<需求权重修改项> changes;std::set<稳定编码> seen{parent};
        for(const auto& child:children) {
            要求需求物理(seen.insert(child.节点).second);
            const auto weight=child.活动状态==新需求活动状态::失活 ? 0 : share+(remainder>0 ? (--remainder,1) : 0);
            要求需求物理(追加需求权重修改(child.节点,weight,changes)
                &&构建子树权重修改(ctx,child.节点,weight,{},seen,changes));
        }
        for(const auto id:seen)capture(id);
        for(const auto& change:changes)publish.替换字段组.push_back({change.字段关系,基础值{change.新权重}});
        const auto& goal=source.信息->目标;
        const auto list=按完整目标查询(goal.目标存在节点,goal.目标);
        if(list.状态==新需求操作状态::资源失败)return {S::资源失败,{},{}};
        要求需求物理(list.状态==新需求操作状态::已找到||list.状态==新需求操作状态::需求不存在);
        const auto addGoal=[&](std::vector<基础组内初始字段>& fields) {
            fields.push_back({目标存在字段,goal.目标存在节点});fields.push_back({目标特征类型字段,goal.目标.目标特征类型概念节点});
            fields.push_back({目标形式字段,基础值{static_cast<std::int64_t>(goal.目标.目标形式)}});
            if(goal.目标.目标值域概念节点)fields.push_back({目标值域字段,*goal.目标.目标值域概念节点});
            if(goal.目标.目标比较关系概念节点)fields.push_back({目标比较关系字段,*goal.目标.目标比较关系概念节点});
            if(goal.目标.目标变化方向)fields.push_back({目标变化方向字段,基础值{static_cast<std::int64_t>(*goal.目标.目标变化方向)}});
            fields.push_back({目标取值位置字段,基础值{static_cast<std::int64_t>(goal.目标.取值位置)}});
        };
        基础组内新节点 demand;
        demand.字段组={{节点类型字段,需求节点类型},{需求主体字段,s.受请求者节点},
            {需求执行域字段,基础值{static_cast<std::int64_t>(新需求执行域::自我执行)}},
            {来源类型字段,基础值{static_cast<std::int64_t>(新需求来源类型::行动请求)}},
            {活动状态字段,基础值{static_cast<std::int64_t>(新需求活动状态::活动)}},{需求权重字段,基础值{share}},
            {行动请求消息字段,s.需求来源.键.接收消息节点},{行动请求含义字段,s.需求来源.采用含义节点},
            {行动请求原需求字段,s.被认知需求节点},{行动请求人类字段,s.来源人类节点},{行动请求受话者字段,s.受请求者节点},
            {行动请求范围字段,基础值{std::vector<std::uint64_t>{s.需求来源.键.原文起点,s.需求来源.键.原文终点}}},
            {行动请求路径字段,基础值{s.需求来源.键.根出现路径}}};
        if (s.本次发生状态) {
            if (发生采用保护.empty()) return {S::来源不适用,{},{}};
            if (!并需求保护(publish.预期联合节点组, 发生采用保护)) return {S::前提已变化,{},{}};
            demand.字段组.push_back({行动请求发生状态字段, *s.本次发生状态});
        }
        addGoal(demand.字段组);publish.新节点组.push_back(std::move(demand));
        publish.追加外部关系组.push_back({parent,基础组内节点引用{0},基础外部关系类型::父子,需求父子关系角色});
        if(list.需求列表项节点) {
            capture(*list.需求列表项节点);
            const auto members=读取多节点字段(*list.需求列表项节点,列表成员字段);
            for(const auto id:members)capture(id);
            publish.追加字段组.push_back({*list.需求列表项节点,列表成员字段,基础组内节点引用{0}});
        } else {
            基础组内新节点 item;item.字段组.push_back({节点类型字段,需求列表项节点类型});addGoal(item.字段组);
            item.字段组.push_back({列表成员字段,基础组内节点引用{0}});publish.新节点组.push_back(std::move(item));
            publish.追加字段组.push_back({需求树根节点,需求列表项字段,基础组内节点引用{1}});
        }
        if(!需求内容保护未变(publish.预期联合节点组))return {S::前提已变化,{},{}};
        for(const auto& n:publish.预期联合节点组)publish.预期既有节点组.push_back(n.结构);
        const auto commit=全局基础数据集.原子追加节点组(publish);
        if(commit.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{},{}};
        if(commit.状态==基础节点组追加状态::资源失败)return {S::资源失败,{},{}};
        要求需求物理(commit.状态==基础节点组追加状态::已完成&&commit.新节点组.size()==publish.新节点组.size());
        notify.emplace(关联检查通知_);
        return finish(commit.新节点组.front(),S::已建立);
    }catch(const 新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{}};}
    catch(const 需求物理读取失败& e){if(e.原因==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        if(e.原因==基础结构操作状态::节点不存在)return {S::前提已变化,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"采用行动请求需求",L"需求组合发布结构损坏");}
    catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"采用行动请求需求",L"需求组合发布工程故障，保留已发布前缀");}
}

新外部服务需求采用结果 新_需求类::建立或取得外部服务需求已核验(
    const 新完整服务需求材料包& 信息包,
    std::optional<稳定编码> 取得执行节点,
    const 新外部服务需求采用结果* 已知前缀) noexcept {
    using S = 新外部服务需求采用状态;
    新外部服务需求采用结果 前缀;
    if(已知前缀) {
        前缀.需求节点=已知前缀->需求节点;
        前缀.需求列表项节点=已知前缀->需求列表项节点;
    }
    const auto 返回=[&](S s) { 前缀.状态=s;return 前缀; };
    try {
        std::lock_guard 锁(新需求互斥);
        要求需求物理(!前缀.需求列表项节点||前缀.需求节点);
        if (!有效(信息包.要求节点) || !有效(信息包.理解节点) || !有效(信息包.确认节点))
            return 返回(S::来源不符);
        要求需求物理(结构仍存在() && 部分服务要求读取接口_ && 服务要求确认读取接口_
            && 有效(服务要求结算需求_) && 有效(服务要求结算任务_));
        if (取得执行节点) (void)读取需求物理节点(*取得执行节点);
        if(前缀.需求节点) {
            const auto 已知=读取需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},*前缀.需求节点);
            要求需求物理(已知.完整目标&&已知.外部要求节点==信息包.要求节点
                &&已知.父需求节点==服务要求结算需求_&&已知.来源类型==新需求来源类型::外部服务要求
                &&!已知.来源承接节点&&已知.服务要求确认组==std::vector<稳定编码>{信息包.确认节点});
            const auto 列表=核验需求列表物理(需求目标读取上下文{特征服务_,特征概念服务_},投影完整需求(已知));
            要求需求物理(!前缀.需求列表项节点||前缀.需求列表项节点==列表);
            前缀.需求列表项节点=列表;
        }
        {
            const auto 读取 = 部分服务要求读取接口_->读取部分服务要求(信息包.要求节点);
            if (读取.状态 == 新部分服务要求读取状态::材料不存在) {
                要求需求物理(!前缀.需求节点);
                return 返回(S::要求不存在);
            }
            要求需求物理(读取.状态 == 新部分服务要求读取状态::已读取 && 读取.材料
                && 读取.材料->要求节点 == 信息包.要求节点 && !读取.发布预期节点组.empty());
            const auto& 材料 = *读取.材料;
            if (!查询服务要求缺项(材料).empty() || 材料.理解节点 != 信息包.理解节点
                || 材料.确认节点 != 信息包.确认节点)
                return 返回(S::材料待完善);
            const auto 确认 = 服务要求确认读取接口_->复核服务要求确认语义(信息包.确认节点);
            if (确认.状态 == 新服务要求确认状态::需重新确认)
                return 返回(S::需重新确认);
            if (确认.状态 == 新服务要求确认状态::资源失败)return 返回(S::资源失败);
            要求需求物理(确认.状态 == 新服务要求确认状态::当前有效 && 确认.确认);
            const auto& 确认材料 = *确认.确认;
            const auto& 目标材料 = 材料.已知目标;
            if (确认材料.来源要求节点 != 信息包.要求节点
                || 确认材料.理解节点 != 信息包.理解节点
                || 确认材料.确认节点 != 信息包.确认节点
                || 确认材料.来源人类节点 != 材料.来源人类节点
                || 确认材料.目标存在节点 != 材料.来源人类节点
                || 目标材料.目标存在节点 != 确认材料.目标存在节点
                || 目标材料.目标特征类型概念节点 != 确认材料.目标.目标特征类型概念节点
                || 目标材料.目标形式 != 确认材料.目标.目标形式
                || 目标材料.目标值域概念节点 != 确认材料.目标.目标值域概念节点
                || 目标材料.目标比较关系概念节点 != 确认材料.目标.目标比较关系概念节点
                || 目标材料.目标变化方向 != 确认材料.目标.目标变化方向)
                return 返回(S::来源不符);
            const auto 父 = 读取需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 服务要求结算需求_);
            要求需求物理(父.父需求节点 == 服务根需求节点 && 父.完整目标);
            const auto 来源 = 全局基础数据集.查询字段引用节点结构(信息包.要求节点, 外部服务要求字段);
            if(来源.状态!=基础结构操作状态::已完成)throw 需求物理读取失败{来源.状态};
            要求需求物理(来源.来源节点组.size() == 来源.引用字段组.size() && 来源.来源节点组.size() <= 1);
            const auto 复核已发布 = [&](稳定编码 需求, S 成功状态) {
                要求需求物理(!前缀.需求节点||前缀.需求节点==需求);
                前缀.需求节点=需求;
                if(目标特征实例承载已启用_) {
                    const auto s=确保目标特征实例承载可抛内部(需求);
                    if(s==新需求操作状态::前提已变化)return 返回(S::前提已变化);
                    if(s==新需求操作状态::资源失败)return 返回(S::资源失败);
                    if(s==新需求操作状态::目标内容依赖未就绪)return 返回(S::依赖未就绪);
                    要求需求物理(s==新需求操作状态::已修改||s==新需求操作状态::无变化);
                }
                const auto 已有 = 读取需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 需求);
                要求需求物理(已有.完整目标 && 已有.外部要求节点 == 信息包.要求节点
                    && 已有.父需求节点 == 服务要求结算需求_
                    && 已有.来源类型 == 新需求来源类型::外部服务要求
                    && !已有.来源承接节点
                    && 已有.完整目标->目标存在节点 == 确认材料.目标存在节点
                    && 已有.完整目标->目标 == 确认材料.目标
                    && 已有.服务要求确认组 == std::vector<稳定编码>{信息包.确认节点});
                if (成功状态 == S::已建立)
                    要求需求物理(已有.服务需求取得执行节点 == 取得执行节点);
                const auto 列表节点 = 核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 投影完整需求(已有));
                要求需求物理(!前缀.需求列表项节点||前缀.需求列表项节点==列表节点);
                前缀.需求列表项节点=列表节点;
                const auto 采用 = 查询服务要求采用关系可抛内部(信息包.确认节点);
                if(采用.状态==新服务要求采用关系状态::资源失败)return 返回(S::资源失败);
                要求需求物理(采用.状态 == 新服务要求采用关系状态::已读取
                    && 采用.需求节点组 == std::vector<稳定编码>{需求});
                if(取得执行节点) {
                    const auto 同次=查询服务需求取得来源可抛内部(*取得执行节点);
                    if(同次.状态==新服务要求采用关系状态::资源失败)return 返回(S::资源失败);
                    要求需求物理(同次.状态==新服务要求采用关系状态::已读取
                        &&(同次.需求节点组.empty()||同次.需求节点组==std::vector<稳定编码>{需求}));
                }
                const auto 守卫 = 复核需求服务要求语义(需求);
                if (守卫.状态 == 新服务要求执行守卫状态::需重新确认)
                    return 返回(S::需重新确认);
                if(守卫.状态==新服务要求执行守卫状态::前提已变化)return 返回(S::前提已变化);
                if(守卫.状态==新服务要求执行守卫状态::资源失败)return 返回(S::资源失败);
                要求需求物理(守卫.状态 == 新服务要求执行守卫状态::当前有效);
                return 返回(成功状态);
            };
            if (!来源.来源节点组.empty())
                return 复核已发布(来源.来源节点组.front().节点.编码, S::已复用);
            要求需求物理(!前缀.需求节点); // 已知D只能续核同一R，绝不重建。
            const auto 采用 = 查询服务要求采用关系可抛内部(信息包.确认节点);
            if(采用.状态==新服务要求采用关系状态::资源失败)return 返回(S::资源失败);
            要求需求物理(采用.状态 == 新服务要求采用关系状态::已读取 && 采用.需求节点组.empty());

            基础节点组追加请求 发布;
            发布.预期联合节点组 = 读取.发布预期节点组;
            bool 预期已漂移 = false;
            const auto 加预期 = [&](稳定编码 节点) {
                const auto 查询 = 全局基础数据集.查询节点组完整结构({节点});
                if(查询.状态!=基础结构操作状态::已完成)throw 需求物理读取失败{查询.状态};
                要求需求物理(查询.节点组.size() == 1 && 查询.节点组.front().快照);
                const auto& 快照 = *查询.节点组.front().快照;
                const auto 位置 = std::find_if(发布.预期联合节点组.begin(), 发布.预期联合节点组.end(),
                    [&](const auto& 项) { return 项.结构.节点.编码 == 节点; });
                if (位置 == 发布.预期联合节点组.end()) 发布.预期联合节点组.push_back(快照);
                else if (位置->结构.字段组 != 快照.结构.字段组
                    || 位置->入向字段组 != 快照.入向字段组 || 位置->入向外部关系组 != 快照.入向外部关系组
                    || 位置->出向外部关系组 != 快照.出向外部关系组) 预期已漂移 = true;
            };
            加预期(服务要求结算需求_);
            加预期(需求树根节点);
            if (取得执行节点) 加预期(*取得执行节点);
            const auto 子组 = 查询子需求关系(服务要求结算需求_);
            std::vector<新需求治理信息> 子需求;
            std::size_t 活动数 = 1;
            for (const auto& 子边 : 子组) {
                auto 子 = 读取需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 子边.目标节点);
                要求需求物理(子.父需求节点 == 服务要求结算需求_ && !子.根角色 && 子.完整目标);
                if (子.活动状态 != 新需求活动状态::失活) ++活动数;
                子需求.push_back(std::move(子));
            }
            std::sort(子需求.begin(), 子需求.end(), [](const auto& 左, const auto& 右) { return 左.节点 < 右.节点; });
            const auto 份额 = 父.权重 / static_cast<std::int64_t>(活动数);
            auto 余数 = 父.权重 % static_cast<std::int64_t>(活动数);
            std::vector<需求权重修改项> 修改组;
            std::set<稳定编码> 已见{服务要求结算需求_};
            for (const auto& 子 : 子需求) {
                要求需求物理(已见.insert(子.节点).second);
                const auto 权重 = 子.活动状态 == 新需求活动状态::失活 ? 0 : 份额 + (余数 > 0 ? (--余数, 1) : 0);
                要求需求物理(追加需求权重修改(子.节点, 权重, 修改组)
                    && 构建子树权重修改(需求目标读取上下文{特征服务_, 特征概念服务_}, 子.节点, 权重, {}, 已见, 修改组));
            }
            for (const auto 节点 : 已见) 加预期(节点);
            for (const auto& 修改 : 修改组)
                发布.替换字段组.push_back({修改.字段关系, 基础值{修改.新权重}});
            const auto 列表 = 按完整目标查询可抛内部(确认材料.目标存在节点, 确认材料.目标);
            if(列表.状态==新需求操作状态::资源失败)return 返回(S::资源失败);
            要求需求物理(列表.状态 == 新需求操作状态::已找到 || 列表.状态 == 新需求操作状态::需求不存在);
            const auto 加目标 = [&](std::vector<基础组内初始字段>& 字段组) {
                字段组.push_back({目标存在字段, 确认材料.目标存在节点});
                字段组.push_back({目标特征类型字段, 确认材料.目标.目标特征类型概念节点});
                字段组.push_back({目标形式字段, 基础值{static_cast<std::int64_t>(确认材料.目标.目标形式)}});
                if (确认材料.目标.目标值域概念节点)
                    字段组.push_back({目标值域字段, *确认材料.目标.目标值域概念节点});
                if (确认材料.目标.目标比较关系概念节点)
                    字段组.push_back({目标比较关系字段, *确认材料.目标.目标比较关系概念节点});
                if (确认材料.目标.目标变化方向)
                    字段组.push_back({目标变化方向字段, 基础值{static_cast<std::int64_t>(*确认材料.目标.目标变化方向)}});
                字段组.push_back({目标取值位置字段, 基础值{static_cast<std::int64_t>(确认材料.目标.取值位置)}});
            };
            基础组内新节点 需求;
            需求.字段组 = {{节点类型字段, 需求节点类型},
                {需求主体字段, 父.需求主体存在节点},
                {需求执行域字段, 基础值{static_cast<std::int64_t>(新需求执行域::自我执行)}},
                {来源类型字段, 基础值{static_cast<std::int64_t>(新需求来源类型::外部服务要求)}},
                {外部服务要求字段, 信息包.要求节点}, {服务要求确认字段, 信息包.确认节点},
                {活动状态字段, 基础值{static_cast<std::int64_t>(新需求活动状态::活动)}},
                {需求权重字段, 基础值{份额}}};
            加目标(需求.字段组);
            if (取得执行节点) 需求.字段组.push_back({服务需求取得执行字段, *取得执行节点});
            发布.新节点组.push_back(std::move(需求));
            发布.追加外部关系组.push_back({服务要求结算需求_, 基础组内节点引用{0},
                基础外部关系类型::父子, 需求父子关系角色});
            if (列表.需求列表项节点) {
                加预期(*列表.需求列表项节点);
                发布.追加字段组.push_back({*列表.需求列表项节点, 列表成员字段, 基础组内节点引用{0}});
            } else {
                基础组内新节点 新列表;
                新列表.字段组.push_back({节点类型字段, 需求列表项节点类型});
                加目标(新列表.字段组);
                新列表.字段组.push_back({列表成员字段, 基础组内节点引用{0}});
                发布.新节点组.push_back(std::move(新列表));
                发布.追加字段组.push_back({需求树根节点, 需求列表项字段, 基础组内节点引用{1}});
            }
            if (预期已漂移) return 返回(S::前提已变化);
            for (const auto& 快照 : 发布.预期联合节点组) 发布.预期既有节点组.push_back(快照.结构);
            const auto 写入 = 全局基础数据集.原子追加节点组(发布);
            if (写入.状态 == 基础节点组追加状态::预期不符) return 返回(S::前提已变化);
            if (写入.状态 == 基础节点组追加状态::资源失败) return 返回(S::资源失败);
            要求需求物理(写入.状态 == 基础节点组追加状态::已完成
                && 写入.新节点组.size() == 发布.新节点组.size());
            前缀.需求节点=写入.新节点组.front();
            if(列表.需求列表项节点)前缀.需求列表项节点=列表.需求列表项节点;
            else 前缀.需求列表项节点=写入.新节点组[1];
            const 关联检查离域通知 通知{关联检查通知_};
            return 复核已发布(写入.新节点组.front(), S::已建立);
        }
    } catch (const 需求物理读取失败& e) {
        if(e.原因==基础结构操作状态::资源失败)return 返回(S::资源失败);
        if(e.原因==基础结构操作状态::节点不存在)return 返回(S::前提已变化);
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"采用完整外部服务需求",L"正式物理结构故障；保留已成立前缀。");
    } catch (const std::bad_alloc&) { return 返回(S::资源失败); }
    catch (const std::length_error&) { return 返回(S::资源失败); }
    catch (新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::前提已变化)return 返回(S::前提已变化);
        if(s==新需求目标定义核验状态::依赖未就绪)return 返回(S::依赖未就绪);
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"采用完整外部服务需求",L"未知目标核验异常。");
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采用完整外部服务需求", L"完整材料核验或需求原子发布故障");
    }
}

std::vector<新服务要求缺项> 查询服务要求缺项(const 新部分服务要求材料& r) {
    std::vector<新服务要求缺项> v;
    const auto& g = r.已知目标;
    if (!g.目标存在节点) v.push_back(新服务要求缺项::目标存在);
    if (!g.目标特征类型概念节点) v.push_back(新服务要求缺项::目标特征类型);
    if (!g.目标形式) v.push_back(新服务要求缺项::目标形式);
    if (g.目标形式 == 新需求目标形式::值) {
        if (!g.目标值域概念节点) v.push_back(新服务要求缺项::目标值域);
        if (!g.目标比较关系概念节点) v.push_back(新服务要求缺项::目标比较关系);
    } else if (g.目标形式 == 新需求目标形式::变化方向 && !g.目标变化方向)
        v.push_back(新服务要求缺项::目标变化方向);
    if (!r.确认节点) v.push_back(新服务要求缺项::明确确认);
    return v;
}

void 新_需求类::装配部分服务要求读取接口(const 新部分服务要求读取接口* 接口) noexcept {
    std::lock_guard 锁(新需求互斥);
    部分服务要求读取接口_ = 接口;
}

struct 新_需求类::来源候选枚举保护批 final {
    std::vector<基础联合节点快照> 完整保护;
    std::set<稳定编码> 已捕获原始闭包节点组;
    std::set<稳定编码> 已采集本域节点组;
    // 私有单D治理口已定点预采解码依赖，不再为它展开枚举闭包。
    bool 仅当前需求 = false;
};

std::optional<新需求治理信息> 新_需求类::读取需求治理信息(稳定编码 节点) const noexcept {
    for (;;) {
    try { return 读取需求治理信息可抛内部(节点); }
    catch (const std::bad_alloc&) { return std::nullopt; }
    catch (const std::length_error&) { return std::nullopt; }
    catch (const 需求物理读取失败& e) {
        // 旧/不可恢复物理布局：受阻返回空，不工程终止、不删改持久化。
        if (e.原因 != 基础结构操作状态::资源失败) {
            try {
                std::wostringstream 文;
                文 << L"需求治理物理读受阻；D=" << 节点.值
                    << L"；physical=" << static_cast<int>(e.原因)
                    << L"；physicalLine=" << e.诊断行;
                // 热路径只记 D/physical，避免控制采集全量扫时二次查询完整结构拖长共享锁占用。
                (void)记录运行日志(L"需求治理", L"读取需求治理信息", 文.str());
            } catch (...) {}
        }
        return std::nullopt;
    }
    catch (新需求目标定义核验状态 状态) {
        if (状态 != 新需求目标定义核验状态::前提已变化) return std::nullopt;
    }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求治理信息", L"正式需求或服务要求结构读取故障");
    }
    std::this_thread::yield();
    }
}

std::optional<新需求治理信息> 新_需求类::读取需求治理信息可抛内部(
    稳定编码 节点,来源候选枚举保护批* 保护,const 基础只读预期* 提议源,
    std::vector<基础联合节点快照>* 提议依赖) const {
    {
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化() || !有效(节点)) return std::nullopt;
        if(保护&&!保护->仅当前需求)追加来源候选枚举本域保护(节点,*保护);
        const auto q = 全局基础数据集.查询完整节点结构(节点);
        if (q.状态 == 基础结构操作状态::节点不存在) {
            if (保护) throw 新需求目标定义核验状态::前提已变化;
            return std::nullopt;
        }
        if(q.状态 != 基础结构操作状态::已完成) throw 需求物理读取失败{q.状态};
        要求需求物理(q.结构.has_value());
        if (保护) {
            const auto 已采 = std::find_if(保护->完整保护.begin(), 保护->完整保护.end(),
                [&](const auto& p) { return p.结构.节点.编码 == 节点; });
            要求需求物理(已采 != 保护->完整保护.end());
            if (q.结构->节点 != 已采->结构.节点 || q.结构->字段组 != 已采->结构.字段组)
                throw 新需求目标定义核验状态::前提已变化;
            const auto 类型 = 需求物理游标{*q.结构, {}}.引用(节点类型字段, false);
            if (!类型 || *类型 != 需求节点类型) return std::nullopt;
        } else if (!是需求类型节点(节点)) return std::nullopt;
        auto d = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, *q.结构,false,
            保护 ? &保护->完整保护 : 提议依赖,保护 != nullptr,提议源);
        // 根角色、正式双根身份及无父约束已由治理解码核定。同轮补核树根类型。
        if (d.根角色) 要求需求物理(读取唯一节点字段(需求树根节点,节点类型字段) == 需求树根节点类型);
        const auto 核存在=[&](稳定编码 E) {
            if(!保护){要求需求物理(存在服务_.是存在节点(E));return;}
            const auto r=存在服务_.读取存在身份保护(E);
            if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(r.前提已变化||r.状态==基础结构操作状态::节点不存在)
                throw 新需求目标定义核验状态::前提已变化;
            要求需求物理(r.状态==基础结构操作状态::已完成&&r.信息&&r.信息->存在节点==E
                &&!r.预期节点组.empty());
            if(!并需求保护(保护->完整保护,r.预期节点组))throw 新需求目标定义核验状态::前提已变化;
        };
        核存在(d.需求主体存在节点);
        if (d.执行域 == 新需求执行域::被认知) {
            要求需求物理(d.已知目标&&d.信息完善阶段);
            // 治理读取保留目标引用；目标是否可消费由实际求值/投影入口分派。
            const auto 登记 = 全局基础数据集.查询目标字段(节点, 被认知需求登记字段);
            要求需求物理(登记.size() == 1 && 登记.front().所属节点 == 需求树根节点
                && 全局基础数据集.查询目标字段(节点, 列表成员字段).empty());
        } else {
            要求需求物理(读取唯一节点字段(安全根需求节点, 目标存在字段) == d.需求主体存在节点
                && 读取唯一节点字段(服务根需求节点, 目标存在字段) == d.需求主体存在节点
                && 全局基础数据集.查询目标字段(节点, 被认知需求登记字段).empty());
        }
        if (d.外部要求节点) {
            if(保护&&!部分服务要求读取接口_)throw 新需求目标定义核验状态::依赖未就绪;
            要求需求物理(部分服务要求读取接口_ != nullptr);
            const auto r = 部分服务要求读取接口_->读取部分服务要求(*d.外部要求节点);
            要求需求物理(r.状态 == 新部分服务要求读取状态::已读取 && r.材料
                && r.材料->要求节点 == d.外部要求节点 && 有效(r.材料->来源人类节点));
            if(保护||提议依赖) {
                要求需求物理(!r.发布预期节点组.empty());
                if(!并需求保护(保护 ? 保护->完整保护 : *提议依赖,r.发布预期节点组))
                    throw 新需求目标定义核验状态::前提已变化;
            }
            d.外部要求材料 = r.材料;
            if (d.完整目标) {
                const auto& g = r.材料->已知目标;
                const auto& t = d.完整目标->目标;
                要求需求物理(g.目标存在节点 == d.完整目标->目标存在节点
                    && g.目标特征类型概念节点 == t.目标特征类型概念节点
                    && g.目标形式 == t.目标形式 && g.目标值域概念节点 == t.目标值域概念节点
                    && g.目标比较关系概念节点 == t.目标比较关系概念节点 && g.目标变化方向 == t.目标变化方向
                    && r.材料->确认节点 && d.服务要求确认组 == std::vector<稳定编码>{*r.材料->确认节点});
            }
        }
        return d;
    }
}

std::optional<新需求治理信息> 新_需求类::读取当前需求治理信息(稳定编码 节点) const {
    try { return 读取需求治理信息可抛内部(节点); }
    catch(const 需求物理读取失败& e) {
        if(e.原因==基础结构操作状态::资源失败)throw std::bad_alloc{};
        throw;
    }
}

特征概念规则状态 新_需求类::读取补问关系答案保护(
    稳定编码 Q, 稳定编码& 被问需求, 稳定编码& 栏位,
    std::optional<新补问需求答案>& 答案,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using R = 特征概念规则状态;
    using B = 基础结构操作状态;
    using N = 新需求目标定义核验状态;
    被问需求 = {}; 栏位 = {}; 答案.reset();
    if (!有效(Q)) return R::入口拒绝;
    try {
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化()) return R::读取接口未装配;
        const auto 读 = [&](稳定编码 id) {
            auto r = 读取需求节点引用身份(id);
            if (r.状态 != R::已完成) throw r.状态;
            if (!r.身份 || r.身份保护.empty() || !并需求保护(保护,r.身份保护))
                throw R::前提已变化;
            const auto p = std::ranges::find_if(r.身份保护,[&](const auto& s) {
                return s.结构.节点.编码 == id;
            });
            if (p == r.身份保护.end()) throw R::内部不一致;
            return 解码需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},p->结构,false,&保护);
        };
        const auto 补问 = 读(Q);
        if (!是补问需求形状(补问)) return R::材料类型不相容;
        const auto& 定位 = *补问.完整目标->目标.引用内容定位;
        if (!有效(定位.引用需求节点) || !有效(定位.正式内容路径.front()))
            return R::内部不一致;
        const auto 目标 = 读(定位.引用需求节点);
        if (目标.执行域 != 新需求执行域::被认知) return R::材料类型不相容;
        if (!需求内容保护未变(保护)) return R::前提已变化;
        被问需求 = 定位.引用需求节点;
        栏位 = 定位.正式内容路径.front();
        答案 = 补问.补问答案;
        return R::已完成;
    } catch (R 状态) { return 状态; }
      catch (N 状态) {
        if (状态 == N::依赖未就绪) return R::读取接口未装配;
        if (状态 == N::资源失败) return R::资源失败;
        if (状态 == N::前提已变化) return R::前提已变化;
        return R::内部不一致;
      } catch (const 需求物理读取失败& 错误) {
        if (错误.原因 == B::资源失败) return R::资源失败;
        if (错误.原因 == B::节点不存在) return R::前提已变化;
        return R::内部不一致;
      } catch (const std::bad_alloc&) { return R::资源失败; }
        catch (const std::length_error&) { return R::资源失败; }
        catch (...) { return R::内部不一致; }
}

特征概念规则状态 新_需求类::判断词典归类来源记录保护(
    稳定编码 D, 稳定编码 来源记录, bool& 匹配,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using R = 特征概念规则状态;
    using B = 基础结构操作状态;
    匹配 = false;
    if (!有效(D) || !有效(来源记录)) return R::入口拒绝;
    try {
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化()) return R::读取接口未装配;
        const auto 资格 = 读取需求节点引用身份(D);
        if (资格.状态 != R::已完成) return 资格.状态;
        if (!资格.身份 || 资格.身份保护.empty()) return R::内部不一致;
        auto 快照 = 资格.身份保护;
        const auto 读 = [&](稳定编码 n,bool 外部 = false) -> 基础联合节点快照 {
            const auto p = std::ranges::find_if(快照,[&](const auto& s) {return s.结构.节点.编码 == n;});
            if (p != 快照.end()) return *p;
            auto q = 全局基础数据集.查询节点组完整结构({n});
            if (q.状态 == B::资源失败) throw R::资源失败;
            if (q.状态 != B::已完成 || q.节点组.size()!=1 ||
                q.节点组.front().查询节点 != n) throw R::前提已变化;
            if (!q.节点组.front().快照) throw (外部 ? R::值不存在 : R::前提已变化);
            快照.push_back(std::move(*q.节点组.front().快照));
            return 快照.back();
        };
        const auto 持有记录 = [](const 基础联合节点快照& s) {
            std::set<稳定编码> 组;
            for (const auto& f : s.结构.字段组) {
                if (f.字段节点 != 词典归类来源字段) continue;
                const auto* id = std::get_if<稳定编码>(&f.内容);
                if (!id || !有效(*id) || !组.insert(*id).second) throw R::内部不一致;
            }
            return 组;
        };
        const auto 核记录 = [&](稳定编码 n,bool 外部) {
            const auto 快 = 读(n,外部);
            需求物理游标 c{快.结构, {}};
            if (c.引用(节点类型字段,false) != 词典归类来源类型)
                throw (外部 ? R::材料类型不相容 : R::内部不一致);
            const auto 材料 = 读取词典归类来源记录(n);
            std::optional<稳定编码> 归属;
            for (const auto& f : 快.入向字段组) {
                if (f.字段节点 != 词典归类来源字段) continue;
                if (归属) throw R::内部不一致;
                归属 = f.所属节点;
            }
            if (!归属 || !持有记录(读(*归属)).contains(n)) throw R::内部不一致;
            const auto 宿主 = 读取需求节点引用身份(*归属);
            if (宿主.状态 == R::资源失败) throw R::资源失败;
            if (宿主.状态 != R::已完成 || !宿主.身份 || 宿主.身份保护.empty()) throw R::内部不一致;
            if (!并需求保护(快照,宿主.身份保护)) throw R::前提已变化;
            for (const auto id : {材料.材料Q,材料.材料组,材料.行节点,材料.词条W,材料.词条N})
                (void)读(id);
            return *归属;
        };
        const auto 源组 = 持有记录(读(D));
        const auto 候选所属 = 核记录(来源记录,true);
        for (const auto n : 源组)
            if (n != 来源记录 && 核记录(n,false) != D) return R::内部不一致;
        const bool 存在 = 源组.contains(来源记录);
        if (存在 != (候选所属 == D)) return R::内部不一致;
        if (!需求内容保护未变(快照)) return R::前提已变化;
        保护.reserve(保护.size()+快照.size());
        for (auto& s : 快照) 保护.push_back(std::move(s));
        匹配 = 存在;
        return R::已完成;
    } catch (R 状态) { return 状态; }
      catch (const 需求物理读取失败& 错误) {
        if (错误.原因 == B::资源失败) return R::资源失败;
        if (错误.原因 == B::节点不存在) return R::前提已变化;
        return R::内部不一致;
      } catch (const std::bad_alloc&) { return R::资源失败; }
        catch (const std::length_error&) { return R::资源失败; }
        catch (...) { return R::内部不一致; }
}

新词典归类需求来源读取结果 新_需求类::读取词典归类需求来源组(
    稳定编码 D) const noexcept {
    using S = 新需求操作状态;
    try {
        if (!有效(D)) return {S::入口拒绝, {}};
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化()) return {S::尚未初始化, {}};
        const auto 宿主 = 全局基础数据集.查询节点组完整结构({D});
        if (宿主.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        要求需求物理(宿主.状态 == 基础结构操作状态::已完成 && 宿主.节点组.size() == 1);
        if (!宿主.节点组.front().快照) return {S::需求不存在, {}};
        需求物理游标 c{宿主.节点组.front().快照->结构, {}};
        if (c.引用(节点类型字段, false) != 需求节点类型) return {S::入口拒绝, {}};
        新词典归类需求来源读取结果 结果{S::已找到, {}};
        for (const auto 节点 : c.引用组(词典归类来源字段))
            结果.来源组.push_back(读取词典归类来源记录(节点));
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}};
    } catch (const std::length_error&) { return {S::资源失败, {}};
    } catch (const 需求物理读取失败& 异常) {
        if (异常.原因 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (异常.原因 == 基础结构操作状态::节点不存在 && !节点仍存在(D))
            return {S::需求不存在, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取词典归类需求来源",
            L"需求私有来源记录无法解码。");
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取词典归类需求来源",
            L"正式来源读取发生工程异常。");
    }
}

新需求操作状态 新_需求类::记录词典归类需求来源已核验(
    稳定编码 D, const 新词典归类需求来源& 来源, bool* 已关联) noexcept {
    using S = 新需求操作状态;
    if (已关联) *已关联 = false;
    for (;;) {
        try {
            std::lock_guard 锁(新需求互斥);
            if (!结构已初始化()) return S::尚未初始化;
            const auto 需求 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, D);
            if (!需求) return S::需求不存在;
            const auto 目标词条 = 来源.用途 == 新词典归类需求来源用途::词条挂接
                ? 来源.词条W : 来源.词条N;
            if (需求->目标存在节点 != 目标词条) return S::无变化;
            const auto 已有 = 读取词典归类需求来源组(D);
            if (已有.状态 != S::已找到) return 已有.状态;
            if (std::find(已有.来源组.begin(), 已有.来源组.end(), 来源) != 已有.来源组.end()) {
                if (已关联) *已关联 = true;
                return S::无变化;
            }

            基础节点组追加请求 请求;
            const auto 宿主 = 全局基础数据集.查询节点组完整结构({D});
            if (宿主.状态 == 基础结构操作状态::资源失败) return S::资源失败;
            要求需求物理(宿主.状态 == 基础结构操作状态::已完成 && 宿主.节点组.size() == 1);
            if (!宿主.节点组.front().快照) return S::需求不存在;
            请求.预期联合节点组.push_back(*宿主.节点组.front().快照);
            auto 记录 = 构造词典归类来源记录(来源);
            for (const auto& 字段 : 记录.字段组)
                if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
                    请求.只读预期.节点组.push_back({*引用});
            请求.新节点组.push_back(std::move(记录));
            请求.追加字段组.push_back({D, 词典归类来源字段, 基础组内节点引用{0}});
            const auto 发布 = 全局基础数据集.原子追加节点组(请求);
            if (发布.状态 == 基础节点组追加状态::已完成) {
                if (已关联) *已关联 = true;
                return S::已修改;
            }
            if (发布.状态 == 基础节点组追加状态::资源失败) return S::资源失败;
            if (发布.状态 != 基础节点组追加状态::预期不符
                && 发布.状态 != 基础节点组追加状态::节点不存在
                && 发布.状态 != 基础节点组追加状态::引用不存在)
                throw std::logic_error("dictionary demand source publication failed");
            // 来源已退出时本次不再采用；仍在的引用下一轮使用最新宿主重准备。
            for (const auto 节点 : {来源.材料Q, 来源.材料组, 来源.行节点, 来源.词条W, 来源.词条N})
                if (!节点仍存在(节点)) return S::无变化;
        } catch (const std::bad_alloc&) { return S::资源失败;
        } catch (const std::length_error&) { return S::资源失败;
        } catch (const 需求物理读取失败& 异常) {
            if (异常.原因 == 基础结构操作状态::资源失败) return S::资源失败;
            if (异常.原因 == 基础结构操作状态::节点不存在 && !节点仍存在(D)) return S::需求不存在;
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录词典归类需求来源",
                L"需求私有来源结构读取失败。");
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录词典归类需求来源",
                L"来源联合发布发生工程异常，保留已发表事实。");
        }
        std::this_thread::yield();
    }
}

新前置词条归类需求来源读取结果 新_需求类::读取前置词条归类需求来源组(
    稳定编码 D) const noexcept {
    using S = 新需求操作状态;
    try {
        if (!有效(D)) return {S::入口拒绝, {}};
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化()) return {S::尚未初始化, {}};
        const auto 宿主 = 全局基础数据集.查询节点组完整结构({D});
        if (宿主.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        要求需求物理(宿主.状态 == 基础结构操作状态::已完成 && 宿主.节点组.size() == 1);
        if (!宿主.节点组.front().快照) return {S::需求不存在, {}};
        需求物理游标 c{宿主.节点组.front().快照->结构, {}};
        if (c.引用(节点类型字段, false) != 需求节点类型) return {S::入口拒绝, {}};
        新前置词条归类需求来源读取结果 结果{S::已找到, {}};
        for (const auto 节点 : c.引用组(前置归类来源字段))
            结果.来源组.push_back(读取前置归类来源记录(节点));
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}};
    } catch (const std::length_error&) { return {S::资源失败, {}};
    } catch (const 需求物理读取失败& 异常) {
        if (异常.原因 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (异常.原因 == 基础结构操作状态::节点不存在 && !节点仍存在(D))
            return {S::需求不存在, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取前置词条归类需求来源",
            L"需求私有来源记录无法解码。");
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取前置词条归类需求来源",
            L"正式来源读取发生工程异常。");
    }
}

新需求操作状态 新_需求类::记录前置词条归类需求来源已核验(
    稳定编码 D, const 新前置词条归类需求来源& 来源, bool* 已关联) noexcept {
    using S = 新需求操作状态;
    if (已关联) *已关联 = false;
    if (!前置归类来源形状合法(来源)) return S::入口拒绝;
    for (;;) {
        try {
            std::lock_guard 锁(新需求互斥);
            if (!结构已初始化()) return S::尚未初始化;
            const auto 需求 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, D);
            if (!需求) return S::需求不存在;
            const auto 目标词条 = 来源.词条;
            if (需求->目标存在节点 != 目标词条) return S::无变化;
            const auto 已有 = 读取前置词条归类需求来源组(D);
            if (已有.状态 != S::已找到) return 已有.状态;
            if (std::find(已有.来源组.begin(), 已有.来源组.end(), 来源) != 已有.来源组.end()) {
                if (已关联) *已关联 = true;
                return S::无变化;
            }

            基础节点组追加请求 请求;
            请求.只读预期.节点组.push_back({D});
            请求.当前追加字段键组.push_back({D, 前置归类来源字段});
            auto 记录 = 构造前置归类来源记录(来源);
            for (const auto& 字段 : 记录.字段组)
                if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
                    请求.只读预期.节点组.push_back({*引用});
            请求.新节点组.push_back(std::move(记录));
            请求.追加字段组.push_back({D, 前置归类来源字段, 基础组内节点引用{0}});
            const auto 发布 = 全局基础数据集.原子追加节点组(请求);
            if (发布.状态 == 基础节点组追加状态::已完成) {
                if (已关联) *已关联 = true;
                return S::已修改;
            }
            if (发布.状态 == 基础节点组追加状态::资源失败) return S::资源失败;
            if (发布.状态 != 基础节点组追加状态::预期不符
                && 发布.状态 != 基础节点组追加状态::节点不存在
                && 发布.状态 != 基础节点组追加状态::引用不存在)
                throw std::logic_error("preunderstanding classification source publication failed");
            // 来源已退出时本次不再采用；仍在的引用下一轮使用最新宿主重准备。
            const auto& p = 来源.输入;
            for (const auto 节点 : {来源.词条, p.来源.接收消息节点, p.前置来源节点,
                p.固定文本材料, p.语言节点, p.来源人类节点, p.自我存在节点, p.现实根场景, *p.正式原文范围})
                if (!节点仍存在(节点)) return S::无变化;
        } catch (const std::bad_alloc&) { return S::资源失败;
        } catch (const std::length_error&) { return S::资源失败;
        } catch (const 需求物理读取失败& 异常) {
            if (异常.原因 == 基础结构操作状态::资源失败) return S::资源失败;
            if (异常.原因 == 基础结构操作状态::节点不存在 && !节点仍存在(D)) return S::需求不存在;
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录前置词条归类需求来源",
                L"需求私有来源结构读取失败。");
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录前置词条归类需求来源",
                L"来源联合发布发生工程异常，保留已发表事实。", 异常.what());
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"记录前置词条归类需求来源",
                L"来源联合发布发生工程异常，保留已发表事实。");
        }
        std::this_thread::yield();
    }
}

std::optional<新需求信息> 新_需求类::获取需求(
    稳定编码 需求节点) const noexcept {
    try {
        const auto d = 读取需求治理信息(需求节点);
        return d ? 需求内部::取完整需求(*d) : std::nullopt;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取完整需求投影", L"正式需求读取故障");
    }
}

std::optional<新需求列表项信息> 新_需求类::获取需求列表项(
    稳定编码 列表项节点) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        return 读取列表项信息(列表项节点);
    } catch (...) {
        return std::nullopt;
    }
}

新需求列表项读取结果 新_需求类::读取需求所在列表项(稳定编码 D) const noexcept {
    try {
        return 读取需求所在列表项内部(D, nullptr);
    } catch (const std::bad_alloc&) {
        return {新需求列表项读取状态::资源失败};
    } catch (...) {
        return {新需求列表项读取状态::结构不一致};
    }
}

新需求列表项读取结果 新_需求类::读取需求所在列表项内部(
    稳定编码 D, std::vector<基础联合节点快照>* 保护) const {
    using S = 新需求列表项读取状态;
    if (!结构已初始化() || !节点仍存在(D)) return {};
    const auto 快照 = [&](稳定编码 节点) -> const 基础联合节点快照& {
        const auto 已有 = std::ranges::find_if(*保护, [&](const auto& 项) {
            return 项.结构.节点.编码 == 节点;
        });
        if (已有 != 保护->end()) return *已有;
        (void)取得服务实例物理保护(节点, *保护);
        return 保护->back();
    };
    const auto 有类型 = [&](稳定编码 节点, 稳定编码 类型) {
        if (!保护) return 读取唯一节点字段(节点, 节点类型字段) == 类型;
        return 需求物理游标{快照(节点).结构, {}}.引用(节点类型字段, false) == 类型;
    };
    if (!有类型(D, 需求节点类型)) return {};
    const auto 入向 = 保护 ? 快照(D).入向字段组 : 全局基础数据集.查询目标字段(D, 列表成员字段);
    std::vector<稳定编码> 项组;
    for (const auto& 字段 : 入向)
        if (字段.字段节点 == 列表成员字段) 项组.push_back(字段.所属节点);
    std::sort(项组.begin(), 项组.end());
    项组.erase(std::unique(项组.begin(), 项组.end()), 项组.end());
    if (项组.empty()) return {S::不在列表项};
    if (项组.size() != 1 || !有类型(项组.front(), 需求列表项节点类型)) return {};

    const auto 项 = 项组.front();
    const auto 字段组 = 保护 ? 快照(项).结构.字段组 : 全局基础数据集.查询字段(项, 列表成员字段);
    std::vector<稳定编码> 成员;
    for (const auto& 字段 : 字段组) {
        if (字段.字段节点 != 列表成员字段) continue;
        if (const auto* 目标 = std::get_if<稳定编码>(&字段.内容)) 成员.push_back(*目标);
    }
    std::sort(成员.begin(), 成员.end());
    成员.erase(std::unique(成员.begin(), 成员.end()), 成员.end());
    if (!std::binary_search(成员.begin(), 成员.end(), D)
        || std::ranges::any_of(成员, [&](稳定编码 成员节点) { return !有类型(成员节点, 需求节点类型); }))
        return {};
    return {S::已读取, 项, std::move(成员)};
}

std::optional<稳定编码> 新_需求类::查询根需求(
    新需求根角色 角色) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto 节点 = 角色 == 新需求根角色::安全
            ? 安全根需求节点 : 服务根需求节点;
        const auto 信息 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 节点);
        return 信息 && 信息->根角色 == 角色
            ? std::optional<稳定编码>{节点} : std::nullopt;
    } catch (...) {
        return std::nullopt;
    }
}

新需求全集结果 新_需求类::查询全部需求() const noexcept {
    auto 读取 = 查询全部需求(std::stop_token{});
    if (auto* 结果 = std::get_if<新需求全集结果>(&读取)) return std::move(*结果);
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取全部需求", L"无停止能力的读取返回取消或无值结果。");
}

新需求全集可停止结果 新_需求类::查询全部需求(std::stop_token 停止) const noexcept {
    try { return 查询全部需求可抛内部(停止); }
    catch (const std::bad_alloc&) { return 新需求全集结果{新需求操作状态::资源失败,{}}; }
    catch (const 需求物理读取失败& e) {
        if(e.原因==基础结构操作状态::资源失败)return 新需求全集结果{新需求操作状态::资源失败,{}};
        // 3100：结构不一致不得折算为空成功集；旧布局受阻返回结构化状态，不工程终止。
        try {
            std::wostringstream 文;
            文 << L"需求全集物理读受阻；physical=" << static_cast<int>(e.原因)
                << L"；physicalLine=" << e.诊断行;
            (void)记录运行日志(L"需求治理", L"读取全部需求", 文.str());
        } catch (...) {}
        return 新需求全集结果{新需求操作状态::结构不一致,{}};
    } catch (新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::前提已变化)return 新需求全集结果{新需求操作状态::前提已变化,{}};
        if(s==新需求目标定义核验状态::资源失败)return 新需求全集结果{新需求操作状态::资源失败,{}};
        if(s==新需求目标定义核验状态::依赖未就绪)return 新需求全集结果{新需求操作状态::目标内容依赖未就绪,{}};
        if(s==新需求目标定义核验状态::未支持)return 新需求全集结果{新需求操作状态::目标内容未支持,{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取全部需求", L"需求全集收到未约定的目标读取状态");
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取全部需求", L"需求全集读取工程故障"); }
}

新需求全集可停止结果 新_需求类::查询全部需求可抛内部(
    std::stop_token 停止,来源候选枚举保护批* 保护,
    std::map<稳定编码,新需求治理信息>* 同次自我治理,
    std::map<稳定编码,std::vector<基础联合节点快照>>* 同次目标依据) const {
    新需求全集结果 结果;
    try {
        auto 锁 = 获取需求读取锁(停止);
        if(保护)追加来源候选枚举固定保护(*保护);
        if (!结构仍存在()) {
            结果.状态 = 新需求操作状态::尚未初始化;
            return 结果;
        }
        检查需求读取停止(停止);
        // 只在本次锁内复用自我需求。跨域要求和受保护枚举仍独立读取。
        std::map<稳定编码,新需求治理信息> 本次;
        const auto 治理=[&](稳定编码 id)->std::optional<新需求治理信息>{
            if (!保护) {
                const auto it=本次.find(id);
                if(it!=本次.end()&&!it->second.外部要求节点) return it->second;
            }
            auto* 依据=同次目标依据 && !保护
                && 全局基础数据集.查询字段(id,外部服务要求字段).empty() ? &(*同次目标依据)[id] : nullptr;
            if(依据)依据->clear();
            auto d=读取需求治理信息可抛内部(id,保护,nullptr,依据);
            if(d&&!保护)本次.insert_or_assign(id,*d);
            return d;
        };
        const auto 读根=[&](稳定编码 id)->std::optional<新需求信息>{
            if(保护){
                追加来源候选枚举本域保护(id,*保护);
                return 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, id);
            }
            const auto d=治理(id);
            if(!d||d->执行域!=新需求执行域::自我执行)return {};
            return 投影完整需求(*d);
        };
        const auto 安全=读根(安全根需求节点);
        if (安全) 检查需求读取停止(停止);
        const auto 服务=读根(服务根需求节点);
        if (!安全 || !服务 || 安全根需求节点 == 服务根需求节点
            || 安全->根角色 != 新需求根角色::安全
            || 服务->根角色 != 新需求根角色::服务
            || 安全->父需求节点 || 服务->父需求节点) {
            结果.状态 = 新需求操作状态::结构不一致;
            return 结果;
        }
        检查需求读取停止(停止);
        (void)读取需求根登记物理();
        检查需求读取停止(停止);


        std::vector<稳定编码> 待访问{安全根需求节点, 服务根需求节点};
        std::set<稳定编码> 已发现{安全根需求节点, 服务根需求节点};
        for (std::size_t 位置 = 0; 位置 < 待访问.size(); ++位置) {
            检查需求读取停止(停止);
            const auto 父 = 待访问[位置];
            const auto 父信息=治理(父);
            if (!父信息 || 父信息->执行域 != 新需求执行域::自我执行) {
                结果.状态 = 新需求操作状态::结构不一致;
                结果.需求节点组.clear();
                return 结果;
            }
            检查需求读取停止(停止);
            // 全列表调用在同一需求锁内统一核对列表及全部成员，避免为每个 D 重读根和同组成员。
            if (!同次自我治理 || 保护)
                (void)核验需求列表物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 投影完整需求(*父信息));
            检查需求读取停止(停止);
            const auto 子关系 = 查询子需求关系(父);
            检查需求读取停止(停止);
            for (const auto& 关系 : 子关系) {
                检查需求读取停止(停止);
                const auto 子 = 关系.目标节点;
                const auto 子信息=治理(子);
                if (!子信息 || 子信息->执行域 != 新需求执行域::自我执行 || 子信息->父需求节点 != 父
                    || 子信息->根角色 || !已发现.insert(子).second) {
                    结果.状态 = 新需求操作状态::结构不一致;
                    结果.需求节点组.clear();
                    return 结果;
                }
                检查需求读取停止(停止);
                待访问.push_back(子);
            }
            检查需求读取停止(停止);
        }

        std::vector<稳定编码> 全部类型节点;
        检查需求读取停止(停止);
        const auto 类型字段 = 全局基础数据集.查询目标字段(需求节点类型, 节点类型字段);
        检查需求读取停止(停止);
        for (const auto& 字段 : 类型字段) {
            检查需求读取停止(停止);
            if(保护) {
                if(已发现.contains(字段.所属节点))
                    追加来源候选枚举本域保护(字段.所属节点,*保护);
                else (void)取得服务实例物理保护(字段.所属节点,保护->完整保护);
            }
            if (!是需求类型节点(字段.所属节点)) {
                结果.状态 = 新需求操作状态::结构不一致;
                return 结果;
            }
            检查需求读取停止(停止);
            全部类型节点.push_back(字段.所属节点);
        }
        检查需求读取停止(停止);
        std::sort(全部类型节点.begin(), 全部类型节点.end());
        if (std::adjacent_find(全部类型节点.begin(), 全部类型节点.end())
                != 全部类型节点.end()) {
            结果.状态 = 新需求操作状态::结构不一致;
            return 结果;
        }
        检查需求读取停止(停止);
        std::sort(待访问.begin(), 待访问.end());
        检查需求读取停止(停止);
        auto 两域并集 = 待访问;
        const auto 被认知登记 = 全局基础数据集.查询字段(需求树根节点, 被认知需求登记字段);
        检查需求读取停止(停止);
        for (const auto& f : 被认知登记) {
            检查需求读取停止(停止);
            const auto* 编码 = std::get_if<稳定编码>(&f.内容);
            if (!编码 || !有效(*编码) || !已发现.insert(*编码).second) {
                结果.状态 = 新需求操作状态::结构不一致; return 结果;
            }
            // 自我全集只需确认登记节点不冒充自我；其内容归全记录查询核验。
            if(读取唯一I64字段(*编码,需求执行域字段)
                !=static_cast<std::int64_t>(新需求执行域::被认知)) {
                结果.状态 = 新需求操作状态::结构不一致; return 结果;
            }
            检查需求读取停止(停止);
            两域并集.push_back(*编码);
        }
        检查需求读取停止(停止);
        std::sort(两域并集.begin(), 两域并集.end());
        if (两域并集 != 全部类型节点) {
            结果.状态 = 新需求操作状态::结构不一致;
            return 结果;
        }
        检查需求读取停止(停止);
        结果.需求节点组 = std::move(待访问);
        结果.状态 = 新需求操作状态::已找到;
        检查需求读取停止(停止);
        if(同次自我治理)同次自我治理->swap(本次);
        return 结果;
    } catch (const 新需求读取取消&) {
        return 新需求读取取消{};
    }
}

新需求记录全集结果 新_需求类::查询全部需求记录() const noexcept {
    try {
        return 查询全部需求记录可抛内部();
    } catch(const std::bad_alloc&) {return {新需求操作状态::资源失败,{},{}};}
    catch(const 需求物理读取失败& e) {
        if(e.原因==基础结构操作状态::资源失败)return {新需求操作状态::资源失败,{},{}};
        try {
            std::wostringstream 文;
            文 << L"需求记录全集物理读受阻；physical=" << static_cast<int>(e.原因)
                << L"；physicalLine=" << e.诊断行;
            (void)记录运行日志(L"需求治理", L"读取全部需求记录", 文.str());
        } catch (...) {}
        return {新需求操作状态::结构不一致,{},{}};
    } catch(新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::前提已变化)return {新需求操作状态::前提已变化,{},{}};
        if(s==新需求目标定义核验状态::资源失败)return {新需求操作状态::资源失败,{},{}};
        if(s==新需求目标定义核验状态::依赖未就绪)return {新需求操作状态::目标内容依赖未就绪,{},{}};
        if(s==新需求目标定义核验状态::未支持)return {新需求操作状态::目标内容未支持,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取全部需求记录", L"需求记录全集收到未约定的目标状态");
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取全部需求记录", L"需求记录全集读取故障"); }
}

新需求记录全集结果 新_需求类::查询全部需求记录可抛内部(来源候选枚举保护批* 保护,
    std::vector<新需求治理信息>* 同次完整治理组) const {
        if(同次完整治理组)同次完整治理组->clear();
        std::lock_guard 锁(新需求互斥);
        const auto 全集 = 查询全部需求可抛内部(std::stop_token{},保护);
        const auto* 结果=std::get_if<新需求全集结果>(&全集);
        要求需求物理(结果!=nullptr);
        const auto& 自我=*结果;
        if (自我.状态 != 新需求操作状态::已找到) return {自我.状态, {}};
        新需求记录全集结果 r{新需求操作状态::已找到, {}};
        std::vector<新需求治理信息> 完整治理;
        std::set<std::pair<稳定编码, 稳定编码>> 认知键;
        auto 编码组 = 自我.需求节点组;
        const auto 外部 = 读取多节点字段(需求树根节点, 被认知需求登记字段);
        编码组.insert(编码组.end(), 外部.begin(), 外部.end());
        std::sort(编码组.begin(), 编码组.end());
        for (const auto 编码 : 编码组) {
            const auto d=读取需求治理信息可抛内部(编码,保护);要求需求物理(d.has_value());
            if(d->执行域==新需求执行域::被认知&&d->认知来源
                &&!认知键.emplace(d->需求主体存在节点,d->认知来源->理解节点).second)
                return {新需求操作状态::结构不一致,{},{}};
            if(d->执行域==新需求执行域::被认知&&d->信息完善阶段==新需求信息完善阶段::待完善)r.待完善需求组.push_back(*d);
            else {
                要求需求物理(d->完整目标.has_value());r.需求组.push_back(投影完整需求(*d));
                if(同次完整治理组)完整治理.push_back(*d);
            }
        }
        if(同次完整治理组)*同次完整治理组=std::move(完整治理);
        return r;
}

新需求记录全集结果 新_需求类::查询主体需求(稳定编码 主体存在, 新需求执行域 域) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (域 != 新需求执行域::自我执行 && 域 != 新需求执行域::被认知)
            return {新需求操作状态::执行域不适用, {}};
        if (!存在服务_.是存在节点(主体存在)) return {新需求操作状态::目标存在不合法, {}};
        auto r = 查询全部需求记录();
        if (r.状态 == 新需求操作状态::已找到) {
            std::erase_if(r.需求组, [&](const auto& d) { return d.需求主体存在节点 != 主体存在 || d.执行域 != 域; });
            std::erase_if(r.待完善需求组,[&](const auto& d){return d.需求主体存在节点!=主体存在||d.执行域!=域;});
        }
        return r;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询主体需求", L"主体需求查询故障"); }
}

新需求记录全集结果 新_需求类::查询被认知需求来源(稳定编码 理解节点) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (!有效(理解节点) || !节点仍存在(理解节点)) return {新需求操作状态::认知来源不合法, {}};
        auto r = 查询全部需求记录();
        if (r.状态 == 新需求操作状态::已找到) {
            std::erase_if(r.需求组, [&](const auto& d) {
                return d.执行域 != 新需求执行域::被认知 || !d.认知来源 || d.认知来源->理解节点 != 理解节点;
            });
            std::erase_if(r.待完善需求组,[&](const auto& d){return d.执行域!=新需求执行域::被认知||!d.认知来源||d.认知来源->理解节点!=理解节点;});
        }
        return r;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询认知需求来源", L"认知需求来源查询故障"); }
}

namespace {
bool 需求保护相同(const 基础联合节点快照& a,const 基础联合节点快照& b) {
    return a.结构.节点==b.结构.节点&&a.结构.字段组==b.结构.字段组&&a.入向字段组==b.入向字段组
        &&a.入向外部关系组==b.入向外部关系组&&a.出向外部关系组==b.出向外部关系组;
}
bool 并需求保护(std::vector<基础联合节点快照>& out,const std::vector<基础联合节点快照>& in) {
    for(const auto& x:in){const auto it=std::find_if(out.begin(),out.end(),[&](const auto& p){return p.结构.节点==x.结构.节点;});
        if(it==out.end())out.push_back(x);else if(!需求保护相同(*it,x))return false;}return true;
}
bool 需求内容保护未变(const std::vector<基础联合节点快照>& 保护) {
    std::map<稳定编码,const 基础联合节点快照*> 原组;
    for(const auto& 项:保护) {
        const auto [位置,新增]=原组.emplace(项.结构.节点.编码,&项);
        if(!新增&&!需求保护相同(*位置->second,项))return false;
    }
    std::vector<稳定编码> 节点组;
    for(const auto& [节点,快照]:原组)节点组.push_back(节点);
    const auto 当前=全局基础数据集.查询节点组完整结构(节点组);
    if(当前.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    要求需求物理(当前.状态==基础结构操作状态::已完成&&当前.节点组.size()==节点组.size());
    for(std::size_t i=0;i<节点组.size();++i) {
        const auto& 项=当前.节点组[i];
        要求需求物理(项.查询节点==节点组[i]&&(!项.快照||项.快照->结构.节点.编码==节点组[i]));
        if(!项.快照||!需求保护相同(*原组.at(节点组[i]),*项.快照))return false;
    }
    return true;
}
正式直接内容项 投影需求内容(稳定编码 FT,std::uint32_t 槽,const 新需求治理信息& 需求,
    const 新_存在类& 存在,const 新_词类* 词,const 新_语言类* 语言,
    std::optional<需求目标分类>* 本次目标读取 = nullptr) {
    using namespace 先天特征类型槽;
    using 值类=正式内容值种类;
    using 状态=正式内容值状态;
    正式直接内容项 项{FT,{值类::I64数值,状态::当前未知,{}}};
    const auto 引用=[&](值类 类型,std::optional<稳定编码> 值) {
        项.内容.种类=类型;
        if(值){要求需求物理(有效(*值));项.内容.值=正式内容准确值{*值};项.内容.状态=状态::已知;}
    };
    const auto 数值=[&](std::optional<std::int64_t> 值) {
        if(值){项.内容.值=正式内容准确值{*值};项.内容.状态=状态::已知;}
    };
    const auto 目标=需求.已知目标 ? *需求.已知目标
        :需求.完整目标 ? 转已知需求目标(*需求.完整目标) :新部分服务要求目标{};
    const bool 被认知=需求.执行域==新需求执行域::被认知;
    switch(槽) {
    case 需求主体:引用(值类::存在引用,需求.需求主体存在节点);break;
    case 需求执行域:数值(static_cast<std::int64_t>(需求.执行域));break;
    case 需求权重:数值(需求.权重);break;
    case 需求活动:数值(static_cast<std::int64_t>(需求.活动状态));break;
    case 需求目标存在: {
        auto 类型 = 值类::存在引用;
        if (目标.目标存在节点) {
            auto 当前 = 读取需求目标类别(存在,词,语言,*目标.目标存在节点);
            if (当前.语言材料未就绪) throw 新需求目标定义核验状态::依赖未就绪;
            if (!当前.类别) throw 新需求目标定义核验状态::未支持;
            类型 = *当前.类别;
            if (本次目标读取) *本次目标读取 = std::move(当前);
        }
        引用(类型,目标.目标存在节点);break;
    }
    case 需求目标FT:引用(值类::概念引用,目标.目标特征类型概念节点);break;
    case 需求目标形式:if(目标.目标形式)数值(static_cast<std::int64_t>(*目标.目标形式));break;
    case 目标域:引用(值类::概念引用,目标.目标值域概念节点);
        if(目标.目标形式==新需求目标形式::变化方向)项.内容.状态=状态::不适用;break;
    case 目标比较:引用(值类::概念引用,目标.目标比较关系概念节点);
        if(目标.目标形式==新需求目标形式::变化方向)项.内容.状态=状态::不适用;break;
    case 目标方向:if(目标.目标变化方向)数值(static_cast<std::int64_t>(*目标.目标变化方向));
        if(目标.目标形式==新需求目标形式::值)项.内容.状态=状态::不适用;break;
    case 父需求:引用(值类::需求引用,需求.父需求节点);
        if(被认知||需求.根角色)项.内容.状态=状态::不适用;break;
    case 需求来源:if(需求.来源类型)数值(static_cast<std::int64_t>(*需求.来源类型));
        if(被认知||需求.根角色)项.内容.状态=状态::不适用;break;
    case 需求根角色:if(需求.根角色)数值(static_cast<std::int64_t>(*需求.根角色));
        else 项.内容.状态=状态::不适用;break;
    case 理解来源:引用(值类::语言理解引用,需求.认知来源
        ?std::optional{需求.认知来源->理解节点}:std::nullopt);
        if(!被认知)项.内容.状态=状态::不适用;break;
    case 内容确认来源:引用(值类::内容确认引用,需求.认知来源
        ?std::optional{需求.认知来源->内容确认节点}:std::nullopt);
        if(!被认知)项.内容.状态=状态::不适用;break;
    default:要求需求物理(false);
    }
    要求需求物理((项.内容.状态==状态::已知)==项.内容.值.has_value());
    return 项;
}
bool 加需求存在保护(稳定编码 id,新_存在类& E,std::vector<基础联合节点快照>& protect) {
    const auto p=E.读取存在身份保护(id);
    if(p.前提已变化)throw 新需求目标定义核验状态::前提已变化;
    if(p.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    if(p.状态==基础结构操作状态::入口拒绝||p.状态==基础结构操作状态::节点不存在)return false;
    if(p.状态!=基础结构操作状态::已完成||!p.信息||p.信息->存在节点!=id||p.预期节点组.empty())
        throw std::runtime_error("partial demand existence identity protection unavailable");
    if(!并需求保护(protect,p.预期节点组))throw 新需求目标定义核验状态::前提已变化;
    return true;
}
新需求操作状态 采集正式需求引用语义(
    const 新需求治理信息& 需求,
    新_存在类& 存在,
    const 新_词类* 词,
    const 新_语言类* 语言,
    const std::optional<需求目标分类>& 本次目标读取,
    概念_特征类& 特征概念,
    概念_二次特征类& 二次特征概念,
    正式信息参数投影& 输出,
    std::vector<基础联合节点快照>& 联合保护) {
    using 状态类=新需求操作状态;
    if(需求.完整目标&&需求.完整目标->目标.新增成员来源见证)return 状态类::目标内容未支持;
    try {
        // 只解释本次读取材料，不通过旧保护全集比较裁定业务变化。
        const auto 要求稳定结构=[&](bool 成立) {
            if(成立)return;
            throw std::runtime_error("formal demand reference semantics invariant broken");
        };
        std::map<稳定编码,特征概念定义保护信息> 特征组;
        std::map<稳定编码,二次特征概念信息> 二次组;
        const auto 取特征=[&](稳定编码 概念节点)->const 特征概念定义保护信息& {
            if(const auto 位置=特征组.find(概念节点);位置!=特征组.end())return 位置->second;
            要求稳定结构(有效(概念节点));
            const auto 读取=特征概念.读取特征概念定义保护(概念节点);
            if(读取.前提已变化)throw 状态类::前提已变化;
            if(读取.状态==基础结构操作状态::资源失败)throw 状态类::资源失败;
            要求稳定结构(读取.状态==基础结构操作状态::已完成&&读取.信息
                &&读取.信息->定义.节点==概念节点&&有效(读取.信息->类型根)&&!读取.预期节点组.empty());
            实时并保护(联合保护,读取.预期节点组);
            return 特征组.emplace(概念节点,*读取.信息).first->second;
        };
        const auto 采特征=[&](稳定编码 概念节点)->const 特征概念定义保护信息& {
            const auto& 定义=取特征(概念节点);
            const auto& 根=取特征(定义.类型根);
            要求稳定结构(根.类型根==根.定义.节点);
            return 定义;
        };
        const auto 取二次=[&](稳定编码 概念节点)->const 二次特征概念信息& {
            if(const auto 位置=二次组.find(概念节点);位置!=二次组.end())return 位置->second;
            要求稳定结构(有效(概念节点));
            const auto 读取=二次特征概念.读取二次特征定义保护(概念节点);
            if(读取.前提已变化)throw 状态类::前提已变化;
            if(读取.状态==基础结构操作状态::资源失败)throw 状态类::资源失败;
            要求稳定结构(读取.状态==基础结构操作状态::已完成&&读取.信息
                &&读取.信息->节点==概念节点&&有效(读取.信息->二次特征类型根节点)&&!读取.预期节点组.empty());
            实时并保护(联合保护,读取.预期节点组);
            return 二次组.emplace(概念节点,*读取.信息).first->second;
        };
        const auto 采二次=[&](稳定编码 概念节点)->const 二次特征概念信息& {
            const auto& 定义=取二次(概念节点);
            const auto& 根=取二次(定义.二次特征类型根节点);
            要求稳定结构(根.二次特征类型根节点==根.节点);
            for(const auto* 项:{&定义,&根}) {
                要求稳定结构(项->输出特征概念.节点==项->节点);
                (void)采特征(项->输出特征概念.节点);
                if(项->参照特征概念节点)采特征(*项->参照特征概念节点);
                for(const auto& 输入:项->输入定义组)
                    if(输入.特征类型概念节点)采特征(*输入.特征类型概念节点);
            }
            return 定义;
        };
        正式引用概念语义 语义;
        const auto 收束=[&]() {
            for(auto& [概念节点,定义]:特征组)语义.特征概念定义组.push_back(std::move(定义));
            for(auto& [概念节点,定义]:二次组)语义.二次特征定义组.push_back(std::move(定义));
            输出.引用概念语义=std::move(语义);
            return 状态类::已找到;
        };
        要求稳定结构(需求.执行域==新需求执行域::自我执行||需求.执行域==新需求执行域::被认知);
        要求稳定结构(需求.执行域!=新需求执行域::自我执行||需求.完整目标.has_value());

        // 必须先从原完整目标保全定位；部分视图不承载它，不能先投影后丢失。
        if(需求.完整目标&&需求.完整目标->目标.引用内容定位) {
            const auto& 完整=*需求.完整目标;
            要求稳定结构(目标形状合法(完整.目标));
            const auto& 定位=*完整.目标.引用内容定位;
            语义.引用内容定位=正式内容引用定位{定位.引用需求节点,定位.正式内容路径};
            if(!加需求存在保护(完整.目标存在节点,存在,联合保护))要求稳定结构(false);
            const auto& 类型定义=采特征(完整.目标.目标特征类型概念节点);
            要求稳定结构(类型定义.类型根==完整.目标.目标特征类型概念节点);
            语义.状态=正式引用概念语义状态::引用内容未展开;
            // 域C可能属于CE，不调用FC/RC读口、不要求RC，也不展开路径。
            return 收束();
        }

        要求稳定结构(需求.完整目标.has_value()||需求.已知目标.has_value());
        const auto 目标=需求.完整目标 ? 转已知需求目标(*需求.完整目标) : *需求.已知目标;
        要求稳定结构(部分需求目标形状合法(目标));
        if(需求.完整目标)要求稳定结构(目标形状合法(需求.完整目标->目标));
        if(目标.目标存在节点) {
            const auto 新读 = 本次目标读取 ? std::nullopt
                : std::optional{读取需求目标类别(存在,词,语言,*目标.目标存在节点)};
            const auto& 读取 = 本次目标读取 ? *本次目标读取 : *新读;
            if (读取.语言材料未就绪) return 状态类::目标内容依赖未就绪;
            if (!读取.类别) return 状态类::目标内容未支持;
            if (*读取.类别 == 正式内容值种类::存在引用) {
                if (!加需求存在保护(*目标.目标存在节点,存在,联合保护)) throw 状态类::前提已变化;
            } else if (读取.语言范围) {
                if (目标.目标特征类型概念节点 &&
                    !定位语言目标特征(*读取.语言范围,*目标.目标特征类型概念节点))
                    return 状态类::目标内容未支持;
                if (!并需求保护(联合保护,{读取.语言范围->范围快照})) throw 状态类::前提已变化;
            } else if (目标.目标特征类型概念节点) {
                要求稳定结构(词条目标特征类型有效(特征概念,*目标.目标特征类型概念节点));
            }
        }
        if(目标.目标特征类型概念节点) {
            const auto& 类型定义=采特征(*目标.目标特征类型概念节点);
            要求稳定结构(类型定义.实例所属特征类型==*目标.目标特征类型概念节点);
        }
        if(目标.目标值域概念节点) {
            const auto& 域=采特征(*目标.目标值域概念节点);
            if(目标.目标特征类型概念节点)要求稳定结构(域.实例所属特征类型==*目标.目标特征类型概念节点);
        }
        if(目标.目标比较关系概念节点) {
            const auto& 比较=采二次(*目标.目标比较关系概念节点);
            if(目标.目标值域概念节点)要求稳定结构(比较.参照特征概念节点==目标.目标值域概念节点);
            if(目标.目标特征类型概念节点)for(const auto& 输入:比较.输入定义组)
                if(输入.来源种类==二次特征输入来源种类::特征准确值)
                    要求稳定结构(输入.特征类型概念节点
                        &&特征组.at(*输入.特征类型概念节点).实例所属特征类型==*目标.目标特征类型概念节点);
            if(需求.完整目标)要求稳定结构(比较关系适用纯判据(比较,*目标.目标特征类型概念节点,
                *目标.目标值域概念节点,[&](稳定编码 概念节点)->std::optional<稳定编码> {
                    const auto 位置=特征组.find(概念节点);
                    return 位置==特征组.end()?std::nullopt:std::optional{位置->second.实例所属特征类型};
                }));
        }
        语义.状态=需求.完整目标 ? 正式引用概念语义状态::完整 : 正式引用概念语义状态::部分;
        return 收束();
    }catch(状态类 状态) {
        if(状态==状态类::前提已变化||状态==状态类::资源失败||状态==状态类::尚未初始化)return 状态;
        throw;
    }
}
新需求操作状态 核验部分需求目标(const 新部分服务要求目标& t,新_存在类& E,const 新_词类* W,
    const 新_语言类* 语言,概念_特征类& F,
    概念_二次特征类& R,std::vector<基础联合节点快照>& protect) {
    using S=新需求操作状态;
    if(!部分需求目标形状合法(t))return S::目标形式不合法;
    if(t.目标存在节点) {
        const auto 读取 = 读取需求目标类别(E,W,语言,*t.目标存在节点);
        if (读取.语言材料未就绪) return S::目标内容依赖未就绪;
        if (!读取.类别) return S::目标存在不合法;
        if (*读取.类别 == 正式内容值种类::存在引用) {
            if (!加需求存在保护(*t.目标存在节点,E,protect)) return S::目标存在不合法;
        } else if (读取.语言范围) {
            if (t.取值位置 != 特征取值位置::当前值
                || (t.目标形式 && *t.目标形式 != 新需求目标形式::值)) return S::目标形式不合法;
            if (t.目标特征类型概念节点 &&
                !定位语言目标特征(*读取.语言范围,*t.目标特征类型概念节点))
                return S::目标特征类型不合法;
            if (!并需求保护(protect,{读取.语言范围->范围快照}))
                throw 新需求目标定义核验状态::前提已变化;
        } else if (t.目标特征类型概念节点 && !词条目标特征类型有效(F,*t.目标特征类型概念节点)) {
            return S::目标特征类型不合法;
        }
    }
    const auto feature=[&](稳定编码 C,bool 需要类型身份)->std::optional<稳定编码> {
        const auto p=F.读取特征概念定义保护(C);
        if(p.前提已变化)throw 新需求目标定义核验状态::前提已变化;
        if(p.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        if(p.状态==基础结构操作状态::入口拒绝||p.状态==基础结构操作状态::节点不存在)return {};
        if(p.状态!=基础结构操作状态::已完成)throw std::runtime_error("partial demand feature definition read failed");
        if(!p.信息)throw std::runtime_error("partial demand feature definition projection missing");
        if(!并需求保护(protect,p.预期节点组))throw 新需求目标定义核验状态::前提已变化;
        if(需要类型身份&&p.信息->实例所属特征类型!=C)return {};
        return p.信息->实例所属特征类型;
    };
    if(t.目标特征类型概念节点&&!feature(*t.目标特征类型概念节点,true))return S::目标特征类型不合法;
    if(t.目标值域概念节点){const auto root=feature(*t.目标值域概念节点,false);
        if(!root||(t.目标特征类型概念节点&&*root!=*t.目标特征类型概念节点))return S::目标值域不合法;}
    if(t.目标比较关系概念节点){const auto p=R.读取二次特征定义保护(*t.目标比较关系概念节点);
        if(p.前提已变化)throw 新需求目标定义核验状态::前提已变化;
        if(p.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        if(p.状态==基础结构操作状态::入口拒绝||p.状态==基础结构操作状态::节点不存在)return S::比较关系不合法;
        if(p.状态!=基础结构操作状态::已完成)throw std::runtime_error("partial demand comparison definition read failed");
        if(!p.信息)throw std::runtime_error("partial demand comparison definition projection missing");
        if(!并需求保护(protect,p.预期节点组))throw 新需求目标定义核验状态::前提已变化;
        if(t.目标值域概念节点&&p.信息->参照特征概念节点!=t.目标值域概念节点)return S::比较关系不合法;
        if(t.目标特征类型概念节点)for(const auto& i:p.信息->输入定义组)
            if(i.来源种类==二次特征输入来源种类::特征准确值&&(!i.特征类型概念节点
                ||feature(*i.特征类型概念节点,false)!=t.目标特征类型概念节点))return S::比较关系不合法;
    }
    if(const auto full=投影已知需求目标(t)){
        const auto p=核验需求目标定义保护(full->目标,F,R);
        if(p.状态==新需求目标定义核验状态::前提已变化)throw p.状态;
        if(p.状态==新需求目标定义核验状态::资源失败)throw std::bad_alloc{};
        if(p.状态==新需求目标定义核验状态::内部不一致)throw std::runtime_error("partial demand target definition corrupt");
        if(p.状态!=新需求目标定义核验状态::已完成)return S::比较关系不合法;
        if(!并需求保护(protect,p.完整保护))throw 新需求目标定义核验状态::前提已变化;
    }return S::已找到;
}
std::map<稳定编码,基础字段内容> 需求已知字段(const 新部分服务要求目标& t,新需求信息完善阶段 phase,
    const std::optional<新需求认知来源>& source) {
    std::map<稳定编码,基础字段内容> f;
    f.emplace(需求信息完善阶段字段,基础值{static_cast<std::int64_t>(phase)});
    if(t.目标存在节点)f.emplace(目标存在字段,*t.目标存在节点);
    if(t.目标特征类型概念节点)f.emplace(目标特征类型字段,*t.目标特征类型概念节点);
    if(t.目标形式)f.emplace(目标形式字段,基础值{static_cast<std::int64_t>(*t.目标形式)});
    if(t.目标值域概念节点)f.emplace(目标值域字段,*t.目标值域概念节点);
    if(t.目标比较关系概念节点)f.emplace(目标比较关系字段,*t.目标比较关系概念节点);
    if(t.目标变化方向)f.emplace(目标变化方向字段,基础值{static_cast<std::int64_t>(*t.目标变化方向)});
    if (t.目标特征类型概念节点 || t.取值位置 != 特征取值位置::当前值)
        f.emplace(目标取值位置字段, 基础值{static_cast<std::int64_t>(t.取值位置)});
    if(source){f.emplace(认知理解字段,source->理解节点);f.emplace(认知内容确认字段,source->内容确认节点);
        if(source->来源要求节点)f.emplace(认知来源要求字段,*source->来源要求节点);}return f;
}
}
bool operator==(const 新需求新增成员基准结果& a,const 新需求新增成员基准结果& b) {
    return a.状态==b.状态&&a.基准==b.基准&&a.完整保护.size()==b.完整保护.size()
        &&std::equal(a.完整保护.begin(),a.完整保护.end(),b.完整保护.begin(),需求保护相同);
}
bool operator==(const 新需求新增成员判定结果& a,const 新需求新增成员判定结果& b) {
    return a.状态==b.状态&&a.当前集合==b.当前集合&&a.原始新增数量==b.原始新增数量&&a.见证组==b.见证组
        &&a.完整保护.size()==b.完整保护.size()&&std::equal(a.完整保护.begin(),a.完整保护.end(),b.完整保护.begin(),需求保护相同);
}
bool 新_需求类::装配新增成员读取接口(const 新需求新增成员读取接口* p) noexcept {
    try {std::lock_guard lock(新需求互斥);
        if(p&&新增成员读取_&&新增成员读取_!=p)return false;
        新增成员读取_=p;return true;
    }catch(...){return false;}
}
新需求目标定义核验结果 新_需求类::核验新增成员目标定义保护(const 新需求完整目标& t) const noexcept {
    using S=新需求目标定义核验状态;
    try {
        if(!t.目标.新增成员来源见证||!目标形状合法(t.目标))return {};
        auto plain=t.目标;plain.新增成员来源见证.reset();
        auto r=核验需求目标定义保护(plain,特征概念服务_,二次特征概念服务_);
        if(r.状态!=S::已完成)return r;
        const auto& x=*t.目标.新增成员来源见证;
        const auto selfRoot=获取需求(服务根需求节点);
        if(!selfRoot||selfRoot->根角色!=新需求根角色::服务||selfRoot->目标存在节点!=t.目标存在节点)return {S::未支持,{}};
        const auto innate=特征概念服务_.获取先天特征概念();
        if(!innate)return {S::依赖未就绪,{}};
        if(x.要求.源特征类型概念节点!=innate->服务任务集合)return {S::未支持,{}};
        const auto ft=特征概念服务_.读取特征概念定义保护(x.要求.源特征类型概念节点);
        if(ft.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
        if(ft.前提已变化)return {S::前提已变化,{}};
        if(ft.状态!=基础结构操作状态::已完成||!ft.信息
            ||ft.信息->类型根!=x.要求.源特征类型概念节点)return {};
        const auto& sourceDefinition=ft.信息->定义;
        if(sourceDefinition.材料类型!=特征概念材料物理类型::U64数组||sourceDefinition.单位
            ||sourceDefinition.比较规则!=特征概念比较规则::服务任务集合身份判等
            ||sourceDefinition.聚合规则!=特征概念聚合规则::不自动聚合)return {S::未支持,{}};
        const auto def=二次特征概念服务_.读取二次特征定义保护(plain.目标特征类型概念节点);
        if(def.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
        if(def.前提已变化)return {S::前提已变化,{}};
        if(def.状态!=基础结构操作状态::已完成||!def.信息)return {S::未支持,{}};
        const auto& k=*def.信息;
        const auto domain=特征概念服务_.获取特征概念(*plain.目标值域概念节点);
        if(k.算法!=二次特征算法::服务任务来源新增数||k.输入定义组.size()!=2||k.参照特征概念节点||k.二次特征类型根节点!=k.节点
            ||k.输出特征概念.材料类型!=特征概念材料物理类型::I64标量||k.输出特征概念.单位
            ||k.输出特征概念.值域!=特征概念值域{std::vector<特征概念I64闭区间>{{0,(std::numeric_limits<std::int64_t>::max)()}}}
            ||!domain||domain->单位||domain->材料类型!=特征概念材料物理类型::I64标量
            ||domain->值域!=特征概念值域{std::vector<特征概念I64闭区间>{{1,(std::numeric_limits<std::int64_t>::max)()}}})return {S::未支持,{}};
        for(std::size_t i=0;i<2;++i){const auto& in=k.输入定义组[i];
            if(in.特征类型概念节点!=x.要求.源特征类型概念节点||in.来源种类!=二次特征输入来源种类::特征准确值
                ||in.顺序!=static_cast<std::int64_t>(i)||in.角色!=(i==0?二次特征输入角色::左输入:二次特征输入角色::右输入))return {S::未支持,{}};}
        const auto compare=二次特征概念服务_.获取二次特征概念(*plain.目标比较关系概念节点);
        if(!compare||compare->算法!=二次特征算法::有向特征差值||compare->输入定义组.size()!=2
            ||compare->参照特征概念节点!=plain.目标值域概念节点||compare->结果域种类组.empty()
            ||!std::all_of(compare->结果域种类组.begin(),compare->结果域种类组.end(),[](auto kind){return kind==二次特征结果域种类::包含于参照值域;}))return {S::未支持,{}};
        for(std::size_t i=0;i<2;++i){const auto& in=compare->输入定义组[i];
            if(in.特征类型概念节点!=plain.目标特征类型概念节点||in.来源种类!=二次特征输入来源种类::特征准确值
                ||in.顺序!=static_cast<std::int64_t>(i)||in.角色!=(i==0?二次特征输入角色::左输入:二次特征输入角色::右输入))return {S::未支持,{}};}
        const auto material=特征值服务_.获取特征值(x.基准材料节点);
        const auto* members=material?std::get_if<std::vector<std::uint64_t>>(&material->材料):nullptr;
        要求需求物理(material&&material->物理类型==材料物理类型::U64数组&&members
            &&std::is_sorted(members->begin(),members->end())&&std::adjacent_find(members->begin(),members->end())==members->end());
        if(!并需求保护(r.完整保护,ft.预期节点组)||!并需求保护(r.完整保护,def.预期节点组))return {S::前提已变化,{}};
        if(!加需求存在保护(t.目标存在节点,存在服务_,r.完整保护))return {S::前提已变化,{}};
        if(x.要求.指定来源主体&&!加需求存在保护(*x.要求.指定来源主体,存在服务_,r.完整保护))return {S::前提已变化,{}};
        std::vector<稳定编码> ids{x.基准材料节点};
        if(x.要求.指定被认知需求){
            const auto d=读取需求治理信息(*x.要求.指定被认知需求);
            if(!d||d->执行域!=新需求执行域::被认知||d->需求主体存在节点!=*x.要求.指定来源主体)return {};
            ids.push_back(d->节点);
        }
        const auto nodes=全局基础数据集.查询节点组完整结构(ids);
        if(nodes.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
        要求需求物理(nodes.状态==基础结构操作状态::已完成&&nodes.节点组.size()==ids.size());
        for(const auto& n:nodes.节点组){if(!n.快照)return {S::前提已变化,{}};
            if(!并需求保护(r.完整保护,{*n.快照}))return {S::前提已变化,{}};}
        // 首读已通过正式需求完整核验。末次仅核对本定义依赖的服务根身份、角色和目标存在。
        const auto 当前根=全局基础数据集.查询完整节点结构(selfRoot->节点);
        if(当前根.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
        if(当前根.状态==基础结构操作状态::节点不存在)return {S::前提已变化,{}};
        要求需求物理(当前根.状态==基础结构操作状态::已完成 && 当前根.结构
            && 当前根.结构->节点.编码==服务根需求节点);
        需求物理游标 根项{*当前根.结构,{}};
        const auto 角色=根项.数值(根角色字段,false);
        if(根项.引用(节点类型字段)!=需求节点类型 || !角色 || 转换根角色(*角色)!=新需求根角色::服务
            || 根项.引用(目标存在字段)!=t.目标存在节点
            ||!需求内容保护未变(r.完整保护))return {S::前提已变化,{}};
        return r;
    }catch(const 新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::依赖未就绪,{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{}};}
    catch(const std::bad_alloc&){return {S::资源失败,{}};}
    catch(const std::length_error&){return {S::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"核验新增成员目标",L"正式目标定义读取发生工程故障");}
}
新需求新增成员判定结果 新_需求类::读取新增成员来源见证(稳定编码 D) const noexcept {
    return 读取新增成员来源见证内部(D,nullptr);
}
新需求新增成员判定结果 新_需求类::读取新增成员来源见证内部(稳定编码 D,提议源收集批* 源) const noexcept {
    using S=新需求新增成员读取状态;
    try {
        const 新需求新增成员读取接口* reader=nullptr;std::optional<新需求信息> d;
        std::vector<基础联合节点快照> protect;
        {std::lock_guard lock(新需求互斥);
            d=源 ? 读取提议源需求(D,*源,protect) : 获取需求(D);reader=新增成员读取_;
            if(!d||!d->目标.新增成员来源见证)return {S::未支持,{},{},{},{}};
            const auto cw=读取唯一节点字段(D,目标新增成员见证字段);要求需求物理(cw.has_value());
            const auto list=核验需求列表物理(需求目标读取上下文{特征服务_,特征概念服务_},*d);
            const std::vector<稳定编码> ids=源 ? std::vector<稳定编码>{*cw,list}
                : std::vector<稳定编码>{D,*cw,list};
            const auto nodes=全局基础数据集.查询节点组完整结构(ids);
            if(nodes.状态==基础结构操作状态::资源失败)return {S::资源失败,{},{},{},{}};
            要求需求物理(nodes.状态==基础结构操作状态::已完成&&nodes.节点组.size()==ids.size());
            for(const auto& n:nodes.节点组){if(!n.快照)return {S::前提已变化,{},{},{},{}};protect.push_back(*n.快照);}
        }
        if(!reader)return {S::依赖未就绪,{},{},{},{}};
        // 沿已经装配的provider借用，不建立第二装配或延长其生命周期。
        const auto task=源 ? dynamic_cast<const 新_任务类*>(reader) : nullptr;
        auto r=task && &task->需求服务_==this
            ? task->判定新增成员来源内部({d->目标存在节点,d->目标},源)
            : reader->判定新增成员来源({d->目标存在节点,d->目标});
        if(r.状态!=S::已读取)return r;
        {std::lock_guard lock(新需求互斥);if(!提议需求值相同(获取需求(D),d,源))return {S::前提已变化,{},{},{},{}};}
        if(!并需求保护(r.完整保护,protect)||!需求内容保护未变(r.完整保护)||!核同提议源(源))return {S::前提已变化,{},{},{},{}};
        return r;
    }catch(const 新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::依赖未就绪,{},{},{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{},{},{}};}
    catch(const std::bad_alloc&){return {S::资源失败,{},{},{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{},{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取新增成员见证",L"锁外来源读取发生工程故障");}
}
新需求操作状态 新_需求类::装配引用内容目标读取接口(const 新引用内容目标读取接口* 接口) noexcept {
    std::lock_guard 锁(新需求互斥);
    if(引用内容目标读取接口_==接口)return 新需求操作状态::无变化;
    if(接口&&引用内容目标读取接口_)return 新需求操作状态::入口拒绝;
    引用内容目标读取接口_=接口;return 新需求操作状态::已修改;
}
服务对象需求发生保护结果 新_需求类::读取当前需求发生保护(
    稳定编码 场景, 稳定编码 主体, 稳定编码 需求特征, 稳定编码 需求) const noexcept {
    const 新引用内容目标读取接口* 端口 = nullptr;
    {
        std::lock_guard 锁(新需求互斥);
        if (结构已初始化()) 端口 = 引用内容目标读取接口_;
    }
    if (!端口) return {服务对象需求发生保护状态::依赖未就绪};
    return 端口->读取当前需求发生保护(场景, 主体, 需求特征, 需求);
}
新引用内容目标判定 新_需求类::复核引用内容目标(稳定编码 D) const noexcept {
    return 读取引用内容提议(D, true).判定;
}
新_需求类::引用内容提议读取 新_需求类::读取引用内容提议(稳定编码 D, bool 完整源, bool 带正式定位) const noexcept {
    using S=新引用内容目标状态;
    引用内容提议读取 out;
    const auto 失败 = [&](S s) { 引用内容提议读取 r; r.判定.状态=s; return r; };
    try {
        新需求完整目标 目标;
        bool 同源完善 = false;
        const 新引用内容目标读取接口* 端口=nullptr;
        std::vector<基础联合节点快照> 保护;
        {
            std::lock_guard 锁(新需求互斥);
            if(!结构已初始化())return {};
            const auto 当前=全局基础数据集.查询节点组完整结构({D});
            if(当前.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            要求需求物理(当前.状态==基础结构操作状态::已完成&&当前.节点组.size()==1);
            if(!当前.节点组.front().快照)return 失败(S::引用前提已变化);
            const auto& 原D=*当前.节点组.front().快照;
            if(完整源)保护.push_back(原D);
            else out.源前提=构造需求提议源前提(原D);
            const 需求目标读取上下文 ctx{特征服务_, 特征概念服务_};
            const auto projected=投影需求目标实例(ctx,原D.结构,&保护,false,完整源 ? nullptr : &out.源前提);
            const auto 信息=解码需求治理物理(ctx,projected);
            if(信息.执行域!=新需求执行域::自我执行||!信息.完整目标||!信息.完整目标->目标.引用内容定位)
                return 失败(S::定义不合法);
            if(!完整源)out.需求=投影完整需求(信息);
            目标=*信息.完整目标;端口=引用内容目标读取接口_;
            同源完善=信息.来源类型==新需求来源类型::同源对方需求 && 目标.目标.引用内容定位->正式内容路径.empty();
            if(const auto 来源=读取唯一节点字段(D,复合分解来源字段)) {
                const auto 记录=全局基础数据集.查询节点组完整结构({*来源});
                if(记录.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
                要求需求物理(记录.状态==基础结构操作状态::已完成&&记录.节点组.size()==1&&记录.节点组.front().快照);
                保护.push_back(*记录.节点组.front().快照);
                // 同源完善任务实际派生的单栏Q也只读取原需求内容。
                if (信息.复合来源 && 目标.目标.引用内容定位->正式内容路径.size() == 1) {
                    const auto 父 = 读取需求治理信息可抛内部(信息.复合来源->父需求节点);
                    if (父 && 父->来源类型 == 新需求来源类型::同源对方需求 && 父->完整目标
                        && 父->完整目标->目标.引用内容定位 == std::optional{新需求引用内容定位{
                            目标.目标.引用内容定位->引用需求节点, {}}}) {
                        const auto 父保护 = 全局基础数据集.查询节点组完整结构({父->节点});
                        if (父保护.状态 == 基础结构操作状态::资源失败) return 失败(S::资源失败);
                        if (父保护.状态 != 基础结构操作状态::已完成 || 父保护.节点组.size() != 1
                            || !父保护.节点组.front().快照) return 失败(S::引用前提已变化);
                        if (读取需求治理信息可抛内部(父->节点) != 父
                            || !并需求保护(保护, {*父保护.节点组.front().快照}))
                            return 失败(S::引用前提已变化);
                        同源完善 = true;
                    }
                }
            }
        }
        新引用内容目标判定 结果;
        if (同源完善) {
            const auto& 定位 = *目标.目标.引用内容定位;
            auto 内容 = 判定被认知需求内容保护(定位.引用需求节点, 目标.目标存在节点,
                *目标.目标.目标值域概念节点, 定位.正式内容路径);
            结果 = {内容.状态, {}, {}, std::move(内容.必要项目组), std::move(内容.分支组),
                std::move(内容.完整保护组)};
        } else {
            if (!端口) return {};
            结果 = 端口->求值引用内容目标(目标);
        }
        if(结果.状态==S::资源失败||结果.状态==S::引用前提已变化)return 失败(结果.状态);
        if(!并需求保护(保护,结果.完整保护组)||!需求内容保护未变(保护)
            ||(!完整源&&!需求提议源未变(out.源前提)))return 失败(S::引用前提已变化);
        if (带正式定位) {
            const auto& 定位 = *目标.目标.引用内容定位;
            out.正式定位 = 正式内容引用定位{定位.引用需求节点,定位.正式内容路径};
        }
        结果.完整保护组=std::move(保护);out.判定=std::move(结果);return out;
    }catch(const std::bad_alloc&){return 失败(S::资源失败);}
    catch(新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return 失败(S::依赖未就绪);要求需求物理(s==新需求目标定义核验状态::前提已变化);return 失败(S::引用前提已变化);}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核引用内容目标",L"锁外内容目标求值发生工程错误");}
}
新需求正式引用路径保护结果 新_需求类::读取需求正式引用路径保护(稳定编码 D) const noexcept {
    if (!有效(D)) return {新引用内容目标状态::定义不合法};
    auto 读 = 读取引用内容提议(D,true,true);
    return {读.判定.状态,std::move(读.正式定位),std::move(读.判定.完整保护组)};
}
bool 新_需求类::核同引用内容提议源(const 引用内容提议读取& 批) const {
    return 批.需求 && 需求提议源未变(批.源前提);
}
void 新_需求类::合并提议源前提(基础只读预期& out,const 基础只读预期& p) {
    out.节点组.insert(out.节点组.end(),p.节点组.begin(),p.节点组.end());
    out.字段集合组.insert(out.字段集合组.end(),p.字段集合组.begin(),p.字段集合组.end());
    out.外部关系集合组.insert(out.外部关系集合组.end(),p.外部关系集合组.begin(),p.外部关系集合组.end());
}
bool 新_需求类::核同提议源(const 提议源收集批* p) const {
    return !p || p->需求节点组.empty() || 需求提议源未变(p->前提);
}
bool 新_需求类::提议需求值相同(const std::optional<新需求信息>& a,
    const std::optional<新需求信息>& b,const 提议源收集批* p) noexcept {
    if(!a||!b)return a.has_value()==b.has_value();
    if(!p||!p->需求节点组.contains(a->节点))return a==b;
    const auto 内容=[](const 新需求信息& d) {
        return std::tie(d.节点,d.根角色,d.父需求节点,d.目标存在节点,d.目标,d.来源类型,d.来源承接节点,
            d.活动状态,d.服务要求确认组,d.服务需求取得执行节点,d.需求主体存在节点,d.执行域,
            d.认知来源,d.复合来源,d.首次接收认知来源,d.行动请求来源);
    };
    return 内容(*a)==内容(*b);
}
void 新_需求类::采集提议源需求本体保护(稳定编码 D,提议源收集批& 源,
    std::vector<基础联合节点快照>& 保护) const {
    std::lock_guard 锁(新需求互斥);
    const auto r=全局基础数据集.查询节点组完整结构({D});
    if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1);
    if(!r.节点组.front().快照)throw 新需求目标定义核验状态::前提已变化;
    const auto& raw=*r.节点组.front().快照;
    需求物理游标 c{raw.结构,{}};
    if(c.引用(节点类型字段,false)==需求节点类型
        &&c.数值(需求执行域字段,false)==static_cast<std::int64_t>(新需求执行域::自我执行)){
        合并提议源前提(源.前提,构造需求提议源前提(raw));源.需求节点组.insert(D);
    }else if(!并需求保护(保护,{raw}))throw 新需求目标定义核验状态::前提已变化;
}
std::optional<新需求信息> 新_需求类::读取提议源需求(稳定编码 D,提议源收集批& 源,
    std::vector<基础联合节点快照>& 保护,std::optional<新需求治理信息>* 治理输出) const try {
    std::lock_guard 锁(新需求互斥);
    if(!结构已初始化())return {};
    const auto r=全局基础数据集.查询节点组完整结构({D});
    if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1);
    if(!r.节点组.front().快照)return {};
    const auto& raw=*r.节点组.front().快照;
    const auto p=构造需求提议源前提(raw);
    const auto d=读取需求治理信息可抛内部(D,nullptr,&p,&保护);
    if(!d)return {};
    if(治理输出)*治理输出=d;
    if(!需求提议源未变(p))throw 新需求目标定义核验状态::前提已变化;
    if(d->执行域==新需求执行域::自我执行) {
        合并提议源前提(源.前提,p);源.需求节点组.insert(D);
    } else if(!并需求保护(保护,{raw}))throw 新需求目标定义核验状态::前提已变化;
    if(!d->完整目标||(d->执行域==新需求执行域::被认知&&d->信息完善阶段!=新需求信息完善阶段::已完善))return {};
    if(const auto R=读取唯一节点字段(D,复合分解来源字段)) {
        const auto record=全局基础数据集.查询节点组完整结构({*R});
        if(record.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        要求需求物理(record.状态==基础结构操作状态::已完成&&record.节点组.size()==1&&record.节点组.front().快照);
        if(!并需求保护(保护,{*record.节点组.front().快照}))throw 新需求目标定义核验状态::前提已变化;
    }
    return 投影完整需求(*d);
} catch(const 需求物理读取失败& e) {
    if(e.原因==基础结构操作状态::资源失败)throw std::bad_alloc{};
    throw;
}
新引用内容目标判定 新_需求类::求值引用内容条件目标(const 新需求完整目标& 目标) const noexcept {
    using S=新引用内容目标状态;
    try {
        if(!目标.目标.引用内容定位||!目标形状合法(目标.目标))
            return {S::定义不合法,{},{},{},{},{}};
        const 新引用内容目标读取接口* 端口=nullptr;
        {std::lock_guard 锁(新需求互斥);if(!结构已初始化())return {};端口=引用内容目标读取接口_;}
        if(!端口)return {};
        return 端口->求值引用内容目标(目标);
    }catch(const std::bad_alloc&){return {S::资源失败,{},{},{},{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"求值引用内容条件目标",L"锁外条件内容求值发生工程错误");}
}
新引用内容目标判定 新_需求类::求值指定需求内容目标(const 新需求完整目标& 目标) const noexcept {
    using S=新引用内容目标状态;
    try {
        if(!目标.目标.引用内容定位||!目标形状合法(目标.目标))
            return {S::定义不合法,{},{},{},{},{}};
        const 新引用内容目标读取接口* 端口=nullptr;
        {std::lock_guard 锁(新需求互斥);if(!结构已初始化())return {};端口=引用内容目标读取接口_;}
        if(!端口)return {};
        return 端口->求值指定需求内容(目标);
    }catch(const std::bad_alloc&){return {S::资源失败,{},{},{},{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"求值指定需求内容目标",L"锁外指定需求内容求值发生工程错误");}
}
thread_local int 引用内容建立失败行 = 0; // 诊断：引用内容需求建立返回“前提已变化”的行号
新需求建立结果 新_需求类::建立或取得组合发布需求内部(const 新普通需求建立请求& q,bool 允许任务子目标,
    const std::vector<基础联合节点快照>& 复合采用保护,const 基础只读预期* 源前提,
    const 新词典归类需求来源* 词典来源, const 新前置词条归类需求来源* 前置来源,
    bool 词条材料条件, const 同源自我需求发布材料* 同源) noexcept {
    using S=新需求操作状态;
    新需求建立结果 已成立前缀;
    const auto 保留前缀 = [&](S 状态) {
        return 新需求建立结果{状态, 已成立前缀.需求节点, 已成立前缀.需求列表项节点};
    };
    try {
        // CONCEPT-INFO-MEMBERSHIP §4.4：同一CAS出生路径也承接存在归属分解子需求（普通值目标）。
        const bool 归属分解=q.复合来源&&是存在归属分解(*q.复合来源);
        if(!q.目标.引用内容定位&&!归属分解&&!词典来源&&!前置来源&&!词条材料条件&&!同源)
            return {S::入口拒绝,{},{}};
        const bool 同源类型 = q.来源类型==新需求来源类型::同源对方需求;
        if(同源类型 != (同源!=nullptr)) return {S::入口拒绝,{},{}};
        if(同源 && (复合采用保护.empty() || q.来源承接节点 || q.复合来源 || 词典来源 || 前置来源
                || 词条材料条件 || q.目标.新增成员来源见证)) return {S::入口拒绝,{},{}};
        if (词条材料条件) {
            if (词典来源 || 前置来源 || q.复合来源 || q.目标.引用内容定位 || q.目标.新增成员来源见证
                || q.来源类型 != 新需求来源类型::任务子目标 || !允许任务子目标
                || q.目标.目标形式 != 新需求目标形式::值 || q.目标.取值位置 != 特征取值位置::当前值)
                return {S::入口拒绝, {}, {}};
            const auto 材料 = 特征概念服务_.读取当前先天特征类型槽(先天特征类型槽::词典材料);
            const auto 归类 = 特征概念服务_.读取当前先天特征类型槽(先天特征类型槽::概念名称挂接);
            if (材料.状态 == 特征概念规则状态::资源失败 || 归类.状态 == 特征概念规则状态::资源失败)
                return {S::资源失败, {}, {}};
            if (!材料.类型根 || !归类.类型根) return {S::目标内容依赖未就绪, {}, {}};
            if (q.目标.目标特征类型概念节点 != *材料.类型根 || q.目标.目标值域概念节点 != 材料.类型根)
                return {S::入口拒绝, {}, {}};
            const auto 父 = 获取需求(q.父需求节点);
            if (!父 || 父->目标存在节点 != q.目标存在节点
                || 父->目标.目标特征类型概念节点 != *归类.类型根) return {S::父需求不合法, {}, {}};
        }
        if (前置来源) {
            if (词典来源 || !前置归类来源形状合法(*前置来源) || q.目标.引用内容定位
                || q.复合来源 || q.目标.新增成员来源见证 || q.目标.目标形式 != 新需求目标形式::值
                || q.目标.取值位置 != 特征取值位置::历史不同值
                || q.来源类型 != 新需求来源类型::任务子目标 || !允许任务子目标
                || q.目标存在节点 != 前置来源->词条) return {S::入口拒绝, {}, {}};
            const auto 类型 = 特征概念服务_.读取当前先天特征类型槽(先天特征类型槽::概念名称挂接);
            if (类型.状态 == 特征概念规则状态::资源失败) return {S::资源失败, {}, {}};
            if (!类型.类型根) return {S::目标内容依赖未就绪, {}, {}};
            if (q.目标.目标特征类型概念节点 != *类型.类型根) return {S::入口拒绝, {}, {}};
        }
        if (词典来源) {
            if (q.目标.引用内容定位 || q.复合来源 || q.目标.新增成员来源见证
                || q.目标.目标形式 != 新需求目标形式::值
                || q.来源类型 != 新需求来源类型::任务子目标 || !允许任务子目标)
                return {S::入口拒绝, {}, {}};
            if (词典来源->用途 != 新词典归类需求来源用途::词条挂接
                && 词典来源->用途 != 新词典归类需求来源用途::中心词归类)
                return {S::入口拒绝, {}, {}};
            const auto 类型 = 特征概念服务_.读取当前先天特征类型槽(先天特征类型槽::概念名称挂接);
            if (类型.状态 == 特征概念规则状态::资源失败) return {S::资源失败, {}, {}};
            if (类型.状态 != 特征概念规则状态::已完成 || !类型.类型根)
                return {S::目标内容依赖未就绪, {}, {}};
            const auto 目标词条 = 词典来源->用途 == 新词典归类需求来源用途::词条挂接
                ? 词典来源->词条W : 词典来源->词条N;
            if (q.目标.目标特征类型概念节点 != *类型.类型根 || q.目标存在节点 != 目标词条)
                return {S::入口拒绝, {}, {}};
        }
        if(q.目标.引用内容定位&&q.目标.引用内容定位->正式内容路径.size()>1)return {S::目标内容未支持,{},{}};
        if(!目标形状合法(q.目标))return {S::目标形式不合法,{},{}};
        if(q.来源类型!=新需求来源类型::本能定义&&q.来源类型!=新需求来源类型::任务子目标&&!同源)
            return {S::入口拒绝,{},{}};
        if(q.来源类型==新需求来源类型::任务子目标&&(!允许任务子目标||!q.来源承接节点))return {S::任务来源未接通,{},{}};
        if(q.来源类型==新需求来源类型::本能定义&&(q.来源承接节点||q.复合来源))return {S::入口拒绝,{},{}};
        if(q.复合来源&&!归属分解&&复合采用保护.empty()&&!源前提)return {S::入口拒绝,{},{}};
        const 新引用内容目标读取接口* 端口=nullptr;
        {std::lock_guard 锁(新需求互斥);if(!结构已初始化())return {S::尚未初始化,{},{}};端口=引用内容目标读取接口_;}
        const bool 无引用普通目标 = 同源 && !q.目标.引用内容定位;
        if(!归属分解&&!词典来源&&!前置来源&&!词条材料条件&&!无引用普通目标&&!端口)
            return {S::目标内容依赖未就绪,{},{}};
        auto 定义=(归属分解 || 词典来源 || 前置来源 || 词条材料条件 || 无引用普通目标) ? 核验需求目标定义保护(q.目标,特征概念服务_,二次特征概念服务_)
            : 端口->核验引用内容目标定义保护({q.目标存在节点,q.目标});
        switch(定义.状态) {
        case 新需求目标定义核验状态::已完成:break;
        case 新需求目标定义核验状态::依赖未就绪:return {S::目标内容依赖未就绪,{},{}};
        case 新需求目标定义核验状态::未支持:return {S::目标内容未支持,{},{}};
        case 新需求目标定义核验状态::前提已变化:{引用内容建立失败行=__LINE__;return {S::前提已变化,{},{}};}
        case 新需求目标定义核验状态::资源失败:return {S::资源失败,{},{}};
        case 新需求目标定义核验状态::输入不合法:return {S::目标形式不合法,{},{}};
        default:要求需求物理(false);
        }
        std::lock_guard 锁(新需求互斥);
        // 快照保护核对已删除（2026-11-09用户裁决，以实时读取为准）。
        std::optional<关联检查离域通知> 词条出生通知;
        (void)复合采用保护;(void)源前提;
        const auto 父=读取需求治理信息(q.父需求节点);
        if(!父||父->执行域!=新需求执行域::自我执行||!父->完整目标)return {S::父需求不合法,{},{}};
        if(同源 && (父->需求主体存在节点!=同源->自我 || 父->活动状态!=新需求活动状态::活动))
            return {S::父需求不合法,{},{}};
        if(无引用普通目标) {
            const auto 服务根=读取需求治理信息(服务根需求节点);
            if(q.父需求节点!=服务要求结算需求_ || 父->父需求节点!=服务根需求节点
                    || !服务根 || 服务根->根角色!=新需求根角色::服务
                    || 服务根->需求主体存在节点!=同源->自我 || !服务根->完整目标)
                return {S::父需求不合法,{},{}};
        }
        if(归属分解) {
            const auto& 来源=*q.复合来源;
            if(!允许任务子目标||q.来源类型!=新需求来源类型::任务子目标||来源.父任务节点!=q.来源承接节点
                ||来源.父需求节点!=q.父需求节点||来源.父目标存在节点!=父->完整目标->目标存在节点
                ||来源.父目标!=父->完整目标->目标||来源.父目标.目标形式!=新需求目标形式::值
                ||!来源.父目标.目标值域概念节点||来源.子目标内容路径.empty()
                ||来源.子目标内容路径.back()!=q.目标.目标特征类型概念节点
                ||来源.子目标要求概念!=q.目标.目标值域概念节点
                ||来源.择一约束节点||来源.所选分支概念){引用内容建立失败行=__LINE__;return {S::前提已变化,{},{}};}
        } else if(q.复合来源) {
            const auto& 来源=*q.复合来源;
            if(!允许任务子目标||q.来源类型!=新需求来源类型::任务子目标||来源.父任务节点!=q.来源承接节点
                ||来源.父需求节点!=q.父需求节点||来源.父目标存在节点!=父->完整目标->目标存在节点
                ||来源.父目标!=父->完整目标->目标||!来源.父目标.引用内容定位
                ||来源.父目标.引用内容定位->引用需求节点!=q.目标.引用内容定位->引用需求节点
                ||来源.结构概念节点!=来源.父目标.目标值域概念节点
                ||来源.子目标内容路径!=q.目标.引用内容定位->正式内容路径
                ||来源.子目标要求概念!=q.目标.目标值域概念节点
                ||来源.择一约束节点.has_value()!=来源.所选分支概念.has_value()){引用内容建立失败行=__LINE__;return {S::前提已变化,{},{}};}
        }
        std::optional<新需求列表项信息> 列表;
        std::optional<稳定编码> 同源复用;
        for(const auto 节点:读取多节点字段(需求树根节点,需求列表项字段)) {
            const auto l=读取列表项信息(节点);要求需求物理(l.has_value());
            if(l->根角色||l->目标存在节点!=q.目标存在节点||!目标相同(l->目标,q.目标))continue;
            要求需求物理(!列表);列表=*l;
            for(const auto D:l->需求节点组) {
                const auto d=读取当前需求治理信息(D);要求需求物理(d.has_value());
                if(同源) {
                    const bool 是同源 = d->来源类型==新需求来源类型::同源对方需求
                        && d->同源原需求节点==同源->原需求;
                    if(d->父需求节点==q.父需求节点 && 是同源) {
                        if(同源复用) return {S::结构不一致,{},{}};
                        同源复用=D;
                    }
                    continue;
                }
                // 缺花括号修正：原写法缩进看似在if内，实际 return 无条件执行，使同列表项任一成员（含其它父需求的）被当作复用。
                if((词典来源 || 前置来源 || 词条材料条件 || d->活动状态!=新需求活动状态::失活)&&d->父需求节点==q.父需求节点
                    &&d->来源类型==q.来源类型&&d->来源承接节点==q.来源承接节点&&d->复合来源==q.复合来源) {
                    if (词典来源) {
                        已成立前缀 = {S::已复用, D, l->节点};
                        bool 已关联 = false;
                        const auto 记录 = 记录词典归类需求来源已核验(D, *词典来源, &已关联);
                        if (记录 != S::已修改 && 记录 != S::无变化) return 保留前缀(记录);
                        if (!已关联) return 保留前缀(S::前提已变化);
                    }
                    if (前置来源) {
                        已成立前缀 = {S::已复用, D, l->节点};
                        bool 已关联 = false;
                        const auto 记录 = 记录前置词条归类需求来源已核验(D, *前置来源, &已关联);
                        if (记录 != S::已修改 && 记录 != S::无变化) return 保留前缀(记录);
                        if (!已关联) return 保留前缀(S::前提已变化);
                    }
                    if (词条材料条件) 已成立前缀 = {S::已复用, D, l->节点};
                    const auto 承载=要求目标特征实例承载(D);
                    if(承载!=S::已修改&&承载!=S::无变化)return {承载,D,l->节点};
                    return {S::已复用,D,l->节点};
                }
            }
        }
        // 2026-11-09用户裁决：删除快照保护核对，以实时读取为准。目标定义只作合法性校验，不作提交预期；
        // 提交只对写入目标（父需求、被改权重的子需求、需求树根、列表项）做原子预期，防止并发写丢失或重复出生。
        基础节点组追加请求 请求;
        if(同源) {
            请求.预期联合节点组=复合采用保护;
            if(!并需求保护(请求.预期联合节点组,定义.完整保护)
                || !需求内容保护未变(请求.预期联合节点组)) return {S::前提已变化,{},{}};
            if(同源复用) {
                已成立前缀={S::已复用,同源复用,列表->节点};
                const auto 承载=要求目标特征实例承载(*同源复用);
                if(承载!=S::已修改&&承载!=S::无变化)return 保留前缀(承载);
                return 已成立前缀;
            }
        }
        std::set<稳定编码> 已见{q.父需求节点};
        auto 子关系=查询子需求关系(q.父需求节点);
        std::sort(子关系.begin(),子关系.end(),[](const auto& a,const auto& b){return a.目标节点<b.目标节点;});
        std::vector<新需求治理信息> 子需求;
        std::size_t 活动数=1;
        for(const auto& 关系:子关系) {
            const auto d=读取当前需求治理信息(关系.目标节点);要求需求物理(d&&d->父需求节点==q.父需求节点);
            子需求.push_back(*d);if(d->活动状态!=新需求活动状态::失活)++活动数;
        }
        const auto 份额=父->权重/static_cast<std::int64_t>(活动数);
        auto 余数=父->权重%static_cast<std::int64_t>(活动数);
        std::vector<需求权重修改项> 修改;
        for(const auto& 子:子需求) {
            要求需求物理(已见.insert(子.节点).second);
            const auto 权重=子.活动状态==新需求活动状态::失活 ? 0 : 份额+(余数>0 ? (--余数,1) : 0);
            要求需求物理(追加需求权重修改(子.节点,权重,修改)&&构建子树权重修改(需求目标读取上下文{特征服务_, 特征概念服务_}, 子.节点,权重,{},已见,修改));
        }
        for(const auto& 项:修改)请求.替换字段组.push_back({项.字段关系,基础值{项.新权重}});
        已见.insert(需求树根节点);if(列表)已见.insert(列表->节点);
        const auto 捕获=全局基础数据集.查询节点组完整结构({已见.begin(),已见.end()});
        if(捕获.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        要求需求物理(捕获.状态==基础结构操作状态::已完成&&捕获.节点组.size()==已见.size());
        for(const auto& 项:捕获.节点组) {
            if(!项.快照){引用内容建立失败行=__LINE__;return {S::前提已变化,{},{}};}
            if(!并需求保护(请求.预期联合节点组,{*项.快照})){引用内容建立失败行=__LINE__;return {S::前提已变化,{},{}};}
        }
        const auto 加目标=[&](std::vector<基础组内初始字段>& 字段,稳定编码 E,const 新需求目标定义& t) {
            字段.push_back({目标存在字段,E});字段.push_back({目标特征类型字段,t.目标特征类型概念节点});
            字段.push_back({目标形式字段,基础值{static_cast<std::int64_t>(t.目标形式)}});
            if(t.目标值域概念节点)字段.push_back({目标值域字段,*t.目标值域概念节点});
            if(t.目标比较关系概念节点)字段.push_back({目标比较关系字段,*t.目标比较关系概念节点});
            if(t.目标变化方向)字段.push_back({目标变化方向字段,基础值{static_cast<std::int64_t>(*t.目标变化方向)}});
            字段.push_back({目标取值位置字段,基础值{static_cast<std::int64_t>(t.取值位置)}});
            if(t.引用内容定位) {
                字段.push_back({引用内容需求字段,t.引用内容定位->引用需求节点});
                for(const auto FT:t.引用内容定位->正式内容路径)字段.push_back({引用内容路径字段,FT});
            }
        };
        基础组内新节点 新D;
        新D.字段组={{节点类型字段,需求节点类型},{需求主体字段,父->需求主体存在节点},
            {需求执行域字段,基础值{static_cast<std::int64_t>(新需求执行域::自我执行)}},
            {来源类型字段,基础值{static_cast<std::int64_t>(q.来源类型)}},
            {活动状态字段,基础值{static_cast<std::int64_t>(新需求活动状态::活动)}},
            {需求权重字段,基础值{份额+(余数>0 ? 1 : 0)}}};
        if(q.来源承接节点)新D.字段组.push_back({来源承接字段,*q.来源承接节点});
        if(同源)新D.字段组.push_back({同源原需求字段,同源->原需求});
        加目标(新D.字段组,q.目标存在节点,q.目标);请求.新节点组.push_back(std::move(新D));
        std::optional<std::size_t> 新列表;
        if(列表)请求.追加字段组.push_back({列表->节点,列表成员字段,基础组内节点引用{0}});
        else {
            新列表=请求.新节点组.size();基础组内新节点 l;
            l.字段组={{节点类型字段,需求列表项节点类型},{列表成员字段,基础组内节点引用{0}}};
            加目标(l.字段组,q.目标存在节点,q.目标);请求.新节点组.push_back(std::move(l));
            请求.追加字段组.push_back({需求树根节点,需求列表项字段,基础组内节点引用{*新列表}});
        }
        if(q.复合来源) {
            const auto& 来源=*q.复合来源;const auto 位置=请求.新节点组.size();基础组内新节点 记录;
            记录.字段组={{节点类型字段,复合分解来源类型},{复合父任务字段,来源.父任务节点},
                {复合父需求字段,来源.父需求节点},{复合结构概念字段,来源.结构概念节点},{复合子要求字段,来源.子目标要求概念}};
            加目标(记录.字段组,来源.父目标存在节点,来源.父目标);
            if(来源.择一约束节点)记录.字段组.push_back({复合择一约束字段,*来源.择一约束节点});
            if(来源.所选分支概念)记录.字段组.push_back({复合所选分支字段,*来源.所选分支概念});
            for(const auto FT:来源.子目标内容路径)记录.字段组.push_back({复合子路径字段,FT});
            请求.新节点组.push_back(std::move(记录));请求.新节点组[0].字段组.push_back({复合分解来源字段,基础组内节点引用{位置}});
        }
        if (词典来源) {
            const auto 位置 = 请求.新节点组.size();
            auto 记录 = 构造词典归类来源记录(*词典来源);
            for (const auto& 字段 : 记录.字段组)
                if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
                    请求.只读预期.节点组.push_back({*引用});
            请求.新节点组.push_back(std::move(记录));
            请求.新节点组[0].字段组.push_back({词典归类来源字段, 基础组内节点引用{位置}});
        }
        if (前置来源) {
            const auto 位置 = 请求.新节点组.size();
            auto 记录 = 构造前置归类来源记录(*前置来源);
            for (const auto& 字段 : 记录.字段组)
                if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
                    请求.只读预期.节点组.push_back({*引用});
            请求.新节点组.push_back(std::move(记录));
            请求.新节点组[0].字段组.push_back({前置归类来源字段, 基础组内节点引用{位置}});
        }
        请求.追加外部关系组.push_back({q.父需求节点,基础组内节点引用{0},基础外部关系类型::父子,需求父子关系角色});
        const auto 提交=全局基础数据集.原子追加节点组(请求);
        if(提交.状态==基础节点组追加状态::预期不符){引用内容建立失败行=__LINE__;return {S::前提已变化,{},{}};}
        if(提交.状态==基础节点组追加状态::资源失败)return {S::资源失败,{},{}};
        if ((词典来源 || 前置来源 || 词条材料条件 || 同源) && (提交.状态 == 基础节点组追加状态::节点不存在
            || 提交.状态 == 基础节点组追加状态::引用不存在)) return 保留前缀(S::前提已变化);
        要求需求物理(提交.状态==基础节点组追加状态::已完成&&提交.新节点组.size()==请求.新节点组.size());
        const auto D=提交.新节点组.front();
        const auto 列表节点=列表 ? std::optional{列表->节点} : std::optional{提交.新节点组[*新列表]};
        if (词典来源 || 前置来源 || 词条材料条件) {
            已成立前缀 = {S::已建立, D, 列表节点};
            词条出生通知.emplace(关联检查通知_);
        }
        std::optional<关联检查离域通知> 通知;
        if (!词典来源 && !前置来源 && !词条材料条件) {
            const auto 读回=读取需求治理信息(D);
            if(同源)已成立前缀={S::已建立,D,列表节点};
            // 旧引用内容分支维持原读回合同。
            if(!读回){引用内容建立失败行=__LINE__;return {S::前提已变化,D,列表节点};}
            要求需求物理(读回->完整目标==std::optional{新需求完整目标{q.目标存在节点,q.目标}}
                &&读回->复合来源==q.复合来源);
            if(同源)要求需求物理(读回->来源类型==q.来源类型 && 读回->同源原需求节点==同源->原需求
                && 读回->父需求节点==q.父需求节点 && 读回->需求主体存在节点==同源->自我);
            通知.emplace(关联检查通知_);
        }
        const auto 承载=要求目标特征实例承载(D);
        if(承载!=S::已修改&&承载!=S::无变化)return {承载,D,列表节点};
        return {S::已建立,D,列表节点};
    }catch(const std::bad_alloc&){return 保留前缀(S::资源失败);}
    catch(const std::length_error&){return 保留前缀(S::资源失败);}
    // 词典支在发表或命中复用后保留身份；旧分支仍保持原空前缀。
    catch(新需求目标定义核验状态 s){
        if(s==新需求目标定义核验状态::前提已变化){引用内容建立失败行=__LINE__;return 保留前缀(S::前提已变化);}
        if(s==新需求目标定义核验状态::依赖未就绪)return 保留前缀(S::目标内容依赖未就绪);
        if(s==新需求目标定义核验状态::资源失败)return 保留前缀(S::资源失败);
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立引用内容需求",L"新内容目标CAS建立收到未约定的目标核验状态");
    }
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return 保留前缀(S::资源失败);
        if(e.原因==基础结构操作状态::节点不存在){引用内容建立失败行=__LINE__;return 保留前缀(S::前提已变化);}
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立引用内容需求",L"新内容目标CAS建立物理结构损坏");
    }
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立引用内容需求",L"新内容目标CAS建立发生工程错误");}
}
// 实时合并（2026-11-09用户裁决，以实时读取为准）：同一节点后读取者取代先读取者。
void 实时并保护(std::vector<基础联合节点快照>& 保护,const std::vector<基础联合节点快照>& 组){
    for(const auto& 项:组){
        const auto 旧=std::find_if(保护.begin(),保护.end(),[&](const auto& x){return x.结构.节点.编码==项.结构.节点.编码;});
        if(旧==保护.end())保护.push_back(项);else *旧=项;
    }
}
#ifdef HY_EGO_DEBUG_LOG_SIMULATION_PROGRESS
#ifndef HY_前提诊断
#define HY_前提诊断(文件,行) do{try{(void)调试日志<调试切片::SIMULATION_PROGRESS>(L"前提已变化返回",文件,L"行="+std::to_wstring(行));}catch(...){}}while(0)
#endif
#else
#ifndef HY_前提诊断
#define HY_前提诊断(文件,行) ((void)0)
#endif
#endif
namespace {
constexpr auto 需求直接内容槽组=[] {
    using namespace 先天特征类型槽;
    return std::array{需求主体,需求执行域,需求目标存在,需求目标FT,需求目标形式,
        需求权重,需求活动,目标域,目标比较,目标方向,父需求,需求来源,需求根角色,理解来源,内容确认来源};
}();

// 仅在同一投影中共享先天登记遍历。每槽保留各自的状态、定义和联合保护。
auto 读取需求直接内容槽组(const 概念_特征类& 服务) {
    std::array<先天特征类型槽结果,需求直接内容槽组.size()> 结果{};
    服务.读取先天特征类型槽组(需求直接内容槽组,结果);
    return 结果;
}
}

新需求内容读取结果 新_需求类::读取被认知需求直接内容保护(
    稳定编码 D,稳定编码 E,const std::vector<稳定编码>& FT组) const noexcept {
    using S = 新需求内容读取状态;
    for (;;) {
        try {
            if (!有效(D) || !有效(E)) return {};
            std::set<稳定编码> 请求FT;
            for (const auto FT : FT组) if (!有效(FT) || !请求FT.insert(FT).second) return {};
            新需求治理信息 需求;
            std::vector<基础联合节点快照> 保护;
            {
                std::lock_guard 锁(新需求互斥);
                if (!结构已初始化()) return {S::依赖未就绪,{},{}};
                const auto 身份 = 读取需求节点引用身份(D);
                if (身份.状态 == 特征概念规则状态::值不存在) return {S::需求不存在,{},{}};
                if (身份.状态 == 特征概念规则状态::读取接口未装配) return {S::依赖未就绪,{},{}};
                if (身份.状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
                if (身份.状态 == 特征概念规则状态::前提已变化) throw 新需求目标定义核验状态::前提已变化;
                要求需求物理(身份.状态 == 特征概念规则状态::已完成 && 身份.身份 && !身份.身份保护.empty());
                保护 = 身份.身份保护;
                const auto 原D = std::find_if(保护.begin(),保护.end(),[&](const auto& 项) { return 项.结构.节点.编码 == D; });
                要求需求物理(原D != 保护.end());
                需求 = 解码需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},原D->结构);
                if (需求.需求主体存在节点 != E) return {S::主体不符,{},{}};
                if (需求.执行域 != 新需求执行域::被认知) return {S::非被认知需求,{},{}};
                要求需求物理(需求.已知目标 && 需求.信息完善阶段);
                要求需求物理(std::count_if(原D->入向字段组.begin(),原D->入向字段组.end(),[&](const auto& 项) {
                    return 项.所属节点 == 需求树根节点 && 项.字段节点 == 被认知需求登记字段;
                }) == 1);
            }
            // 只投影本轮D；来源字段保留原引用，不在纯读取中重做来源确认。
            std::map<稳定编码,std::uint32_t> FT映射;
            const auto 槽读=读取需求直接内容槽组(特征概念服务_);
            for (std::size_t i=0; i<槽读.size(); ++i) {
                const auto 槽=需求直接内容槽组[i];
                const auto& r=槽读[i];
                if (r.状态 == 特征概念规则状态::值不存在 || r.状态 == 特征概念规则状态::读取接口未装配)
                    return {S::依赖未就绪,{},{}};
                if (r.状态 == 特征概念规则状态::前提已变化) throw 新需求目标定义核验状态::前提已变化;
                if (r.状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
                要求需求物理(r.状态 == 特征概念规则状态::已完成 && r.类型根);
                要求需求物理(FT映射.emplace(*r.类型根,槽).second);
                实时并保护(保护,r.完整保护组);
            }
            for (const auto FT : FT组) if (!FT映射.contains(FT)) return {S::内容项未支持,{},{}};
            新被认知需求直接内容 输出{D,E,*需求.信息完善阶段,{}};
            for (const auto FT : FT组)
                输出.内容项组.push_back(投影需求内容(FT,FT映射.at(FT),需求,存在服务_,词条读取_,接收认知语言读取接口_));
            return {S::已读取,std::move(输出),std::move(保护)};
        } catch (新需求目标定义核验状态 状态) {
            if (状态 == 新需求目标定义核验状态::未支持) return {S::内容项未支持,{},{}};
            if (状态 == 新需求目标定义核验状态::依赖未就绪) return {S::依赖未就绪,{},{}};
            if (状态 == 新需求目标定义核验状态::资源失败) return {S::资源失败,{},{}};
            if (状态 != 新需求目标定义核验状态::前提已变化)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"需求直接内容读取",L"目标读取工程状态异常");
        } catch (const 需求物理读取失败& e) {
            if (e.原因 == 基础结构操作状态::资源失败) return {S::资源失败,{},{}};
            if (e.原因 != 基础结构操作状态::节点不存在)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"需求直接内容读取",L"正式需求物理结构损坏");
        } catch (const std::bad_alloc&) { return {S::资源失败,{},{}};
        } catch (const std::length_error&) { return {S::资源失败,{},{}};
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"需求直接内容读取",L"正式内容读取工程错误");
        }
        std::this_thread::yield();
    }
}
void 新_需求类::装配词条读取(const 新_词类& 词) noexcept {
    if(词条读取_ && 词条读取_ != &词)
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"装配需求词条读取",L"不能更换已装配的词条owner");
    词条读取_ = &词;
}
void 新_需求类::装配同窗需求目标读口(新同窗需求目标读口 读口) {
    同窗需求目标读口_ = std::move(读口);
}
void 新_需求类::装配场景后答目标读口(新场景后答目标读口 读口) {
    场景后答目标读口_ = std::move(读口);
}

void 新_需求类::装配同窗需求主体读口(新同窗需求主体读口 读口) {
    std::lock_guard 锁(新需求互斥);
    同窗需求主体读口_ = std::move(读口);
}

void 新_需求类::装配接收认知语言读取接口(const 新_语言类* 接口) noexcept {
    if(接口&&接收认知语言读取接口_&&接口!=接收认知语言读取接口_)
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"装配接收认知语言读取",L"不得替换已绑定语言事实对象");
    接收认知语言读取接口_=接口;
}
新被认知需求资格读取结果 新_需求类::读取被认知需求完整资格保护(
    稳定编码 D,稳定编码 H) const noexcept {
    using S=新被认知需求资格状态;
    try {
        const auto 信息=读取需求治理信息(D);
        if(!信息)return {S::需求不存在,{},{}};
        if(信息->需求主体存在节点!=H)return {S::主体不符,{},{}};
        if(信息->执行域!=新需求执行域::被认知)return {S::非被认知需求,{},{}};
        要求需求物理(!(信息->认知来源&&信息->首次接收认知来源));
        if(!信息->完整目标||(!信息->认知来源&&!信息->首次接收认知来源&&!信息->场景后答首次来源))
            return {S::内容待完善,{},{}};
        std::vector<基础联合节点快照> 保护;
        auto 种类=新被认知需求来源种类::首次接收认知;
        std::optional<新服务要求确认语义保护> 旧来源保护;
        if(信息->认知来源) {
            种类=新被认知需求来源种类::旧理解内容确认;
            auto 来源=准备服务要求确认语义保护(信息->认知来源->内容确认节点);
            switch(来源.状态) {
            case 新服务要求确认保护状态::需重新确认:return {S::需重新确认,{},{}};
            case 新服务要求确认保护状态::确认不存在:return {S::来源不符,{},{}};
            case 新服务要求确认保护状态::未装配:return {S::依赖未就绪,{},{}};
            case 新服务要求确认保护状态::前提已变化:return {S::前提已变化,{},{}};
            case 新服务要求确认保护状态::资源失败:return {S::资源失败,{},{}};
            default:要求需求物理(来源.状态==新服务要求确认保护状态::已准备&&来源.保护);
            }
            const auto& c=来源.保护->确认();
            if(c.确认节点!=信息->认知来源->内容确认节点||c.理解节点!=信息->认知来源->理解节点
                ||c.来源人类节点!=H||c.来源要求节点!=信息->认知来源->来源要求节点
                ||c.目标存在节点!=信息->完整目标->目标存在节点||c.目标!=信息->完整目标->目标)
                return {S::来源不符,{},{}};
            保护=来源.保护->预期节点组();旧来源保护=std::move(来源.保护);
        } else if (信息->场景后答首次来源) {
            const auto 版本=读取场景需求确认版本(D);
            if(!版本 || !版本->确认.value_or(false))return {S::内容待完善,{},{}};
            种类=新被认知需求来源种类::场景后答整条确认;
            保护=版本->保护;
        } else {
            const auto* 语言=接收认知语言读取接口_;
            if(!语言)return {S::依赖未就绪,{},{}};
            要求需求物理(信息->已知目标.has_value());
            const auto& 首次来源=信息->首次接收认知来源.value();
            const auto& 完整目标=*信息->完整目标;
            const auto& 目标=完整目标.目标;
            auto 原目标=*信息->已知目标;
            bool 方向来自答复=false;
            if (!信息->首次主体来源 && !信息->父需求节点 && 目标.目标形式==新需求目标形式::变化方向
                && 目标.目标变化方向 && 目标.取值位置==特征取值位置::当前值 && !目标.引用内容定位
                && !目标.目标值域概念节点 && !目标.目标比较关系概念节点
                && 首次来源.键.原文起点==0 && 首次来源.键.根出现路径.empty()) {
                using U=新语言含义采用状态;
                auto 原网=语言->读取接收需求含义(首次来源.键);
                if (原网.状态==U::资源失败) return {S::资源失败};
                if (原网.状态==U::前提已变化) return {S::前提已变化};
                if (原网.状态==U::已采用) {
                    要求需求物理(原网.信息 && !原网.完整保护.empty());
                    if (原网.信息->节点!=首次来源.采用含义节点 || 原网.信息->来源!=首次来源.键
                        || 原网.信息->说话者!=H) return {S::来源不符};
                    const auto 投影=语言->读取采用指定需求目标(首次来源.采用含义节点,首次来源.键,特征服务_);
                    if (投影.状态==U::资源失败) return {S::资源失败};
                    if (投影.状态==U::前提已变化 || 投影.状态==U::未找到) return {S::前提已变化};
                    if (投影.状态!=U::已采用) return {S::来源不符};
                    要求需求物理(投影.信息 && !投影.完整保护.empty());
                    const auto& P=*投影.信息;
                    if (P.采用含义节点!=首次来源.采用含义节点 || P.需求来源!=首次来源.键
                        || P.需求主体!=H || P.目标存在!=完整目标.目标存在节点
                        || P.目标特征类型!=目标.目标特征类型概念节点 || P.准确整数
                        || P.区间下界 || P.区间上界 || P.单位) return {S::来源不符};
                    if (P.方向) {
                        if (信息->目标形式内容来源) return {S::来源不符};
                    } else {
                        保护=std::move(原网.完整保护);
                        if (!并需求保护(保护,投影.完整保护)) return {S::前提已变化};
                        原目标={P.目标存在,P.目标特征类型};
                        方向来自答复=true;
                    }
                } else if (原网.状态!=U::未找到) {
                    return {S::来源不符};
                }
            }
            auto 来源=读取接收认知需求来源保护(*语言,特征服务_,首次来源,H,原目标,
                !方向来自答复,信息->首次主体来源);
            if(来源.状态==新需求操作状态::前提已变化)return {S::前提已变化,{},{}};
            if(来源.状态==新需求操作状态::资源失败)return {S::资源失败,{},{}};
            if(来源.状态==新需求操作状态::尚未初始化||来源.状态==新需求操作状态::目标内容依赖未就绪)
                return {S::依赖未就绪,{},{}};
            if(来源.状态!=新需求操作状态::已找到)return {S::来源不符,{},{}};
            if (方向来自答复) {
                if (!并需求保护(保护,来源.完整保护)) return {S::前提已变化};
                if (!信息->目标形式内容来源) return {S::来源不符};
                const auto A=*信息->目标形式内容来源;
                const auto 采用=语言->按答案节点读取提问回答(A);
                using L=新语言分界工程状态;
                if (采用.状态==L::资源失败) return {S::资源失败};
                if (采用.状态==L::未初始化) return {S::依赖未就绪};
                if (采用.状态==L::未找到 || 采用.状态==L::材料未就绪
                    || 采用.状态==L::前提已变化) return {S::前提已变化};
                if (采用.状态!=L::已完成) return {S::来源不符};
                要求需求物理(采用.信息 && !采用.信息->答复.完整保护.empty());
                const auto& 答复=采用.信息->答复;
                if (答复.节点!=A) return {S::来源不符};

                const auto 栏=特征概念服务_.读取先天特征类型槽(先天特征类型槽::目标方向);
                using F=特征概念规则状态;
                if (栏.状态==F::资源失败) return {S::资源失败};
                if (栏.状态==F::前提已变化) return {S::前提已变化};
                if (栏.状态==F::读取接口未装配 || 栏.状态==F::值不存在) return {S::依赖未就绪};
                要求需求物理(栏.状态==F::已完成 && 栏.类型根 && !栏.完整保护组.empty());
                const auto 先天=存在概念服务_.读取先天需求任务方法概念();
                using C=正式结构操作状态;
                if (先天.状态==C::前提已变化) return {S::前提已变化};
                if (先天.状态==C::依赖未就绪 || 先天.状态==C::未找到) return {S::依赖未就绪};
                要求需求物理(先天.状态==C::已读取 && 先天.信息);
                const auto& 支持=先天.信息->子类与支持定义;
                const auto 范围=std::ranges::find_if(支持,[](const auto& 项){return 项.first==414;});
                if (范围==支持.end()) return {S::依赖未就绪};
                const auto 域=存在概念服务_.读取正式结构概念保护(范围->second);
                if (域.状态==C::前提已变化) return {S::前提已变化};
                if (域.状态==C::依赖未就绪 || 域.状态==C::未找到) return {S::依赖未就绪};
                要求需求物理(域.状态==C::已读取 && 域.信息 && !域.完整保护组.empty());
                const auto* 枚举=std::get_if<基础范围概念定义>(&域.信息->定义);
                constexpr std::array 方向成员{
                    static_cast<std::int64_t>(新需求变化方向::增加),
                    static_cast<std::int64_t>(新需求变化方向::减少)};
                要求需求物理(枚举 && 枚举->原语==基础概念原语::I64有限枚举
                    && std::ranges::is_permutation(枚举->整数参数,方向成员));

                const auto Q=采用.信息->补问需求;
                const auto 保护读取=读取来源准备单需求治理保护(Q,{});
                const auto& 补问=std::get<来源准备单需求治理保护结果>(保护读取);
                using Q状态=来源准备治理读取状态;
                if (补问.状态==Q状态::资源失败) return {S::资源失败};
                if (补问.状态==Q状态::前提已变化 || 补问.状态==Q状态::需求不存在) return {S::前提已变化};
                if (补问.状态==Q状态::尚未初始化 || 补问.状态==Q状态::依赖未就绪) return {S::依赖未就绪};
                要求需求物理(补问.状态==Q状态::已读取 && 补问.信息 && !补问.完整保护.empty());
                if (补问.信息->节点!=Q || !是补问需求形状(*补问.信息)
                    || 补问.信息->完整目标->目标.引用内容定位!=新需求引用内容定位{D,{*栏.类型根}}
                    || 补问.信息->完整目标->目标.目标值域概念节点!=范围->second
                    || 补问.信息->补问答案!=新补问需求答案{A,新补问答案来源::消息转换})
                    return {S::来源不符};
                const auto 成员=读取补问单选成员(答复,D,*栏.类型根,范围->second);
                if (!成员 || 转换目标变化方向(*成员)!=目标.目标变化方向) return {S::来源不符};

                const auto 定义=核验需求目标定义保护(目标,特征概念服务_,二次特征概念服务_);
                using N=新需求目标定义核验状态;
                if (定义.状态==N::资源失败) return {S::资源失败};
                if (定义.状态==N::前提已变化) return {S::前提已变化};
                if (定义.状态==N::依赖未就绪) return {S::依赖未就绪};
                要求需求物理(定义.状态!=N::内部不一致);
                if (定义.状态!=N::已完成) return {S::来源不符};
                要求需求物理(!定义.完整保护.empty());
                if (!并需求保护(保护,答复.完整保护) || !并需求保护(保护,补问.完整保护)
                    || !并需求保护(保护,栏.完整保护组) || !并需求保护(保护,域.完整保护组)
                    || !并需求保护(保护,定义.完整保护)) return {S::前提已变化};
            } else {
                保护=std::move(来源.完整保护);
            }
            const auto 同源=查询接收认知来源需求(*信息->首次接收认知来源,*语言,特征服务_);
            if(同源.状态==新需求操作状态::资源失败)return {S::资源失败,{},{}};
            if(同源.状态==新需求操作状态::前提已变化)return {S::前提已变化,{},{}};
            if(同源.状态==新需求操作状态::尚未初始化)return {S::依赖未就绪,{},{}};
            if(同源.状态!=新需求操作状态::已找到||!同源.信息||同源.信息->节点!=D)
                return {S::来源不符,{},{}};
            if(!并需求保护(保护,同源.完整保护))return {S::前提已变化,{},{}};
        }
        const auto 概念=存在概念服务_.读取引用内容筹办概念();
        if(概念.状态==正式结构操作状态::前提已变化)return {S::前提已变化,{},{}};
        if(概念.状态==正式结构操作状态::依赖未就绪||概念.状态==正式结构操作状态::未找到)
            return {S::依赖未就绪,{},{}};
        要求需求物理(概念.状态==正式结构操作状态::已读取&&概念.信息);
        if(!并需求保护(保护,概念.完整保护组))return {S::前提已变化,{},{}};
        const auto 内容=判定被认知需求内容保护(D,H,概念.信息->完整被认知需求);
        switch(内容.状态) {
        case 新引用内容目标状态::未满足:case 新引用内容目标状态::分支待定:return {S::内容待完善,{},{}};
        case 新引用内容目标状态::引用前提已变化:return {S::前提已变化,{},{}};
        case 新引用内容目标状态::资源失败:return {S::资源失败,{},{}};
        case 新引用内容目标状态::依赖未就绪:case 新引用内容目标状态::未支持:
        case 新引用内容目标状态::定义不合法:return {S::依赖未就绪,{},{}};
        default:要求需求物理(内容.状态==新引用内容目标状态::已满足);
        }
        if(!并需求保护(保护,内容.完整保护组)||读取需求治理信息(D)!=信息
            ||!需求内容保护未变(保护))return {S::前提已变化,{},{}};
        return {S::已读取,新被认知需求完整资格{*信息,种类},std::move(保护)};
    }catch(新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::依赖未就绪)return {S::依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{}};
    }catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取被认知需求资格",L"完整资格读取工程错误");}
}
新需求内容判定结果 新_需求类::判定被认知需求内容保护(
    稳定编码 D,稳定编码 E,稳定编码 C,const std::vector<稳定编码>& 正式内容路径) const noexcept {
    for (;;) {
        const auto 读取本轮 = [&]() -> 新需求内容判定结果 {
    using S=新引用内容目标状态;using F=正式内容符合状态;
    try {
        if(!有效(D)||!有效(E)||!有效(C))return {S::定义不合法,{},{},{}};
        if(正式内容路径.size()>1)return {S::未支持,{},{},{}};
        const auto 定义=存在概念服务_.读取正式结构概念保护(C);
        if(定义.状态==正式结构操作状态::依赖未就绪)return {};
        if(定义.状态==正式结构操作状态::前提已变化)return {S::引用前提已变化,{},{},{}};
        if(定义.状态==正式结构操作状态::未找到||定义.状态==正式结构操作状态::输入拒绝)
            return {S::定义不合法,{},{},{}};
        要求需求物理(定义.状态==正式结构操作状态::已读取&&定义.信息&&!定义.完整保护组.empty());
        if((!std::holds_alternative<基础范围概念定义>(定义.信息->定义)
                &&!std::holds_alternative<信息结构概念定义>(定义.信息->定义))
            ||(正式内容路径.empty()&&!std::holds_alternative<信息结构概念定义>(定义.信息->定义)))
            return {S::定义不合法,{},{},{}};
        auto 保护=定义.完整保护组;
        std::vector<稳定编码> FT组;
        if(!正式内容路径.empty())FT组=正式内容路径;
        else for (const auto& r:读取需求直接内容槽组(特征概念服务_)) {
            if(r.状态==特征概念规则状态::前提已变化)return {S::引用前提已变化,{},{},{}};
            if(r.状态==特征概念规则状态::资源失败)return {S::资源失败,{},{},{}};
            if(!r.类型根)return {};
            实时并保护(保护,r.完整保护组);
            FT组.push_back(*r.类型根);
        }
        const auto 内容=读取被认知需求直接内容保护(D,E,FT组);
        if(内容.状态==新需求内容读取状态::资源失败)return {S::资源失败,{},{},{}};
        if(内容.状态==新需求内容读取状态::依赖未就绪)return {};
        if(内容.状态==新需求内容读取状态::内容项未支持)return {S::未支持,{},{},{}};
        if(内容.状态==新需求内容读取状态::输入不合法)return {S::定义不合法,{},{},{}};
#ifdef HY_EGO_DEBUG_LOG_SIMULATION_PROGRESS
        if(内容.状态!=新需求内容读取状态::已读取||!内容.信息)
            try{(void)调试日志<调试切片::SIMULATION_PROGRESS>(L"被认知需求内容判定",L"读取未成功",
                L"D="+std::to_wstring(D.值)+L" E="+std::to_wstring(E.值)+L" 状态="+std::to_wstring(static_cast<int>(内容.状态)));}catch(...){}
#endif
        if(内容.状态==新需求内容读取状态::前提已变化)return {S::引用前提已变化,{},{},{}};
        if(内容.状态!=新需求内容读取状态::已读取||!内容.信息)return {S::定义不合法,{},{},{}};
        实时并保护(保护,内容.完整保护组);
        std::map<稳定编码,正式内容值> 值组;
        for(const auto& 项:内容.信息->内容项组)
            if(!值组.emplace(项.特征类型,项.内容).second)
                throw std::runtime_error("成功读取的正式内容包含重复特征类型");
        bool 身份依赖未就绪=false;
        const 正式引用身份核验器 身份=[&](基础概念原语 p,const auto& 数值,const auto& 引用参数,const 正式内容值& v)->正式内容符合结果 {
            if(v.种类==正式内容值种类::I64数值)return {F::不符合,{}};
            const auto 节点=std::get<稳定编码>(*v.值);
            if(p==基础概念原语::合法存在) {
                if(v.种类!=正式内容值种类::存在引用)return {F::不符合,{}};
                const auto r=存在服务_.读取存在身份保护(节点);
                if(r.前提已变化)return {F::前提已变化,{}};
                if(r.状态==基础结构操作状态::资源失败)return {F::资源失败,{}};
                if(r.状态!=基础结构操作状态::已完成&&r.状态!=基础结构操作状态::节点不存在&&r.状态!=基础结构操作状态::入口拒绝)
                    throw std::runtime_error("内容存在范围身份reader工程失败");
                if(r.状态==基础结构操作状态::已完成&&!r.信息)throw std::runtime_error("内容存在范围成功缺身份");
                return {r.信息 ? F::符合 : F::不符合,r.预期节点组};
            }
            if(p==基础概念原语::具名领域身份&&数值.size()==1) {
                if (数值.front() == 16) {
                    if (v.种类 != 正式内容值种类::词条引用) return {F::不符合,{}};
                    if (!词条读取_) { 身份依赖未就绪 = true; return {F::未支持,{}}; }
                    const auto w = 词条读取_->读取词条特征信息(节点);
                    if (w.状态 == 新词条查询状态::资源失败) return {F::资源失败,{}};
                    if (w.状态 == 新词条查询状态::未找到 || w.状态 == 新词条查询状态::输入不合法)
                        return {F::不符合,{}};
                    if (w.状态 != 新词条查询状态::已找到 || !w.信息)
                        throw std::runtime_error("word identity predicate read failed");
                    return {F::符合,{}};
                }
                if (数值.front() == 18) {
                    if (v.种类 != 正式内容值种类::信息对象引用) return {F::不符合,{}};
                    const auto 身份 = 新_语言类::取得分界稳定身份读取接口().读取信息对象身份(节点);
                    if (身份.状态 == 新信息对象身份读取状态::资源失败) return {F::资源失败,{}};
                    if (身份.状态 == 新信息对象身份读取状态::依赖未就绪) {
                        身份依赖未就绪 = true;
                        return {F::未支持,{}};
                    }
                    return {身份.状态 == 新信息对象身份读取状态::已读取 ? F::符合 : F::不符合,{}};
                }
                if(数值.front()==2||数值.front()==3) {
                    const auto 种类=数值.front()==2 ? 正式内容值种类::语言理解引用 : 正式内容值种类::内容确认引用;
                    const bool 同来源=v.种类==种类&&std::any_of(值组.begin(),值组.end(),[&](const auto& x){return x.second.种类==种类&&x.second.值==v.值;});
                    return {同来源 ? F::符合 : F::不符合,内容.完整保护组};
                }
                if(数值.front()==15&&v.种类==正式内容值种类::需求引用) {
                    const auto r=读取需求节点引用身份(节点);
                    if(r.状态==特征概念规则状态::资源失败)return {F::资源失败,{}};
                    if(r.状态==特征概念规则状态::前提已变化)return {F::前提已变化,{}};
                    if(r.状态==特征概念规则状态::读取接口未装配){身份依赖未就绪=true;return {F::未支持,{}};}
                    if(r.状态!=特征概念规则状态::已完成&&r.状态!=特征概念规则状态::值不存在)
                        throw std::runtime_error("具名需求范围身份reader工程失败");
                    return {r.身份 ? F::符合 : F::不符合,r.身份保护};
                }
                return {F::未支持,{}};
            }
            if (p == 基础概念原语::词条同键) {
                if (v.种类 != 正式内容值种类::词条引用) return {F::不符合,{}};
                if (!数值.empty() || 引用参数.size() != 1)
                    throw std::logic_error("demand word key primitive arguments invalid");
                if (!词条读取_) { 身份依赖未就绪 = true; return {F::未支持,{}}; }
                const auto a = 词条读取_->获取词条(节点);
                const auto b = 词条读取_->获取词条(引用参数.front());
                if (a.状态 == 新词条查询状态::资源失败 || b.状态 == 新词条查询状态::资源失败)
                    return {F::资源失败,{}};
                if (b.状态 == 新词条查询状态::未找到) return {F::不适用,{}};
                if (a.状态 == 新词条查询状态::未找到) return {F::不符合,{}};
                if (a.状态 != 新词条查询状态::已找到 || !a.信息
                    || b.状态 != 新词条查询状态::已找到 || !b.信息)
                    throw std::logic_error("demand word key identity unreadable");
                const bool same = a.信息->语言节点 == b.信息->语言节点
                    && a.信息->规范化合同节点 == b.信息->规范化合同节点
                    && a.信息->规范化词面 == b.信息->规范化词面;
                return {same ? F::符合 : F::不符合,{}};
            }
            if(p==基础概念原语::正式信息身份)return {F::符合,内容.完整保护组};
            if(v.种类!=正式内容值种类::概念引用)return {F::不符合,{}};
            if(p==基础概念原语::合法FT根||p==基础概念原语::合法特征概念) {
                const auto r=特征概念服务_.读取特征概念定义保护(节点);
                if(r.前提已变化)return {F::前提已变化,{}};
                if(r.状态==基础结构操作状态::资源失败)return {F::资源失败,{}};
                if(r.状态!=基础结构操作状态::已完成&&r.状态!=基础结构操作状态::节点不存在&&r.状态!=基础结构操作状态::入口拒绝)
                    throw std::runtime_error("内容特征范围定义reader工程失败");
                if(r.状态==基础结构操作状态::已完成&&!r.信息)throw std::runtime_error("内容特征范围成功缺定义");
                return {r.信息&&(p!=基础概念原语::合法FT根||r.信息->实例所属特征类型==节点) ? F::符合 : F::不符合,r.预期节点组};
            }
            if(p==基础概念原语::合法比较关系) {
                const auto r=二次特征概念服务_.读取二次特征定义保护(节点);
                if(r.前提已变化)return {F::前提已变化,{}};
                if(r.状态==基础结构操作状态::资源失败)return {F::资源失败,{}};
                if(r.状态!=基础结构操作状态::已完成&&r.状态!=基础结构操作状态::节点不存在&&r.状态!=基础结构操作状态::入口拒绝)
                    throw std::runtime_error("内容比较范围定义reader工程失败");
                if(r.状态==基础结构操作状态::已完成&&!r.信息)throw std::runtime_error("内容比较范围成功缺定义");
                return {r.信息 ? F::符合 : F::不符合,r.预期节点组};
            }
            if(p==基础概念原语::正式概念身份) {
                const 正式概念身份读取接口* 提供者[]{&特征概念服务_,&二次特征概念服务_,&存在概念服务_};
                for(const auto* owner:提供者) {
                    const auto r=owner->读取正式概念身份保护(节点);
                    if(r.状态==正式概念读取状态::前提已变化)return {F::前提已变化,{}};
                    if(r.状态==正式概念读取状态::依赖未就绪){身份依赖未就绪=true;return {F::未支持,{}};}
                    if(r.身份)return {F::符合,r.身份->完整保护组};
                }
                return {F::不符合,{}};
            }
            return {F::未支持,{}};
        };
        const 正式直接内容读取器 读=[&](稳定编码 实例,稳定编码 FT) {
            if(实例!=D)throw std::runtime_error("结构判定器切换了需求实例");
            const auto 项=值组.find(FT);
            if(项==值组.end())throw F::未支持;
            return 项->second;
        };
        const 正式关联约束核验器 关联=[&](稳定编码 实例,const 结构约束定义& r)->正式内容符合结果 {
            if(实例!=D)throw std::runtime_error("关联判定器切换了需求实例");
            if(r.原语!=结构约束原语::域属于FT&&r.原语!=结构约束原语::比较适用于目标)return {F::未支持,{}};
            // 只能复用同D读取器已经核验的正式801/802语义，不能把任意FT组合判通过。
            const auto 槽FT=[&](std::uint32_t 槽)->稳定编码 {
                const auto v=特征概念服务_.读取先天特征类型槽(槽);
                if(v.状态==特征概念规则状态::前提已变化)throw F::前提已变化;
                if(v.状态==特征概念规则状态::资源失败)throw F::资源失败;
                if(!v.类型根)throw F::未支持;
                if(!并需求保护(保护,v.完整保护组))throw F::前提已变化;
                return *v.类型根;
            };
            const std::vector<稳定编码> 预期 = r.原语==结构约束原语::域属于FT
 ? std::vector<稳定编码>{槽FT(先天特征类型槽::目标域),槽FT(先天特征类型槽::需求目标FT)}
                : std::vector<稳定编码>{槽FT(先天特征类型槽::目标比较),槽FT(先天特征类型槽::需求目标FT),槽FT(先天特征类型槽::目标域)};
            if(r.项目FT组!=预期||!r.整数参数.empty()||!r.引用参数.empty())return {F::未支持,{}};
            for(const auto FT:r.项目FT组) {
                const auto 值=读(D,FT);if(值.状态==正式内容值状态::当前未知)return {F::当前未知,{}};
                if(值.状态==正式内容值状态::不适用)return {F::不符合,{}};
            }
            // 同D的完整typed读取已核FC/FT/RC及U/C关联，不能跨D拼齐。
            return {F::符合,内容.完整保护组};
        };
        新需求内容判定结果 输出;
        F 判定=F::未支持;
        if(正式内容路径.empty()) {
            auto r=存在概念服务_.判定正式结构内容(C,D,读,身份,关联);
            判定=r.状态;输出.必要项目组=std::move(r.项目组);输出.分支组=std::move(r.分支组);
            实时并保护(保护,r.完整保护组);
        } else {
            auto r=存在概念服务_.比较正式内容范围(C,读(D,正式内容路径.front()),身份);
            判定=r.状态;输出.必要项目组.push_back({正式内容路径.front(),C,判定});
            实时并保护(保护,r.完整保护组);
        }
        if(判定==F::资源失败)return {S::资源失败,{},{},{}};
        if(判定==F::前提已变化)return {S::引用前提已变化,{},{},{}};
        输出.状态=判定==F::符合 ? S::已满足 : 判定==F::未支持 ? S::未支持 : S::未满足;
        if(身份依赖未就绪)输出.状态=S::依赖未就绪;
        if(std::any_of(输出.分支组.begin(),输出.分支组.end(),[](const auto& x){return x.状态==F::当前未知;}))输出.状态=S::分支待定;
        输出.完整保护组=std::move(保护);return 输出;
    }catch(F 状态) {
        if(状态==F::前提已变化)return {S::引用前提已变化,{},{},{}};
        if(状态==F::资源失败)return {S::资源失败,{},{},{}};
        要求需求物理(状态==F::未支持);return {S::未支持,{},{},{}};
    }catch(const std::bad_alloc&){return {S::资源失败,{},{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"需求纯内容判定",L"正式内容判定工程错误");}

        };
        auto 本轮 = 读取本轮();
        if (本轮.状态 != 新引用内容目标状态::引用前提已变化) return 本轮;
        std::this_thread::yield();
    }
}

bool 需求属于被认知需求(const 新需求治理信息& 需求) noexcept {
    return 需求.执行域==新需求执行域::被认知;
}
std::optional<bool> 需求属于补问需求(const 新需求治理信息& 需求,
    const std::function<std::optional<新需求执行域>(稳定编码)>& 读取被引用需求执行域) {
    if(需求.执行域!=新需求执行域::自我执行||需求.来源类型!=std::optional{新需求来源类型::任务子目标}
        ||!需求.完整目标||!需求.完整目标->目标.引用内容定位
        ||需求.完整目标->目标.引用内容定位->正式内容路径.size()!=1)return false;
    const auto 域=读取被引用需求执行域(需求.完整目标->目标.引用内容定位->引用需求节点);
    if(!域)return std::nullopt;
    return *域==新需求执行域::被认知;
}
namespace {
enum class 先天需求范围种类 : std::uint8_t { 根=1, 补问需求, 被认知需求 };
std::optional<稳定编码> 先天定义槽节点(const 先天信息概念组& 组,std::uint32_t 槽) {
    for(const auto& [s,n]:组.子类与支持定义)if(s==槽)return n;
    return std::nullopt;
}
std::optional<先天需求范围种类> 识别先天需求范围(const 先天信息概念组& 组,稳定编码 C) {
    if(C==组.需求)return 先天需求范围种类::根;
    if(先天定义槽节点(组,233)==std::optional{C})return 先天需求范围种类::补问需求;
    if(先天定义槽节点(组,208)==std::optional{C})return 先天需求范围种类::被认知需求;
    return std::nullopt;
}
}

正式信息参数读取结果 新_需求类::读取正式信息参数保护(
    稳定编码 D,稳定编码 C) const noexcept {
    return 读取正式信息参数保护(D,C,{},nullptr,{});
}

正式信息参数读取结果 新_需求类::读取正式信息参数保护(
    稳定编码 首项,稳定编码 指定范围,稳定编码 次项,正式信息参数读取结果* 次项输出,std::stop_token 停止) const noexcept {
    for (;;) {
        const auto 读取本轮 = [&]() -> 正式信息参数读取结果 {
    using S=正式信息参数读取状态;
    try {
        // 范围身份只由概念owner出具；不把其它正式结构一概解释成需求。
        const auto 先天=存在概念服务_.读取先天需求任务方法概念();
        if(先天.状态==正式结构操作状态::依赖未就绪||先天.状态==正式结构操作状态::未找到)
            return {S::依赖未就绪,{},{}};
        if(先天.状态==正式结构操作状态::前提已变化)return {S::前提已变化,{},{}};
        要求需求物理(先天.状态==正式结构操作状态::已读取&&先天.信息);
        const auto C=次项输出 ? 先天.信息->需求 : 指定范围;
        if(次项输出)要求需求物理(有效(C));
        if(停止.stop_requested())return {S::前提已变化,{},{}};
        // 方案D：参数范围可为需求根或先天下位概念“补问需求”“被认知需求”；归属按事实判定。
        const auto 范围种类=识别先天需求范围(*先天.信息,C);
        if(!范围种类)return {S::范围未支持,{},{}};
        const auto 范围=存在概念服务_.读取正式概念身份保护(C);
        if(范围.状态==正式概念读取状态::依赖未就绪)return {S::依赖未就绪,{},{}};
        if(范围.状态==正式概念读取状态::前提已变化)return {S::前提已变化,{},{}};
        要求需求物理(范围.状态==正式概念读取状态::已读取&&范围.身份
            &&范围.身份->概念节点==C&&!范围.身份->完整保护组.empty());
        std::optional<decltype(读取需求直接内容槽组(特征概念服务_))> 本轮槽;
        const auto 投影单项=[&](稳定编码 D)->正式信息参数读取结果 {
        if(!有效(D))return {S::信息不存在,{},{}};
        std::vector<基础联合节点快照> 保护=范围.身份->完整保护组;
        std::vector<基础联合节点快照> 解码保护;
        正式参数承接读据 承接读据;
        新需求治理信息 需求;
        {
            std::lock_guard 锁(新需求互斥);
            if(!结构已初始化())return {S::依赖未就绪,{},{}};
            const auto 当前=全局基础数据集.查询节点组完整结构({D});
            if(当前.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(当前.状态==基础结构操作状态::节点不存在)return {S::信息不存在,{},{}};
            要求需求物理(当前.状态==基础结构操作状态::已完成&&当前.节点组.size()==1
                &&当前.节点组.front().查询节点==D);
            if(!当前.节点组.front().快照)return {S::信息不存在,{},{}};
            auto 原D=*当前.节点组.front().快照;
            // 仅识别本owner的类型字段。普通存在等异类节点没有需求成功载荷。
            const auto 类型=std::find_if(原D.结构.字段组.begin(),原D.结构.字段组.end(),[](const auto& 项){
                const auto* 值=std::get_if<稳定编码>(&项.内容);
                return 项.字段节点==节点类型字段&&值&&*值==需求节点类型;
            });
            if(类型==原D.结构.字段组.end())return {S::信息不存在,{},{}};
            const auto 身份=读取需求节点引用身份内部(D, &承接读据);
            if(身份.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
            if(身份.状态==特征概念规则状态::读取接口未装配)return {S::依赖未就绪,{},{}};
            if(身份.状态==特征概念规则状态::值不存在)return {S::信息不存在,{},{}};
            if(身份.状态==特征概念规则状态::前提已变化)return {S::前提已变化,{},{}};
            要求需求物理(身份.状态==特征概念规则状态::已完成&&身份.身份
                &&身份.身份->需求节点==D&&!身份.身份保护.empty());
            const auto 身份D=std::find_if(身份.身份保护.begin(),身份.身份保护.end(),[&](const auto& 项){return 项.结构.节点.编码==D;});
            要求需求物理(身份D!=身份.身份保护.end());
            原D=*身份D;
            实时并保护(保护,身份.身份保护);
            const auto 有复合来源 = std::ranges::any_of(原D.结构.字段组, [](const auto& 项) {
                return 项.字段节点 == 复合分解来源字段;
            });
            需求 = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_},
                原D.结构, false, 有复合来源 ? &解码保护 : nullptr);
            if(需求.完整目标&&需求.完整目标->目标.新增成员来源见证)return {S::范围未支持,{},{}};
            if(*范围种类==先天需求范围种类::被认知需求&&!需求属于被认知需求(需求))
                return {S::范围未支持,{},{}};
            if(*范围种类==先天需求范围种类::补问需求) {
                // 按被引用需求当前执行域判断范围。
                const auto 属于=需求属于补问需求(需求,[&](稳定编码 被引用)->std::optional<新需求执行域> {
                    const auto 被引用需求=读取需求治理信息可抛内部(被引用);
                    if(!被引用需求)return std::nullopt;
                    return 被引用需求->执行域;
                });
                if(!属于)return {S::范围未支持,{},{}};
                if(!*属于)return {S::范围未支持,{},{}};
            }
            if(需求.执行域==新需求执行域::自我执行) {
                // 只保护本需求明确引用的节点；不解析其它owner私有字段或伪造确认来源。
                std::set<稳定编码> 引用组{需求树根节点};
                for (const auto& 项 : 原D.结构.字段组) {
                    const auto* 引用 = std::get_if<稳定编码>(&项.内容);
                    if (!引用 || (项.字段节点 == 来源承接字段 && 承接读据.仅身份父任务 == *引用))
                        continue;
                    引用组.insert(*引用);
                }
                if(需求.父需求节点)引用组.insert(*需求.父需求节点);
                const auto 引用=全局基础数据集.查询节点组完整结构({引用组.begin(),引用组.end()});
                if(引用.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
                要求需求物理(引用.状态==基础结构操作状态::已完成&&引用.节点组.size()==引用组.size());
                std::vector<基础联合节点快照> 引用保护;
                for(const auto& 项:引用.节点组) {
                    if(!项.快照)return {S::前提已变化,{},{}};
                    要求需求物理(项.查询节点==项.快照->结构.节点.编码);
                    引用保护.push_back(*项.快照);
                }
                实时并保护(保护,引用保护);
            }
        }
        // 需求锁外取得本次FT及其它owner材料，不追加旧快照全集比较。
        const auto& 槽组=需求直接内容槽组;
        std::vector<稳定编码> FT组;
        std::set<稳定编码> 已读FT;
        if(!本轮槽)本轮槽.emplace(读取需求直接内容槽组(特征概念服务_));
        for(const auto& FT:*本轮槽) {
            if(FT.状态==特征概念规则状态::值不存在||FT.状态==特征概念规则状态::读取接口未装配)
                return {S::依赖未就绪,{},{}};
            if(FT.状态==特征概念规则状态::前提已变化)return {S::前提已变化,{},{}};
            if(FT.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
            要求需求物理(FT.状态==特征概念规则状态::已完成&&FT.类型根&&!FT.完整保护组.empty());
            要求需求物理(已读FT.insert(*FT.类型根).second);
            FT组.push_back(*FT.类型根);
            实时并保护(保护,FT.完整保护组);
        }
        正式信息参数投影 输出{D,C,{}};
        // 直接内容和引用概念语义使用同一轮治理投影，不能再调用会独立重读D的入口。
        std::optional<需求目标分类> 本次目标读取;
        for(std::size_t i=0;i<FT组.size();++i)
            输出.直接内容组.push_back(投影需求内容(FT组[i],槽组[i],需求,存在服务_,词条读取_,
                接收认知语言读取接口_,&本次目标读取));
        const auto 语义状态=采集正式需求引用语义(需求,存在服务_,词条读取_,
            接收认知语言读取接口_,本次目标读取,特征概念服务_,二次特征概念服务_,输出,保护);
        if(语义状态==新需求操作状态::目标内容未支持)return {S::范围未支持,{},{}};
        if(语义状态==新需求操作状态::前提已变化)return {S::前提已变化,{},{}};
        if(语义状态==新需求操作状态::资源失败)return {S::资源失败,{},{}};
        if(语义状态==新需求操作状态::尚未初始化
            ||语义状态==新需求操作状态::目标内容依赖未就绪)return {S::依赖未就绪,{},{}};
        要求需求物理(语义状态==新需求操作状态::已找到);
        if (!并需求保护(保护, 解码保护) || !并需求保护(保护, 承接读据.分类保护))
            return {S::前提已变化, {}, {}};

        return {S::已读取,std::move(输出),std::move(保护)};
        };
        auto 首=投影单项(首项);
        if(次项输出 && 首.状态==S::已读取) {
            if(停止.stop_requested())return {S::前提已变化,{},{}};
            auto 次=投影单项(次项);
            if(次.状态!=S::已读取)return 次;
            *次项输出=std::move(次);
        }
        return 首;
    }catch(新需求目标定义核验状态 状态) {
        if(状态==新需求目标定义核验状态::未支持)return {S::范围未支持,{},{}};
        if(状态==新需求目标定义核验状态::前提已变化)return {S::前提已变化,{},{}};
        if(状态==新需求目标定义核验状态::依赖未就绪)return {S::依赖未就绪,{},{}};
        if(状态==新需求目标定义核验状态::资源失败)return {S::资源失败,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"正式信息参数读取",L"需求保护工程状态异常");
    }catch(const 需求物理读取失败& 错误) {
        if(错误.原因==基础结构操作状态::节点不存在)return {S::前提已变化,{},{}};
        if(错误.原因==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"正式信息参数读取",L"需求物理结构损坏");
    }catch(const std::bad_alloc&) {return {S::资源失败,{},{}};}
    catch(const std::exception& 错误) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"正式信息参数读取",L"需求参数读取工程错误",错误.what());
    }catch(...) {工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"正式信息参数读取",L"未知工程错误");}

        };
        auto 本轮 = 读取本轮();
        if (次项输出 || 本轮.状态 != 正式信息参数读取状态::前提已变化) return 本轮;
        std::this_thread::yield();
    }
}

新接收认知需求读取结果 新_需求类::查询接收认知来源需求(const 新接收认知来源键& K) const noexcept {
    using S=新需求操作状态;
    try {
        std::lock_guard lock(新需求互斥);
        if(!结构仍存在())return {S::尚未初始化,{},{}};
        if(!有效(K.接收消息节点)||K.原文起点!=0||K.原文终点==0||!K.根出现路径.empty())return {S::认知来源不合法,{},{}};
        return 查询接收认知来源需求已加锁(K,{});
    }catch(新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::目标内容依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{}};}
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        if(e.原因==基础结构操作状态::节点不存在)return {S::前提已变化,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取接收认知需求",L"首次接收来源需求结构损坏");}
    catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取接收认知需求",L"首次接收来源需求读取发生工程故障");}
}

新接收认知需求读取结果 新_需求类::查询接收认知来源需求已加锁(
    const 新接收认知来源键& K,const std::vector<基础联合节点快照>& 来源保护) const {
        using S=新需求操作状态;
        std::vector<基础联合节点快照> protect=来源保护;
        const auto capture=[&](稳定编码 id) {
            const auto r=全局基础数据集.查询节点组完整结构({id});
            if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1);
            if(!r.节点组.front().快照)throw 新需求目标定义核验状态::前提已变化;
            const auto n=*r.节点组.front().快照;
            if(!并需求保护(protect,{n}))throw 新需求目标定义核验状态::前提已变化;
            return n;
        };
        (void)capture(需求树根节点);
        std::optional<新需求治理信息> result;
        std::vector<新接收认知来源键> seen;
        for(const auto id:读取多节点字段(需求树根节点,被认知需求登记字段)) {
            const auto n=capture(id);
            (void)投影需求目标实例(需求目标读取上下文{特征服务_,特征概念服务_},n.结构,&protect);
            const auto d=解码需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},n.结构);
            要求需求物理(d.执行域==新需求执行域::被认知);
            if(!d.首次接收认知来源)continue;
            const auto& key=d.首次接收认知来源->键;
            要求需求物理(std::find(seen.begin(),seen.end(),key)==seen.end());seen.push_back(key);
            if(key==K)result=d;
        }
        if(!需求内容保护未变(protect))return {S::前提已变化,{},{}};
        return {result ? S::已找到 : S::需求不存在,std::move(result),std::move(protect)};
}

namespace {
struct 接收认知来源身份 final {
    稳定编码 节点, 说话者节点;
    新接收认知来源键 来源;
};
struct 接收认知来源读回 final {
    新语言含义采用状态 状态;
    std::optional<接收认知来源身份> 信息;
    std::vector<基础联合节点快照> 完整保护;
    bool 关系根=false;
};

接收认知来源读回 读接收认知来源(const 新_语言类& 语言, const 新_特征类& 特征,
    const 新接收认知来源& 来源) {
    using S=新语言含义采用状态;
    if(来源.键.原文起点==0 && 来源.键.根出现路径.empty()) {
        auto 网=语言.读取接收需求含义(来源.键);
        if(网.状态==S::已采用) {
            if(!网.信息 || 网.信息->节点!=来源.采用含义节点) return {S::来源冲突};
            return {网.状态,接收认知来源身份{网.信息->节点,网.信息->说话者,网.信息->来源},
                std::move(网.完整保护),true};
        }
        if(网.状态!=S::未找到) return {网.状态};
    }
    auto 原=语言.读取采用含义(来源.采用含义节点,特征);
    接收认知来源读回 结果{原.状态,{},std::move(原.完整保护),false};
    if(原.信息) 结果.信息=接收认知来源身份{原.信息->节点,原.信息->说话者节点,原.信息->来源};
    return 结果;
}
}

新接收认知需求读取结果 新_需求类::查询接收认知来源需求(const 新接收认知来源& 来源,
    const 新_语言类& 语言,const 新_特征类& 特征) const noexcept {
    using S=新需求操作状态;
    try {
        if(!有效(来源.采用含义节点))return {S::认知来源不合法,{},{}};
        const auto U=读接收认知来源(语言,特征,来源);
        if(U.状态==新语言含义采用状态::资源失败)return {S::资源失败,{},{}};
        if(U.状态==新语言含义采用状态::前提已变化)return {S::前提已变化,{},{}};
        if(U.状态!=新语言含义采用状态::已采用&&U.状态!=新语言含义采用状态::精确重复)
            return {S::认知来源不合法,{},{}};
        要求需求物理(U.信息&&!U.完整保护.empty());
        if(U.信息->节点!=来源.采用含义节点||U.信息->来源.接收消息节点!=来源.键.接收消息节点)
            return {S::同来源目标冲突,{},{}};
        const auto P=语言.读取采用指定需求目标(来源.采用含义节点,来源.键,特征);
        if(P.状态==新语言含义采用状态::资源失败)return {S::资源失败,{},{}};
        if(P.状态==新语言含义采用状态::前提已变化)return {S::前提已变化,{},{}};
        if(P.状态!=新语言含义采用状态::已采用&&P.状态!=新语言含义采用状态::精确重复)
            return {S::认知来源不合法,{},{}};
        要求需求物理(P.信息&&!P.完整保护.empty());
        if(P.信息->需求来源!=来源.键||P.信息->采用含义节点!=来源.采用含义节点
            ||P.信息->需求主体!=U.信息->说话者节点)return {S::同来源目标冲突,{},{}};
        auto 保护=U.完整保护;
        if(!并需求保护(保护,P.完整保护))return {S::前提已变化,{},{}};
        新接收认知需求读取结果 result;
        {
            std::lock_guard 锁(新需求互斥);
            if(!结构仍存在())return {S::尚未初始化,{},{}};
            result=查询接收认知来源需求已加锁(来源.键,保护);
        }
        if(result.状态==S::已找到) {
            要求需求物理(result.信息.has_value());
            if(result.信息->首次接收认知来源!=std::optional{来源}
                ||(!result.信息->首次主体来源 && result.信息->需求主体存在节点!=P.信息->需求主体))
                return {S::同来源目标冲突,{},{}};
            if (result.信息->首次主体来源) {
                if (!同窗需求主体读口_) return {S::尚未初始化,{},{}};
                const auto 主体 = 同窗需求主体读口_(来源.键.接收消息节点,result.信息->首次主体来源);
                if (主体.状态!=S::已找到) return {主体.状态,{},{}};
                if (主体.主体!=result.信息->需求主体存在节点) return {S::同来源目标冲突,{},{}};
                if (!并需求保护(result.完整保护,主体.完整保护) || !需求内容保护未变(result.完整保护))
                    return {S::前提已变化,{},{}};
                if (result.信息->已知目标 && result.信息->已知目标->目标存在节点
                    && result.信息->已知目标->目标存在节点 != P.信息->目标存在) {
                    if (!同窗需求目标读口_) return {S::目标内容依赖未就绪,{},{}};
                    const auto 目标 = 同窗需求目标读口_(来源.键.接收消息节点,P.信息->目标存在,
                        *result.信息->已知目标->目标存在节点,*result.信息->首次主体来源);
                    if (目标.状态 != S::已找到) return {目标.状态,{},{}};
                    if (目标.完整保护.empty() || !并需求保护(result.完整保护,目标.完整保护)
                        || !需求内容保护未变(result.完整保护)) return {S::前提已变化,{},{}};
                }
            }
        }
        return result;
    }catch(新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::目标内容依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{}};}
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        if(e.原因==基础结构操作状态::节点不存在)return {S::前提已变化,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取接收认知需求",L"首次接收来源需求结构损坏");}
    catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取接收认知需求",L"首次接收来源需求读取发生工程故障");}
}

新接收认知需求读取结果 新_需求类::读取同源对方原需求(
    const 新接收认知来源& 来源, 稳定编码 原节点, 稳定编码 自我,
    const 新_语言类& 语言, const 新_特征类& 特征) const {
    using S=新需求操作状态;
    using L=新语言含义采用状态;
    if(!有效(原节点)||!有效(自我))return {S::入口拒绝,{},{}};
    // 只接受正式陈述。不得把行动请求或其它目标投影当作普通同源陈述。
    const auto 含义=语言.读取接收需求含义(来源.键);
    if(含义.状态==L::资源失败)return {S::资源失败,{},{}};
    if(含义.状态==L::前提已变化)return {S::前提已变化,{},{}};
    if(含义.状态!=L::已采用||!含义.信息||含义.完整保护.empty())
        return {S::认知来源不合法,{},{}};
    const auto& 陈述=*含义.信息;
    if(陈述.节点!=来源.采用含义节点||陈述.来源!=来源.键||陈述.受话者!=自我
            ||陈述.说话者==自我||陈述.网.根.has_value()==false
            ||陈述.网.根.value().表达用途!=新表达用途::陈述)
        return {S::认知来源不合法,{},{}};
    auto 原需求=查询接收认知来源需求(来源,语言,特征);
    if(原需求.状态!=S::已找到)return 原需求;
    if(!原需求.信息||原需求.信息->节点!=原节点||原需求.完整保护.empty()
            ||!需求属于被认知需求(*原需求.信息)||原需求.信息->需求主体存在节点==自我
            ||原需求.信息->首次接收认知来源!=来源||!原需求.信息->已知目标)
        return {S::同来源目标冲突,{},{}};
    if(!并需求保护(原需求.完整保护,含义.完整保护)||!需求内容保护未变(原需求.完整保护))
        return {S::前提已变化,{},{}};
    return 原需求;
}

新需求建立结果 新_需求类::建立或取得同源自我需求(const 新接收认知来源& 来源,
    稳定编码 原节点, 稳定编码 自我, 稳定编码 父需求,
    const 新_语言类& 语言, const 新_特征类& 特征,
    const std::optional<新需求目标定义>& 完善目标,
    const std::vector<基础联合节点快照>& 父治理保护, std::optional<稳定编码> 父任务) noexcept {
    using S=新需求操作状态;
    try {
        const auto 含有父依据=[&](稳定编码 编码) {
            return std::any_of(父治理保护.begin(),父治理保护.end(),[&](const auto& 节点) {
                return 节点.结构.节点.编码==编码;
            });
        };
        if(!有效(父需求) || (完善目标 && (!父任务 || !有效(*父任务)
                || !含有父依据(父需求) || !含有父依据(*父任务))))
            return {S::父需求不合法,{},{}};
        auto 原需求=读取同源对方原需求(来源,原节点,自我,语言,特征);
        if(原需求.状态!=S::已找到)return {原需求.状态,{},{}};
        if(!并需求保护(原需求.完整保护,父治理保护))return {S::前提已变化,{},{}};
        const auto& 原=*原需求.信息;
        新普通需求建立请求 请求;
        请求.父需求节点=父需求;
        请求.来源类型=新需求来源类型::同源对方需求;
        if(完善目标) {
            if(原.完整目标||原.信息完善阶段!=新需求信息完善阶段::待完善)
                return {S::前提已变化,{},{}};
            if(!完善目标->引用内容定位 || 完善目标->引用内容定位->引用需求节点!=原节点
                    || !完善目标->引用内容定位->正式内容路径.empty()
                    || 完善目标->取值位置!=特征取值位置::当前值)
                return {S::目标形式不合法,{},{}};
            const auto 内容=存在概念服务_.读取引用内容筹办概念();
            if(内容.状态==正式结构操作状态::前提已变化)return {S::前提已变化,{},{}};
            if(内容.状态==正式结构操作状态::依赖未就绪||内容.状态==正式结构操作状态::未找到)
                return {S::目标内容依赖未就绪,{},{}};
            要求需求物理(内容.状态==正式结构操作状态::已读取 && 内容.信息);
            if(完善目标->目标值域概念节点!=内容.信息->完整被认知需求)
                return {S::目标值域不合法,{},{}};
            if(!并需求保护(原需求.完整保护,内容.完整保护组))return {S::前提已变化,{},{}};
            请求.目标存在节点=原.需求主体存在节点;
            请求.目标=*完善目标;
        } else {
            if(!原.完整目标)return {S::目标形式不合法,{},{}};
            请求.目标存在节点=原.完整目标->目标存在节点;
            请求.目标=原.完整目标->目标;
            const auto 父链=全局基础数据集.查询节点组完整结构({父需求,服务根需求节点});
            if(父链.状态==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
            if(父链.状态!=基础结构操作状态::已完成 || 父链.节点组.size()!=2
                    || !父链.节点组[0].快照 || !父链.节点组[1].快照)
                return {S::父需求不合法,{},{}};
            if(!并需求保护(原需求.完整保护,{*父链.节点组[0].快照,*父链.节点组[1].快照}))
                return {S::前提已变化,{},{}};
        }
        const 同源自我需求发布材料 同源{原节点,自我};
        return 建立或取得组合发布需求内部(请求,false,原需求.完整保护,nullptr,nullptr,nullptr,false,&同源);
    }catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立同源自我需求",L"同源材料核验工程错误");}
}

新接收认知需求读取结果 新_需求类::读取同源自我需求来源(
    稳定编码 自我需求, const 新_语言类& 语言, const 新_特征类& 特征) const noexcept {
    using S=新需求操作状态;
    try {
        const auto 捕获=全局基础数据集.查询节点组完整结构({自我需求});
        if(捕获.状态==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        if(捕获.状态!=基础结构操作状态::已完成||捕获.节点组.size()!=1
                ||!捕获.节点组.front().快照)return {S::需求不存在,{},{}};
        const auto D=读取需求治理信息(自我需求);
        if(!D||!D->完整目标||!D->同源原需求节点||!D->父需求节点
                ||D->来源类型!=新需求来源类型::同源对方需求)
            return {S::认知来源不合法,{},{}};
        const auto 原=读取需求治理信息(*D->同源原需求节点);
        if(!原||!原->首次接收认知来源)return {S::认知来源不合法,{},{}};
        auto 读回=读取同源对方原需求(*原->首次接收认知来源,*D->同源原需求节点,
            D->需求主体存在节点,语言,特征);
        if(读回.状态!=S::已找到)return 读回;
        const auto& 定位=D->完整目标->目标.引用内容定位;
        if(定位 ? D->完整目标->目标存在节点!=读回.信息->需求主体存在节点
                : D->完整目标!=读回.信息->完整目标) return {S::同来源目标冲突,{},{}};
        if(!并需求保护(读回.完整保护,{*捕获.节点组.front().快照})
                ||!需求内容保护未变(读回.完整保护))return {S::前提已变化,{},{}};
        return 读回;
    }catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取同源自我需求",L"同源正式来源读回工程错误");}
}

新_需求类::接收认知来源保护结果 新_需求类::读取接收认知需求来源保护(
    const 新_语言类& language,const 新_特征类& features,const 新接收认知来源& 来源,
    稳定编码 预期主体,const 新部分服务要求目标& 已知目标,bool 已发表,
    const std::optional<新同窗需求主体来源>& 首次主体来源) const {
    using S=新需求操作状态;
        // 跨owner读取必须在需求锁外完成；完整U及目标定义读集进入最终追加CAS。
        const auto U=读接收认知来源(language,features,来源);
        const auto state=[](新语言含义采用状态 s) {
            if(s==新语言含义采用状态::前提已变化)return S::前提已变化;
            if(s==新语言含义采用状态::资源失败)return S::资源失败;
            if(s==新语言含义采用状态::来源冲突)return S::同来源目标冲突;
            if(s==新语言含义采用状态::未找到)return S::前提已变化;
            return S::认知来源不合法;
        };
        if(U.状态!=新语言含义采用状态::已采用&&U.状态!=新语言含义采用状态::精确重复)return {state(U.状态),{}};
        要求需求物理(U.信息&& !U.完整保护.empty());
        if(U.信息->节点!=来源.采用含义节点||U.信息->来源.接收消息节点!=来源.键.接收消息节点)return {S::同来源目标冲突,{}};
        const auto P=language.读取采用指定需求目标(来源.采用含义节点,来源.键,features);
        if(P.状态!=新语言含义采用状态::已采用&&P.状态!=新语言含义采用状态::精确重复)return {state(P.状态),{}};
        要求需求物理(P.信息&&!P.完整保护.empty());const auto& p=*P.信息;
        const auto full=投影已知需求目标(已知目标);
        if(!部分需求目标形状合法(已知目标)||p.采用含义节点!=来源.采用含义节点||p.需求来源!=来源.键||!有效(p.需求主体)
            ||p.需求主体!=U.信息->说话者节点||(!首次主体来源 && p.需求主体!=预期主体)
            ||!已知目标.目标存在节点||已知目标.目标特征类型概念节点!=p.目标特征类型)return {S::同来源目标冲突,{}};
        std::vector<基础联合节点快照> protect=U.完整保护;
        if(!并需求保护(protect,P.完整保护))return {S::前提已变化,{}};
        if (已知目标.目标存在节点 != p.目标存在) {
            if (!首次主体来源 || *已知目标.目标存在节点 != 预期主体)
                return {S::同来源目标冲突,{}};
            if (!同窗需求目标读口_) return {S::目标内容依赖未就绪,{}};
            const auto 对应 = 同窗需求目标读口_(来源.键.接收消息节点,p.目标存在,
                *已知目标.目标存在节点,*首次主体来源);
            if (对应.状态 != S::已找到) return {对应.状态,{}};
            if (对应.完整保护.empty() || !并需求保护(protect,对应.完整保护))
                return {S::前提已变化,{}};
        }
        if (首次主体来源) {
            if (!同窗需求主体读口_) return {S::目标内容依赖未就绪,{}};
            const auto 主体 = 同窗需求主体读口_(来源.键.接收消息节点,首次主体来源);
            if (主体.状态 != S::已找到) return {主体.状态,{}};
            if (主体.主体 != 预期主体) return {S::同来源目标冲突,{}};
            const auto request = language.读取采用行动请求保护(来源.采用含义节点,主体.自我,features,存在服务_);
            if (request.状态 == 新语言含义采用状态::资源失败) return {S::资源失败,{}};
            if (request.状态 == 新语言含义采用状态::前提已变化) return {S::前提已变化,{}};
            if (request.状态 != 新语言含义采用状态::已采用 || !request.信息
                || request.信息->说话者H != p.需求主体 || request.信息->需求来源 != 来源.键)
                return {S::认知来源不合法,{}};
            if (!并需求保护(protect,主体.完整保护) || !并需求保护(protect,request.完整保护))
                return {S::前提已变化,{}};
        }
        const auto FT=特征概念服务_.读取特征概念定义保护(p.目标特征类型);
        const auto add=[&](const auto& r) {
            if(r.前提已变化)throw 新需求目标定义核验状态::前提已变化;
            if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(r.状态==基础结构操作状态::入口拒绝||r.状态==基础结构操作状态::节点不存在)return false;
            要求需求物理(r.状态==基础结构操作状态::已完成&&r.信息&&!r.预期节点组.empty());
            if(!并需求保护(protect,r.预期节点组))throw 新需求目标定义核验状态::前提已变化;
            return true;
        };
        if(!add(FT)||FT.信息->实例所属特征类型!=p.目标特征类型)return {S::目标特征类型不合法,{}};
        if(U.关系根 && !p.方向 && !已知目标.目标值域概念节点 && !已知目标.目标比较关系概念节点) {
            if(已知目标.目标变化方向 || 已知目标.取值位置!=特征取值位置::当前值
                || (已知目标.目标形式 && (已知目标.目标形式!=新需求目标形式::值 || !p.准确整数)))
                return {S::同来源目标冲突,{}};
            if(!需求内容保护未变(protect)) return {S::前提已变化,{}};
            return {S::已找到,std::move(protect)};
        }
        const bool 仅特征 = !p.方向 && !p.准确整数 && !p.区间下界 && !p.区间上界;
        if (仅特征) {
            if (p.单位 || 已知目标.取值位置 != 特征取值位置::当前值)
                return {S::同来源目标冲突,{}};
            if (已发表) {
                if (!full) return {S::目标形式不合法,{}};
                const auto 定义 = 核验需求目标定义保护(full->目标,特征概念服务_,二次特征概念服务_);
                using N = 新需求目标定义核验状态;
                if (定义.状态 == N::前提已变化) return {S::前提已变化,{}};
                if (定义.状态 == N::资源失败) return {S::资源失败,{}};
                if (定义.状态 == N::依赖未就绪) return {S::目标内容依赖未就绪,{}};
                if (定义.状态 == N::内部不一致) throw std::logic_error("completed demand target definition corrupt");
                if (定义.状态 != N::已完成) return {S::同来源目标冲突,{}};
                if (!并需求保护(protect,定义.完整保护)) return {S::前提已变化,{}};
            } else if (已知目标.目标形式 || 已知目标.目标值域概念节点
                || 已知目标.目标比较关系概念节点 || 已知目标.目标变化方向) {
                return {S::同来源目标冲突,{}};
            }
            if (!需求内容保护未变(protect)) return {S::前提已变化,{}};
            return {S::已找到,std::move(protect)};
        }
        if (!full) return {S::目标形式不合法,{}};
        const auto& ft=FT.信息->定义;
        if(ft.材料类型!=特征概念材料物理类型::I64标量)return {S::目标特征类型不合法,{}};
        if(p.方向) {
            const auto expected = *p.方向 == 新语言知识特征方向::增加 ? 新需求变化方向::增加 : 新需求变化方向::减少;
            if(p.准确整数||p.区间下界||p.区间上界||full->目标.目标形式!=新需求目标形式::变化方向
                ||full->目标.目标变化方向!=std::optional{expected}||p.单位)return {S::目标方向不合法,{}};
        } else {
            if(full->目标.目标形式!=新需求目标形式::值||!full->目标.目标值域概念节点
                ||!full->目标.目标比较关系概念节点)return {S::目标形式不合法,{}};
            const auto D=特征概念服务_.读取特征概念定义保护(*full->目标.目标值域概念节点);
            const auto C=二次特征概念服务_.读取二次特征定义保护(*full->目标.目标比较关系概念节点);
            if(!add(D))return {S::目标值域不合法,{}};
            if(!add(C))return {S::比较关系不合法,{}};
            const auto& domain=D.信息->定义;
            const auto* intervals=std::get_if<std::vector<特征概念I64闭区间>>(&domain.值域);
            if(domain.材料类型!=ft.材料类型
                ||D.信息->实例所属特征类型!=p.目标特征类型||domain.单位!=ft.单位||p.单位!=ft.单位
                ||domain.比较规则!=ft.比较规则||domain.聚合规则!=ft.聚合规则
                ||!intervals||intervals->size()!=1)return {S::目标值域不合法,{}};
            const auto& interval=intervals->front();
            if(std::holds_alternative<特征概念I64已知值集>(ft.值域)) {
                using M=特征概念规则状态;
                if(!p.准确整数 || p.区间下界 || p.区间上界 || interval.下界!=interval.上界
                    || *p.准确整数!=std::to_string(interval.下界))return {S::目标值域不合法,{}};
                const auto 成员=读取首次需求开放单点准入(特征概念服务_,
                    p.目标特征类型,interval.下界,p.单位);
                if(成员.状态==M::资源失败)return {S::资源失败,{}};
                if(成员.状态==M::前提已变化)return {S::前提已变化,{}};
                if(成员.状态==M::材料类型不相容)return {S::目标值域不合法,{}};
                if(成员.状态!=M::已完成 || !成员.成员状态)
                    throw std::logic_error("received demand open set membership is not readable");
                if(成员.成员状态==I64已知值成员状态::未覆盖)return {S::目标内容依赖未就绪,{}};
                if(成员.成员状态==I64已知值成员状态::父域明确排除)return {S::目标值域不合法,{}};
                if(!并需求保护(protect,成员.保护组))return {S::前提已变化,{}};
            } else {
                const auto range=特征概念服务_.比较值域(ft.材料类型,domain.值域,ft.值域);
                if(range.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
                if(range.状态!=特征概念规则状态::已完成||!range.关系
                    ||(*range.关系!=特征概念值域关系::相等&&*range.关系!=特征概念值域关系::右包含左))return {S::目标值域不合法,{}};
            }
            if(p.准确整数) {
                if(p.区间下界||p.区间上界||*p.准确整数!=std::to_string(interval.下界)
                    ||interval.下界!=interval.上界)return {S::目标值域不合法,{}};
            } else if(!p.区间下界||!p.区间上界||*p.区间下界!=std::to_string(interval.下界)
                ||*p.区间上界!=std::to_string(interval.上界))return {S::目标值域不合法,{}};
            const std::vector<二次特征概念输入定义> inputs{
                {0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,p.目标特征类型},
                {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,p.目标特征类型}};
            const auto& comparison=*C.信息;
            if(comparison.算法!=二次特征算法::有向特征差值||comparison.输入定义组!=inputs
                ||comparison.参照特征概念节点!=full->目标.目标值域概念节点
                ||std::find(comparison.结果域种类组.begin(),comparison.结果域种类组.end(),二次特征结果域种类::包含于参照值域)==comparison.结果域种类组.end())return {S::比较关系不合法,{}};
        }
    if(!需求内容保护未变(protect))return {S::前提已变化,{}};
    return {S::已找到,std::move(protect)};
}
namespace {
std::vector<std::uint64_t> 场景需求确认内容(const 新需求治理信息& D) {
    if (!D.场景后答首次来源 || !D.完整目标 || D.执行域!=新需求执行域::被认知
        || D.信息完善阶段!=新需求信息完善阶段::已完善) return {};
    const auto& T = *D.完整目标;
    const auto& A = T.目标;
    if (A.目标形式!=新需求目标形式::值 || !A.目标值域概念节点 || !A.目标比较关系概念节点) return {};
    return {D.节点.值,D.需求主体存在节点.值,T.目标存在节点.值,A.目标特征类型概念节点.值,
        A.目标值域概念节点->值,A.目标比较关系概念节点->值,static_cast<std::uint64_t>(A.取值位置),
        D.场景后答首次来源->答复.值};
}

std::optional<基础联合节点快照> 读取需求确认节点保护(稳定编码 节点) {
    const auto 批=全局基础数据集.查询节点组完整结构({节点});
    if(批.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    if(批.状态!=基础结构操作状态::已完成 || 批.节点组.size()!=1)return {};
    return 批.节点组.front().快照;
}
}

std::optional<新场景需求确认版本> 新_需求类::读取场景需求确认版本(稳定编码 D) const {
    std::lock_guard 锁(新需求互斥);
    const auto 节点=读取需求确认节点保护(D);
    const auto 已知=读取需求治理信息(D);
    if (!节点 || !已知) return {};
    const auto 内容=场景需求确认内容(*已知);
    if(内容.empty())return {};
    std::optional<新场景需求确认版本> 结果;
    for(const auto& 项:节点->结构.字段组) {
        if(项.字段节点!=场景需求确认版本字段)continue;
        const auto V=std::get<稳定编码>(项.内容);
        const auto 版本=读取需求确认节点保护(V);
        if(!版本)return {};
        需求物理游标 c{版本->结构,{}};
        const auto 摘要=c.内容组(场景需求确认内容字段);
        const auto 答复=c.内容组(场景需求确认答复字段);
        c.完成();
        要求需求物理(摘要.size()==1 && 答复.size()<=1);
        const auto& 键=std::get<std::vector<std::uint64_t>>(std::get<基础值>(*摘要.front()).材料);
        if(键!=内容)continue;
        要求需求物理(!结果);
        结果=新场景需求确认版本{V,D,{键[1]},{键[2]},{键[3]},{键[7]},{},{},{},{*节点,*版本}};
        if(答复.empty())continue;
        const auto& R=std::get<std::vector<std::uint64_t>>(std::get<基础值>(*答复.front()).材料);
        要求需求物理(R.size()==3 && R[0] && R[1] && (R[2]==1 || R[2]==2));
        if(!接收认知语言读取接口_)return {};
        const auto 正式=接收认知语言读取接口_->读取正式整条需求确认答复({R[1]});
        if(!正式 || 正式->关系节点!=稳定编码{R[0]} || 正式->内容版本!=V
            || 正式->被认知需求!=D || 正式->确认!=(R[2]==1)
            || 正式->内部交互场景!=已知->场景后答首次来源->场景
            || !并需求保护(结果->保护,正式->完整保护))return {};
        if(全局基础数据集.核验只读预期(正式->有效预期)!=基础节点组追加状态::已完成)return {};
        结果->确认关系=正式->关系节点;
        结果->回复=正式->回复;
        结果->确认=正式->确认;
    }
    if(结果 && !需求内容保护未变(结果->保护))return {};
    return 结果;
}

std::optional<新场景需求确认版本> 新_需求类::准备场景需求确认版本(稳定编码 D) {
    using A=基础节点组追加状态;
    std::lock_guard 锁(新需求互斥);
    if(auto 已有=读取场景需求确认版本(D))return 已有;
    const auto 节点=读取需求确认节点保护(D);
    const auto 已知=读取需求治理信息(D);
    if(!节点 || !已知)return {};
    const auto 内容=场景需求确认内容(*已知);
    if(内容.empty())return {};
    // 此首次采用版本只有整条确认收据可追加，读取失效时不得重发版本。
    for(const auto& 字段:节点->结构.字段组) {
        if(字段.字段节点==场景需求确认版本字段)return {};
    }
    基础节点组追加请求 请求;
    请求.预期联合节点组={*节点};
    请求.新节点组.push_back({{{场景需求确认内容字段,基础值{内容}}}});
    请求.追加字段组.push_back({D,场景需求确认版本字段,基础组内节点引用{0}});
    const auto 写入=全局基础数据集.原子追加节点组(请求);
    if(写入.状态==A::资源失败)throw std::bad_alloc{};
    if(写入.状态==A::预期不符 || 写入.状态==A::节点不存在)return {};
    要求需求物理(写入.状态==A::已完成 && 写入.新节点组.size()==1);
    return 读取场景需求确认版本(D);
}

新需求操作状态 新_需求类::写回场景需求整条确认(稳定编码 D,稳定编码 V,稳定编码 M) {
    using S=新需求操作状态;
    using A=基础节点组追加状态;
    std::lock_guard 锁(新需求互斥);
    if(!接收认知语言读取接口_)return S::尚未初始化;
    const auto 已知=读取需求治理信息(D);
    const auto 版本=读取场景需求确认版本(D);
    const auto 答复=接收认知语言读取接口_->读取正式整条需求确认答复(M);
    if(!已知 || !已知->场景后答首次来源 || !版本 || 版本->节点!=V || !答复
        || 答复->内容版本!=V || 答复->被认知需求!=D || 答复->回复!=M
        || 答复->内部交互场景!=已知->场景后答首次来源->场景) return S::认知来源不合法;
    if(版本->确认) return 版本->确认关系==答复->关系节点 ? S::已复用 : S::同来源目标冲突;
    基础节点组追加请求 请求;
    请求.预期联合节点组=版本->保护;
    if(!并需求保护(请求.预期联合节点组,答复->完整保护))return S::前提已变化;
    请求.只读预期=答复->有效预期;
    请求.追加字段组.push_back({V,场景需求确认答复字段,基础值{std::vector<std::uint64_t>{
        答复->关系节点.值,M.值,答复->确认 ? 1ull : 2ull}}});
    const auto 写入=全局基础数据集.原子追加节点组(请求);
    if(写入.状态==A::资源失败)return S::资源失败;
    if(写入.状态==A::预期不符 || 写入.状态==A::节点不存在)return S::前提已变化;
    要求需求物理(写入.状态==A::已完成);
    const auto 读=读取场景需求确认版本(D);
    要求需求物理(读 && 读->节点==V && 读->确认关系==答复->关系节点 && 读->确认==答复->确认);
    return S::已修改;
}

std::optional<新需求治理信息> 新_需求类::读取场景后答首次需求(
    稳定编码 原消息, 稳定编码 场景需求) const {
    const auto 全集 = 查询全部需求记录();
    if (全集.状态 != 新需求操作状态::已找到) return {};
    std::optional<新需求治理信息> 结果;
    for (const auto& 项 : 全集.需求组) {
        const auto 读 = 读取需求治理信息(项.节点);
        if (!读) continue;
        if (读->现代场景后答首次来源 && 读->现代场景后答首次来源->原场景条目==场景需求) {
            const auto 复读=读取现代场景后答首次需求(项.节点);
            if (复读.状态!=新需求操作状态::已找到) return {};
            要求需求物理(复读.信息.has_value());
            if (复读.信息->需求.现代场景后答首次来源!=读->现代场景后答首次来源) return {};
            if (复读.信息->原全文来源.接收消息节点!=原消息) continue;
            要求需求物理(!结果);
            结果=复读.信息->需求;
            continue;
        }
        if (!读->场景后答首次来源) continue;
        const auto& 源 = *读->场景后答首次来源;
        if (源.原消息 != 原消息 || 源.场景需求 != 场景需求) continue;
        要求需求物理(!结果);
        结果 = 读;
    }
    return 结果;
}

新现代场景后答需求读回结果 新_需求类::读取现代场景后答首次需求(稳定编码 D) const noexcept {
    using S=新需求操作状态;
    using B=基础结构操作状态;
    using L=新正式整数补问答复状态;
    using V=基础节点组追加状态;
    using C=新需求目标定义核验状态;
    if (!有效(D)) return {S::入口拒绝};
    const auto 核验保护状态=[](V 状态) {
        if (状态==V::资源失败) return S::资源失败;
        if (状态==V::预期不符 || 状态==V::节点不存在 || 状态==V::引用不存在) return S::前提已变化;
        要求需求物理(状态==V::已完成);
        return S::已找到;
    };
    try {
        新需求治理信息 需求;
        std::vector<基础联合节点快照> 保护;
        const 新_语言类* 语言;
        {
            std::lock_guard 锁(新需求互斥);
            if (!结构已初始化()) return {S::尚未初始化};
            const auto 需求批=全局基础数据集.查询节点组完整结构({D});
            if (需求批.状态==B::资源失败) return {S::资源失败};
            要求需求物理(需求批.状态==B::已完成 && 需求批.节点组.size()==1
                && 需求批.节点组.front().查询节点==D);
            const auto& 需求快照=需求批.节点组.front().快照;
            if (!需求快照) return {S::需求不存在};
            需求物理游标 读需求{需求快照->结构,{}};
            if (读需求.引用(节点类型字段,false)!=需求节点类型
                || !读需求.引用(现代场景后答来源字段,false)) return {S::认知来源不合法};
            保护.push_back(*需求快照);
            const auto 登记=取得服务实例物理保护(需求树根节点,保护);
            需求物理游标 读登记{登记.结构,{}};
            要求需求物理(读登记.引用(节点类型字段)==需求树根节点类型);
            const auto 候选=读登记.引用组(被认知需求登记字段);
            const auto& 入向=需求快照->入向字段组;
            const auto 是登记=[&](const auto& f) {
                return f.字段节点==被认知需求登记字段 && f.所属节点==需求树根节点 && f.内容==基础字段内容{D};
            };
            if (std::ranges::find(候选,D)==候选.end() || !std::ranges::any_of(入向,是登记)
                || std::ranges::count(入向,被认知需求登记字段,&基础字段关系::字段节点)!=1
                || std::ranges::count(入向,列表成员字段,&基础字段关系::字段节点)!=0) {
                const auto 核验=核验保护状态(全局基础数据集.核验联合节点预期(保护));
                if (核验!=S::已找到) return {核验};
                要求需求物理(false);
            }
            需求=解码需求治理物理(
                需求目标读取上下文{特征服务_,特征概念服务_},需求快照->结构,false,&保护);
            要求需求物理(需求.节点==D && 需求.执行域==新需求执行域::被认知 && 需求.现代场景后答首次来源);
            const auto 主体=存在服务_.读取存在身份保护(需求.需求主体存在节点);
            if (主体.状态==B::资源失败) return {S::资源失败};
            if (主体.前提已变化 || 主体.状态==B::节点不存在) return {S::前提已变化};
            要求需求物理(主体.状态==B::已完成 && 主体.信息
                && 主体.信息->存在节点==需求.需求主体存在节点 && !主体.预期节点组.empty());
            if (!并需求保护(保护,主体.预期节点组)) return {S::前提已变化};
            语言=接收认知语言读取接口_;
        }
        if (!语言) return {S::正式材料暂不可用};
        const auto 固定=*需求.现代场景后答首次来源;
        std::optional<新场景期望值答复来源读据> 来源;
        auto 答复=语言->读取场景期望值答复来源(固定.原场景条目,固定.首次采用答复,&来源);
        switch (答复.状态) {
        case L::资源失败: return {S::资源失败};
        case L::前提已变化: return {S::前提已变化};
        case L::等待: case L::正式材料暂不可用: return {S::正式材料暂不可用};
        case L::非本类: {
            const auto 核验=核验保护状态(全局基础数据集.核验联合节点预期(保护));
            if (核验!=S::已找到) return {核验};
            要求需求物理(false);
            break;
        }
        case L::结构不一致: 要求需求物理(false); break;
        case L::已读取: break;
        }
        要求需求物理(来源 && !来源->完整保护.empty() && 答复.信息
            && 来源->原条目.陈述节点==固定.原场景条目 && 答复.信息->被问信息==固定.原场景条目
            && 答复.信息->答复.答复==固定.首次采用答复 && 有效(来源->原问题)
            && 有效(答复.信息->发送) && 有效(答复.信息->所求项));
        if (!并需求保护(保护,来源->完整保护)) return {S::前提已变化};
        const auto& 出现=来源->原需求出现;
        auto& 材料=*答复.信息;
        for (const auto 状态 : {全局基础数据集.核验联合节点预期(保护),
                 全局基础数据集.核验只读预期(材料.有效预期)}) {
            const auto 核验=核验保护状态(状态);
            if (核验!=S::已找到) return {核验};
        }
        return {S::已找到,新现代场景后答需求读回材料{std::move(需求),出现.全文来源,
            出现.采用含义,来源->原问题,材料.发送,材料.所求项,材料.答复.原消息,
            static_cast<std::uint64_t>(出现.需求范围.起始),
            static_cast<std::uint64_t>(出现.需求范围.起始+出现.需求范围.长度),
            出现.有序子项序号,std::move(保护),std::move(材料.有效预期)}};
    } catch (C 状态) {
        if (状态==C::前提已变化) return {S::前提已变化};
        if (状态==C::资源失败) return {S::资源失败};
        if (状态==C::依赖未就绪) return {S::正式材料暂不可用};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取现代后答首次需求",L"需求保护状态异常");
    } catch (const 需求物理读取失败& 错误) {
        if (错误.原因==B::资源失败) return {S::资源失败};
        if (错误.原因==B::节点不存在) return {S::前提已变化};
        工程异常终止(HY_EGO_WIDEN(__FILE__),错误.诊断行,L"读取现代后答首次需求",L"正式需求或首次来源结构损坏");
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取现代后答首次需求",L"独立读回发生工程故障"); }
}

新需求建立结果 新_需求类::建立或取得场景后答首次需求(
    const 新场景后答首次来源& 源, 稳定编码 内部目标, 稳定编码 类型, const 新_语言类& 语言) noexcept {
    using S=新需求操作状态;
    using B=基础结构操作状态;
    using R=新接收指代调用状态;
    using A=新正式整数补问答复状态;
    using C=特征概念规则状态;
    try {
        std::lock_guard lock(新需求互斥);
        if (!结构仍存在() || !同窗需求主体读口_ || !场景后答目标读口_) return {S::尚未初始化,{},{}};
        if (源.原始>源.目标始 || 源.目标始>=源.目标末 || 源.目标末>源.原末
            || !有效(内部目标) || 内部目标==源.内部副本 || 内部目标==源.场景需求
            || !有效(类型) || !有效(源.内部副本)) return {S::认知来源不合法,{},{}};

        const auto 角色=语言.读取正式消息角色(源.原消息,新外设消息方向::接收);
        if(角色.状态==R::资源失败)return {S::资源失败,{},{}};
        if(角色.状态==R::前提已变化)return {S::前提已变化,{},{}};
        要求需求物理(角色.状态!=R::结构不一致);
        if(!角色.信息 || 角色.信息->事实!=源.角色 || 角色.信息->内部交互场景!=源.场景
            || !角色.信息->说话者 || !角色.信息->受话者) return {S::认知来源不合法,{},{}};
        const auto 主体=同窗需求主体读口_(源.原消息,{});
        if (主体.状态 != S::已找到) return {主体.状态,{},{}};
        const auto 读场景需求=[&]() {
            auto 项=语言.按来源消息读取接收场景信息(源.原消息);
            if(!项 || 项->陈述节点!=源.场景需求 || !项->说话者调整需求
                || 项->内容.说话者!=*角色.信息->说话者 || 项->说话者调整需求->内部交互场景!=源.场景
                || 项->内容.原文起点!=源.原始 || 项->内容.原文终点!=源.原末
                || 项->说话者调整需求->原消息角色事实!=源.角色 || 项->内容.特征类型!=类型
                || !项->内容.目标存在 || 项->内容.目标存在==内部目标 || 项->期望值答复!=源.答复)
                return std::optional<新值陈述信息>{};
            return 项;
        };
        const auto 匹配答复=[&](const 新正式整数补问答复材料& 答复,稳定编码 语言目标) {
            return 答复.原提问==源.提问 && 答复.发送==源.发送 && 答复.所求项==源.所求项
                && 答复.被问信息==源.场景需求 && 答复.内部交互场景==源.场景
                && 答复.询问者==角色.信息->受话者 && 答复.受询者==角色.信息->说话者
                && 答复.规格.场景需求来源==源.场景需求 && 答复.规格.目标存在==语言目标
                && 答复.答复.答复==源.答复 && 答复.答复.原消息==源.答复消息
                && 答复.答复.关系概念==源.关系 && 答复.答复.单位==源.单位 && 答复.规格.单位==源.单位;
        };
        const auto 场景需求=读场景需求();
        const auto 后答=语言.读取已补场景期望值(源.场景需求);
        if(后答.状态==A::资源失败)return {S::资源失败,{},{}};
        if(后答.状态==A::前提已变化)return {S::前提已变化,{},{}};
        if(后答.状态==A::正式材料暂不可用)return {S::正式材料暂不可用,{},{}};
        要求需求物理(后答.状态!=A::结构不一致);
        if(!场景需求 || !后答.信息 || !匹配答复(*后答.信息,*场景需求->内容.目标存在))
            return {S::认知来源不合法,{},{}};

        const auto 对应=场景后答目标读口_(源,*场景需求->内容.目标存在,内部目标,类型);
        if(对应.状态!=S::已找到)return {对应.状态,{},{}};
        要求需求物理(!对应.完整保护.empty());
        const auto 定义=特征概念服务_.读取特征概念定义保护(类型);
        if(定义.状态==B::资源失败)return {S::资源失败,{},{}};
        if(定义.前提已变化)return {S::前提已变化,{},{}};
        if(!定义.信息 || 定义.信息->实例所属特征类型!=类型
            || 定义.信息->定义.材料类型!=特征概念材料物理类型::I64标量
            || 定义.信息->定义.单位!=源.单位) return {S::目标特征类型不合法,{},{}};
        const auto 整数=后答.信息->答复.准确整数;
        const auto 成员=读取首次需求开放单点准入(特征概念服务_,类型,整数,源.单位);
        if(成员.状态==C::资源失败)return {S::资源失败,{},{}};
        if(成员.状态==C::前提已变化)return {S::前提已变化,{},{}};
        if(成员.状态!=C::已完成 || 成员.成员状态!=I64已知值成员状态::已收录 || !成员.依据)
            return {S::目标值域不合法,{},{}};
        const auto& def=定义.信息->定义;
        const 特征概念定义 单点{def.材料类型,std::vector<特征概念I64闭区间>{{整数,整数}},
            def.单位,def.比较规则,def.聚合规则,{}};
        const auto 域=特征概念服务_.建立或取得特征概念强类型(单点,特征值服务_,类型);
        if(域.状态==C::资源失败)return {S::资源失败,{},{}};
        if(域.状态==C::前提已变化)return {S::前提已变化,{},{}};
        if(!域.概念节点)return {S::目标值域不合法,{},{}};
        const auto 比较=二次特征概念服务_.建立或取得默认二次特征概念(二次特征算法::有向特征差值,
            {{0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,类型},
             {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,类型}},*域.概念节点);
        if(比较.状态==二次特征概念操作状态::资源失败)return {S::资源失败,{},{}};
        if(!比较.概念节点)return {S::比较关系不合法,{},{}};
        const auto 包含=二次特征概念服务_.建立或取得参照结果域概念(
            *比较.概念节点,二次特征结果域种类::包含于参照值域);
        if(包含.状态==二次特征概念操作状态::资源失败)return {S::资源失败,{},{}};
        if(!包含.概念节点)return {S::比较关系不合法,{},{}};
        const 新部分服务要求目标 目标{内部目标,类型,新需求目标形式::值,域.概念节点,包含.概念节点,{}};

        auto ids=std::vector<稳定编码>{需求树根节点,源.场景需求,源.原消息,源.场景,源.角色,
            源.提问,源.发送,源.所求项,源.答复,源.答复消息,源.关系,源.单位,*场景需求->内容.目标存在};
        std::sort(ids.begin(),ids.end());
        ids.erase(std::unique(ids.begin(),ids.end()),ids.end());
        const auto 批=全局基础数据集.查询节点组完整结构(ids);
        if(批.状态==B::资源失败)return {S::资源失败,{},{}};
        if(批.状态!=B::已完成 || 批.节点组.size()!=ids.size())return {S::前提已变化,{},{}};
        std::vector<基础联合节点快照> 保护;
        if(!并需求保护(保护,对应.完整保护))return {S::前提已变化,{},{}};
        for(const auto& 项:批.节点组) {
            if(!项.快照 || !并需求保护(保护,{*项.快照}))return {S::前提已变化,{},{}};
        }
        const auto 最新成员=读取首次需求开放单点准入(特征概念服务_,类型,整数,源.单位);
        if(最新成员.状态==C::资源失败)return {S::资源失败,{},{}};
        if(最新成员.状态!=C::已完成 || 最新成员.成员状态!=I64已知值成员状态::已收录
            || 最新成员.依据!=成员.依据 || !并需求保护(保护,最新成员.保护组)
            || !并需求保护(保护,主体.完整保护))return {S::前提已变化,{},{}};
        const auto 当次=语言.读取已补场景期望值(源.场景需求);
        if(当次.状态==A::资源失败)return {S::资源失败,{},{}};
        要求需求物理(当次.状态!=A::结构不一致);
        if(!当次.信息 || !匹配答复(*当次.信息,*场景需求->内容.目标存在)
            || 当次.信息->答复.准确整数!=整数 || !读场景需求())return {S::前提已变化,{},{}};
        auto 预期=当次.信息->有效预期;
        const auto& 角色预期=角色.信息->证据预期;
        预期.节点组.insert(预期.节点组.end(),角色预期.节点组.begin(),角色预期.节点组.end());
        预期.字段集合组.insert(预期.字段集合组.end(),角色预期.字段集合组.begin(),角色预期.字段集合组.end());
        预期.外部关系集合组.insert(预期.外部关系集合组.end(),角色预期.外部关系集合组.begin(),角色预期.外部关系集合组.end());
        const auto 全集=查询全部需求记录();
        if(全集.状态!=S::已找到)return {全集.状态,{},{}};
        const auto 已有首次 = [&](const 新需求治理信息& 旧) {
            return 旧.首次接收认知来源 && 旧.首次接收认知来源->键.接收消息节点==源.原消息
                && 旧.首次接收认知来源->键.原文起点==源.原始 && 旧.首次接收认知来源->键.原文终点==源.原末;
        };
        if(std::ranges::any_of(全集.待完善需求组,已有首次))return {S::同来源目标冲突,{},{}};
        for(const auto& 项:全集.需求组) {
            const auto 旧=读取需求治理信息(项.节点);
            if(!旧)continue;
            if(已有首次(*旧))return {S::同来源目标冲突,{},{}};
            if(!旧->场景后答首次来源 || (旧->场景后答首次来源->场景需求!=源.场景需求
                && (旧->场景后答首次来源->原消息!=源.原消息
                    || 旧->场景后答首次来源->原始!=源.原始 || 旧->场景后答首次来源->原末!=源.原末)))continue;
            if(旧->场景后答首次来源!=源 || 旧->需求主体存在节点!=主体.主体 || 旧->已知目标!=目标)
                return {S::同来源目标冲突,{},{}};
            if(!需求内容保护未变(保护) || 全局基础数据集.核验只读预期(预期)!=基础节点组追加状态::已完成)
                return {S::前提已变化,{},{}};
            return {S::已复用,旧->节点,{}};
        }
        return 建立待完善被认知需求内部({主体.主体,目标},{},保护,{},{},源,预期);
    } catch(const std::bad_alloc&) {return {S::资源失败,{},{}};}
    catch(const std::length_error&) {return {S::资源失败,{},{}};}
    catch(...) {工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"场景后答首次采用",L"需求发布或保护读取失败");}
}

新同窗需求主体读取结果 新_需求类::读取双栏答复主体(稳定编码 M) const {
    using S=新需求操作状态;
    if (!有效(M)) return {S::入口拒绝};
    新同窗需求主体读口 读取;
    {
        std::lock_guard 锁(新需求互斥);
        读取=同窗需求主体读口_;
    }
    if (!读取) return {S::目标内容依赖未就绪};
    auto r=读取(M,{});
    if (r.状态==S::已找到)
        要求需求物理(有效(r.主体) && 有效(r.自我) && r.来源 && 有效(r.来源->认知采用)
            && 有效(r.来源->认知消息) && r.来源->认知消息!=M && !r.完整保护.empty());
    return r;
}

新同窗需求主体读取结果 新_需求类::读取首次同窗需求目标(
    稳定编码 请求消息, 稳定编码 语言目标, 稳定编码 自我) const noexcept {
    using S = 新需求操作状态;
    if (!有效(请求消息) || !有效(语言目标) || !有效(自我)) return {S::入口拒绝};
    try {
        if (!同窗需求主体读口_ || !同窗需求目标读口_) return {S::目标内容依赖未就绪};
        auto 主体 = 同窗需求主体读口_(请求消息, {});
        if (主体.状态 != S::已找到) return {主体.状态};
        要求需求物理(有效(主体.主体) && 有效(主体.自我) && 主体.来源
            && 有效(主体.来源->认知采用) && 有效(主体.来源->认知消息)
            && 主体.来源->认知消息 != 请求消息 && !主体.完整保护.empty());
        if (主体.自我 != 自我 || 主体.主体 == 自我 || 主体.主体 == 语言目标)
            return {S::同来源目标冲突};
        const auto 目标 = 同窗需求目标读口_(请求消息, 语言目标, 主体.主体, *主体.来源);
        if (目标.状态 != S::已找到) return {目标.状态};
        要求需求物理(!目标.完整保护.empty());
        if (!并需求保护(主体.完整保护, 目标.完整保护) || !需求内容保护未变(主体.完整保护))
            return {S::前提已变化};
        return 主体;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取首次同窗需求目标", L"同窗需求目标取证发生工程故障");
    }
}

新需求建立结果 新_需求类::建立或取得接收认知需求(const 新接收认知需求建立请求& q,
    const 新_语言类& language,const 新_特征类& features,
    const 新_自然语言世界树类& 语言世界) noexcept {
    using S=新需求操作状态;
    try {
        const auto U=读接收认知来源(language,features,q.来源);
        if(U.状态==新语言含义采用状态::前提已变化)return {S::前提已变化,{},{}};
        if(U.状态==新语言含义采用状态::资源失败)return {S::资源失败,{},{}};
        if(U.状态!=新语言含义采用状态::已采用&&U.状态!=新语言含义采用状态::精确重复) {
            if(U.状态==新语言含义采用状态::来源冲突)return {S::同来源目标冲突,{},{}};
            return {S::认知来源不合法,{},{}};
        }
        要求需求物理(U.信息&&!U.完整保护.empty());
        const auto 已有 = 查询接收认知来源需求(q.来源,language,features);
        if (已有.状态 != S::已找到 && 已有.状态 != S::需求不存在) return {已有.状态,{},{}};
        if (!已有.信息 && q.已知目标.目标存在节点
            && 语言世界.是自然语言场景存在(*q.已知目标.目标存在节点))
            return {S::目标内容依赖未就绪,{},{}};
        auto 主体 = 已有.信息 ? 已有.信息->需求主体存在节点 : U.信息->说话者节点;
        auto 采用 = 已有.信息 ? 已有.信息->首次主体来源 : std::optional<新同窗需求主体来源>{};
        新同窗需求主体读取结果 当前;
        if (!已有.信息 && q.允许同窗主体采用 && 同窗需求主体读口_) {
            当前 = 同窗需求主体读口_(q.来源.键.接收消息节点,{});
            if (当前.状态 != S::已找到 && 当前.状态 != S::需求不存在) return {当前.状态,{},{}};
            if (当前.状态 == S::已找到) {
                主体 = 当前.主体;
                采用 = 当前.来源;
            }
        }
        if(q.需求信息节点&&!有效(*q.需求信息节点))return {S::认知来源不合法,{},{}};
        const auto 读取来源 = [&] {
            auto 保护 = 读取接收认知需求来源保护(language,features,q.来源,主体,q.已知目标,false,采用);
            if (保护.状态 == S::已找到 && 当前.状态 == S::已找到
                && (!并需求保护(保护.完整保护,当前.完整保护) || !需求内容保护未变(保护.完整保护)))
                保护.状态 = S::前提已变化;
            return 保护;
        };
        auto 来源 = 读取来源();
        if (来源.状态 != S::已找到) return {来源.状态,{},{}};
        const auto F = 确保主体需求特征(主体);
        if (F != S::已修改 && F != S::无变化) return {F,{},{}};
        if (F == S::已修改) {
            // 空 F 首建改变主体快照；仍按本次已核验的认知来源重新取得联合保护。
            if (当前.状态 == S::已找到) {
                当前 = 同窗需求主体读口_(q.来源.键.接收消息节点,{});
                if (当前.状态 == S::需求不存在) return {S::前提已变化,{},{}};
                if (当前.状态 != S::已找到) return {当前.状态,{},{}};
                if (当前.主体 != 主体 || 当前.来源 != 采用) return {S::前提已变化,{},{}};
            }
            来源 = 读取来源();
            if (来源.状态 != S::已找到) return {来源.状态,{},{}};
        }
        return 建立待完善被认知需求内部({主体,q.已知目标},q.来源,来源.完整保护,q.需求信息节点,采用);
    }catch(新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {S::目标内容依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {S::前提已变化,{},{}};}
    catch(const std::bad_alloc&){return {S::资源失败,{},{}};}
    catch(const std::length_error&){return {S::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立接收认知需求",L"首次接收认知需求建立发生工程故障");}
}

新需求建立结果 新_需求类::建立待完善被认知需求(const 新待完善被认知需求建立请求& q) noexcept {
    // 5380 §3.5：主体的“需求”特征由需求owner在建立被认知需求时确保存在。
    if(const auto f=确保主体需求特征(q.需求主体存在节点);f!=新需求操作状态::已修改&&f!=新需求操作状态::无变化)return {f,{},{}};
    return 建立待完善被认知需求内部(q,{},{});
}
新需求建立结果 新_需求类::建立待完善被认知需求内部(const 新待完善被认知需求建立请求& q,
    const std::optional<新接收认知来源>& 来源,const std::vector<基础联合节点快照>& 来源保护,
    std::optional<稳定编码> 需求信息来源,std::optional<新同窗需求主体来源> 首次主体来源,
    const std::optional<新场景后答首次来源>& 场景后答,const 基础只读预期& 后答预期) noexcept {
    try {
        std::lock_guard lock(新需求互斥);using S=新需求操作状态;
        if(!结构仍存在())return {S::尚未初始化,{},{}};
        基础节点组追加请求 r;
        r.预期联合节点组=来源保护;
        r.只读预期=后答预期;
        if(来源) {
            要求需求物理(!来源保护.empty());
            const auto existing=查询接收认知来源需求已加锁(来源->键,来源保护);
            if(existing.状态==S::已找到) {
                要求需求物理(existing.信息.has_value());const auto& old=*existing.信息;
                const auto& 原文目标 = q.已知目标;
                const bool 同目标 = old.已知目标 == std::optional{原文目标}
                    || (!原文目标.目标形式 && old.已知目标
                        && old.已知目标->目标存在节点 == 原文目标.目标存在节点
                        && old.已知目标->目标特征类型概念节点 == 原文目标.目标特征类型概念节点
                        && old.已知目标->取值位置 == 原文目标.取值位置);
                if(old.首次接收认知来源!=来源||old.需求主体存在节点!=q.需求主体存在节点
                    ||!同目标||old.需求信息来源!=需求信息来源||old.首次主体来源!=首次主体来源)return {S::同来源目标冲突,{},{}};
                if(!需求内容保护未变(来源保护))return {S::前提已变化,{},{}};
                const auto 承载=要求目标特征实例承载(old.节点);
                if(承载!=S::已修改&&承载!=S::无变化)return {承载,old.节点,{}};
                return {S::已复用,old.节点,{}};
            }
            if(existing.状态!=S::需求不存在)return {existing.状态,{},{}};
            if(!并需求保护(r.预期联合节点组,existing.完整保护))return {S::前提已变化,{},{}};
        }
        if(!存在服务_.是存在节点(q.需求主体存在节点)||!加需求存在保护(q.需求主体存在节点,存在服务_,r.预期联合节点组))return {S::目标存在不合法,{},{}};
        const auto status=核验部分需求目标(q.已知目标,存在服务_,词条读取_,接收认知语言读取接口_,特征概念服务_,二次特征概念服务_,r.预期联合节点组);
        if(status!=S::已找到)return {status,{},{}};
        std::vector<稳定编码> ids{需求树根节点,q.需求主体存在节点};if(q.已知目标.目标存在节点)ids.push_back(*q.已知目标.目标存在节点);
        std::sort(ids.begin(),ids.end());ids.erase(std::unique(ids.begin(),ids.end()),ids.end());
        const auto captured=全局基础数据集.查询节点组完整结构(ids);
        if(captured.状态==基础结构操作状态::资源失败)return {S::资源失败,{},{}};
        要求需求物理(captured.状态==基础结构操作状态::已完成&&captured.节点组.size()==ids.size());
        std::vector<基础联合节点快照> nodes;for(const auto& x:captured.节点组){if(!x.快照)return {S::前提已变化,{},{}};nodes.push_back(*x.快照);}
        if(!并需求保护(r.预期联合节点组,nodes))return {S::前提已变化,{},{}};
        基础组内新节点 d;d.字段组={{节点类型字段,需求节点类型},{需求主体字段,q.需求主体存在节点},
            {需求执行域字段,基础值{static_cast<std::int64_t>(新需求执行域::被认知)}},{需求权重字段,基础值{std::int64_t{0}}},
            {活动状态字段,基础值{static_cast<std::int64_t>(新需求活动状态::活动)}}};
        // R110：出生时即按必需字段是否全部确定维护信息完善阶段。
        const auto phase=投影已知需求目标(q.已知目标) ? 新需求信息完善阶段::已完善 : 新需求信息完善阶段::待完善;
        for(const auto& [key,value]:需求已知字段(q.已知目标,phase,{}))
            std::visit([&](const auto& v){d.字段组.push_back({key,v});},value);
        if(来源) {
            d.字段组.push_back({首次接收消息字段,来源->键.接收消息节点});
            d.字段组.push_back({首次采用含义字段,来源->采用含义节点});
            d.字段组.push_back({首次接收范围字段,基础值{std::vector<std::uint64_t>{来源->键.原文起点,来源->键.原文终点}}});
            d.字段组.push_back({首次接收路径字段,基础值{来源->键.根出现路径}});
            if(需求信息来源)d.字段组.push_back({需求信息来源字段,*需求信息来源});
            if (首次主体来源) {
                d.字段组.push_back({首次主体采用字段,首次主体来源->认知采用});
                d.字段组.push_back({首次主体认知消息字段,首次主体来源->认知消息});
            }
        } else 要求需求物理(!需求信息来源 && !首次主体来源);
        if (场景后答) {
            const auto& a=*场景后答;
            要求需求物理(!来源 && phase==新需求信息完善阶段::已完善 && !来源保护.empty());
            d.字段组.push_back({场景后答首次来源字段,基础值{std::vector<std::uint64_t>{
                a.场景需求.值,a.原消息.值,a.场景.值,a.角色.值,a.提问.值,a.发送.值,a.所求项.值,a.答复.值,
                a.答复消息.值,a.关系.值,a.单位.值,a.内部副本.值,a.原始,a.原末,a.目标始,a.目标末}}});
        }
        r.新节点组.push_back(std::move(d));r.追加字段组.push_back({需求树根节点,被认知需求登记字段,基础组内节点引用{0}});
        const auto commit=全局基础数据集.原子追加节点组(r);
        if(commit.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{},{}};
        if(commit.状态==基础节点组追加状态::资源失败)return {S::资源失败,{},{}};
        if (场景后答 && (commit.状态!=基础节点组追加状态::已完成 || commit.新节点组.size()!=1)) {
            const auto 原因=L"场景后答需求联合发表异常，状态="+std::to_wstring(static_cast<int>(commit.状态));
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"场景后答首次采用",原因.c_str());
        }
        要求需求物理(commit.状态==基础节点组追加状态::已完成&&commit.新节点组.size()==1);
        const auto D=commit.新节点组.front();const auto read=读取需求治理信息(D);
        要求需求物理(read&&read->需求主体存在节点==q.需求主体存在节点&&read->已知目标==std::optional{q.已知目标}
            &&read->信息完善阶段==phase&&!read->认知来源&&read->首次接收认知来源==来源&&read->需求信息来源==需求信息来源
            &&read->首次主体来源==首次主体来源&&read->场景后答首次来源==场景后答);
        const auto 承载=要求目标特征实例承载(D);
        if(承载!=S::已修改&&承载!=S::无变化)return {承载,D,{}};
        return {S::已建立,D,{}};
    }catch(新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {新需求操作状态::目标内容依赖未就绪,{},{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {新需求操作状态::前提已变化,{},{}};}
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return {新需求操作状态::资源失败,{},{}};
        if(e.原因==基础结构操作状态::节点不存在)return {新需求操作状态::前提已变化,{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),e.诊断行,L"建立待完善被认知需求",L"需求结构损坏");}
    catch(const std::bad_alloc&){return {新需求操作状态::资源失败,{},{}};}
    catch(const std::length_error&){return {新需求操作状态::资源失败,{},{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"建立待完善被认知需求",L"待完善需求建立发生工程故障");}
}
新被认知需求信息更新结果 新_需求类::更新被认知需求信息内部(const 新被认知需求信息更新请求& q,
    std::optional<稳定编码> 内容来源,std::optional<稳定编码> 目标栏来源,
    const 原所求项首次采用准备* 首次采用) noexcept {
    try {
        std::unique_lock lock(新需求互斥);using S=新需求操作状态;
        const auto old=读取需求治理信息(q.需求节点);if(!old)return {S::需求不存在,{}};
        if(old->执行域!=新需求执行域::被认知)return {S::执行域不适用,{}};
        // 首次接收认知的D不接受显式确认来源，但可按补问答案补字段（5170 §2.2）。
        if(old->首次接收认知来源&&q.认知来源)return {S::认知来源不合法,{}};
        if(内容来源&&(q.认知来源||!有效(*内容来源)))return {S::认知来源不合法,{}};
        if(目标栏来源&&(q.认知来源||!有效(*目标栏来源)))return {S::认知来源不合法,{}};
        const auto 目标内容来源=内容来源 ? 内容来源 : old->目标形式内容来源;
        const auto 目标栏内容来源=目标栏来源 ? 目标栏来源 : old->目标栏内容来源;
        if(q.预期信息.节点!=q.需求节点||*old!=q.预期信息)return {S::前提已变化,{}};
        if(const auto 承载=要求目标特征实例承载(q.需求节点);承载!=S::已修改&&承载!=S::无变化)return {承载,{}};
        基础节点组追加请求 r;
        if(首次采用) {
            要求需求物理(!q.认知来源 && (目标栏来源 ? !内容来源 : 内容来源==首次采用->本次答复));
            r.只读预期=首次采用->语言预期;
            r.预期联合节点组=首次采用->原请求保护;
            if(!并需求保护(r.预期联合节点组,{首次采用->补问}))return {S::前提已变化,{}};
            const auto& 字段组=首次采用->补问.结构.字段组;
            const auto 答复=std::ranges::find(字段组,补问答案信息字段,&基础字段关系::字段节点);
            要求需求物理(答复!=字段组.end()&&std::holds_alternative<稳定编码>(答复->内容));
            if (目标栏来源) {
                if (答复->内容!=基础字段内容{首次采用->本次答复} || old->目标栏内容来源)
                    return {S::前提已变化,{}};
                // 只使用正式需求登记查重。与写入共享同一根、来源入向引用和需求保护。
                const auto 登记=读取多节点字段(需求树根节点,被认知需求登记字段);
                std::vector<稳定编码> 编码{需求树根节点,*目标栏来源};
                编码.insert(编码.end(),登记.begin(),登记.end());
                const auto 批=全局基础数据集.查询节点组完整结构(编码);
                if (批.状态==基础结构操作状态::资源失败) return {S::资源失败,{}};
                if (批.状态!=基础结构操作状态::已完成 || 批.节点组.size()!=编码.size()
                    || 读取多节点字段(需求树根节点,被认知需求登记字段)!=登记) return {S::前提已变化,{}};
                for (const auto& 项:批.节点组)
                    if (!项.快照 || !并需求保护(r.预期联合节点组,{*项.快照})) return {S::前提已变化,{}};
                for (auto id:登记) {
                    if (id==q.需求节点) continue;
                    const auto 其他=读取当前需求治理信息(id);
                    if (!其他) return {S::前提已变化,{}};
                    if (其他->目标栏内容来源==目标栏来源 || 其他->需求信息来源==目标栏来源
                        || (其他->首次接收认知来源 && 其他->首次接收认知来源->采用含义节点==目标栏来源))
                        return {S::同来源目标冲突,{}};
                }
            } else if(答复->内容!=基础字段内容{首次采用->本次答复})
                r.替换字段组.push_back({答复->编码,首次采用->本次答复});
        }
        if(!加需求存在保护(old->需求主体存在节点,存在服务_,r.预期联合节点组))throw std::runtime_error("recognized demand subject identity missing");
        const auto status=核验部分需求目标(q.已知目标,存在服务_,词条读取_,接收认知语言读取接口_,特征概念服务_,二次特征概念服务_,r.预期联合节点组);
        if(status!=S::已找到)return {status,{}};
        std::optional<新服务要求确认语义保护> source;
        // R110：信息完善阶段按必需字段是否全部确定，在本次发布中同次维护。
        auto phase=投影已知需求目标(q.已知目标) ? 新需求信息完善阶段::已完善 : 新需求信息完善阶段::待完善;
        if(q.认知来源){
            const auto full=投影已知需求目标(q.已知目标);
            if(!full||!有效(q.认知来源->理解节点)||!有效(q.认知来源->内容确认节点))return {S::认知来源不合法,{}};
            if(!服务要求确认读取接口_)throw std::runtime_error("explicit demand confirmation owner not installed");
            const auto* reader=服务要求确认读取接口_;
            lock.unlock();
            auto p=reader->准备服务要求确认语义保护(q.认知来源->内容确认节点);
            lock.lock();
            if(p.状态==新服务要求确认保护状态::需重新确认)return {S::需重新确认,{}};
            if(p.状态==新服务要求确认保护状态::确认不存在)return {S::认知来源不合法,{}};
            if(p.状态==新服务要求确认保护状态::前提已变化)return {S::前提已变化,{}};
            if(p.状态==新服务要求确认保护状态::未装配)throw std::runtime_error("explicit demand confirmation dependency unavailable");
            要求需求物理(p.状态==新服务要求确认保护状态::已准备&&p.保护);
            const auto& c=p.保护->确认();
            if(c.来源人类节点!=old->需求主体存在节点||c.理解节点!=q.认知来源->理解节点||c.确认节点!=q.认知来源->内容确认节点
                ||c.来源要求节点!=q.认知来源->来源要求节点||c.目标存在节点!=full->目标存在节点||c.目标!=full->目标)return {S::认知来源不合法,{}};
            if(!并需求保护(r.预期联合节点组,p.保护->预期节点组()))return {S::前提已变化,{}};
            source=std::move(p.保护);phase=新需求信息完善阶段::已完善;
        }
        // 来源保护取得后再进入共享锁，避免确认owner与F的反向锁序。
        std::lock_guard featureLock(领域同步内部::存在特征互斥);
        std::vector<稳定编码> ids{q.需求节点,old->需求主体存在节点,需求树根节点};
        // 首次采用新答复时，保护共享来源字段当前引用的旧答复，以便原子替换。
        if(首次采用&&old->目标形式内容来源&&old->目标形式内容来源!=目标内容来源)
            ids.push_back(*old->目标形式内容来源);
        if(q.认知来源)for(const auto other:读取多节点字段(需求树根节点,被认知需求登记字段)) {
            ids.push_back(other);if(other==q.需求节点)continue;
            const auto d=读取需求治理信息(other);要求需求物理(d&&d->执行域==新需求执行域::被认知);
            if(d->需求主体存在节点==old->需求主体存在节点&&d->认知来源&&d->认知来源->理解节点==q.认知来源->理解节点)
                return {S::同来源目标冲突,{}};
        }
        if(q.已知目标.目标存在节点)ids.push_back(*q.已知目标.目标存在节点);
        std::sort(ids.begin(),ids.end());ids.erase(std::unique(ids.begin(),ids.end()),ids.end());
        const auto captured=全局基础数据集.查询节点组完整结构(ids);
        if(captured.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
        要求需求物理(captured.状态==基础结构操作状态::已完成&&captured.节点组.size()==ids.size());
        std::optional<基础联合节点快照> D;
        std::vector<基础联合节点快照> nodes;for(const auto& x:captured.节点组){if(!x.快照)return {S::前提已变化,{}};nodes.push_back(*x.快照);if(x.查询节点==q.需求节点)D=x.快照;}
        if(!D||!并需求保护(r.预期联合节点组,nodes)||读取需求治理信息(q.需求节点)!=old)return {S::前提已变化,{}};
        if(old->已知目标==std::optional{q.已知目标}&&old->信息完善阶段==phase&&old->认知来源==q.认知来源
            &&old->目标形式内容来源==目标内容来源&&old->目标栏内容来源==目标栏内容来源)return {S::无变化,*old};
        auto desired=需求已知字段(q.已知目标,phase,q.认知来源);
        if(目标内容来源)desired.emplace(目标形式内容来源字段,*目标内容来源);
        if(目标栏内容来源)desired.emplace(目标栏内容来源字段,*目标栏内容来源);
        const bool F承载=是F承载需求(D->结构);
        const auto keys=需求目标字段键();
        std::vector<新特征当前值设置项> settings;
        if(F承载) {
            (void)投影需求目标实例(需求目标读取上下文{特征服务_, 特征概念服务_}, D->结构, &r.预期联合节点组);
            for(const auto key:keys) {
                const auto f=std::find_if(D->结构.字段组.begin(),D->结构.字段组.end(),[&](const auto& x){return x.字段节点==key;});
                要求需求物理(f!=D->结构.字段组.end());
                const auto* id=std::get_if<稳定编码>(&f->内容);要求需求物理(id);
                std::optional<新特征准确值> value;
                if(const auto v=desired.find(key);v!=desired.end()) {
                    if(const auto* ref=std::get_if<稳定编码>(&v->second))value=新特征准确值{*ref};
                    else {const auto* material=std::get_if<基础值>(&v->second);
                        const auto* n=material?std::get_if<std::int64_t>(&material->材料):nullptr;要求需求物理(n);value=新特征准确值{*n};}
                }
                settings.push_back({*id,value});desired.erase(key);
            }
        }
        std::set<稳定编码> managed{目标存在字段,目标特征类型字段,目标形式字段,目标值域字段,目标比较关系字段,目标变化方向字段,目标取值位置字段,
            需求信息完善阶段字段,认知理解字段,认知内容确认字段,认知来源要求字段,目标形式内容来源字段,目标栏内容来源字段};
        if(F承载)for(const auto key:keys)managed.erase(key);
        std::set<稳定编码> present;
        for(const auto& f:D->结构.字段组)if(managed.contains(f.字段节点)){
            present.insert(f.字段节点);const auto it=desired.find(f.字段节点);
            if(it==desired.end())r.删除字段关系组.push_back(f.编码);
            else if(it->second!=f.内容)r.替换字段组.push_back({f.编码,it->second});
        }
        for(const auto& [key,value]:desired)if(!present.contains(key))std::visit([&](const auto& v){r.追加字段组.push_back({q.需求节点,key,v});},value);
        const bool rawChanged=!r.删除字段关系组.empty()||!r.替换字段组.empty()||!r.追加字段组.empty();
        if(F承载) {
            auto prepared=特征服务_.准备特征当前值组(settings);
            if(prepared.状态==新特征I64准备状态::预期已变化)return {S::前提已变化,{}};
            if(prepared.状态==新特征I64准备状态::资源失败)throw std::bad_alloc{};
            要求需求物理(prepared.状态==新特征I64准备状态::已准备&&prepared.准备);
            std::vector<基础封存追加片段> parts;
            if(rawChanged) {
                const auto sealed=全局基础数据集.封存原子追加片段(r);
                if(sealed.状态==基础节点组追加状态::预期不符){特征服务_.取消特征当前值组(*prepared.准备);return {S::前提已变化,{}};}
                if(sealed.状态==基础节点组追加状态::资源失败){特征服务_.取消特征当前值组(*prepared.准备);throw std::bad_alloc{};}
                要求需求物理(sealed.状态==基础节点组追加状态::已完成&&sealed.片段);parts.push_back(*sealed.片段);
            } else if(!需求内容保护未变(r.预期联合节点组)) {
                特征服务_.取消特征当前值组(*prepared.准备);return {S::前提已变化,{}};
            }
            const auto committed=特征服务_.提交特征当前值组(*prepared.准备,parts);
            if(committed.状态!=基础节点组追加状态::已完成) {
                特征服务_.取消特征当前值组(*prepared.准备);
                if(committed.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{}};
                if(committed.状态==基础节点组追加状态::资源失败)throw std::bad_alloc{};
                要求需求物理(false);
            }
            要求需求物理(committed.附加片段回执组.size()==parts.size());
            for(std::size_t i=0;i<parts.size();++i)要求需求物理(committed.附加片段回执组[i].对应片段(parts[i]));
            const auto completed=特征服务_.完成特征当前值组(*prepared.准备);
            要求需求物理(completed.项结果组.size()==settings.size());
            特征服务_.结束特征当前值组(*prepared.准备);
        } else {
            if(!rawChanged)return {S::无变化,*old};
            const auto commit=全局基础数据集.原子追加节点组(r);
            if(commit.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{}};
            if(commit.状态==基础节点组追加状态::资源失败)return {S::资源失败,{}};
            要求需求物理(commit.状态==基础节点组追加状态::已完成);
        }
        const auto read=读取需求治理信息(q.需求节点);
        if(!read)return {S::前提已变化,{}};
        要求需求物理(read->已知目标==std::optional{q.已知目标}&&read->信息完善阶段==phase
            &&read->认知来源==q.认知来源&&read->需求主体存在节点==old->需求主体存在节点
            &&read->目标形式内容来源==目标内容来源&&read->目标栏内容来源==目标栏内容来源);
        return {S::已修改,*read};
    }catch(新需求目标定义核验状态 s){if(s==新需求目标定义核验状态::依赖未就绪)return {新需求操作状态::目标内容依赖未就绪,{}};要求需求物理(s==新需求目标定义核验状态::前提已变化);return {新需求操作状态::前提已变化,{}};}
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return {新需求操作状态::资源失败,{}};
        if(e.原因==基础结构操作状态::节点不存在)return {新需求操作状态::前提已变化,{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"更新被认知需求信息",L"需求结构损坏");}
    catch(const std::bad_alloc&){return {新需求操作状态::资源失败,{}};}
    catch(const std::length_error&){return {新需求操作状态::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"更新被认知需求信息",L"同一需求信息更新发生工程故障");}
}
新需求建立结果 新_需求类::建立或取得被认知需求(const 新被认知需求建立请求& 请求) noexcept {
    if(请求.目标.引用内容定位||请求.目标.新增成员来源见证)return {新需求操作状态::目标形式不合法,{},{}};
    try {
        std::lock_guard 锁(新需求互斥);
        using S = 新需求操作状态;
        if (!结构仍存在() || !有效(安全根需求节点) || !有效(服务根需求节点)) return {S::尚未初始化, {}, {}};
        if (!服务要求确认读取接口_) return {S::入口拒绝, {}, {}};
        if (!存在服务_.是存在节点(请求.需求主体存在节点) || !存在服务_.是存在节点(请求.目标存在节点))
            return {S::目标存在不合法, {}, {}};
        if (!目标形状合法(请求.目标)) return {S::目标形式不合法, {}, {}};
        if (!特征概念服务_.是特征概念节点(请求.目标.目标特征类型概念节点))
            return {S::目标特征类型不合法, {}, {}};
        if (请求.目标.目标形式 == 新需求目标形式::值) {
            const auto 类型根 = 特征概念服务_.读取所属类型根概念(*请求.目标.目标值域概念节点);
            if (!类型根 || *类型根 != 请求.目标.目标特征类型概念节点) return {S::目标值域不合法, {}, {}};
            const auto 比较 = 二次特征概念服务_.获取二次特征概念(*请求.目标.目标比较关系概念节点);
            if (!比较 || !比较关系适用于目标(*比较, *类型根, *请求.目标.目标值域概念节点, 特征概念服务_))
                return {S::比较关系不合法, {}, {}};
        }
        if (!有效(请求.认知来源.理解节点) || !有效(请求.认知来源.内容确认节点))
            return {S::认知来源不合法, {}, {}};
        for (;;) {
            const auto 来源 = 服务要求确认读取接口_->复核服务要求确认语义(请求.认知来源.内容确认节点);
            if (来源.状态 == 新服务要求确认状态::需重新确认) return {S::需重新确认, {}, {}};
            if (来源.状态 == 新服务要求确认状态::未装配) return {S::入口拒绝, {}, {}};
            if (来源.状态 == 新服务要求确认状态::确认不存在) return {S::认知来源不合法, {}, {}};
            if (来源.状态 == 新服务要求确认状态::资源失败) return {S::资源失败, {}, {}};
            if (来源.状态 == 新服务要求确认状态::结构不一致) return {S::结构不一致, {}, {}};
            要求需求物理(来源.状态 == 新服务要求确认状态::当前有效 && 来源.确认);
            const auto& c = *来源.确认;
            if (c.确认节点 != 请求.认知来源.内容确认节点 || c.理解节点 != 请求.认知来源.理解节点
                || c.来源人类节点 != 请求.需求主体存在节点 || c.目标存在节点 != 请求.目标存在节点
                || c.目标 != 请求.目标 || c.来源要求节点 != 请求.认知来源.来源要求节点)
                return {S::认知来源不合法, {}, {}};
            const auto 全集 = 查询全部需求记录();
            if (全集.状态 != S::已找到) return {全集.状态, {}, {}};
            for (const auto& d : 全集.需求组) {
                if (d.执行域 != 新需求执行域::被认知 || d.需求主体存在节点 != 请求.需求主体存在节点
                    || !d.认知来源 || d.认知来源->理解节点 != 请求.认知来源.理解节点) continue;
                if (d.目标存在节点 != 请求.目标存在节点 || d.目标 != 请求.目标 || *d.认知来源 != 请求.认知来源)
                    return {S::同来源目标冲突, {}, {}};
                const auto 承载 = 要求目标特征实例承载(d.节点);
                if (承载 != S::已修改 && 承载 != S::无变化) return {承载, d.节点, {}};
                return {S::已复用, d.节点, {}};
            }
            std::vector<稳定编码> 预期节点{需求树根节点, 请求.需求主体存在节点, 请求.目标存在节点,
                请求.认知来源.理解节点, 请求.认知来源.内容确认节点, 请求.目标.目标特征类型概念节点};
            if (请求.目标.目标值域概念节点) 预期节点.push_back(*请求.目标.目标值域概念节点);
            if (请求.目标.目标比较关系概念节点) 预期节点.push_back(*请求.目标.目标比较关系概念节点);
            if (请求.认知来源.来源要求节点) 预期节点.push_back(*请求.认知来源.来源要求节点);
            std::sort(预期节点.begin(), 预期节点.end());
            预期节点.erase(std::unique(预期节点.begin(), 预期节点.end()), 预期节点.end());
            const auto 快照 = 全局基础数据集.查询节点组完整结构(预期节点);
            if (快照.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}, {}};
            要求需求物理(快照.状态 == 基础结构操作状态::已完成 && 快照.节点组.size() == 预期节点.size());
            基础节点组追加请求 发布;
            for (const auto& 项 : 快照.节点组) {
                if (!项.快照.has_value()) return {S::前提已变化, {}, {}};
                发布.预期联合节点组.push_back(*项.快照);
            }
            // 快照之后重新核验来源；发布再核对相同节点的联合预期。
            // 不把先读到的确认DTO与后来捕获的已变节点拼接成合法发布。
            const auto 再核验 = 服务要求确认读取接口_->复核服务要求确认语义(请求.认知来源.内容确认节点);
            if (再核验.状态 == 新服务要求确认状态::需重新确认) return {S::需重新确认, {}, {}};
            if (再核验.状态 == 新服务要求确认状态::确认不存在) return {S::认知来源不合法, {}, {}};
            if (再核验.状态 == 新服务要求确认状态::未装配) return {S::入口拒绝, {}, {}};
            if (再核验.状态 == 新服务要求确认状态::资源失败) return {S::资源失败, {}, {}};
            if (再核验.状态 == 新服务要求确认状态::结构不一致) return {S::结构不一致, {}, {}};
            要求需求物理(再核验.状态 == 新服务要求确认状态::当前有效 && 再核验.确认);
            if (*再核验.确认 != c) continue;
            基础组内新节点 d;
            d.字段组 = {{节点类型字段, 需求节点类型}, {需求主体字段, 请求.需求主体存在节点},
                {需求执行域字段, 基础值{static_cast<std::int64_t>(新需求执行域::被认知)}},
                {需求信息完善阶段字段,基础值{static_cast<std::int64_t>(新需求信息完善阶段::已完善)}},
                {目标存在字段, 请求.目标存在节点}, {目标特征类型字段, 请求.目标.目标特征类型概念节点},
                {目标形式字段, 基础值{static_cast<std::int64_t>(请求.目标.目标形式)}},
                {需求权重字段, 基础值{std::int64_t{0}}},
                {活动状态字段, 基础值{static_cast<std::int64_t>(新需求活动状态::活动)}},
                {认知理解字段, 请求.认知来源.理解节点}, {认知内容确认字段, 请求.认知来源.内容确认节点}};
            if (请求.认知来源.来源要求节点) d.字段组.push_back({认知来源要求字段, *请求.认知来源.来源要求节点});
            if (请求.目标.目标值域概念节点) d.字段组.push_back({目标值域字段, *请求.目标.目标值域概念节点});
            if (请求.目标.目标比较关系概念节点) d.字段组.push_back({目标比较关系字段, *请求.目标.目标比较关系概念节点});
            if (请求.目标.目标变化方向) d.字段组.push_back({目标变化方向字段, 基础值{static_cast<std::int64_t>(*请求.目标.目标变化方向)}});
            d.字段组.push_back({目标取值位置字段,基础值{static_cast<std::int64_t>(请求.目标.取值位置)}});
            发布.新节点组.push_back(std::move(d));
            发布.追加字段组.push_back({需求树根节点, 被认知需求登记字段, 基础组内节点引用{0}});
            const auto 写入 = 全局基础数据集.原子追加节点组(发布);
            if (写入.状态 == 基础节点组追加状态::预期不符) continue;
            if (写入.状态 == 基础节点组追加状态::资源失败) return {S::资源失败, {}, {}};
            要求需求物理(写入.状态 == 基础节点组追加状态::已完成 && 写入.新节点组.size() == 1);
            const auto 回读 = 获取需求(写入.新节点组.front());
            if (!回读) return {S::前提已变化, 写入.新节点组.front(), {}};
            要求需求物理(回读->执行域 == 新需求执行域::被认知
                && 回读->需求主体存在节点 == 请求.需求主体存在节点 && 回读->目标存在节点 == 请求.目标存在节点
                && 回读->目标 == 请求.目标 && 回读->认知来源 == 请求.认知来源);
            const auto 承载 = 要求目标特征实例承载(回读->节点);
            if (承载 != S::已修改 && 承载 != S::无变化) return {承载, 回读->节点, {}};
            return {S::已建立, 回读->节点, {}};
        }
    } catch (const std::bad_alloc&) { return {新需求操作状态::资源失败, {}, {}}; }
    catch (const std::length_error&) { return {新需求操作状态::资源失败, {}, {}}; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立被认知需求", L"被认知需求发布故障"); }
}

struct 新需求特征事实凭据::实现 final {
    新需求特征事实依据 内容;
    const 新_世界树类* 世界;
    std::thread::id 线程 = std::this_thread::get_id();
    void 核对() const noexcept {
        if (!世界 || 线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求事实凭据", L"签发来源无效或跨线程使用");
    }
};
新需求特征事实凭据::新需求特征事实凭据(新需求特征事实依据 a, const 新_世界树类* w) noexcept {
    try { 实现_ = std::make_unique<实现>(std::move(a), w); 实现_->核对(); }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求事实凭据", L"凭据分配故障"); }
}
新需求特征事实凭据::新需求特征事实凭据(新需求特征事实凭据&& x) noexcept {
    if (x.实现_) x.实现_->核对(); 实现_ = std::move(x.实现_);
}
新需求特征事实凭据& 新需求特征事实凭据::operator=(新需求特征事实凭据&& x) noexcept {
    if (实现_) 实现_->核对(); if (x.实现_) x.实现_->核对();
    if (this != &x) 实现_ = std::move(x.实现_); return *this;
}
新需求特征事实凭据::~新需求特征事实凭据() noexcept { if (实现_) 实现_->核对(); }
const 新需求特征事实依据& 新需求特征事实凭据::依据() const noexcept {
    if (!实现_) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求事实凭据", L"凭据已移动");
    实现_->核对(); return 实现_->内容;
}
struct 新需求特征迁移派生凭据::实现 final {
    新需求特征迁移派生依据 内容;
    const 新_需求类* owner;
    std::thread::id 线程 = std::this_thread::get_id();
    void 核对() const noexcept {
        if (!owner || 线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求迁移派生凭据", L"owner无效或跨线程使用");
    }
};
新需求特征迁移派生凭据::新需求特征迁移派生凭据(std::unique_ptr<实现> x) noexcept : 实现_(std::move(x)) {}
新需求特征迁移派生凭据::新需求特征迁移派生凭据(新需求特征迁移派生凭据&& x) noexcept {
    if (x.实现_) x.实现_->核对(); 实现_ = std::move(x.实现_);
}
新需求特征迁移派生凭据& 新需求特征迁移派生凭据::operator=(新需求特征迁移派生凭据&& x) noexcept {
    if (实现_) 实现_->核对(); if (x.实现_) x.实现_->核对();
    if (this != &x) 实现_ = std::move(x.实现_); return *this;
}
新需求特征迁移派生凭据::~新需求特征迁移派生凭据() noexcept { if (实现_) 实现_->核对(); }
const 新需求特征迁移派生依据& 新需求特征迁移派生凭据::依据() const noexcept {
    if (!实现_) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求迁移派生凭据", L"凭据已移动");
    实现_->核对(); return 实现_->内容;
}

struct 新需求集合发布准备::实现 final {
    const 新_需求类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    新需求集合发布关联 关联;
    新需求发生核心定位 发生;
    std::optional<基础封存追加片段> 封存;
    void 核对() const noexcept {
        if (线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求集合发布", L"准备不可跨线程");
    }
};
新需求集合发布准备::新需求集合发布准备(std::unique_ptr<实现> 内容) noexcept : 实现_(std::move(内容)) {}
新需求集合发布准备::新需求集合发布准备(新需求集合发布准备&& 其它) noexcept {
    if (其它.实现_) 其它.实现_->核对();
    实现_ = std::move(其它.实现_);
}
新需求集合发布准备& 新需求集合发布准备::operator=(新需求集合发布准备&& 其它) noexcept {
    if (实现_) 实现_->核对();
    if (其它.实现_) 其它.实现_->核对();
    if (this != &其它) 实现_ = std::move(其它.实现_);
    return *this;
}
新需求集合发布准备::~新需求集合发布准备() noexcept { if (实现_) 实现_->核对(); }
const 基础封存追加片段& 新需求集合发布准备::片段() const noexcept {
    if (!实现_ || !实现_->封存)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求集合发布", L"准备缺少封存片段");
    实现_->核对(); return *实现_->封存;
}
const 新需求发生核心定位& 新需求集合发布准备::发生定位() const noexcept {
    if(!实现_||!实现_->owner)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"需求发生准备",L"准备已移动或owner无效");
    实现_->核对();return 实现_->发生;
}

新需求集合发布关联结果 新_需求类::读取主体需求集合发布关联(稳定编码 需求节点) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto 读取 = 全局基础数据集.查询完整节点结构(需求节点);
        if (读取.状态 == 基础结构操作状态::节点不存在) return {新需求操作状态::需求不存在, {}};
        if (读取.状态 == 基础结构操作状态::资源失败) return {新需求操作状态::资源失败, {}};
        要求需求物理(读取.状态 == 基础结构操作状态::已完成 && 读取.结构);
        const auto D = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, *读取.结构);
        std::optional<稳定编码> 场景, 动作;
        for (const auto& f : 读取.结构->字段组) {
            if (f.字段节点 != 集合发布场景字段 && f.字段节点 != 集合发布动作字段) continue;
            const auto* p = std::get_if<稳定编码>(&f.内容);
            要求需求物理(p && 有效(*p));
            auto& 项 = f.字段节点 == 集合发布场景字段 ? 场景 : 动作;
            要求需求物理(!项); 项 = *p;
        }
        要求需求物理(场景.has_value() == 动作.has_value());
        if (!场景) return {新需求操作状态::已找到, {}};
        要求需求物理(D.执行域 == 新需求执行域::被认知);
        return {新需求操作状态::已找到, 新需求集合发布关联{需求节点, D.需求主体存在节点, *场景, *动作}};
    } catch (新需求目标定义核验状态 s) {
        if (s == 新需求目标定义核验状态::前提已变化) return {新需求操作状态::前提已变化, {}};
        if (s == 新需求目标定义核验状态::依赖未就绪) return {新需求操作状态::目标内容依赖未就绪, {}};
        if (s == 新需求目标定义核验状态::资源失败) return {新需求操作状态::资源失败, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求集合来源", L"未约定的目标读取状态");
    } catch (const 需求物理读取失败& e) {
        if (e.原因 == 基础结构操作状态::资源失败) return {新需求操作状态::资源失败, {}};
        if (e.原因 == 基础结构操作状态::节点不存在) return {新需求操作状态::前提已变化, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求集合来源", L"来源字段或需求结构不完整");
    } catch (const std::bad_alloc&) { return {新需求操作状态::资源失败, {}}; }
    catch (const std::length_error&) { return {新需求操作状态::资源失败, {}}; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求集合来源", L"来源字段或需求结构不完整");
    }
}

新需求集合发布准备结果 新_需求类::准备主体需求特征发布(
    稳定编码 D, 稳定编码 主体, 稳定编码 F, 稳定编码 场景, 稳定编码 动作,
    const 基础联合节点快照& F保护) noexcept {
    try {
        using S = 新需求操作状态;
        std::unique_lock 锁(新需求互斥);
        const auto 信息 = 读取需求治理信息(D);
        if (!信息) return {S::需求不存在, {}};
        if (信息->执行域 != 新需求执行域::被认知) return {S::执行域不适用, {}};
        if (信息->需求主体存在节点 != 主体) return {S::认知来源不合法, {}};
        if(信息->信息完善阶段!=新需求信息完善阶段::已完善)return {S::目标内容依赖未就绪,{}};
        要求需求物理(信息->信息完善阶段&&F保护.结构.节点.编码 == F);
        const auto D快照 = 全局基础数据集.查询节点组完整结构({D});
        if (D快照.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        要求需求物理(D快照.状态 == 基础结构操作状态::已完成 && D快照.节点组.size() == 1);
        if (!D快照.节点组[0].快照) return {S::前提已变化, {}};
        std::vector<基础联合节点快照> 来源保护;
        if(信息->信息完善阶段==新需求信息完善阶段::已完善) {
            锁.unlock();
            const auto 资格=读取被认知需求完整资格保护(D,主体);
            switch(资格.状态) {
            case 新被认知需求资格状态::需重新确认:return {S::需重新确认,{}};
            case 新被认知需求资格状态::前提已变化:return {S::前提已变化,{}};
            case 新被认知需求资格状态::资源失败:return {S::资源失败,{}};
            case 新被认知需求资格状态::依赖未就绪:return {S::尚未初始化,{}};
            case 新被认知需求资格状态::已读取:break;
            default:return {S::认知来源不合法,{}};
            }
            要求需求物理(资格.信息.has_value());
            if(资格.信息->需求!=*信息)return {S::前提已变化,{}};
            来源保护=资格.完整保护;
            锁.lock();
            if(读取需求治理信息(D)!=信息)return {S::前提已变化,{}};
        }
        const auto 已有 = 读取主体需求集合发布关联(D);
        if (已有.状态 == S::需求不存在) return {S::前提已变化, {}};
        if (已有.状态 != S::已找到) return {已有.状态, {}};
        if (已有.关联) {
            要求需求物理(已有.关联->主体存在节点 == 主体);
            return {S::已复用, {}};
        }
        std::set<稳定编码> 编码{D, 主体, F, 场景, 动作};
        if(信息->已知目标&&信息->已知目标->目标存在节点)编码.insert(*信息->已知目标->目标存在节点);
        for(const auto& n:来源保护)编码.insert(n.结构.节点.编码);
        const auto 快照 = 全局基础数据集.查询节点组完整结构(std::vector<稳定编码>{编码.begin(), 编码.end()});
        if (快照.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        要求需求物理(快照.状态 == 基础结构操作状态::已完成 && 快照.节点组.size() == 编码.size());
        基础节点组追加请求 请求;
        const auto 相同 = [](const auto& a, const auto& b) {
            return a.结构.节点 == b.结构.节点 && a.结构.字段组 == b.结构.字段组
                && a.入向字段组 == b.入向字段组 && a.入向外部关系组 == b.入向外部关系组
                && a.出向外部关系组 == b.出向外部关系组;
        };
        for (const auto& 项 : 快照.节点组) {
            if (!项.快照) return {S::前提已变化, {}};
            const auto& k = *项.快照;
            if (项.查询节点 == F && (k.结构.节点 != F保护.结构.节点
                || k.结构.字段组 != F保护.结构.字段组 || k.入向字段组 != F保护.入向字段组
                || k.入向外部关系组 != F保护.入向外部关系组 || k.出向外部关系组 != F保护.出向外部关系组))
                return {S::前提已变化, {}};
            if (项.查询节点 == D && !相同(k, *D快照.节点组[0].快照)) return {S::前提已变化, {}};
            for (const auto& p : 来源保护)
                if (项.查询节点 == p.结构.节点.编码 && !相同(k, p)) return {S::前提已变化, {}};
            请求.预期联合节点组.push_back(k);
        }
        if (读取需求治理信息(D) != 信息) return {S::前提已变化, {}};
        请求.追加字段组 = {{D, 集合发布场景字段, 场景}, {D, 集合发布动作字段, 动作}};
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 == 基础节点组追加状态::预期不符) return {S::前提已变化, {}};
        if (封存.状态 == 基础节点组追加状态::资源失败) return {S::资源失败, {}};
        要求需求物理(封存.状态 == 基础节点组追加状态::已完成 && 封存.片段);
        auto 内容 = std::make_unique<新需求集合发布准备::实现>();
        内容->owner = this; 内容->关联 = {D, 主体, 场景, 动作}; 内容->封存 = *封存.片段;
        内容->发生={场景,主体,F,D,动作,新需求发生方式::新需求};
        return {S::已建立, 新需求集合发布准备{std::move(内容)}};
    } catch (const std::bad_alloc&) { return {新需求操作状态::资源失败, {}}; }
    catch (const std::length_error&) { return {新需求操作状态::资源失败, {}}; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备需求集合来源", L"封存准备遇到工程异常");
    }
}

新需求集合发布准备结果 新_需求类::准备主体需求再次需要(
    稳定编码 D,稳定编码 H,稳定编码 F,稳定编码 C,稳定编码 A,const 基础联合节点快照& F保护) noexcept {
    using S=新需求操作状态;
    try {
        std::unique_lock 锁(新需求互斥);
        const auto 信息=读取需求治理信息(D);
        if(!信息)return {S::需求不存在,{}};
        if(信息->执行域!=新需求执行域::被认知)return {S::执行域不适用,{}};
        if(信息->需求主体存在节点!=H)return {S::认知来源不合法,{}};
        if(信息->信息完善阶段!=新需求信息完善阶段::已完善)return {S::目标内容依赖未就绪,{}};
        if(信息->活动状态!=新需求活动状态::已满足)return {S::需求未满足,{}};
        const auto 首次=读取主体需求特征发布关联(D);
        if(首次.状态!=S::已找到)return {首次.状态,{}};
        if(!首次.关联)return {S::认知来源不合法,{}};
        要求需求物理(首次.关联->主体存在节点==H&&F保护.结构.节点.编码==F);
        锁.unlock();
        const auto 资格=读取被认知需求完整资格保护(D,H);
        if(资格.状态==新被认知需求资格状态::需重新确认)return {S::需重新确认,{}};
        if(资格.状态==新被认知需求资格状态::前提已变化)return {S::前提已变化,{}};
        if(资格.状态==新被认知需求资格状态::资源失败)return {S::资源失败,{}};
        // 与准备主体需求特征发布同口径：资格依赖未就绪属合法等待。
        if(资格.状态==新被认知需求资格状态::依赖未就绪)return {S::尚未初始化,{}};
        if(资格.状态!=新被认知需求资格状态::已读取||!资格.信息)return {S::认知来源不合法,{}};
        锁.lock();
        if(读取需求治理信息(D)!=信息||资格.信息->需求!=*信息)return {S::前提已变化,{}};
        std::set<稳定编码> 编码{D,H,F,C,A};
        for(const auto& 项:资格.完整保护)编码.insert(项.结构.节点.编码);
        const auto 批=全局基础数据集.查询节点组完整结构({编码.begin(),编码.end()});
        if(批.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
        要求需求物理(批.状态==基础结构操作状态::已完成&&批.节点组.size()==编码.size());
        基础节点组追加请求 请求;
        for(const auto& 项:批.节点组) {
            if(!项.快照)return {S::前提已变化,{}};
            const auto 相同=[](const auto& x,const auto& y){return x.结构.节点==y.结构.节点&&x.结构.字段组==y.结构.字段组
                &&x.入向字段组==y.入向字段组&&x.入向外部关系组==y.入向外部关系组&&x.出向外部关系组==y.出向外部关系组;};
            if(项.查询节点==F&&!相同(*项.快照,F保护))return {S::前提已变化,{}};
            for(const auto& 原:资格.完整保护)if(原.结构.节点.编码==项.查询节点&&!相同(原,*项.快照))return {S::前提已变化,{}};
            if(项.查询节点==D) {
                const auto 字段=std::find_if(项.快照->结构.字段组.begin(),项.快照->结构.字段组.end(),
                    [](const auto& x){return x.字段节点==活动状态字段;});
                要求需求物理(字段!=项.快照->结构.字段组.end());
                请求.替换字段组.push_back({字段->编码,基础值{static_cast<std::int64_t>(新需求活动状态::活动)}});
            }
            请求.预期联合节点组.push_back(*项.快照);
        }
        const auto 封存=全局基础数据集.封存原子追加片段(请求);
        if(封存.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{}};
        if(封存.状态==基础节点组追加状态::资源失败)return {S::资源失败,{}};
        要求需求物理(封存.状态==基础节点组追加状态::已完成&&封存.片段);
        auto 内容=std::make_unique<新需求集合发布准备::实现>();
        内容->owner=this;内容->关联={D,H,C,A};内容->发生={C,H,F,D,A,新需求发生方式::已满足再次需要};内容->封存=*封存.片段;
        return {S::已建立,新需求集合发布准备{std::move(内容)}};
    }catch(const std::bad_alloc&){return {S::资源失败,{}};}
    catch(const std::length_error&){return {S::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"准备主体需求再次需要",L"再次需要来源或组合片段工程异常");}
}

void 新_需求类::完成主体需求再次需要(const 新需求集合发布准备& 准备,const 基础片段发布回执& 回执) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        要求需求物理(准备.实现_&&准备.实现_->owner==this&&回执.对应片段(准备.片段()));
        const auto& 定位=准备.发生定位();
        要求需求物理(定位.方式==新需求发生方式::已满足再次需要&&回执.新节点组().empty());
        const auto 当前=读取需求治理信息(定位.需求节点);
        要求需求物理(当前&&当前->活动状态==新需求活动状态::活动&&当前->需求主体存在节点==定位.主体存在节点);
    }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"完成主体需求再次需要",L"共同提交回执或活动状态不符");}
}

namespace {
新需求发生关联读取结果 读取需求发生关联物理(稳定编码 节点) {
    const auto 读=全局基础数据集.查询完整节点结构(节点);
    要求需求物理(读.状态==基础结构操作状态::已完成&&读.结构);
    需求物理游标 c{*读.结构,{}};
    要求需求物理(c.引用(节点类型字段)==需求发生关联类型);
    新需求发生关联 r;
    r.定位.场景节点=*c.引用(发生场景字段);r.定位.主体存在节点=*c.引用(发生主体字段);
    r.定位.特征节点=*c.引用(发生特征字段);r.定位.需求节点=*c.引用(发生需求字段);
    r.定位.动作节点=*c.引用(发生动作字段);r.动作来源节点=*c.引用(发生来源字段);r.状态节点=*c.引用(发生状态字段);
    const auto 方式=*c.数值(发生方式字段);
    要求需求物理(方式==1||方式==2);r.定位.方式=static_cast<新需求发生方式>(方式);c.完成();
    for(const auto n:{r.定位.场景节点,r.定位.主体存在节点,r.定位.特征节点,r.定位.需求节点,
        r.定位.动作节点,r.动作来源节点,r.状态节点})要求需求物理(节点仍存在(n));
    return {新需求发生关联读取状态::已读取,r,节点};
}
新需求发生关联读取结果 按需求发生引用读取(稳定编码 目标,稳定编码 字段) {
    const auto 索引=全局基础数据集.查询目标字段(目标,字段);
    if(索引.empty())return {};
    要求需求物理(索引.size()==1);
    return 读取需求发生关联物理(索引.front().所属节点);
}
}
特征概念规则状态 新_需求类::读取主体需求发生身份保护(
    稳定编码 I, std::optional<新需求发生关联>& 发生,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using R = 特征概念规则状态;
    using B = 基础结构操作状态;
    发生.reset();
    if (!有效(I)) return R::入口拒绝;
    try {
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化()) return R::读取接口未装配;
        const auto 锁定 = [&](稳定编码 n,bool 外部 = false) {
            auto r = 全局基础数据集.查询节点组完整结构({n});
            if (r.状态 == B::资源失败) throw R::资源失败;
            if (r.状态 != B::已完成 || r.节点组.size()!=1 ||
                r.节点组.front().查询节点 != n) throw R::前提已变化;
            if (!r.节点组.front().快照) throw (外部 ? R::值不存在 : R::前提已变化);
            return std::move(*r.节点组.front().快照);
        };
        auto 原记录 = 锁定(I,true);
        需求物理游标 c{原记录.结构, {}};
        if (c.引用(节点类型字段,false) != 需求发生关联类型) return R::材料类型不相容;
        const auto 读回 = 读取需求发生关联物理(I);
        if (!读回.关联 || 读回.记录节点 != I) return R::内部不一致;
        const auto& v = *读回.关联;
        const auto& loc = v.定位;
        const auto d = 读取需求节点引用身份(loc.需求节点);
        if (d.状态 == R::资源失败) return R::资源失败;
        if (d.状态 != R::已完成 || !d.身份 || d.身份保护.empty()) return R::前提已变化;
        auto 快照 = d.身份保护;
        if (!并需求保护(快照,{原记录})) return R::前提已变化;
        const auto 原D = std::ranges::find_if(快照,[&](const auto& s) {return s.结构.节点.编码 == loc.需求节点;});
        if (原D == 快照.end()) return R::内部不一致;
        需求物理游标 dc{原D->结构, {}};
        if (dc.引用(需求主体字段) != loc.主体存在节点 ||
            dc.数值(需求执行域字段) != static_cast<std::int64_t>(新需求执行域::被认知))
            return R::内部不一致;
        for (const auto n : {loc.场景节点,loc.主体存在节点,loc.特征节点})
            if (!并需求保护(快照,{锁定(n)})) return R::前提已变化;
        for (const auto& [n,字段] : std::array<std::pair<稳定编码,稳定编码>,3>{{
            {loc.动作节点,发生动作字段},{v.动作来源节点,发生来源字段},{v.状态节点,发生状态字段}}}) {
            const auto 端点 = 锁定(n);
            std::size_t 索引数 = 0;
            for (const auto& ref : 端点.入向字段组) {
                if (ref.字段节点 != 字段) continue;
                if (ref.所属节点 != I) return R::内部不一致;
                ++索引数;
            }
            if (索引数 != 1) return R::内部不一致;
            if (!并需求保护(快照,{端点})) return R::前提已变化;
        }
        if (!需求内容保护未变(快照)) return R::前提已变化;
        保护.reserve(保护.size()+快照.size());
        for (auto& s : 快照) 保护.push_back(std::move(s));
        发生 = v;
        return R::已完成;
    } catch (R 状态) { return 状态; }
      catch (const 需求物理读取失败& 错误) {
        if (错误.原因 == B::资源失败) return R::资源失败;
        if (错误.原因 == B::节点不存在) return R::前提已变化;
        return R::内部不一致;
      } catch (const std::bad_alloc&) { return R::资源失败; }
        catch (const std::length_error&) { return R::资源失败; }
        catch (...) { return R::内部不一致; }
}

新需求发生关联读取结果 新_需求类::读取主体需求发生关联按动作(稳定编码 A) const noexcept {
    try{std::lock_guard 锁(新需求互斥);return 按需求发生引用读取(A,发生动作字段);}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按动作读需求发生",L"发生来源引用损坏");}
}
新需求发生关联读取结果 新_需求类::读取主体需求发生关联按来源(稳定编码 来源) const noexcept {
    try{std::lock_guard 锁(新需求互斥);return 按需求发生引用读取(来源,发生来源字段);}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按来源读需求发生",L"发生来源引用损坏");}
}
新需求发生关联读取结果 新_需求类::读取主体需求发生关联按状态(稳定编码 S) const noexcept {
    try{std::lock_guard 锁(新需求互斥);return 按需求发生引用读取(S,发生状态字段);}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按状态读需求发生",L"发生状态引用损坏");}
}
新需求操作状态 新_需求类::记录主体需求发生关联(const 新需求发生关联& r) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto a=按需求发生引用读取(r.定位.动作节点,发生动作字段);
        const auto o=按需求发生引用读取(r.动作来源节点,发生来源字段);
        const auto s=按需求发生引用读取(r.状态节点,发生状态字段);
        if(a.关联||o.关联||s.关联) {
            要求需求物理(a.关联==std::optional{r}&&o.关联==a.关联&&s.关联==a.关联);return 新需求操作状态::已复用;
        }
        要求需求物理(r.定位.方式==新需求发生方式::新需求||r.定位.方式==新需求发生方式::已满足再次需要);
        基础节点组追加请求 q;
        q.新节点组.push_back({{{节点类型字段,需求发生关联类型},{发生场景字段,r.定位.场景节点},
            {发生主体字段,r.定位.主体存在节点},{发生特征字段,r.定位.特征节点},{发生需求字段,r.定位.需求节点},
            {发生动作字段,r.定位.动作节点},{发生来源字段,r.动作来源节点},{发生状态字段,r.状态节点},
            {发生方式字段,基础值{static_cast<std::int64_t>(r.定位.方式)}}}});
        for(const auto n:{r.定位.场景节点,r.定位.主体存在节点,r.定位.特征节点,r.定位.需求节点,r.定位.动作节点,
            r.动作来源节点,r.状态节点}) {
            // 引用节点被并发删除属内部世界的正常变化。
            if(!节点仍存在(n))return 新需求操作状态::前提已变化;
            q.只读预期.节点组.push_back({n});
        }
        const auto 发=全局基础数据集.原子追加节点组(q);
        if(发.状态==基础节点组追加状态::预期不符||发.状态==基础节点组追加状态::节点不存在
            ||发.状态==基础节点组追加状态::引用不存在)return 新需求操作状态::前提已变化;
        if(发.状态==基础节点组追加状态::资源失败)return 新需求操作状态::资源失败;
        要求需求物理(发.状态==基础节点组追加状态::已完成&&发.新节点组.size()==1);
        要求需求物理(读取需求发生关联物理(发.新节点组.front()).关联==std::optional{r});return 新需求操作状态::已建立;
    }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"记录主体需求发生",L"同次来源冲突或发生关联发表失败");}
}
bool 新_需求类::是需求迁移恢复状态(稳定编码 S) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto 组=全局基础数据集.查询目标字段(S,迁移当前状态字段);
        if(组.empty())return false;
        要求需求物理(组.size()==1);
        const auto 记录=全局基础数据集.查询字段(组.front().所属节点,节点类型字段);
        要求需求物理(记录.size()==1&&记录.front().内容==基础字段内容{需求迁移记录类型});return true;
    }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取迁移恢复状态分类",L"迁移状态引用损坏");}
}

void 新_需求类::完成主体需求特征发布(
    const 新需求集合发布准备& 准备, const 基础片段发布回执& 回执) noexcept {
    try {
        要求需求物理(准备.实现_ && 准备.实现_->owner == this);
        准备.实现_->核对();
        要求需求物理(回执.对应片段(准备.片段()) && 回执.新节点组().empty());
        const auto 关联 = 读取主体需求集合发布关联(准备.实现_->关联.需求节点);
        要求需求物理(关联.状态 == 新需求操作状态::已找到 && 关联.关联 == 准备.实现_->关联);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"完成需求集合来源", L"联合回执或来源读回不符");
    }
}

新需求特征发布关联结果 新_需求类::读取主体需求特征发布关联(稳定编码 D) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto r = 读取主体需求集合发布关联(D);
        新需求特征发布关联结果 out; out.状态 = r.状态;
        if (!r.关联) return out;
        const auto& a = *r.关联;
        const auto 字段 = 全局基础数据集.查询字段(D, 需求首次发布首状态字段);
        要求需求物理(字段.size() <= 1);
        std::optional<稳定编码> S;
        if (!字段.empty()) {
            const auto* p = std::get_if<稳定编码>(&字段[0].内容);
            要求需求物理(p && 有效(*p) && 节点仍存在(*p)); S = *p;
        }
        out.关联 = 新需求特征发布关联{a.需求节点, a.主体存在节点, a.场景节点, a.动作节点, S};
        return out;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求特征来源", L"来源结构读取故障"); }
}

namespace {
bool 需求完整快照相同(const 基础联合节点快照& a, const 基础联合节点快照& b) {
    return a.结构.节点 == b.结构.节点 && a.结构.字段组 == b.结构.字段组
        && a.入向字段组 == b.入向字段组 && a.入向外部关系组 == b.入向外部关系组
        && a.出向外部关系组 == b.出向外部关系组;
}
bool 加入需求完整保护(基础节点组追加请求& 请求, const std::vector<基础联合节点快照>& 组) {
    for (const auto& 项 : 组) {
        const auto it = std::find_if(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(),
            [&](const auto& x) { return x.结构.节点.编码 == 项.结构.节点.编码; });
        if (it == 请求.预期联合节点组.end()) 请求.预期联合节点组.push_back(项);
        else if (!需求完整快照相同(*it, 项)) return false;
    }
    return true;
}
std::optional<基础联合节点快照> 需求当前完整快照(稳定编码 n) {
    const auto r = 全局基础数据集.查询节点组完整结构({n});
    要求需求物理(r.状态 == 基础结构操作状态::已完成 && r.节点组.size() == 1);
    return r.节点组.front().快照;
}
新需求操作状态 需求封存联合追加(基础节点组追加请求 请求, const 基础封存追加片段& 保护) {
    const auto p = 全局基础数据集.封存原子追加片段(请求);
    if (p.状态 == 基础节点组追加状态::预期不符) return 新需求操作状态::前提已变化;
    要求需求物理(p.状态 == 基础节点组追加状态::已完成 && p.片段);
    const auto r = 全局基础数据集.原子追加封存片段组({*p.片段, 保护});
    if (r.状态 == 基础节点组追加状态::预期不符) return 新需求操作状态::前提已变化;
    要求需求物理(r.状态 == 基础节点组追加状态::已完成 && r.片段回执组.size() == 2
        && r.片段回执组[0].对应片段(*p.片段) && r.片段回执组[1].对应片段(保护));
    return 新需求操作状态::已建立;
}
}

新需求操作状态 新_需求类::完成主体需求首状态关联(稳定编码 D, const 新需求特征事实凭据& 凭据) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto& 依据 = 凭据.依据(); const auto& x = 依据.已核验输入;
        要求需求物理(x.用途 == 新需求特征事实用途::首次状态 && x.当前需求节点 == D
            && x.动作节点 && x.实际状态节点 && !有效(x.原特征节点) && x.有序来源组.empty());
        const auto 来源 = 读取主体需求特征发布关联(D);
        要求需求物理(来源.状态 == 新需求操作状态::已找到 && 来源.关联
            && 来源.关联->主体存在节点 == x.主体存在节点 && 来源.关联->场景节点 == x.场景节点
            && 来源.关联->动作节点 == *x.动作节点);
        if (来源.关联->首状态节点) {
            要求需求物理(来源.关联->首状态节点 == x.实际状态节点); return 新需求操作状态::已复用;
        }
        const auto 身份 = 读取需求节点引用身份(D);
        要求需求物理(身份.状态 == 特征概念规则状态::已完成 && 身份.身份 && 身份.身份->主体存在节点 == x.主体存在节点);
        基础节点组追加请求 请求;
        if (!加入需求完整保护(请求, 依据.完整保护组) || !加入需求完整保护(请求, 身份.身份保护))
            return 新需求操作状态::前提已变化;
        请求.追加字段组.push_back({D, 需求首次发布首状态字段, *x.实际状态节点});
        const auto r = 需求封存联合追加(std::move(请求), 依据.保护片段);
        if (r == 新需求操作状态::前提已变化) return r;
        const auto 后 = 读取主体需求特征发布关联(D);
        要求需求物理(后.关联 && 后.关联->首状态节点 == x.实际状态节点);
        return 新需求操作状态::已建立;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求首状态关联", L"凭据绑定、联合发布或读回故障"); }
}

struct 新需求特征迁移准备::实现 final {
    const 新_需求类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    新需求特征事实核验输入 输入;
    std::optional<基础封存追加片段> 封存;
    void 核对() const noexcept {
        if (!owner || 线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求迁移准备", L"owner或线程不符");
    }
};
新需求特征迁移准备::新需求特征迁移准备(std::unique_ptr<实现> x) noexcept : 实现_(std::move(x)) {}
新需求特征迁移准备::新需求特征迁移准备(新需求特征迁移准备&& x) noexcept {
    if (x.实现_) x.实现_->核对(); 实现_ = std::move(x.实现_);
}
新需求特征迁移准备& 新需求特征迁移准备::operator=(新需求特征迁移准备&& x) noexcept {
    if (实现_) 实现_->核对(); if (x.实现_) x.实现_->核对();
    if (this != &x) 实现_ = std::move(x.实现_); return *this;
}
新需求特征迁移准备::~新需求特征迁移准备() noexcept { if (实现_) 实现_->核对(); }
const 基础封存追加片段& 新需求特征迁移准备::片段() const noexcept {
    if (!实现_ || !实现_->封存) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求迁移准备", L"缺少封存片段");
    实现_->核对(); return *实现_->封存;
}

新需求特征迁移读取结果 新_需求类::读取需求特征迁移(稳定编码 F) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto 登记 = 全局基础数据集.查询字段(F, 需求迁移登记字段);
        if (登记.empty()) return {新需求操作状态::已找到, {}};
        要求需求物理(登记.size() == 1);
        const auto* n = std::get_if<稳定编码>(&登记[0].内容); 要求需求物理(n && 有效(*n));
        const auto 结构 = 全局基础数据集.查询完整节点结构(*n);
        要求需求物理(结构.状态 == 基础结构操作状态::已完成 && 结构.结构);
        需求物理游标 c{*结构.结构, {}};
        要求需求物理(c.引用(节点类型字段) == 需求迁移记录类型);
        新需求特征迁移信息 out;
        out.迁移记录节点 = *n; out.场景节点 = *c.引用(迁移场景字段); out.主体存在节点 = *c.引用(迁移主体字段);
        out.原特征节点 = *c.引用(迁移原特征字段); out.新特征节点 = *c.引用(迁移新特征字段);
        out.当前需求节点 = *c.引用(迁移当前需求字段); out.迁移当前状态节点 = c.引用(迁移当前状态字段, false);
        要求需求物理(out.新特征节点 == F);
        std::map<std::int64_t, 新需求特征迁移来源项> 有序;
        for (const auto& 项 : c.引用组(迁移来源项字段)) {
            const auto s = 全局基础数据集.查询完整节点结构(项);
            要求需求物理(s.状态 == 基础结构操作状态::已完成 && s.结构);
            需求物理游标 v{*s.结构, {}};
            要求需求物理(v.引用(节点类型字段) == 需求迁移来源项类型);
            const auto 序号 = *v.数值(迁移项序号字段);
            新需求特征迁移来源项 r{*v.引用(迁移项需求字段), *v.引用(迁移项动作字段),
                *v.引用(迁移项前状态字段), *v.引用(迁移项后状态字段)};
            v.完成(); 要求需求物理(序号 >= 0 && 有序.emplace(序号, r).second);
        }
        c.完成(); 要求需求物理(!有序.empty());
        std::set<稳定编码> D组;
        for (const auto& [序号, 项] : 有序) {
            要求需求物理(序号 == static_cast<std::int64_t>(out.有序来源组.size()) && D组.insert(项.需求节点).second);
            const auto 来源 = 读取主体需求集合发布关联(项.需求节点);
            要求需求物理(来源.状态 == 新需求操作状态::已找到 && 来源.关联
                && 来源.关联->主体存在节点 == out.主体存在节点 && 来源.关联->场景节点 == out.场景节点
                && 来源.关联->动作节点 == 项.动作节点);
            out.有序来源组.push_back(项);
        }
        要求需求物理(out.有序来源组.back().需求节点 == out.当前需求节点);
        const auto 当前F = 特征服务_.获取特征(F);
        要求需求物理(当前F.has_value());
        for (const auto D : D组) 要求需求物理(std::find(当前F->历史不同值.begin(), 当前F->历史不同值.end(), 新特征准确值{D}) != 当前F->历史不同值.end());
        return {新需求操作状态::已找到, std::move(out)};
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求迁移映射", L"迁移结构或来源读回故障"); }
}

新需求特征迁移读取结果 新_需求类::读取需求特征迁移身份保护(
    稳定编码 R, std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 新需求操作状态;
    using B = 基础结构操作状态;
    using V = 基础节点组追加状态;
    if (!有效(R)) return {S::入口拒绝};
    try {
        std::lock_guard 锁(新需求互斥);
        if (!有效(需求迁移记录类型) || !有效(需求迁移登记字段)) return {S::尚未初始化};
        std::map<稳定编码,基础联合节点快照> 批;
        const auto 取 = [&](稳定编码 n) -> const 基础联合节点快照& {
            if (const auto i = 批.find(n); i != 批.end()) return i->second;
            auto r = 全局基础数据集.查询节点组完整结构({n});
            if (r.状态 == B::资源失败) throw S::资源失败;
            if (r.状态 == B::节点不存在 || (r.状态 == B::已完成 && r.节点组.size() == 1 &&
                !r.节点组.front().快照)) throw (n == R ? S::需求不存在 : S::前提已变化);
            if (r.状态 != B::已完成 || r.节点组.size() != 1 || !r.节点组.front().快照)
                throw S::结构不一致;
            return 批.emplace(n,std::move(*r.节点组.front().快照)).first->second;
        };
        const auto& 根 = 取(R);
        // 先核真的迁移物理类型，不能将任务迁移或索引条目当成这条事实。
        const auto 类型 = std::ranges::find(根.结构.字段组,节点类型字段,&基础字段关系::字段节点);
        if (类型 == 根.结构.字段组.end() || 类型->内容 != 基础字段内容{需求迁移记录类型})
            return {S::入口拒绝};
        需求物理游标 c{根.结构,{}};
        (void)c.引用(节点类型字段);
        新需求特征迁移信息 out;
        out.迁移记录节点 = R;
        out.场景节点 = *c.引用(迁移场景字段);
        out.主体存在节点 = *c.引用(迁移主体字段);
        out.原特征节点 = *c.引用(迁移原特征字段);
        out.新特征节点 = *c.引用(迁移新特征字段);
        out.当前需求节点 = *c.引用(迁移当前需求字段);
        out.迁移当前状态节点 = c.引用(迁移当前状态字段,false);
        const auto& F = 取(out.新特征节点);
        bool 登记 = false;
        for (const auto& f : F.结构.字段组) if (f.字段节点 == 需求迁移登记字段) {
            if (登记 || f.内容 != 基础字段内容{R}) return {S::结构不一致};
            登记 = true;
        }
        if (!登记) return {S::正式材料暂不可用};
        (void)取(out.原特征节点); (void)取(out.场景节点); (void)取(out.主体存在节点);
        if (out.迁移当前状态节点) (void)取(*out.迁移当前状态节点);
        std::map<std::int64_t,新需求特征迁移来源项> 有序;
        std::set<稳定编码> D组;
        for (const auto I : c.引用组(迁移来源项字段)) {
            需求物理游标 v{取(I).结构,{}};
            要求需求物理(v.引用(节点类型字段) == 需求迁移来源项类型);
            const auto n = *v.数值(迁移项序号字段);
            新需求特征迁移来源项 x{*v.引用(迁移项需求字段),*v.引用(迁移项动作字段),
                *v.引用(迁移项前状态字段),*v.引用(迁移项后状态字段)};
            v.完成();
            if (n < 0 || !有序.emplace(n,x).second || !D组.insert(x.需求节点).second)
                return {S::结构不一致};
            const auto& D = 取(x.需求节点);
            const auto 已发表 = 读取主体需求集合发布关联(x.需求节点);
            if (已发表.状态 != S::已找到) return {已发表.状态};
            if (!已发表.关联 || 已发表.关联->主体存在节点 != out.主体存在节点 ||
                已发表.关联->场景节点 != out.场景节点 || 已发表.关联->动作节点 != x.动作节点)
                return {S::结构不一致};
            const auto 持有 = [&](稳定编码 key,稳定编码 id) {
                return std::ranges::count_if(D.结构.字段组,[&](const auto& f){
                    return f.字段节点 == key && f.内容 == 基础字段内容{id};
                }) == 1;
            };
            if (!持有(集合发布场景字段,out.场景节点) || !持有(集合发布动作字段,x.动作节点))
                return {S::前提已变化};
            (void)取(x.动作节点); (void)取(x.前状态节点); (void)取(x.后状态节点);
        }
        c.完成();
        for (const auto& [i,x] : 有序) {
            if (i != static_cast<std::int64_t>(out.有序来源组.size())) return {S::结构不一致};
            out.有序来源组.push_back(x);
        }
        if (out.有序来源组.empty() || out.有序来源组.back().需求节点 != out.当前需求节点)
            return {S::结构不一致};
        auto 实例 = 特征服务_.读取特征完整保护(out.新特征节点);
        using F状态 = 新特征完整读取状态;
        if (实例.状态 == F状态::资源失败) return {S::资源失败};
        if (实例.状态 != F状态::已读取 || !实例.信息 || 实例.信息->完整保护组.empty())
            return {S::前提已变化};
        for (const auto D : D组)
            if (std::ranges::find(实例.信息->特征.历史不同值,新特征准确值{D}) ==
                实例.信息->特征.历史不同值.end()) return {S::结构不一致};
        for (auto& s : 实例.信息->完整保护组) {
            const auto [it,新] = 批.try_emplace(s.结构.节点.编码,std::move(s));
            if (!新) {
                const auto& old = it->second;
                if (old.结构.节点 != s.结构.节点 || old.结构.字段组 != s.结构.字段组 ||
                    old.入向字段组 != s.入向字段组 || old.入向外部关系组 != s.入向外部关系组 ||
                    old.出向外部关系组 != s.出向外部关系组) return {S::前提已变化};
            }
        }
        std::vector<基础联合节点快照> 证据;
        for (auto& [_,s] : 批) 证据.push_back(std::move(s));
        const auto 核验 = 全局基础数据集.核验联合节点预期(证据);
        if (核验 == V::资源失败) return {S::资源失败};
        if (核验 != V::已完成) return {S::前提已变化};
        保护 = std::move(证据);
        return {S::已找到,std::move(out)};
    } catch (S s) { return {s}; }
      catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::结构不一致}; }
}

新需求特征迁移准备结果 新_需求类::准备需求特征迁移(const 新需求特征事实凭据& 凭据) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto& a = 凭据.依据(); const auto& x = a.已核验输入;
        要求需求物理(x.用途 == 新需求特征事实用途::旧集合迁移 && !x.动作节点 && !x.实际状态节点
            && 有效(x.原特征节点) && 有效(x.新特征节点) && !x.有序来源组.empty()
            && x.有序来源组.back().需求节点 == x.当前需求节点);
        const auto 已有 = 读取需求特征迁移(x.新特征节点);
        if (已有.信息) {
            const auto& m = *已有.信息;
            要求需求物理(m.场景节点 == x.场景节点 && m.主体存在节点 == x.主体存在节点
                && m.原特征节点 == x.原特征节点 && m.当前需求节点 == x.当前需求节点 && m.有序来源组 == x.有序来源组);
            return {新需求操作状态::已复用, {}};
        }
        基础节点组追加请求 请求;
        if (!加入需求完整保护(请求, a.完整保护组)) return {新需求操作状态::前提已变化, {}};
        基础组内新节点 映射;
        映射.字段组 = {{节点类型字段, 需求迁移记录类型}, {迁移场景字段, x.场景节点}, {迁移主体字段, x.主体存在节点},
            {迁移原特征字段, x.原特征节点}, {迁移新特征字段, x.新特征节点}, {迁移当前需求字段, x.当前需求节点}};
        请求.新节点组.push_back(std::move(映射));
        std::set<稳定编码> 已见;
        for (const auto& 项 : x.有序来源组) {
            要求需求物理(已见.insert(项.需求节点).second);
            const auto D = 获取需求(项.需求节点);
            const auto 来源 = 读取主体需求集合发布关联(项.需求节点);
            要求需求物理(D && D->执行域 == 新需求执行域::被认知 && D->认知来源 && D->需求主体存在节点 == x.主体存在节点
                && 来源.关联 && 来源.关联->场景节点 == x.场景节点 && 来源.关联->动作节点 == 项.动作节点);
            const auto 身份 = 读取需求节点引用身份(项.需求节点);
            要求需求物理(身份.状态 == 特征概念规则状态::已完成 && 身份.身份);
            if (!加入需求完整保护(请求, 身份.身份保护)) return {新需求操作状态::前提已变化, {}};
            const auto i = 请求.新节点组.size();
            请求.新节点组.push_back({{{节点类型字段, 需求迁移来源项类型}, {迁移项需求字段, 项.需求节点},
                {迁移项动作字段, 项.动作节点}, {迁移项前状态字段, 项.前状态节点}, {迁移项后状态字段, 项.后状态节点},
                {迁移项序号字段, 基础值{基础原始值{static_cast<std::int64_t>(i - 1)}}}}});
            请求.新节点组[0].字段组.push_back({迁移来源项字段, 基础组内节点引用{i}});
        }
        请求.追加字段组.push_back({x.新特征节点, 需求迁移登记字段, 基础组内节点引用{0}});
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 == 基础节点组追加状态::预期不符) return {新需求操作状态::前提已变化, {}};
        要求需求物理(封存.状态 == 基础节点组追加状态::已完成 && 封存.片段);
        // 世界封存保护的全部快照已原样进入本片段；只读片段不另造可变证明。
        auto 内容 = std::make_unique<新需求特征迁移准备::实现>();
        内容->owner = this; 内容->输入 = x; 内容->封存 = *封存.片段;
        return {新需求操作状态::已建立, 新需求特征迁移准备{std::move(内容)}};
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备需求迁移", L"迁移证据或封存工程故障"); }
}
void 新_需求类::完成需求特征迁移核心(const 新需求特征迁移准备& p, const 基础片段发布回执& r) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        要求需求物理(p.实现_ && p.实现_->owner == this); p.实现_->核对();
        要求需求物理(r.对应片段(p.片段()) && r.新节点组().size() == p.实现_->输入.有序来源组.size() + 1);
        const auto m = 读取需求特征迁移(p.实现_->输入.新特征节点);
        要求需求物理(m.信息 && m.信息->迁移记录节点 == r.新节点组()[0]
            && m.信息->有序来源组 == p.实现_->输入.有序来源组);
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"完成需求迁移核心", L"回执或映射读回不符"); }
}
新需求操作状态 新_需求类::完成需求特征迁移状态(稳定编码 F, const 新需求特征事实凭据& 凭据) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto& a = 凭据.依据(); const auto& x = a.已核验输入;
        要求需求物理(x.用途 == 新需求特征事实用途::迁移当前状态 && x.新特征节点 == F && x.实际状态节点 && !x.动作节点);
        const auto m = 读取需求特征迁移(F); 要求需求物理(m.信息.has_value());
        const auto& v = *m.信息;
        要求需求物理(v.场景节点 == x.场景节点 && v.主体存在节点 == x.主体存在节点 && v.原特征节点 == x.原特征节点
            && v.当前需求节点 == x.当前需求节点 && v.有序来源组 == x.有序来源组);
        if (v.迁移当前状态节点) { 要求需求物理(v.迁移当前状态节点 == x.实际状态节点); return 新需求操作状态::已复用; }
        基础节点组追加请求 请求;
        if (!加入需求完整保护(请求, a.完整保护组)) return 新需求操作状态::前提已变化;
        const auto 快照 = 需求当前完整快照(v.迁移记录节点); 要求需求物理(快照.has_value());
        if (!加入需求完整保护(请求, {*快照})) return 新需求操作状态::前提已变化;
        请求.追加字段组.push_back({v.迁移记录节点, 迁移当前状态字段, *x.实际状态节点});
        const auto r = 需求封存联合追加(std::move(请求), a.保护片段);
        if (r == 新需求操作状态::前提已变化) return r;
        const auto 后 = 读取需求特征迁移(F); 要求需求物理(后.信息 && 后.信息->迁移当前状态节点 == x.实际状态节点);
        return 新需求操作状态::已建立;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"完成需求迁移状态", L"状态凭据绑定或发表故障"); }
}

新需求特征迁移派生准备结果 新_需求类::准备需求特征迁移派生(稳定编码 F, const 新需求特征事实凭据& 凭据) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto& a = 凭据.依据(); const auto& x = a.已核验输入;
        要求需求物理(x.用途 == 新需求特征事实用途::旧集合迁移 && x.新特征节点 == F);
        const auto m = 读取需求特征迁移(F); 要求需求物理(m.信息.has_value());
        const auto& v = *m.信息;
        要求需求物理(v.场景节点 == x.场景节点 && v.主体存在节点 == x.主体存在节点 && v.原特征节点 == x.原特征节点
            && v.当前需求节点 == x.当前需求节点 && v.有序来源组 == x.有序来源组 && !v.有序来源组.empty());
        const auto 特征 = 特征服务_.获取特征(F);
        要求需求物理(特征 && 特征->当前值 == std::optional<新特征准确值>{新特征准确值{x.当前需求节点}});
        const auto 定义 = 特征概念服务_.获取特征概念(特征->特征概念节点);
        要求需求物理(定义 && 定义->材料类型 == 特征概念材料物理类型::需求节点引用 && 定义->比较规则 == 特征概念比较规则::需求身份精确);
        基础节点组追加请求 请求;
        if (!加入需求完整保护(请求, a.完整保护组)) return {新需求操作状态::前提已变化, {}};
        std::vector<稳定编码> 编码{F, v.迁移记录节点};
        for (const auto& f : 全局基础数据集.查询字段(v.迁移记录节点, 迁移来源项字段)) {
            const auto* n = std::get_if<稳定编码>(&f.内容); 要求需求物理(n); 编码.push_back(*n);
        }
        for (const auto& 项 : 特征->历史不同值) {
            const auto* D = std::get_if<稳定编码>(&项); 要求需求物理(D);
            const auto 身份 = 读取需求节点引用身份(*D); 要求需求物理(身份.状态 == 特征概念规则状态::已完成 && 身份.身份);
            if (!加入需求完整保护(请求, 身份.身份保护)) return {新需求操作状态::前提已变化, {}};
        }
        for (const auto n : 编码) {
            const auto s = 需求当前完整快照(n); 要求需求物理(s.has_value());
            if (!加入需求完整保护(请求, {*s})) return {新需求操作状态::前提已变化, {}};
        }
        const auto f = std::find_if(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(), [&](const auto& s) { return s.结构.节点.编码 == F; });
        要求需求物理(f != 请求.预期联合节点组.end());
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 == 基础节点组追加状态::预期不符) return {新需求操作状态::前提已变化, {}};
        要求需求物理(封存.状态 == 基础节点组追加状态::已完成 && 封存.片段);
        const auto 类型根 = 取得特征类型根(定义->节点, 特征概念服务_); 要求需求物理(类型根.has_value());
        auto 内容 = std::make_unique<新需求特征迁移派生凭据::实现>(新需求特征迁移派生依据{
            x.场景节点, x.主体存在节点, x.原特征节点, F, *类型根,
            x.当前需求节点, v.有序来源组.back().后状态节点, *f, 请求.预期联合节点组, *封存.片段}, this);
        return {新需求操作状态::已建立, 新需求特征迁移派生凭据{std::move(内容)}};
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备需求迁移派生", L"映射与事实凭据核验故障"); }
}

新需求列表全集结果 新_需求类::查询全部需求列表() const noexcept {
    auto 读取 = 查询全部需求列表(std::stop_token{});
    if (auto* 结果 = std::get_if<新需求列表全集结果>(&读取)) return std::move(*结果);
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取全部需求列表", L"无停止能力的读取返回取消或无值结果。");
}

新需求列表全集可停止结果 新_需求类::查询全部需求列表(std::stop_token 停止) const noexcept {
    try { return 查询全部需求列表可抛内部(停止); }
    catch (...) { return 新需求列表全集结果{新需求操作状态::资源失败,{},{}}; }
}

新需求列表全集可停止结果 新_需求类::查询全部需求列表可抛内部(
    std::stop_token 停止,来源候选枚举保护批* 保护) const {
    新需求列表全集结果 结果;
    结果.状态 = 新需求操作状态::结构不一致;
    try {
        auto 锁 = 获取需求读取锁(停止);
        std::map<稳定编码,新需求治理信息> 需求映射;
        std::map<稳定编码,std::vector<基础联合节点快照>> 目标依据;
        auto 全集读取 = 查询全部需求可抛内部(停止, 保护, &需求映射, 保护 ? nullptr : &目标依据);
        if (std::holds_alternative<新需求读取取消>(全集读取)) throw 新需求读取取消{};
        auto* 全集结果 = std::get_if<新需求全集结果>(&全集读取);
        if (!全集结果)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取全部需求列表", L"需求全集返回无值结果。");
        const auto& 全集 = *全集结果;
        if (全集.状态 != 新需求操作状态::已找到) {
            结果.状态 = 全集.状态;
            return 结果;
        }
        检查需求读取停止(停止);
        // 同一锁内前段已核过各需求的归属。仍独立核对物理目标和列表。
        for (const auto 节点 : 全集.需求节点组) {
            检查需求读取停止(停止);
            auto it=需求映射.find(节点);
            if(it==需求映射.end() || it->second.外部要求节点) {
                auto d=读取需求治理信息可抛内部(节点,保护);
                if(!d)return 结果;
                it=需求映射.insert_or_assign(节点,std::move(*d)).first;
            }
            const auto* 信息=&it->second;
            检查需求读取停止(停止);
            if (信息->完整目标) {
                // 当前目标直接由前段投影得到。逐节点独立核对同一批物理依据；
                // 若期间有变化，仍按当前物理目标比较，不能凭无关入边改变否决目标。
                const auto 依据=目标依据.find(节点);
                if (信息->外部要求节点 || 依据==目标依据.end() || 依据->second.empty()
                    || !需求内容保护未变(依据->second)) {
                    const auto 物理 = 读取需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 节点);
                    if (物理.完整目标 != 信息->完整目标) return 结果;
                }
                检查需求读取停止(停止);
            }
            if(信息->节点!=节点)return 结果;
        }

        std::set<稳定编码> 登记列表;
        检查需求读取停止(停止);
        const auto 列表登记字段 = 全局基础数据集.查询字段(需求树根节点, 需求列表项字段);
        检查需求读取停止(停止);
        for (const auto& 字段 : 列表登记字段) {
            检查需求读取停止(停止);
            const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
            if (!节点 || !是列表项类型节点(*节点)
                || !登记列表.insert(*节点).second) return 结果;
            检查需求读取停止(停止);
        }
        std::set<稳定编码> 类型列表;
        检查需求读取停止(停止);
        const auto 列表类型字段 = 全局基础数据集.查询目标字段(需求列表项节点类型, 节点类型字段);
        检查需求读取停止(停止);
        for (const auto& 字段 : 列表类型字段) {
            检查需求读取停止(停止);
            if (!是列表项类型节点(字段.所属节点)
                || !类型列表.insert(字段.所属节点).second) return 结果;
            检查需求读取停止(停止);
        }
        if (登记列表 != 类型列表) return 结果;
        检查需求读取停止(停止);

        // 根列表与普通列表分账；普通需求可合法具有与根相同的目标。
        using 见证键=std::tuple<稳定编码,稳定编码,std::optional<稳定编码>,std::optional<稳定编码>>;
        using 列表键 = std::tuple<std::optional<新需求根角色>, 稳定编码,
            稳定编码, 新需求目标形式, std::optional<稳定编码>,
            std::optional<稳定编码>, std::optional<新需求变化方向>,std::optional<见证键>>;
        std::set<列表键> 目标键组;
        std::set<稳定编码> 已覆盖需求;
        std::vector<新需求列表项信息> 列表候选;
        for (const auto 节点 : 登记列表) {
            检查需求读取停止(停止);
            if(保护)追加来源候选枚举原始闭包保护(节点,*保护);
            // 严格物理解码一次，核类型、禁止字段、角色及成员。反查还要排除未登记节点的额外引用。
            std::optional<新需求列表项信息> 信息;
            try { 信息 = 解码需求列表物理(读取需求物理节点(节点)); }
            catch(const 需求物理读取失败& e) {
                if (e.原因 == 基础结构操作状态::资源失败) throw;
                return 结果;
            }
            const auto 根引用 = 全局基础数据集.查询目标字段(节点, 需求列表项字段);
            if (根引用.size()!=1 || 根引用.front().所属节点!=需求树根节点) return 结果;
            检查需求读取停止(停止);
            const auto& 目标 = 信息->目标;
            std::optional<见证键> cw;
            if(目标.新增成员来源见证){const auto& x=*目标.新增成员来源见证;
                cw=见证键{x.要求.源特征类型概念节点,x.基准材料节点,x.要求.指定来源主体,x.要求.指定被认知需求};}
            if (!目标键组.emplace(信息->根角色, 信息->目标存在节点,
                    目标.目标特征类型概念节点, 目标.目标形式,
                    目标.目标值域概念节点, 目标.目标比较关系概念节点,
                    目标.目标变化方向,cw).second) return 结果;
            for (const auto id : 信息->需求节点组) {
                检查需求读取停止(停止);
                const auto 反向 = 全局基础数据集.查询目标字段(id, 列表成员字段);
                if (反向.size()!=1 || 反向.front().所属节点!=节点 || !已覆盖需求.insert(id).second) return 结果;
                const auto 需求 = 需求映射.find(id);
                if (需求 == 需求映射.end()
                    || !需求->second.完整目标
                    || 需求->second.完整目标->目标存在节点 != 信息->目标存在节点
                    || 需求->second.完整目标->目标 != 目标
                    || 需求->second.根角色 != 信息->根角色) return 结果;
                检查需求读取停止(停止);
            }
            检查需求读取停止(停止);
            列表候选.push_back(std::move(*信息));
            检查需求读取停止(停止);
        }
        for (const auto& [id, d] : 需求映射) {
            检查需求读取停止(停止);
            if (已覆盖需求.contains(id) != d.完整目标.has_value()) return 结果;
        }
        检查需求读取停止(停止);
        std::vector<新需求治理信息> 需求候选;
        需求候选.reserve(需求映射.size());
        for (auto& [节点, 信息] : 需求映射) {
            检查需求读取停止(停止);
            (void)节点;
            需求候选.push_back(std::move(信息));
        }
        结果.列表项组 = std::move(列表候选);
        结果.需求组 = std::move(需求候选);
        结果.状态 = 新需求操作状态::已找到;
        检查需求读取停止(停止);
        return 结果;
    } catch (const 新需求读取取消&) {
        return 新需求读取取消{};
    }
}

// 仅核服务投影使用的正式身份和父边，不读取目标、活动状态或满足材料。
std::optional<稳定编码> 新_需求类::读取投影父需求(const 基础联合节点快照& n) {
    需求物理游标 c{n.结构, {}};
    const auto D=n.结构.节点.编码;
    要求需求物理(有效(D) && c.引用(节点类型字段)==需求节点类型
        && c.数值(需求执行域字段)==static_cast<std::int64_t>(新需求执行域::自我执行));
    std::optional<稳定编码> P;
    for(const auto& r:n.入向外部关系组) {
        if(r.类型!=基础外部关系类型::父子||r.角色或顺序!=需求父子关系角色)continue;
        要求需求物理(!P && r.目标节点==D && 有效(r.源节点) && r.源节点!=D);
        P=r.源节点;
    }
    const auto 根=c.数值(根角色字段,false);
    if(D==服务根需求节点)要求需求物理(!P && 根==static_cast<std::int64_t>(新需求根角色::服务));
    else if(D==安全根需求节点)要求需求物理(!P && 根==static_cast<std::int64_t>(新需求根角色::安全));
    else 要求需求物理(!根 && P.has_value());
    return P;
}

std::vector<稳定编码> 新_需求类::从父需求保护读取直接子项(稳定编码 P, const 基础联合节点快照& 父) {
    const auto& 字段=父.结构.字段组;
    const auto 类型=std::ranges::find(字段,节点类型字段,&基础字段关系::字段节点);
    if (!有效(P) || 父.结构.节点.编码!=P || 类型==字段.end()
        || std::ranges::count(字段,节点类型字段,&基础字段关系::字段节点)!=1
        || 类型->内容!=基础字段内容{需求节点类型})
        throw std::logic_error("invalid protected parent demand");
    std::set<稳定编码> 直接;
    for (const auto& 边:父.出向外部关系组) {
        if (边.类型!=基础外部关系类型::父子 || 边.角色或顺序!=需求父子关系角色) continue;
        if (边.源节点!=P || !有效(边.目标节点) || 边.目标节点==P || !直接.insert(边.目标节点).second)
            throw std::logic_error("invalid protected demand edge");
    }
    return {直接.begin(),直接.end()};
}

std::vector<稳定编码> 新_需求类::查询直接子需求(
    稳定编码 需求节点) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        std::vector<稳定编码> 结果;
        if (!读取需求治理信息(需求节点)) return 结果;
        for (const auto& 关系 : 查询子需求关系(需求节点)) {
            if (读取需求治理信息(关系.目标节点)) 结果.push_back(关系.目标节点);
        }
        std::sort(结果.begin(), 结果.end());
        结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
        return 结果;
    } catch (...) {
        return {};
    }
}

std::vector<稳定编码> 新_需求类::查询目标存在需求(
    稳定编码 目标存在节点) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        std::vector<稳定编码> 结果;
        for (const auto& 字段 : 全局基础数据集.查询目标字段(
            目标存在节点, 目标存在字段)) {
            if (读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 字段.所属节点)) 结果.push_back(字段.所属节点);
        }
        std::sort(结果.begin(), 结果.end());
        结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
        return 结果;
    } catch (...) {
        return {};
    }
}

新需求精确查询结果 新_需求类::按完整目标查询(
    稳定编码 目标存在节点,
    const 新需求目标定义& 目标) const noexcept {
    try { return 按完整目标查询可抛内部(目标存在节点,目标); }
    catch (...) { return 新需求精确查询结果{新需求操作状态::资源失败,{},{}}; }
}

新需求精确查询结果 新_需求类::按完整目标查询可抛内部(
    稳定编码 目标存在节点,const 新需求目标定义& 目标) const {
    新需求精确查询结果 结果;
    {
        std::lock_guard 锁(新需求互斥);
        if (!结构仍存在()) {
            结果.状态 = 新需求操作状态::尚未初始化;
            return 结果;
        }
        std::optional<新需求列表项信息> 唯一命中;
        for (const auto 列表项 : 读取多节点字段(需求树根节点, 需求列表项字段)) {
            const auto 信息 = 读取列表项信息(列表项);
            if (!信息) {
                结果.状态 = 新需求操作状态::结构不一致;
                return 结果;
            }
            if (信息->根角色) continue;
            if (信息->目标存在节点 == 目标存在节点
                && 目标相同(信息->目标, 目标)) {
                if (唯一命中) {
                    结果.状态 = 新需求操作状态::结构不一致;
                    return 结果;
                }
                唯一命中 = *信息;
            }
        }
        if (唯一命中) {
            结果.状态 = 新需求操作状态::已找到;
            结果.需求列表项节点 = 唯一命中->节点;
            结果.需求节点组 = 唯一命中->需求节点组;
            return 结果;
        }
        结果.状态 = 新需求操作状态::需求不存在;
        return 结果;
    }
}

namespace {
struct 筹办保护前提已变化 final {};
struct 筹办保护依赖未就绪 final {};
}

struct 新_需求类::筹办保护收集批 final {
    enum class 中止原因 : std::uint8_t { 无,前提已变化,依赖未就绪 };
    std::vector<基础联合节点快照> 完整保护;
    std::set<稳定编码> 已采集本域节点组;
    中止原因 原因=中止原因::无;
    [[noreturn]] void 变化() {原因=中止原因::前提已变化;throw 筹办保护前提已变化{};}
    [[noreturn]] void 未就绪() {原因=中止原因::依赖未就绪;throw 筹办保护依赖未就绪{};}
    void 合并(const std::vector<基础联合节点快照>& p) {
        if(!并需求保护(完整保护,p))变化();
    }
    基础联合节点快照 捕获(稳定编码 n) {
        const auto r=全局基础数据集.查询节点组完整结构({n});
        if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1&&r.节点组.front().查询节点==n);
        if(!r.节点组.front().快照)变化();
        要求需求物理(r.节点组.front().快照->结构.节点.编码==n);
        合并({*r.节点组.front().快照});return *r.节点组.front().快照;
    }
    特征概念定义保护信息 特征定义(const 概念_特征类& owner,稳定编码 n) {
        const auto identity=owner.读取正式概念身份保护(n);
        if(identity.状态==正式概念读取状态::依赖未就绪)未就绪();
        if(identity.状态==正式概念读取状态::前提已变化)变化();
        要求需求物理(identity.状态==正式概念读取状态::已读取&&identity.身份&&identity.身份->概念节点==n
            &&!identity.身份->完整保护组.empty());
        合并(identity.身份->完整保护组);
        const auto r=owner.读取特征概念定义保护(n);
        if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        if(r.前提已变化)变化();
        要求需求物理(r.状态==基础结构操作状态::已完成&&r.信息&&r.信息->定义.节点==n&&!r.预期节点组.empty());
        合并(r.预期节点组);return *r.信息;
    }
    二次特征概念信息 二次定义(const 概念_二次特征类& owner,const 概念_特征类& fc,稳定编码 n) {
        const auto identity=owner.读取正式概念身份保护(n);
        if(identity.状态==正式概念读取状态::依赖未就绪)未就绪();
        if(identity.状态==正式概念读取状态::前提已变化)变化();
        要求需求物理(identity.状态==正式概念读取状态::已读取&&identity.身份&&identity.身份->概念节点==n
            &&!identity.身份->完整保护组.empty());
        合并(identity.身份->完整保护组);
        const auto r=owner.读取二次特征定义保护(n);
        if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        if(r.前提已变化)变化();
        要求需求物理(r.状态==基础结构操作状态::已完成&&r.信息&&r.信息->节点==n&&!r.预期节点组.empty());
        合并(r.预期节点组);
        for(const auto& input:r.信息->输入定义组)if(input.特征类型概念节点)(void)特征定义(fc,*input.特征类型概念节点);
        if(r.信息->参照特征概念节点)(void)特征定义(fc,*r.信息->参照特征概念节点);
        (void)特征定义(fc,r.信息->输出特征概念.节点);
        return *r.信息;
    }
    bool 比较适用(const 二次特征概念信息& comparison,稳定编码 FT,稳定编码 domain,const 概念_特征类& fc) {
        std::map<稳定编码,稳定编码> roots;
        for(const auto& input:comparison.输入定义组)if(input.特征类型概念节点)
            roots.emplace(*input.特征类型概念节点,特征定义(fc,*input.特征类型概念节点).实例所属特征类型);
        return 比较关系适用纯判据(comparison,FT,domain,[&](稳定编码 C)->std::optional<稳定编码>{
            const auto it=roots.find(C);return it==roots.end() ? std::nullopt : std::optional{it->second};
        });
    }
    void 核同() {if(!需求内容保护未变(完整保护))变化();}
};

void 新_需求类::追加筹办本域保护(稳定编码 Ds,筹办保护收集批& 批,bool 来源枚举读取) const {
    if(!结构已初始化())批.未就绪();
    (void)批.捕获(需求树根节点);
    std::vector<稳定编码> pending{Ds,安全根需求节点,服务根需求节点};
    // 根登记严格读取还会核所有出生记录/来源快照，只沿本owner正式键扩展。
    for(const auto R:读取多节点字段(需求树根节点,服务取得实例登记字段))pending.push_back(R);
    for(std::size_t i=0;i<pending.size();++i) {
        const auto n=pending[i];
        if(!批.已采集本域节点组.insert(n).second)continue;
        const auto raw=批.捕获(n);
        需求物理游标 c{raw.结构,{}};
        const auto type=*c.引用(节点类型字段);
        for(const auto& f:raw.结构.字段组) {
            // 中性完整保护引用端点；不解释其它owner的字段。
            if(const auto* ref=std::get_if<稳定编码>(&f.内容)) {
                (void)批.捕获(*ref);
                if(f.字段节点==引用内容需求字段||f.字段节点==新增成员指定需求字段
                    ||f.字段节点==复合父需求字段||f.字段节点==实例父需求字段||f.字段节点==实例需求字段)
                    pending.push_back(*ref);
            }
        }
        if(type==需求节点类型) {
            if(是F承载需求(raw.结构)) {
                for(const auto slot:需求目标字段槽()) {
                    const auto ft=特征概念服务_.读取先天特征类型槽(slot);
                    if(ft.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
                    if(ft.状态==特征概念规则状态::前提已变化)批.变化();
                    if(ft.状态==特征概念规则状态::读取接口未装配||ft.状态==特征概念规则状态::值不存在)批.未就绪();
                    要求需求物理(ft.状态==特征概念规则状态::已完成&&ft.类型根);
                    批.合并(ft.完整保护组);
                }
            }
            (void)投影需求目标实例(需求目标读取上下文{特征服务_,特征概念服务_},raw.结构,&批.完整保护,来源枚举读取);
            for(const auto& f:raw.入向字段组)if(f.字段节点==列表成员字段)pending.push_back(f.所属节点);
            for(const auto& rel:raw.入向外部关系组)
                if(rel.类型==基础外部关系类型::父子&&rel.角色或顺序==需求父子关系角色)pending.push_back(rel.源节点);
            for(const auto& f:raw.结构.字段组)
                if(f.字段节点==目标新增成员见证字段||f.字段节点==复合分解来源字段||f.字段节点==服务取得实例来源字段) {
                    const auto* ref=std::get_if<稳定编码>(&f.内容);要求需求物理(ref&&有效(*ref));pending.push_back(*ref);
                }
        } else if(type==需求列表项节点类型) {
            for(const auto D:c.引用组(列表成员字段))pending.push_back(D);
        } else if(type==服务取得实例记录类型) {
            const auto record=解码服务取得实例记录物理(n,批.完整保护);
            pending.push_back(record.父需求);pending.push_back(record.需求节点);
            pending.push_back(*读取唯一节点字段(n,实例原父目标字段));
        } else if(type==实例原父目标类型) {
            const auto cw=c.引用(目标新增成员见证字段,false);if(cw)pending.push_back(*cw);
        } else 要求需求物理(type==新增成员见证类型||type==复合分解来源类型);
    }
}

void 新_需求类::追加来源候选枚举原始闭包保护(
    稳定编码 起点,来源候选枚举保护批& 批) const {
    // 先固定真实来源再沿本owner的具名引用扩展；中性端点不解释为另一领域对象。
    const auto 捕获=[&](稳定编码 n) {
        要求需求物理(有效(n));
        const auto r=全局基础数据集.查询节点组完整结构({n});
        if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1&&r.节点组.front().查询节点==n);
        if(!r.节点组.front().快照) {
            const bool 曾采=std::any_of(批.完整保护.begin(),批.完整保护.end(),[&](const auto& p){return p.结构.节点.编码==n;});
            if(曾采||!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            要求需求物理(false);
        }
        const auto& raw=*r.节点组.front().快照;
        要求需求物理(raw.结构.节点.编码==n);
        if(!并需求保护(批.完整保护,{raw}))throw 筹办保护前提已变化{};
        return raw;
    };
    std::vector<稳定编码> pending{起点};
    for(std::size_t i=0;i<pending.size();++i) {
        const auto n=pending[i];
        if(批.已捕获原始闭包节点组.contains(n))continue;
        const auto raw=捕获(n);
        批.已捕获原始闭包节点组.insert(n);
        需求物理游标 c{raw.结构,{}};const auto type=*c.引用(节点类型字段);
        if(n==需求树根节点)要求需求物理(type==需求树根节点类型);
        要求需求物理(type==需求树根节点类型||type==需求节点类型||type==需求列表项节点类型
            ||type==服务取得实例记录类型||type==实例原父目标类型||type==新增成员见证类型||type==复合分解来源类型);
        for(const auto& f:raw.结构.字段组) {
            const auto* ref=std::get_if<稳定编码>(&f.内容);
            if(!ref)continue;
            (void)捕获(*ref);
            bool 展开=false;
            if(type==需求树根节点类型)展开=f.字段节点==安全根登记字段||f.字段节点==服务根登记字段
                ||f.字段节点==需求列表项字段||f.字段节点==被认知需求登记字段
                ||f.字段节点==新增成员见证登记字段||f.字段节点==服务取得实例登记字段;
            else if(type==需求节点类型)展开=f.字段节点==引用内容需求字段||f.字段节点==目标新增成员见证字段
                ||f.字段节点==复合分解来源字段||f.字段节点==服务取得实例来源字段;
            else if(type==需求列表项节点类型)展开=f.字段节点==列表成员字段
                ||f.字段节点==目标新增成员见证字段||f.字段节点==引用内容需求字段;
            else if(type==服务取得实例记录类型)展开=f.字段节点==实例父需求字段
                ||f.字段节点==实例需求字段||f.字段节点==实例原父目标字段;
            else if(type==实例原父目标类型)展开=f.字段节点==所属实例记录字段
                ||f.字段节点==目标新增成员见证字段||f.字段节点==引用内容需求字段;
            else if(type==新增成员见证类型)展开=f.字段节点==新增成员指定需求字段;
            else if(type==复合分解来源类型)展开=f.字段节点==复合父需求字段
                ||f.字段节点==引用内容需求字段||f.字段节点==目标新增成员见证字段;
            if(展开)pending.push_back(*ref);
        }
        if(type==需求节点类型) {
            for(const auto& f:raw.入向字段组)if(f.字段节点==列表成员字段)pending.push_back(f.所属节点);
            for(const auto& rel:raw.入向外部关系组)
                if(rel.类型==基础外部关系类型::父子&&rel.角色或顺序==需求父子关系角色)pending.push_back(rel.源节点);
            for(const auto& rel:raw.出向外部关系组)
                if(rel.类型==基础外部关系类型::父子&&rel.角色或顺序==需求父子关系角色)pending.push_back(rel.目标节点);
        }
    }
}

void 新_需求类::追加来源候选枚举固定保护(来源候选枚举保护批& 批) const {
    if(!结构已初始化()||!有效(安全根需求节点)||!有效(服务根需求节点))throw 筹办保护依赖未就绪{};
    auto nodes=需求结构固定节点组();
    nodes.push_back(安全根需求节点);nodes.push_back(服务根需求节点);
    std::sort(nodes.begin(),nodes.end());nodes.erase(std::unique(nodes.begin(),nodes.end()),nodes.end());
    const auto r=全局基础数据集.查询节点组完整结构(nodes);
    if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    要求需求物理(r.状态==基础结构操作状态::已完成&&r.节点组.size()==nodes.size());
    bool 缺失=false,曾采缺失=false;
    for(std::size_t i=0;i<nodes.size();++i) {
        const auto& p=r.节点组[i];要求需求物理(p.查询节点==nodes[i]);
        if(!p.快照) {
            缺失=true;
            曾采缺失=曾采缺失||std::any_of(批.完整保护.begin(),批.完整保护.end(),[&](const auto& old){return old.结构.节点.编码==nodes[i];});
            continue;
        }
        要求需求物理(p.快照->结构.节点.编码==nodes[i]);
        if(!并需求保护(批.完整保护,{*p.快照}))throw 筹办保护前提已变化{};
    }
    if(缺失) {
        if(曾采缺失||!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
        要求需求物理(false);
    }
    追加来源候选枚举原始闭包保护(需求树根节点,批);
    追加来源候选枚举原始闭包保护(安全根需求节点,批);
    追加来源候选枚举原始闭包保护(服务根需求节点,批);
}

void 新_需求类::追加来源候选枚举本域保护(稳定编码 D,来源候选枚举保护批& 批) const {
    追加来源候选枚举原始闭包保护(D,批);
    筹办保护收集批 本域;
    本域.完整保护.swap(批.完整保护);
    本域.已采集本域节点组.swap(批.已采集本域节点组);
    try {
        追加筹办本域保护(D,本域,true);
    } catch (...) {
        本域.完整保护.swap(批.完整保护);
        本域.已采集本域节点组.swap(批.已采集本域节点组);
        throw;
    }
    本域.完整保护.swap(批.完整保护);
    本域.已采集本域节点组.swap(批.已采集本域节点组);
}

新_需求类::来源准备单需求治理可停止结果 新_需求类::读取来源准备单需求治理保护(
    稳定编码 D,std::stop_token 停止) const {
    using S=来源准备治理读取状态;
    来源候选枚举保护批 批;
    批.仅当前需求=true;
    const auto 返回=[](S 状态)->来源准备单需求治理可停止结果 {
        return 来源准备单需求治理保护结果{状态,{},{}};
    };
    try {
        try {
            检查需求读取停止(停止);
            要求需求物理(有效(D));
            auto 锁=获取需求读取锁(停止);
            if(!结构已初始化())return 返回(S::尚未初始化);
            if(!有效(安全根需求节点)||!有效(服务根需求节点))throw 筹办保护依赖未就绪{};
            const auto 捕获=[&](稳定编码 n) {
                检查需求读取停止(停止);
                return 取得服务实例物理保护(n,批.完整保护);
            };
            要求需求物理(读取唯一节点字段(需求树根节点,节点类型字段)==需求树根节点类型);
            检查需求读取停止(停止);
            const auto 首读=全局基础数据集.查询节点组完整结构({D});
            if(首读.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            要求需求物理(首读.状态==基础结构操作状态::已完成&&首读.节点组.size()==1
                &&首读.节点组.front().查询节点==D);
            检查需求读取停止(停止);
            const auto& 初始=首读.节点组.front().快照;
            bool 是需求=false;
            bool 已被正式需求域引用=D==安全根需求节点||D==服务根需求节点;
            if(初始) {
                要求需求物理(初始->结构.节点.编码==D);
                if(!并需求保护(批.完整保护,{*初始}))throw 筹办保护前提已变化{};
                const auto 类型=需求物理游标{初始->结构,{}}.引用(节点类型字段,false);
                是需求=类型&&*类型==需求节点类型;
                已被正式需求域引用=已被正式需求域引用
                    ||std::any_of(初始->入向字段组.begin(),初始->入向字段组.end(),[](const auto& f) {
                        return f.字段节点==安全根登记字段||f.字段节点==服务根登记字段
                            ||f.字段节点==被认知需求登记字段||f.字段节点==列表成员字段;
                    });
                const auto 是需求父子=[](const auto& r) {
                    return r.类型==基础外部关系类型::父子&&r.角色或顺序==需求父子关系角色;
                };
                已被正式需求域引用=已被正式需求域引用
                    ||std::any_of(初始->入向外部关系组.begin(),初始->入向外部关系组.end(),是需求父子)
                    ||std::any_of(初始->出向外部关系组.begin(),初始->出向外部关系组.end(),是需求父子);
            }
            if(!是需求) {
                if(!批.完整保护.empty()&&!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
                要求需求物理(!已被正式需求域引用);
                检查需求读取停止(停止);
                return 来源准备单需求治理保护结果{S::需求不存在,{},std::move(批.完整保护)};
            }
            检查需求读取停止(停止);
            const auto 预采附属=[&](const 基础节点结构& raw) {
                for(const auto& f:raw.字段组) {
                    if(f.字段节点!=目标新增成员见证字段&&f.字段节点!=需求首次发布首状态字段
                        &&f.字段节点!=集合发布场景字段&&f.字段节点!=集合发布动作字段
                        &&f.字段节点!=服务需求取得执行字段)continue;
                    const auto* n=std::get_if<稳定编码>(&f.内容);
                    要求需求物理(n&&有效(*n));
                    (void)捕获(*n);
                }
            };
            预采附属(初始->结构);
            for(const auto& f:初始->结构.字段组) {
                if(f.字段节点!=复合分解来源字段&&f.字段节点!=服务取得实例来源字段)continue;
                const auto* n=std::get_if<稳定编码>(&f.内容);
                要求需求物理(n&&有效(*n));
                const auto 附属=捕获(*n);
                if(f.字段节点==复合分解来源字段)预采附属(附属.结构);
                else {
                    const auto saved=需求物理游标{附属.结构,{}}.引用(实例原父目标字段);
                    const auto 原目标=捕获(*saved);
                    预采附属(原目标.结构);
                }
            }
            auto 信息=读取需求治理信息可抛内部(D,&批);
            检查需求读取停止(停止);
            if(!信息)throw 筹办保护前提已变化{};
            要求需求物理(信息->节点==D&&!批.完整保护.empty());
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            检查需求读取停止(停止);
            return 来源准备单需求治理保护结果{S::已读取,std::move(信息),std::move(批.完整保护)};
        } catch(const 需求物理读取失败& e) {
            if(e.原因==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(!批.完整保护.empty()&&!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            throw;
        }
    } catch(const 新需求读取取消&) {return 新需求读取取消{};}
    catch(const 筹办保护前提已变化&) {return 返回(S::前提已变化);}
    catch(const 筹办保护依赖未就绪&) {return 返回(S::依赖未就绪);}
    catch(新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::前提已变化)return 返回(S::前提已变化);
        if(s==新需求目标定义核验状态::依赖未就绪)return 返回(S::依赖未就绪);
        if(s==新需求目标定义核验状态::资源失败)return 返回(S::资源失败);
        throw;
    } catch(const std::bad_alloc&) {return 返回(S::资源失败);}
    catch(const std::length_error&) {return 返回(S::资源失败);}
}

新_需求类::来源准备自我列表域可停止结果 新_需求类::读取来源准备自我列表域保护(
    std::stop_token 停止) const {
    using S=来源准备治理读取状态;
    来源候选枚举保护批 批;
    const auto 返回=[](S 状态)->来源准备自我列表域可停止结果 {
        return 来源准备自我列表域保护结果{状态,{},{},{}};
    };
    try {
        try {
            检查需求读取停止(停止);
            auto 锁=获取需求读取锁(停止);
            if(!结构已初始化())return 返回(S::尚未初始化);
            检查需求读取停止(停止);
            auto 读取=查询全部需求列表可抛内部(停止,&批);
            if(std::holds_alternative<新需求读取取消>(读取))return 新需求读取取消{};
            auto* 结果=std::get_if<新需求列表全集结果>(&读取);
            要求需求物理(结果!=nullptr);
            检查需求读取停止(停止);
            if(结果->状态==新需求操作状态::资源失败)return 返回(S::资源失败);
            if(结果->状态==新需求操作状态::前提已变化)return 返回(S::前提已变化);
            if(结果->状态==新需求操作状态::目标内容依赖未就绪)return 返回(S::依赖未就绪);
            // 已初始化但结构不存在/覆盖不一致，不降为正常空域或未初始化。
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            要求需求物理(结果->状态==新需求操作状态::已找到
                &&!结果->列表项组.empty()&&!结果->需求组.empty()&&!批.完整保护.empty());
            检查需求读取停止(停止);
            return 来源准备自我列表域保护结果{S::已读取,std::move(结果->列表项组),
                std::move(结果->需求组),std::move(批.完整保护)};
        } catch(const 需求物理读取失败& e) {
            if(e.原因==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            throw;
        }
    } catch(const 新需求读取取消&) {return 新需求读取取消{};}
    catch(const 筹办保护前提已变化&) {return 返回(S::前提已变化);}
    catch(const 筹办保护依赖未就绪&) {return 返回(S::依赖未就绪);}
    catch(新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::前提已变化)return 返回(S::前提已变化);
        if(s==新需求目标定义核验状态::依赖未就绪)return 返回(S::依赖未就绪);
        if(s==新需求目标定义核验状态::资源失败)return 返回(S::资源失败);
        throw;
    } catch(const std::bad_alloc&) {return 返回(S::资源失败);}
    catch(const std::length_error&) {return 返回(S::资源失败);}
}

新服务取得目标实例结果 新_需求类::读取服务取得目标实例核心可抛内部(
    稳定编码 父取得任务,稳定编码 目标槽类型,const std::vector<稳定编码>& 正式根路径,
    std::optional<稳定编码> 限定H,新服务取得目标实例结果& 前缀) const {
    using 状态=新服务取得目标实例状态;
    using 角色状态=服务取得角色核验批::状态值;
    来源候选枚举保护批 批;
    const auto 返回=[&](状态 当前状态) {
        前缀.状态=当前状态;
        if(前缀.信息||(当前状态==状态::未找到&&!限定H))
            前缀.完整保护=std::move(批.完整保护);
        return 前缀;
    };
    try {
        try {
            std::lock_guard 锁(新需求互斥);
            if(!有效(父取得任务)||!有效(目标槽类型)||!正式根路径.empty()||(限定H&&!有效(*限定H)))
                return 返回(状态::输入不适用);
            if(!结构已初始化())return 返回(状态::依赖未就绪);
            // 固定三端点的完整入向域及全部正式raw闭包，先采保护再作严格结构核验。
            追加来源候选枚举固定保护(批);
            (void)取得服务实例物理保护(父取得任务,批.完整保护);
            const auto 槽=特征概念服务_.读取特征概念定义保护(目标槽类型);
            if(槽.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(槽.前提已变化)throw 筹办保护前提已变化{};
            if(槽.状态==基础结构操作状态::节点不存在)return 返回(状态::输入不适用);
            要求需求物理(槽.状态==基础结构操作状态::已完成&&槽.信息&&!槽.预期节点组.empty());
            if(槽.信息->类型根!=目标槽类型)return 返回(状态::输入不适用);
            if(!并需求保护(批.完整保护,槽.预期节点组))throw 筹办保护前提已变化{};
            (void)读取需求根登记物理();
            bool 同槽冲突=false;
            for(const auto 记录节点:读取多节点字段(需求树根节点,服务取得实例登记字段)) {
                auto 记录=解码服务取得实例记录物理(记录节点,批.完整保护);
                if(记录.键.父取得任务!=父取得任务||记录.键.目标槽类型!=目标槽类型
                    ||记录.键.正式根路径!=正式根路径)continue;
                // 不能先按H过滤；第二个同槽R无论H相同与否都违反唯一绑定。
                if(前缀.信息)同槽冲突=true;
                else 前缀.信息=std::move(记录);
            }
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            要求需求物理(!同槽冲突);
            if(!前缀.信息)return 返回(状态::未找到);
            auto& 信息=*前缀.信息;
            前缀.状态=状态::已出生待补骨架;
            if(限定H&&*限定H!=信息.键.服务对象)return 返回(状态::绑定冲突);
            const auto 角色=读取服务取得角色核验批(信息.键.服务对象,信息.人类概念,信息.需求身份概念,信息.完整内容概念);
            switch(角色.状态) {
            case 角色状态::已核验:break;
            case 角色状态::输入不适用:case 角色状态::前提已变化:throw 筹办保护前提已变化{};
            case 角色状态::依赖未就绪:throw 筹办保护依赖未就绪{};
            case 角色状态::资源失败:throw std::bad_alloc{};
            default:要求需求物理(false);
            }
            要求需求物理(!角色.完整保护.empty());
            if(!并需求保护(批.完整保护,角色.完整保护))throw 筹办保护前提已变化{};
            // 沿唯一治理读取核心收集真实五F/FT依赖，不要求当前需求内容已经满足。
            const auto 父需求=读取需求治理信息可抛内部(信息.父需求,&批);
            if(!父需求||父需求->执行域!=新需求执行域::自我执行
                ||父需求->完整目标!=std::optional{信息.原父目标})throw 筹办保护前提已变化{};
            const auto 原目标=*读取唯一节点字段(信息.出生记录,实例原父目标字段);
            if(读取唯一节点字段(信息.父需求,目标新增成员见证字段)!=读取唯一节点字段(原目标,目标新增成员见证字段))
                throw 筹办保护前提已变化{};
            const auto 需求=读取需求治理信息可抛内部(信息.需求节点,&批);
            要求需求物理(需求&&需求->执行域==新需求执行域::被认知
                &&需求->需求主体存在节点==信息.键.服务对象);
            const auto 原始需求=取得服务实例物理保护(信息.需求节点,批.完整保护);
            信息.骨架就绪=是F承载需求(原始需求.结构);
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            return 返回(信息.骨架就绪 ? 状态::已复用 : 状态::已出生待补骨架);
        } catch(const 需求物理读取失败& 错误) {
            if(错误.原因==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(错误.原因==基础结构操作状态::节点不存在)throw 筹办保护前提已变化{};
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            throw;
        }
    } catch(const 筹办保护前提已变化&) {return 返回(状态::前提已变化);}
    catch(const 筹办保护依赖未就绪&) {return 返回(状态::依赖未就绪);}
    catch(新需求目标定义核验状态 当前状态) {
        if(当前状态==新需求目标定义核验状态::前提已变化)return 返回(状态::前提已变化);
        if(当前状态==新需求目标定义核验状态::依赖未就绪)return 返回(状态::依赖未就绪);
        if(当前状态==新需求目标定义核验状态::资源失败)return 返回(状态::资源失败);
        if(前缀.信息&&!批.完整保护.empty())前缀.完整保护=std::move(批.完整保护);
        throw;
    } catch(...) {
        if(前缀.信息&&!批.完整保护.empty())前缀.完整保护=std::move(批.完整保护);
        throw;
    }
}

新服务取得目标实例结果 新_需求类::读取服务取得目标槽实例(
    稳定编码 父取得任务,稳定编码 目标槽类型,const std::vector<稳定编码>& 正式根路径) const noexcept {
    using 状态=新服务取得目标实例状态;
    新服务取得目标实例结果 前缀;
    try {return 读取服务取得目标实例核心可抛内部(父取得任务,目标槽类型,正式根路径,std::nullopt,前缀);}
    catch(const 需求物理读取失败& 错误) {
        if(错误.原因!=基础结构操作状态::资源失败)
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取服务取得目标槽实例",L"正式槽实例或需求结构损坏。");
        前缀.状态=状态::资源失败;
    } catch(const std::bad_alloc&) {前缀.状态=状态::资源失败;}
    catch(const std::length_error&) {前缀.状态=状态::资源失败;}
    catch(...) {工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取服务取得目标槽实例",L"实例正式读取工程故障；保留已出生事实。");}
    if(!前缀.信息)前缀.完整保护.clear();
    return 前缀;
}

新来源前驱候选枚举结果 新_需求类::读取服务取得主体被认知需求候选保护(稳定编码 H) const noexcept {
    using S=新来源前驱候选枚举状态;
    来源候选枚举保护批 批;
    try {
        try {
            if(!有效(H))return {S::输入不适用,{},{},{},{}};
            const auto identity=存在服务_.读取存在身份保护(H);
            if(identity.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(identity.前提已变化)throw 筹办保护前提已变化{};
            if(identity.状态==基础结构操作状态::节点不存在)return {S::输入不适用,{},{},{},{}};
            if(identity.状态==基础结构操作状态::内部不一致) {
                // 非存在对象不适用；已具有正式存在类型而身份损坏不能当普通未找到。
                要求需求物理(!存在服务_.是存在节点(H));
                return {S::输入不适用,{},{},{},{}};
            }
            要求需求物理(identity.状态==基础结构操作状态::已完成&&identity.信息
                &&identity.信息->存在节点==H&&!identity.预期节点组.empty());
            批.完整保护=identity.预期节点组;
            std::lock_guard 锁(新需求互斥);
            std::vector<新需求治理信息> 完整治理;
            auto records=查询全部需求记录可抛内部(&批,&完整治理);
            if(records.状态==新需求操作状态::尚未初始化)throw 筹办保护依赖未就绪{};
            if(records.状态==新需求操作状态::前提已变化)throw 筹办保护前提已变化{};
            if(records.状态==新需求操作状态::资源失败)throw std::bad_alloc{};
            要求需求物理(records.状态==新需求操作状态::已找到);
            std::erase_if(完整治理,[&](const auto& d){return d.需求主体存在节点!=H||d.执行域!=新需求执行域::被认知;});
            std::erase_if(records.待完善需求组,[&](const auto& d){return d.需求主体存在节点!=H||d.执行域!=新需求执行域::被认知;});
            std::set<稳定编码> 唯一D;
            for(const auto& d:完整治理)要求需求物理(有效(d.节点)&&唯一D.insert(d.节点).second
                &&d.完整目标.has_value()&&d.信息完善阶段!=新需求信息完善阶段::待完善);
            for(const auto& d:records.待完善需求组)要求需求物理(有效(d.节点)&&唯一D.insert(d.节点).second
                &&d.信息完善阶段==新需求信息完善阶段::待完善);
            要求需求物理(!批.完整保护.empty());
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            return {S::已读取,H,std::move(完整治理),std::move(records.待完善需求组),std::move(批.完整保护)};
        } catch(const 需求物理读取失败& e) {
            if(e.原因==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(!需求内容保护未变(批.完整保护))throw 筹办保护前提已变化{};
            throw;
        }
    } catch(const 筹办保护前提已变化&) {return {S::前提已变化,{},{},{},{}};}
    catch(const 筹办保护依赖未就绪&) {return {S::依赖未就绪,{},{},{},{}};}
    catch(新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::前提已变化)return {S::前提已变化,{},{},{},{}};
        if(s==新需求目标定义核验状态::依赖未就绪)return {S::依赖未就绪,{},{},{},{}};
        if(s==新需求目标定义核验状态::资源失败)return {S::资源失败,{},{},{},{}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取服务取得主体被认知需求候选保护", L"候选读取收到未约定的目标状态");
    } catch(const std::bad_alloc&) {return {S::资源失败,{},{},{},{}};}
    catch(const std::length_error&) {return {S::资源失败,{},{},{},{}};}
    catch (...) {工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取服务取得主体被认知需求候选保护", L"需求候选完整域读取工程故障");}
}

void 新_需求类::追加筹办存在值域归属保护(稳定编码 E,稳定编码 C,筹办保护收集批& 批) const {
    const auto identity=存在服务_.读取存在身份保护(E);
    if(identity.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    if(identity.前提已变化||identity.状态==基础结构操作状态::节点不存在)批.变化();
    要求需求物理(identity.状态==基础结构操作状态::已完成&&identity.信息&&identity.信息->存在节点==E
        &&!identity.预期节点组.empty());
    批.合并(identity.预期节点组);
    const auto ordinary=[&](稳定编码 n) {
        const auto r=存在概念服务_.读取普通存在概念定义保护(n);
        if(r.状态==正式概念读取状态::依赖未就绪)批.未就绪();
        if(r.状态==正式概念读取状态::前提已变化)批.变化();
        要求需求物理(r.状态==正式概念读取状态::已读取&&r.信息&&r.信息->节点==n&&!r.完整保护组.empty());
        批.合并(r.完整保护组);return *r.信息;
    };
    (void)ordinary(C);
    // CONCEPT-INFO-MEMBERSHIP：保护唯一归属算法实际读取的材料（实例关系或定义匹配，含递归）。
    const auto 判定=存在服务_.比较存在与概念信息(E,C,true);
    if(判定.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
    if(判定.状态==特征概念规则状态::前提已变化)批.变化();
    else {
        要求需求物理(判定.状态==特征概念规则状态::已完成);
        批.合并(判定.依据保护);
    }
    批.核同();
}

新行动请求筹办资格保护结果 新_需求类::读取行动请求自我需求筹办资格保护(
    const 新行动请求承接来源& sourceKey,稳定编码 Ds) const noexcept {
    using S=新行动请求筹办资格读取状态;
    using R=新行动请求来源读取状态;
    新行动请求筹办资格保护结果 out;out.需求节点=Ds;
    try {
        if(!有效(Ds)){out.状态=S::输入不适用;return out;}
        // 先锁外取得正式来源和唯一同源映射，不依赖T是否已建立。
        const auto source=读取行动请求承接来源保护(sourceKey);
        switch(source.状态) {
        case R::输入不适用:out.状态=S::输入不适用;return out;
        case R::前提已变化:out.状态=S::前提已变化;return out;
        case R::依赖未就绪:out.状态=S::依赖未就绪;return out;
        case R::资源失败:out.状态=S::资源失败;return out;
        case R::已读取:break;
        default:要求需求物理(false);
        }
        要求需求物理(source.信息&&source.信息->来源==sourceKey&&!source.完整保护.empty());
        const auto mapping=查询行动请求自我需求(sourceKey);
        if(mapping.状态==新需求操作状态::资源失败)throw std::bad_alloc{};
        if(mapping.状态==新需求操作状态::前提已变化)throw 筹办保护前提已变化{};
        if(mapping.状态==新需求操作状态::尚未初始化)throw 筹办保护依赖未就绪{};
        if(mapping.状态==新需求操作状态::认知来源不合法)throw 筹办保护前提已变化{};
        if(!需求内容保护未变(source.完整保护))throw 筹办保护前提已变化{};
        if(mapping.状态==新需求操作状态::需求不存在){out.状态=S::输入不适用;return out;}
        要求需求物理(mapping.状态==新需求操作状态::已找到&&mapping.信息&&!mapping.完整保护.empty());
        if(mapping.信息->节点!=Ds){out.状态=S::输入不适用;return out;}
        筹办保护收集批 批;
        批.合并(source.完整保护);批.合并(mapping.完整保护);
        const auto baseline=*mapping.信息;
        要求需求物理(baseline.行动请求来源==std::optional{sourceKey}&&baseline.完整目标==std::optional{source.信息->目标}
            &&baseline.需求主体存在节点==sourceKey.受请求者节点&&baseline.执行域==新需求执行域::自我执行
            &&baseline.父需求节点==服务要求结算需求_&&baseline.来源类型==新需求来源类型::行动请求);
        新需求筹办资格结果 qualification;
        {
            std::unique_lock lock(新需求互斥);
            追加筹办本域保护(Ds,批);
            const auto current=读取需求治理信息可抛内部(Ds);
            if(current!=mapping.信息)批.变化();
        }
        // 核心独占自己的需求锁层级，使特殊目标的unlock真正释放最外需求锁。
        qualification=复核筹办资格可抛内部(Ds,&批);
        // 特殊目标在原核心中按原锁序释放/重取；末尾仍核同最初来源、映射和全部事实。
        const auto fresh=查询行动请求自我需求(sourceKey);
        if(fresh.状态==新需求操作状态::资源失败)throw std::bad_alloc{};
        if(fresh.状态==新需求操作状态::尚未初始化)批.未就绪();
        if(fresh.状态==新需求操作状态::前提已变化||fresh.状态==新需求操作状态::认知来源不合法
            ||fresh.状态==新需求操作状态::需求不存在)批.变化();
        // 同源冲突若来自读取期间的目标/映射变化，先让真实旧保护识别变化。
        批.核同();
        要求需求物理(fresh.状态==新需求操作状态::已找到&&fresh.信息&&!fresh.完整保护.empty());
        if(fresh.信息!=mapping.信息)批.变化();
        批.合并(fresh.完整保护);
        {
            std::lock_guard lock(新需求互斥);
            const auto current=读取需求治理信息可抛内部(Ds);
            if(current!=mapping.信息)批.变化();
        }
        批.核同();
        if(qualification.状态==新需求筹办资格状态::资源失败)throw std::bad_alloc{};
        if(qualification.状态==新需求筹办资格状态::材料已变化)批.变化();
        要求需求物理(qualification.状态!=新需求筹办资格状态::结构不一致
            &&qualification.状态!=新需求筹办资格状态::目标定义不合法
            &&qualification.状态!=新需求筹办资格状态::需求不存在);
        if(qualification.需求)要求需求物理(qualification.需求==std::optional{投影完整需求(baseline)});
        要求需求物理(!批.完整保护.empty());
        out.状态=S::已读取;out.资格=std::move(qualification);out.完整保护=std::move(批.完整保护);return out;
    } catch(const 筹办保护前提已变化&){out.状态=S::前提已变化;}
    catch(const 筹办保护依赖未就绪&){out.状态=S::依赖未就绪;}
    catch(新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::依赖未就绪)out.状态=S::依赖未就绪;
        else if(s==新需求目标定义核验状态::资源失败)out.状态=S::资源失败;
        else {
            if(s!=新需求目标定义核验状态::前提已变化)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取行动请求筹办资格",L"未知目标保护状态。");
            out.状态=S::前提已变化;
        }
    }
    catch(const 需求物理读取失败& e) {
        if(e.原因==基础结构操作状态::节点不存在)out.状态=S::前提已变化;
        else {
            if(e.原因!=基础结构操作状态::资源失败)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取行动请求筹办资格",L"正式同源需求或本域结构损坏。");
            out.状态=S::资源失败;
        }
    }
    catch(const std::bad_alloc&){out.状态=S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取行动请求筹办资格",L"受保护资格读取工程故障；不生成资格或执行许可。");}
    out.资格.reset();out.完整保护.clear();return out;
}

新需求筹办资格结果 新_需求类::复核筹办资格(稳定编码 需求节点) const noexcept {
    return 复核普通筹办资格内部(需求节点,nullptr,nullptr);
}

新需求筹办资格结果 新_需求类::复核普通筹办资格内部(稳定编码 需求节点,
    const 新需求信息* 同批需求,const 新需求新增成员判定结果* 同批见证) const noexcept {
    for (;;) {
        const auto 读取本轮 = [&]() -> 新需求筹办资格结果 {
    using S=新需求筹办资格状态;
    const auto 状态=[](S s){新需求筹办资格结果 r;r.状态=s;return r;};
    try {return 复核筹办资格可抛内部(需求节点,nullptr,nullptr,nullptr,同批需求,同批见证);}
    catch(const std::bad_alloc&){return 状态(S::资源失败);}
    catch(const std::length_error&){return 状态(S::资源失败);}
    // 并发变化按材料已变化回筹办；依赖未就绪属合法等待。真实结构损坏仍终止。
    catch(const 筹办保护前提已变化&){return 状态(S::材料已变化);}
    catch(const 筹办保护依赖未就绪&){return 状态(S::依赖未就绪);}
    catch(新需求目标定义核验状态 s){
        if(s==新需求目标定义核验状态::前提已变化)return 状态(S::材料已变化);
        if(s==新需求目标定义核验状态::依赖未就绪)return 状态(S::依赖未就绪);
        if(s==新需求目标定义核验状态::资源失败)return 状态(S::资源失败);
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求筹办资格",L"正式目标资格收到未约定的目标核验状态");
    }
    catch(const 需求物理读取失败& e){
        if(e.原因==基础结构操作状态::资源失败)return 状态(S::资源失败);
        if(e.原因==基础结构操作状态::节点不存在)return 状态(S::材料已变化);
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求筹办资格",L"正式目标资格物理结构损坏");
    }
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求筹办资格",L"正式目标资格读取故障");}

        };
        auto 本轮 = 读取本轮();
        // 借用的见证已过期时必须连同场景批一起重取，不能在本函数循环核同旧保护。
        if (同批见证 || 本轮.状态 != 新需求筹办资格状态::材料已变化) return 本轮;
        std::this_thread::yield();
    }
}

新需求筹办资格结果 新_需求类::复核筹办资格可抛内部(稳定编码 需求节点,筹办保护收集批* 批,
    提议源收集批* 源,std::vector<基础联合节点快照>* 提议依赖,
    const 新需求信息* 同批需求,const 新需求新增成员判定结果* 同批见证) const {
    using S = 新需求筹办资格状态;
    新需求筹办资格结果 r;
    const auto 当前完整=[&]() -> std::optional<新需求信息> {
        const auto d=读取需求治理信息可抛内部(需求节点);
        return d&&d->完整目标&&(d->执行域!=新需求执行域::被认知||d->信息完善阶段==新需求信息完善阶段::已完善)
            ? std::optional{投影完整需求(*d)} : std::nullopt;
    };
        std::unique_lock 锁(新需求互斥);
        if(批)追加筹办本域保护(需求节点,*批);
        const auto 治理 = 读取需求治理信息可抛内部(需求节点);
        if (!治理) { r.状态 = S::需求不存在; return r; }
        if (!治理->完整目标||治理->信息完善阶段==新需求信息完善阶段::待完善) { r.状态 = S::需求待完善; return r; }
        r.需求 = 投影完整需求(*治理);
        const auto& d = *r.需求;
        if (d.执行域 != 新需求执行域::自我执行) return r;
        if (d.活动状态 != 新需求活动状态::活动) { r.状态 = S::需求非活动; return r; }
        if(d.目标.新增成员来源见证) {
            锁.unlock();
            auto def=核验新增成员目标定义保护({d.目标存在节点,d.目标});
            if(批) {
                if(def.状态==新需求目标定义核验状态::资源失败)throw std::bad_alloc{};
                if(def.状态==新需求目标定义核验状态::前提已变化)批->变化();
                if(def.状态==新需求目标定义核验状态::依赖未就绪)批->未就绪();
                批->合并(def.完整保护);
            }
            if(def.状态==新需求目标定义核验状态::资源失败){r.状态=S::资源失败;return r;}
            if(def.状态==新需求目标定义核验状态::前提已变化){r.状态=S::材料已变化;return r;}
            if(def.状态!=新需求目标定义核验状态::已完成)return r;
            const auto derived=二次特征概念服务_.读取二次特征定义保护(d.目标.目标特征类型概念节点);
            if(derived.状态==基础结构操作状态::资源失败){r.状态=S::资源失败;return r;}
            if(derived.前提已变化){r.状态=S::材料已变化;return r;}
            要求需求物理(derived.状态==基础结构操作状态::已完成&&derived.信息);
            if(批)批->合并(derived.预期节点组);
            if(!并需求保护(def.完整保护,derived.预期节点组)){r.状态=S::材料已变化;return r;}
            r.派生定义=derived.信息;
            if(同批见证 && (批 || !同批需求 || *同批需求!=d
                || 同批见证->状态!=新需求新增成员读取状态::已读取 || 同批见证->完整保护.empty())) {
                r.状态=S::材料已变化;return r;
            }
            // 仅借用同一次场景预读；返回前仍在需求锁内核同完整见证及定义保护。
            新需求新增成员判定结果 本次;
            if(!同批见证)本次=读取新增成员来源见证内部(需求节点,源);
            const auto& evidence=同批见证 ? *同批见证 : 本次;
            if(批) {
                if(evidence.状态==新需求新增成员读取状态::资源失败)throw std::bad_alloc{};
                if(evidence.状态==新需求新增成员读取状态::前提已变化)批->变化();
                if(evidence.状态==新需求新增成员读取状态::依赖未就绪)批->未就绪();
                批->合并(evidence.完整保护);
            }
            r.当前满足=映射新增成员目标满足(evidence);
            switch(r.当前满足->状态) {
            case 新需求当前满足状态::已满足:r.状态=S::目标已满足;break;
            case 新需求当前满足状态::需增加:
            case 新需求当前满足状态::未满足但无有向差值:r.状态=S::允许筹办;break;
            case 新需求当前满足状态::目标引用前提已变化:r.状态=S::材料已变化;break;
            case 新需求当前满足状态::目标内容依赖未就绪:r.状态=S::等待普通材料;break;
            case 新需求当前满足状态::资源失败:r.状态=S::资源失败;break;
            default:r.状态=S::目标定义不合法;break;
            }
            锁.lock();
            if(!提议需求值相同(当前完整(),r.需求,源)||!需求内容保护未变(def.完整保护)
                ||(evidence.状态==新需求新增成员读取状态::已读取&&!需求内容保护未变(evidence.完整保护)))r.状态=S::材料已变化;
            return r;
        }
        if(d.目标.引用内容定位) {
            锁.unlock();
            r.当前满足=复核当前满足可抛内部(需求节点,批,源,提议依赖);
            switch(r.当前满足->状态) {
            case 新需求当前满足状态::已满足:r.状态=S::目标已满足;break;
            case 新需求当前满足状态::未满足但无有向差值:
            case 新需求当前满足状态::目标内容分支待定:r.状态=S::允许筹办;break;
            case 新需求当前满足状态::目标内容未支持:
            case 新需求当前满足状态::目标内容依赖未就绪:r.状态=S::等待普通材料;break;
            case 新需求当前满足状态::目标引用前提已变化:r.状态=S::材料已变化;break;
            case 新需求当前满足状态::目标内容定义不合法:r.状态=S::目标定义不合法;break;
            case 新需求当前满足状态::资源失败:r.状态=S::资源失败;break;
            default:工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"引用内容筹办资格",L"内容目标满足状态不在正式映射内");
            }
            if(!提议需求值相同(当前完整(),r.需求,源))r.状态=S::材料已变化;
            return r;
        }
        const auto 目标读取 = 读取需求目标类别(存在服务_,词条读取_,接收认知语言读取接口_,d.目标存在节点);
        const auto 目标类别 = 目标读取.类别;
        if (!目标类别) {
            r.当前满足 = 新需求当前满足结果{目标读取.语言材料未就绪
                ? 新需求当前满足状态::目标内容依赖未就绪
                : 新需求当前满足状态::目标内容未支持, {}, {}};
            r.状态 = S::等待普通材料;
            return r;
        }
        const bool 词条目标 = *目标类别 == 正式内容值种类::词条引用;
        const bool 语言范围目标 = 目标读取.语言范围.has_value();
        if (词条目标 && !词条目标特征类型有效(特征概念服务_,d.目标.目标特征类型概念节点)) return r;
        if (语言范围目标 && (d.目标.取值位置 != 特征取值位置::当前值
            || d.目标.目标形式 != 新需求目标形式::值
            || !定位语言目标特征(*目标读取.语言范围,d.目标.目标特征类型概念节点))) return r;
        if (批 && *目标类别 == 正式内容值种类::存在引用) {
            const auto e=存在服务_.读取存在身份保护(d.目标存在节点);
            if(e.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(e.前提已变化||e.状态==基础结构操作状态::节点不存在)批->变化();
            要求需求物理(e.状态==基础结构操作状态::已完成&&e.信息&&e.信息->存在节点==d.目标存在节点&&!e.预期节点组.empty());
            批->合并(e.预期节点组);
        }
        if (!目标形状合法(d.目标)) return r;
        if(批) {
            const auto def=核验需求目标定义保护(d.目标,特征概念服务_,二次特征概念服务_);
            if(def.状态==新需求目标定义核验状态::资源失败)throw std::bad_alloc{};
            if(def.状态==新需求目标定义核验状态::前提已变化)批->变化();
            if(def.状态==新需求目标定义核验状态::依赖未就绪)批->未就绪();
            批->合并(def.完整保护);
            if(def.状态!=新需求目标定义核验状态::已完成)return r;
        }
        const auto 根 = 批 ? std::optional{批->特征定义(特征概念服务_,d.目标.目标特征类型概念节点).实例所属特征类型}
            : 特征概念服务_.读取所属类型根概念(d.目标.目标特征类型概念节点);
        if (!根 || *根 != d.目标.目标特征类型概念节点) return r;
        基础节点组追加请求 保护;
        const auto 加身份 = [&](稳定编码 n, const 正式概念身份读取接口& owner) {
            const auto p = owner.读取正式概念身份保护(n);
            if(批&&p.状态==正式概念读取状态::依赖未就绪)批->未就绪();
            if (p.状态 == 正式概念读取状态::前提已变化) { r.状态 = S::材料已变化; return false; }
            if (p.状态 != 正式概念读取状态::已读取 || !p.身份) { r.状态 = S::结构不一致; return false; }
            if (!加入需求完整保护(保护, p.身份->完整保护组)) { r.状态 = S::材料已变化; return false; }
            if(批)批->合并(p.身份->完整保护组);
            return true;
        };
        if (!加身份(*根, 特征概念服务_)) return r;
        if (d.目标.目标形式 == 新需求目标形式::值) {
            const auto 域根 = 批 ? std::optional{批->特征定义(特征概念服务_,*d.目标.目标值域概念节点).实例所属特征类型}
                : 特征概念服务_.读取所属类型根概念(*d.目标.目标值域概念节点);
            const auto 比较 = 批 ? std::optional{批->二次定义(二次特征概念服务_,特征概念服务_,*d.目标.目标比较关系概念节点)}
                : 二次特征概念服务_.获取二次特征概念(*d.目标.目标比较关系概念节点);
            if (!域根 || *域根 != *根 || !比较 || !(批
                ? 批->比较适用(*比较,*根,*d.目标.目标值域概念节点,特征概念服务_)
                : 比较关系适用于目标(*比较,*根,*d.目标.目标值域概念节点,特征概念服务_))) return r;
            if (!加身份(*d.目标.目标值域概念节点, 特征概念服务_)
                || !加身份(*d.目标.目标比较关系概念节点, 二次特征概念服务_)) return r;
        }
        const auto 身份 = 二次特征概念服务_.读取正式概念身份保护(*根);
        if(批&&身份.状态==正式概念读取状态::依赖未就绪)批->未就绪();
        if (身份.状态 == 正式概念读取状态::前提已变化) { r.状态 = S::材料已变化; return r; }
        if (身份.状态 == 正式概念读取状态::依赖未就绪) { r.状态 = S::结构不一致; return r; }
        if (身份.状态 == 正式概念读取状态::已读取) {
            if(批)(void)批->二次定义(二次特征概念服务_,特征概念服务_,*根);
            const auto p = 二次特征概念服务_.读取二次特征定义保护(*根);
            if (p.状态 == 基础结构操作状态::资源失败) { r.状态 = S::资源失败; return r; }
            if (p.前提已变化) { r.状态 = S::材料已变化; return r; }
            if (p.状态 != 基础结构操作状态::已完成 || !p.信息 || !身份.身份) {
                r.状态 = S::结构不一致; return r;
            }
            if (!加入需求完整保护(保护, 身份.身份->完整保护组)
                || !加入需求完整保护(保护, p.预期节点组)) { r.状态 = S::材料已变化; return r; }
            if(批){批->合并(身份.身份->完整保护组);批->合并(p.预期节点组);}
            if (p.信息->二次特征类型根节点 != *根 || p.信息->输入定义组.empty()) return r;
            std::int64_t 序 = 0;
            for (const auto& in : p.信息->输入定义组) {
                if (in.顺序 != 序++) return r;
                if (in.特征类型概念节点 && !加身份(*in.特征类型概念节点, 特征概念服务_)) return r;
            }
            r.派生定义 = p.信息;
        }
        锁.unlock();
        r.当前满足 = 复核当前满足可抛内部(需求节点,批,源,提议依赖);
        switch (r.当前满足->状态) {
        case 新需求当前满足状态::已满足: r.状态 = S::目标已满足; break;
        case 新需求当前满足状态::需增加:
        case 新需求当前满足状态::需减少:
        case 新需求当前满足状态::未满足但无有向差值:
        case 新需求当前满足状态::需要执行前后比较: r.状态 = S::允许筹办; break;
        // CONCEPT-INFO-MEMBERSHIP R-1：认知不足不结束、不等待，允许筹办以按目标分解形成认知子需求。
        case 新需求当前满足状态::当前值认知不足: r.状态 = S::允许筹办; break;
        case 新需求当前满足状态::目标特征尚未形成:
        case 新需求当前满足状态::当前值不存在:
            r.状态 = !d.根角色 && d.目标.目标形式 == 新需求目标形式::值
                && (r.派生定义 || (语言范围目标 && r.当前满足->状态 == 新需求当前满足状态::当前值不存在))
                ? S::允许筹办 : S::等待普通材料; break;
        case 新需求当前满足状态::目标内容未支持:
        case 新需求当前满足状态::目标内容依赖未就绪:
        case 新需求当前满足状态::读取接口未装配: r.状态 = S::等待普通材料; break;
        case 新需求当前满足状态::目标引用前提已变化: r.状态 = S::材料已变化; break;
        case 新需求当前满足状态::资源失败: r.状态 = S::资源失败; break;
        case 新需求当前满足状态::需求信息待完善: r.状态 = S::需求待完善; break;
        case 新需求当前满足状态::结构不一致: r.状态 = S::结构不一致; break;
        default: r.状态 = S::目标定义不合法; break;
        }
        // 本次求值直接消费当前材料，不再比较整组旧快照或回读E身份排斥W。
        return r;
}

新需求当前满足结果 新_需求类::复核当前满足(稳定编码 需求节点) const noexcept {
    using S = 新需求当前满足状态;
    for (;;) {
        try {
            auto r = 复核当前满足可抛内部(需求节点,nullptr);
            if (r.状态 != S::目标引用前提已变化) return r;
        } catch (新需求目标定义核验状态 状态) {
            if (状态 == 新需求目标定义核验状态::资源失败) return {S::资源失败,{},{}};
            if (状态 == 新需求目标定义核验状态::依赖未就绪) return {S::读取接口未装配,{},{}};
            if (状态 != 新需求目标定义核验状态::前提已变化)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求当前满足",L"目标读取返回未约定状态");
        } catch (const 筹办保护前提已变化&) {
        } catch (const 筹办保护依赖未就绪&) { return {S::读取接口未装配,{},{}};
        } catch (const 需求物理读取失败& e) {
            if (e.原因 == 基础结构操作状态::资源失败) return {S::资源失败,{},{}};
            if (e.原因 != 基础结构操作状态::节点不存在)
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求当前满足",L"需求物理结构读取失败");
        } catch (const std::bad_alloc&) { return {S::资源失败,{},{}};
        } catch (const std::length_error&) { return {S::资源失败,{},{}};
        } catch (...) {
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复核需求当前满足",L"当前目标求值发生工程错误");
        }
        std::this_thread::yield();
    }
}

新需求当前满足结果 新_需求类::复核当前满足可抛内部(
    稳定编码 需求节点,筹办保护收集批* 批,提议源收集批* 源,
    std::vector<基础联合节点快照>* 提议依赖) const {
    调试内部::筹办计时 分段耗时(L"复核当前满足可抛内部", 需求节点.值);
    新需求当前满足结果 结果;
        分段耗时.记(L"等满足需求锁");
        std::unique_lock 锁(新需求互斥);
        分段耗时.记(L"取得满足需求锁");
        if(批)追加筹办本域保护(需求节点,*批);
        分段耗时.记(L"读取需求治理信息可抛内部");
        const auto 治理 = 读取需求治理信息可抛内部(需求节点);
        分段耗时.记(L"核对目标完整性");
        if (治理 && (!治理->完整目标||治理->信息完善阶段==新需求信息完善阶段::待完善)) {
            结果.状态 = 新需求当前满足状态::需求信息待完善;
            return 结果;
        }
        const auto 需求 = 治理 ? std::optional{投影完整需求(*治理)} : std::nullopt;
        if(需求&&需求->目标.新增成员来源见证) {
            锁.unlock();
            分段耗时.记(L"读取新增成员来源见证");
            const auto evidence=读取新增成员来源见证内部(需求节点,源);
            if(批) {
                if(evidence.状态==新需求新增成员读取状态::资源失败)throw std::bad_alloc{};
                if(evidence.状态==新需求新增成员读取状态::前提已变化)批->变化();
                if(evidence.状态==新需求新增成员读取状态::依赖未就绪)批->未就绪();
                批->合并(evidence.完整保护);
            }
            return 映射新增成员目标满足(evidence);
        }
        if(需求&&需求->目标.引用内容定位) {
            锁.unlock();
            分段耗时.记(L"复核引用内容");
            引用内容提议读取 内容;
            if(源) {
                内容=读取引用内容提议(需求节点);
                if(内容.需求) {
                    合并提议源前提(源->前提,内容.源前提);源->需求节点组.insert(需求节点);
                }
                if(提议依赖&&!并需求保护(*提议依赖,内容.判定.完整保护组))
                    return {新需求当前满足状态::目标引用前提已变化,{},{}};
            }
            const auto 判定=源 ? std::move(内容.判定) : 复核引用内容目标(需求节点);
            using S=新引用内容目标状态;
            using R=新需求当前满足状态;
            if(批) {
                if(判定.状态==S::资源失败)throw std::bad_alloc{};
                if(判定.状态==S::引用前提已变化)批->变化();
                if(判定.状态==S::依赖未就绪)批->未就绪();
                批->合并(判定.完整保护组);
            }
            R 状态=R::目标内容未支持;
            switch(判定.状态) {
            case S::已满足:状态=R::已满足;break;
            case S::未满足:状态=R::未满足但无有向差值;break;
            case S::分支待定:状态=R::目标内容分支待定;break;
            case S::未支持:状态=R::目标内容未支持;break;
            case S::依赖未就绪:状态=R::目标内容依赖未就绪;break;
            case S::引用前提已变化:状态=R::目标引用前提已变化;break;
            case S::定义不合法:状态=R::目标内容定义不合法;break;
            case S::资源失败:状态=R::资源失败;break;
            }
            return {状态,判定.实际特征节点,{}};
        }
        if (!需求) {
            结果.状态 = 结构仍存在()
                ? 新需求当前满足状态::需求不存在
                : 新需求当前满足状态::结构不一致;
            return 结果;
        }

        分段耗时.记(L"读取需求目标类别");
        const auto 目标读取 = 读取需求目标类别(存在服务_,词条读取_,接收认知语言读取接口_,需求->目标存在节点);
        分段耗时.记(L"核对目标类别");
        const auto 目标类别 = 目标读取.类别;
        if (目标读取.语言材料未就绪) return {新需求当前满足状态::目标内容依赖未就绪, {}, {}};
        if (!目标类别) return {新需求当前满足状态::目标内容未支持, {}, {}};
        if (需求->目标.取值位置 == 特征取值位置::历史不同值
            && *目标类别 != 正式内容值种类::词条引用)
            return {新需求当前满足状态::目标内容未支持, {}, {}};
        const auto& 语言范围 = 目标读取.语言范围;
        if (语言范围 && (需求->目标.目标形式 != 新需求目标形式::值
            || 需求->目标.取值位置 != 特征取值位置::当前值))
            return {新需求当前满足状态::目标内容未支持, {}, {}};
        if (*目标类别 == 正式内容值种类::词条引用 || 语言范围) {
            // 使用目标所有者给出的FT到F定位，再由特征所有者比较。
            锁.unlock();
            // 仅真实写入准备收集L1前提；纯读取不增加旧快照相等门。
            const bool 供发布 = 批 || 提议依赖;
            const auto 合并发布前提 = [&](const std::vector<基础联合节点快照>& p) {
                if (批) 批->合并(p);
                if (提议依赖 && !并需求保护(*提议依赖,p))
                    throw 新需求目标定义核验状态::前提已变化;
            };
            if (供发布 && !语言范围) {
                const auto 身份 = 词条读取_->读取词条保护(需求->目标存在节点);
                if (身份.状态 == 新词条保护状态::资源失败) throw std::bad_alloc{};
                if (身份.状态 == 新词条保护状态::前提已变化)
                    throw 新需求目标定义核验状态::前提已变化;
                if (身份.状态 == 新词条保护状态::未找到)
                    return {新需求当前满足状态::目标内容依赖未就绪,{},{}};
                if (身份.状态 != 新词条保护状态::已读取 || !身份.信息)
                    throw std::runtime_error("word demand publication identity unavailable");
                合并发布前提(身份.完整保护);
            }
            稳定编码 F;
            if (语言范围) {
                const auto 定位 = 定位语言目标特征(*语言范围,需求->目标.目标特征类型概念节点);
                if (!定位) return {新需求当前满足状态::比较关系不适用, {}, {}};
                F = *定位;
                if (供发布) 合并发布前提({语言范围->范围快照});
            } else {
                const auto W = 读取需求词条目标(词条读取_,需求->目标存在节点);
                if (!W) return {新需求当前满足状态::目标内容依赖未就绪, {}, {}};
                const auto 成员 = std::find_if(W->特征组.begin(), W->特征组.end(),
                    [&](const auto& 项) { return 项.特征类型根 == 需求->目标.目标特征类型概念节点; });
                if (成员 == W->特征组.end()) return {新需求当前满足状态::目标特征尚未形成, {}, {}};
                F = 成员->特征节点;
                if (!词条目标特征类型有效(特征概念服务_,需求->目标.目标特征类型概念节点))
                    return {新需求当前满足状态::比较关系不适用,F,{}};
            }
            const auto 读取定义 = [&](稳定编码 C) -> std::optional<新特征匹配定义快照> {
                if (!供发布) return 特征服务_.捕获特征匹配定义(C);
                const auto r = 特征概念服务_.读取特征概念定义保护(C);
                if (r.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
                if (r.前提已变化) throw 新需求目标定义核验状态::前提已变化;
                if (r.状态 == 基础结构操作状态::节点不存在) return {};
                if (r.状态 != 基础结构操作状态::已完成 || !r.信息)
                    throw std::runtime_error("word demand publication definition unavailable");
                合并发布前提(r.预期节点组);
                const auto& d = r.信息->定义;
                return 特征服务_.形成特征匹配定义投影(d, r.信息->类型根);
            };
            std::optional<新特征信息> 历史实例;
            const auto 实例 = [&]() -> std::optional<新特征匹配实例快照> {
                if (!供发布) {
                    if (需求->目标.取值位置 == 特征取值位置::当前值) return 特征服务_.捕获特征匹配实例(F);
                    历史实例 = 特征服务_.获取特征(F);
                    if (!历史实例) return {};
                    const auto 定义 = 读取定义(历史实例->特征概念节点);
                    if (!定义) return {};
                    return 特征服务_.形成特征匹配实例投影(*历史实例, *定义);
                }
                const auto r = 特征服务_.读取特征完整保护(F);
                if (r.状态 == 新特征完整读取状态::资源失败) throw std::bad_alloc{};
                if (r.状态 == 新特征完整读取状态::前提已变化)
                    throw 新需求目标定义核验状态::前提已变化;
                if (r.状态 == 新特征完整读取状态::依赖未就绪)
                    throw 新需求目标定义核验状态::依赖未就绪;
                if (r.状态 == 新特征完整读取状态::特征不存在 || r.状态 == 新特征完整读取状态::类型未支持)
                    return {};
                if (r.状态 != 新特征完整读取状态::已读取 || !r.信息)
                    throw std::runtime_error("word demand publication feature unavailable");
                合并发布前提(r.信息->完整保护组);
                const auto& f = r.信息->特征;
                if (需求->目标.取值位置 == 特征取值位置::历史不同值) 历史实例 = f;
                const auto d = 读取定义(f.特征概念节点);
                if (!d) return {};
                return 特征服务_.形成特征匹配实例投影(f, *d);
            }();
            if (!实例) return {新需求当前满足状态::目标内容依赖未就绪,F,{}};
            if (需求->目标.取值位置 == 特征取值位置::当前值 && !实例->当前值)
                return {新需求当前满足状态::当前值不存在,F,{}};
            if (需求->目标.目标形式 == 新需求目标形式::变化方向)
                return {新需求当前满足状态::需要执行前后比较,F,{}};
            if (!需求->目标.目标值域概念节点 || !需求->目标.目标比较关系概念节点)
                return {新需求当前满足状态::比较关系不适用,F,{}};
            const auto 域 = 读取定义(*需求->目标.目标值域概念节点);
            const auto 比较 = 二次特征概念服务_.读取二次特征定义保护(*需求->目标.目标比较关系概念节点);
            if (比较.前提已变化) throw 新需求目标定义核验状态::前提已变化;
            if (比较.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            if (!域 || 比较.状态 == 基础结构操作状态::节点不存在)
                return {新需求当前满足状态::目标内容依赖未就绪,F,{}};
            if (比较.状态 != 基础结构操作状态::已完成 || !比较.信息)
                throw std::runtime_error("word demand comparison definition unavailable");
            if (实例->定义.特征类型根 != 需求->目标.目标特征类型概念节点
                || 域->特征类型根 != 实例->定义.特征类型根
                || (域->比较规则 != 特征概念比较规则::概念集合身份判等
                    && 域->比较规则 != 特征概念比较规则::信息引用身份精确)
                || 比较.信息->参照特征概念节点 != 需求->目标.目标值域概念节点
                || 比较.信息->算法 != 二次特征算法::特征材料相似度
                || !比较关系适用于目标(*比较.信息,域->特征类型根,
                    *需求->目标.目标值域概念节点,特征概念服务_))
                return {新需求当前满足状态::比较关系不适用,F,{}};
            if (供发布) {
                合并发布前提(比较.预期节点组);
                const auto 定义保护 = 核验需求目标定义保护(需求->目标,特征概念服务_,二次特征概念服务_);
                if (定义保护.状态 == 新需求目标定义核验状态::资源失败) throw std::bad_alloc{};
                if (定义保护.状态 == 新需求目标定义核验状态::前提已变化)
                    throw 新需求目标定义核验状态::前提已变化;
                if (定义保护.状态 != 新需求目标定义核验状态::已完成)
                    return {新需求当前满足状态::比较关系不适用,F,{}};
                合并发布前提(定义保护.完整保护);
            }
            const auto& 关系组 = 比较.信息->结果域种类组;
            if (std::any_of(关系组.begin(),关系组.end(),[](auto r) {
                    return r != 二次特征结果域种类::包含于参照值域
                        && r != 二次特征结果域种类::不包含于参照值域 && r != 二次特征结果域种类::任意;
                })) return {新需求当前满足状态::比较关系不适用,F,{}};
            // 当前或历史均消费本次F读取，按目标声明的位置比较。
            const auto 值域比较 = [&]() {
                if (需求->目标.取值位置 == 特征取值位置::历史不同值)
                    return 特征服务_.比较捕获特征历史值域(*历史实例, 实例->定义, *域);
                if (供发布 && 域->比较规则 == 特征概念比较规则::概念集合身份判等)
                    return 特征服务_.比较特征值域(
                        {实例->定义.特征类型根, 实例->实例单位,
                            新特征直接值域比较材料{std::vector<稳定编码>{std::get<稳定编码>(*实例->当前值)}}},
                        {域->特征类型根, 域->单位, 新特征直接值域比较材料{域->值域}});
                return 特征服务_.比较捕获特征值域(*实例, *域);
            }();
            switch (值域比较.状态) {
            case 新特征比较状态::已完成: break;
            case 新特征比较状态::前提已变化: throw 新需求目标定义核验状态::前提已变化;
            case 新特征比较状态::资源失败: throw std::bad_alloc{};
            case 新特征比较状态::材料不足: return {新需求当前满足状态::当前值认知不足,F,{}};
            case 新特征比较状态::规则不支持: return {新需求当前满足状态::目标内容未支持,F,{}};
            case 新特征比较状态::值不存在: return {新需求当前满足状态::当前值不存在,F,{}};
            case 新特征比较状态::特征不存在:
            case 新特征比较状态::概念不存在: return {新需求当前满足状态::目标内容依赖未就绪,F,{}};
            case 新特征比较状态::结构不一致:
                throw std::runtime_error("word demand comparison structure failed");
            default: return {新需求当前满足状态::比较关系不适用,F,{}};
            }
            if (!值域比较.关系编码) throw std::runtime_error("word demand comparison missing relation");
            const auto 关系 = static_cast<特征概念值域关系>(*值域比较.关系编码);
            const auto 位置 = 关系 == 特征概念值域关系::相等 || 关系 == 特征概念值域关系::右包含左
                ? 准确值目标位置::命中 : 准确值目标位置::域外但无单一方向;
            const bool 满足 = 关系组.empty() || std::any_of(关系组.begin(),关系组.end(),[&](auto r) {
                return 关系接受位置(r,位置);
            });
            return {满足 ? 新需求当前满足状态::已满足 : 新需求当前满足状态::未满足但无有向差值,F,{}};
        }

        std::optional<稳定编码> 实际特征;
        std::optional<新特征信息> 已保护实际特征;
        if(批) {
            const auto identity=存在服务_.读取存在身份保护(需求->目标存在节点);
            if(identity.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(identity.前提已变化||identity.状态==基础结构操作状态::节点不存在)批->变化();
            要求需求物理(identity.状态==基础结构操作状态::已完成&&identity.信息
                &&identity.信息->存在节点==需求->目标存在节点&&!identity.预期节点组.empty());
            批->合并(identity.预期节点组);
            const auto specific=存在概念服务_.读取普通存在概念定义保护(identity.信息->专属存在概念节点);
            if(specific.状态==正式概念读取状态::依赖未就绪)批->未就绪();
            if(specific.状态==正式概念读取状态::前提已变化)批->变化();
            要求需求物理(specific.状态==正式概念读取状态::已读取&&specific.信息
                &&specific.信息->节点==identity.信息->专属存在概念节点
                &&specific.信息->种类==存在概念种类::专属&&specific.信息->对应存在节点==需求->目标存在节点);
            批->合并(specific.完整保护组);
        }
        // GetE原有合法特征/无父校验保留；此处不改存在owner的内部读取范围。
        const auto 目标存在 = 存在服务_.获取存在(需求->目标存在节点);
        if (!目标存在) {
            结果.状态 = 新需求当前满足状态::结构不一致;
            return 结果;
        }
        if(批) {
            if(目标存在->父存在节点) {
                const auto parent=存在服务_.读取存在身份保护(*目标存在->父存在节点);
                if(parent.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
                if(parent.前提已变化||parent.状态==基础结构操作状态::节点不存在)批->变化();
                要求需求物理(parent.状态==基础结构操作状态::已完成&&parent.信息
                    &&parent.信息->存在节点==*目标存在->父存在节点);
                批->合并(parent.预期节点组);
                if(存在服务_.获取存在(需求->目标存在节点)!=目标存在)批->变化();
            }
            std::set<稳定编码> seen;
            std::vector<新特征头信息> heads;
            for(const auto F:目标存在->特征节点组) {
                要求需求物理(有效(F)&&seen.insert(F).second);
                const auto head=特征服务_.读取特征头保护(F);
                if(head.状态==新特征头保护状态::资源失败)throw std::bad_alloc{};
                if(head.状态==新特征头保护状态::前提已变化)批->变化();
                if(head.状态==新特征头保护状态::依赖未就绪)批->未就绪();
                if(head.状态==新特征头保护状态::特征不存在) {
                    // E确已变化才是变化；稳定E仍引用缺失F是结构损坏，不伪无F。
                    const auto fresh=存在服务_.获取存在(需求->目标存在节点);
                    if(fresh!=目标存在)批->变化();
                    批->核同();要求需求物理(false);
                }
                要求需求物理(head.状态==新特征头保护状态::已读取&&head.信息&&!head.完整保护.empty()
                    &&head.信息->特征节点==F&&有效(head.信息->特征概念节点)&&有效(head.信息->特征类型根)
                    &&!head.信息->上级特征节点);
                批->合并(head.完整保护);heads.push_back(*head.信息);
            }
            // 本定位批只按完整头计数；未命中F不调用完整值保护reader。
            std::optional<新特征头信息> match;
            std::size_t count=0;
            for(const auto& h:heads)if(h.特征类型根==需求->目标.目标特征类型概念节点){++count;match=h;}
            const auto freshIdentity=存在服务_.读取存在身份保护(需求->目标存在节点);
            if(freshIdentity.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(freshIdentity.前提已变化||freshIdentity.状态==基础结构操作状态::节点不存在)批->变化();
            要求需求物理(freshIdentity.状态==基础结构操作状态::已完成&&freshIdentity.信息
                &&freshIdentity.信息->存在节点==目标存在->节点
                &&freshIdentity.信息->专属存在概念节点==目标存在->专属存在概念节点);
            批->合并(freshIdentity.预期节点组);
            if(存在服务_.获取存在(需求->目标存在节点)!=目标存在)批->变化();
            批->核同();
            要求需求物理(count<=1);
            if(match) {
                实际特征=match->特征节点;
                const auto value=特征服务_.读取特征完整保护(*实际特征);
                if(value.状态==新特征完整读取状态::资源失败)throw std::bad_alloc{};
                if(value.状态==新特征完整读取状态::前提已变化||value.状态==新特征完整读取状态::特征不存在)批->变化();
                if(value.状态==新特征完整读取状态::依赖未就绪||value.状态==新特征完整读取状态::类型未支持)批->未就绪();
                要求需求物理(value.状态==新特征完整读取状态::已读取&&value.信息
                    &&value.信息->特征.节点==match->特征节点&&value.信息->特征.特征概念节点==match->特征概念节点
                    &&value.信息->特征类型根==match->特征类型根
                    &&value.信息->特征.上级特征节点==match->上级特征节点&&!value.信息->完整保护组.empty());
                批->合并(value.信息->完整保护组);已保护实际特征=value.信息->特征;
            }
        } else for (const auto 候选 : 目标存在->特征节点组) {
            const auto 特征 = 特征服务_.获取特征(候选);
            if (!特征) {
                结果.状态 = 新需求当前满足状态::结构不一致;
                return 结果;
            }
            const auto 类型根 = 特征概念服务_.读取所属类型根概念(特征->特征概念节点);
            if (类型根 && *类型根 == 需求->目标.目标特征类型概念节点) {
                if (实际特征) {
                    结果.状态 = 新需求当前满足状态::结构不一致;
                    return 结果;
                }
                实际特征 = 候选;
            }
        }
        if (!实际特征) {
            结果.状态 = 新需求当前满足状态::目标特征尚未形成;
            return 结果;
        }
        结果.实际特征节点 = *实际特征;

        const auto 特征 = 批 ? 已保护实际特征 : 特征服务_.获取特征(*实际特征);
        if (!特征) {
            结果.状态 = 新需求当前满足状态::结构不一致;
            return 结果;
        }
        if (!特征->当前值) {
            结果.状态 = 新需求当前满足状态::当前值不存在;
            return 结果;
        }
        if (需求->目标.目标形式 == 新需求目标形式::变化方向) {
            结果.状态 = 需求->根角色 ? 新需求当前满足状态::结构不一致 : 新需求当前满足状态::需要执行前后比较;
            return 结果;
        }
        if (!需求->目标.目标值域概念节点
            || !需求->目标.目标比较关系概念节点) {
            结果.状态 = 新需求当前满足状态::结构不一致;
            return 结果;
        }
        const auto 目标概念 = 批
            ? std::optional{批->特征定义(特征概念服务_,*需求->目标.目标值域概念节点).定义}
            : 特征概念服务_.获取特征概念(*需求->目标.目标值域概念节点);
        const auto 比较概念 = 批
            ? std::optional{批->二次定义(二次特征概念服务_,特征概念服务_,*需求->目标.目标比较关系概念节点)}
            : 二次特征概念服务_.获取二次特征概念(*需求->目标.目标比较关系概念节点);
        if (!目标概念 || !比较概念) {
            结果.状态 = 新需求当前满足状态::结构不一致;
            return 结果;
        }
        const auto 实际根 = 批
            ? std::optional{批->特征定义(特征概念服务_,特征->特征概念节点).实例所属特征类型}
            : 特征概念服务_.读取所属类型根概念(特征->特征概念节点);
        const auto 目标根 = 批
            ? std::optional{批->特征定义(特征概念服务_,*需求->目标.目标值域概念节点).实例所属特征类型}
            : 特征概念服务_.读取所属类型根概念(*需求->目标.目标值域概念节点);
        if (!实际根 || !目标根 || *实际根 != *目标根
            || *目标根 != 需求->目标.目标特征类型概念节点) {
            结果.状态 = 新需求当前满足状态::结构不一致;
            return 结果;
        }
        if (!(批 ? 批->比较适用(*比较概念,*目标根,*需求->目标.目标值域概念节点,特征概念服务_)
            : 比较关系适用于目标(*比较概念,*目标根,*需求->目标.目标值域概念节点,特征概念服务_))) {
            结果.状态 = 新需求当前满足状态::比较关系不适用;
            return 结果;
        }

        if(需求->根角色) {
            constexpr auto 最大值=(std::numeric_limits<std::int64_t>::max)();
            const auto* 区间组=std::get_if<std::vector<特征概念I64闭区间>>(&目标概念->值域);
            const auto* 当前值=std::get_if<std::int64_t>(&*特征->当前值);
            const std::vector<二次特征概念输入定义> 必要输入{
                {0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,*目标根},
                {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,*目标根}};
            if(目标概念->材料类型!=特征概念材料物理类型::I64标量||!区间组||区间组->size()!=1
                ||区间组->front().下界!=最大值||区间组->front().上界!=最大值
                ||比较概念->算法!=二次特征算法::有向特征差值||比较概念->输入定义组!=必要输入
                ||比较概念->结果域种类组.empty()
                ||!std::all_of(比较概念->结果域种类组.begin(),比较概念->结果域种类组.end(),[](auto 关系){
                    return 关系==二次特征结果域种类::等于||关系==二次特征结果域种类::包含于参照值域;
                })||!当前值||(*需求->根角色==新需求根角色::安全&&*当前值<0)) {
                结果.状态=新需求当前满足状态::结构不一致;return 结果;
            }
            // 规范3100：负服务值合法；双根差异M-current溢出时饱和到INT64_MAX，状态为需增加。
            if(*当前值<0) {
                结果.准确差异=最大值;
                结果.状态=新需求当前满足状态::需增加;
                return 结果;
            }
            结果.准确差异=最大值-*当前值;
            结果.状态=*当前值==最大值 ? 新需求当前满足状态::已满足 : 新需求当前满足状态::需增加;
            return 结果;
        }

        if (const auto* 集合目标 = std::get_if<特征概念任务集合值域>(&目标概念->值域)) {
            // 原集合比较尚不提供完整任务/需求/确认映射保护；旧口仍照常计算。
            if(批)批->未就绪();
            if (目标概念->单位 || 特征->实例单位) {
                结果.状态 = 新需求当前满足状态::结构不一致;
                return 结果;
            }
            // 1/0只为本次包含判定，不是材料相似度的10000/0载荷，更不导出增减方向。
            if (比较概念->算法 != 二次特征算法::特征材料相似度
                || 比较概念->结果域种类组.empty()
                || !std::all_of(比较概念->结果域种类组.begin(), 比较概念->结果域种类组.end(),
                    [](auto 关系) { return 关系 == 二次特征结果域种类::包含于参照值域; })) {
                结果.状态 = 新需求当前满足状态::比较关系不适用;
                return 结果;
            }
            const auto 比较 = 特征服务_.比较任务集合条件(*目标根, *特征->当前值, *集合目标);
            if (比较.状态 != 特征概念规则状态::已完成) {
                switch (比较.状态) {
                case 特征概念规则状态::资源失败:
                    结果.状态 = 新需求当前满足状态::资源失败; break;
                case 特征概念规则状态::读取接口未装配:
                    结果.状态 = 新需求当前满足状态::读取接口未装配; break;
                default:
                    结果.状态 = 新需求当前满足状态::结构不一致; break;
                }
                return 结果;
            }
            if (比较.比较值 != 0 && 比较.比较值 != 1) {
                结果.状态 = 新需求当前满足状态::结构不一致;
                return 结果;
            }
            结果.状态 = *比较.比较值 == 1 ? 新需求当前满足状态::已满足
                : 新需求当前满足状态::未满足但无有向差值;
            return 结果;
        }

        if(批) {
            if(const auto* domain=std::get_if<特征概念存在引用值域>(&目标概念->值域)) {
                const auto* current=std::get_if<稳定编码>(&*特征->当前值);
                要求需求物理(current&&有效(*current));
                追加筹办存在值域归属保护(*current,domain->存在概念节点,*批);
            } else if(目标概念->材料类型!=特征概念材料物理类型::I64标量) {
                // 其它材料的定位还会读材料owner；本叶没有该值型完整保护提供者。
                批->未就绪();
            }
        }
        const auto 定位 = 定位准确值(
            *特征->当前值, *目标概念, 特征值服务_, 存在服务_);
        if (!定位.结构有效) {
            结果.状态 = 新需求当前满足状态::比较关系不适用;
            return 结果;
        }
        if (定位.前提已变化) {
            结果.状态 = 新需求当前满足状态::目标引用前提已变化;
            return 结果;
        }
        if (定位.认知不足) {
            结果.状态 = 新需求当前满足状态::当前值认知不足;
            结果.认知缺口组 = 定位.认知缺口组;
            return 结果;
        }
        结果.准确差异 = 定位.准确差异;

        auto 关系组 = 比较概念->结果域种类组;
        if (关系组.empty()) 关系组.push_back(二次特征结果域种类::任意);
        if (std::any_of(关系组.begin(), 关系组.end(), [&](auto 关系) {
            return 关系接受位置(关系, 定位.位置);
        })) {
            结果.状态 = 新需求当前满足状态::已满足;
            if (定位.位置 == 准确值目标位置::命中) 结果.准确差异 = 0;
            return 结果;
        }

        auto 方向 = 所需方向::无;
        for (const auto 关系 : 关系组) {
            方向 = 合并方向(方向, 关系所需方向(关系, 定位.位置));
        }
        if (方向 == 所需方向::增加) {
            结果.状态 = 新需求当前满足状态::需增加;
            return 结果;
        }
        if (方向 == 所需方向::减少) {
            结果.状态 = 需求->根角色
                ? 新需求当前满足状态::双根负差非法
                : 新需求当前满足状态::需减少;
            return 结果;
        }
        结果.状态 = 需求->根角色
            ? 新需求当前满足状态::比较关系不适用
            : 新需求当前满足状态::未满足但无有向差值;
        return 结果;
}

std::optional<std::int64_t> 新_需求类::查询需求权重(
    稳定编码 需求节点) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        const auto 需求 = 读取需求治理信息(需求节点);
        return 需求 ? std::optional<std::int64_t>{需求->权重} : std::nullopt;
    } catch (...) {
        return std::nullopt;
    }
}

新需求操作状态 新_需求类::修改根需求权重(
    稳定编码 根需求节点,
    std::int64_t 新权重) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (新权重 < 0) return 新需求操作状态::权重不合法;
        const auto 根需求 = 读取需求信息(需求目标读取上下文{特征服务_, 特征概念服务_}, 根需求节点);
        if (!根需求) return 新需求操作状态::需求不存在;
        if (!根需求->根角色) return 新需求操作状态::入口拒绝;

        std::vector<需求权重修改项> 修改组;
        if (!追加需求权重修改(根需求节点, 新权重, 修改组)) {
            return 新需求操作状态::结构不一致;
        }
        std::set<稳定编码> 已访问{根需求节点};
        if (!构建子树权重修改(需求目标读取上下文{特征服务_, 特征概念服务_},
                根需求节点, 新权重, std::nullopt, 已访问, 修改组)) {
            return 新需求操作状态::结构不一致;
        }
        if (修改组.empty()) return 新需求操作状态::无变化;
        switch (应用需求权重修改(修改组)) {
        case 需求权重写入状态::成功:
            return 新需求操作状态::已修改;
        case 需求权重写入状态::资源失败:
            return 新需求操作状态::资源失败;
        case 需求权重写入状态::回滚失败:
            return 新需求操作状态::结构不一致;
        }
        return 新需求操作状态::结构不一致;
    } catch (...) {
        return 新需求操作状态::资源失败;
    }
}

新需求操作状态 新_需求类::修改活动状态(
    稳定编码 需求节点,
    新需求活动状态 新状态) noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        if (!是活动状态值(static_cast<std::int64_t>(新状态))) {
            return 新需求操作状态::入口拒绝;
        }
        const auto 信息 = 读取需求治理信息(需求节点);
        if (!信息) return 新需求操作状态::需求不存在;
        if (信息->活动状态 == 新状态) return 新需求操作状态::无变化;
        const auto 字段组 = 全局基础数据集.查询字段(需求节点, 活动状态字段);
        if (字段组.size() != 1) return 新需求操作状态::结构不一致;

        std::vector<需求权重修改项> 权重修改组;
        const bool 参与资格变化 =
            (信息->活动状态 == 新需求活动状态::失活)
            != (新状态 == 新需求活动状态::失活);
        if (参与资格变化 && !信息->根角色 && 信息->执行域 == 新需求执行域::自我执行) {
            if (!信息->父需求节点) return 新需求操作状态::结构不一致;
            const auto 父需求 = 读取需求治理信息(*信息->父需求节点);
            if (!父需求) return 新需求操作状态::结构不一致;
            std::set<稳定编码> 已访问{*信息->父需求节点};
            const auto 覆盖 = std::make_optional(
                std::make_pair(需求节点, 新状态));
            if (!构建子树权重修改(需求目标读取上下文{特征服务_, 特征概念服务_}, *信息->父需求节点, 父需求->权重,
                    覆盖, 已访问, 权重修改组)) {
                return 新需求操作状态::结构不一致;
            }
        }

        if (!全局基础数据集.修改字段值(
                字段组.front().编码,
                基础值{static_cast<std::int64_t>(新状态)})) {
            return 新需求操作状态::资源失败;
        }
        const auto 权重写入 = 应用需求权重修改(权重修改组);
        if (权重写入 == 需求权重写入状态::成功) {
            return 新需求操作状态::已修改;
        }
        const bool 状态回滚成功 = 全局基础数据集.修改字段值(
            字段组.front().编码,
            基础值{static_cast<std::int64_t>(信息->活动状态)});
        if (!状态回滚成功 || 权重写入 == 需求权重写入状态::回滚失败) {
            return 新需求操作状态::结构不一致;
        }
        return 新需求操作状态::资源失败;
    } catch (...) {
        return 新需求操作状态::资源失败;
    }
}

特征概念规则状态 新_需求类::校验集合成员需求身份(稳定编码 需求节点) const noexcept {
    return 读取需求集合成员身份(需求节点).状态;
}

特征需求成员读取结果 新_需求类::读取需求集合成员身份(稳定编码 需求节点) const noexcept {
    const auto 读取 = 读取需求节点引用身份(需求节点);
    return {读取.状态, 读取.身份};
}

特征需求引用读取结果 新_需求类::读取需求节点引用身份(稳定编码 需求节点) const noexcept {
    return 读取需求节点引用身份内部(需求节点, nullptr);
}

特征需求引用读取结果 新_需求类::读取需求节点引用身份内部(
    稳定编码 需求节点, 正式参数承接读据* 承接读据) const noexcept {
    特征需求引用读取结果 结果;
    const auto 校验 = [&]() -> 特征概念规则状态 {
    try {
        // 不取需求锁、不反入需求业务。F公开读口使用已有共享领域递归锁。
        if (!结构已初始化()) return 特征概念规则状态::读取接口未装配;
        if (!有效(需求节点)) return 特征概念规则状态::入口拒绝;
        const auto 读取 = 全局基础数据集.查询节点组完整结构({需求节点});
        if (读取.状态 == 基础结构操作状态::节点不存在) return 特征概念规则状态::值不存在;
        if (读取.状态 == 基础结构操作状态::资源失败) return 特征概念规则状态::资源失败;
        if (读取.状态 == 基础结构操作状态::已完成 && 读取.节点组.size() == 1
            && 读取.节点组.front().查询节点 == 需求节点 && !读取.节点组.front().快照)
            return 特征概念规则状态::值不存在;
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1
            || 读取.节点组.front().查询节点 != 需求节点
            || !读取.节点组.front().快照
            || 读取.节点组.front().快照->结构.节点.编码 != 需求节点)
            return 特征概念规则状态::内部不一致;
        const auto& 快照 = *读取.节点组.front().快照;
        结果.身份保护.push_back(快照);
        // 只有限物理读回；不调用本叶角色核验/持锁getter，避免F→需求锁闭环。
        核验服务取得D来源物理(快照.结构,结果.身份保护);
        const auto 投影 = 投影需求目标实例(需求目标读取上下文{特征服务_, 特征概念服务_}, 快照.结构, &结果.身份保护);
        const auto& 字段组 = 投影.字段组;
        bool 形状正确 = true;
        const auto 数量 = [&](稳定编码 字段) {
            return std::count_if(字段组.begin(), 字段组.end(), [&](const auto& 项) { return 项.字段节点 == 字段; });
        };
        const auto 唯一内容 = [&](稳定编码 字段) -> const 基础字段内容* {
            const 基础字段内容* 内容 = nullptr;
            for (const auto& 项 : 字段组) {
                if (项.所属节点 != 需求节点) { 形状正确 = false; return nullptr; }
                if (项.字段节点 != 字段) continue;
                if (内容) { 形状正确 = false; return nullptr; }
                内容 = &项.内容;
            }
            if (!内容) 形状正确 = false;
            return 内容;
        };
        const auto 节点字段 = [&](稳定编码 字段) -> std::optional<稳定编码> {
            const auto* 内容 = 唯一内容(字段);
            const auto* 值 = 内容 ? std::get_if<稳定编码>(内容) : nullptr;
            if (!值 || !有效(*值)) { 形状正确 = false; return std::nullopt; }
            return *值;
        };
        const auto 数值字段 = [&](稳定编码 字段) -> std::optional<std::int64_t> {
            const auto* 内容 = 唯一内容(字段);
            const auto* 值 = 内容 ? std::get_if<基础值>(内容) : nullptr;
            const auto* 数值 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
            if (!数值) { 形状正确 = false; return std::nullopt; }
            return *数值;
        };
        const auto 类型 = 节点字段(节点类型字段);
        if (!形状正确) return 特征概念规则状态::内部不一致;
        if (类型 != 需求节点类型) return 特征概念规则状态::值不存在;
        const auto 主体 = 节点字段(需求主体字段);
        const auto 域 = 数值字段(需求执行域字段);
        if (!域 || (*域 != 1 && *域 != 2)) return 特征概念规则状态::内部不一致;
        if (主体) 结果.身份 = 特征需求成员身份{需求节点, *主体,
            *域 == static_cast<std::int64_t>(新需求执行域::被认知)};
        const bool 请求字段=数量(行动请求消息字段)||数量(行动请求含义字段)||数量(行动请求原需求字段)
            ||数量(行动请求人类字段)||数量(行动请求受话者字段)||数量(行动请求范围字段)
            ||数量(行动请求路径字段)||数量(行动请求发生状态字段);
        const auto source=数量(来源类型字段)?数值字段(来源类型字段):std::optional<std::int64_t>{};
        const bool 请求来源=source==static_cast<std::int64_t>(新需求来源类型::行动请求);
        const bool 同源来源=source==static_cast<std::int64_t>(新需求来源类型::同源对方需求);
        if(数量(需求信息完善阶段字段)||数量(引用内容需求字段)||数量(目标新增成员见证字段)||请求字段||请求来源
                || 同源来源 || 数量(同源原需求字段)) {
            const auto d = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_},
                投影, false, 数量(复合分解来源字段) ? &结果.身份保护 : nullptr);
            const bool 内容目标=数量(引用内容需求字段)!=0;
            const bool 新增目标=数量(目标新增成员见证字段)!=0;
            if(请求来源) {
                if(*域!=static_cast<std::int64_t>(新需求执行域::自我执行)||!d.行动请求来源||!d.完整目标
                    ||d.需求主体存在节点!=d.行动请求来源->受请求者节点)
                    return 特征概念规则状态::内部不一致;
            } else if(同源来源) {
                if(*域!=static_cast<std::int64_t>(新需求执行域::自我执行)||!d.完整目标||!d.同源原需求节点)
                    return 特征概念规则状态::内部不一致;
            } else if(新增目标) {
                if(*域!=static_cast<std::int64_t>(新需求执行域::自我执行)||!d.完整目标||!d.完整目标->目标.新增成员来源见证
                    ||d.来源类型!=新需求来源类型::任务子目标||!d.来源承接节点||!d.父需求节点||d.根角色)
                    return 特征概念规则状态::内部不一致;
            } else if(内容目标) {
                if(*域!=static_cast<std::int64_t>(新需求执行域::自我执行)||!d.完整目标||!d.完整目标->目标.引用内容定位)
                    return 特征概念规则状态::内部不一致;
            } else if(*域!=static_cast<std::int64_t>(新需求执行域::被认知)||!d.已知目标||!d.信息完善阶段)
                return 特征概念规则状态::内部不一致;
            // 不取需求锁、不fresh确认；合法阶段身份可被正式F引用。
            const auto registered=std::count_if(快照.入向字段组.begin(),快照.入向字段组.end(),[&](const auto& f){
                return f.所属节点==需求树根节点&&f.字段节点==被认知需求登记字段;});
            if(!内容目标&&!请求来源&&!新增目标&&!同源来源&&(registered!=1||std::any_of(快照.入向字段组.begin(),快照.入向字段组.end(),[&](const auto& f){return f.字段节点==列表成员字段;})))
                return 特征概念规则状态::内部不一致;
            if((请求来源||新增目标||同源来源)&&(registered!=0||std::count_if(快照.入向字段组.begin(),快照.入向字段组.end(),[&](const auto& f){return f.字段节点==列表成员字段;})!=1))
                return 特征概念规则状态::内部不一致;
            if (承接读据 && 内容目标 && d.复合来源) {
                using R = 特征概念规则状态;
                const auto 来源节点 = 节点字段(复合分解来源字段);
                const auto 来源快照 = std::ranges::find_if(结果.身份保护,
                    [&](const auto& 项) { return 项.结构.节点.编码 == 来源节点; });
                if (!形状正确 || 来源快照 == 结果.身份保护.end()) return R::内部不一致;
                const auto 父任务 = d.复合来源->父任务节点;
                const bool 另有取材 = std::ranges::any_of(来源快照->结构.字段组, [&](const auto& 项) {
                    const auto* 引用 = std::get_if<稳定编码>(&项.内容);
                    return 项.字段节点 != 复合父任务字段 && 引用 && *引用 == 父任务;
                });
                if (!另有取材) {
                    std::vector<基础联合节点快照> 分类保护{快照, *来源快照};
                    const auto 属于补问 = 需求属于补问需求(d,
                        [&](稳定编码 原需求) -> std::optional<新需求执行域> {
                            const auto 原需求快照 = 取得服务实例物理保护(原需求, 分类保护);
                            需求物理游标 字段{原需求快照.结构, {}};
                            if (字段.引用(节点类型字段, false) != 需求节点类型)
                                return std::nullopt;
                            const auto 执行域 = static_cast<新需求执行域>(*字段.数值(需求执行域字段));
                            要求需求物理(执行域 == 新需求执行域::自我执行 || 执行域 == 新需求执行域::被认知);
                            return 执行域;
                        });
                    if (属于补问.value_or(false)) {
                        if (!并需求保护(结果.身份保护, 分类保护)) return R::前提已变化;
                        // Q 与来源记录已核同父任务。原引用保证存在，任务所有者另行复核当前办理依据。
                        承接读据->仅身份父任务 = 父任务;
                        承接读据->分类保护 = std::move(分类保护);
                    }
                }
            }
            std::set<稳定编码> references;
            if(新增目标){references.insert(需求树根节点);references.insert(d.完整目标->目标.新增成员来源见证->基准材料节点);}
            for (const auto& 项 : 字段组) {
                const auto* 引用 = std::get_if<稳定编码>(&项.内容);
                if (!引用 || (承接读据 && 项.字段节点 == 来源承接字段 && 承接读据->仅身份父任务 == *引用))
                    continue;
                references.insert(*引用);
            }
            const auto refs=全局基础数据集.查询节点组完整结构({references.begin(),references.end()});
            if(refs.状态==基础结构操作状态::资源失败)return 特征概念规则状态::资源失败;
            if(refs.状态!=基础结构操作状态::已完成||refs.节点组.size()!=references.size())return 特征概念规则状态::内部不一致;
            for(const auto& ref:refs.节点组){if(!ref.快照)return 特征概念规则状态::内部不一致;结果.身份保护.push_back(*ref.快照);}
            return 特征概念规则状态::已完成;
        }
        const bool 有目标 = 数量(目标存在字段) != 0;
        std::optional<std::int64_t> 形式;
        if (有目标) {
            (void)节点字段(目标存在字段);
            (void)节点字段(目标特征类型字段);
            形式 = 数值字段(目标形式字段);
        } else if (数量(目标特征类型字段) || 数量(目标形式字段)
            || 数量(目标值域字段) || 数量(目标比较关系字段) || 数量(目标变化方向字段)) 形状正确 = false;
        if (数量(目标取值位置字段)) {
            const auto 位置 = 数值字段(目标取值位置字段);
            if (!位置 || (*位置 != 1 && *位置 != 2)
                || (*位置 == 2 && 形式 != static_cast<std::int64_t>(新需求目标形式::值))) 形状正确 = false;
        }
        const auto 活动 = 数值字段(活动状态字段);
        const auto 权重 = 数值字段(需求权重字段);
        if (!形状正确 || !活动 || !是活动状态值(*活动) || !权重 || *权重 < 0)
            return 特征概念规则状态::内部不一致;
        if (形式 == static_cast<std::int64_t>(新需求目标形式::值)) {
            (void)节点字段(目标值域字段);
            (void)节点字段(目标比较关系字段);
            if (数量(目标变化方向字段) != 0) 形状正确 = false;
        } else if (形式 == static_cast<std::int64_t>(新需求目标形式::变化方向)) {
            const auto 方向 = 数值字段(目标变化方向字段);
            if (!方向 || !转换目标变化方向(*方向) || 数量(目标值域字段) != 0
                || 数量(目标比较关系字段) != 0) 形状正确 = false;
        } else if (有目标) 形状正确 = false;
        if (*域 == static_cast<std::int64_t>(新需求执行域::被认知)) {
            (void)节点字段(认知理解字段);
            (void)节点字段(认知内容确认字段);
            if (数量(集合发布场景字段) || 数量(集合发布动作字段)) {
                (void)节点字段(集合发布场景字段);
                (void)节点字段(集合发布动作字段);
            }
            if (数量(需求首次发布首状态字段)) {
                (void)节点字段(需求首次发布首状态字段);
                if (数量(集合发布场景字段) != 1 || 数量(集合发布动作字段) != 1) 形状正确 = false;
            }
            if (数量(认知来源要求字段)) (void)节点字段(认知来源要求字段);
            if (!有目标 || *权重 != 0 || 数量(根角色字段) || 数量(来源类型字段)
                || 数量(来源承接字段) || 数量(外部服务要求字段)
                || 数量(服务要求确认字段) || 数量(服务需求取得执行字段)) 形状正确 = false;
            return 形状正确 ? 特征概念规则状态::已完成 : 特征概念规则状态::内部不一致;
        }
        if (数量(认知理解字段) || 数量(认知内容确认字段) || 数量(认知来源要求字段)
            || 数量(集合发布场景字段) || 数量(集合发布动作字段) || 数量(需求首次发布首状态字段)) 形状正确 = false;
        if (数量(根角色字段) != 0) {
            const auto 角色 = 数值字段(根角色字段);
            if (!角色 || !转换根角色(*角色) || 数量(来源类型字段) != 0
                || 数量(来源承接字段) != 0 || 数量(服务要求确认字段) != 0
                || 数量(服务需求取得执行字段) != 0 || 数量(外部服务要求字段) != 0 || !有目标) 形状正确 = false;
        } else {
            const auto 来源 = 数值字段(来源类型字段);
            if (来源 == static_cast<std::int64_t>(新需求来源类型::任务子目标)) {
                (void)节点字段(来源承接字段);
                if (!有目标 || 数量(外部服务要求字段)) 形状正确 = false;
            } else if (来源 == static_cast<std::int64_t>(新需求来源类型::外部服务要求)) {
                (void)节点字段(外部服务要求字段);
                if (!有目标 || 数量(来源承接字段)
                    || 数量(服务要求确认字段) != 1) 形状正确 = false;
            } else if (来源 != static_cast<std::int64_t>(新需求来源类型::本能定义)
                || 数量(来源承接字段) != 0 || 数量(外部服务要求字段) != 0 || !有目标) 形状正确 = false;
            if (来源 != static_cast<std::int64_t>(新需求来源类型::任务子目标)
                && 来源 != static_cast<std::int64_t>(新需求来源类型::外部服务要求)
                && 数量(服务要求确认字段) != 0) 形状正确 = false;
        }
        std::set<稳定编码> 确认组;
        for (const auto& 字段 : 字段组) if (字段.字段节点 == 服务要求确认字段) {
            const auto* 确认 = std::get_if<稳定编码>(&字段.内容);
            if (!确认 || !有效(*确认) || !确认组.insert(*确认).second) 形状正确 = false;
        }
        if (数量(服务需求取得执行字段) != 0) {
            (void)节点字段(服务需求取得执行字段);
            if (确认组.empty()) 形状正确 = false;
        }
        return 形状正确 ? 特征概念规则状态::已完成 : 特征概念规则状态::内部不一致;
    } catch (const std::bad_alloc&) { return 特征概念规则状态::资源失败; }
    catch (新需求目标定义核验状态 s) {
        return s == 新需求目标定义核验状态::前提已变化 ? 特征概念规则状态::前提已变化 : 特征概念规则状态::内部不一致;
    }
    catch (新服务取得目标实例状态 s) {
        return s==新服务取得目标实例状态::前提已变化 ? 特征概念规则状态::前提已变化 : 特征概念规则状态::内部不一致;
    }
    catch (...) { return 特征概念规则状态::内部不一致; }
    };
    结果.状态 = 校验();
    if (结果.状态 == 特征概念规则状态::已完成) {
        try { if (!需求内容保护未变(结果.身份保护)) 结果.状态 = 特征概念规则状态::前提已变化; }
        catch (const std::bad_alloc&) { 结果.状态 = 特征概念规则状态::资源失败; }
        catch (...) { 结果.状态 = 特征概念规则状态::内部不一致; }
    }
    if (结果.状态 != 特征概念规则状态::已完成) {
        结果.身份.reset();
        结果.身份保护.clear();
    }
    return 结果;
}

bool 新_需求类::是需求节点(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(新需求互斥);
        return 读取需求治理信息(节点).has_value();
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"核验需求身份", L"需求身份读取故障");
    }
}

// R102（SET-DOMAIN-MEMBER-CONCEPT §4）：不取需求锁；只读冻结schema与L1，按先天需求槽投影全部需求。
std::pair<特征概念规则状态,bool> 新_需求类::判断需求直接父子保护(
    稳定编码 父, 稳定编码 子, std::vector<基础联合节点快照>& 输出) const noexcept {
    using S = 特征概念规则状态;
    try {
        auto 父读 = 读取需求节点引用身份(父);
        if (父读.状态 != S::已完成) return {父读.状态,false};
        auto 子读 = 读取需求节点引用身份(子);
        if (子读.状态 != S::已完成) return {子读.状态,false};
        if (!父读.身份 || !子读.身份 || 父读.身份保护.empty() || 子读.身份保护.empty())
            return {S::内部不一致,false};
        auto 证据 = std::move(父读.身份保护);
        if (!并需求保护(证据,子读.身份保护) || !需求内容保护未变(证据))
            return {S::前提已变化,false};
        const auto 父项 = std::ranges::find_if(证据,[&](const auto& n){return n.结构.节点.编码 == 父;});
        const auto 子项 = std::ranges::find_if(证据,[&](const auto& n){return n.结构.节点.编码 == 子;});
        if (父项 == 证据.end() || 子项 == 证据.end()) return {S::内部不一致,false};
        const auto 是归属边 = [](const auto& r) {
            return r.类型 == 基础外部关系类型::父子 && r.角色或顺序 == 需求父子关系角色;
        };
        std::optional<基础外部关系> 入, 出;
        for (const auto& r : 子项->入向外部关系组) {
            if (!是归属边(r)) continue;
            if (入 || r.目标节点 != 子 || !有效(r.编码) || !有效(r.源节点) || r.源节点 == 子)
                return {S::内部不一致,false};
            入 = r;
        }
        for (const auto& r : 父项->出向外部关系组) {
            if (!是归属边(r) || r.目标节点 != 子) continue;
            if (出 || r.源节点 != 父 || !有效(r.编码))
                return {S::内部不一致,false};
            出 = r;
        }
        if (出 != (入 && 入->源节点 == 父 ? 入 : std::nullopt)) return {S::内部不一致,false};
        输出 = std::move(证据);
        return {S::已完成,出.has_value()};
    } catch (const std::bad_alloc&) { return {S::资源失败,false}; }
    catch (const std::length_error&) { return {S::资源失败,false}; }
    catch (...) { return {S::内部不一致,false}; }
}

新需求关系正式字段保护结果 新_需求类::读取需求关系正式字段保护(稳定编码 D,bool 读复合来源,bool 读首次接收来源,
    bool 读行动或基准) const noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    using N = 新需求目标定义核验状态;
    try {
        auto 读 = 读取需求节点引用身份(D);
        if (读.状态 != S::已完成) return {读.状态};
        if (!读.身份 || 读.身份保护.empty()) return {S::内部不一致};
        auto 保护 = std::move(读.身份保护);
        const auto 原 = std::ranges::find_if(保护,[&](const auto& p){return p.结构.节点.编码 == D;});
        if (原 == 保护.end()) return {S::内部不一致};
        const auto 结构 = 原->结构;
        const auto d = 解码需求治理物理(需求目标读取上下文{特征服务_,特征概念服务_},结构,false,&保护);
        if (!有效(d.需求主体存在节点)) return {S::内部不一致};
        if (!需求内容保护未变(保护)) return {S::前提已变化};
        const std::optional<稳定编码> 类型 = d.完整目标 && 有效(d.完整目标->目标.目标特征类型概念节点)
            ? std::optional<稳定编码>{d.完整目标->目标.目标特征类型概念节点} : std::nullopt;
        const auto 方向 = d.完整目标 && d.完整目标->目标.目标形式 == 新需求目标形式::变化方向
            ? std::optional<新需求变化方向>{d.完整目标->目标.目标变化方向} : std::nullopt;
        const auto 域 = d.完整目标 ? d.完整目标->目标.目标值域概念节点 : std::nullopt;
        const auto 比较 = d.完整目标 ? d.完整目标->目标.目标比较关系概念节点 : std::nullopt;
        新需求关系正式字段保护结果 result{S::已完成,d.需求主体存在节点,d.完整目标.has_value(),
            类型,std::move(保护),d.执行域,方向,域,比较};
        result.活动状态 = d.活动状态;
        result.信息完善阶段 = d.信息完善阶段;
        result.权重 = d.权重;
        if (读首次接收来源) result.首次接收来源 = d.首次接收认知来源;
        if (读行动或基准) {
            result.行动请求来源 = d.行动请求来源;
            if (d.完整目标 && d.完整目标->目标.新增成员来源见证) {
                const auto 定义 = 核验新增成员目标定义保护(*d.完整目标);
                if (定义.状态 == N::资源失败) return {S::资源失败};
                if (定义.状态 == N::依赖未就绪) return {S::读取接口未装配};
                if (定义.状态 == N::未支持) return {S::规则不支持};
                if (定义.状态 == N::前提已变化) return {S::前提已变化};
                if (定义.状态 != N::已完成 || 定义.完整保护.empty()) return {S::内部不一致};
                if (!并需求保护(result.完整保护,定义.完整保护) ||
                    !需求内容保护未变(result.完整保护)) return {S::前提已变化};
                result.新增成员基准 = d.完整目标->目标.新增成员来源见证->基准材料节点;
            }
        }
        if (读复合来源) {
        for (const auto& field : 结构.字段组) {
            if (field.字段节点 != 复合分解来源字段) continue;
            const auto* id=std::get_if<稳定编码>(&field.内容);
            if (!d.复合来源 || result.复合来源身份 || !id || !有效(*id)) return {S::内部不一致};
            const auto p=std::ranges::find_if(result.完整保护,[&](const auto& row) {
                return row.结构.节点.编码==*id;
            });
            if (p==result.完整保护.end()
                || 解码复合来源(p->结构)!=*d.复合来源
                || std::ranges::count_if(p->入向字段组,[&](const auto& f) {
                    return f.字段节点==复合分解来源字段 && f.所属节点==D;
                })!=1
                || std::ranges::any_of(p->入向字段组,[&](const auto& f) {
                    return f.字段节点==复合分解来源字段 && f.所属节点!=D;
                })) return {S::内部不一致};
            result.复合来源身份=*id;
        }
        if (result.复合来源身份.has_value()!=d.复合来源.has_value()) return {S::内部不一致};
        }
        return result;
    } catch (N s) {
        switch (s) {
        case N::前提已变化: return {S::前提已变化};
        case N::资源失败: return {S::资源失败};
        case N::依赖未就绪: return {S::读取接口未装配};
        case N::未支持: return {S::规则不支持};
        default: return {S::内部不一致};
        }
    } catch (const 需求物理读取失败& r) {
        if (r.原因 == B::节点不存在) return {S::前提已变化};
        if (r.原因 == B::资源失败) return {S::资源失败};
        return {S::内部不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

特征概念规则状态 新_需求类::判断需求目标归组保护(
    稳定编码 列表,稳定编码 D,bool& 成员,std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 特征概念规则状态;
    using N = 新需求目标定义核验状态;
    try {
        if (!有效(列表) || !有效(D)) return S::入口拒绝;
        std::lock_guard 锁(新需求互斥);
        if (!结构已初始化()) return S::读取接口未装配;
        auto 资格 = 读取需求节点引用身份(D);
        if (资格.状态 != S::已完成) return 资格.状态;
        if (!资格.身份 || 资格.身份保护.empty()) return S::内部不一致;
        auto proof = std::move(资格.身份保护);
        const auto 原点 = 取得服务实例物理保护(D,proof);
        const auto 上下文 = 需求目标读取上下文{特征服务_,特征概念服务_};
        const auto 治理 = 解码需求治理物理(上下文,原点.结构,false,&proof);
        if (!治理.完整目标 || 治理.执行域 != 新需求执行域::自我执行) return S::规则不支持;
        const auto 实际 = 核验需求列表物理(上下文,投影完整需求(治理),&proof);
        if (列表 != 实际) {
            const auto 场 = 取得服务实例物理保护(列表,proof);
            if (需求物理游标{场.结构,{}}.引用(节点类型字段,false) != 需求列表项节点类型)
                return S::材料类型不相容;
            const auto 候选 = 解码需求列表物理(场.结构);
            const auto 根 = 取得服务实例物理保护(需求树根节点,proof);
            const auto 登记 = 需求物理游标{根.结构,{}}.引用组(需求列表项字段);
            if (std::ranges::find(登记,列表) == 登记.end()) return S::材料类型不相容;
            if (std::ranges::find(候选.需求节点组,D) != 候选.需求节点组.end()) return S::内部不一致;
        }
        if (!需求内容保护未变(proof)) return S::前提已变化;
        成员 = 实际 == 列表;
        保护 = std::move(proof);
        return S::已完成;
    } catch (N e) {
        switch (e) {
        case N::前提已变化: return S::前提已变化;
        case N::资源失败: return S::资源失败;
        case N::依赖未就绪: return S::读取接口未装配;
        case N::未支持: return S::规则不支持;
        default: return S::内部不一致;
        }
    } catch (const 需求物理读取失败& e) {
        return e.原因 == 基础结构操作状态::资源失败 ? S::资源失败
            : e.原因 == 基础结构操作状态::节点不存在 ? S::前提已变化 : S::内部不一致;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

新需求关系正式字段保护结果 新_需求类::读取正式自我根目标保护(新需求根角色 角色) const noexcept {
    using S = 特征概念规则状态;
    using N = 新需求目标定义核验状态;
    try {
        if (角色 != 新需求根角色::安全 && 角色 != 新需求根角色::服务) return {S::入口拒绝};
        const auto 根 = 角色 == 新需求根角色::安全 ? 安全根需求节点 : 服务根需求节点;
        if (!有效(根) || !有效(需求树根节点)) return {S::读取接口未装配};
        auto r = 读取需求关系正式字段保护(根);
        if (r.状态 != S::已完成) return r;
        if (!r.有完整目标 || !r.目标FT || !r.目标值域 || !r.目标比较) return {S::内部不一致};
        const auto 上下文 = 需求目标读取上下文{特征服务_,特征概念服务_};
        const auto 原 = 取得服务实例物理保护(根,r.完整保护);
        const auto D = 投影完整需求(解码需求治理物理(上下文,原.结构,false,&r.完整保护));
        if (D.根角色 != 角色 || D.父需求节点 || D.目标存在节点 != r.主体
            || D.目标.目标特征类型概念节点 != *r.目标FT || D.目标.目标值域概念节点 != r.目标值域
            || D.目标.目标比较关系概念节点 != r.目标比较)
            return {S::内部不一致};
        (void)核验需求列表物理(上下文,D,&r.完整保护);
        const auto 本能目标 = 核验需求目标定义保护(D.目标,特征概念服务_,二次特征概念服务_);
        switch (本能目标.状态) {
        case N::已完成: break;
        case N::前提已变化: return {S::前提已变化};
        case N::资源失败: return {S::资源失败};
        case N::依赖未就绪: return {S::读取接口未装配};
        default: return {S::内部不一致};
        }
        if (本能目标.完整保护.empty() || !并需求保护(r.完整保护,本能目标.完整保护)
            || !需求内容保护未变(r.完整保护)) return {S::前提已变化};
        r.根需求 = 根;
        return r;
    } catch (N e) {
        return {e == N::前提已变化 ? S::前提已变化 : e == N::资源失败 ? S::资源失败 : S::内部不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

基础结构操作状态 新_需求类::核需求比较概念保护(
    稳定编码 id,std::vector<基础联合节点快照>& 输出,bool& 漂移) const noexcept {
    漂移 = false;
    auto r = 二次特征概念服务_.读取二次特征定义保护(id);
    漂移 = r.前提已变化;
    if (r.状态 == 基础结构操作状态::已完成) {
        if (!r.信息 || r.预期节点组.empty()) return 基础结构操作状态::内部不一致;
        输出 = std::move(r.预期节点组);
    }
    return r.状态;
}

新需求目标存在保护结果 新_需求类::读取关系目标存在保护(稳定编码 D) const noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    using N = 新需求目标定义核验状态;
    try {
        auto 读 = 读取需求节点引用身份(D);
        if (读.状态 != S::已完成) return {读.状态};
        if (!读.身份 || 读.身份保护.empty()) return {S::内部不一致};
        auto 保护 = std::move(读.身份保护);
        const auto 原 = std::ranges::find_if(保护, [&](const auto& p) {return p.结构.节点.编码 == D;});
        if (原 == 保护.end()) return {S::内部不一致};
        // 正式目标可能由特征承载。复制原节点后由同一个正式解码器收集其字段与值保护。
        const auto 源结构 = 原->结构;
        const auto 需求 = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 源结构, false, &保护);
        const auto 目标 = 需求.已知目标 ? 需求.已知目标->目标存在节点
            : 需求.完整目标 ? 转已知需求目标(*需求.完整目标).目标存在节点 : std::nullopt;
        if (目标) {
            const auto 分类 = 读取需求目标类别(存在服务_, 词条读取_, 接收认知语言读取接口_, *目标);
            if (分类.语言材料未就绪) return {S::读取接口未装配};
            if (分类.类别 != 正式内容值种类::存在引用) return {S::规则不支持};
            const auto 端点 = 存在服务_.读取存在身份保护(*目标);
            if (端点.状态 == B::资源失败) return {S::资源失败};
            if (端点.前提已变化 || 端点.状态 == B::节点不存在) return {S::前提已变化};
            if (端点.状态 != B::已完成 || !端点.信息 || 端点.预期节点组.empty()) return {S::内部不一致};
            if (!并需求保护(保护, 端点.预期节点组)) return {S::前提已变化};
        }
        if (!需求内容保护未变(保护)) return {S::前提已变化};
        return {S::已完成, 目标, std::move(保护)};
    } catch (N 状态) {
        switch (状态) {
        case N::前提已变化: return {S::前提已变化};
        case N::资源失败: return {S::资源失败};
        case N::依赖未就绪: return {S::读取接口未装配};
        case N::未支持: return {S::规则不支持};
        default: return {S::内部不一致};
        }
    } catch (const 需求物理读取失败& r) {
        if (r.原因 == B::节点不存在) return {S::前提已变化};
        if (r.原因 == B::资源失败) return {S::资源失败};
        return {S::内部不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

特征概念规则状态 新_需求类::读取需求直接内容无锁(稳定编码 D,
    std::vector<std::pair<稳定编码, 正式内容值>>& 内容组,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using R = 特征概念规则状态;
    内容组.clear(); 保护.clear();
    try {
        const auto 身份 = 读取需求节点引用身份(D);
        if (身份.状态 != R::已完成) return 身份.状态;
        if (!身份.身份 || 身份.身份保护.empty()) return R::内部不一致;
        保护 = 身份.身份保护;
        const auto 原D = std::find_if(保护.begin(), 保护.end(),
            [&](const auto& 项) { return 项.结构.节点.编码 == D; });
        if (原D == 保护.end()) return R::内部不一致;
        const auto 需求 = 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 原D->结构);
        for (std::uint32_t 槽 = 先天特征类型槽::需求主体; 槽 <= 先天特征类型槽::内容确认来源; ++槽) {
            const auto r = 特征概念服务_.读取先天特征类型槽(槽);
            if (r.状态 == R::值不存在) return R::读取接口未装配;
            if (r.状态 != R::已完成) return r.状态;
            if (!r.类型根) return R::内部不一致;
            if (!并需求保护(保护, r.完整保护组)) return R::前提已变化;
            内容组.emplace_back(*r.类型根, 投影需求内容(*r.类型根, 槽, 需求,存在服务_,词条读取_,接收认知语言读取接口_).内容);
        }
        return R::已完成;
    } catch (新需求目标定义核验状态 s) {
        if(s==新需求目标定义核验状态::未支持)return R::规则不支持;
        if(s==新需求目标定义核验状态::依赖未就绪)return R::读取接口未装配;
        if(s==新需求目标定义核验状态::资源失败)return R::资源失败;
        return s == 新需求目标定义核验状态::前提已变化 ? R::前提已变化 : R::内部不一致;
    } catch (const 需求物理读取失败& 错误) {
        return 错误.原因 == 基础结构操作状态::节点不存在 ? R::前提已变化
            : 错误.原因 == 基础结构操作状态::资源失败 ? R::资源失败 : R::内部不一致;
    } catch (const std::bad_alloc&) { return R::资源失败; }
    catch (...) { return R::内部不一致; }
}

特征成员概念归属结果 新_需求类::判定需求集合成员概念(稳定编码 D, 稳定编码 C) const noexcept {
    return 判定需求集合成员概念内部(D,C,nullptr);
}

特征成员概念归属结果 新_需求类::判定先天需求归属保护(
    稳定编码 D,稳定编码 C,std::vector<基础联合节点快照>& 输出) const noexcept {
    return 判定需求集合成员概念内部(D,C,&输出);
}

特征成员概念归属结果 新_需求类::判定需求集合成员概念内部(
    稳定编码 D, 稳定编码 C, std::vector<基础联合节点快照>* 输出) const noexcept {
    using R = 特征概念规则状态; using F = 正式内容符合状态; using G = 特征成员概念归属;
    try {
        if (!有效(D) || !有效(C)) return {R::入口拒绝, G::未知};
        正式嵌套判定防护 防护(D, C);
        if (!防护.允许()) return {R::已完成, G::未知};
        const auto 先天 = 存在概念服务_.读取先天需求任务方法概念();
        if (先天.状态 != 正式结构操作状态::已读取 || !先天.信息) return {R::读取接口未装配, G::未知};
        // 设计3.1：需求集合只认槽1需求或其下位信息结构概念。
        const auto 合法 = 存在概念服务_.正式结构概念属于(C, 先天.信息->需求);
        if (!合法) return {R::前提已变化, G::未知};
        if (!*合法) return {R::入口拒绝, G::未知};
        // 方案D：先天下位概念“补问需求”“被认知需求”按需求事实判定，不走结构内容推断
        // （引用内容定位不在直接内容投影内，结构推断只能得到未知）。
        if (const auto 种类 = 识别先天需求范围(*先天.信息, C); 种类 && *种类 != 先天需求范围种类::根) {
            const auto 读治理 = [&](稳定编码 节点, std::vector<基础联合节点快照>& 保护)
                -> std::pair<R, std::optional<新需求治理信息>> {
                const auto 身份 = 读取需求节点引用身份(节点);
                if (身份.状态 == R::值不存在) return {R::已完成, std::nullopt};
                if (身份.状态 != R::已完成) return {身份.状态, std::nullopt};
                if (!身份.身份 || 身份.身份保护.empty()) return {R::内部不一致, std::nullopt};
                const auto 原 = std::find_if(身份.身份保护.begin(), 身份.身份保护.end(),
                    [&](const auto& 项) { return 项.结构.节点.编码 == 节点; });
                if (原 == 身份.身份保护.end()) return {R::内部不一致, std::nullopt};
                if (!并需求保护(保护, 身份.身份保护)) return {R::前提已变化, std::nullopt};
                return {R::已完成, 解码需求治理物理(需求目标读取上下文{特征服务_, 特征概念服务_}, 原->结构)};
            };
            try {
                std::vector<基础联合节点快照> 保护;
                const auto [状态, 需求] = 读治理(D, 保护);
                if (状态 != R::已完成) return {状态, G::未知};
                if (!需求) return {R::已完成, G::不属于};
                std::optional<R> 被引用状态;
                const auto 属于 = *种类 == 先天需求范围种类::被认知需求
                    ? std::optional<bool>{需求属于被认知需求(*需求)}
                    : 需求属于补问需求(*需求, [&](稳定编码 被引用) -> std::optional<新需求执行域> {
                        const auto [r, d] = 读治理(被引用, 保护);
                        if (r != R::已完成) { 被引用状态 = r; return std::nullopt; }
                        if (!d) { 被引用状态 = R::前提已变化; return std::nullopt; }
                        return d->执行域;
                    });
                if (!属于) return {被引用状态.value_or(R::前提已变化), G::未知};
                if (输出) {
                    const auto 定义 = 存在概念服务_.读取正式结构有效内容保护(C);
                    using S = 正式结构有效内容读取状态;
                    if (定义.状态 == S::资源失败) return {R::资源失败,G::未知};
                    if (定义.状态 == S::依赖未就绪) return {R::读取接口未装配,G::未知};
                    if (定义.状态 == S::前提已变化) return {R::前提已变化,G::未知};
                    if (定义.状态 != S::已读取 || !定义.信息
                        || 定义.信息->概念节点 != C || 定义.完整保护组.empty())
                        return {R::内部不一致,G::未知};
                    if (!并需求保护(保护,定义.完整保护组)) return {R::前提已变化,G::未知};
                }
                if (!需求内容保护未变(保护)) return {R::前提已变化, G::未知};
                if (输出) *输出 = std::move(保护);
                return {R::已完成, *属于 ? G::属于 : G::不属于};
            } catch (新需求目标定义核验状态 s) {
                return {s == 新需求目标定义核验状态::前提已变化 ? R::前提已变化 : R::内部不一致, G::未知};
            } catch (const 需求物理读取失败& 错误) {
                return {错误.原因 == 基础结构操作状态::节点不存在 ? R::前提已变化
                    : 错误.原因 == 基础结构操作状态::资源失败 ? R::资源失败 : R::内部不一致, G::未知};
            }
        }
        if (输出) return {R::规则不支持,G::未知};
        if (C == 先天.信息->需求) {
            const auto 身份 = 读取需求节点引用身份(D);
            if (身份.状态 == R::已完成) return {R::已完成, 身份.身份 ? G::属于 : G::不属于};
            if (身份.状态 == R::值不存在) return {R::已完成, G::不属于};
            return {身份.状态, G::未知};
        }
        std::vector<std::pair<稳定编码, 正式内容值>> 内容组;
        std::vector<基础联合节点快照> 保护;
        const auto 读 = 读取需求直接内容无锁(D, 内容组, 保护);
        if (读 == R::值不存在) return {R::已完成, G::不属于};
        if (读 != R::已完成) return {读, G::未知};
        bool 依赖未就绪 = false;
        const auto 查 = [&](稳定编码 FT) -> const 正式内容值* {
            for (const auto& [ft, v] : 内容组) if (ft == FT) return &v;
            return nullptr;
        };
        const 正式直接内容读取器 读取 = [&](稳定编码 实例, 稳定编码 FT) -> 正式内容值 {
            if (实例 != D) throw std::runtime_error("需求归属判定切换了实例");
            const auto* v = 查(FT);
            if (!v) throw F::未支持;
            return *v;
        };
        const 正式引用身份核验器 身份 = [&](基础概念原语 p, const std::vector<std::int64_t>& 数值,
            const std::vector<稳定编码>& 引用参数, const 正式内容值& v) -> 正式内容符合结果 {
            if (v.种类 == 正式内容值种类::I64数值 || !v.值) return {F::不符合, {}};
            const auto 节点 = std::get<稳定编码>(*v.值);
            if (p == 基础概念原语::合法存在) {
                if (v.种类 != 正式内容值种类::存在引用) return {F::不符合, {}};
                const auto r = 存在服务_.读取存在身份保护(节点);
                if (r.前提已变化) return {F::前提已变化, {}};
                if (r.状态 == 基础结构操作状态::资源失败) return {F::资源失败, {}};
                return {r.信息 ? F::符合 : F::不符合, r.预期节点组};
            }
            if (p == 基础概念原语::具名领域身份 && 数值.size() == 1) {
                if (数值.front() == 16) {
                    if (v.种类 != 正式内容值种类::词条引用) return {F::不符合,{}};
                    if (!词条读取_) { 依赖未就绪 = true; return {F::未支持,{}}; }
                    const auto w = 词条读取_->读取词条特征信息(节点);
                    if (w.状态 == 新词条查询状态::资源失败) return {F::资源失败,{}};
                    if (w.状态 == 新词条查询状态::未找到 || w.状态 == 新词条查询状态::输入不合法)
                        return {F::不符合,{}};
                    if (w.状态 != 新词条查询状态::已找到 || !w.信息)
                        throw std::runtime_error("word identity predicate read failed");
                    return {F::符合,{}};
                }
                if (数值.front() == 18) {
                    if (v.种类 != 正式内容值种类::信息对象引用) return {F::不符合,{}};
                    const auto 身份 = 新_语言类::取得分界稳定身份读取接口().读取信息对象身份(节点);
                    if (身份.状态 == 新信息对象身份读取状态::资源失败) return {F::资源失败,{}};
                    if (身份.状态 == 新信息对象身份读取状态::依赖未就绪) {
                        依赖未就绪 = true;
                        return {F::未支持,{}};
                    }
                    return {身份.状态 == 新信息对象身份读取状态::已读取 ? F::符合 : F::不符合,{}};
                }
                if (数值.front() == 2 || 数值.front() == 3) {
                    const auto 种类 = 数值.front() == 2 ? 正式内容值种类::语言理解引用 : 正式内容值种类::内容确认引用;
                    const bool 同来源 = v.种类 == 种类 && std::any_of(内容组.begin(), 内容组.end(),
                        [&](const auto& x) { return x.second.种类 == 种类 && x.second.值 == v.值; });
                    return {同来源 ? F::符合 : F::不符合, {}};
                }
                if (数值.front() == 15 && v.种类 == 正式内容值种类::需求引用) {
                    const auto r = 读取需求节点引用身份(节点);
                    if (r.状态 == R::资源失败) return {F::资源失败, {}};
                    if (r.状态 == R::前提已变化) return {F::前提已变化, {}};
                    if (r.状态 == R::读取接口未装配) { 依赖未就绪 = true; return {F::未支持, {}}; }
                    return {r.身份 ? F::符合 : F::不符合, r.身份保护};
                }
                return {F::未支持, {}};
            }
            if (p == 基础概念原语::词条同键) {
                if (v.种类 != 正式内容值种类::词条引用) return {F::不符合,{}};
                if (!数值.empty() || 引用参数.size() != 1)
                    throw std::logic_error("demand word key primitive arguments invalid");
                if (!词条读取_) { 依赖未就绪 = true; return {F::未支持,{}}; }
                const auto a = 词条读取_->获取词条(节点);
                const auto b = 词条读取_->获取词条(引用参数.front());
                if (a.状态 == 新词条查询状态::资源失败 || b.状态 == 新词条查询状态::资源失败)
                    return {F::资源失败,{}};
                if (b.状态 == 新词条查询状态::未找到) return {F::不适用,{}};
                if (a.状态 == 新词条查询状态::未找到) return {F::不符合,{}};
                if (a.状态 != 新词条查询状态::已找到 || !a.信息
                    || b.状态 != 新词条查询状态::已找到 || !b.信息)
                    throw std::logic_error("demand word key identity unreadable");
                const bool same = a.信息->语言节点 == b.信息->语言节点
                    && a.信息->规范化合同节点 == b.信息->规范化合同节点
                    && a.信息->规范化词面 == b.信息->规范化词面;
                return {same ? F::符合 : F::不符合,{}};
            }
            if (p == 基础概念原语::正式信息身份) return {F::符合, {}};
            if (v.种类 != 正式内容值种类::概念引用) return {F::不符合, {}};
            if (p == 基础概念原语::合法FT根 || p == 基础概念原语::合法特征概念) {
                const auto r = 特征概念服务_.读取特征概念定义保护(节点);
                if (r.前提已变化) return {F::前提已变化, {}};
                if (r.状态 == 基础结构操作状态::资源失败) return {F::资源失败, {}};
                return {r.信息 && (p != 基础概念原语::合法FT根 || r.信息->实例所属特征类型 == 节点) ? F::符合 : F::不符合, r.预期节点组};
            }
            if (p == 基础概念原语::合法比较关系) {
                const auto r = 二次特征概念服务_.读取二次特征定义保护(节点);
                if (r.前提已变化) return {F::前提已变化, {}};
                if (r.状态 == 基础结构操作状态::资源失败) return {F::资源失败, {}};
                return {r.信息 ? F::符合 : F::不符合, r.预期节点组};
            }
            if (p == 基础概念原语::正式概念身份) {
                const 正式概念身份读取接口* 提供者[]{&特征概念服务_, &二次特征概念服务_, &存在概念服务_};
                for (const auto* owner : 提供者) {
                    const auto r = owner->读取正式概念身份保护(节点);
                    if (r.状态 == 正式概念读取状态::前提已变化) return {F::前提已变化, {}};
                    if (r.状态 == 正式概念读取状态::依赖未就绪) { 依赖未就绪 = true; return {F::未支持, {}}; }
                    if (r.身份) return {F::符合, r.身份->完整保护组};
                }
                return {F::不符合, {}};
            }
            return {F::未支持, {}};
        };
        // 801/802 同D关联：沿用判定被认知需求内容保护的同D读取口径。
        const 正式关联约束核验器 关联 = [&](稳定编码 实例, const 结构约束定义& r) -> 正式内容符合结果 {
            if (实例 != D) throw std::runtime_error("需求归属关联切换了实例");
            if (r.原语 != 结构约束原语::域属于FT && r.原语 != 结构约束原语::比较适用于目标) return {F::未支持, {}};
            for (const auto FT : r.项目FT组) {
                const auto* 值 = 查(FT);
                if (!值) return {F::未支持, {}};
                if (值->状态 == 正式内容值状态::当前未知) return {F::当前未知, {}};
                if (值->状态 == 正式内容值状态::不适用) return {F::不符合, {}};
            }
            return {F::符合, {}};
        };
        const 正式结构范围判定器 嵌套 = [&](const 正式内容值& v, 稳定编码 C2) -> 特征成员概念归属结果 {
            if (!v.值 || !std::holds_alternative<稳定编码>(*v.值)) return {R::已完成, G::未知};
            const auto 节点 = std::get<稳定编码>(*v.值);
            特征成员概念归属结果 r;
            if (v.种类 == 正式内容值种类::需求引用) r = 判定需求集合成员概念(节点, C2);
            else if (v.种类 == 正式内容值种类::存在引用)
                r = static_cast<const 特征存在成员读取接口&>(存在服务_).判定存在集合成员概念(节点, C2);
            else return {R::已完成, G::未知}; // W仍是词条，未支持其普通存在结构嵌套归属
            if (r.状态 == R::读取接口未装配) 依赖未就绪 = true;
            return r;
        };
        const auto 结果 = 存在概念服务_.判定正式结构内容(C, D, 读取, 身份, 关联, {}, 嵌套);
        if (结果.状态 == F::资源失败) return {R::资源失败, G::未知};
        if (结果.状态 == F::前提已变化) return {R::前提已变化, G::未知};
        if (!并需求保护(保护, 结果.完整保护组) || !需求内容保护未变(保护)) return {R::前提已变化, G::未知};
        if (结果.状态 == F::符合) return {R::已完成, G::属于};
        if (结果.状态 == F::不符合) return {R::已完成, G::不属于};
        if (依赖未就绪) return {R::读取接口未装配, G::未知};
        return {R::已完成, G::未知};
    } catch (const std::bad_alloc&) { return {R::资源失败, G::未知}; }
    catch (...) { return {R::内部不一致, G::未知}; }
}

} // namespace 海中鱼巣

namespace 海中鱼巣 {
struct 新服务要求确认语义保护::实现 {
    新服务要求确认目标 确认;
    std::vector<基础联合节点快照> 预期;
};
新服务要求确认语义保护::新服务要求确认语义保护(std::unique_ptr<实现> p) noexcept : 实现_(std::move(p)) {}
新服务要求确认语义保护::新服务要求确认语义保护(新服务要求确认语义保护&&) noexcept = default;
新服务要求确认语义保护& 新服务要求确认语义保护::operator=(新服务要求确认语义保护&&) noexcept = default;
新服务要求确认语义保护::~新服务要求确认语义保护() = default;
const 新服务要求确认目标& 新服务要求确认语义保护::确认() const noexcept { return 实现_->确认; }
const std::vector<基础联合节点快照>& 新服务要求确认语义保护::预期节点组() const noexcept { return 实现_->预期; }
} // namespace 海中鱼巣
