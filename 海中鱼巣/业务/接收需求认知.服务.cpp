#include "表达.组织.h"
#include "接收需求认知.服务.h"
#include "新_外设世界树类.h"
#include "字段询问.语言服务.h"
#include "新_世界树类.h"
#include "../适配/适配器.UTC时钟.h"
#include "转换.语言场景基础.h"
#include "表达.基础语言.h"
#include "转换.语言场景共同.h"
#include "查询.词典候选.h"
#include "../领域/新_自然语言世界树类.h"
#include "../领域/新_场景类.h"
#include "../领域/新_需求类.h"
#include "../领域/新_任务类.h"
#include "../领域/语言分界.数据.h"
#include "../领域/概念_二次特征类.h"
#include "../领域/关系概念类.h"
#include "../核心/容错检查.h"
#include "../核心/日志系统.h"
#ifdef HY_EGO_DEBUG_LOG_RECEIVED_DEMAND_PARSE
#include <atomic>
#endif
#include <sstream>
#include <algorithm>
#include <charconv>
#include <chrono>
#include <functional>
#include <iterator>
#include <map>
#include <mutex>
#include <set>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣 {
namespace {
using 阶段=接收需求认知阶段;
struct 推进中断 final {阶段 状态;std::string 原因;};
void 检查认知停止(std::stop_token stop){
    if(stop.stop_requested())throw 推进中断{阶段::停止未完成,"停止前保留已接纳消息及已发表材料"};
}
[[noreturn]] void 漂移(){throw 推进中断{阶段::前提变化,"正式来源或解释依据已变化"};}
[[noreturn]] void 资源(){throw 推进中断{阶段::资源延后,"正式读取或分配资源未完成"};}
class 接收篇章主体观察 final {
    enum class 称名状态 { 未决, 候选, 已识别 };

public:
    void 记录未绑定候选(const 语言基础统一输入结果& 解释, 稳定编码 语言,
        const 概念_名称关系类& 名称, 接收语言句段解释& 句) {
        using O = 新语言知识含义操作;
        using P = 新语言知识参数角色;
        using K = 新语言知识角色种类;
        using C = 新语言知识角色类别;
        if (!句.静态结构 || 解释.图解释状态 != 基础语言输入状态::静态角色待取材) {
            前文可判_ = false;
            return;
        }
        const auto& 结构 = *句.静态结构;
        const auto 是当前主体缺口 = [&](const auto& 项) {
            return 项.知识节点 == 结构.所用构式 && 项.操作 == 结构.操作
                && 项.参数 == P::主体 && 项.种类 == K::领域对象引用 && 项.类别 == C::存在;
        };
        const auto& 缺口 = 解释.静态角色缺口组;
        const auto 主体 = std::ranges::find_if(缺口, 是当前主体缺口);
        const auto 静态主体 = std::ranges::find(结构.角色组, P::主体, &接收语言已解释角色::参数);
        if (主体 == 缺口.end() || std::ranges::count_if(缺口, 是当前主体缺口) != 1
            || 静态主体 == 结构.角色组.end() || 静态主体->值
            || 主体->角色.角色编号 != 静态主体->角色编号
            || 主体->起始标量 >= 主体->结束标量 || 主体->结束标量 > 句.结束标量 - 句.起始标量
            || 句.起始标量 + 主体->起始标量 != 静态主体->起始标量
            || 句.起始标量 + 主体->结束标量 != 静态主体->结束标量) {
            前文可判_ = false;
            return;
        }
        const auto 起 = 静态主体->起始标量;
        const auto 末 = 静态主体->结束标量;
        if (结构.操作 == O::概念归类) {
            const auto [状态, 名称关系] = 识别称名(主体->词条, 名称);
            if (状态 == 称名状态::未决) {
                前文可判_ = false;
                return;
            }
            句.主体关系 = 接收语言主体关系{起,末,起,末,结构.所用构式,{},false};
            if (主体->词条)
                句.主体关系->来源 = 接收语言主体来源{主体->词条,名称关系,{}};
            记入前文(*句.主体关系);
            return;
        }
        const auto 指代 = 结构.操作 == O::特征描述 ? 第三方单指(主体->词条, 语言, 名称) : std::nullopt;
        if (!指代) {
            前文可判_ = false;
            return;
        }
        const bool 唯一 = 前文可判_ && 首个称名_ && !多个前文对象_;
        句.主体关系 = 接收语言主体关系{起,末,唯一 ? 首个称名_->对象起始标量 : 0,
            唯一 ? 首个称名_->对象结束标量 : 0,结构.所用构式,指代->概念.节点,false,
            接收语言主体来源{指代->词条.节点,指代->节点,{}}};
    }

    void 记录(const 语言基础统一输入结果& 解释, 稳定编码 语言, const 概念_名称关系类& 名称,
        新_自然语言世界树类& 世界, const 新语言前置来源信息& 来源, 接收语言句段解释& 句) {
        if (句.静态结构) {
            using C=新语言知识角色类别;
            using P=新语言知识参数角色;
            const auto& 结构=*句.静态结构;
            if (结构.操作 == 新语言知识含义操作::特征子类型定义
                || 结构.操作 == 新语言知识含义操作::特征有序大于) return;
            const auto 项=std::ranges::find(结构.角色组,P::主体,&接收语言已解释角色::参数);
            const auto* 引用=项!=结构.角色组.end() && 项->值 ? std::get_if<语言图引用值>(&*项->值) : nullptr;
            if (引用 && 引用->类别==C::存在) {
                const auto 起=项->起始标量;
                const auto 末=项->结束标量;
                接收语言主体来源 来源{{},{},引用->节点};
                if (引用->选用名称关系) {
                    const auto 已选=名称.获取名称关系(*引用->选用名称关系);
                    核名称读取状态(已选.状态);
                    if (!已选.信息 || 已选.信息->节点!=*引用->选用名称关系
                        || (引用->来源概念 && 已选.信息->概念节点!=*引用->来源概念)) 漂移();
                    来源.词条=已选.信息->词条节点;
                    来源.名称关系=已选.信息->节点;
                }
                句.主体关系=接收语言主体关系{起,末,起,末,结构.所用构式,{},true,std::move(来源)};
                记入前文(*句.主体关系);
                return;
            }
        }
        const auto 主体 = std::find_if(解释.静态角色缺口组.begin(), 解释.静态角色缺口组.end(),
            [](const auto& 项) {
                return 项.参数 == 新语言知识参数角色::主体
                    && 项.种类 == 新语言知识角色种类::领域对象引用
                    && 项.类别 == 新语言知识角色类别::存在;
            });
        using O = 新语言知识含义操作;
        if (解释.图解释状态 != 基础语言输入状态::静态角色待取材
            || 主体 == 解释.静态角色缺口组.end()
            || (主体->操作 != O::概念归类 && 主体->操作 != O::特征描述)) {
            前文可判_ = false;
            return;
        }

        const auto 起 = 句.起始标量 + 主体->起始标量;
        const auto 末 = 句.起始标量 + 主体->结束标量;
        if (主体->操作 == O::概念归类) {
            const auto [称名,名称关系] = 识别称名(主体->词条, 名称);
            if (称名 == 称名状态::未决) {
                前文可判_ = false;
                return;
            }
            using C = 新语言知识角色类别;
            using P = 新语言知识参数角色;
            using S = 新来源子场景状态;
            std::optional<稳定编码> 局部对象;
            if (称名 == 称名状态::候选 && 句.静态结构 && 句.静态结构->所用构式 == 主体->知识节点) {
                auto& 角色组 = 句.静态结构->角色组;
                const auto 角色 = std::ranges::find(角色组, P::主体, &接收语言已解释角色::参数);
                if (角色 != 角色组.end() && !角色->值 && 角色->起始标量 == 起 && 角色->结束标量 == 末) {
                    const auto 对象 = 世界.建立或取得接收局部对象(来源, 起, 末, 主体->知识节点);
                    if (对象.状态 == S::资源失败) 资源();
                    if (对象.状态 == S::前提已变化 || 对象.状态 == S::未建立) 漂移();
                    if (对象.状态 == S::已建立 || 对象.状态 == S::已存在) {
                        if (!对象.信息) throw std::logic_error("received local object has no formal readback");
                        局部对象 = 对象.信息->存在;
                        角色->值 = 语言图引用值{C::存在, *局部对象, {}, {}};
                        移除主体缺口(句, 起, 末);
                    }
                }
            }
            句.主体关系 = 接收语言主体关系{起, 末, 起, 末, 主体->知识节点, {},
                称名 == 称名状态::已识别 || 局部对象.has_value()};
            if (主体->词条 || 局部对象)
                句.主体关系->来源=接收语言主体来源{主体->词条,名称关系,局部对象};
            记入前文(*句.主体关系);
            return;
        }

        const auto 指代 = 第三方单指(主体->词条, 语言, 名称);
        if (!指代) {
            前文可判_ = false;
            return;
        }
        if (!前文可判_ || !首个称名_ || 多个前文对象_) {
            句.主体关系=接收语言主体关系{起,末,0,0,主体->知识节点,指代->概念.节点,false,
                接收语言主体来源{指代->词条.节点,指代->节点,{},正式前文候选_.size() == 2
                    ? 正式前文候选_ : std::vector<稳定编码>{}}};
            前文可判_=false;
            return;
        }
        const auto 对象=首个称名_->来源 ? 首个称名_->来源->已绑定存在 : std::nullopt;
        句.主体关系 = 接收语言主体关系{起, 末, 首个称名_->对象起始标量,
            首个称名_->对象结束标量, 主体->知识节点, 指代->概念.节点, 首个称名_->已确定,
            接收语言主体来源{指代->词条.节点,指代->节点,对象}};
        if (句.主体关系->已确定) 移除主体缺口(句, 起, 末);
    }

private:
    static void 移除主体缺口(接收语言句段解释& 句, std::uint64_t 起, std::uint64_t 末) {
        std::erase_if(句.缺口组, [起, 末](const auto& 缺口) {
            return 缺口.种类 == 新前置语言缺口种类::对象未唯一绑定
                && 缺口.起始标量 == 起 && 缺口.结束标量 == 末;
        });
    }

    void 记入前文(const 接收语言主体关系& 出现) {
        if (出现.来源 && 出现.来源->已绑定存在 && 正式前文候选_.size() < 2) {
            const auto E = *出现.来源->已绑定存在;
            if (std::ranges::find(正式前文候选_, E) == 正式前文候选_.end())
                正式前文候选_.push_back(E);
        }
        if (!首个称名_) {
            首个称名_=出现;
            return;
        }
        if (出现.来源 && 首个称名_->来源 && 出现.来源->已绑定存在
            && 出现.来源->已绑定存在==首个称名_->来源->已绑定存在) return;
        多个前文对象_=true;
    }

    static void 核名称读取状态(概念名称关系查询状态 状态) {
        using S = 概念名称关系查询状态;
        switch (状态) {
        case S::已找到:
        case S::未找到:
        case S::依赖不存在:
            return;
        case S::依赖已变化:
        case S::读取漂移:
            漂移();
        case S::读取未完成:
        case S::资源失败:
        case S::工程未完成:
            资源();
        case S::输入不合法:
        case S::结构不一致:
            throw std::logic_error("received subject name relation inconsistent");
        }
        throw std::logic_error("unknown subject name relation status");
    }

    static std::pair<称名状态,std::optional<稳定编码>> 识别称名(const std::optional<稳定编码>& 词,
        const 概念_名称关系类& 名称) {
        // 未登记的整段也可能是复合指称，只保留其候选范围。
        if (!词) return {称名状态::候选,{}};
        const auto 结果=名称.读取词条名称候选保护(*词);
        核名称读取状态(结果.状态);
        if (结果.状态==概念名称关系查询状态::未找到) return {称名状态::候选,{}};
        if (结果.状态!=概念名称关系查询状态::已找到 || 结果.候选组.size()!=1)
            return {称名状态::未决,{}};
        const auto* 普通=std::get_if<概念名称关系信息>(&结果.候选组.front());
        if (!普通) return {称名状态::未决,{}};
        return {称名状态::已识别,普通->节点};
    }

    static std::optional<指代名称关系信息> 第三方单指(const std::optional<稳定编码>& 词,
        稳定编码 语言, const 概念_名称关系类& 名称) {
        if (!词) return {};
        const auto 结果=名称.读取词条名称候选保护(*词);
        核名称读取状态(结果.状态);
        if (结果.状态 != 概念名称关系查询状态::已找到 || 结果.候选组.size() != 1) return {};
        const auto* 指代 = std::get_if<指代名称关系信息>(&结果.候选组.front());
        if (!指代 || 指代->语言.节点 != 语言) return {};
        const auto& 定义 = 指代->概念.定义;
        if (定义.规则 != 指代声明规则::作用域第三方
            || 定义.目标范围 != 指代目标范围::单个已登记强类型信息节点
            || !定义.特征约束组.empty()
            || 定义.参数组 != std::vector<指代参数定义>{
                {指代参数角色::目标, 指代参数类型::强类型信息节点},
                {指代参数角色::作用域, 指代参数类型::交互作用域}})
            return {};
        return *指代;
    }

