#include "结构.解析.h"
#include <algorithm>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*,18> 标记{类型标记,
    "HY-Ego/7231/完整无语境解析/v1", "HY-Ego/7231/词出现/v1", "HY-Ego/7231/分隔/v1",
    "HY-Ego/4240/19/子句/v1", "HY-Ego/7231/解析器/v1", "HY-Ego/7231/规则定义/v1",
    "HY-Ego/7231/分界依据/v1", "HY-Ego/7231/起始标量/v1", "HY-Ego/7231/结束标量/v1",
    "HY-Ego/7231/词条/v1", "HY-Ego/2330/起始词/v1", "HY-Ego/2330/结束词/v1",
    "HY-Ego/2330/原子结构定义/v1", "HY-Ego/2330/候选场景/v1", "HY-Ego/2330/候选来源/v1",
    "HY-Ego/7231/仅入站双方完整解析/v1","HY-Ego/7231/固定入站双方/v1"};
读取项 当前(稳定码 句) { return 读取项{邻接项{句, 方向::出向, 边类::父子, 9701}}; }
bool 同义(const 重构_解析输入& 甲, const 重构_解析输入& 乙) {
    if (甲.句.编码 != 乙.句.编码 || 甲.原文.编码 != 乙.原文.编码 || 甲.解析器.编码 != 乙.解析器.编码 ||
        甲.规则.编码 != 乙.规则.编码 || 甲.分界依据.编码 != 乙.分界依据.编码 ||
        甲.入站双方!=乙.入站双方 || 甲.无语境依赖 != 乙.无语境依赖 || 甲.分段.size() != 乙.分段.size() || 甲.子句.size() != 乙.子句.size()) return false;
    for (std::size_t i = 0; i < 甲.分段.size(); ++i) {
        const auto& a = 甲.分段[i];
        const auto& b = 乙.分段[i];
        if (a.原文范围 != b.原文范围 || a.词条.has_value() != b.词条.has_value() ||
            (a.词条 && a.词条->编码 != b.词条->编码)) return false;
    }
    for (std::size_t i = 0; i < 甲.子句.size(); ++i) {
        const auto& a = 甲.子句[i];
        const auto& b = 乙.子句[i];
        if (a.起始词 != b.起始词 || a.结束词 != b.结束词 || a.原子结构定义.编码 != b.原子结构定义.编码 ||
            a.候选.has_value() != b.候选.has_value() || (a.候选 &&
            (a.候选->目标.编码 != b.候选->目标.编码 || a.候选->来源.编码 != b.候选->来源.编码))) return false;
    }
    return true;
}
}

答 重构_解析类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (&词_.库_ != &库_) { 回.状态 = 判::输入非法; return; }
        if (!句_.就绪_ || !词_.就绪_) { 回.状态 = 判::未初始化; return; }
        就绪_ = 初始化键(库_, 方式, 标记, 键_, 回);
    });
}

重构_片段结果 重构_解析类::查询片段(重构_自然句身份 身份,重构_材料身份 合同,重构_句界 界) const noexcept {
    return 受理<重构_片段结果>([&](重构_片段结果& 回){
        auto 组=合查(身份,合同,{&界,1},nullptr);
        static_cast<答&>(回)=std::move(组);
        if(!组.信息)return;
        if(组.信息->命中.empty()){回.状态=判::未找到;return;}
        回.候选=std::move(组.信息->命中.front());
    });
}

