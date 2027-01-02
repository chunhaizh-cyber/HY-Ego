#include "词典.递归查阅.h"
#include "词典.本能运行服务.h"
#include "学习.词典概念.h"
#include "解释.词典释义.h"
#include "查询.词典候选.h"
#include "../领域/新_语言类.h"
#include "../领域/新_词类.h"
#include "../领域/新_自然语言世界树类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_存在类.h"
#include "../领域/概念_特征类.h"
#include "../适配/适配器.UTC时钟.h"
#include "../核心/日志系统.h"
#include <chrono>
#include <algorithm>
#include <set>
#include <stdexcept>
#include <utility>

namespace 海中鱼巣 {
重构_内部词典结果 核递归根材料(const 重构_词典读口& 环,const 重构_词典材料类& 材,
    基础数据::稳定码 A,基础数据::稳定码 Q,基础数据::稳定码 E,
    const 重构_词条键& 键,const 离线词典数据源& 源) noexcept {
    using namespace 定键内部;
    return 受理<重构_内部词典结果>([&](重构_内部词典结果& 回){
        auto 核=重构_世界树词典组合::核查阅出处(环,材,Q,A);
        if(!核.信息){回=std::move(核);return;}
        const auto& 原=*核.信息;
        if(原.来源!=E || 原.词条语言!=键.语言 || 原.合同!=键.合同 ||
           原.原词面!=键.原规范化词面){回.状态=判::引用冲突;return;}
        auto 批=源.读取可信批次标识();
        if(!批 || !源.释义辅助表就绪()){回.状态=判::材料缺失;return;}
        if(原.批次!=*批){回.状态=判::前提变化;return;}
        回=std::move(核);
    });
}
} // namespace 海中鱼巣

#include "../领域/结构.语言.h"
#include "../领域/结构.任务.h"
namespace 海中鱼巣 {
// 输入是语言所有者选择的实际行段路径。逐级从根 Q/i 或上一层 E 复核，
// 父 M 为来源定位值，禁止把它变成内部对外部消息的持有边。
重构_查询结果 词典本能运行服务::查递归词段(本次查阅& 次,const 重构_查词工作环境& 工,
    const 重构_语言类& 语,const 重构_查阅回执& 持,const 重构_词条键& 键,
    基础数据::稳定码 资源,std::span<const 递归定位> 路) noexcept {
    using namespace 定键内部;
    using 合=重构_世界树词典组合;
    using 码=基础数据::稳定码;
    using 阶=重构_词典接收阶段;
    return 受理<重构_查询结果>([&](重构_查询结果& 回){
        std::unique_lock 占(次.锁,std::try_to_lock);
        if(!占.owns_lock()){回.状态=判::并发冲突;return;}
        if(路.empty() || !工.包 || 次.主动作==码{} || 次.执行==码{} || 持.身份==码{} ||
           持.材料==码{} || !工.环.记录.同库(语.库_)){回.状态=判::材料缺失;return;}
        auto 根=核递归根材料(工.环,工.材,次.主动作,持.材料,资源,键,*工.包);
        if(!根.信息){static_cast<答&>(回)=std::move(根);return;}
        const auto& Q=*根.信息;
        auto 拒=[&](判 由=判::引用冲突){回.信息.reset();回.状态=由;};
        if(Q.查询记录!=持.记录 || Q.外设场景!=持.场景 || Q.释义语言!=工.释义语言 ||
           Q.原包!=工.原包)return 拒();
        auto 录=合::按调用读取(工.环,{Q.外设场景,次.主动作});
        if(!录.信息){回=std::move(录);return;}
        码 父{};
        std::set<std::pair<std::string,std::string>> 在途{{Q.语种,Q.查询词面}};
        for(const auto& 点:路){
            const auto& R=*录.信息;
            auto i=std::find_if(R.义项.begin(),R.义项.end(),[&](const auto& 行){return 行.消息==点.消息;});
            if(i==R.义项.end() || 点.行<0 || 点.起<0 || 点.止<=点.起)return 拒();
            const auto& m=i->内容;
            const std::string_view 文=m.汉语释义;
            std::size_t 首=0;
            for(std::int64_t n=0;n<点.行;++n){
                auto end=文.find('\n',首);
                if(end==文.npos)return 拒();
                首=end+1;
            }
            auto 行=文.substr(首,文.find('\n',首)-首);
            auto 词性=工.包->读取记录词性(m.记录键);
            // 只核同批词头的真实边界。语义和归类由原学习消费者另核。
            auto 解=解读词典释义行(*工.包,R.词面,行,词性,{});
            if(解.状态!=词典释义解读状态::已解读 && 解.状态!=词典释义解读状态::缺规则)return 拒(判::材料缺失);
            auto 段=std::find_if(解.词段组.begin(),解.词段组.end(),[&](const auto& t){
                return t.是词头 && t.可作正文取材 && t.起始标量==static_cast<size_t>(点.起) &&
                    t.结束标量==static_cast<size_t>(点.止);
            });
            if(段==解.词段组.end() || !在途.emplace("zh",段->规范化词面).second)return 拒();
            const auto 起=std::count_if(文.begin(),文.begin()+首,[](unsigned char x){return (x&0xc0)!=0x80;});
            if(父==码{})父=Q.义项.at(i-R.义项.begin()).身份;
            重构_递归词段 定{次.主动作,Q.身份,父,Q.释义语言,点.消息,点.行,起,点.起,点.止,段->规范化词面};
            基础数据::变化组 联;
            码 E{};
            if(!语.办递归来源(定,E,联,回,true))return;
            父=E;
            录=合::接收(次.子批[E],工.环,工.值,{Q.外设场景,E},"zh",定.词面,Q.批次,Q.原包,工.包);
            if(!录.信息){回=std::move(录);return;}
            for(int j=0;j<2 && 录.信息->续接 && (录.信息->续接->阶段==阶::接收已发表 ||
                录.信息->续接->阶段==阶::动态已建立);++j){
                录=合::续接(工.环,工.加工,录.信息->身份);
                if(!录.信息){回=std::move(录);return;}
            }
            if(录.信息->续接 && 录.信息->续接->阶段!=阶::场景已挂接 &&
               录.信息->续接->阶段!=阶::无需动态)return 拒(判::前提变化);
        }
        回=std::move(录);
    });
}
}
