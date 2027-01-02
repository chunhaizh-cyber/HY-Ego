#include "取材.词序.h"
#include <algorithm>

namespace 海中鱼巣 {
重构_词序取材结果 重构_词序取材::读取(const 重构_解析类& 解析,const 重构_名称类& 名称,
    重构_自然句身份 句,重构_材料身份 合同,重构_句界 范围,std::size_t 区间预算) noexcept {
    return 联读(解析,名称,句,合同,范围,区间预算,nullptr);
}
重构_词序取材结果 重构_词序取材::联读(const 重构_解析类& 解析,const 重构_名称类& 名称,
    重构_自然句身份 句,重构_材料身份 合同,重构_句界 范围,std::size_t 区间预算,基础数据::变化组* 联) noexcept {
    using 判=重构_结构结论;
    return 定键内部::受理<重构_词序取材结果>([&](重构_词序取材结果& 回){
        if(范围.起始<0 || 范围.起始>=范围.结束 || 句.编码==基础数据::稳定码{} || 合同.编码==基础数据::稳定码{}){
            回.状态=判::输入非法;return;
        }
        const auto 长=static_cast<std::uint64_t>(范围.结束-范围.起始);
        const auto 甲=长%2 ? 长 : 长/2;
        const auto 乙=长%2 ? (长+1)/2 : 长+1;
        if(甲>区间预算/乙){回.状态=判::资源失败;return;}
        std::vector<重构_句界> 区间;
        区间.reserve(static_cast<std::size_t>(甲*乙));
        for(auto 首=范围.起始;首<范围.结束;++首)
            for(auto 末=首;末<范围.结束;++末)区间.push_back({首,末+1});
        auto 取=合查(解析,句,合同,区间,&名称,联);
        if(!取.信息){static_cast<重构_结构回执&>(回)=std::move(取);return;}
        重构_词序证据 实{范围,std::move(*取.信息),{}};
        auto 游=范围.起始;
        for(const auto& 片:实.片段.命中){
            if(游<片.范围.起始)实.未覆盖.push_back({游,片.范围.起始});
            if(游<片.范围.结束)游=片.范围.结束;
        }
        if(游<范围.结束)实.未覆盖.push_back({游,范围.结束});
        回.信息=std::move(实);
        回.状态=判::已读;
        回.步骤=重构_结构步骤::交付;
    });
}
} // namespace 海中鱼巣
namespace 海中鱼巣 {
// 仅消费这次解析的已核锚。候选不授予采用，仍须有同一原角色下的唯一采用记录。
重构_采用读回 重构_词序取材::已采用陈述(const 重构_关系实例类& 关系,const 重构_签发服务& 主,
    const 重构_表达模式类& 模,重构_自然句身份 句,重构_句界 期望,基础数据::稳定码 原角色,
    std::string_view 正文,基础数据::变化组& 联) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<重构_采用读回>([&](重构_采用读回& 回){
        const auto& 原=模.句型_.主_;
        if(&主.存在!=&原.存在 || &主.场景!=&原.场景 || &主.特征!=&原.特征 || &主.状态!=&原.状态){
            回.状态=判::输入非法;return;
        }
        auto 读=按当前解析(关系.解析_,模,句,联);
        if(!读.信息){static_cast<答&>(回)=std::move(读);return;}
        const auto& 材=*读.信息;
        if(材.句.范围!=期望){回.状态=判::引用冲突;return;}
        重构_关系实例类::模式依据 据;
        for(const auto& 片:材.候选){
            const auto* 定=片.陈述 && 片.句型.基础陈述!=码{} && !片.句型.定义.否定 ? &*片.陈述 : nullptr;
            if(!据.emplace(片.模式.身份.编码,定).second){回.状态=判::重复;return;}
        }
        auto 取=关系.读直接采用(据,原角色,材.句,材.析,正文,联);
        if(!取.信息){回=std::move(取);return;}
        const auto& U=*取.信息;
        auto 中=std::find_if(材.候选.begin(),材.候选.end(),[&](const auto& 片){return 片.模式.身份.编码==U.模式;});
        if(中==材.候选.end() || 中->逻辑[0].编码!=U.词出现[0] || 中->逻辑[1].编码!=U.词出现[1]){
            回.状态=判::引用冲突;return;
        }
        if(!同根复核(关系.库(),联,回))return;
        回=std::move(取);
    });
}