重构_片段组结果 重构_解析类::合查(重构_自然句身份 身份,重构_材料身份 合同,
    std::span<const 重构_句界> 范围,const 重构_名称类* 名称,变化组* 联) const noexcept {
    return 受理<重构_片段组结果>([&](重构_片段组结果& 回){
        if(!就绪_ || (名称 && !名称->就绪_)){回.状态=判::未初始化;return;}
        if(范围.empty() || 合同.编码==稳定码{} || (名称 && &名称->词_!=&词_)){回.状态=判::输入非法;return;}
        auto 句=句_.获取自然句(身份);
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
        if(!词_.核片段域(句.信息->语言,域,回))return;
        if(域.编码!=合同.编码){回.状态=判::范围未开放;return;}
        auto 据=词_.材料_.获取材料(句.信息->原文);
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
                auto 词=词_.查域内片段(实.句.语言,合同,面,&保护,名称 ? &来源 : nullptr);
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
        if(!同根复核(库_,保护,回))return;
        if(联)for(auto& 条:保护.前提)联->前提.push_back(std::move(条));
        回.信息=std::move(实);
        回.状态=判::已读;
        回.步骤=步::交付;
    });
}

bool 重构_解析类::核输入(const 重构_解析输入& 入, 答& 回) const {
    auto 句 = 句_.获取自然句(入.句);
    if (!句.信息) { 回 = std::move(static_cast<答&>(句)); return false; }
    if (句.信息->原文.编码 != 入.原文.编码) { 回.状态 = 判::引用冲突; return false; }
    if (入.无语境依赖 != (入.入站双方==稳定码{})) { 回.状态 = 判::输入非法; return false; }
    std::array 依据{入.解析器.编码, 入.规则.编码, 入.分界依据.编码};
    for (std::size_t i = 0; i < 依据.size(); ++i) {
        auto 码 = 依据[i];
        if (码 == 稳定码{}) { 回.状态 = 判::材料缺失; return false; }
        if (码 == 入.原文.编码 || std::find(依据.begin(), 依据.begin()+i, 码) != 依据.begin()+i) {
            回.状态 = 判::引用冲突; return false;
        }
        auto 据 = 词_.材料_.获取材料({码});
        if (!据.信息) { 回 = std::move(static_cast<答&>(据)); return false; }
        if (据.信息->用途 != 重构_条款::接入原文 || 据.信息->原文.empty()) { 回.状态 = 判::材料缺失; return false; }
    }
    if (!重构_词出现类::核序列(*句.信息, 入.分段, 词_.材料_, 词_, 回)) return false;
    std::size_t 数 = 0;
    for (const auto& 项 : 入.分段) if (项.词条) ++数;
    for (const auto& 项 : 入.子句) {
        if (项.原子结构定义.编码 == 入.原文.编码 || (项.候选 && 项.候选->来源.编码 == 入.原文.编码)) {
            回.状态 = 判::引用冲突; return false;
        }
        if (!重构_子句类::核子句(项, 数, 词_.材料_, 词_.场景_, 回)) return false;
    }
    return true;
}

重构_解析结果 重构_解析类::保存首次完整解析(const 重构_解析输入& 入) const noexcept {
    if(!入.无语境依赖 || 入.入站双方!=稳定码{}){
        重构_解析结果 回;回.状态=判::范围未开放;return 回;
    }
    return 办解析(入,{});
}

