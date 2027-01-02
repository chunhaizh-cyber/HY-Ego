#include "因果.任务筹办服务.h"
#include "../核心/治理分段计时.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/概念_动态类.h"
#include "../核心/容错检查.h"
#include <algorithm>
#include <sstream>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include "../核心/日志系统.h"
#include <string>

#include "../领域/结构.因果.h"
namespace 海中鱼巣 {
重构_结构回执 因果任务筹办服务::读取来源链据(const 重构_来源规则族& 族,重构_来源链据& 出) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    using 签=std::vector<std::int64_t>;
    using 类=新来源前驱条件种类;
    出={};
    return 受理<答>([&](答& 回){
        auto 取=[&](类 k,const 签& 角色,码& 关系,码& 参数){
            const auto i=static_cast<std::size_t>(k)-1;
            const auto& p=族.据.参数签名.at(i);
            if(族.据.角色签名.at(i)!=角色 || p.size()!=1 || p[0]<=0 ||
                static_cast<std::size_t>(p[0])>族.据.配置.size())return false;
            关系=族.关系.at(i);
            参数=族.据.配置.at(static_cast<std::size_t>(p[0]-1));
            return 关系!=码{} && 参数!=码{};
        };
        重构_来源链据 实{};
        if(族.元数据==码{} || !取(类::主体需求引用,{2,5},实.主体需求关系,实.对象需求类型) ||
           !取(类::投影源条目对应,{6,7},实.投影关系,实.服务集合类型) ||
           实.主体需求关系==实.投影关系 || 实.服务集合类型==实.对象需求类型){回.状态=判::引用冲突;return;}
        for(std::size_t i=0;i<4;++i){
            if(族.规则[i]==码{} || 族.条件[i][1].size()!=1 ||
               族.据.分支[i].引入.size()!=1-i%2){回.状态=判::损坏;return;}
            实.规则[i]=族.规则[i];
        }
        // 只取得链条件定义。M/U/K 未由原所有者核交时无行动请求、采用或投影来源。
        出=实;回.状态=判::已读;
    });
}
}