重构_单句匹配 重构_词序取材::按当前解析(const 重构_解析类& 解,const 重构_表达模式类& 模,
    重构_自然句身份 句,基础数据::变化组& 联,std::size_t 匹配预算) noexcept {
    using namespace 定键内部;
    return 受理<重构_单句匹配>([&](重构_单句匹配& 回){
        if(&解.词_!=&模.词条_){回.状态=判::输入非法;return;}
        auto 原=解.句_.获取自然句(句);
        if(!原.信息){static_cast<答&>(回)=std::move(原);return;}
        auto 读=解.读解析(句,&联);
        if(!读.信息){static_cast<答&>(回)=std::move(读);return;}
        auto& 析=*读.信息;
        if(析.子句.size()!=1 || 析.子句.front().局部词序.size()!=析.词序.size() ||
            (!析.内容.无语境依赖 && 析.内容.入站双方==基础数据::稳定码{})){回.状态=判::范围未开放;return;}
        std::vector<基础数据::稳定码> 序;
        for(auto& 词:析.词序){
            if(析.子句.front().局部词序.at(序.size()).编码!=词.编码){回.状态=判::损坏;return;}
            序.push_back(词.词条.编码);
        }
        std::vector<重构_句界> 界;
        for(auto& 词:析.词序)界.push_back(词.原文范围);
        std::vector<重构_匹配片> 其它;
        std::vector<重构_需要匹配> 需;
        bool 竞争{};
        static_cast<答&>(回)=核句式(解,模,原.信息->语言,序,界,联,匹配预算,&析.词序,其它,需,竞争);
        if(回.状态!=判::已读)return;
        回.信息.emplace(重构_当前词序{std::move(*原.信息),std::move(析),std::move(其它),std::move(需)});
    });
}