重构_解析结果 重构_解析类::办解析(const 重构_解析输入& 入,变化组 联) const noexcept {
    return 受理<重构_解析结果>([&](重构_解析结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (!核输入(入, 回)) return;
        读取请求 求;
        求.项.push_back(当前(入.句.编码));
        读取结果 读;
        回.步骤 = 步::定位;
        if (!取(库_, 求, 读, 回)) return;
        bool 新 = 读.逐项[0].empty();
        if (新) {
            变化组 组=std::move(联);
            if(!入.无语境依赖){
                // 整条来话只允许一个首次整句解析，重复正文不能跨出现换绑。
                读取项 域{目标引用项{入.入站双方,键_[17]}};
                if(!取保护(库_,读取请求{{域}},读,组,回))return;
                if(!读.逐项.at(0).empty()){回.状态=判::引用冲突;return;}
                auto* 空=std::get_if<集合要求>(&组.前提.back());
                if(!空){回.状态=判::内部不一致;return;}
                空->最终唯一=true;
            }
            组.前提.emplace_back(集合要求{求.项[0], std::vector<记录>{}, true});
            auto 引 = [&](本片位置 位, int 键, 稳定码 目标) {
                组.项.push_back(变化项{新字段{位, 键_[键], 端点{目标}}});
            };
            auto 数 = [&](本片位置 位, int 键, std::int64_t 值) {
                组.项.push_back(变化项{新字段{位, 键_[键], 直接值{值}}});
            };
            本片位置 本{0};
            组.项.push_back(变化项{新节点{端点{入.句.编码}, 9701}});
            引(本, 0, 键_[入.无语境依赖 ? 1 : 16]);
            if(!入.无语境依赖)引(本,17,入.入站双方);
            引(本, 5, 入.解析器.编码);
            引(本, 6, 入.规则.编码);
            引(本, 7, 入.分界依据.编码);
            std::int64_t 序 = 0;
            for (const auto& 项 : 入.分段) {
                本片位置 位{组.项.size()};
                组.项.push_back(变化项{新节点{端点{本}, ++序}});
                引(位, 0, 键_[项.词条 ? 2 : 3]);
                数(位, 8, 项.原文范围.起始);
                数(位, 9, 项.原文范围.结束);
                if (项.词条) 引(位, 10, 项.词条->编码);
            }
            序 = 0;
            for (const auto& 项 : 入.子句) {
                本片位置 位{组.项.size()};
                组.项.push_back(变化项{新节点{端点{本}, --序}});
                引(位, 0, 键_[4]);
                数(位, 11, 项.起始词);
                数(位, 12, 项.结束词);
                引(位, 13, 项.原子结构定义.编码);
                if (项.候选) {
                    引(位, 14, 项.候选->目标.编码);
                    引(位, 15, 项.候选->来源.编码);
                }
            }
            auto 总 = 组.项.size();
            回.步骤 = 步::发布;
            if (!核发表(库_.发布({std::move(组)}), 总, 回)) return;
        }
        auto 查 = 新 ? 读取当前解析(入.句) : 读解析(入.句,&联);
        if(!新 && 查.信息 && !同根复核(库_,联,回))return;
        if (!查.信息) { 失败(回, 查.状态); return; }
        if (!同义(入, 查.信息->内容) || (新 && 查.信息->编码 != 回.发表->映射.at(0).编码)) {
            失败(回, 新 ? 判::损坏 : 判::引用冲突); return;
        }
        回.信息 = std::move(查.信息);
        回.状态 = 新 ? 判::新建 : 判::复用;
        回.步骤 = 步::交付;
    });
}

