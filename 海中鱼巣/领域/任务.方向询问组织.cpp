#include "任务.学习查找.h"
#include "本能字段询问.运行接口.h"
#include "../核心/容错检查.h"

namespace 海中鱼巣 {
namespace {
using S=新学习激活读取状态;
using O=新任务执行组织状态;
using R=新学习查找回执;

bool 同一询问(const R& 前,const R& 后) {
    if (!后.可建方向询问组织() || 前.闭包!=后.闭包 || 前.当前!=后.当前
        || 前.依据->资格.信息->需求.方向!=后.依据->资格.信息->需求.方向
        || 前.条件->询问准备->参数!=后.条件->询问准备->参数) return false;
    const auto& a=*前.条件->比较;
    const auto& b=*后.条件->比较;
    const auto& x=a.同窗;
    const auto& y=b.同窗;
    return a.消息==b.消息 && a.含义==b.含义 && a.左方==b.左方 && a.参照==b.参照
        && a.类型==b.类型 && a.单位==b.单位 && a.左值==b.左值 && a.参照值==b.参照值
        && a.比较符号==b.比较符号 && x.临时场景==y.临时场景 && x.直接父==y.直接父
        && x.外设场景==y.外设场景 && x.外部窗口==y.外部窗口 && x.输出队列==y.输出队列
        && x.本窗对端==y.本窗对端 && x.关注版本==y.关注版本 && x.读到版本==y.读到版本;
}

bool 同一声明(新方法信息 a,新方法信息 b) {
    a.条件结果组.clear();
    b.条件结果组.clear();
    return a==b;
}
}

bool 新学习查找回执::可建方向询问组织() const noexcept {
    if (!核同方向取材() || 定位.查无子任务与执行 || !条件->比较->同窗.关注版本
        || !条件->询问准备->组织来源 || 条件->配对.size()!=1) return false;
    const auto& p=*条件->询问准备;
    return p.来源配对==条件->配对 && p.组织来源==条件->配对.front()
        && 当前->任务节点==定位.来源.T && 当前->需求节点==定位.来源.D;
}

bool 新学习查找回执::核同方向组织(const 新任务方法执行组织& o) const noexcept {
    if (!可建方向询问组织() || !o.节点.值 || o.任务节点!=定位.来源.T
        || o.任务虚拟存在节点!=定位.来源.Vt || o.根方法作用域节点组.size()!=1
        || o.方法作用域组.size()!=1) return false;
    const auto& 域=o.方法作用域组.front();
    const auto& m=闭包.front();
    if (域.节点!=o.根方法作用域节点组.front() || 域.来源方法节点!=m.节点
        || 域.来源方法虚拟存在节点!=m.方法虚拟存在节点 || 域.作用域!=m.作用域
        || 域.实现方式!=m.实现方式 || 域.来源执行分支组!=m.执行分支组
        || 域.参数要求组.size()!=m.参数规格组.size() || 域.配对要求组.size()!=1) return false;
    for (size_t i=0;i<m.参数规格组.size();++i)
        if (域.参数要求组[i].规格!=m.参数规格组[i]) return false;
    const auto& q=域.配对要求组.front();
    const auto& a=m.条件结果组.front();
    return q.来源配对节点==a.配对节点 && q.来源条件节点==a.条件节点
        && q.来源结果节点==a.结果节点 && q.条件==a.条件 && q.结果==a.结果
        && q.线性关系组==a.线性关系组 && q.来源执行分支节点组==a.来源执行分支节点组;
}

std::shared_ptr<const 新学习查找回执> 新_任务类::检查方向询问组织(
    std::uint64_t n,const 新学习查找定位& p,const 新方向组织票& 票,
    std::optional<新任务执行组织结果>& 交付,std::stop_token 停) noexcept try {
    交付.reset();
    auto r=std::shared_ptr<R>(new R);
    r->工作号=n;
    r->定位=p;
    try {
        const auto& 原=票.查找;
        if (!原 || !n || 票.工作号!=n || p.来源.子项 || p.检查票 || p.等待依据
            || p.查无子任务与执行 || p.用途!=新学习查找用途::检查条件
            || 原->工作号!=p.原查找号 || 原->判断!=新学习查找判断::已发表
            || 原->状态!=S::已读取 || 原->定位.来源!=p.来源 || !原->依据 || !原->依据->资格.信息
            || !原->依据->资格.信息->需求.方向 || 原->召回.候选材料节点!=p.当前材料
            || 原->闭包.size()!=1) throw S::输入不合法;
        取学习查找材料(*r,停);
        r->状态=S::已读取;
        if (!r->可建方向询问组织()) return r;
        if (原->当前!=r->当前 || 原->依据->资格.信息->需求.方向!=r->依据->资格.信息->需求.方向
            || !同一声明(原->闭包.front(),r->闭包.front())) throw S::需重读;
        const auto 核=采用学习查找回执(n,*r,停);
        if (核.状态!=S::已读取) throw 核.状态;
        if (停.stop_requested()) throw S::已停止;
        if (票.已用.test_and_set()) throw S::需重读;
        auto 建=实施任务方法执行组织(p.来源.T,{r->条件->方法},false,r.get(),停);
        if (停.stop_requested()) throw S::已停止;
        if (建.状态==O::已有组织不同) throw S::关联不符;
        if (建.状态!=O::已建立 && 建.状态!=O::精确重复) throw S::需重读;
        if (!建.组织) throw S::结构不一致;

        // O 向方法和 T/Vt 追加引用，旧保护不再可用。仍使用原检查工作身份。
        auto 后=读取学习查找材料(n,p,停);
        if (!后 || 后->状态!=S::已读取) return 后;
        if (!同一询问(*r,*后)) throw S::需重读;
        const auto 读=读取任务方法执行组织(p.来源.T);
        if (读.状态!=O::已读取 || 读.组织!=建.组织) throw S::需重读;
        if (!后->核同方向组织(*读.组织)) throw S::关联不符;
        if (停.stop_requested()) throw S::已停止;
        交付=std::move(建);
        return 后;
    } catch (S s) { r->状态=s; }
    return r;
} catch (const std::bad_alloc&) { return {}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"方向询问组织",L"检查询问执行组织时发生异常"); }
} // namespace 海中鱼巣