重构_结构回执 重构_词序取材::核句式(const 重构_解析类& 解,const 重构_表达模式类& 模,重构_语言身份 语,
    std::span<const 基础数据::稳定码> 序,const std::vector<重构_句界>& 界,基础数据::变化组& 联,
    std::size_t 匹配预算,const std::vector<重构_词出现>* 事实,std::vector<重构_匹配片>& 列,
    std::vector<重构_需要匹配>& 需要,bool& 竞争) noexcept {
    using namespace 定键内部;
    return 受理<答>([&](答& 回){
        auto 集=模.查固定词(解.库_,语,序,联);
        if(!集.候选){static_cast<答&>(回)=std::move(集);return;}

        for(auto& 候:*集.候选){
            auto& 片=候.模式;
            auto& 型=候.句型;
            if(!型.信息 || 型.信息->身份.编码!=片.定义.句型){回.状态=判::引用冲突;return;}
            auto& 定=型.信息->定义;
            if(定.双子句() || 定.取材() || (!定.入站需要() && !定.后续.empty()))continue;
            std::map<std::string,std::size_t> 位;
            for(std::size_t j=0;j<片.定义.组成.size();++j){
                const auto& 元=片.定义.组成.at(j);
                if(元.词条==基础数据::稳定码{} && !位.emplace(元.角色,j).second){
                    回.状态=判::范围未开放;return;
                }
            }
            if(位.size()!=2+定.后续.size() || !位.contains(定.位置[0].局部) || !位.contains(定.位置[1].局部)){
                回.状态=判::损坏;return;
            }
            bool 合=true;
            for(auto 编:片.定义.规则){
                auto 规=模.语法_.按码读取({编});
                if(!规.信息){static_cast<答&>(回)=std::move(规);return;}
                auto& 约=规.信息->声明.定义.约束;
                if(auto* 数=std::get_if<重构_角色出现数>(&约)){
                    if(!位.contains(数->局部) || 数->最少>1 || (数->最多!=-1 && 数->最多<1))合=false;
                }else if(auto* 顺=std::get_if<重构_角色先后>(&约)){
                    if(!位.contains(顺->前) || !位.contains(顺->后) || 位.at(顺->前)>=位.at(顺->后))合=false;
                }else{回.状态=判::范围未开放;return;}
            }
            if(!合)continue;
            auto 甲=位.at(定.位置[0].局部),乙=位.at(定.位置[1].局部);
            if(!定.入站需要()){
                if(!事实 && 定.合法() && ((定.基元=="同一" && 型.信息->版本=="统一关系入站身份-v2") || 定.基元=="类属")){
                    列.push_back({std::move(片),std::move(*型.信息),{},std::move(候.陈述)});
                    continue;
                }
                竞争=true;
                if(事实)列.push_back({std::move(片),std::move(*型.信息),{事实->at(甲),事实->at(乙)},std::move(候.陈述)});
                continue;
            }
            const auto& 组成=片.定义.组成;
            std::vector<std::size_t> 顺序{甲,乙};
            for(const auto& 角:定.后续){
                if(!位.contains(角.局部)){回.状态=判::损坏;return;}
                顺序.push_back(位.at(角.局部));
            }
            // 按固定词锚分割，每槽至少一个词。迭代回溯只保留本次路径。
            std::vector<std::size_t> 首(组成.size()+1),下次(组成.size()+1);
            std::size_t i=0;
            for(;;){
                if(!匹配预算){回.状态=判::资源失败;return;}
                --匹配预算;
                if(i==组成.size()){
                    if(首[i]==序.size()){
                        重构_需要匹配 项{片.身份.编码,型.信息->身份.编码,型.信息->内容定义,{}};
                        for(auto j:顺序)项.逻辑.push_back({首[j],首[j+1],
                            {界.at(首[j]).起始,界.at(首[j+1]-1).结束}});
                        需要.push_back(std::move(项));
                    }
                }else{
                    auto 固=组成[i].词条;
                    const bool 槽=固==基础数据::稳定码{};
                    auto 末=下次[i] ? 下次[i] : 首[i]+1;
                    const auto 最迟=序.size()-(组成.size()-i-1);
                    if(末<=最迟 && (槽 || (末==首[i]+1 && 序[首[i]]==固))){
                        下次[i]=末+1;
                        ++i;首[i]=末;下次[i]=0;
                        continue;
                    }
                }
                if(!i)break;
                --i;
            }
        }
        if(!同根复核(解.库_,联,回))return;

        回.状态=判::已读;
    });
}
}