重构_解析结果 重构_解析类::读取当前解析(重构_自然句身份 句) const noexcept {
    return 读解析(句,nullptr);
}
重构_解析结果 重构_解析类::读解析(重构_自然句身份 句,变化组* 联) const noexcept {
    return 受理<重构_解析结果>([&](重构_解析结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        auto 原 = 句_.获取自然句(句);
        if (!原.信息) { static_cast<答&>(回) = std::move(static_cast<答&>(原)); return; }
        读取请求 求;
        求.项.push_back(当前(句.编码));
        读取结果 读;
        回.步骤 = 步::定位;
        if (!取(库_, 求, 读, 回)) return;
        if (读.逐项[0].empty()) { 回.状态 = 判::未找到; return; }
        auto 归 = 条文内部::取边(读.逐项[0], 回);
        if (!归) return;
        const auto 原边 = *归;
        const auto 本 = 原边.目标;
        求.项.push_back(读取项{邻接项{本, 方向::入向, 边类::父子}});
        for (auto j : {0,5,6,7}) 求.项.push_back(读取项{宿主字段项{本, 键_[j]}});
        求.项.push_back(读取项{邻接项{本, 方向::出向, 边类::父子}});
        if (!取(库_, 求, 读, 回)) return;
        std::vector<外部关系> 列;
        for (auto& 项 : 读.逐项[6]) {
            auto 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
            if (!边 || 边->源 != 本 || !边->角色 || 项.编码 != 边->编码) { 回.状态 = 判::损坏; return; }
            列.push_back(*边);
        }
        std::sort(列.begin(), 列.end(), [](const auto& a, const auto& b) {
            if ((a.角色 > 0) != (b.角色 > 0)) return a.角色 > 0;
            return a.角色 > 0 ? a.角色 < b.角色 : a.角色 > b.角色;
        });
        for (const auto& 边 : 列) {
            求.项.push_back(读取项{邻接项{边.目标, 方向::入向, 边类::父子}});
            求.项.push_back(读取项{宿主字段项{边.目标, 键_[0]}});
            for (int j = 边.角色 > 0 ? 8 : 11; j <= (边.角色 > 0 ? 10 : 15); ++j)
                求.项.push_back(读取项{宿主字段项{边.目标, 键_[j]}});
        }
        求.项.push_back(读取项{宿主字段项{本,键_[17]}});
        auto 初 = std::move(读.逐项[6]);
        变化组 独;
        auto& 证=联 ? *联 : 独;
        if(!取保护(库_,求,读,证,回))return;
        回.步骤 = 步::核验;
        const auto& 行 = 读.逐项;
        if (行[6].size() != 初.size()) { 回.状态 = 判::前提变化; return; }
        for (std::size_t i = 0; i < 初.size(); ++i)
            if (初[i].全项 != 行[6][i].全项) { 回.状态 = 判::前提变化; return; }
        for (auto j : {0,1}) {
            auto 边 = 条文内部::取边(行[j], 回);
            if (!边) return;
            if (*边 != 原边 || 边->源 != 句.编码 || 边->角色 != 9701) { 回.状态 = 判::损坏; return; }
        }
        const bool 无=行.back().empty();
        if (!核引用(行[2], 本, 键_[0], 键_[无 ? 1 : 16], 回)) return;
        auto 引 = [&](std::size_t i, 稳定码 点, int j, 稳定码& 出) {
            auto 字 = 特征结构内部::单字段(行.at(i), 点, 键_[j], 回);
            if (!字) return false;
            auto 值 = std::get_if<稳定码>(&字->内容);
            if (!值 || *值 == 稳定码{}) { 回.状态 = 判::损坏; return false; }
            出 = *值;
            return true;
        };
        auto 数 = [&](std::size_t i, 稳定码 点, int j, std::int64_t& 出) {
            auto 字 = 条文内部::取值(行.at(i), 点, 键_[j], 回);
            if (!字) return false;
            auto 值 = std::get_if<std::int64_t>(字);
            if (!值) { 回.状态 = 判::损坏; return false; }
            出 = *值;
            return true;
        };
        重构_解析信息 实{};
        实.编码 = 本;
        auto& 入 = 实.内容;
        入.句 = 句;
        入.原文 = 原.信息->原文;
        入.无语境依赖=无;
        if(!无){
            if(!引(行.size()-1,本,17,入.入站双方) || !核原角色(入.入站双方,证,回))return;
            读取结果 反;
            读取项 域{目标引用项{入.入站双方,键_[17]}};
            if(!取保护(库_,读取请求{{域}},反,证,回) ||
                !核引用(反.逐项.at(0),本,键_[17],入.入站双方,回))return;
        }
        if (!引(3, 本, 5, 入.解析器.编码) || !引(4, 本, 6, 入.规则.编码) || !引(5, 本, 7, 入.分界依据.编码)) return;
        std::size_t i = 7;
        std::int64_t 段序 = 0, 子序 = 0;
        for (const auto& 边 : 列) {
            auto 父 = 条文内部::取边(行.at(i), 回);
            if (!父) return;
            if (*父 != 边 || 边.角色 != (边.角色 > 0 ? ++段序 : --子序)) { 回.状态 = 判::损坏; return; }
            auto 点 = 边.目标;
            if (边.角色 > 0) {
                重构_分段 项{};
                if (!行.at(i+4).empty()) {
                    项.词条.emplace();
                    if (!引(i+4, 点, 10, 项.词条->编码)) return;
                }
                if (!核引用(行.at(i+1), 点, 键_[0], 键_[项.词条 ? 2 : 3], 回) ||
                    !数(i+2, 点, 8, 项.原文范围.起始) || !数(i+3, 点, 9, 项.原文范围.结束)) return;
                if (项.词条) 实.词序.push_back({点, *项.词条, 项.原文范围});
                入.分段.push_back(项);
                i += 5;
            } else {
                重构_子句输入 项{};
                if (!核引用(行.at(i+1), 点, 键_[0], 键_[4], 回) || !数(i+2, 点, 11, 项.起始词) ||
                    !数(i+3, 点, 12, 项.结束词) || !引(i+4, 点, 13, 项.原子结构定义.编码)) return;
                if (!行.at(i+5).empty() || !行.at(i+6).empty()) {
                    项.候选.emplace();
                    if (!引(i+5, 点, 14, 项.候选->目标.编码) || !引(i+6, 点, 15, 项.候选->来源.编码)) return;
                }
                入.子句.push_back(项);
                实.子句.push_back({点, 项, {}});
                i += 7;
            }
        }
        if (!核输入(入, 回)) {
            if (回.状态 == 判::输入非法) 回.状态 = 判::损坏;
            return;
        }
        if(i+1!=行.size()){回.状态=判::损坏;return;}
        if(!联 && !无 && !同根复核(库_,证,回))return;
        for (auto& 项 : 实.子句)
            项.局部词序.assign(实.词序.begin()+项.定义.起始词, 实.词序.begin()+项.定义.结束词);
        回.信息 = std::move(实);
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣
namespace 海中鱼巣 {
bool 重构_解析类::核原角色(稳定码 点,变化组& 联,答& 回) const {
    // 只定位原角色所有者的既有字段。窗口关闭不改变当时的双方。
    constexpr std::array 名{"HY-Ego/7241/原接收序号/v1","HY-Ego/7241/原内部场景/v1",
        "HY-Ego/7241/原窗口副本/v1","HY-Ego/7241/原接收说话者/v1","HY-Ego/7241/原接收受话者/v1"};
    读取请求 求;
    for(auto 文:名)求.项.push_back(标记项(文));
    读取结果 读;
    if(!取保护(库_,求,读,联,回))return false;
    std::array<稳定码,5> 键{};
    求.项.clear();
    for(std::size_t j=0;j<名.size();++j){
        const auto& 行=读.逐项.at(j);
        if(行.size()!=1){回.状态=行.empty() ? 判::材料缺失 : 判::重复;return false;}
        if(!行[0].对应节点){回.状态=判::损坏;return false;}
        键[j]=*行[0].对应节点;
        if(!正确标记(行,名[j],键[j],回))return false;
        求.项.push_back(读取项{宿主字段项{点,键[j]}});
    }
    if(!取保护(库_,求,读,联,回))return false;
    auto* 字=条文内部::取值(读.逐项.at(0),点,键[0],回);
    if(!字)return false;
    auto* 序=std::get_if<std::vector<std::uint64_t>>(字);
    if(!序 || 序->size()!=1 || !序->front()){回.状态=判::损坏;return false;}
    std::array<稳定码,5> 端{点};
    for(std::size_t j=1;j<键.size();++j){
        auto* 引=特征结构内部::单字段(读.逐项.at(j),点,键[j],回);
        if(!引)return false;
        auto* 值=std::get_if<稳定码>(&引->内容);
        if(!值 || *值==稳定码{} || std::find(端.begin(),端.begin()+j,*值)!=端.begin()+j){
            回.状态=判::损坏;return false;
        }
        端[j]=*值;
    }
    读取项 域{逆查项{键[0],字段内容{*字},true},{{键[1],字段内容{端[1]}}}};
    const auto 原=读.逐项.at(0).front().编码;
    if(!取保护(库_,读取请求{{域}},读,联,回))return false;
    const auto& 同=读.逐项.at(0);
    if(同.size()!=1 || 同.front().编码!=原){回.状态=判::引用冲突;return false;}
    return true;
}
}