    bool 前文可判_ = true;
    bool 多个前文对象_ = false;
    std::vector<稳定编码> 正式前文候选_;
    std::optional<接收语言主体关系> 首个称名_;
};

bool 同结构(const 基础节点结构& a,const 基础节点结构& b){return a.节点==b.节点&&a.字段组==b.字段组;}
void 并保护(std::vector<基础联合节点快照>& out,const std::vector<基础联合节点快照>& in){
    for(const auto& p:in){const auto it=std::find_if(out.begin(),out.end(),[&](const auto& x){return x.结构.节点.编码==p.结构.节点.编码;});
        if(it==out.end())out.push_back(p);else if(!语言场景转换内部::依据快照相同(*it,p))漂移();}
}
bool 同范围(const 新指定场景范围读取结果& a,const 新指定场景范围读取结果& b){
    return a.根场景节点==b.根场景节点&&a.起始场景节点==b.起始场景节点
        &&a.直接父场景节点==b.直接父场景节点&&a.范围成员存在组==b.范围成员存在组
        &&a.场景成员组.size()==b.场景成员组.size()
        &&std::equal(a.场景成员组.begin(),a.场景成员组.end(),b.场景成员组.begin(),[](const auto& x,const auto& y){
            return x.场景节点==y.场景节点&&x.直接成员存在组==y.直接成员存在组;});
}
bool 同消息(const 新外设消息信息& a,const 新外设消息信息& b){
    return a.消息节点==b.消息节点&&a.场景节点==b.场景节点&&a.窗口节点==b.窗口节点
        &&a.正文材料节点==b.正文材料节点&&a.来源==b.来源&&a.UTF8正文==b.UTF8正文
        &&a.回应消息节点==b.回应消息节点&&a.对应输出消息节点==b.对应输出消息节点;
}
std::uint64_t 标量数(const std::string& s){
    if(!新_语言类::严格UTF8字节串有效(s))throw std::logic_error("received UTF8 fact corrupt");
    return std::count_if(s.begin(),s.end(),[](unsigned char c){return (c&0xC0)!=0x80;});
}
struct 认知依赖 final {
    新_外设世界树类& 外设;新_自然语言世界树类& 语言世界;
    新_语言类& 语言;新_词类& 词;概念_名称关系类& 名称;概念_存在类& 存在概念;
    概念_特征类& 特征概念;概念_二次特征类& 二次概念;新_存在类& 存在;
    新_特征值类& 特征值;新_特征类& 特征;新_场景类& 现实场景;新_需求类& 需求;
    新_世界树类* 本窗世界 = nullptr;
};
void 记录待完善谓项概念(认知依赖& d, const 新语言前置来源信息& 来源,
    const 语言基础统一输入结果& 解释, 接收语言句段解释& 句, std::stop_token stop) {
    using O = 新语言知识含义操作;
    using P = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    using N = 概念名称关系查询状态;
    using S = 待完善存在概念状态;
    if (!句.静态结构) return;
    auto& 结构 = *句.静态结构;

    for (const auto& 角色 : 解释.静态角色缺口组) {
        if (角色.知识节点 != 结构.所用构式 || 角色.操作 != 结构.操作 || !角色.词条) continue;
        const bool 存在归类 = 角色.操作 == O::概念归类 && 角色.参数 == P::归类概念
            && 角色.种类 == K::概念引用 && 角色.类别 == C::存在概念;
        const bool 特征描述 = 角色.操作 == O::特征描述
            && ((角色.参数 == P::特征类型 && 角色.种类 == K::特征类型引用 && 角色.类别 == C::正式特征类型)
                || (角色.参数 == P::特征值 && 角色.种类 == K::概念引用 && 角色.类别 == C::特征概念));
        const bool 子类型 = 角色.操作 == O::特征子类型定义 && 角色.参数 == P::主体
            && 角色.种类 == K::概念引用 && 角色.类别 == C::特征概念;
        const bool 子类型适用对象 = 角色.操作 == O::特征子类型定义 && 角色.参数 == P::适用对象
            && 角色.种类 == K::概念引用 && 角色.类别 == C::存在概念;
        if (!存在归类 && !特征描述 && !子类型 && !子类型适用对象) continue;
        const auto 开始 = 句.起始标量 + 角色.起始标量;
        const auto 结束 = 句.起始标量 + 角色.结束标量;
        const auto 缺口 = std::ranges::find_if(句.缺口组, [&](const auto& 项) {
            return 项.种类 == 新前置语言缺口种类::名称材料不足
                && 项.起始标量 == 开始 && 项.结束标量 == 结束
                && std::ranges::find(项.已取得相关节点, 角色.知识节点) != 项.已取得相关节点.end()
                && std::ranges::find(项.已取得相关节点, *角色.词条) != 项.已取得相关节点.end();
        });
        if (缺口 == 句.缺口组.end()) continue;
        const auto 谓项 = std::ranges::find(结构.角色组, 角色.参数, &接收语言已解释角色::参数);
        if (谓项 == 结构.角色组.end() || 谓项->值 || 谓项->角色编号 != 角色.角色.角色编号
            || 谓项->起始标量 != 开始 || 谓项->结束标量 != 结束) continue;

        检查认知停止(stop);
        const auto 名称 = d.名称.读取词条名称候选保护(*角色.词条);
        switch (名称.状态) {
        case N::已找到: continue;
        case N::未找到: break;
        case N::依赖不存在: case N::依赖已变化: case N::读取漂移: 漂移();
        case N::资源失败: case N::读取未完成: case N::工程未完成: 资源();
        default: throw std::logic_error("pending concept source name lookup inconsistent");
        }
        if (特征描述 || 子类型) {
            using F = 特征概念规则状态;
            const auto 身份 = d.特征概念.建立或取得待完善特征概念(来源.节点, *角色.词条,
                待完善特征概念原文用法{角色.知识节点, 开始, 结束});
            switch (身份.状态) {
            case F::已完成: case F::无变化:
                if (!身份.信息) throw std::logic_error("pending feature concept receipt missing");
                缺口->已取得相关节点.push_back(身份.信息->节点);
                if (子类型) 谓项->值 = 语言图引用值{C::特征概念, 身份.信息->节点, {}, {}};
                break;
            case F::入口拒绝: break;
            case F::前提已变化: 漂移();
            case F::资源失败: case F::读取接口未装配: 资源();
            default: throw std::logic_error("pending feature concept publication inconsistent");
            }
            continue;
        }
        const auto 身份 = d.存在概念.建立或取得待完善存在概念(
            {来源.节点, *角色.词条, 角色.知识节点, 开始, 结束});
        switch (身份.状态) {
        case S::已建立: case S::已复用:
            if (!身份.信息) throw std::logic_error("pending existence concept receipt missing");
            缺口->已取得相关节点.push_back(身份.信息->节点);
            谓项->值 = 语言图引用值{C::存在概念, 身份.信息->节点, {}, {}};
            break;
        case S::入口拒绝: break;
        case S::前提已变化: 漂移();
        case S::资源失败: case S::依赖未就绪: 资源();
        default: throw std::logic_error("pending existence concept publication inconsistent");
        }
    }
}

bool 取得欠缺的可信词头(认知依赖& d, const std::shared_ptr<const 离线词典数据源>& 词典,
    稳定编码 语言, const std::string& 原句, const 语言基础统一输入结果& 解释, std::stop_token stop) {
    if (!词典 || !解释.静态结构 || 解释.静态角色缺口组.empty()) return false;
    using K = 新语言知识角色种类;
    const auto 可取词头 = [](const 语言图静态角色缺口& 缺口) {
        return !缺口.词条 && (缺口.种类 == K::概念引用 || 缺口.种类 == K::特征类型引用);
    };
    if (!std::ranges::any_of(解释.静态角色缺口组, 可取词头)) return false;

    const auto 语言信息 = d.语言.获取语言(语言);
    if (语言信息.状态 == 新语言查询状态::资源失败) 资源();
    if (语言信息.状态 != 新语言查询状态::已找到 || !语言信息.信息) 漂移();
    if (语言信息.信息->登记键 != "zh-CN") return false;
    const auto 批次 = 词典->读取可信批次标识();
    if (!批次 || 批次->empty()) return false;
    const auto 原文 = 语言场景转换内部::解码语言场景原文(原句);
    if (!原文) throw std::logic_error("headword source has invalid UTF8");

    using W = 新词条查询状态;
    using B = 新词条建立状态;
    using S = 新语言分界工程状态;
    bool 应重读 = false;
    std::set<std::string> 已处理词面;
    const 词典查询服务 查询{词典};
    for (const auto& 缺口 : 解释.静态角色缺口组) {
        检查认知停止(stop);
        if (!可取词头(缺口)) continue;
        const auto 词面 = 语言场景转换内部::读取语言场景原文范围(
            *原文, {缺口.起始标量, 缺口.结束标量});
        if (!已处理词面.insert(词面).second) continue;
        const auto 已有 = d.词.按规范化词面查询(语言, 严格UTF8字节精确规范化合同节点, 词面);
        if (已有.状态 == W::资源失败) 资源();
        if (已有.状态 == W::已找到 && 已有.信息) { 应重读 = true; continue; }
        if (已有.状态 != W::未找到) throw std::logic_error("headword vocabulary lookup failed");

        const auto 规范 = 词典->繁简规范化(词面);
        if (!规范 || *规范 != 词面) continue;
        const auto 命中 = 查询.查询词义({"zh", 词面});
        if (命中.状态 == 词典操作状态::未命中 || 命中.状态 == 词典操作状态::未配置) continue;
        if (命中.状态 == 词典操作状态::资源失败) 资源();
        if (命中.状态 == 词典操作状态::读取失败)
            throw 推进中断{阶段::资源延后, "可信词典词头读取失败"};
        if (命中.状态 != 词典操作状态::已完成 || 命中.义项组.empty() || 命中.包标识.empty())
            throw std::logic_error("trusted headword evidence unreadable");

        新可信词头来源定义 依据{语言, 严格UTF8字节精确规范化合同节点, *批次,
            命中.包标识, "zh", 词面, {}};
        for (const auto& 行 : 命中.义项组) {
            if (行.词头语种 != 依据.语种 || 行.词面 != 词面 || 行.记录键.empty())
                throw std::logic_error("trusted headword record differs from exact lookup");
            依据.记录键组.push_back(行.记录键);
        }
        检查认知停止(stop);
        const auto 来源 = d.语言.建立或取得可信词头来源(std::move(依据));
        if (来源.状态 == S::资源失败) 资源();
        if (来源.状态 == S::前提已变化) 漂移();
        if (来源.状态 == S::输入拒绝) continue;
        if (来源.状态 != S::已完成 || !来源.信息) throw std::logic_error("trusted headword source missing");
        const auto 登记 = d.词.建立或取得词条({语言, 严格UTF8字节精确规范化合同节点, 词面, 来源.信息->节点});
        if (登记.状态 == B::资源失败) 资源();
        if (登记.状态 == B::依赖已变化 || 登记.状态 == B::依赖不存在) 漂移();
        if ((登记.状态 != B::已建立 && 登记.状态 != B::已复用) || !登记.词条节点)
            throw std::logic_error("trusted headword admission failed");
        const auto 读回 = d.词.按规范化词面查询(语言, 严格UTF8字节精确规范化合同节点, 词面);
        if (读回.状态 == W::资源失败) 资源();
        if (读回.状态 == W::未找到) 漂移();
        if (读回.状态 != W::已找到 || !读回.信息 || 读回.信息->节点 != *登记.词条节点
            || (登记.状态 == B::已建立 && 读回.信息->创建来源节点 != 来源.信息->节点))
            throw std::logic_error("trusted headword admission readback differs");
        应重读 = true;
    }
    return 应重读;
}

struct 专名现场项 final {
    稳定编码 C;解释原文范围 范围;
    std::optional<存在概念信息> 概念;
    std::optional<新存在身份保护信息> 身份;
    语言图专名绑定状态 状态=语言图专名绑定状态::非实例专名;
    std::vector<基础联合节点快照> 保护;
};
// 仅本次解释使用。每个实际专名查询均记录，包括被筛除的候选。
class 接收专名读取器 final : public 语言图专名绑定读取接口 {
public:
    接收专名读取器(认知依赖& d,稳定编码 root,std::stop_token stop):d_(d),root_(root),stop_(stop){}
    语言图专名绑定结果 读取实例专名(稳定编码 c,const 解释原文范围& range) const override {
        auto r=读(c,range);项目.push_back(r);
        return {r.状态, r.身份 ? std::optional<稳定编码>{r.身份->存在节点} : std::nullopt, std::move(r.保护)};
    }
    专名现场项 读(稳定编码 c,const 解释原文范围& range) const {
        专名现场项 out{c,range};
        检查认知停止(stop_);
        const auto cp=d_.存在概念.读取普通存在概念定义保护(c);
        if(cp.状态==正式概念读取状态::前提已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(cp.状态==正式概念读取状态::依赖未就绪){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(cp.状态==正式概念读取状态::非本提供者概念)return out;
        if(cp.状态!=正式概念读取状态::已读取||!cp.信息||cp.完整保护组.empty())throw std::logic_error("proper name concept read corrupt");
        out.概念=cp.信息;out.保护=cp.完整保护组;
        if(cp.信息->种类!=存在概念种类::专属||!cp.信息->对应存在节点)return out;
        检查认知停止(stop_);
        const auto ep=d_.存在.读取存在身份保护(*cp.信息->对应存在节点);
        if(ep.前提已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(ep.状态==基础结构操作状态::资源失败){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(ep.状态!=基础结构操作状态::已完成||!ep.信息) {out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(ep.信息->专属存在概念节点!=c||ep.信息->存在节点!=*cp.信息->对应存在节点)
            throw std::logic_error("proper name concept and existence identity differ");
        const auto e=std::find_if(ep.预期节点组.begin(),ep.预期节点组.end(),[&](const auto& x){return x.结构.节点.编码==ep.信息->存在节点;});
        if(e==ep.预期节点组.end())throw std::logic_error("proper name existence identity protection missing");
        检查认知停止(stop_);
        const auto back=d_.存在概念.读取专属存在概念身份保护(c,ep.信息->存在节点,*e);
        if(back.状态==专属存在概念身份读取状态::资源失败){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(back.状态==专属存在概念身份读取状态::前提已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(back.状态!=专属存在概念身份读取状态::已完成)throw std::logic_error("proper name identity reverse read failed");
        并保护(out.保护,ep.预期节点组);并保护(out.保护,back.身份保护);out.身份=ep.信息;
        检查认知停止(stop_);
        const auto scope=d_.现实场景.读取指定场景范围保护(root_);
        if(scope.范围.状态==新场景范围成员读取状态::资源失败){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(scope.范围.状态==新场景范围成员读取状态::读取已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(scope.范围.状态!=新场景范围成员读取状态::已完成)throw std::logic_error("proper name reality scope unavailable");
        并保护(out.保护,scope.完整保护);
        out.状态=std::find(scope.范围.范围成员存在组.begin(),scope.范围.范围成员存在组.end(),ep.信息->存在节点)
            ==scope.范围.范围成员存在组.end() ? 语言图专名绑定状态::不在范围 : 语言图专名绑定状态::已绑定;
        检查认知停止(stop_);
        return out;
    }
    mutable std::vector<专名现场项> 项目;
private:认知依赖& d_;稳定编码 root_;std::stop_token stop_;
};
using 入站角色=新语言知识参数角色;
using 入站语段组=std::map<入站角色,std::string_view>;

std::string_view 去输入间隔(std::string_view 内容) {
    const auto 首=内容.find_first_not_of(" \t");
    if(首==std::string_view::npos) return {};
    return 内容.substr(首,内容.find_last_not_of(" \t")-首+1);
}

// 固定词界和槽位顺序来自正式模式。只有覆盖完整单句的唯一分配才能进入取材。
std::vector<入站语段组> 匹配需求表达模式(std::string_view 原文,
    const 新语言表达模式定义& 模式,const 新语言结构概念定义& 结构,std::stop_token 停止) {
    using K=新语言表达组成种类;
    const auto& 项组=模式.组成项组;
    std::map<std::string,入站角色> 角色组;
    for(const auto& 映射:模式.映射组) {
        const auto 角色=std::ranges::find(结构.含义角色组,映射.含义角色局部编号,&新语言结构含义角色::局部编号);
        if(角色==结构.含义角色组.end()) throw std::logic_error("inbound pattern role mapping missing");
        角色组.emplace(映射.槽位字母,角色->参数角色);
    }
    std::vector<入站语段组> 匹配组;
    入站语段组 当前;
    const auto 走=[&](const auto& self,std::size_t i,std::string_view 余下)->void {
        检查认知停止(停止);
        if(匹配组.size()>1) return;
        if(i==项组.size()) {
            if(去输入间隔(余下).empty()) 匹配组.push_back(当前);
            return;
        }
        const auto& 项=项组[i];
        if(项.种类==K::固定词面) {
            const auto 首=余下.find_first_not_of(" \t");
            if(首!=std::string_view::npos && 余下.substr(首).starts_with(项.词面))
                self(self,i+1,余下.substr(首+项.词面.size()));
            return;
        }
        const auto 角色=角色组.at(项.槽位字母);
        const auto 槽=std::ranges::find(模式.槽位表,项.槽位字母,&新语言表达模式槽位::字母);
        const auto 尝试=[&](std::size_t 边界) {
            const auto 材料=去输入间隔(余下.substr(0,边界));
            if(材料.empty() && !槽->可选) return;
            if(!当前.emplace(角色,材料).second) return;
            self(self,i+1,余下.substr(边界));
            当前.erase(角色);
        };
        if(i+1==项组.size()) 尝试(余下.size());
        else if(项组[i+1].种类==K::固定词面) {
            const auto& 固定=项组[i+1].词面;
            for(auto n=余下.find(固定);n!=std::string_view::npos && 匹配组.size()<2;n=余下.find(固定,n+固定.size()))
                尝试(n);
        }
    };
    走(走,0,原文);
    return 匹配组;
}

std::optional<稳定编码> 读入站词(认知依赖& d,稳定编码 语言,std::string_view 词面) {
    if(词面.empty()) return {};
    const auto 词=d.词.按规范化词面查询(语言,严格UTF8字节精确规范化合同节点,std::string(词面));
    using S=新词条查询状态;
    if(词.状态==S::资源失败) 资源();
    if(词.状态==S::已找到 && 词.信息) return 词.信息->节点;
    if(词.状态!=S::未找到) throw std::logic_error("inbound word lookup incomplete");
    return {};
}

概念名称候选保护结果 读入站名称(认知依赖& d,稳定编码 语言,std::string_view 词面) {
    const auto 词=读入站词(d,语言,词面);
    using S=概念名称关系查询状态;
    if(!词) return {S::未找到};
    auto 名称=d.名称.读取词条名称候选保护(*词);
    if(名称.状态==S::资源失败 || 名称.状态==S::读取未完成 || 名称.状态==S::工程未完成) 资源();
    if(名称.状态==S::依赖已变化 || 名称.状态==S::读取漂移) 漂移();
    if(名称.状态!=S::未找到 && 名称.状态!=S::已找到)
        throw std::logic_error("inbound name material unavailable");
    return 名称;
}

struct 已读认知模式 final {
    新认知表述语义 语义;
    稳定编码 模式;
    std::string 前段, 后段, 引文左界, 引文右界;
    std::vector<基础联合节点快照> 保护;
};

std::vector<已读认知模式> 读取正式认知模式(认知依赖& d, 稳定编码 语言, std::stop_token 停止) {
    using K = 新语言知识状态;
    using W = 新语言表达组成种类;
    const auto 核知识 = [](K 状态) {
        if (状态 == K::工程未完成 || 状态 == K::额度不足) 资源();
        if (状态 == K::读取漂移) 漂移();
        if (状态 != K::已完成) throw std::logic_error("cognition language knowledge read failed");
    };
    const auto 模式组 = d.语言.枚举全部表达模式(语言, d.词);
    if (模式组.状态 == K::未找到) return {};
    核知识(模式组.状态);
    std::vector<已读认知模式> 结果;
    for (const auto& 模式 : 模式组.信息组) {
        检查认知停止(停止);
        const auto 结构 = d.语言.获取结构概念(模式.结构概念节点);
        核知识(结构.状态);
        if (!结构.信息) throw std::logic_error("registered cognition structure missing");
        const auto& 定义 = 结构.信息->定义;
        const auto 语义 = 读取认知构式语义(定义.操作);
        if (!语义 || 模式.定义.实现知识节点 || !模式.定义.适用语法编号组.empty()
            || !模式.定义.修饰槽标识组.empty()) continue;
        const auto 内容角色 = std::ranges::find(定义.含义角色组, 入站角色::目标内容,
            &新语言结构含义角色::参数角色);
        if (内容角色 == 定义.含义角色组.end()) throw std::logic_error("cognition content role missing");
        // 当前原文引用构式的持有者由正式话语作用域提供。精确的内容槽由角色映射决定。
        const auto& 映射组 = 模式.定义.映射组;
        const auto 映射 = std::ranges::find(映射组, 内容角色->局部编号, &新语言槽位含义映射::含义角色局部编号);
        if (映射 == 映射组.end()) continue;
        已读认知模式 读{*语义, 模式.节点};
        bool 已过内容 = false, 有效模式 = true;
        std::vector<基础联合节点快照> 角色保护;
        for (const auto& 项 : 模式.定义.组成项组) {
            if (项.种类 == W::模式槽位) {
                if (已过内容 || 项.槽位字母 != 映射->槽位字母) {
                    有效模式 = false;
                    break;
                }
                已过内容 = true;
                continue;
            }
            if (!已过内容) 读.引文左界 = 项.词面;
            else if (读.引文右界.empty()) 读.引文右界 = 项.词面;
            (已过内容 ? 读.后段 : 读.前段).append(项.词面);
            auto 名称 = 读入站名称(d, 语言, 项.词面);
            if (名称.候选组.size() != 1) continue;
            const auto* 指代 = std::get_if<指代名称关系信息>(&名称.候选组.front());
            if (!指代 || 指代->概念.定义.规则 != 指代声明规则::作用域说话者) continue;
            if (!角色保护.empty()) {
                有效模式 = false;
                break;
            }
            角色保护 = std::move(名称.完整保护);
        }
        // 这一通用组合消费两侧明确界定的原文内容。不同的嵌入内容形状需有自己的正式取材能力。
        if (!有效模式 || !已过内容 || 角色保护.empty() || 读.引文左界.empty()
            || 读.引文右界.empty() || 读.引文左界 == 读.引文右界) continue;
        const auto 读取结构 = 全局基础数据集.查询节点组完整结构({模式.节点, 模式.结构概念节点});
        if (读取结构.状态 == 基础结构操作状态::资源失败) 资源();
        if (读取结构.状态 != 基础结构操作状态::已完成 || 读取结构.节点组.size() != 2) 漂移();
        for (const auto& 项 : 读取结构.节点组) {
            if (!项.快照) 漂移();
            角色保护.push_back(*项.快照);
        }
        const auto 模式复读 = d.语言.获取表达模式(模式.节点, d.词);
        核知识(模式复读.状态);
        if (!模式复读.信息 || 模式复读.信息->定义 != 模式.定义
            || 模式复读.信息->结构概念节点 != 模式.结构概念节点) 漂移();
        const auto 结构复读 = d.语言.获取结构概念(模式.结构概念节点);
        核知识(结构复读.状态);
        if (!结构复读.信息 || 结构复读.信息->定义 != 定义) 漂移();
        读.保护 = std::move(角色保护);
        结果.push_back(std::move(读));
    }
    return 结果;
}

struct 认知文面匹配 final {
    const 已读认知模式* 定义;
    std::string_view 引文;
};

std::optional<认知文面匹配> 解析正式认知文面(
    std::string_view 正文, const std::vector<已读认知模式>& 模式组) {
    std::optional<认知文面匹配> 成果;
    for (const auto& 模式 : 模式组) {
        if (!正文.starts_with(模式.前段) || 正文.size() <= 模式.前段.size()
            || 正文.size() - 模式.前段.size() <= 模式.后段.size()
            || !正文.ends_with(模式.后段)) continue;
        const auto 引文 = 正文.substr(模式.前段.size(),
            正文.size() - 模式.前段.size() - 模式.后段.size());
        std::size_t 深度 = 0, 位置 = 0;
        bool 闭合 = true;
        while (位置 < 引文.size()) {
            const auto 开始 = 引文.find(模式.引文左界, 位置);
            const auto 结束 = 引文.find(模式.引文右界, 位置);
            if (开始 == std::string_view::npos && 结束 == std::string_view::npos) break;
            if (开始 < 结束) {
                ++深度;
                位置 = 开始 + 模式.引文左界.size();
            } else {
                if (深度 == 0) { 闭合 = false; break; }
                --深度;
                位置 = 结束 + 模式.引文右界.size();
            }
        }
        if (!闭合 || 深度 != 0) continue;
        if (成果) throw 推进中断{阶段::对象未决,"认知表述存在多个正式构式匹配"};
        成果 = 认知文面匹配{&模式, 引文};
    }
    return 成果;
}

std::optional<新认知表述语义> 读取陈述认知语义(const 新语言含义网& 网) {
    const auto 查项 = [&](auto 编号) -> const 新内容算子* {
        const auto 项 = std::ranges::find(网.内容项组, 编号, &新含义内容项::编号);
        return 项 == 网.内容项组.end() ? nullptr : std::get_if<新内容算子>(&项->内容);
    };
    if (网.顶层项组.size() != 1 || 网.顶层项组.front().表达用途 != 新表达用途::陈述) return {};
    auto* 算子 = 查项(网.顶层项组.front().内容引用);
    const bool 否定 = 算子 && 算子->种类 == 新内容算子种类::否定;
    if (否定 && 算子->内容引用组.size() == 1) 算子 = 查项(算子->内容引用组.front());
    if (!算子 || 算子->种类 != 新内容算子种类::态度
        || (算子->态度种类 != 新态度种类::理解 && 算子->态度种类 != 新态度种类::知道)) return {};
    return 新认知表述语义{*算子->态度种类, 否定};
}

std::optional<新接收统一含义结果> 采用接收认知表述(
    认知依赖& d, const 接收需求认知会话语境& 会话, const 新语言前置来源信息& 来源,
    std::stop_token 停止) {
    using S = 新语言分界工程状态;
    using U = 新语言含义采用状态;
    using R = 新接收指代调用状态;
    const auto 模式组 = 读取正式认知模式(d, 会话.语言, 停止);
    const auto 解释 = 解析正式认知文面(来源.固定UTF8原文, 模式组);
    if (!解释) return {};
    const auto& 原根 = 来源.来源;
    const auto 角色 = d.语言.读取正式消息角色(原根.接收消息节点, 新外设消息方向::接收);
    if (角色.状态 == R::资源失败) 资源();
    if (角色.状态 == R::前提已变化) 漂移();
    if (角色.状态 == R::结构不一致) throw std::logic_error("cognition original message evidence invalid");
    if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实
        || !角色.信息->说话者 || 角色.信息->受话者 != 会话.已绑定自我
        || 角色.信息->说话者 == 角色.信息->受话者
        || 角色.信息->消息.来源.公开宿主会话 != 会话.公开宿主会话)
        throw 推进中断{阶段::语言解释待完善,"认知表述等待原消息双方正式角色"};
    const auto 标量数 = [](std::string_view s) {
        return static_cast<std::uint64_t>(std::ranges::count_if(s,
            [](unsigned char b) { return (b & 0xc0u) != 0x80u; }));
    };
    auto 引文定位 = 原根;
    引文定位.原文起点 = 标量数(解释->定义->前段);
    引文定位.原文终点 = 引文定位.原文起点 + 标量数(解释->引文);
    检查认知停止(停止);
    const auto 范围 = d.语言世界.建立或取得接收原文范围(d.语言, 引文定位, 来源.节点, 会话.语言);
    if (范围.状态 == S::资源失败) 资源();
    if (范围.状态 == S::前提已变化) 漂移();
    if (范围.状态 != S::已完成 || !范围.信息)
        throw 推进中断{阶段::语言解释待完善,"认知表述的引文范围尚未取得"};
    const auto 场景 = 范围.信息->定位.所属语言场景;
    const 新原始语言材料引用 引文{范围.信息->节点};
    const auto 原文 = d.语言.读取认知原始语言材料(引文, 场景, d.语言世界, d.外设, d.特征值);
    if (原文.状态 == S::资源失败) 资源();
    if (原文.状态 == S::前提已变化) 漂移();
    if (原文.状态 != S::已完成 || !原文.信息 || 原文.信息->范围UTF8原文 != 解释->引文)
        throw 推进中断{阶段::语言解释待完善,"认知表述的正式引文尚未对齐"};
    if (!std::in_range<std::int64_t>(引文定位.原文终点)) 资源();

    const auto H = *角色.信息->说话者;
    const auto& 语义 = 解释->定义->语义;
    新语言含义网 网;
    网.所属语言场景 = 场景;
    网.内容项组.push_back({0, 引文, {{static_cast<std::int64_t>(引文定位.原文起点),
        static_cast<std::int64_t>(引文定位.原文终点 - 引文定位.原文起点)}}});
    新内容算子 态度{新内容算子种类::态度};
    态度.态度种类 = 语义.态度;
    态度.角色组.push_back({"持有者", 新绑定指称{新指称类别::存在,H}});
    态度.内容引用组.push_back(0);
    网.内容项组.push_back({1,std::move(态度),{}, {解释->定义->模式}});
    if (语义.否定) {
        新内容算子 否定{新内容算子种类::否定};
        否定.内容引用组.push_back(1);
        网.内容项组.push_back({2,std::move(否定)});
    }
    网.顶层项组.push_back({{},新表达用途::陈述,语义.否定 ? 2 : 1});
    核验含义网结构(网);
    检查认知停止(停止);
    auto 采用 = d.语言.建立或取得接收认知主张(
        {{},会话.语言,来源.固定文本材料,H,*角色.信息->受话者,原根,std::move(网)},
        解释->定义->保护,d.语言世界);
    if (采用.状态 == U::资源失败) 资源();
    if (采用.状态 == U::前提已变化) 漂移();
    if ((采用.状态 != U::已采用 && 采用.状态 != U::精确重复) || !采用.信息)
        throw 推进中断{阶段::对象未决,"同源认知主张未正式发表"};
    return 采用;
}

struct 接收入站需求 final {
    新接收统一含义 含义;
    std::vector<基础联合节点快照> 保护;
};

接收入站需求 解释首批入站需求(认知依赖& d,const 接收需求认知会话语境& 会话,
    const 新语言前置来源信息& 来源,std::stop_token 停止) {
    const auto 模式组=d.语言.枚举全部表达模式(会话.语言,d.词);
    using K=新语言知识状态;
    if(模式组.状态==K::工程未完成) 资源();
    if(模式组.状态==K::读取漂移) 漂移();
    if(模式组.状态!=K::已完成) throw std::logic_error("inbound language knowledge read failed");
    入站语段组 语段;
    std::optional<稳定编码> 模式节点,结构节点;
    for(const auto& 模式:模式组.信息组) {
        if(模式.定义.实现知识节点) continue;
        const auto 结构=d.语言.获取结构概念(模式.结构概念节点);
        if(结构.状态==K::工程未完成) 资源();
        if(结构.状态==K::读取漂移) 漂移();
        if(结构.状态!=K::已完成 || !结构.信息) throw std::logic_error("inbound mode concept read failed");
        const auto& 定义=结构.信息->定义;
        if(定义.细目!=新语言结构目的细目::陈述 || 定义.操作!=新语言知识含义操作::需求描述
            || 定义.含义角色组.size()!=4) continue;
        auto 匹配=匹配需求表达模式(来源.固定UTF8原文,模式.定义,定义,停止);
        if(匹配.empty()) continue;
        if(模式节点 || 匹配.size()!=1) throw 推进中断{阶段::对象未决,"正式语言模式存在多个匹配"};
        auto& 候选=匹配.front();
        if(!候选.contains(入站角色::主体) || !候选.contains(入站角色::目标存在)
            || !候选.contains(入站角色::特征类型) || !候选.contains(入站角色::特征值)) continue;
        模式节点=模式.节点;
        结构节点=模式.结构概念节点;
        语段=std::move(候选);
    }
    if(!模式节点) throw 推进中断{阶段::非支持输入,"完整原文未匹配首批正式需求模式"};
    const auto 角色=d.语言.读取正式消息角色(来源.来源.接收消息节点,新外设消息方向::接收);
    using R=新接收指代调用状态;
    if(角色.状态==R::资源失败) 资源();
    if(角色.状态==R::前提已变化) 漂移();
    if(角色.状态==R::结构不一致) throw std::logic_error("inbound message role evidence inconsistent");
    if(角色.状态!=R::已完成 || !角色.信息 || !角色.信息->事实
        || !角色.信息->说话者 || !角色.信息->受话者)
        throw 推进中断{阶段::语言解释待完善,"等待原消息的正式说话者及受话者"};
    if(角色.信息->消息.来源.公开宿主会话!=会话.公开宿主会话
        || 角色.信息->受话者!=会话.已绑定自我 || 角色.信息->受话者==角色.信息->说话者)
        throw 推进中断{阶段::非本次人类需求,"原消息角色不属于本次会话"};

    std::vector<基础联合节点快照> 保护;
    const auto 主体=读入站名称(d,会话.语言,语段.at(入站角色::主体));
    const auto 说话者指代=std::ranges::count_if(主体.候选组,[](const auto& 项){
        const auto* 指代=std::get_if<指代名称关系信息>(&项);
        return 指代 && 指代->概念.定义.规则==指代声明规则::作用域说话者;
    });
    if(说话者指代!=1 || 主体.候选组.size()!=1)
        throw 推进中断{阶段::对象未决,"需求持有者没有唯一同作用域说话者指代"};
    并保护(保护,主体.完整保护);
    const auto 目标=读入站名称(d,会话.语言,语段.at(入站角色::目标存在));
    并保护(保护,目标.完整保护);
    std::set<稳定编码> 正式目标组;
    接收专名读取器 专名(d,会话.现实根,停止);
    for(const auto& 项:目标.候选组) {
        const auto* 名称=std::get_if<概念名称关系信息>(&项);
        if(!名称) continue;
        const auto 名称段=语段.at(入站角色::目标存在);
        const auto 起点=标量数(std::string(来源.固定UTF8原文.data(),名称段.data()-来源.固定UTF8原文.data()));
        const auto 名称读=专名.读(名称->概念节点,{起点,起点+标量数(std::string(名称段))});
        if(名称读.状态==语言图专名绑定状态::资源失败) 资源();
        if(名称读.状态==语言图专名绑定状态::前提已变化) 漂移();
        并保护(保护,名称读.保护);
        if(名称读.状态==语言图专名绑定状态::已绑定 && 名称读.身份)
            正式目标组.insert(名称读.身份->存在节点);
    }
    const auto E=正式目标组.size()==1 ? std::optional{*正式目标组.begin()} : std::nullopt;
    const auto 类型名=读入站名称(d,会话.语言,语段.at(入站角色::特征类型));
    并保护(保护,类型名.完整保护);
    std::optional<稳定编码> C,类型单位;
    bool 类型歧义=false;
    for(const auto& 项:类型名.候选组) {
        const auto* 名称=std::get_if<概念名称关系信息>(&项);
        if(!名称) continue;
        const auto 类型=d.特征.读取正式特征类型保护(名称->概念节点);
        if(类型.状态==特征概念规则状态::资源失败) 资源();
        if(类型.状态==特征概念规则状态::前提已变化) 漂移();
        if(!类型.信息 || 类型.信息->完整域.材料类型!=特征概念材料物理类型::I64标量
            || !类型.信息->完整域.单位 || 类型.保护.empty()) continue;
        if(C && *C!=名称->概念节点) 类型歧义=true;
        C=名称->概念节点;
        类型单位=类型.信息->完整域.单位;
        并保护(保护,类型.保护);
    }
    if(类型歧义) { C.reset(); 类型单位.reset(); }
    const auto 值材料=语段.at(入站角色::特征值);
    std::optional<新类型化表达值> 绑定值;
    if(C && !值材料.empty()) {
        std::int64_t 值=0;
        const auto 读取=std::from_chars(值材料.data(),值材料.data()+值材料.size(),值);
        if(读取.ec!=std::errc{}) throw 推进中断{阶段::非支持输入,"目标不是首批支持的 I64 准确值"};
        const auto 单位词=读入站词(d,会话.语言,去输入间隔(std::string_view(读取.ptr,值材料.data()+值材料.size())));
        if(!单位词) throw 推进中断{阶段::对象未决,"目标准确值缺少已登记单位词条"};
        const auto 单位=d.语言.按词条读取计量单位(会话.语言,*单位词);
        if(单位.状态==K::工程未完成) 资源();
        if(单位.状态==K::读取漂移) 漂移();
        if(单位.状态!=K::已完成 || 单位.匹配节点!=类型单位)
            throw 推进中断{阶段::非支持输入,"目标单位不符合正式类型定义"};
        绑定值=新类型化表达值{*C,*单位.匹配节点,值};
    }
    const auto 正式关系=关系概念类{}.读取首批特征取值身份();
    if(正式关系.状态==统一关系状态::资源失败) 资源();
    if(正式关系.状态==统一关系状态::前提已变化) 漂移();
    if(!正式关系.身份) throw std::logic_error("inbound value relation unavailable");
    const auto 场景=d.语言世界.建立或取得接收来源场景(来源.来源.接收消息节点);
    if(场景.状态==新来源子场景状态::资源失败) 资源();
    if(场景.状态==新来源子场景状态::前提已变化) 漂移();
    if(!场景.信息) throw std::logic_error("inbound source language scene unavailable");
    const auto 知识读=全局基础数据集.查询节点组完整结构({*模式节点,*结构节点});
    if(知识读.状态==基础结构操作状态::资源失败) 资源();
    if(知识读.状态!=基础结构操作状态::已完成 || 知识读.节点组.size()!=2) 漂移();
    for(const auto& 项:知识读.节点组) {
        if(!项.快照) 漂移();
        并保护(保护,{*项.快照});
    }
    const auto H=*角色.信息->说话者;
    新语言含义网 网;
    网.所属语言场景=场景.信息->场景节点;
    网.顶层项组.push_back({{},新表达用途::陈述,0});
    新内容算子 态度;
    态度.种类=新内容算子种类::态度;
    态度.态度种类=新态度种类::需要;
    态度.角色组.push_back({"持有者",新绑定指称{新指称类别::存在,H,{}}});
    态度.内容引用组.push_back(1);
    const auto 全长=static_cast<std::int64_t>(来源.来源.原文终点);
    网.内容项组.push_back({0,态度,{{0,全长}},{*模式节点},{}});
    const auto 指称=[&](std::optional<稳定编码> 节点,新指称类别 类别,入站角色 角色)->新表达指称 {
        if(节点) return 新绑定指称{类别,*节点,{}};
        return 新名称描述指称{std::string(语段.at(角色)),{}};
    };
    新特征值谓项 谓项{指称(C,新指称类别::特征类型,入站角色::特征类型),
        绑定值 ? 新表达特征值{*绑定值} : 新表达特征值{新表达指称{新明确未知{}}},{}};
    if(E && C) 谓项.统一关系=新特征值谓项::关系签名{*正式关系.身份,绑定值 ? 绑定值->单位 : 稳定编码{}};
    网.内容项组.push_back({1,新静态含义单元{指称(E,新指称类别::存在,入站角色::目标存在),谓项,{},{}},
        {{0,全长}},{*模式节点},{}});
    return {{{},会话.语言,来源.固定文本材料,H,*角色.信息->受话者,来源.来源,std::move(网)},std::move(保护)};
}


bool 是身份专名语段(std::string_view 语段) {
    constexpr std::string_view 分界组[]{"。","，","、","；","：","！","？",".",",",";","!","?","\r","\n"};
    constexpr std::string_view 问句词尾[]{"吗","么","呢","吧","嘛"};
    return !语段.empty() && std::ranges::none_of(分界组,[&](auto 字){ return 语段.find(字)!=std::string_view::npos; })
        && std::ranges::none_of(问句词尾,[&](auto 字){ return 语段.ends_with(字); });
}

void 并入身份节点保护(std::vector<基础联合节点快照>& 保护, std::vector<稳定编码> 节点组) {
    std::sort(节点组.begin(),节点组.end());
    节点组.erase(std::unique(节点组.begin(),节点组.end()),节点组.end());
    const auto 批=全局基础数据集.查询节点组完整结构(节点组);
    using S=基础结构操作状态;
    if(批.状态==S::资源失败) 资源();
    if(批.状态==S::节点不存在) 漂移();
    if(批.状态!=S::已完成 || 批.节点组.size()!=节点组.size())
        throw std::logic_error("identity evidence batch unavailable");
    for(const auto& 项:批.节点组) {
        if(!项.快照) 漂移();
        并保护(保护,{*项.快照});
    }
}

std::optional<接收入站需求> 解释首批接收身份(认知依赖& d,const 接收需求认知会话语境& 会话,
    const 新语言前置来源信息& 来源,std::stop_token 停止) {
    if(!可读取无上下文外层共指(来源.固定UTF8原文)) return {};
    using K=新语言知识状态;
    const auto 核知识=[](K 状态) {
        if(状态==K::工程未完成) 资源();
        if(状态==K::读取漂移) 漂移();
        if(状态!=K::已完成) throw std::logic_error("identity language knowledge read failed");
    };
    const auto 模式组=d.语言.枚举全部表达模式(会话.语言,d.词);
    核知识(模式组.状态);
    const 新语言表达模式信息* 选定模式=nullptr;
    std::optional<新语言结构概念定义> 选定结构;
    入站语段组 语段;
    for(const auto& 模式:模式组.信息组) {
        if(模式.定义.实现知识节点) continue;
        const auto 结构=d.语言.获取结构概念(模式.结构概念节点);
        核知识(结构.状态);
        if(!结构.信息) throw std::logic_error("identity language concept missing");
        const auto& 定义=结构.信息->定义;
        if(定义.种类!=新语言结构信息种类::同一指认 || 定义.细目!=新语言结构目的细目::陈述
            || 定义.操作!=新语言知识含义操作::身份自述) continue;
        for(auto& 匹配:匹配需求表达模式(来源.固定UTF8原文,模式.定义,定义,停止)) {
            if(!匹配.contains(入站角色::主体) || !匹配.contains(入站角色::目标存在)
                || !是身份专名语段(匹配.at(入站角色::目标存在))) continue;
            if(选定模式) throw 推进中断{阶段::对象未决,"正式身份模式存在多个匹配"};
            选定模式=&模式;
            选定结构=定义;
            语段=std::move(匹配);
        }
    }
    if(!选定模式) return {};
    const auto 主体=读入站名称(d,会话.语言,语段.at(入站角色::主体));
    if(主体.候选组.size()!=1) return {};
    const auto* 指代=std::get_if<指代名称关系信息>(&主体.候选组.front());
    if(!指代 || 指代->概念.定义.规则!=指代声明规则::作用域说话者) return {};

    const auto M=来源.来源.接收消息节点;
    const auto 角色=d.语言.读取正式消息角色(M,新外设消息方向::接收);
    using R=新接收指代调用状态;
    if(角色.状态==R::资源失败) 资源();
    if(角色.状态==R::前提已变化) 漂移();
    if(角色.状态==R::结构不一致) throw std::logic_error("identity message role evidence inconsistent");
    if(角色.状态!=R::已完成 || !角色.信息 || !角色.信息->事实 || !角色.信息->内部交互场景
        || !角色.信息->说话者 || !角色.信息->受话者)
        throw 推进中断{阶段::语言解释待完善,"等待原消息的正式说话者及受话者"};
    if(角色.信息->消息.来源.公开宿主会话!=会话.公开宿主会话
        || 角色.信息->受话者!=会话.已绑定自我 || 角色.信息->受话者==角色.信息->说话者)
        throw 推进中断{阶段::非本次人类需求,"原消息角色不属于本次会话"};

    const auto 取范围=[&](入站角色 参数) {
        const auto 文本=语段.at(参数);
        const auto 偏移=static_cast<std::size_t>(文本.data()-来源.固定UTF8原文.data());
        const auto 起点=偏移==0 ? 0 : 标量数(来源.固定UTF8原文.substr(0,偏移));
        const auto 长度=标量数(std::string(文本));
        return 新含义原文范围{static_cast<std::int64_t>(起点),static_cast<std::int64_t>(长度)};
    };
    const auto 主语范围=取范围(入站角色::主体);
    const auto 专名范围=取范围(入站角色::目标存在);
    using S=新来源子场景状态;
    const auto 场景=d.语言世界.建立或取得接收来源场景(M);
    if(场景.状态==S::资源失败) 资源();
    if(场景.状态==S::前提已变化) 漂移();
    if(!场景.信息) throw std::logic_error("identity source scene missing");
    const auto 建取局部端=[&](const 新含义原文范围& 范围) {
        检查认知停止(停止);
        const auto 局部=d.语言世界.建立或取得接收局部对象(来源,
            static_cast<std::uint64_t>(范围.起始),static_cast<std::uint64_t>(范围.起始+范围.长度),选定模式->节点);
        if(局部.状态==S::资源失败) 资源();
        if(局部.状态==S::前提已变化) 漂移();
        if(!局部.信息 || 局部.信息->场景!=场景.信息->场景节点)
            throw 推进中断{阶段::对象未决,"正式身份材料缺少本次语言局部端"};
        return 局部.信息->存在;
    };
    const auto 主语=建取局部端(主语范围);
    const auto 专名=建取局部端(专名范围);
    if(主语==专名) throw std::logic_error("identity meanings share distinct role endpoint");

    auto 保护=主体.完整保护;
    auto 节点组=选定模式->固定词条节点组;
    for(const auto 节点:{选定模式->节点,选定模式->结构概念节点,来源.节点,
            场景.信息->场景节点,主语,专名,*角色.信息->事实})
        节点组.push_back(节点);
    并入身份节点保护(保护,std::move(节点组));
    const auto 模式复读=d.语言.获取表达模式(选定模式->节点,d.词);
    const auto 结构复读=d.语言.获取结构概念(选定模式->结构概念节点);
    核知识(模式复读.状态);
    核知识(结构复读.状态);
    if(!模式复读.信息 || !结构复读.信息 || 模式复读.信息->结构概念节点!=选定模式->结构概念节点
        || 模式复读.信息->定义!=选定模式->定义 || 模式复读.信息->固定词条节点组!=选定模式->固定词条节点组
        || 结构复读.信息->定义!=*选定结构) 漂移();

    新语言含义网 网;
    网.所属语言场景=场景.信息->场景节点;
    网.顶层项组.push_back({{},新表达用途::陈述,0});
    新静态含义单元 指认{新绑定指称{新指称类别::存在,主语,{}},
        新同一指认谓项{新绑定指称{新指称类别::存在,专名,{}}},{},{}};
    网.内容项组.push_back({0,std::move(指认),{主语范围,专名范围},{选定模式->节点},{}});
    return 接收入站需求{{{},会话.语言,来源.固定文本材料,*角色.信息->说话者,*角色.信息->受话者,
        来源.来源,std::move(网)},std::move(保护)};
}


struct 接收身份语言读据 final {
    稳定编码 定义, 语言节点, 原文材料, 来源场景, 主语, 专名, 说话者, 受话者;
    std::uint64_t 专名起点, 专名终点;
    std::vector<基础联合节点快照> 保护;
};

新语言分界调用结果<接收身份语言读据> 读取接收身份语言读据(
    const 认知依赖& d,const 新接收认知来源键& 键) {
    using A=新语言含义采用状态;
    using L=新语言分界工程状态;
    using S=新来源子场景状态;
    auto 读=d.语言.读取接收身份含义(键);
    if(读.状态==A::未找到) return {L::未找到};
    if(读.状态==A::资源失败) return {L::资源失败};
    if(读.状态==A::前提已变化) return {L::前提已变化};
    if((读.状态!=A::已采用 && 读.状态!=A::精确重复) || !读.信息) return {L::输入拒绝};
    const auto& 采用=*读.信息;
    const auto& 网=采用.网;
    if(采用.来源!=键 || 网.身份!=采用.节点 || !网.所属语言场景
        || 网.顶层项组.size()!=1 || 网.顶层项组.front().表达用途!=新表达用途::陈述
        || 网.内容项组.size()!=1) return {L::输入拒绝};
    const auto& 内容=网.内容项组.front();
    const auto* 静态=std::get_if<新静态含义单元>(&内容.内容);
    if(!静态 || 静态->时间 || 静态->范围 || 网.顶层项组.front().内容引用!=内容.编号
        || 内容.原文范围组.size()!=2 || 内容.所用知识组.size()!=1)
        return {L::输入拒绝};
    const auto* 同一=std::get_if<新同一指认谓项>(&静态->谓项);
    const auto* 主语=std::get_if<新绑定指称>(&静态->主体);
    const auto* 专名=同一 ? std::get_if<新绑定指称>(&同一->另一指称) : nullptr;
    if(!主语 || !专名 || 主语->节点==专名->节点
        || 主语->类别!=新指称类别::存在 || 专名->类别!=新指称类别::存在)
        return {L::输入拒绝};
    const auto& 主语范围=内容.原文范围组.front();
    const auto& 专名范围=内容.原文范围组.back();
    const auto 末=[](const 新含义原文范围& x) {
        return static_cast<std::uint64_t>(x.起始)+static_cast<std::uint64_t>(x.长度);
    };
    if(主语范围.起始<0 || 主语范围.长度<=0 || 专名范围.起始<0 || 专名范围.长度<=0
        || 末(主语范围)>static_cast<std::uint64_t>(专名范围.起始) || 末(专名范围)>键.原文终点)
        return {L::输入拒绝};

    const auto 前置=d.语言.读取前置来源(键,d.外设);
    if(前置.状态==L::资源失败) return {L::资源失败};
    if(前置.状态!=L::已完成 || !前置.信息 || 前置.信息->固定文本材料!=采用.原文材料)
        return {L::前提已变化};
    const auto 对象=d.语言世界.读取接收局部对象组(键.接收消息节点);
    if(对象.状态==S::资源失败) return {L::资源失败};
    if(对象.状态!=S::已存在) return {L::前提已变化};
    const auto 模式=内容.所用知识组.front();
    const auto 同局部端=[&](稳定编码 E,const 新含义原文范围& 范围) {
        return std::ranges::count_if(对象.对象组,[&](const auto& 项){
            return 项.场景==*网.所属语言场景 && 项.存在==E && 项.声明.前置来源==前置.信息->节点
                && 项.声明.构式==模式 && 项.声明.起始标量==static_cast<std::uint64_t>(范围.起始)
                && 项.声明.结束标量==末(范围);
        })==1;
    };
    if(!同局部端(主语->节点,主语范围) || !同局部端(专名->节点,专名范围))
        return {L::输入拒绝};

    并入身份节点保护(读.完整保护,{采用.节点,前置.信息->节点,*网.所属语言场景,模式,主语->节点,专名->节点});
    return {L::已完成,接收身份语言读据{采用.节点,采用.语言,采用.原文材料,*网.所属语言场景,
        主语->节点,专名->节点,采用.说话者,采用.受话者,static_cast<std::uint64_t>(专名范围.起始),末(专名范围),std::move(读.完整保护)}};
}

新部分服务要求目标 取入站需求目标(认知依赖& d,const 新语言需求目标投影& P) {
    using C=特征概念规则状态;
    新部分服务要求目标 目标{P.目标存在,P.目标特征类型};
    if(!P.准确整数) return 目标;
    目标.目标形式=新需求目标形式::值;
    const auto& 文本=*P.准确整数;
    std::int64_t 整数=0;
    const auto 转换=std::from_chars(文本.data(),文本.data()+文本.size(),整数);
    if(转换.ec!=std::errc{} || 转换.ptr!=文本.data()+文本.size() || !P.单位)
        throw std::logic_error("adopted inbound value is ill typed");
    const auto 读=d.特征.读取正式特征类型保护(P.目标特征类型);
    if(读.状态==C::资源失败) 资源();
    if(读.状态==C::前提已变化) 漂移();
    if(!读.信息 || 读.信息->完整域.单位!=P.单位)
        throw 推进中断{阶段::D映射受阻,"正式类型或单位保护未就绪"};
    const auto& 类型=读.信息->完整域;
    const 特征概念定义 单点{类型.材料类型,std::vector<特征概念I64闭区间>{{整数,整数}},
        类型.单位,类型.比较规则,类型.聚合规则,{}};
    if(std::holds_alternative<特征概念I64已知值集>(类型.值域)) {
        const auto 准入=读取首次需求开放单点准入(d.特征概念,P.目标特征类型,整数,P.单位);
        if(准入.状态==C::资源失败) 资源();
        if(准入.状态==C::前提已变化) 漂移();
        if(准入.状态!=C::已完成 || !准入.成员状态)
            throw 推进中断{阶段::D映射受阻,"开放值域成员读据暂不可用"};
        if(准入.成员状态!=I64已知值成员状态::已收录) return 目标;
    } else {
        const auto 包含=d.特征概念.比较值域(类型.材料类型,单点.值域,类型.值域);
        if(包含.状态==C::资源失败) 资源();
        if(包含.状态!=C::已完成 || !包含.关系)
            throw 推进中断{阶段::D映射受阻,"目标值域比较读据不足"};
        if(包含.关系!=特征概念值域关系::相等 && 包含.关系!=特征概念值域关系::右包含左)
            return 目标;
    }
    const auto 域=d.特征概念.建立或取得特征概念强类型(单点,d.特征值,P.目标特征类型);
    if(域.状态==C::资源失败) 资源();
    if(域.状态==C::前提已变化) 漂移();
    if(!域.概念节点) throw 推进中断{阶段::D映射受阻,"正式单点值域无法建立或复用"};
    using B=二次特征概念操作状态;
    const auto 比较=d.二次概念.建立或取得默认二次特征概念(二次特征算法::有向特征差值,
        {{0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,P.目标特征类型},
         {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,P.目标特征类型}},*域.概念节点);
    if(比较.状态==B::资源失败) 资源();
    if(!比较.概念节点) throw 推进中断{阶段::D映射受阻,"正式目标比较暂不可用"};
    const auto 属于=d.二次概念.建立或取得参照结果域概念(*比较.概念节点,二次特征结果域种类::包含于参照值域);
    if(属于.状态==B::资源失败) 资源();
    if(!属于.概念节点) throw 推进中断{阶段::D映射受阻,"正式比较结果域暂不可用"};
    目标.目标值域概念节点=域.概念节点;
    目标.目标比较关系概念节点=属于.概念节点;
    return 目标;
}

std::vector<语言场景局部称名> 读取同源局部称名(认知依赖& d,
    const 新接收认知来源键& 来源, std::stop_token 停止,
    std::optional<std::uint64_t> 截止标量 = {}) {
    using L = 新语言分界工程状态;
    using S = 新来源子场景状态;
    检查认知停止(停止);
    const auto 成员 = d.语言世界.读取接收局部对象组(来源.接收消息节点);
    if (成员.状态 == S::资源失败) 资源();
    if (成员.状态 == S::前提已变化 || 成员.状态 == S::未建立) 漂移();
    if (成员.状态 != S::已存在) throw std::logic_error("adopted statement scene unreadable");
    if (成员.对象组.empty()) return {};
    const auto 固定 = d.语言.读取前置来源(来源, d.外设);
    if (固定.状态 == L::资源失败) 资源();
    if (固定.状态 == L::前提已变化 || 固定.状态 == L::未找到 || 固定.状态 == L::材料未就绪) 漂移();
    if (固定.状态 != L::已完成 || !固定.信息) throw std::logic_error("adopted statement text unreadable");

    using namespace 语言场景转换内部;
    const auto 原文 = 解码语言场景原文(固定.信息->固定UTF8原文);
    if (!原文) throw std::logic_error("adopted statement source is not UTF-8");
    std::vector<语言场景局部称名> 结果;
    for (const auto& 对象 : 成员.对象组) {
        检查认知停止(停止);
        if (对象.声明.前置来源 != 固定.信息->节点
            || (截止标量 && 对象.声明.结束标量 > *截止标量)) continue;
        结果.push_back({对象.存在, 读取语言场景原文范围(*原文,
            {对象.声明.起始标量, 对象.声明.结束标量})});
    }
    return 结果;
}

// A local object stays in its original language scene. This view reads only the
// confirmed window's earlier, already saved declarations.
bool 仅含类型词面引号(const std::string& 正文, const 接收语言句段解释& 句,
    bool 允许后续句 = false) {
    using P = 新语言知识参数角色;
    using O = 新语言知识含义操作;
    if (句.起始标量 != 0 || !句.静态结构) return false;
    const auto 操作 = 允许后续句 ? O::任务用途描述 : O::特征新增请求;
    if (句.静态结构->操作 != 操作) return false;
    const auto& 角色组 = 句.静态结构->角色组;
    const auto 类型 = std::ranges::find(角色组, P::特征类型, &接收语言已解释角色::参数);
    if (类型 == 角色组.end() || 类型->起始标量 == 0 || 类型->起始标量 >= 类型->结束标量
        || 类型->结束标量 >= 句.结束标量) return false;
    using namespace 语言场景转换内部;
    const auto 原文 = 解码语言场景原文(正文);
    if (!原文 || 原文->标量字节边界.size() - 1 < 句.结束标量
        || (!允许后续句 && 原文->标量字节边界.size() - 1 != 句.结束标量)) return false;
    const auto 开引 = static_cast<std::size_t>(类型->起始标量 - 1);
    const auto 闭引 = static_cast<std::size_t>(类型->结束标量);
    if (读取语言场景原文范围(*原文, {开引, 开引 + 1}) != "「"
        || 读取语言场景原文范围(*原文, {闭引, 闭引 + 1}) != "」") return false;
    // 只屏蔽已由构式确定的一对名称边界；额外的引号或转述仍由统一门禁拒绝。
    const auto& 边界 = 原文->标量字节边界;
    auto 外层 = 正文;
    外层.replace(边界[闭引], 边界[闭引 + 1] - 边界[闭引], " ");
    外层.replace(边界[开引], 边界[开引 + 1] - 边界[开引], " ");
    return 可读取无上下文外层共指(外层);
}

std::vector<语言场景局部称名> 读取同窗已声明局部称名(
    认知依赖& d, const 新正式消息角色材料& 本次, std::stop_token 停止,
    std::map<稳定编码, 稳定编码>* 声明消息组 = nullptr,
    const 接收语言句段解释* 新增请求引号依据 = nullptr) {
    using L = 新语言分界工程状态;
    using R = 新接收指代调用状态;
    using O = 新语言知识含义操作;
    using C = 新语言知识角色类别;
    using P = 新语言知识参数角色;
    std::vector<语言场景局部称名> 结果;
    const auto& 当前消息 = 本次.消息;
    if (!本次.事实 || !本次.内部交互场景 || !本次.说话者 || !本次.受话者
        || (!可读取无上下文外层共指(当前消息.UTF8正文)
            && (!新增请求引号依据 || !仅含类型词面引号(当前消息.UTF8正文, *新增请求引号依据)))) return 结果;

    const auto 保留消息 = d.外设.读取当前消息(当前消息.窗口节点, 新外设消息方向::接收);
    for (const auto& 前文 : 保留消息) {
        检查认知停止(停止);
        if (前文.来源.来源序号 >= 当前消息.来源.来源序号) continue;
        if (前文.场景节点 != 当前消息.场景节点 || 前文.窗口节点 != 当前消息.窗口节点
            || 前文.来源.公开宿主会话 != 当前消息.来源.公开宿主会话
            || 前文.来源.对话框标识 != 当前消息.来源.对话框标识)
            throw std::logic_error("local description source is outside its confirmed window");
        if (!可读取无上下文外层共指(前文.UTF8正文)) continue;

        const auto 角色 = d.语言.读取正式消息角色(前文.消息节点, 新外设消息方向::接收);
        if (角色.状态 == R::资源失败) 资源();
        if (角色.状态 == R::前提已变化) 漂移();
        if (角色.状态 != R::已完成 || !角色.信息)
            throw std::logic_error("local description source roles unreadable");
        if (!角色.信息->事实 || 角色.信息->内部交互场景 != 本次.内部交互场景
            || 角色.信息->说话者 != 本次.说话者 || 角色.信息->受话者 != 本次.受话者) continue;

        const 新接收认知来源键 来源{前文.消息节点, 0, 标量数(前文.UTF8正文), {}};
        const auto 正式 = d.语言.读取接收语言解释(来源, d.语言世界, d.外设);
        if (正式.状态 == L::资源失败) 资源();
        if (正式.状态 == L::前提已变化) 漂移();
        if (正式.状态 == L::未找到 || 正式.状态 == L::材料未就绪) continue;
        if (正式.状态 != L::已完成 || !正式.信息)
            throw std::logic_error("local description source explanation unreadable");

        const auto 声明 = d.语言世界.读取接收局部对象组(前文.消息节点);
        using S = 新来源子场景状态;
        if (声明.状态 == S::资源失败) 资源();
        if (声明.状态 == S::前提已变化 || 声明.状态 == S::未建立) 漂移();
        if (声明.状态 != S::已存在)
            throw std::logic_error("local description source objects unreadable");
        if (声明.对象组.empty()) continue;
        using namespace 语言场景转换内部;
        const auto 原文 = 解码语言场景原文(前文.UTF8正文);
        if (!原文) throw std::logic_error("local description source is not UTF-8");

        for (const auto& 对象 : 声明.对象组) {
            const auto& 锚 = 对象.声明;
            if (对象.场景 != 正式.信息->内容.来源场景
                || 锚.前置来源 != 正式.信息->内容.前置来源) continue;
            const auto 是该声明 = [&](const 接收语言句段解释& 句) {
                if (!句.静态结构 || 句.静态结构->操作 != O::概念归类
                    || 句.静态结构->所用构式 != 锚.构式
                    || !句.主体关系 || !句.主体关系->已确定 || 句.主体关系->指代概念) return false;
                const auto& 组 = 句.静态结构->角色组;
                const auto 主体 = std::ranges::find(组, P::主体, &接收语言已解释角色::参数);
                const auto* 值 = 主体 != 组.end() && 主体->值
                    ? std::get_if<语言图引用值>(&*主体->值) : nullptr;
                return 值 && 值->类别 == C::存在 && 值->节点 == 对象.存在
                    && 主体->起始标量 == 锚.起始标量 && 主体->结束标量 == 锚.结束标量;
            };
            if (std::ranges::count_if(正式.信息->内容.句段组, 是该声明) != 1) continue;
            auto 词面 = 读取语言场景原文范围(*原文, {锚.起始标量, 锚.结束标量});
            if (词面.empty()) throw std::logic_error("local description source has an empty name range");
            if (std::ranges::none_of(结果, [&](const auto& 项) {
                return 项.存在节点 == 对象.存在 && 项.词面 == 词面;
            })) {
                结果.push_back({对象.存在, std::move(词面)});
                if (声明消息组) 声明消息组->emplace(对象.存在, 前文.消息节点);
            }
        }
    }
    return 结果;
}

void 采用场景需求局部目标(认知依赖& d, const 新正式消息角色材料& 角色,
    const 新值陈述信息& 条目, const 接收语言已解释角色& 目标角色, std::stop_token stop) {
    using B = 基础结构操作状态;
    using L = 新语言分界工程状态;
    using S = 新来源子场景状态;
    if (!d.本窗世界 || !条目.内容.目标存在 || !条目.说话者调整需求 || !角色.内部交互场景
        || !角色.事实 || !角色.说话者 || !角色.受话者) return;
    const auto E = *条目.内容.目标存在;
    if (d.语言世界.读取接收局部组成(E)) return;
    std::map<稳定编码,稳定编码> 声明来源;
    const auto 称名 = 读取同窗已声明局部称名(d,角色,stop,&声明来源);
    if (std::ranges::count(称名,E,&语言场景局部称名::存在节点) != 1 || !声明来源.contains(E)) return;
    const auto 声明M = 声明来源.at(E);
    const auto 原角色 = d.语言.读取正式消息角色(声明M,新外设消息方向::接收);
    if (原角色.状态 == 新接收指代调用状态::资源失败) 资源();
    if (!原角色.信息 || !原角色.信息->事实 || 原角色.信息->内部交互场景 != 角色.内部交互场景
        || 原角色.信息->说话者 != 角色.说话者 || 原角色.信息->受话者 != 角色.受话者) return;
    const auto& 声明原文 = 原角色.信息->消息.UTF8正文;
    const auto 声明 = d.语言.读取接收语言解释({声明M,0,标量数(声明原文),{}},d.语言世界,d.外设);
    if (声明.状态 == L::资源失败) 资源();
    if (声明.状态 != L::已完成 || !声明.信息) return;
    const auto 对象组 = d.语言世界.读取接收局部对象组(声明M);
    if (对象组.状态 == S::资源失败) 资源();
    if (对象组.状态 != S::已存在) return;
    const auto 对象 = std::ranges::find(对象组.对象组,E,&新接收局部对象信息::存在);
    if (对象 == 对象组.对象组.end() || 对象->场景 != 声明.信息->内容.来源场景
        || 对象->声明.前置来源 != 声明.信息->内容.前置来源) return;

    const auto& 依据 = *条目.说话者调整需求;
    const auto 源节点 = 全局基础数据集.查询节点组完整结构(
        {E,声明M,*原角色.信息->事实,声明.信息->解释定义节点,角色.消息.消息节点,条目.陈述节点,依据.解释定义});
    if (源节点.状态 == B::资源失败) 资源();
    if (源节点.状态 != B::已完成 || 源节点.节点组.size() != 7) return;
    std::vector<基础联合节点快照> 来源保护;
    for (const auto& 项 : 源节点.节点组) {
        if (!项.快照) return;
        来源保护.push_back(*项.快照);
    }
    const auto 名称 = std::ranges::find(称名,E,&语言场景局部称名::存在节点);
    const 新本窗目标描述来源 来源{E,声明M,角色.消息.消息节点,*角色.事实,
        对象->声明.起始标量,对象->声明.结束标量,static_cast<std::uint64_t>(条目.内容.原文起点),
        static_cast<std::uint64_t>(条目.内容.原文终点),目标角色.起始标量,目标角色.结束标量,名称->词面};
    检查认知停止(stop);
    (void)d.本窗世界->采用本窗目标描述(角色.消息,*角色.内部交互场景,*角色.说话者,
        *角色.受话者,来源,角色.证据预期,std::move(来源保护));
}

bool 处理局部具名特征材料(认知依赖& d, 接收需求认知观察& out,
    const 新正式消息角色材料& 角色, const 新接收语言解释信息& 解释, std::stop_token stop) {
    using O = 新语言知识含义操作;
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    using N = 概念名称关系查询状态;
    using T = 新词条查询状态;
    using W = 新特征写入状态;
    const auto& 内容 = 解释.内容;
    if (内容.句段组.size() != 1 || 内容.原文起点 != 0
        || !角色.事实 || !角色.内部交互场景 || !角色.说话者 || !角色.受话者) return false;
    const auto& 句 = 内容.句段组.front();
    if (!句.静态结构 || 句.起始标量 != 内容.原文起点 || 句.结束标量 != 内容.原文终点) return false;
    const auto& 结构 = *句.静态结构;
    const bool 发表 = 结构.操作 == O::未分解具名特征声明;
    if (!发表 && 结构.操作 != O::信息请求) return false;
    if (!可读取无上下文外层共指(角色.消息.UTF8正文)
        || 标量数(角色.消息.UTF8正文) != 内容.原文终点) return false;
    const auto 取角色 = [&](P 参数) -> const 语言图引用值* {
        const auto it = std::ranges::find(结构.角色组, 参数, &接收语言已解释角色::参数);
        return it == 结构.角色组.end() || !it->值 ? nullptr : std::get_if<语言图引用值>(&*it->值);
    };
    const auto* E = 取角色(P::主体);
    const auto* FT = 取角色(P::特征类型);
    if (!E || E->类别 != C::存在 || !FT || FT->类别 != C::特征概念
        || FT->来源概念 != FT->节点 || !FT->选用名称关系) return false;
    if (发表 && 结构.角色组.size() != 2) return false;
    const auto 名称 = d.名称.获取名称关系(*FT->选用名称关系);
    if (名称.状态 == N::工程未完成 || 名称.状态 == N::读取未完成 || 名称.状态 == N::资源失败) 资源();
    if (名称.状态 == N::结构不一致 || 名称.状态 == N::输入不合法)
        throw std::logic_error("local named feature name unreadable");
    if (名称.状态 != N::已找到 || !名称.信息 || 名称.信息->概念节点 != FT->节点) 漂移();
    const auto 词 = d.词.获取词条(名称.信息->词条节点);
    if (词.状态 == T::资源失败) 资源();
    if (词.状态 == T::结构不一致) throw std::logic_error("local named feature word unreadable");
    if (词.状态 != T::已找到 || !词.信息) 漂移();
    if (词.信息->语言节点 != 内容.语言节点 || 词.信息->规范化词面 != "水温") return false;
    std::map<稳定编码, 稳定编码> 声明消息;
    const auto 同窗对象 = 读取同窗已声明局部称名(d, 角色, stop, &声明消息);
    const auto 对象角色 = std::ranges::find(结构.角色组, P::主体, &接收语言已解释角色::参数);
    const auto 原文 = 语言场景转换内部::解码语言场景原文(角色.消息.UTF8正文);
    if (!原文) throw std::logic_error("local named feature source text invalid");
    const auto 词面 = 语言场景转换内部::读取语言场景原文范围(*原文,
        {static_cast<std::size_t>(对象角色->起始标量), static_cast<std::size_t>(对象角色->结束标量)});
    if (std::ranges::count(同窗对象, 词面, &语言场景局部称名::词面) != 1
        || std::ranges::none_of(同窗对象, [&](const auto& 项) { return 项.存在节点 == E->节点 && 项.词面 == 词面; })
        || !声明消息.contains(E->节点)) return false;

    if (!发表) {
        const auto 读回 = d.语言世界.读取接收局部具名特征(E->节点);
        if (读回 && 读回->概念 == FT->节点) out.局部具名特征对象 = E->节点;
        return false;
    }
    const auto 候选保护 = d.名称.读取词条名称候选保护(名称.信息->词条节点);
    if (候选保护.状态 == N::工程未完成 || 候选保护.状态 == N::读取未完成
        || 候选保护.状态 == N::资源失败) 资源();
    if (候选保护.状态 == N::结构不一致 || 候选保护.状态 == N::输入不合法)
        throw std::logic_error("local named feature candidate protection invalid");
    if (候选保护.状态 != N::已找到 || 候选保护.候选组.size() != 1) return false;
    const auto* 关系 = std::get_if<概念名称关系信息>(&候选保护.候选组.front());
    if (!关系 || 关系->节点 != *FT->选用名称关系 || 关系->概念节点 != FT->节点) return false;
    auto 预期 = 角色.证据预期;
    for (const auto& 项 : 候选保护.完整保护) {
        const auto& 节点 = 项.结构.节点;
        if (std::ranges::none_of(预期.节点组, [&](const auto& 已有) { return 已有.编码 == 节点.编码; }))
            预期.节点组.push_back(节点);
        预期.字段集合组.push_back({节点.编码, {}, {}, 项.结构.字段组});
    }
    检查认知停止(stop);
    const auto 已写 = d.语言世界.采用接收局部具名特征(声明消息.at(E->节点), E->节点, FT->节点,
        {角色.消息.消息节点, 解释.解释定义节点, 句.起始标量, 句.结束标量}, std::move(预期));
    if (已写.状态 == W::资源失败) 资源();
    if (已写.状态 == W::前提已变化) 漂移();
    if (已写.状态 == W::入口拒绝 || 已写.状态 == W::概念不存在) return false;
    if ((已写.状态 != W::已完成 && 已写.状态 != W::无变化) || !已写.特征节点)
        throw std::logic_error("local named feature publication failed");
    const auto 读回 = d.语言世界.读取接收局部具名特征(E->节点);
    if (!读回 || 读回->特征 != 已写.特征节点 || 读回->概念 != FT->节点)
        throw std::logic_error("local named feature publication not readable");
    out.局部具名特征对象 = E->节点;
    return true;
}

struct 接收待完善谓项 final {
    const 新前置语言缺口* 缺口;
    语言场景待完善概念词用 词用;
};
std::optional<接收待完善谓项> 读取接收待完善谓项(认知依赖& d, 稳定编码 前置来源,
    const 接收语言句段解释& 句) {
    using C = 新语言知识角色类别;
    using P = 新语言知识参数角色;
    using S = 待完善存在概念状态;
    if (!句.静态结构 || 句.静态结构->操作 != 新语言知识含义操作::概念归类) return {};
    const auto& 结构 = *句.静态结构;
    const auto 归类 = std::ranges::find(结构.角色组, P::归类概念, &接收语言已解释角色::参数);
    const auto* C引用 = 归类 != 结构.角色组.end() && 归类->值
        ? std::get_if<语言图引用值>(&*归类->值) : nullptr;
    if (!C引用 || C引用->类别 != C::存在概念 || C引用->选用名称关系) return {};
    const auto 缺口 = std::ranges::find_if(句.缺口组, [&](const auto& 项) {
        return 项.种类 == 新前置语言缺口种类::名称材料不足
            && 项.起始标量 == 归类->起始标量 && 项.结束标量 == 归类->结束标量
            && std::ranges::find(项.已取得相关节点, C引用->节点) != 项.已取得相关节点.end();
    });
    if (缺口 == 句.缺口组.end()) return {};

    const auto 身份 = d.存在概念.读取待完善存在概念(C引用->节点);
    if (身份.状态 == S::资源失败 || 身份.状态 == S::依赖未就绪) 资源();
    if (身份.状态 == S::未找到 || 身份.状态 == S::前提已变化) 漂移();
    if (身份.状态 != S::已读取 || !身份.信息)
        throw std::logic_error("saved pending predicate identity unavailable");
    const auto& 来源 = 身份.信息->来源;
    if (来源.前置来源 != 前置来源 || 来源.构式 != 结构.所用构式
        || 来源.起始标量 != 缺口->起始标量 || 来源.结束标量 != 缺口->结束标量
        || std::ranges::find(缺口->已取得相关节点, 来源.词条) == 缺口->已取得相关节点.end())
        throw std::logic_error("saved pending predicate source inconsistent");
    return 接收待完善谓项{&*缺口, {身份.信息->节点, 来源.词条, 来源.构式, 归类->角色编号}};
}

std::vector<语言场景待完善概念词用> 读取接收待完善概念词用组(认知依赖& d,
    const 新接收语言解释内容& 内容, std::stop_token stop) {
    std::vector<语言场景待完善概念词用> 词用组;
    for (const auto& 句 : 内容.句段组) {
        检查认知停止(stop);
        if (const auto 谓项 = 读取接收待完善谓项(d, 内容.前置来源, 句))
            词用组.push_back(谓项->词用);
    }
    return 词用组;
}

struct 接收待完善特征角色 final {
    新语言知识参数角色 参数;
    const 新前置语言缺口* 缺口;
    语言场景待完善概念词用 词用;
};

std::vector<接收待完善特征角色> 读取接收待完善特征角色(认知依赖& d,
    稳定编码 前置来源, const 接收语言句段解释& 句) {
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    using S = 特征概念规则状态;
    std::vector<接收待完善特征角色> 结果;
    if (!句.静态结构 || 句.静态结构->操作 != 新语言知识含义操作::特征描述) return 结果;
    const auto& 结构 = *句.静态结构;
    for (const auto& 角色 : 结构.角色组) {
        if (角色.值 || (角色.参数 != P::特征类型 && 角色.参数 != P::特征值)) continue;
        const auto 类别 = 角色.参数 == P::特征类型 ? C::正式特征类型 : C::特征概念;
        const auto 同范围 = [&](const auto& 项) {
            return 项.起始标量 == 角色.起始标量 && 项.结束标量 == 角色.结束标量;
        };
        const auto 依据 = std::ranges::find_if(句.词条类型依据组, [&](const auto& 项) {
            return 同范围(项) && 项.所需类别 == 类别 && 项.构式依据组 == std::vector{结构.所用构式};
        });
        if (依据 == 句.词条类型依据组.end()) continue;
        const auto 缺口 = std::ranges::find_if(句.缺口组, [&](const auto& 项) {
            return 同范围(项) && 项.种类 == 新前置语言缺口种类::名称材料不足
                && std::ranges::find(项.已取得相关节点, 依据->词条) != 项.已取得相关节点.end();
        });
        if (缺口 == 句.缺口组.end()) continue;
        std::optional<稳定编码> 概念;
        for (const auto 节点 : 缺口->已取得相关节点) {
            if (节点 == 结构.所用构式 || 节点 == 依据->词条) continue;
            const auto 读取 = d.特征概念.按节点读取待完善特征概念(节点);
            if (读取.状态 == S::资源失败) 资源();
            if (读取.状态 == S::前提已变化) 漂移();
            if (读取.状态 == S::值不存在) continue;
            if (读取.状态 != S::已完成 || !读取.信息)
                throw std::logic_error("saved pending feature role unavailable");
            const auto& 信息 = *读取.信息;
            if (信息.采用来源 != 前置来源 || 信息.来源词条 != 依据->词条 || !信息.原文用法
                || 信息.原文用法->构式 != 结构.所用构式
                || 信息.原文用法->起始标量 != 角色.起始标量 || 信息.原文用法->结束标量 != 角色.结束标量) continue;
            if (信息.已完善) 漂移();
            if (概念 && *概念 != 节点) return {};
            概念 = 节点;
        }
        if (概念) 结果.push_back({角色.参数, &*缺口,
            {*概念, 依据->词条, 结构.所用构式, 角色.角色编号}});
    }
    return 结果;
}

bool 核待完善特征陈述回读(const 接收语言句段解释& 原句, const 新静态含义单元& 原含义,
    const std::vector<接收待完善特征角色>& 同源角色组, 接收语言句段解释& 回读) {
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    if (!原句.静态结构 || !回读.静态结构 || 回读.静态结构->所用构式 != 原句.静态结构->所用构式
        || 回读.静态结构->操作 != 原句.静态结构->操作
        || 回读.静态结构->角色组.size() != 原句.静态结构->角色组.size()
        || 回读.缺口组.size() != 同源角色组.size()) return false;
    const auto* 对象 = std::get_if<新绑定指称>(&原含义.主体);
    if (!对象) return false;
    for (const auto& 原角色 : 原句.静态结构->角色组) {
        const auto 现角色 = std::ranges::find(回读.静态结构->角色组, 原角色.参数, &接收语言已解释角色::参数);
        if (现角色 == 回读.静态结构->角色组.end() || 现角色->角色编号 != 原角色.角色编号) return false;
        if (原角色.参数 == P::主体) {
            const auto* 引用 = 现角色->值 ? std::get_if<语言图引用值>(&*现角色->值) : nullptr;
            if (!引用 || 引用->类别 != C::存在 || 引用->节点 != 对象->节点) return false;
            continue;
        }
        if (原角色.值) {
            const auto* 原引用 = std::get_if<语言图引用值>(&*原角色.值);
            const auto* 现引用 = 现角色->值 ? std::get_if<语言图引用值>(&*现角色->值) : nullptr;
            if (!原引用 || !现引用 || 原引用->类别 != 现引用->类别 || 原引用->节点 != 现引用->节点) return false;
            continue;
        }
        const auto 同源 = std::ranges::find(同源角色组, 原角色.参数, &接收待完善特征角色::参数);
        if (同源 == 同源角色组.end() || 现角色->值) return false;
        const auto 类别 = 原角色.参数 == P::特征类型 ? C::正式特征类型 : C::特征概念;
        const auto 同范围 = [&](const auto& 项) {
            return 项.起始标量 == 现角色->起始标量 && 项.结束标量 == 现角色->结束标量;
        };
        const auto 依据 = std::ranges::find_if(回读.词条类型依据组, [&](const auto& 项) {
            return 同范围(项) && 项.所需类别 == 类别 && 项.构式依据组 == std::vector{同源->词用.构式};
        });
        if (依据 == 回读.词条类型依据组.end() || 依据->词条 != 同源->词用.词条) return false;
        const auto 缺口 = std::ranges::find_if(回读.缺口组, [&](const auto& 项) {
            return 同范围(项) && 项.种类 == 新前置语言缺口种类::名称材料不足;
        });
        if (缺口 == 回读.缺口组.end()) return false;
        缺口->已取得相关节点.push_back(同源->词用.概念节点);
    }
    return true;
}

const 接收语言关系候选* 读取可成文关系(const 接收语言句段解释& 句) {
    using C=新语言知识角色类别;
    if (句.状态!=语言场景基础输入状态::已形成值式图
        || !句.关系观察 || 句.关系观察->读取未完成 || 句.关系观察->候选组.size()!=1)
        return nullptr;
    const auto& 候选=句.关系观察->候选组.front();
    const bool 端点已定=std::ranges::all_of(候选.端点组,[](const auto& 端点) {
        return 端点.指称 && 端点.指称->类别==C::存在 && 端点.起始标量<端点.结束标量;
    });
    return 端点已定 ? &候选 : nullptr;
}


bool 处理局部组成材料(认知依赖& d, 接收需求认知观察& out,
    const 新正式消息角色材料& 角色, const 新接收语言解释信息& 解释, std::stop_token stop) {
    using P = 新语言知识参数角色;
    using A = 基础节点组追加状态;
    const auto& 内容 = 解释.内容;
    if (!角色.事实 || !角色.内部交互场景 || !角色.说话者 || !角色.受话者
        || 内容.原文起点 != 0 || 标量数(角色.消息.UTF8正文) != 内容.原文终点
        || !可读取无上下文外层共指(角色.消息.UTF8正文)) return false;
    const 接收语言句段解释* 来源句 = nullptr;
    const 接收语言关系候选* 关系 = nullptr;
    for (const auto& 句 : 内容.句段组) {
        const auto* 候选 = 读取可成文关系(句);
        if (!候选 || 候选->种子键 != "existence.composition") continue;
        if (关系) return false;
        关系 = 候选;
        来源句 = &句;
    }
    if (!关系 || 关系->端点组.size() != 2 || 关系->源角色键 != "整体" || 关系->目标角色键 != "部分")
        return false;
    const auto 整体 = std::ranges::find(关系->端点组, P::整体, &接收语言关系端点::参数);
    const auto 部分 = std::ranges::find(关系->端点组, P::部分, &接收语言关系端点::参数);
    if (整体 == 关系->端点组.end() || 部分 == 关系->端点组.end()
        || 整体->角色键 != "整体" || 部分->角色键 != "部分"
        || 整体->指称->节点 == 部分->指称->节点) return false;
    const auto M = 角色.消息.消息节点;
    std::map<稳定编码, 稳定编码> 声明消息;
    auto 称名 = 读取同窗已声明局部称名(d, 角色, stop, &声明消息);
    auto 同文称名 = 读取同源局部称名(d, {M, 内容.原文起点, 内容.原文终点, {}}, stop, 来源句->起始标量);
    for (const auto& 名 : 同文称名) {
        称名.push_back(名);
        声明消息.emplace(名.存在节点, M);
    }
    const auto 原文 = 语言场景转换内部::解码语言场景原文(角色.消息.UTF8正文);
    if (!原文) throw std::logic_error("local composition source is not UTF-8");
    const auto 验端点 = [&](const 接收语言关系端点& 端) {
        if (端.起始标量 < 来源句->起始标量 || 端.结束标量 > 来源句->结束标量
            || !声明消息.contains(端.指称->节点)) return false;
        const auto 词面 = 语言场景转换内部::读取语言场景原文范围(*原文,
            {static_cast<std::size_t>(端.起始标量), static_cast<std::size_t>(端.结束标量)});
        return !词面.empty() && std::ranges::count(称名, 词面, &语言场景局部称名::词面) == 1
            && std::ranges::any_of(称名, [&](const auto& 项) {
                return 项.词面 == 词面 && 项.存在节点 == 端.指称->节点;
            });
    };
    if (!验端点(*整体) || !验端点(*部分)) return false;
    const auto 父 = 整体->指称->节点;
    const auto 子 = 部分->指称->节点;
    if (声明消息.at(父) != 声明消息.at(子)) return false;
    检查认知停止(stop);
    const auto 时间 = UTC时钟适配器{}.读取当前UTC时间证据_v1({});
    if (!时间.成功()) throw std::logic_error("local composition lacks adoption UTC");
    const auto 已写 = d.语言世界.采用接收局部组成(声明消息.at(子), 父, 子,
        {M, 解释.解释定义节点, 来源句->起始标量, 来源句->结束标量},
        角色.证据预期, {新状态时间语义::实例绝对UTC, 时间.证据->UTC纳秒});
    if (已写.状态 == A::入口拒绝) return false;
    if (已写.状态 == A::资源失败) 资源();
    if (已写.状态 == A::预期不符 || 已写.状态 == A::节点不存在 || 已写.状态 == A::引用不存在) 漂移();
    if (已写.状态 != A::已完成 || !已写.信息 || 已写.信息->子 != 子 || 已写.信息->父 != 父)
        throw std::logic_error("local composition atomic publication failed");
    out.局部组成子 = 子;
    return true;
}








std::optional<稳定编码> 输出接收分界询问(认知依赖& d, const 接收分界询问配置& 配置,
    const 新前置语言输入定位& p, 稳定编码 R, const 新外设消息信息& 消息,
    std::stop_token 停止, const std::function<bool()>& 会话活动, std::string& 等待原因) {
    等待原因 = "等待原文分界询问的外设窗口定位";
    检查认知停止(停止);
    if (!会话活动()) return {};
    const auto 外设 = d.外设.按场景读取交互场景(消息.场景节点);
    if (!外设 || !外设->来源.定位.输出队列特征) return {};
    const auto& 来源窗口 = 外设->来源;
    if (来源窗口.定位.窗口节点 != 消息.窗口节点
        || 来源窗口.公开宿主会话 != p.公开宿主会话
        || 来源窗口.对话框标识 != 消息.来源.对话框标识) return {};

    auto 出站 = d.语言.读取出站具体表达(R);
    if (!出站) {
        等待原因 = "等待原文分界询问的现实交互场景";
        const auto 交互场景 = 配置.世界->查找现实交互场景(消息.场景节点, 配置.外设场景标识类型);
        using C = 新场景操作状态;
        if (交互场景.状态 == C::资源失败) 资源();
        if (交互场景.状态 == C::存在不存在 || 交互场景.状态 == C::入口拒绝) return {};
        if (交互场景.状态 != C::无变化 || !交互场景.存在节点)
            throw std::logic_error("分界询问的现实交互窗口定位不一致");
        const auto 作用域 = d.现实场景.查询所属场景(*交互场景.存在节点);
        if (!作用域) return {};
        正式表达需求 表达;
        表达.表达对象 = 正式表达信息字段{{R,{配置.有效分界类型}},配置.材料范围概念};
        表达.说话者 = {新指称类别::存在, p.自我存在节点, {}};
        表达.受话者 = {新指称类别::存在, p.来源人类节点, {}};
        表达.成文参数 = {p.语言节点, *交互场景.存在节点, *作用域,
            配置.第三方指代概念, 配置.第三方别名关系, 100};
        const auto 问句 = 配置.表达->生成候选话语(表达, *配置.取材);
        if (问句.状态 == 新字段询问文字状态::转换已停用)
            throw 推进中断{阶段::转换已停用,"原文分界询问转换已停用"};
        if (问句.状态 != 新字段询问文字状态::已生成且唯一回读) {
            等待原因 = "原文分界询问尚未生成，语言状态=" + std::to_string(static_cast<int>(问句.状态));
            return {};
        }
        等待原因 = "等待原文分界询问的正式出站表达";
        检查认知停止(停止);
        if (!会话活动()) return {};
        const auto 场景 = d.语言世界.建立或取得出站来源场景(R);
        using L = 新来源子场景状态;
        if (场景.状态 == L::资源失败) 资源();
        if (场景.状态 == L::前提已变化 || 场景.状态 == L::未建立) return {};
        if ((场景.状态 != L::已建立 && 场景.状态 != L::已存在) || !场景.信息)
            throw std::logic_error("分界询问的出站来源场景不一致");
        出站 = d.语言.建立或取得出站具体表达(场景.信息->场景节点, 问句.含义网,
            问句.所用组织知识节点, 问句.UTF8正文, R, 新出站正式被询定位{R, 配置.有效分界类型});
        if (!出站) return {};
    }

    等待原因 = "等待原文分界询问的正式问题";
    const 新语言原文分界被询目标 目标{R, 配置.有效分界类型, 消息.场景节点, 消息.窗口节点,
        来源窗口.公开宿主会话, 来源窗口.对话框标识};
    稳定编码 Q;
    if (const auto 已有 = d.语言.按出站来源读取问题(R)) {
        if (已有->定义.被问种类 != 新问题被问种类::原文分界
            || 已有->定义.分界目标 != 目标 || 已有->定义.交互者 != p.来源人类节点)
            throw std::logic_error("同源分界问题定位冲突");
        Q = 已有->问题节点;
    } else {
        检查认知停止(停止);
        if (!会话活动()) return {};
        const auto 时间 = UTC时钟适配器{}.读取当前UTC时间证据_v1({});
        if (!时间.成功()) throw std::logic_error("无法取得正式分界提问的UTC时刻");
        新语言问题定义 定义;
        定义.出站来源场景 = 出站->场景;
        定义.出站来源 = R;
        定义.交互场景 = 消息.场景节点;
        定义.交互者 = p.来源人类节点;
        定义.被问种类 = 新问题被问种类::原文分界;
        定义.提问时刻 = 时间.证据->UTC纳秒;
        定义.分界目标 = 目标;
        const auto 建立 = d.语言.建立或取得出站问题(定义);
        using S = 新语言问题建立状态;
        if (建立.状态 == S::前提已变化) return {};
        if ((建立.状态 != S::已建立 && 建立.状态 != S::已存在) || !建立.问题节点)
            throw std::logic_error("正式分界问题建立失败");
        Q = *建立.问题节点;
    }
    检查认知停止(停止);
    if (!会话活动()) return {};
    const auto 入列 = d.外设.提交输出({来源窗口.定位, 出站->候选话语原文, {}, {}, Q});
    using S = 新外设输出队列状态;
    if (入列.状态 == S::资源失败) 资源();
    if (入列.状态 == S::目标不符) throw std::logic_error("同问题的外设输出来源冲突");
    等待原因 = "等待原文分界询问的外设入列，状态=" + std::to_string(static_cast<int>(入列.状态));
    if (入列.状态 != S::已入列 && 入列.状态 != S::已复用) return {};
    if (!入列.消息 || 入列.消息->关联问题 != Q) throw std::logic_error("正式分界询问出站回执不一致");
    try {
        std::wostringstream 记录;
        记录 << L"M=" << 消息.消息节点.值 << L" R=" << R.值 << L" Q=" << Q.值 << L" O=" << 入列.消息->消息节点.值;
        (void)记录运行日志(L"接收需求认知", L"分界问题出站", 记录.str());
    } catch (...) {}
    return 入列.消息->消息节点;
}

class 分界回答取材 final : public 新语言正式分界取材接口 {
public:
    explicit 分界回答取材(const 新语言分界回答信息& 回答) : 回答_(回答) {}
    新语言分界调用结果<新语言正式分界取材> 读取已确认分界(
        稳定编码 范围,稳定编码) const override {
        using S=新语言分界工程状态;
        if (范围!=回答_.范围) return {S::输入拒绝,{},{}};
        return {S::已完成,新语言正式分界取材{回答_.词段组,
            新语言回答分界来源{回答_.问题,回答_.节点,回答_.对齐}},{}};
    }
private:
    const 新语言分界回答信息& 回答_;
};

void 核对分界答复状态(新语言分界工程状态 状态) {
    using S=新语言分界工程状态;
    switch (状态) {
    case S::已完成: return;
    case S::资源失败: 资源();
    case S::输入拒绝:
        throw 推进中断{阶段::分界答复不适用,"答复与正式问题、原文分段或当前依据不相符"};
    case S::未找到:
    case S::材料未就绪:
    case S::前提已变化: 漂移();
    default: throw std::logic_error("原文分界答复所需服务无法读取");
    }
}




} // namespace

struct 接收需求认知服务::实现 final {
    认知依赖 依赖;
    using 接收来源顺序 = std::tuple<std::string,std::string,std::uint64_t,稳定编码>;
    struct 会话 final {接收需求认知会话语境 语境;bool 封存=false;};
    enum class 前置阶段 {无,待接纳,待筹办,具名等待,待正式词段解释,待重入,已停用,转换已停用};
    struct 调度 final {
        接收需求认知观察 观察;bool 终结=false;std::chrono::steady_clock::time_point 下次{};bool 行动请求已交接=false;
        std::string 公开宿主会话;
        前置阶段 前置=前置阶段::无;
        std::optional<新前置语言输入定位> 定位;
        std::optional<新任务前置语言输入结果> 已确认结果;
        bool 分界询问已收束=false;
        std::optional<稳定编码> 分界询问输出;
        // 本消息首次确定的说话者（当前交互者）；重入沿用，不随交互者后续变化改写。
        std::optional<稳定编码> 说话者;
    };
    mutable std::mutex 锁;
    std::map<std::string,会话,std::less<>> 会话组;
    std::map<稳定编码,调度> 进度;
    std::optional<接收需求认知观察> 最近;
    std::optional<接收来源顺序> 上次;
    std::optional<稳定编码> 交互者特征类型;
    std::optional<接收分界询问配置> 分界询问配置;
    std::shared_ptr<const 离线词典数据源> 可信词头来源;
    explicit 实现(认知依赖 d):依赖(d){}
    新前置语言输入读取结果 读取前置材料内部(const 新前置语言输入定位&,bool,std::stop_token);
    std::optional<新前置有效分界目标> 读取当前分界缺口(const 新前置语言输入材料&) const;
};
接收需求认知服务::接收需求认知服务(新_外设世界树类& a,新_自然语言世界树类& b,新_语言类& c,新_词类& e,
    概念_名称关系类& n,概念_存在类& ce,概念_特征类& cf,概念_二次特征类& c2,新_存在类& ex,
    新_特征值类& v,新_特征类& f,新_场景类& s,新_需求类& d)
    :实现_(std::make_unique<实现>(认知依赖{a,b,c,e,n,ce,cf,c2,ex,v,f,s,d})){}
接收需求认知服务::~接收需求认知服务()=default;
void 接收需求认知服务::装配本窗认知(新_世界树类& 世界) noexcept {
    实现_->依赖.本窗世界 = &世界;
}
bool 接收需求认知服务::装配被动分界询问(接收分界询问配置 配置) {
    if(!配置.世界||!配置.表达||!配置.取材||!有效(配置.外设场景标识类型)||!有效(配置.材料范围概念)
        ||!有效(配置.候选类型)||!有效(配置.依据类型)||!有效(配置.有效分界类型)
        ||!有效(配置.第三方指代概念)
        ||!配置.依据状态投递.自我||!配置.依据状态投递.提交)return false;
    std::lock_guard 锁(实现_->锁);
    if(实现_->分界询问配置)return *实现_->分界询问配置==配置;
    实现_->分界询问配置=std::move(配置);
    return true;
}
bool 接收需求认知服务::装配可信词头来源(std::shared_ptr<const 离线词典数据源> 来源) {
    if (!来源 || !来源->读取可信批次标识()) return false;
    std::lock_guard 锁(实现_->锁);
    if (实现_->可信词头来源) return 实现_->可信词头来源 == 来源;
    实现_->可信词头来源 = std::move(来源);
    return true;
}

接收认知语境接纳状态 接收需求认知服务::登记会话语境(const 接收需求认知会话语境& c){
    using S=接收认知语境接纳状态;
    if(c.公开宿主会话.empty()||!有效(c.现实根)||!有效(c.语言)||(c.已绑定人类&&!有效(*c.已绑定人类))
        ||(c.已绑定自我&&!有效(*c.已绑定自我)))return S::输入拒绝;
    try {std::lock_guard g(实现_->锁);const auto it=实现_->会话组.find(c.公开宿主会话);
        if(it!=实现_->会话组.end())return it->second.封存 ? S::停止接收 :
            (it->second.语境==c ? S::精确重复 : S::来源冲突);
        实现_->会话组.emplace(c.公开宿主会话,实现::会话{c,false});return S::已登记;
    }catch(const std::bad_alloc&){return S::资源失败;}catch(const std::length_error&){return S::资源失败;}
}
void 接收需求认知服务::封存会话(std::string_view c) noexcept {
    try {std::lock_guard g(实现_->锁);const auto it=实现_->会话组.find(c);if(it!=实现_->会话组.end())it->second.封存=true;
        for(auto& [M,项]:实现_->进度)if(项.公开宿主会话==c) {
            项.前置=实现::前置阶段::已停用;项.观察.待交接前置输入.reset();
        }}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"封存接收认知会话",L"接收认知会话封存发生工程异常。");}
}

bool 接收需求认知服务::读取本窗身份认知材料(const 新接收认知来源键& 键, 稳定编码 自我,
    const 新_世界树类& 世界, 新本窗身份认知材料& 结果, std::stop_token 停止) {
    using L = 新语言分界工程状态;
    using R = 新接收指代调用状态;
    using F = 新外设事实状态;
    using N = 概念名称关系查询状态;
    if (停止.stop_requested()) return false;
    auto& d = 实现_->依赖;
    try {
        const auto 自述 = 读取接收身份语言读据(d,键);
        if (自述.状态 == L::资源失败) throw std::bad_alloc{};
        if (自述.状态 != L::已完成 || !自述.信息) return false;
        const auto& 语言 = *自述.信息;
        const auto 角色 = d.语言.读取正式消息角色(键.接收消息节点,新外设消息方向::接收);
        if (角色.状态 == R::资源失败) throw std::bad_alloc{};
        if (角色.状态 == R::结构不一致) throw std::logic_error("cognition original role evidence is corrupt");
        if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->内部交互场景 || !角色.信息->事实
            || 角色.信息->说话者 != 语言.说话者 || 角色.信息->受话者 != 语言.受话者
            || 语言.受话者 != 自我) return false;
        const auto& 源 = *角色.信息;
        const auto 根 = 世界.获取世界树根场景();
        if (!根) return false;
        const auto 场景组 = 世界.读取正式临时交互场景();
        const auto 场景 = std::ranges::find_if(场景组,[&](const auto& 项) {
            return 项.场景 == *源.内部交互场景 && 项.本窗对端 == 语言.说话者 && 项.自我 == 自我
                && 项.来源.外设场景 == 源.消息.场景节点 && 项.来源.外设窗口 == 源.消息.窗口节点;
        });
        if (场景 == 场景组.end()) return false;

        const auto 原文 = 语言场景转换内部::解码语言场景原文(源.消息.UTF8正文);
        if (!原文) throw std::logic_error("cognition source is not UTF-8");
        const auto 词面 = 语言场景转换内部::读取语言场景原文范围(*原文,{语言.专名起点,语言.专名终点});
        if (源.消息.正文材料节点 != 语言.原文材料) return false;
        const auto W = d.词.按规范化词面查询保护(语言.语言节点,严格UTF8字节精确规范化合同节点,词面);
        if (W.状态 == 新词条保护状态::资源失败) throw std::bad_alloc{};
        if (W.状态 != 新词条保护状态::已读取 || !W.信息) return false;
        const auto 名称 = d.名称.读取词条名称候选保护(W.信息->节点);
        if (名称.状态 == N::资源失败) throw std::bad_alloc{};
        if (名称.状态 == N::结构不一致 || 名称.状态 == N::工程未完成)
            throw std::logic_error("cognition name owner could not read candidates");
        if (名称.状态 != N::已找到) return false;
        接收专名读取器 读取(d,*根,停止);
        std::optional<稳定编码> 已有, 名称证明;
        std::vector<基础联合节点快照> 名称保护;
        并保护(名称保护,W.完整保护);
        并保护(名称保护,名称.完整保护);
        for (const auto& 候选 : 名称.候选组) {
            const auto* 普通 = std::get_if<概念名称关系信息>(&候选);
            if (!普通 || !d.存在概念.是存在概念节点(普通->概念节点)) continue;
            const auto 专名 = 读取.读(普通->概念节点,{语言.专名起点,语言.专名终点});
            if (专名.状态 == 语言图专名绑定状态::资源失败) throw std::bad_alloc{};
            if (专名.状态 == 语言图专名绑定状态::前提已变化) return false;
            并保护(名称保护,专名.保护);
            if (专名.状态 != 语言图专名绑定状态::已绑定 || !专名.身份) continue;
            if (已有 && *已有 != 专名.身份->存在节点) return false;
            if (!已有) 名称证明 = 普通->节点;
            已有 = 专名.身份->存在节点;
        }
        if (!已有 || !名称证明 || 停止.stop_requested()) return false;
        if (语言.说话者 != *已有 && d.现实场景.存在属于场景范围(*根,语言.说话者)) return false;

        auto 关联保护=语言.保护;
        并入身份节点保护(关联保护,{*源.事实});
        // 外设关联入口自行取得原消息保护。
        std::erase_if(关联保护,[&](const auto& 项){return 项.结构.节点.编码==键.接收消息节点;});
        const auto 关联 = d.外设.关联源窗身份自述定义(源.消息,场景->来源.确认,语言.定义,std::move(关联保护));
        if (关联 == F::资源失败) throw std::bad_alloc{};
        if (关联 == F::结构不一致) throw std::logic_error("peripheral identity source link publication failed");
        if (关联 != F::已完成) return false;
        const auto 外设 = d.外设.读取消息保护(键.接收消息节点);
        if (外设.状态 == F::资源失败) throw std::bad_alloc{};
        if (外设.状态 != F::已完成 || !外设.消息 || !同消息(*外设.消息,源.消息)
            || 外设.消息->本窗身份自述语言定义 != 语言.定义) return false;

        // 原消息关联为定义新增入向引用，使用关联后重读的身份与来源保护。
        auto 重读 = 读取接收身份语言读据(d,键);
        if (重读.状态 == L::资源失败) throw std::bad_alloc{};
        if (重读.状态 != L::已完成 || !重读.信息 || 重读.信息->定义 != 语言.定义
            || 重读.信息->主语 != 语言.主语 || 重读.信息->专名 != 语言.专名) return false;
        auto 保护 = std::move(重读.信息->保护);
        并保护(保护,外设.完整保护);
        并保护(保护,名称保护);
        并入身份节点保护(保护,{*源.事实});
        结果 = {{ {},场景->场景,语言.说话者,*已有,键.接收消息节点,*源.事实,语言.定义,*名称证明},
            场景->来源,std::move(保护)};
        return true;
    } catch (const 推进中断& 失败) {
        if (失败.状态 == 阶段::资源延后) throw std::bad_alloc{};
        return false;
    }
}

新语言分界调用结果<本窗自述对象对应> 接收需求认知服务::读取本窗自述对象对应(
    const 新接收认知来源键& 键, 稳定编码 内部场景, const 新_世界树类& 世界) const {
    using L = 新语言分界工程状态;
    using F = 新外设事实状态;
    using R = 新接收指代调用状态;
    using B = 基础结构操作状态;
    if (!有效(键.接收消息节点) || !有效(内部场景)
        || 键.原文起点 || !键.原文终点 || !键.根出现路径.empty())
        return {L::输入拒绝};

    const auto& d = 实现_->依赖;
    try {
        const auto 认知 = 世界.读取本窗身份认知(内部场景, 键.接收消息节点);
        if (!认知) return {L::未找到};
        const auto 外设 = d.外设.读取消息保护(键.接收消息节点);
        if (外设.状态 == F::资源失败) return {L::资源失败};
        if (外设.状态 != F::已完成 || !外设.消息
            || 外设.消息->本窗身份自述语言定义 != 认知->语言定义)
            return {L::前提已变化};
        const auto 角色 = d.语言.读取正式消息角色(键.接收消息节点, 新外设消息方向::接收);
        if (角色.状态 == R::资源失败) return {L::资源失败};
        if (角色.状态 != R::已完成 || !角色.信息
            || 角色.信息->内部交互场景 != 内部场景 || 角色.信息->事实 != 认知->原角色
            || 角色.信息->说话者 != 认知->原对端 || !角色.信息->受话者
            || 角色.信息->消息.来源 != 外设.消息->来源
            || 角色.信息->消息.窗口节点 != 外设.消息->窗口节点
            || 角色.信息->消息.场景节点 != 外设.消息->场景节点)
            return {L::前提已变化};


        auto 统一 = 读取接收身份语言读据(d,键);
        if (统一.状态 != L::未找到) {
            if (统一.状态 != L::已完成) return {统一.状态};
            if (!统一.信息 || 统一.信息->定义 != 认知->语言定义
                || 统一.信息->原文材料 != 外设.消息->正文材料节点
                || 统一.信息->说话者 != 认知->原对端 || 统一.信息->受话者 != *角色.信息->受话者
                || 统一.信息->专名 == 认知->已知存在 || 统一.信息->专名 == 认知->原对端)
                return {L::输入拒绝};
            const auto 根 = 世界.获取世界树根场景();
            if (!根) return {L::前提已变化};
            const auto 范围 = d.现实场景.读取指定场景范围保护(*根);
            using S = 新场景范围成员读取状态;
            if (范围.范围.状态 == S::资源失败) return {L::资源失败};
            const auto& 成员=范围.范围.范围成员存在组;
            if (范围.范围.状态 != S::已完成 || std::ranges::find(成员,认知->已知存在)==成员.end())
                return {L::前提已变化};
            auto 保护=std::move(统一.信息->保护);
            并保护(保护,外设.完整保护);
            并保护(保护,范围.完整保护);
            并入身份节点保护(保护,{键.接收消息节点,内部场景,认知->采用节点,认知->原角色,
                认知->原对端,认知->已知存在,认知->名称关系});
            const auto 再读=世界.读取本窗身份认知(内部场景,键.接收消息节点);
            if (!再读 || 再读->采用节点!=认知->采用节点) return {L::前提已变化};
            return {L::已完成,本窗自述对象对应{键.接收消息节点,统一.信息->来源场景,
                认知->语言定义,统一.信息->专名,统一.信息->专名起点,统一.信息->专名终点,内部场景,
                认知->已知存在,认知->采用节点,认知->原角色,std::move(保护)}};
        }

        // 已由原外设消息及历史采用锚定的旧解释，只在独立读回时保留。
        const auto 解释 = d.语言.读取接收语言解释(键, d.语言世界, d.外设);
        if (解释.状态 != L::已完成) return {解释.状态};
        if (!解释.信息 || 解释.信息->解释定义节点 != 认知->语言定义)
            return {L::前提已变化};
        const auto& 内容 = 解释.信息->内容;
        const auto 自述 = [](const auto& 句) {
            return 句.静态结构 && 句.静态结构->操作 == 新语言知识含义操作::身份自述;
        };
        if (std::ranges::count_if(内容.句段组, 自述) != 1) return {L::输入拒绝};
        const auto& 结构 = *std::ranges::find_if(内容.句段组, 自述)->静态结构;
        constexpr auto 目标参数 = 新语言知识参数角色::目标存在;
        if (std::ranges::count(结构.角色组, 目标参数, &接收语言已解释角色::参数) != 1)
            return {L::输入拒绝};
        const auto& 目标 = *std::ranges::find(结构.角色组, 目标参数, &接收语言已解释角色::参数);
        const auto* 对象 = 目标.值 ? std::get_if<语言图引用值>(&*目标.值) : nullptr;
        if (!对象 || 对象->类别 != 新语言知识角色类别::存在 || 对象->来源概念
            || 对象->选用名称关系 || 对象->节点 == 认知->已知存在 || 对象->节点 == 认知->原对端
            || 目标.起始标量 >= 目标.结束标量 || 目标.结束标量 > 键.原文终点)
            return {L::输入拒绝};

        const auto 成员 = d.语言世界.读取接收局部对象组(键.接收消息节点);
        if (成员.状态 == 新来源子场景状态::资源失败) return {L::资源失败};
        if (成员.状态 != 新来源子场景状态::已存在) return {L::前提已变化};
        if (std::ranges::count_if(成员.对象组, [&](const auto& 项) {
            return 项.存在 == 对象->节点 && 项.场景 == 内容.来源场景
                && 项.声明.前置来源 == 内容.前置来源 && 项.声明.构式 == 结构.所用构式
                && 项.声明.起始标量 == 目标.起始标量 && 项.声明.结束标量 == 目标.结束标量;
        }) != 1) return {L::输入拒绝};
        const auto 根 = 世界.获取世界树根场景();
        if (!根 || !d.现实场景.存在属于场景范围(*根, 认知->已知存在))
            return {L::前提已变化};

        std::vector<稳定编码> 节点{键.接收消息节点, 内容.前置来源, 内容.来源场景,
            解释.信息->记录节点, 认知->语言定义, 对象->节点, 内部场景,
            认知->采用节点, 认知->原角色, 认知->原对端, 认知->已知存在, 认知->名称关系};
        std::sort(节点.begin(), 节点.end());
        节点.erase(std::unique(节点.begin(), 节点.end()), 节点.end());
        const auto 批 = 全局基础数据集.查询节点组完整结构(节点);
        if (批.状态 == B::资源失败) return {L::资源失败};
        if (批.状态 != B::已完成 || 批.节点组.size() != 节点.size())
            return {L::前提已变化};
        auto 保护 = 外设.完整保护;
        for (const auto& 项 : 批.节点组) {
            if (!项.快照) return {L::前提已变化};
            并保护(保护, {*项.快照});
        }
        const auto 再读认知 = 世界.读取本窗身份认知(内部场景, 键.接收消息节点);
        const auto 再读解释 = d.语言.读取接收语言解释(键, d.语言世界, d.外设);
        if (再读解释.状态 == L::资源失败) return {L::资源失败};
        if (!再读认知 || 再读认知->采用节点 != 认知->采用节点 || 再读解释.状态 != L::已完成
            || !再读解释.信息 || 再读解释.信息->解释定义节点 != 认知->语言定义
            || 再读解释.信息->记录节点 != 解释.信息->记录节点)
            return {L::前提已变化};
        return {L::已完成, 本窗自述对象对应{键.接收消息节点, 内容.来源场景,
            认知->语言定义, 对象->节点, 目标.起始标量, 目标.结束标量, 内部场景,
            认知->已知存在, 认知->采用节点, 认知->原角色, std::move(保护)}};
    } catch (const 推进中断& 失败) {
        return {失败.状态==阶段::资源延后 ? L::资源失败 : L::前提已变化};
    } catch (const std::bad_alloc&) {
        return {L::资源失败};
    }
}

新语言分界调用结果<std::string> 接收需求认知服务::从正式接收信息成文(
    const 新接收认知来源键& 来源, const 语言图交互上下文& 交互, std::stop_token 停止) const {
    using S = 新语言分界工程状态;
    using A = 基础节点组追加状态;
    if (来源.接收消息节点 != 交互.接收消息M || !有效(交互.说话者H) || !有效(交互.受话者E))
        return {};
    auto& d = 实现_->依赖;
    try {
        检查认知停止(停止);
        std::optional<新前置语言输入定位> 定位;
        {
            std::lock_guard 锁(实现_->锁);
            const auto 进度 = 实现_->进度.find(来源.接收消息节点);
            if (进度 != 实现_->进度.end()) 定位 = 进度->second.定位;
        }
        if (定位 && 定位->来源 != 来源) return {S::输入拒绝};
        std::optional<新原始语言材料引用> 分界范围;
        if (定位 && 定位->正式原文范围) 分界范围 = 新原始语言材料引用{*定位->正式原文范围};
        const auto 组织 = 组织实际认知表达(交互.受话者E, 来源, 分界范围,
            d.语言, d.语言世界, d.外设, d.特征值);
        if (组织.状态 != S::已完成) return {组织.状态};
        if (!组织.信息 || !组织.信息->含义网.所属语言场景)
            throw std::logic_error("cognition organized meaning unavailable");
        const auto& 网 = 组织.信息->含义网;
        const auto 语义 = 读取陈述认知语义(网);
        if (!语义) return {S::未支持};
        const auto& 引文 = 组织.信息->固定原文;
        const auto 模式组 = 读取正式认知模式(d, 组织.信息->语言, 停止);
        const 已读认知模式* 选用 = nullptr;
        for (const auto& 模式 : 模式组) {
            if (模式.语义 != *语义) continue;
            if (选用) return {S::未支持};
            选用 = &模式;
        }
        if (!选用) return {S::未支持};
        auto 正文 = 选用->前段 + 引文 + 选用->后段;
        const auto 正式回读 = 读取正式认知模式(d, 组织.信息->语言, 停止);
        const auto 回读 = 解析正式认知文面(正文, 正式回读);
        if (!回读 || 回读->定义->语义 != *语义 || 回读->定义->模式 != 选用->模式
            || 回读->引文 != 引文) return {S::未支持};
        const auto 含义回读 = 组织实际认知表达(交互.受话者E, 来源, 分界范围,
            d.语言, d.语言世界, d.外设, d.特征值);
        if (含义回读.状态 != S::已完成) return {含义回读.状态};
        if (!含义回读.信息 || 含义回读.信息->接收消息 != 组织.信息->接收消息
            || 含义回读.信息->认知依据 != 组织.信息->认知依据
            || 含义回读.信息->固定原文 != 回读->引文
            || 含义回读.信息->含义网 != 网)
            return {S::前提已变化};
        const auto 核验 = 全局基础数据集.核验联合节点预期(回读->定义->保护);
        if (核验 == A::资源失败) return {S::资源失败};
        if (核验 == A::预期不符 || 核验 == A::节点不存在) return {S::前提已变化};
        if (核验 != A::已完成) throw std::logic_error("cognition speaker evidence invalid");
        检查认知停止(停止);
        return {S::已完成,std::move(正文)};
    } catch (const 推进中断& 中断) {
        if (中断.状态 == 阶段::资源延后) return {S::资源失败};
        if (中断.状态 == 阶段::前提变化) return {S::前提已变化};
        if (中断.状态 == 阶段::停止未完成) return {S::材料未就绪};
        return {S::未支持};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

std::optional<接收需求认知观察> 接收需求认知服务::读取最近观察() const {std::lock_guard g(实现_->锁);return 实现_->最近;}
新语言分界调用结果<现实交互指代材料> 接收需求认知服务::读取现实交互场景指代(
    const 新接收认知来源键& 来源, const 新_世界树类& 世界, 稳定编码 外设场景标识类型,
    std::optional<稳定编码> 预期现实交互场景, std::optional<稳定编码> 篇章采用) const {
    using S = 新语言分界工程状态;
    using C = 新场景操作状态;
    if (!有效(来源.接收消息节点) || !有效(外设场景标识类型)
        || 来源.原文起点 != 0 || !来源.原文终点 || !来源.根出现路径.empty()
        || (预期现实交互场景 && !有效(*预期现实交互场景)) || (篇章采用 && !有效(*篇章采用)))
        return {S::输入拒绝, {}, {}};

    const auto& d = 实现_->依赖;
    try {
        const auto 消息 = d.外设.读取分界消息正文(来源.接收消息节点);
        if (消息.状态 == S::未支持) return {S::输入拒绝, {}, {}};
        if (消息.状态 != S::已完成) return {消息.状态, {}, {}};
        if (!消息.消息) throw std::logic_error("interaction reference source missing");
        const auto 副本 = 世界.查找现实交互场景(消息.消息->场景节点, 外设场景标识类型);
        if (副本.状态 == C::资源失败) return {S::资源失败, {}, {}};
        if (副本.状态 == C::存在不存在) return {S::材料未就绪, {}, {}};
        if (副本.状态 == C::入口拒绝) return {S::未初始化, {}, {}};
        if (副本.状态 != C::无变化 || !副本.存在节点)
            throw std::logic_error("interaction reference window mapping inconsistent");
        const auto 现实场景 = d.现实场景.查询所属场景(*副本.存在节点);
        if (!现实场景) return {S::材料未就绪, {}, {}};
        if (预期现实交互场景 && 预期现实交互场景 != 现实场景)
            return {S::输入拒绝, {}, {}};

        const auto 解释 = d.语言.读取接收语言解释(来源, d.语言世界, d.外设);
        if (解释.状态 == S::未找到) return {S::材料未就绪, {}, {}};
        if (解释.状态 != S::已完成) return {解释.状态, {}, {}};
        if (!解释.信息) throw std::logic_error("interaction reference explanation missing");
        const auto 现实根 = 世界.获取世界树根场景();
        if (!现实根) return {S::未初始化, {}, {}};
        const auto 属于现实世界 = [&](const 新绑定指称& 目标) {
            return 目标.类别 == 新指称类别::存在
                && d.现实场景.存在属于场景范围(*现实根, 目标.节点);
        };

        现实交互指代材料 材料{*现实场景, 来源.接收消息节点, 解释.信息->内容.来源场景, 篇章采用, {}};
        using T = 新接收指代调用状态;
        const auto 类型化 = 篇章采用
            ? d.语言.读取指定接收指代采用(来源, *篇章采用, d.语言世界, d.外设)
            : d.语言.读取当前接收指代关系组(来源, d.语言世界, d.外设);
        if (类型化.状态 != T::未找到) {
            材料.类型化读回状态 = 类型化.状态;
            if (类型化.状态 != T::已完成) return {S::未支持, std::move(材料), {}};
            if (!类型化.信息) throw std::logic_error("typed interaction reference missing");
            for (const auto& 项 : *类型化.信息) {
                现实交互指代项 指代{项.特征, {},
                    std::pair{项.出现.范围.起始标量, 项.出现.范围.结束标量},
                    项.解释定义, 项.采用内容项, false, 项.值, 项.出现.作用域, 项.原词面};
                if (项.值) {
                    if (const auto* 直接 = std::get_if<新接收指代直接目标>(&*项.值)) {
                        if (const auto* 目标 = std::get_if<新绑定指称>(直接)) {
                            指代.目标 = *目标;
                            指代.已确认现实目标 = 属于现实世界(*目标);
                        }
                    }
                }
                材料.指代组.push_back(std::move(指代));
            }
            return {S::已完成, std::move(材料), {}};
        }
        if (篇章采用) {
            const auto& 已采用 = 解释.信息->篇章采用;
            if (!已采用 || 已采用->节点 != *篇章采用) return {S::未找到, {}, {}};
            材料.指代组.reserve(已采用->指代目标组.size());
            for (const auto& 项 : 已采用->指代目标组) {
                材料.指代组.push_back({项.实例, 项.采用时目标, {}, {}, 项.内容项,
                    属于现实世界(项.采用时目标)});
            }
        } else {
            const auto 实例组 = d.语言.读取接收指代实例组(来源, d.语言世界, d.外设);
            if (实例组.状态 != S::已完成) return {实例组.状态, {}, {}};
            if (!实例组.信息) throw std::logic_error("interaction reference instances missing");
            材料.指代组.reserve(实例组.信息->size());
            for (const auto& 项 : *实例组.信息) {
                if (!项.当前适用) continue;
                现实交互指代项 指代{项.节点, {},
                    std::pair{项.出现.起始标量, 项.出现.结束标量},
                    项.当前依据.value_or(项.解释定义)};
                if (项.当前目标) {
                    指代.目标 = 新绑定指称{新指称类别::存在, *项.当前目标};
                    指代.已确认现实目标 = 属于现实世界(*指代.目标);
                }
                材料.指代组.push_back(std::move(指代));
            }
        }
        return {S::已完成, std::move(材料), {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
}

void 接收需求认知服务::设置交互者特征类型(稳定编码 t) noexcept {
    if(!有效(t))工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"设置交互者特征类型",L"装配给出的交互者特征类型无效。");
    std::lock_guard g(实现_->锁);实现_->交互者特征类型=t;
}

接收行动请求交接确认状态 接收需求认知服务::确认行动请求已交接(
    const 新行动请求承接来源& source) noexcept {
    using S=接收行动请求交接确认状态;
    if(!有效(source.需求来源.键.接收消息节点))return S::输入拒绝;
    try {
        std::lock_guard g(实现_->锁);
        const auto it=实现_->进度.find(source.需求来源.键.接收消息节点);
        if(it==实现_->进度.end()||it->second.观察.阶段!=阶段::已读回行动请求)return S::输入拒绝;
        auto& work=it->second;const auto& out=work.观察;
        if(out.M!=source.需求来源.键.接收消息节点||out.U!=source.需求来源.采用含义节点
            ||out.D!=source.被认知需求节点||out.H!=source.来源人类节点
            ||out.受请求者!=source.受请求者节点||out.需求来源!=std::optional{source.需求来源.键})
            return S::来源冲突;
        if(work.行动请求已交接)return S::精确重复;
        work.行动请求已交接=true;work.观察.待交接请求.reset();
        if(实现_->最近&&实现_->最近->M==out.M)实现_->最近->待交接请求.reset();
        return S::已确认;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(const std::length_error&){return S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认行动请求交接",L"认知请求交接进度不变量异常。");}
}

接收行动请求交接确认状态 接收需求认知服务::确认前置输入已接纳(const 新前置语言输入定位& p) noexcept {
    using S=接收行动请求交接确认状态;using P=实现::前置阶段;
    try {
        std::lock_guard g(实现_->锁);
        const auto i=实现_->进度.find(p.来源.接收消息节点);
        if(i==实现_->进度.end()||!i->second.定位)return S::输入拒绝;
        auto& w=i->second;
        if(w.定位!=std::optional{p})return S::来源冲突;
        const auto c=实现_->会话组.find(p.公开宿主会话);
        if(c==实现_->会话组.end()||c->second.封存||w.前置==P::已停用)return S::输入拒绝;
        // 来源人类为该消息的说话者（当前交互者），已随定位相等核对。
        if(c->second.语境.已绑定自我!=std::optional{p.自我存在节点}
            ||c->second.语境.语言!=p.语言节点||c->second.语境.现实根!=p.现实根场景)return S::来源冲突;
        if(w.前置==P::待筹办||w.前置==P::具名等待||w.前置==P::待正式词段解释
            ||w.前置==P::待重入||w.前置==P::转换已停用)return S::精确重复;
        if(w.前置!=P::待接纳||w.观察.U||w.观察.D)return S::输入拒绝;
        w.已确认结果.reset();
        w.前置=P::待筹办;w.观察.待交接前置输入.reset();
        if(实现_->最近&&实现_->最近->M==w.观察.M)实现_->最近=w.观察;
        return S::已确认;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认前置输入接纳",L"原M输入接纳不变量异常");}
}
接收行动请求交接确认状态 接收需求认知服务::确认前置输入已筹办(const 新任务前置语言输入结果& r) noexcept {
    using S=接收行动请求交接确认状态;using P=实现::前置阶段;using R=新前置语言读取状态;
    try {
        if((r.状态==R::已读取)!=r.材料.has_value()
            ||(r.材料&&(r.材料->定位!=r.原请求.输入||(!r.材料->可重入原认知&&r.材料->缺口组.empty()))))
            throw std::logic_error("preunderstanding result payload invalid");
        std::lock_guard g(实现_->锁);const auto& p=r.原请求.输入;
        const auto i=实现_->进度.find(p.来源.接收消息节点);
        if(i==实现_->进度.end()||!i->second.定位)return S::输入拒绝;
        auto& w=i->second;if(w.定位!=std::optional{p})return S::来源冲突;
        if(w.已确认结果&&*w.已确认结果==r&&w.前置!=P::待筹办)return S::精确重复;
        if(w.已确认结果&&w.前置!=P::待筹办)return S::来源冲突;
        const auto c=实现_->会话组.find(p.公开宿主会话);
        if(c==实现_->会话组.end()||c->second.封存||w.前置==P::已停用){w.前置=P::已停用;return S::输入拒绝;}
        if(w.前置!=P::待筹办||w.观察.U||w.观察.D)return S::输入拒绝;
        w.已确认结果=r;w.观察.待交接前置输入.reset();
        switch(r.状态) {
        case R::已读取:
            w.观察.前置输入等待材料=r.材料;
            w.前置=P::具名等待;
            if(r.材料->可重入原认知)
                w.前置=r.材料->正式词条准入 ? P::待正式词段解释 : P::待重入;
            w.观察.阶段=阶段::前置输入治理等待;w.终结=false;break;
        case R::转换已停用:
            w.前置=P::转换已停用;
            w.观察.阶段=阶段::转换已停用;
            w.观察.原因="前置语言转换已停用，保留同源请求和材料";
            break;
        case R::前提已变化:case R::停止取消:
            w.前置=P::待接纳;w.观察.待交接前置输入=p;w.观察.阶段=阶段::前置输入待治理;break;
        case R::来源停用:case R::输入不适用:w.前置=P::已停用;break;
        case R::资源失败:throw std::logic_error("preunderstanding resource failure requires engineering handling");
        default:throw std::logic_error("unknown preunderstanding result state");
        }
        w.下次=std::chrono::steady_clock::now();实现_->最近=w.观察;return S::已确认;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认前置输入筹办",L"实际筹办结果或进度不变量异常");}
}
std::optional<新前置有效分界目标> 接收需求认知服务::实现::读取当前分界缺口(
    const 新前置语言输入材料& 材料) const {
    using R=新语言分界工程状态;
    using F=新特征完整读取状态;
    const auto& 定位=材料.定位;
    if(材料.可重入原认知 || !定位.正式原文范围 ||
        std::none_of(材料.缺口组.begin(),材料.缺口组.end(),[](const auto& 项){
            return 项.种类==新前置语言缺口种类::角色原文待确认;
        })) return {};
    const auto 范围=依赖.语言.读取材料范围特征(*定位.正式原文范围);
    if(范围.状态==R::资源失败)资源();
    if(范围.状态==R::前提已变化 || 范围.状态==R::材料未就绪 || 范围.状态==R::未找到)漂移();
    if(范围.状态!=R::已完成 || !范围.信息)throw std::logic_error("formal segmentation range unavailable");
    const auto& 正式=范围.信息->范围;
    if(正式.定位.前置来源节点!=定位.前置来源节点 || 正式.定位.语言节点!=定位.语言节点
        || 正式.定位.起始标量!=定位.来源.原文起点 || 正式.定位.结束标量!=定位.来源.原文终点)
        throw std::logic_error("segmentation range does not belong to the original input");
    constexpr auto 槽=static_cast<std::size_t>(新语言范围特征种类::有效分界结果);
    const auto 特征=依赖.特征.读取特征完整保护(正式.特征节点组[槽]);
    if(特征.状态==F::资源失败)资源();
    if(特征.状态==F::前提已变化 || 特征.状态==F::特征不存在)漂移();
    if(特征.状态!=F::已读取 || !特征.信息 || 特征.信息->特征类型根!=范围.信息->特征类型组[槽])
        throw std::logic_error("formal segmentation result feature unreadable");
    if(特征.信息->特征.当前值)return {};
    return 新前置有效分界目标{正式.节点,特征.信息->特征类型根,正式.特征节点组[槽]};
}

新前置语言输入读取结果 接收需求认知服务::实现::读取前置材料内部(
    const 新前置语言输入定位& p,bool 使用正式准入,std::stop_token stop) {
    using R=新前置语言读取状态;
    auto& d=依赖;检查认知停止(stop);
    const auto pre=d.语言.读取前置来源(p.来源,d.外设);
    if(pre.状态==新语言分界工程状态::资源失败)资源();
    if(pre.状态==新语言分界工程状态::前提已变化)漂移();
    if(pre.状态!=新语言分界工程状态::已完成||!pre.信息)throw std::logic_error("retained input source unreadable");
    if(pre.信息->节点!=p.前置来源节点||pre.信息->固定文本材料!=p.固定文本材料||pre.信息->来源!=p.来源)
        return {R::输入不适用,{}};
    const auto m=d.外设.读取消息保护(p.来源.接收消息节点);
    if(m.状态==新外设事实状态::资源失败)资源();
    if(m.状态!=新外设事实状态::已完成||!m.消息)漂移();
    if(m.消息->来源.公开宿主会话!=p.公开宿主会话||m.消息->正文材料节点!=p.固定文本材料
        ||m.消息->UTF8正文!=pre.信息->固定UTF8原文)return {R::输入不适用,{}};
    using S = 新接收指代调用状态;
    const auto 角色 = d.语言.读取正式消息角色(p.来源.接收消息节点,新外设消息方向::接收);
    if (角色.状态 == S::资源失败) 资源();
    if (角色.状态 == S::前提已变化) 漂移();
    if (角色.状态 != S::已完成 || !角色.信息) throw std::logic_error("retained formal role unavailable");
    if (角色.信息->说话者 != p.来源人类节点 || 角色.信息->受话者 != p.自我存在节点)
        return {R::输入不适用,{}};
    if (使用正式准入) {
        if (!p.正式原文范围) throw std::logic_error("admitted input missing formal range");
        const auto 准入读回 = d.语言.读取当前接收词条准入(*p.正式原文范围, p.前置来源节点);
        using A = 新语言分界工程状态;
        switch (准入读回.状态) {
        case A::已完成: break;
        case A::资源失败: 资源();
        case A::未找到:
        case A::未初始化:
        case A::材料未就绪:
        case A::前提已变化: 漂移();
        default: throw std::logic_error("admitted input read rejected");
        }
        if (!准入读回.信息 || !std::holds_alternative<新语言词条准入定义>(准入读回.信息->定义))
            throw std::logic_error("admitted input missing word attachment");
    }
    检查认知停止(stop);
    return {R::转换已停用,{}};
}
新前置语言输入读取结果 接收需求认知服务::读取前置语言输入材料(const 新前置语言输入定位& p,std::stop_token stop) const {
    using R=新前置语言读取状态;using P=实现::前置阶段;
    try {
        bool 使用正式准入 = false;
        const auto 核工作=[&]() -> R {
            std::lock_guard g(实现_->锁);const auto c=实现_->会话组.find(p.公开宿主会话);
            if(c==实现_->会话组.end()||c->second.封存)return R::来源停用;
            if(c->second.语境.已绑定自我!=std::optional{p.自我存在节点}
                ||c->second.语境.语言!=p.语言节点||c->second.语境.现实根!=p.现实根场景)return R::输入不适用;
            const auto i=实现_->进度.find(p.来源.接收消息节点);
            if(i==实现_->进度.end()||i->second.定位!=std::optional{p}||i->second.观察.U||i->second.观察.D)return R::输入不适用;
            if(i->second.前置==P::已停用)return R::来源停用;
            if(i->second.前置==P::转换已停用)return R::转换已停用;
            使用正式准入 = i->second.观察.词条准入.has_value();
            return i->second.前置==P::待筹办 ? R::已读取 : R::前提已变化;
        };
        if(stop.stop_requested())return {R::停止取消,{}};
        const auto before=核工作();if(before!=R::已读取)return {before,{}};
        auto out=实现_->读取前置材料内部(p,使用正式准入,stop);
        const auto after=核工作();if(after!=R::已读取)return {after,{}};
        return out;
    }catch(const 推进中断& e){return {e.状态==阶段::停止未完成 ? R::停止取消 : e.状态==阶段::资源延后 ? R::资源失败 : R::前提已变化,{}};}
    catch(const std::bad_alloc&){return {R::资源失败,{}};}
    catch(const std::length_error&){return {R::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取前置输入材料",L"只读材料来源或内部结构不变量异常");}
}

新前置语言输入读取结果 接收需求认知服务::复读已筹办分界缺口(
    const 新前置语言输入材料& 材料,std::stop_token stop) const {
    using R=新前置语言读取状态;
    try {
        if(stop.stop_requested())return {R::停止取消,{}};
        const auto& p=材料.定位;
        const auto 读取工作状态=[&] {
            std::lock_guard 锁(实现_->锁);
            const auto c=实现_->会话组.find(p.公开宿主会话);
            if(c==实现_->会话组.end() || c->second.封存)return R::来源停用;
            const auto w=实现_->进度.find(p.来源.接收消息节点);
            if(!材料.有效分界缺口 || w==实现_->进度.end() || !w->second.已确认结果
                || !w->second.已确认结果->材料 || *w->second.已确认结果->材料!=材料)return R::输入不适用;
            if(w->second.前置==实现::前置阶段::已停用)return R::来源停用;
            if(w->second.前置==实现::前置阶段::转换已停用)return R::转换已停用;
            if(w->second.前置!=实现::前置阶段::具名等待)return R::输入不适用;
            return R::已读取;
        };
        const auto 前=读取工作状态();
        if(前!=R::已读取)return {前,{}};
        auto 当前=实现_->读取前置材料内部(p,false,stop);
        const auto 后=读取工作状态();
        return 后==R::已读取 ? std::move(当前) : 新前置语言输入读取结果{后,{}};
    }catch(const 推进中断& e){return {e.状态==阶段::资源延后 ? R::资源失败 : R::前提已变化,{}};}
    catch(const std::bad_alloc&){return {R::资源失败,{}};}
    catch(const std::length_error&){return {R::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复读已筹办分界缺口",L"已确认的原M与分界范围无法读回");}
}

void 接收需求认知服务::提交场景期望值询问(const 新接收认知来源键& 键,
    const 新值陈述信息& 条目,稳定编码 自我,std::stop_token stop) {
    using P=新语言知识参数角色;
    using C=特征概念规则状态;
    auto& d=实现_->依赖;
    if(stop.stop_requested() || !条目.说话者调整需求 || 条目.期望值答复
        || 条目.内容.来源消息!=键.接收消息节点) return;
    const auto& 依据=*条目.说话者调整需求;
    const auto 角色=d.语言.读取正式消息角色(键.接收消息节点,新外设消息方向::接收);
    if(!角色.信息 || 角色.信息->事实!=依据.原消息角色事实
        || 角色.信息->内部交互场景!=依据.内部交互场景
        || 角色.信息->说话者!=条目.内容.说话者 || 角色.信息->受话者!=自我) return;
    const auto& 源=角色.信息->消息;
    const auto 窗口=d.外设.读取对话框来源(源.窗口节点);
    if(!窗口 || 窗口->定位.场景节点!=源.场景节点 || 窗口->公开宿主会话!=源.来源.公开宿主会话
        || 窗口->对话框标识!=源.来源.对话框标识) return;

    const auto 当前=d.语言.读取接收语言解释(键,d.语言世界,d.外设);
    if(!当前.信息 || 当前.信息->解释定义节点!=依据.解释定义
        || 条目.内容.原文起点<0 || 条目.内容.原文终点<=条目.内容.原文起点) return;
    const auto 起点=static_cast<std::uint64_t>(条目.内容.原文起点);
    const auto 终点=static_cast<std::uint64_t>(条目.内容.原文终点);
    const auto& 句组=当前.信息->内容.句段组;
    const auto 是原需求句=[&](const auto& 句) {
        return 句.起始标量==起点 && 句.结束标量==终点 && 句.静态结构
            && 句.静态结构->操作==新语言知识含义操作::需求描述;
    };
    if(std::ranges::count_if(句组,是原需求句)!=1) return;
    const auto 需求句=std::ranges::find_if(句组,是原需求句);
    const auto& 结构=*需求句->静态结构;
    const auto 原文=语言场景转换内部::解码语言场景原文(源.UTF8正文);
    if(!原文) return;
    const auto 词面=[&](P 参数,std::optional<稳定编码> 节点) -> std::string {
        const auto R=std::ranges::find(结构.角色组,参数,&接收语言已解释角色::参数);
        if(R==结构.角色组.end() || R->起始标量>=R->结束标量
            || R->起始标量<起点 || R->结束标量>终点) return {};
        const auto* 引用=R->值 ? std::get_if<语言图引用值>(&*R->值) : nullptr;
        if(节点 ? (!引用 || 引用->节点!=*节点) : R->值.has_value()) return {};
        return 语言场景转换内部::读取语言场景原文范围(*原文,
            {static_cast<std::size_t>(R->起始标量),static_cast<std::size_t>(R->结束标量)});
    };
    const auto 概念=d.特征概念.按节点读取待完善特征概念(依据.目标特征概念);
    if(概念.状态==C::资源失败) 资源();
    if(!概念.信息 || !概念.信息->I64声明上位 || !概念.节点快照) return;
    const auto 父=*概念.信息->I64声明上位;
    const auto 类型=d.特征概念.读取特征概念定义保护(父);
    if(类型.状态==基础结构操作状态::资源失败) 资源();
    if(!类型.信息 || 类型.前提已变化 || 类型.信息->定义.材料类型!=特征概念材料物理类型::I64标量
        || !类型.信息->定义.单位) return;
    const auto 单位=*类型.信息->定义.单位;
    const auto 目标=条目.内容.目标存在.value_or(稳定编码{});
    const auto 目标词面=词面(P::目标存在,条目.内容.目标存在);
    const auto 特征词面=词面(P::特征类型,依据.目标特征概念);
    if(目标词面.empty() || 特征词面.empty()) return;
    const auto 目标角色=std::ranges::find(结构.角色组,P::目标存在,&接收语言已解释角色::参数);
    const auto 特征角色=std::ranges::find(结构.角色组,P::特征类型,&接收语言已解释角色::参数);
    const bool 后段=起点!=键.原文起点 || 终点!=键.原文终点;
    const bool 容器限定=目标角色->结束标量+1==特征角色->起始标量
        && 语言场景转换内部::读取语言场景原文范围(*原文,
            {static_cast<std::size_t>(目标角色->结束标量),static_cast<std::size_t>(特征角色->起始标量)})=="中";
    if(后段 && !容器限定) return;
    if(!有效(目标) && (!容器限定 || !后段 || 句组.size()!=2 || &*需求句!=&句组.back()
        || !句组.front().静态结构
        || 句组.front().静态结构->操作!=新语言知识含义操作::身份自述)) return;
    if (!容器限定 && 有效(目标))
        采用场景需求局部目标(d,*角色.信息,条目,*目标角色,stop);
    const auto 来源=条目.陈述节点;
    if(const auto 已有=d.语言.按出站来源读取问题(来源)){
        const auto 出站=d.语言.读取出站具体表达(来源);
        if(!出站 || 已有->定义.场景需求!=来源 || 已有->定义.交互者!=条目.内容.说话者)
            throw std::logic_error("scene question replay conflicts with original source");
        const auto 入列=d.外设.提交输出({窗口->定位,出站->候选话语原文,{},{},已有->问题节点});
        if(入列.状态==新外设输出队列状态::资源失败) 资源();
        if(入列.状态==新外设输出队列状态::目标不符) throw std::logic_error("scene question transport conflict");
        return;
    }
    const auto 场景=d.语言世界.建立或取得出站来源场景(来源);
    if(场景.状态==新来源子场景状态::资源失败) 资源();
    if(!场景.信息) return;
    正式表达需求 表达;
    表达.表达对象=正式表达场景期望值{来源,目标,依据.目标特征概念,父,
        目标词面,特征词面,容器限定};
    表达.说话者={新指称类别::存在,自我,{}};
    表达.受话者={新指称类别::存在,条目.内容.说话者,{}};
    const auto 成文=组织场景期望值询问(表达,d.语言);
    if(!成文 || stop.stop_requested()) return;
    const auto 已存=d.语言.读取出站具体表达(来源);
    if(!已存){
        auto 保护=类型.预期节点组;
        保护.push_back(*概念.节点快照);
        for(const auto 节点:{有效(目标) ? 目标 : 来源,单位}) {
            const auto 查询=全局基础数据集.查询节点组完整结构({节点});
            if(查询.状态==基础结构操作状态::资源失败) 资源();
            if(查询.节点组.size()!=1 || !查询.节点组.front().快照) return;
            保护.push_back(*查询.节点组.front().快照);
        }
        const 新出站整数所求规格 规格{目标,父,单位,依据.目标特征概念,概念.信息->采用来源,0,0,{},来源};
        const auto 定义来源=全局基础数据集.查询节点组完整结构({规格.规范来源});
        if(定义来源.状态==基础结构操作状态::资源失败) 资源();
        if(定义来源.节点组.size()!=1 || !定义来源.节点组.front().快照) return;
        保护.push_back(*定义来源.节点组.front().快照);
        if(!d.语言.建立或取得出站具体表达(场景.信息->场景节点,成文->含义网,
            成文->所用组织知识,成文->正文,来源,{},规格,保护)) return;
    }
    const auto 时间=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
    if(!时间.成功()) throw std::logic_error("scene question UTC unavailable");
    新语言问题定义 定义;
    定义.出站来源场景=场景.信息->场景节点;
    定义.出站来源=来源;
    定义.交互场景=源.场景节点;
    定义.交互者=条目.内容.说话者;
    定义.主体=条目.内容.说话者;
    定义.被问栏=依据.目标特征概念;
    定义.提问时刻=时间.证据->UTC纳秒;
    定义.被问种类=新问题被问种类::场景期望值;
    定义.场景需求=来源;
    const auto Q=d.语言.建立或取得出站问题(定义);
    if(!Q.问题节点 || stop.stop_requested()) return;
    const auto 入列=d.外设.提交输出({窗口->定位,成文->正文,{},{},Q.问题节点});
    if(入列.状态==新外设输出队列状态::资源失败) 资源();
    if(入列.状态==新外设输出队列状态::目标不符) throw std::logic_error("scene question transport conflict");
}

std::optional<接收需求认知观察> 接收需求认知服务::推进一次(std::stop_token stop){
    auto& impl=*实现_;auto& d=impl.依赖;
    std::optional<稳定编码> 本次消息;
    const char* 步骤="读取正式接收记录";
    const auto 保存观察=[&](const 接收需求认知观察& out){
        std::lock_guard g(impl.锁);impl.最近=out;
        try{
            std::wostringstream t;
            t<<L"M="<<out.M.值<<L"；阶段="<<static_cast<unsigned>(out.阶段)
             <<L"；U="<<(out.U?out.U->值:0)<<L"；D="<<(out.D?out.D->值:0)
             <<L"；原因字节="<<out.原因.size();
            (void)调试日志<调试切片::RECEIVED_DEMAND_SCHED>(L"接收需求认知",L"推进一次观察",t.str());
        }catch(...){}
    };
    try {
    if(stop.stop_requested()) {
        std::lock_guard g(impl.锁);
        for(auto& [M,项]:impl.进度)if(项.定位) {
            项.前置=实现::前置阶段::已停用;项.观察.待交接前置输入.reset();
        }
        return {};
    }
    const auto now=std::chrono::steady_clock::now();
    const auto 已到处理时间 = [&](const 实现::调度& 工作) {
        if (工作.前置 == 实现::前置阶段::待筹办 || 工作.前置 == 实现::前置阶段::已停用
            || 工作.前置 == 实现::前置阶段::转换已停用 || 工作.下次 > now)
            return false;
        if (工作.前置 == 实现::前置阶段::具名等待)
            return impl.分界询问配置 && !工作.观察.词条准入 && 工作.观察.前置输入等待材料
                && 工作.观察.前置输入等待材料->有效分界缺口;
        return !工作.终结 || (工作.观察.阶段 == 阶段::已读回行动请求 && !工作.行动请求已交接);
    };
    const auto 会话仍活跃_已加锁 = [&](std::string_view 会话) {
        const auto it=impl.会话组.find(会话);
        return it!=impl.会话组.end()&&!it->second.封存;
    };
    std::vector<std::string> 活跃会话;
    std::vector<稳定编码> 续办消息;
    std::optional<实现::接收来源顺序> 上次;
    {
        std::lock_guard 锁(impl.锁);
        for (const auto& [键, 会话] : impl.会话组)
            if (!会话.封存) 活跃会话.push_back(键);
        for (const auto& [M, 工作] : impl.进度)
            if (已到处理时间(工作) && 会话仍活跃_已加锁(工作.公开宿主会话)) 续办消息.push_back(M);
        上次=impl.上次;
    }
    if (活跃会话.empty()) return {};
    const auto records=d.外设.读取场景当前及指定接收记录(活跃会话, 续办消息);
    if(records.状态==新外设事实状态::资源失败){
        接收需求认知观察 out{{},{},{},{},{},阶段::资源延后,"接收记录完整读取资源未完成"};
        保存观察(out);return out;
    }
    if(records.状态!=新外设事实状态::已完成)throw std::logic_error("scene inbound record enumeration failed");
    if(stop.stop_requested())return {};
    const 新外设消息信息* chosen=nullptr;
    // 公平轮转，不让单条反复前提变化阻挡后续真实M。
    const auto 会话仍活跃=[&](const auto& m){
        std::lock_guard g(impl.锁);return 会话仍活跃_已加锁(m.来源.公开宿主会话);};
    const auto 来源顺序 = [](const 新外设消息信息& m) {
        return std::tie(m.来源.公开宿主会话,m.来源.对话框标识,m.来源.来源序号,m.消息节点);
    };
    std::size_t start=0;
    if (上次) {
        const auto 下一=std::upper_bound(records.消息组.begin(),records.消息组.end(),*上次,
            [&](const auto& 上次顺序,const auto& m){return 上次顺序<来源顺序(m);});
        start=static_cast<std::size_t>(下一-records.消息组.begin());
    }
    实现::调度 work;
    std::optional<接收分界询问配置> 分界配置;
    {
        std::lock_guard 锁(impl.锁);
        for (std::size_t i=0; i<records.消息组.size(); ++i) {
            const auto& m=records.消息组[(start+i)%records.消息组.size()];
            if (!会话仍活跃_已加锁(m.来源.公开宿主会话)) continue;
            auto it=impl.进度.find(m.消息节点);
            if (it!=impl.进度.end() && !已到处理时间(it->second)) continue;
            if (it==impl.进度.end()) {
                实现::调度 初始;
                初始.公开宿主会话=m.来源.公开宿主会话;
                it=impl.进度.emplace(m.消息节点,std::move(初始)).first;
            }
            chosen=&m;
            impl.上次=实现::接收来源顺序(来源顺序(m));
            work=it->second;
            分界配置=impl.分界询问配置;
            break;
        }
    }
    if(!chosen){
        try{std::wostringstream t;t<<L"接收候选条数="<<records.消息组.size()<<L"；本拍无合格M";
            (void)调试日志<调试切片::RECEIVED_DEMAND_SCHED>(L"接收需求认知",L"推进一次",t.str());}catch(...){}
        return {};}
    const auto& m=*chosen;本次消息=m.消息节点;
    const auto 原阶段=work.前置;const auto 原定位=work.定位;const auto 原交接=work.行动请求已交接;
    const auto 提交进度=[&]() {
        std::lock_guard g(impl.锁);auto& actual=impl.进度.at(m.消息节点);
        if(actual.前置!=原阶段||actual.定位!=原定位||actual.行动请求已交接!=原交接)return false;
        const auto c=impl.会话组.find(m.来源.公开宿主会话);
        if(c!=impl.会话组.end()&&c->second.封存){actual.前置=实现::前置阶段::已停用;actual.观察.待交接前置输入.reset();return false;}
        actual=work;return true;
    };
    auto out=work.观察;out.M=m.消息节点;
    if (work.前置 == 实现::前置阶段::待接纳) {
        using S = 新语言分界工程状态;
        using P = 实现::前置阶段;
        if (!work.定位) throw std::logic_error("preunderstanding handoff lacks source");
        if (stop.stop_requested() || !会话仍活跃(m)) return {};
        if (!work.定位->正式原文范围) {
            步骤 = "建立或取得接收原文范围";
            const auto& p = *work.定位;
            const auto 范围 = d.语言世界.建立或取得接收原文范围(d.语言, p.来源, p.前置来源节点, p.语言节点);
            out.阶段 = 阶段::前置输入治理等待;
            out.原因 = "等待原文范围与实际特征就绪";
            switch (范围.状态) {
            case S::已完成:
                if (!范围.信息) throw std::logic_error("received range success without information");
                work.定位->正式原文范围 = 范围.信息->节点;
                break;
            case S::未找到:
                work.前置 = P::待重入;
                out.原因 = "原文范围来源未找到，重新读取原消息";
                break;
            case S::资源失败:
                out.阶段 = 阶段::资源延后;
                out.原因 = "原文范围建立资源未完成";
                break;
            case S::未初始化:
            case S::材料未就绪:
            case S::前提已变化:
                break;
            case S::输入拒绝:
            case S::未支持:
                (void)记录逻辑错误日志(L"接收需求认知", L"建立或取得接收原文范围", L"正式前置输入的范围定位被拒绝。");
                work.前置 = P::已停用;
                work.终结 = true;
                out.阶段 = 阶段::非支持输入;
                out.原因 = "正式前置输入的范围定位被拒绝";
                break;
            }
        }
        out.待交接前置输入.reset();
        if (out.词条准入) {
            out.阶段 = 阶段::前置输入待治理;
            out.原因 = "按同源正式词段提交当前普通内容词名称缺口";
            out.待交接前置输入 = work.定位;
        } else if (work.定位->正式原文范围) {
            步骤 = "采用接收分词候选";
            const auto& p = *work.定位;
            const auto 候选 = d.语言世界.采用接收分词候选(
                d.语言, *p.正式原文范围, p.前置来源节点, d.特征值, d.词, stop);
            out.阶段 = 阶段::前置输入治理等待;
            out.原因 = "等待同源分词候选材料";
            switch (候选.状态) {
            case S::已完成:
                if (!候选.信息) throw std::logic_error("received lexical candidate adoption missing");
                out.阶段 = 阶段::前置输入待治理;
                out.原因 = "已按原文来源采用分词候选，等待前置材料交接";
                out.待交接前置输入 = work.定位;
                break;
            case S::未找到:
                work.定位->正式原文范围.reset();
                break;
            case S::资源失败:
                out.阶段 = 阶段::资源延后;
                out.原因 = "原文分词候选资源未完成";
                break;
            case S::未初始化:
            case S::材料未就绪:
            case S::前提已变化:
                break;
            case S::输入拒绝:
            case S::未支持:
                work.前置 = P::已停用;
                work.终结 = true;
                out.阶段 = 阶段::非支持输入;
                out.原因 = "同源分词候选材料无法采用";
                break;
            }
        }
        work.观察 = out;
        work.下次 = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
        if (stop.stop_requested() || !提交进度()) return {};
        保存观察(out);
        return out;
    }
    if(work.前置==实现::前置阶段::具名等待 && 分界配置 && out.前置输入等待材料
        && out.前置输入等待材料->有效分界缺口) {
        const auto& 材料=*out.前置输入等待材料;
        using S=正式信息参数读取状态;
        try {
            if(stop.stop_requested()||!会话仍活跃(m))return {};
            using 准入状态 = 新语言分界工程状态;
            const auto& 定位 = 材料.定位;
            const auto 准入 = d.语言世界.采用接收词条准入(d.语言, 材料.有效分界缺口->范围,
                定位.前置来源节点, d.特征值, d.词, stop);
            if (准入.状态 == 准入状态::已完成) {
                if (!准入.信息) throw std::logic_error("source admission readback missing");
                work.分界询问已收束 = true;
                work.前置 = 实现::前置阶段::待正式词段解释;
                work.终结 = false;
                out.词条准入 = 接收词条准入证据{定位.来源, 定位.前置来源节点,
                    准入.信息->所属范围, 准入.信息->节点};
                out.原因 = "原消息已读回同范围的正式词条准入，待按正式词段解释";
            } else if (准入.状态 == 准入状态::资源失败) {
                资源();
            } else if (准入.状态 == 准入状态::输入拒绝 || 准入.状态 == 准入状态::未支持) {
                throw std::logic_error("formal reception admission source rejected");
            }
            if (!work.分界询问已收束 && 准入.状态 == 准入状态::未找到) {
                if(const auto 缺口=impl.读取当前分界缺口(材料)) {
                    const auto 取材=分界配置->取材->读取正式信息参数保护(缺口->范围,分界配置->材料范围概念);
                    if(取材.状态==S::资源失败)资源();
                    if(取材.状态==S::已读取&&取材.信息) {
                        const auto& 字段=取材.信息->直接内容组;
                        const auto 已知=[&](稳定编码 类型){
                            return std::any_of(字段.begin(),字段.end(),[&](const auto& 项){
                                return 项.特征类型==类型&&项.内容.状态==正式内容值状态::已知;
                            });
                        };
                        if(已知(分界配置->依据类型)||已知(分界配置->有效分界类型)) {
                            work.分界询问已收束=true;
                        } else if(已知(分界配置->候选类型)) {
                            work.分界询问输出=输出接收分界询问(d,*分界配置,材料.定位,缺口->范围,m,stop,
                                [&]{return 会话仍活跃(m);},out.原因);
                            if(work.分界询问输出){
                                work.分界询问已收束=true;
                                out.原因="正式分界问题已入列，等待明确关联回答";
                            }
                        }
                    }
                } else work.分界询问已收束=true;
            }
        } catch(const 推进中断& 中断) {
            if(stop.stop_requested())return {};
            out.原因=中断.原因;
            if (中断.状态==阶段::转换已停用) {
                work.前置=实现::前置阶段::转换已停用;
                out.阶段=阶段::转换已停用;
            }
        } catch(const std::bad_alloc&) {
            out.原因="正式分界询问资源延后";
        } catch(const std::length_error&) {
            out.原因="正式分界询问材料资源延后";
        }
        const bool 有新观察 = out.词条准入.has_value() || out.原因 != work.观察.原因;
        work.观察=out;
        work.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
        if(!提交进度() || !有新观察)return {};
        保存观察(out);return out;
    }
    if(work.前置==实现::前置阶段::待重入) {
        work.前置=实现::前置阶段::无;work.观察.前置输入等待材料.reset();out.前置输入等待材料.reset();
    }
    if(work.终结&&out.阶段==阶段::已读回行动请求&&!work.行动请求已交接) {
        if(!out.U||!out.D||!out.H||!out.受请求者||!out.需求来源)
            throw std::logic_error("completed request handoff source missing");
        const 新行动请求承接来源 source{{*out.需求来源,*out.U},*out.D,*out.H,*out.受请求者};
        const auto fresh=d.需求.读取行动请求承接来源保护(source);
        if(stop.stop_requested())return {};
        out.待交接请求.reset();
        switch(fresh.状态) {
        case 新行动请求来源读取状态::已读取:
            if(!fresh.信息||fresh.信息->来源!=source||fresh.完整保护.empty())
                throw std::logic_error("request handoff readback payload missing");
            out.待交接请求=source;out.原因="正式行动请求待自我邮箱接纳";break;
        case 新行动请求来源读取状态::前提已变化:
            out.原因="请求来源前提变化，保留原认知进度等待重新读取";break;
        case 新行动请求来源读取状态::依赖未就绪:
        case 新行动请求来源读取状态::资源失败:
            out.原因="请求来源读取暂未完成，保留原认知进度等待重试";break;
        default:throw std::logic_error("completed request handoff source inconsistent");
        }
        // 认知阶段13保持已发生事实；本次未取得来源时不交付待交接值。
        work.观察=out;work.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
        if(!提交进度())return {};保存观察(out);return out;
    }
    bool 本次终结=work.终结;
    const bool 正式词段重入 = work.前置 == 实现::前置阶段::待正式词段解释;
    const auto 进入步骤=[&](const char* name){
        步骤=name;
        if(stop.stop_requested())throw 推进中断{阶段::停止未完成,"停止前保留已接纳消息"};
        // 只更新工程观察，不提前改变已完成阶段或预造U/D。
        if (!正式词段重入 && work.观察.阶段 != 阶段::语言解释待完善) {
            auto current=out;current.原因=std::string("正在")+name;保存观察(current);
        }
    };
    try {
        进入步骤("读取正式会话语境");
        接收需求认知会话语境 context;
        {std::lock_guard g(impl.锁);const auto it=impl.会话组.find(m.来源.公开宿主会话);
            if(it==impl.会话组.end()||it->second.封存)throw 推进中断{阶段::非本次人类需求,"消息未接入活动正式会话语境，保留原始接收事实"};context=it->second.语境;}
        const 新接收认知来源键 请求键{m.消息节点,0,标量数(m.UTF8正文),{}};
        进入步骤("建立或取得正式原文来源");
        const auto pre = 正式词段重入 ? d.语言.读取前置来源(请求键,d.外设)
            : d.语言.建立或取得前置来源({请求键},d.外设);
        const auto 来源工程错误=[&](const char* 原因) {
            throw std::logic_error(std::string(原因)+"；M="+std::to_string(m.消息节点.值)
                +"；来源状态="+std::to_string(static_cast<unsigned>(pre.状态))
                +"；本次已发表来源="+std::to_string(pre.本次已发表身份 ? pre.本次已发表身份->值 : 0));
        };
        if(pre.状态!=新语言分界工程状态::已完成&&pre.信息)
            来源工程错误("前置来源非成功携带业务信息");
        switch(pre.状态) {
        case 新语言分界工程状态::已完成:break;
        case 新语言分界工程状态::资源失败:资源();
        case 新语言分界工程状态::前提已变化:漂移();
        case 新语言分界工程状态::未找到:
            throw 推进中断{阶段::非本次人类需求, "当前消息已无正式前置来源，结束本次交接"};
        default:来源工程错误("正式保留消息的前置来源返回不符合接线前置的状态");
        }
        if(!pre.信息)来源工程错误("前置来源成功却缺少正式载荷");
        const auto& 固定来源=*pre.信息;
        if(!有效(固定来源.节点)||固定来源.来源!=请求键
            ||固定来源.固定文本材料!=m.正文材料节点||固定来源.固定UTF8原文!=m.UTF8正文)
            来源工程错误("正式前置来源与选定消息不一致");
        const auto& k=固定来源.来源;
        if(stop.stop_requested())throw 推进中断{阶段::停止未完成,"停止前保留已接纳消息"};
        out.被动解释来源=k;
        using A=新语言含义采用状态;
        进入步骤("读取或保存正式认知主张");
        auto 认知 = d.语言.读取接收认知主张(k);
        if (认知.状态 == A::资源失败) 资源();
        if (认知.状态 == A::前提已变化) 漂移();
        if (认知.状态 == A::未找到) {
            if (auto 结果 = 采用接收认知表述(d, context, 固定来源, stop)) 认知 = std::move(*结果);
        }
        if (认知.状态 == A::已采用 || 认知.状态 == A::精确重复) {
            if (!认知.信息) throw std::logic_error("formal cognition claim missing");
            out.U = 认知.信息->节点;
            out.H = 认知.信息->说话者;
            out.S = 认知.信息->网.所属语言场景;
            out.阶段 = 阶段::已读回认知主张;
            out.原因 = "正式读回同源认知主张及其引文";
            work.观察 = out;
            work.终结 = true;
            if (!提交进度()) return {};
            保存观察(out);
            return out;
        }
        进入步骤("读取或保存正式身份含义");
        auto 身份=d.语言.读取接收身份含义(k);
        bool 身份材料适用=身份.状态!=A::未找到;
        if(!身份材料适用) {
            if(auto 候选=解释首批接收身份(d,context,固定来源,stop)) {
                身份材料适用=true;
                身份=d.语言.建立或取得接收身份含义(候选->含义,候选->保护,d.语言世界,d.词);
            }
        }
        if(身份材料适用) {
            if(身份.状态==A::资源失败) 资源();
            if(身份.状态==A::前提已变化) 漂移();
            if((身份.状态!=A::已采用 && 身份.状态!=A::精确重复) || !身份.信息
                || 身份.信息->来源!=k || !身份.信息->网.所属语言场景)
                throw 推进中断{阶段::对象未决,"同源身份材料未完整发表"};
            out.U=身份.信息->节点;
            out.H=身份.信息->说话者;
            out.S=身份.信息->网.所属语言场景;
            out.阶段=阶段::已保存场景信息;
            out.原因="已独立读回同源身份主张，待自我核验";
            work.观察=out;
            work.终结=true;
            if(!提交进度()) return {};
            保存观察(out);
            return out;
        }

        进入步骤("读取或采用正式需求含义");
        auto U=d.语言.读取接收需求含义(k);
        if(U.状态==A::未找到) {
            auto 候选=解释首批入站需求(d,context,固定来源,stop);
            U=d.语言.建立或取得接收需求含义(候选.含义,候选.保护,d.语言世界,d.存在,d.特征);
        }
        if(U.状态==A::资源失败) 资源();
        if(U.状态==A::前提已变化) 漂移();
        if(U.待决材料) {
            out.H=U.待决材料->说话者;
            throw 推进中断{阶段::语言解释待完善,"当前目标存在或特征类型未决，已保存同源解释材料"};
        }
        if((U.状态!=A::已采用 && U.状态!=A::精确重复) || !U.信息)
            throw 推进中断{阶段::D映射拒绝,"同源含义采用未成立"};
        out.U=U.信息->节点;
        out.H=U.信息->说话者;
        out.需求来源=k;
        out.阶段=阶段::已采用U;
        const 新接收认知来源 认知来源{k,*out.U};
        using D=新需求操作状态;
        进入步骤("需求所有者读取或建立被认知需求");
        auto 读回=d.需求.查询接收认知来源需求(认知来源,d.语言,d.特征);
        if(读回.状态==D::资源失败) 资源();
        if(读回.状态==D::前提已变化) 漂移();
        if(读回.状态==D::需求不存在) {
            const auto P=d.语言.读取采用指定需求目标(*out.U,k,d.特征);
            if(P.状态==A::资源失败) 资源();
            if(P.状态==A::前提已变化) 漂移();
            if(P.状态!=A::已采用 || !P.信息) throw 推进中断{阶段::D映射拒绝,"正式需求含义读回不一致"};
            auto 目标=取入站需求目标(d,*P.信息);
            const auto 建立=d.需求.建立或取得接收认知需求({认知来源,std::move(目标),*out.U,false},
                d.语言,d.特征,d.语言世界);
            out.D=建立.需求节点;
            if(建立.状态==D::资源失败) 资源();
            if(建立.状态==D::前提已变化) 漂移();
            if((建立.状态!=D::已建立 && 建立.状态!=D::已复用) || !out.D)
                throw 推进中断{阶段::D映射受阻,"需求所有者未完成建立，状态="+std::to_string(static_cast<unsigned>(建立.状态))};
            out.阶段=阶段::已建立D;
            读回=d.需求.查询接收认知来源需求(认知来源,d.语言,d.特征);
        }
        if(读回.状态==D::资源失败) 资源();
        if(读回.状态==D::前提已变化) 漂移();
        if(读回.状态!=D::已找到 || !读回.信息 || !需求属于被认知需求(*读回.信息)
            || !读回.信息->已知目标 || 读回.信息->需求主体存在节点!=out.H
            || (out.D && out.D!=读回.信息->节点))
            throw 推进中断{阶段::D映射受阻,"本次来源的被认知需求无法完整读回"};
        out.D=读回.信息->节点;
        out.阶段=阶段::已读回;
        out.原因=读回.信息->完整目标 ? "已读回同源被认知需求及完整目标" : "已读回同源待完善需求";
        本次终结=true;
    }catch(const 推进中断& e){out.阶段=e.状态;out.原因=std::string(步骤)+"："+e.原因;本次终结=e.状态!=阶段::资源延后&&e.状态!=阶段::前提变化&&e.状态!=阶段::停止未完成;
        if (e.状态 == 阶段::语言解释待完善
            || (!正式词段重入 && out.被动解释来源 && !out.U && !out.D
                && (e.状态 == 阶段::对象未决 || e.状态 == 阶段::非支持输入))) {
            out.阶段 = 阶段::语言解释待完善;
            本次终结 = false;
        }
        if(e.状态==阶段::停止未完成&&work.定位){work.前置=实现::前置阶段::已停用;out.待交接前置输入.reset();}
    }
    catch(const std::bad_alloc&){out.阶段=阶段::资源延后;out.待交接请求.reset();本次终结=false;out.原因="认知推进分配资源未完成";}
    catch(const std::length_error&){out.阶段=阶段::资源延后;out.待交接请求.reset();本次终结=false;out.原因="认知推进材料资源未完成";}
    work.观察 = out;
    work.终结 = 本次终结;
    work.下次 = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
    if (!提交进度()) return {};
    保存观察(out);return out;
    }catch(const std::bad_alloc&){
        接收需求认知观察 out{本次消息.value_or(稳定编码{}),{},{},{},{},阶段::资源延后,"认知调度分配资源未完成"};
        保存观察(out);return out;
    }catch(const std::length_error&){
        接收需求认知观察 out{本次消息.value_or(稳定编码{}),{},{},{},{},阶段::资源延后,"认知调度材料资源未完成"};
        保存观察(out);return out;
    }
}
} // namespace 海中鱼巣