namespace 海中鱼巣 {
重构_句界签发 重构_词序取材::按知识分界(const 重构_解析类& 解,const 重构_表达模式类& 模,
    重构_语言身份 语,重构_材料身份 合同,std::string_view 文,基础数据::变化组& 联,std::size_t 预算) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<重构_句界签发>([&](重构_句界签发& 回){
        if(&解.词_!=&模.词条_ || 文.empty()){回.状态=判::输入非法;return;}
        std::vector<std::size_t> 字;
        for(std::size_t i=0;i<文.size();++i)if((static_cast<unsigned char>(文[i])&192)!=128)字.push_back(i);
        const auto 长=字.size();
        if(!长 || 长>预算 || 长>2*预算/(长+1)){回.状态=判::资源失败;return;}
        字.push_back(文.size());
        std::vector<unsigned> 路(长+1);
        std::vector<重构_分段> 前(长+1);
        路[0]=1;
        for(std::size_t i=0;i<长;++i){
            const auto 字面=文.substr(字[i],字[i+1]-字[i]);
            if(std::string_view{" \t\r\n\"“”‘’「」『』《》"}.find(字面)!=std::string_view::npos ||
               (i+1<长 && std::string_view{"。！？!?；;"}.find(字面)!=std::string_view::npos)){
                回.状态=判::范围未开放;return;
            }
            if(!路[i])continue;
            for(auto j=i+1;j<=长;++j){
                auto 词=解.词_.按片段查询(语,合同,文.substr(字[i],字[j]-字[i]));
                if(!词.信息){
                    if(词.状态==判::未找到)continue;
                    static_cast<答&>(回)=std::move(词);return;
                }
                路[j]=(std::min)(2u,路[j]+路[i]);
                if(路[j]==1)前[j]={{static_cast<std::int64_t>(i),static_cast<std::int64_t>(j)},词.信息->身份};
            }
        }
        if(路.back()!=1){回.竞争=路.back()>1;回.状态=判::已读;return;}
        std::vector<重构_分段> 列;
        for(auto j=长;j;){
            const auto& 项=前[j];
            if(!项.词条 || 项.原文范围.起始<0 || static_cast<std::size_t>(项.原文范围.起始)>=j){
                回.状态=判::内部不一致;return;
            }
            列.push_back(项);j=static_cast<std::size_t>(项.原文范围.起始);
        }
        std::reverse(列.begin(),列.end());
        std::vector<码> 序;
        std::vector<重构_句界> 界;
        for(auto& 项:列){序.push_back(项.词条->编码);界.push_back(项.原文范围);}
        std::vector<重构_匹配片> 空;
        std::vector<重构_需要匹配> 需;
        auto 核=核句式(解,模,语,序,界,联,预算,nullptr,空,需,回.竞争);
        if(核.状态!=判::已读){static_cast<答&>(回)=std::move(核);return;}
        if(!空.empty()){
            // 类属可共享相同分界，只有词出现与名称核定后才能区别。
            auto 同=[](const auto& 项){return 项.句型.定义.基元=="同一";};
            回.竞争|=std::count_if(空.begin(),空.end(),同)!=1 || !需.empty();
            if(!回.竞争){
                auto& 唯=*std::find_if(空.begin(),空.end(),同);
                if(唯.模式.原文.编码!=唯.句型.原文.编码 || 唯.模式.行<=0 || 唯.句型.行<=0 ||
                   唯.模式.定义.语种!=语.编码 || 唯.模式.版本!=唯.句型.版本){回.状态=判::损坏;return;}
                回.词=std::move(列);回.模式=std::move(唯.模式);回.句型=std::move(唯.句型);
            }
            回.状态=判::已读;return;
        }
        if(需.size()!=1 || 回.竞争){回.竞争|=需.size()>1;回.状态=判::已读;return;}
        const auto& 选=需.front();
        auto 片=模.按码读取({选.模式});
        if(!片.信息){static_cast<答&>(回)=std::move(片);return;}
        auto 锚=模.句型_.按码读取({选.句型});
        if(!锚.信息){static_cast<答&>(回)=std::move(锚);return;}
        const auto& 定=片.信息->定义;
        if(!锚.信息->定义.入站需要() || 定.句型!=选.句型 || 定.语种!=语.编码 ||
           定.规则.empty() || 定.组成.empty() || 片.信息->行<=0 || 锚.信息->行<=0 ||
           锚.信息->内容定义!=选.内容定义 || 锚.信息->原文.编码!=片.信息->原文.编码){
            回.状态=判::损坏;return;
        }
        // 只签整句原模式的明确结束词。无标点的其他句式留原入口。
        if(定.组成.back().词条!=序.back() || 选.逻辑.empty() || 选.逻辑.front().末!=选.逻辑.front().首+1){
            回.状态=判::范围未开放;return;
        }
        回.词=std::move(列);回.模式=std::move(片.信息);回.句型=std::move(锚.信息);回.状态=判::已读;
    });
}
}

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
重构_片段结果 重构_词序取材::查询片段(const 重构_解析类& 解析,重构_自然句身份 身份,重构_材料身份 合同,重构_句界 界) noexcept {
    return 受理<重构_片段结果>([&](重构_片段结果& 回){
        auto 组=合查(解析,身份,合同,{&界,1},nullptr);
        static_cast<答&>(回)=std::move(组);
        if(!组.信息)return;
        if(组.信息->命中.empty()){回.状态=判::未找到;return;}
        回.候选=std::move(组.信息->命中.front());
    });
}

