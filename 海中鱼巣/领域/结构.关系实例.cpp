#include "结构.关系实例.h"
#include <algorithm>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
bool 包含(const 重构_句界& 外, const 重构_句界& 内) {
    return 外.起始 <= 内.起始 && 内.起始 < 内.结束 && 内.结束 <= 外.结束;
}
bool 指称合法(const 重构_出现绑定& 参) {
    using 类 = 重构_关系参数类;
    const auto& 值 = 参.指称;
    if (std::holds_alternative<重构_明确未知>(值)) return true;
    if (auto* 求 = std::get_if<重构_待求>(&值)) return 求->指代实例 != 稳定码{};
    if (auto* 量 = std::get_if<重构_受限变量>(&值)) return 量->局部号 > 0 && 量->限制域 != 稳定码{};
    auto 合 = [&](auto 身份) {
        auto* 实 = std::get_if<decltype(身份)>(&值);
        return 实 && 实->编码 != 稳定码{};
    };
    switch (参.类型) {
    case 类::存在: return 合(重构_存在身份{});
    case 类::场景: return 合(重构_场景身份{});
    case 类::实例特征: return 合(重构_特征身份{});
    case 类::存在概念:
    case 类::特征概念: return 合(重构_概念身份{});
    case 类::状态: return 合(重构_状态身份{});
    case 类::动态: return 合(重构_动态身份{});
    default: return false;
    }
    return false;
}
}
答 重构_关系实例类::核绑定布局(const 重构_签发服务& 主, const 重构_本次定义实例& 入) const noexcept {
    return 受理<答>([&](答& 回) {
        if (&解析_.库_ != &关系_.签发库()) { 回.状态 = 判::输入非法; return; }
        if (入.出现号 <= 0 || 入.定义.编码 == 稳定码{} || 入.用途 < 重构_表达用途::陈述
            || 入.用途 > 重构_表达用途::招呼) { 回.状态 = 判::输入非法; return; }
        auto 定 = 关系_.按码获取基础定义(主, 入.定义);
        if (!定.信息) { 回 = std::move(static_cast<答&>(定)); return; }
        if (std::holds_alternative<重构_定义层>(定.信息->签名.连接)) { 回.状态=判::范围未开放; return; }
        if (入.原文范围.empty() || 入.所用知识.empty() || 入.绑定.empty()) { 回.状态 = 判::材料缺失; return; }
        for (auto 点 : {入.句.编码, 入.原文.编码, 入.解析, 入.子句, 入.语言出现, 入.语言场景, 入.来源})
            if (点 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        for (auto 点 : 入.所用知识) if (点 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        if (!解析_.就绪_) { 回.状态 = 判::未初始化; return; }
        auto 实 = 解析_.读取当前解析(入.句);
        if (!实.信息) { 回 = std::move(static_cast<答&>(实)); return; }
        const auto& 析 = *实.信息;
        if (析.编码 != 入.解析 || 析.内容.原文.编码 != 入.原文.编码) { 回.状态 = 判::前提变化; return; }
        auto 子 = std::find_if(析.子句.begin(), 析.子句.end(), [&](auto& 项) { return 项.编码 == 入.子句; });
        if (子 == 析.子句.end()) { 回.状态 = 判::未找到; return; }
        if (子->局部词序.empty()) { 回.状态 = 判::材料缺失; return; }
        const 重构_句界 界{子->局部词序.front().原文范围.起始, 子->局部词序.back().原文范围.结束};
        for (auto 范围 : 入.原文范围) if (!包含(界, 范围)) { 回.状态 = 判::输入非法; return; }
        const auto& 槽 = 定.信息->签名.参数;
        std::vector<std::int64_t> 数(槽.size());
        for (const auto& 参 : 入.绑定) {
            if (参.位置 < 1 || static_cast<std::size_t>(参.位置) > 槽.size() || !指称合法(参)) {
                回.状态 = 判::输入非法; return;
            }
            const auto i = static_cast<std::size_t>(参.位置-1);
            if (参.角色 != 槽[i].角色 || 参.类型 != 槽[i].类型) { 回.状态 = 判::非本类; return; }
            ++数[i];
            if (槽[i].最多 != -1 && 数[i] > 槽[i].最多) { 回.状态 = 判::重复; return; }
            if (参.原文范围.empty()) { 回.状态 = 判::材料缺失; return; }
            for (auto 范围 : 参.原文范围)
                if (std::none_of(入.原文范围.begin(), 入.原文范围.end(), [&](auto& 外) { return 包含(外, 范围); })) {
                    回.状态 = 判::输入非法; return;
                }
        }
        for (std::size_t i = 0; i < 数.size(); ++i)
            if (数[i] < 槽[i].最少) { 回.状态 = 判::材料缺失; return; }
        // 本次引用必须真实存在。适用的知识、语境和指称采信由各自所有者独立负责。
        读取请求 求;
        auto 加 = [&](稳定码 点) { 求.项.push_back(读取项{按码项{种类::节点, 点}}); };
        for (auto 点 : {入.语言出现, 入.语言场景, 入.来源}) 加(点);
        for (auto 点 : 入.所用知识) 加(点);
        for (const auto& 参 : 入.绑定) std::visit([&](const auto& 值) {
            if constexpr (requires { 值.编码; }) 加(值.编码);
            else if constexpr (requires { 值.指代实例; }) 加(值.指代实例);
            else if constexpr (requires { 值.限制域; }) 加(值.限制域);
        }, 参.指称);
        读取结果 读;
        if (!取(解析_.库_, 求, 读, 回)) return;
        for (auto& 命中组 : 读.逐项) {
            if (命中组.empty()) { 回.状态 = 判::材料缺失; return; }
            if (命中组.size() != 1 || !命中组[0].全项 || !std::holds_alternative<节点>(*命中组[0].全项)) {
                回.状态 = 判::损坏; return;
            }
        }
        回.步骤 = 步::交付;
        回.状态 = 判::已读;
    });
}
} // namespace 海中鱼巣
namespace 海中鱼巣 {
答 重构_关系实例类::初始化(重构_引导方式 式) noexcept {
    return 受理<答>([&](答& 回){
        就绪_=false;
        if(!解析_.就绪_ || &解析_.库_!=&关系_.签发库()){回.状态=判::未初始化;return;}
        constexpr std::array<const char*,25> 标{类型标记,
            "HY-Ego/7231/采用记录/v1","HY-Ego/7231/入站场景原角色/v1","HY-Ego/7231/当前采用/v1",
            "HY-Ego/7231/采用结果/v1","HY-Ego/7231/对齐语言出现/v1","HY-Ego/7231/语言出现/v1",
            "HY-Ego/7231/出现自然句/v1","HY-Ego/7231/所属解析/v1","HY-Ego/7231/局部出现编号/v1",
            "HY-Ego/7231/唯一候选关系根/v1","HY-Ego/7232/二元直接关系出现/v1","HY-Ego/7232/所用模式/v1",
            "HY-Ego/7232/关系定义引用/v1","HY-Ego/7232/首位词出现/v1","HY-Ego/7232/次位词出现/v1",
            "HY-Ego/7232/首位指称/v1","HY-Ego/7232/次位指称/v1","HY-Ego/7231/外层算子全部确定/v1",
            "HY-Ego/7231/未解范围组/v1","HY-Ego/7231/所属语言场景/v1","HY-Ego/7232/表达用途/v1",
            "HY-Ego/7232/关系出现编号/v1","HY-Ego/7231/入站语言场景/v1","HY-Ego/7232/所属子句/v1"};
        就绪_=初始化键(解析_.库_,式,标,键_,回);
    });
}

重构_采用读回 重构_关系实例类::读直接采用(const 重构_签发服务& 主,稳定码 角色,
    const 重构_自然句信息& 句,const 重构_解析信息& 析,std::string_view 正文,变化组& 联) const noexcept {
    return 受理<重构_采用读回>([&](重构_采用读回& 回){
        if(!就绪_){回.状态=判::未初始化;return;}
        if(角色==稳定码{} || 正文.empty() || 析.子句.size()!=1){回.状态=判::输入非法;return;}
        if(!析.内容.无语境依赖 && 析.内容.入站双方!=角色){回.状态=判::引用冲突;return;}
        auto 文=解析_.取句文(句.原文);
        if(!文.信息){static_cast<答&>(回)=std::move(文);return;}
        if(文.信息->原文!=正文 || 句.范围.起始!=0 || 句.范围.结束!=std::count_if(正文.begin(),正文.end(),
            [](unsigned char c){return (c&0xc0)!=0x80;})){回.状态=判::引用冲突;return;}
        auto& 库=解析_.库_;
        读取请求 求;
        读取结果 读;
        求.项.push_back(读取项{目标引用项{角色,键_[2]},{{键_[0],字段内容{键_[23]}}}});
        if(!取保护(库,求,读,联,回))return;
        const auto& 候=读.逐项.at(0);
        if(候.size()!=1){回.状态=候.empty()?判::未找到:判::重复;return;}
        if(!候[0].全项){回.状态=判::损坏;return;}
        auto* f=std::get_if<字段关系>(&*候[0].全项);
        if(!f || f->键!=键_[2] || f->内容!=字段内容{角色}){回.状态=判::损坏;return;}
        const auto 场=f->宿主;
        auto 取列=[&](稳定码 点,std::initializer_list<int> 号){
            求.项.clear();
            for(auto j:号)求.项.push_back(读取项{宿主字段项{点,键_.at(j)}});
            return 取保护(库,求,读,联,回);
        };
        auto 引=[&](std::size_t i,稳定码& 交){
            const auto& 行=读.逐项.at(i);
            if(行.size()!=1){回.状态=行.empty()?判::材料缺失:判::重复;return false;}
            if(!行[0].全项){回.状态=判::损坏;return false;}
            auto* 项=std::get_if<字段关系>(&*行[0].全项);
            if(!项){回.状态=判::损坏;return false;}
            auto* 点=std::get_if<稳定码>(&项->内容);
            auto& 限=std::get<宿主字段项>(求.项.at(i).范围);
            if(!点 || *点==稳定码{} || !核引用(行,限.宿主,限.键,*点,回)){
                if(!点 || *点==稳定码{})回.状态=判::损坏;
                return false;
            }
            交=*点;return true;
        };
        auto 数=[&](std::size_t i,std::int64_t& 交){
            auto& 限=std::get<宿主字段项>(求.项.at(i).范围);
            auto* 字=条文内部::取值(读.逐项.at(i),限.宿主,限.键,回);
            if(!字)return false;
            auto* 值=std::get_if<std::int64_t>(字);
            if(!值){回.状态=判::损坏;return false;}
            交=*值;return true;
        };
        重构_直接采用 交{};
        auto& 实=交.实例;
        if(!取列(场,{3}) || !引(0,交.采用))return;
        auto A=交.采用;
        if(!取列(A,{0,20,4,5,10,18,19}) || !核引用(读.逐项[0],A,键_[0],键_[1],回) ||
            !核引用(读.逐项[1],A,键_[20],场,回))return;
        std::int64_t 态{},定{};
        if(!数(2,态))return;
        if(态<1 || 态>4){回.状态=判::损坏;return;}
        if(态!=1){
            if(!同根复核(库,联,回))return;
            回.结果=static_cast<重构_采用分流>(态-1);回.状态=判::已读;return;
        }
        if(!引(3,实.语言出现) || !引(4,交.根) || !数(5,定))return;
        if(定!=1 || !读.逐项[6].empty()){回.状态=判::范围未开放;return;}
        auto L=实.语言出现;
        std::int64_t 出现{};
        if(!取列(L,{0,20,7,8,9}) || !核引用(读.逐项[0],L,键_[0],键_[6],回) ||
            !核引用(读.逐项[1],L,键_[20],场,回) || !核引用(读.逐项[2],L,键_[7],句.身份.编码,回) ||
            !核引用(读.逐项[3],L,键_[8],析.编码,回) || !数(4,出现))return;
        if(出现<=0){回.状态=判::损坏;return;}
        auto U=交.根;
        std::int64_t 用{};
        std::array<稳定码,2> 指{};
        if(!取列(U,{0,20,24,12,13,14,15,16,17,21,22}) || !核引用(读.逐项[0],U,键_[0],键_[11],回) ||
            !核引用(读.逐项[1],U,键_[20],场,回) || !核引用(读.逐项[2],U,键_[24],析.子句[0].编码,回) ||
            !引(3,交.模式) || !引(4,实.定义.编码) || !引(5,交.词出现[0]) || !引(6,交.词出现[1]) ||
            !引(7,指[0]) || !引(8,指[1]) || !数(9,用) || !数(10,实.出现号))return;
        if(用!=1){回.状态=判::范围未开放;return;}
        auto 规=关系_.按码获取基础定义(主,实.定义);
        if(!规.信息){static_cast<答&>(回)=std::move(规);return;}
        const auto& 参=规.信息->签名.参数;
        if(参.size()!=2){回.状态=判::范围未开放;return;}
        实.句=句.身份;实.原文=句.原文;实.解析=析.编码;实.子句=析.子句[0].编码;
        实.语言场景=场;实.来源=角色;实.所用知识={交.模式};实.原文范围={句.范围};
        实.用途=重构_表达用途::陈述;
        for(std::size_t j=0;j<2;++j){
            auto it=std::find_if(析.词序.begin(),析.词序.end(),[&](const auto& 词){return 词.编码==交.词出现[j];});
            if(it==析.词序.end()){回.状态=判::引用冲突;return;}
            重构_指称值 值{};
            if(参[j].类型==重构_关系参数类::存在)值=重构_存在身份{指[j]};
            else if(参[j].类型==重构_关系参数类::存在概念)值=重构_概念身份{指[j]};
            else{回.状态=判::范围未开放;return;}
            // 当前仅核普通存在概念和存在节点，其他上位类型须由其所有者开放。
            const char* 类名=参[j].类型==重构_关系参数类::存在
                ?"HY-Ego/1140/存在节点类型/v1":"HY-Ego/7100/普通存在概念类型/v1";
            求.项={读取项{宿主字段项{指[j],键_[0]}},标记项(类名)};
            稳定码 类{};
            if(!取保护(库,求,读,联,回) || !引(0,类) || !正确标记(读.逐项[1],类名,类,回))return;
            实.绑定.push_back({static_cast<std::int64_t>(j+1),参[j].角色,参[j].类型,值,{it->原文范围}});
        }
        auto 核=核绑定布局(主,实);
        if(核.状态!=判::已读){static_cast<答&>(回)=std::move(核);return;}
        if(!同根复核(库,联,回))return;
        回.结果=重构_采用分流::唯一;回.信息.emplace(std::move(交));回.状态=判::已读;
    });
}
}