重构_片段组结果 重构_词序取材::合查(const 重构_解析类& 解析,重构_自然句身份 身份,重构_材料身份 合同,
    std::span<const 重构_句界> 范围,const 重构_名称类* 名称,变化组* 联) noexcept {
    return 受理<重构_片段组结果>([&](重构_片段组结果& 回){
        if(!解析.就绪_ || (名称 && !名称->就绪_)){回.状态=判::未初始化;return;}
        if(范围.empty() || 合同.编码==稳定码{} || (名称 && &名称->词_!=&解析.词_)){回.状态=判::输入非法;return;}
        auto 句=解析.句_.获取自然句(身份);
        if(!句.信息){static_cast<答&>(回)=std::move(句);return;}
        auto 起=句.信息->范围.结束,止=句.信息->范围.起始;
        for(auto 界:范围){
            if(界.起始<0 || 界.起始>=界.结束 || 界.起始<句.信息->范围.起始 || 界.结束>句.信息->范围.结束){
                回.状态=判::输入非法;return;
            }
            起=(std::min)(起,界.起始);
            止=(std::max)(止,界.结束);
        }
        重构_材料身份 域{};
        if(!解析.词_.核片段域(句.信息->语言,域,回))return;
        if(域.编码!=合同.编码){回.状态=判::范围未开放;return;}
        auto 据=解析.取句文(句.信息->原文);
        if(!据.信息){
            static_cast<答&>(回)=std::move(据);
            if(回.状态==判::未找到)回.状态=判::材料缺失;
            return;
        }
        const std::string_view 文=据.信息->原文;
        std::vector<std::size_t> 字节;
        std::size_t 末=0;
        for(std::int64_t i=0;i<止;++i){
            if(末>=文.size()){回.状态=判::损坏;return;}
            if(i>=起)字节.push_back(末);
            do{++末;}while(末<文.size() && (static_cast<unsigned char>(文[末])&0xc0)==0x80);
        }
        字节.push_back(末);
        变化组 保护;
        重构_片段证据 实{*句.信息,合同,{},{},{},{}};
        // 键视图只借用本次据.信息的原文，直到本批同根核对完成。
        std::map<std::string_view,std::optional<重构_词条身份>> 本次;
        for(auto 界:范围){
            auto 首=字节.at(界.起始-起);
            auto 面=文.substr(首,字节.at(界.结束-起)-首);
            auto [位,新]=本次.try_emplace(面);
            if(新){
                重构_条文来源 来源{};
                auto 词=解析.词_.查域内片段(实.句.语言,合同,面,&保护,名称 ? &来源 : nullptr);
                if(!词.信息){
                    if(词.状态==判::未找到)continue;
                    static_cast<答&>(回)=std::move(词);return;
                }
                位->second=词.信息->身份;
                if(名称){
                    重构_名称类::已核词 证{*词.信息,来源,面,保护,实.非标量目标,实.指代目标,联 ? &实.投影 : nullptr};
                    auto 列=名称->列出(词.信息->身份.编码,false,&证);
                    if(!列.项){static_cast<答&>(回)=std::move(列);return;}
                    if(!实.名称.emplace(词.信息->身份.编码,std::move(*列.项)).second){回.状态=判::损坏;return;}
                }
            }
            if(位->second)实.命中.push_back({身份,实.句.原文,界,*位->second});
        }
        if(!同根复核(解析.库_,保护,回))return;
        if(联)for(auto& 条:保护.前提)联->前提.push_back(std::move(条));
        回.信息=std::move(实);
        回.状态=判::已读;
        回.步骤=步::交付;
    });
}

} // namespace 海中鱼巣
