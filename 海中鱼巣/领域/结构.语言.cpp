#include "结构.语言.h"
#include "结构.词条.h"
#include "结构.先天概念.h"
#include <algorithm>
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
using namespace 条文内部;
namespace {
constexpr std::int64_t 归属 = 9210;
constexpr std::array<const char*, 9> 标记{类型标记,
    "HY-Ego/4240/自然语言组织根/v1", "HY-Ego/4240/语言节点类型/v1",
    "HY-Ego/4240/语言登记键字段/v1", "HY-Ego/4240/语言出处字段/v1",
    "HY-Ego/4240/语言创建UTC纳秒字段/v1", "HY-Ego/4240/自然语言组织根类型/v1",
    "HY-Ego/2340/经确认先天定义来源/v1","HY-Ego/2340/知识来源原文/v1"};
constexpr std::array<std::size_t, 9> 类型位{0,6,0,0,0,0,0};
constexpr std::array 递归名{"HY-Ego/词典/递归来源/v1","HY-Ego/词典/递归主动作/v1",
    "HY-Ego/词典/递归根材料/v1","HY-Ego/词典/递归父/v1","HY-Ego/词典/递归释义语言/v1",
    "HY-Ego/词典/递归父消息定位/v1","HY-Ego/词典/递归行号/v1","HY-Ego/词典/递归行起点/v1",
    "HY-Ego/词典/递归起始标量/v1","HY-Ego/词典/递归结束标量/v1","HY-Ego/词典/递归词头/v1",
    "HY-Ego/词典/递归词头语种/v1"};
constexpr std::array 词义键{"HY-Ego/7232/类型化枚举词义/v1","HY-Ego/7232/词义词条/v1",
    "HY-Ego/7232/词义枚举范围/v1","HY-Ego/7232/词义枚举成员/v1","HY-Ego/7232/词义出处/v1"};
constexpr std::array 交往键{重构_表达需求类型键,"HY-Ego/7240/表达需求登记/v1",
    "HY-Ego/7240/原角色/v1","HY-Ego/7240/交往原任务/v1","HY-Ego/7240/触发需求/v1",
    "HY-Ego/7240/内部场景/v1","HY-Ego/7240/表达说话者/v1",
    "HY-Ego/7240/表达受话者/v1","HY-Ego/7240/成文语言/v1","HY-Ego/7240/内部窗口副本/v1",
    "HY-Ego/7240/第三方指代概念/v1","HY-Ego/7240/选用指代名称关系/v1",
    "HY-Ego/7240/招呼种类/v1","HY-Ego/7240/促进依据项/v1"};
constexpr std::array 述名{"HY-Ego/7232/服务陈述/原需求/v1",
    "HY-Ego/7232/服务陈述/原任务/v1",
    "HY-Ego/7232/服务陈述/服务需求/v1",
    "HY-Ego/7232/服务陈述/发生/v1",
    "HY-Ego/7232/服务陈述/空候选/v1",
    "HY-Ego/7232/服务陈述/缺失头/v1",
    "HY-Ego/7232/服务陈述/说话者/v1",
    "HY-Ego/7232/服务陈述/受话者/v1",
    "HY-Ego/7232/服务陈述/双方/v1",
    "HY-Ego/7232/服务陈述/内场/v1",
    "HY-Ego/7232/服务陈述/采用/v1",
    "HY-Ego/7232/服务陈述/语言/v1"};
constexpr std::array 述栏{&重构_服务陈述::原需求,
    &重构_服务陈述::原任务,
    &重构_服务陈述::服务需求,
    &重构_服务陈述::发生,
    &重构_服务陈述::空候选,
    &重构_服务陈述::缺失头,
    &重构_服务陈述::说话者,
    &重构_服务陈述::受话者,
    &重构_服务陈述::双方,
    &重构_服务陈述::内场,
    &重构_服务陈述::采用,
    &重构_服务陈述::语言};
constexpr std::array 问名{"HY-Ego/7232/本问任务/v1","HY-Ego/7232/信息获取需求/v1",
    "HY-Ego/7232/所问原结构/v1","HY-Ego/7232/待求位置/v1","HY-Ego/7232/待求域/v1",
    "HY-Ego/7232/询问者/v1","HY-Ego/7232/被询问者/v1","HY-Ego/7232/原问双方/v1",
    "HY-Ego/7232/原问场景限制/v1","HY-Ego/7232/原问取材来源/v1","HY-Ego/7232/原问语种/v1","HY-Ego/7232/所问结构范围/v1"};
constexpr std::array 问栏{&重构_本问::原任务,&重构_本问::补问,&重构_本问::原需求,&重构_本问::字段,
    &重构_本问::范围,&重构_本问::询问者,&重构_本问::受询者,&重构_本问::双方,&重构_本问::内场,
    &重构_本问::采用,&重构_本问::语言,&重构_本问::宿主范围};
using 版本=重构_本问::内容版本;
constexpr std::array 版本名{"HY-Ego/5170/重述主体/v1","HY-Ego/5170/重述目标/v1",
    "HY-Ego/5170/重述类型/v1","HY-Ego/5170/重述形式答据/v1","HY-Ego/5170/重述域答据/v1",
    "HY-Ego/5170/重述比较答据/v1","HY-Ego/5170/重述域/v1","HY-Ego/5170/重述比较/v1",
    "HY-Ego/5170/重述固定算法/v1","HY-Ego/5170/重述单位/v1"};
constexpr std::array 版本栏{&版本::主体,&版本::目标,&版本::类型,&版本::形式答据,&版本::域答据,
    &版本::比较答据,&版本::域,&版本::比较,&版本::固定算法,&版本::单位};
bool 问齐(const 重构_本问& 问){
    if(问.重述){
        const auto& V=*问.重述;
        if(V.主体!=问.受询者 || V.形式答据==V.域答据 || V.域答据==V.比较答据 ||
           V.形式答据==V.比较答据 || V.类型==问.字段)return false;
        for(auto 栏:版本栏)if(V.*栏==稳定码{})return false;
    }
    std::set<稳定码> 点;
    for(auto 栏:问栏)if(问.*栏==稳定码{} || !点.insert(问.*栏).second)return false;
    return true;
}
bool 已批准(std::string_view 键) { return 键 == "zh-CN" || 键 == "en"; }
}

答 重构_语言类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    首建_ = 方式 == 重构_引导方式::受控首建;
    return 受理<答>([&](答& 回) {
        if (&库_ != &材料_.库_) { 回.状态 = 判::输入非法; return; }
        if (!材料_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!初始化键(库_, 方式, 标记, 键_, 回, 类型位)) return;
        if (!初始化键(库_,方式,递归名,递归键_,回) ||
            !初始化键(库_,方式,交往键,表达键_,回) ||
            !初始化键(库_,方式,述名,述键_,回) ||
            !初始化键(库_,方式,问名,问键_,回) ||
            !初始化键(库_,方式,版本名,版本键_,回) ||
            !初始化键(库_,方式,词义键,词义键_,回))return;
        if (!材料_.同类型标记(键_[0])) { 失败(回, 判::前提变化); return; }
        就绪_ = true;
    });
}

重构_语言结果 重构_语言类::登记(std::string_view 名, bool 建立) const noexcept {
    return 受理<重构_语言结果>([&](重构_语言结果& 回) {
        if (!就绪_ || !材料_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!已批准(名)) { 回.状态 = 判::输入非法; return; }
        const auto& 根 = 键_[1];
        const std::string 键(名);
        回.步骤 = 步::定位;
        读取请求 求;
        读取项 范围{邻接项{根, 方向::出向, 边类::父子, 归属}};
        范围.同宿主.push_back({键_[3], 字段内容{直接值{键}}});
        求.项.push_back(范围);
        求.项.push_back(读取项{宿主字段项{根, 键_[0]}});
        for (auto 文 : 标记) 求.项.push_back(标记项(文));
        auto 核根 = [&](const 读取结果& 读) {
            if (!核引用(读.逐项[1], 根, 键_[0], 键_[6], 回)) return false;
            for (std::size_t i = 0; i < 标记.size(); ++i)
                if (!正确标记(读.逐项[2+i], 标记[i], 键_[i], 回)) return false;
            return true;
        };
        读取结果 读;
        if (!取(库_, 求, 读, 回) || !核根(读)) return;
        bool 新 = 读.逐项.front().empty();
        if (新 && !建立) { 回.状态 = 判::未找到; return; }
        if (新 && !首建_) { 回.状态 = 判::材料缺失; return; }
        重构_条文 据{};
        据.用途 = 重构_条款::语言登记;
        变化组 组;
        if (!材料_.收取({&据,1}, 回, 新 ? &组 : nullptr)) {
            if (回.状态 == 判::未找到) 回.状态 = 判::材料缺失;
            return;
        }
        外部关系 边{};
        if (新) {
            组.前提.emplace_back(集合要求{范围, std::vector<记录>{}, true});
            for (std::size_t i = 1; i < 求.项.size(); ++i)
                组.前提.emplace_back(集合要求{求.项[i], std::vector<记录>{*读.逐项[i].front().全项}, true});
            const auto 时 = 创建时间();
            if (时 <= 0) { 回.状态 = 判::内部不一致; return; }
            const 本片位置 本{0};
            组.项.push_back(变化项{新节点{端点{根}, 归属}});
            组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[2]}}});
            组.项.push_back(变化项{新字段{本, 键_[3], 直接值{键}}});
            组.项.push_back(变化项{新字段{本, 键_[4], 端点{据.身份.编码}}});
            组.项.push_back(变化项{新字段{本, 键_[5], 直接值{时}}});
            const auto 数 = 组.项.size();
            回.步骤 = 步::发布;
            if (!核发表(库_.发布({std::move(组)}), 数, 回)) return;
            const auto& 映 = 回.发表->映射.front();
            if (!映.父边) { 失败(回, 判::内部不一致); return; }
            边 = {*映.父边, 根, 映.编码, 边类::父子, 归属};
        } else {
            auto* 已有 = 取边(读.逐项[0], 回);
            if (!已有) return;
            边 = *已有;
        }
        auto 独读 = [&] {
            const auto& 点 = 边.目标;
            const auto 起 = 求.项.size();
            求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
            for (std::size_t i : std::array<std::size_t,4>{0,3,4,5})
                求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
            if (!取(库_, 求, 读, 回) || !核根(读)) return false;
            const auto& 项 = 读.逐项;
            auto* 出 = 取边(项[0], 回);
            if (!出) return false;
            auto* 入 = 取边(项[起], 回);
            if (!入) return false;
            if (边.源 != 根 || 边.角色 != 归属 || 边 != *入 || 边 != *出) {
                回.状态 = 判::前提变化;
                return false;
            }
            if (!核引用(项[起+1], 点, 键_[0], 键_[2], 回)
                || !核引用(项[起+3], 点, 键_[4], 据.身份.编码, 回)) return false;
            auto* 文 = 取值(项[起+2], 点, 键_[3], 回);
            if (!文) return false;
            auto* 直 = 取值(项[起+4], 点, 键_[5], 回);
            if (!直) return false;
            auto* 时 = std::get_if<std::int64_t>(直);
            if (!时 || *时 <= 0 || *文 != 直接值{键}) { 回.状态 = 判::损坏; return false; }
            回.信息 = 重构_语言信息{{点}, 边.编码, 根, 键, 据.身份, *时};
            return true;
        };
        回.步骤 = 步::独读;
        if (!独读()) {
            if (回.状态 != 判::已发表读回失败) 失败(回, 回.状态);
            return;
        }
        回.状态 = 新 ? 判::新建 : 建立 ? 判::复用 : 判::已读;
        回.步骤 = 步::交付;
    });
}

重构_语言结果 重构_语言类::建立或取得语言(std::string_view 键) noexcept { return 登记(键, true); }
重构_语言结果 重构_语言类::按登记键查询(std::string_view 键) const noexcept { return 登记(键, false); }

重构_语言结果 重构_语言类::获取语言(重构_语言身份 身份) const noexcept {
    return 受理<重构_语言结果>([&](重构_语言结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项 = {读取项{按码项{种类::节点, 身份.编码}}, 读取项{宿主字段项{身份.编码, 键_[3]}}};
        读取结果 读;
        if (!取(库_, 求, 读, 回)) return;
        if (读.逐项[0].empty()) { 回.状态 = 判::未找到; return; }
        if (读.逐项[1].empty()) { 回.状态 = 判::非本类; return; }
        auto* 直 = 取值(读.逐项[1], 身份.编码, 键_[3], 回);
        if (!直) return;
        auto* 键 = std::get_if<std::string>(直);
        if (!键 || !已批准(*键)) { 回.状态 = 判::损坏; return; }
        回 = 按登记键查询(*键);
        if (回.状态 == 判::未找到 || (回.信息 && 回.信息->身份.编码 != 身份.编码)) {
            回.状态 = 判::损坏;
            回.信息.reset();
        }
    });
}

重构_先天来源结果 重构_语言类::收取先天来源(重构_语言身份 语,const 重构_条文& 文,
    bool 建,变化组* 共同) const noexcept {
    return 受理<重构_先天来源结果>([&](重构_先天来源结果& 回){
        if(!就绪_){回.状态=判::未初始化;return;}
        if(建 && (!首建_ || 共同)){回.状态=判::范围未开放;return;}
        if(文.用途!=重构_条款::接入原文 || 文.身份.编码==稳定码{} || 文.原文.empty()){
            回.状态=判::输入非法;return;
        }
        auto 实=获取语言(语);
        if(!实.信息){static_cast<答&>(回)=std::move(实);return;}
        constexpr std::int64_t 角色=9762;
        const auto 点=语.编码,原=文.身份.编码;
        读取项 域{邻接项{点,方向::出向,边类::父子,角色},{{键_[8],字段内容{原}}}};
        读取请求 求;
        求.项={域,读取项{宿主字段项{点,键_[0]}},读取项{宿主字段项{点,键_[3]}}};
        读取结果 读;
        回.步骤=步::定位;
        if(!取(库_,求,读,回))return;
        const bool 新=读.逐项[0].empty();
        稳定码 本{};
        if(新){
            if(!建){回.状态=判::未找到;return;}
            变化组 组;
            组.前提.emplace_back(集合要求{域,std::vector<记录>{},true});
            组.前提.emplace_back(按码项{种类::节点,原});
            读取请求 前;
            前.项.assign(求.项.begin()+1,求.项.end());
            读取结果 旧;
            if(!取保护(库_,前,旧,组,回) || !核引用(旧.逐项[0],点,键_[0],键_[2],回))return;
            auto* 名=取值(旧.逐项[1],点,键_[3],回);
            if(!名)return;
            if(*名!=直接值{实.信息->登记键}){回.状态=判::前提变化;return;}
            本片位置 位{0};
            组.项.push_back(变化项{新节点{端点{点},角色}});
            组.项.push_back(变化项{新字段{位,键_[0],端点{键_[7]}}});
            组.项.push_back(变化项{新字段{位,键_[8],端点{原}}});
            回.步骤=步::发布;
            if(!核发表(库_.发布({std::move(组)}),3,回))return;
            本=回.发表->映射.front().编码;
        }else{
            auto* 边=取边(读.逐项[0],回);
            if(!边)return;
            本=边->目标;
        }
        auto 核=[&](){
            求.项.push_back(读取项{邻接项{本,方向::入向,边类::父子}});
            for(auto i:{0,8})求.项.push_back(读取项{宿主字段项{本,键_[i]}});
            读取结果 查;
            if(!(共同 ? 取保护(库_,求,查,*共同,回) : 取(库_,求,查,回)))return false;
            const auto& 项=查.逐项;
            auto* 出=取边(项[0],回);
            if(!出)return false;
            auto* 入=取边(项[3],回);
            if(!入)return false;
            auto* 名=取值(项[2],点,键_[3],回);
            if(!名)return false;
            if(*出!=*入 || 出->源!=点 || 出->角色!=角色 || 出->目标!=本 || *名!=直接值{实.信息->登记键}){
                回.状态=判::前提变化;return false;
            }
            return 核引用(项[1],点,键_[0],键_[2],回) && 核引用(项[4],本,键_[0],键_[7],回)
                && 核引用(项[5],本,键_[8],原,回);
        };
        if(!核()){if(新)失败(回,回.状态);return;}
        回.身份=重构_先天来源身份{本};
        回.状态=新 ? 判::新建 : 建 ? 判::复用 : 判::已读;
        回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣

#include "结构.存在.h"
#include <set>
namespace 海中鱼巣 {
重构_结构回执 重构_语言类::核交出站(const 重构_出站语言取材& 入, const 重构_外设窗口& 页,
    变化组& 交付) const noexcept {
    return 受理<重构_结构回执>([&](重构_结构回执& 回) {
        const bool 答复 = 入.答复原消息 != 稳定码{};
        if (入.原库 != &库_ || 入.交互场景 != 页.场景 || 入.窗口 != 页.窗口 ||
            (入.表达需求==稳定码{} && 入.交互者!=页.本窗对端) || int(答复) + int(入.关联问题 != 稳定码{}) +
            int(入.表达需求 != 稳定码{}) != 1) { 回.状态 = 判::引用冲突; return; }
        std::set<稳定码> 缺{入.语言.编码,入.语言场景,入.来源,入.具体表达,入.所用组织知识,
            入.关系实例树,入.交互场景,入.窗口,入.交互者};
        if (答复) 缺.insert(入.所用回答句式);
        for (auto 源 : {入.关联问题,入.表达需求,入.答复原消息}) if (源 != 稳定码{}) 缺.insert(源);
        if (缺.contains(稳定码{}) || 入.候选话语原文.empty() || 入.正文字段 == 稳定码{}) {
            回.状态 = 判::材料缺失; return;
        }
        auto 语 = 获取语言(入.语言);
        if (!语.信息) { 回 = std::move(语); return; }
        回.步骤 = 步::核验;
        bool 有正文 = false, 有语种 = false;
        for (const auto& 项 : 入.原始读据) {
            auto* 集 = std::get_if<集合要求>(&项);
            auto* 原 = 集 ? std::get_if<std::vector<记录>>(&集->预期) : nullptr;
            // L1 的最终唯一是发表后基数保护。保留空域、单项的原保护，仍须完整记录独立证明来源。
            if (!原 || (集->最终唯一 && 原->size() > 1) || 集->范围.只取身份 || !集->范围.附带键.empty()) {
                回.状态 = 判::输入非法; return;
            }
            for (const auto& 记 : *原) {
                if (const auto* 点=std::get_if<节点>(&记);点 && 点->编码==入.所用组织知识)缺.erase(点->编码);
                if (auto* 边 = std::get_if<外部关系>(&记)) { 缺.erase(边->源); 缺.erase(边->目标); }
                if (auto* 字 = std::get_if<字段关系>(&记)) {
                    缺.erase(字->宿主);
                    auto* 直 = std::get_if<直接值>(&字->内容);
                    auto* 文 = 直 ? std::get_if<std::string>(直) : nullptr;
                    if (字->宿主 == 入.语言.编码 && 字->键 == 键_[3] && 文 && *文 == 语.信息->登记键)
                        有语种 = true;
                    if (字->编码 == 入.正文字段) {
                        if (字->宿主 != 入.具体表达 || !文 || *文 != 入.候选话语原文) {
                            回.状态 = 判::引用冲突; return;
                        }
                        有正文 = true;
                    }
                }
            }
        }
        if (!有语种 || !有正文 || !缺.empty()) { 回.状态 = 判::材料缺失; return; }
        变化组 组;
        组.前提 = 入.原始读据;
        if (!同根复核(库_, 组, 回)) return;
        交付 = std::move(组);
        回.步骤 = 步::交付;
        回.状态 = 判::就绪;
    });
}
}

#include "校验.语言文本.h"
namespace 海中鱼巣 {
重构_表达结果 重构_语言类::读取交往表达(稳定码 E) const noexcept {
    变化组 组;
    return 办交往(E,nullptr,组);
}

重构_表达结果 重构_语言类::办交往(稳定码 E,const 重构_交往内容* 建,变化组& 组) const noexcept {
    return 受理<重构_表达结果>([&](重构_表达结果& 回){
        auto 拒=[&](判 因){失败(回,因);};
        if(!就绪_)return 拒(判::未初始化);
        if((E==稳定码{})!=bool(建) || !组.项.empty() || (建 && 组.前提.empty()))return 拒(判::输入非法);
        const auto& 键=表达键_;
        const auto 根=键_[1];
        using 数=std::int64_t;
        auto 引用=[](auto& 项){
            return std::array{&项.原角色,&项.原任务,&项.触发需求,&项.内部场景,&项.说话者,
                &项.受话者,&项.语言,&项.窗口副本,&项.第三方指代概念,&项.选用指代名称关系};
        };
        auto 合格=[&](const 重构_交往内容& 实){
            if(实.种类<1 || 实.种类>3 || 实.促进依据.size()<2 || 实.促进依据.size()>std::size_t(INT64_MAX) ||
               实.说话者==实.受话者 || 实.原任务==实.触发需求)return false;
            for(auto* 引:引用(实))if(*引==稳定码{})return false;
            for(const auto& 文:实.促进依据)if(!严格语言文本(文) || 文.find('\0')!=文.npos)return false;
            return true;
        };
        读取请求 求;读取结果 读;
        回.步骤=步::定位;
        if(建){
            if(!合格(*建))return 拒(判::输入非法);
            求.项={读取项{目标引用项{建->原角色,键[2]}},读取项{宿主字段项{建->语言,键_[0]}}};
            if(!取保护(库_,求,读,组,回) || !核引用(读.逐项.at(1),建->语言,键_[0],键_[2],回))return;
            const auto& 列=读.逐项.at(0);
            if(列.empty()){
                std::get<集合要求>(组.前提.at(组.前提.size()-2)).最终唯一=true;
                const 本片位置 位{0};
                组.项.emplace_back(变化项{新节点{}});
                auto 写=[&](端点 主,稳定码 栏,写入内容 值){组.项.emplace_back(变化项{新字段{主,栏,std::move(值)}});};
                写(位,键_[0],端点{键[0]});写(根,键[1],端点{位});
                std::size_t i=2;
                for(auto* 引:引用(*建))写(位,键[i++],端点{*引});
                写(位,键[12],直接值{建->种类});
                数 序{};
                for(const auto& 文:建->促进依据){
                    本片位置 片{组.项.size()};
                    组.项.emplace_back(变化项{新节点{端点{位},++序}});
                    写(片,键[13],直接值{文});
                }
                if(!准备发表(组,回))return;
                const auto 计=组.项.size();
                if(!核发表(库_.发布({std::move(组)}),计,回))return;
                E=回.发表->映射.at(0).编码;
                auto 后=读取交往表达(E);
                if(!后.信息)return 拒(后.状态);
                if(*后.信息!=*建)return 拒(判::前提变化);
                回.需求=E;回.信息=std::move(后.信息);回.状态=判::新建;回.步骤=步::交付;return;
            }
            if(列.size()!=1)return 拒(判::重复);
            auto* 字=列.front().全项 ? std::get_if<字段关系>(&*列.front().全项) : nullptr;
            if(!字 || 字->宿主==稳定码{})return 拒(判::损坏);
            E=字->宿主;
        }
        求.项={读取项{宿主字段项{E,键_[0]}},读取项{目标引用项{E,键[1]}}};
        for(std::size_t i=2;i<=12;++i)求.项.emplace_back(读取项{宿主字段项{E,键[i]}});
        求.项.emplace_back(读取项{邻接项{E,方向::出向,边类::父子}});
        if(!取保护(库_,求,读,组,回) || !核引用(读.逐项.at(0),E,键_[0],键[0],回) ||
           !核引用(读.逐项.at(1),根,键[1],E,回))return;
        重构_交往内容 实;
        std::size_t i=2;
        for(auto* 引:引用(实)){
            const auto& 列=读.逐项.at(i);
            auto* 字=列.size()==1 && 列.front().全项 ? std::get_if<字段关系>(&*列.front().全项) : nullptr;
            auto* 指=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if(!指 || *指==E)return 拒(判::损坏);
            if(!核引用(列,E,键[i],*指,回))return;
            *引=*指;++i;
        }
        auto* 值=取值(读.逐项.at(12),E,键[12],回);
        auto* 号=值 ? std::get_if<数>(值) : nullptr;
        if(!号)return 拒(判::损坏);
        实.种类=*号;
        std::vector<稳定码> 路(读.逐项.at(13).size());
        for(const auto& 项:读.逐项.at(13)){
            auto* 边=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
            if(!边 || 边->源!=E || 边->角色<=0 || std::size_t(边->角色)>路.size() ||
                路[边->角色-1]!=稳定码{} || 边->目标==稳定码{})return 拒(判::损坏);
            路[边->角色-1]=边->目标;
        }
        求.项={读取项{目标引用项{实.原角色,键[2]}},读取项{宿主字段项{实.语言,键_[0]}}};
        for(auto 点:路)求.项.push_back(读取项{宿主字段项{点,键[13]}});
        if(!取保护(库_,求,读,组,回) || !核引用(读.逐项.at(0),E,键[2],实.原角色,回) ||
           !核引用(读.逐项.at(1),实.语言,键_[0],键_[2],回))return;
        for(std::size_t j=0;j<路.size();++j){
            auto* 直=取值(读.逐项.at(j+2),路[j],键[13],回);
            auto* 文=直 ? std::get_if<std::string>(直) : nullptr;
            if(!文)return 拒(判::损坏);
            实.促进依据.push_back(*文);
        }
        if(!合格(实))return 拒(判::损坏);
        if(建 && 实!=*建)return 拒(判::引用冲突);
        if(!同根复核(库_,组,回))return;
        回.信息=std::move(实);回.需求=E;回.状态=建 ? 判::复用 : 判::已读;回.步骤=步::交付;
    });
}
}

namespace 海中鱼巣 {
重构_枚举词义结果 重构_语言类::办枚举义(const 重构_词条类& 词,const 重构_先天概念类& 图,
    重构_语言身份 语,稳定码 W,int 槽,稳定码 域,const 重构_枚举词义* 入,变化组* 联) const noexcept {
    return 受理<重构_枚举词义结果>([&](重构_枚举词义结果& 回){
        if(!就绪_ || (入 && (!首建_ || 联))){回.状态=判::范围未开放;return;}
        if(&词.语言_!=this || &词.库_!=&库_ || W==稳定码{} || 域==稳定码{} ||
           (入 && (入->词!=W || 入->范围!=域 || 入->出处.empty()))){回.状态=判::输入非法;return;}
        auto 错=[&](答& x){static_cast<答&>(回)=std::move(x);};
        auto 范=图.读取(槽,域);
        if(范.状态!=判::已读)return 错(范);
        const auto& 定=范.定义.at(槽);
        const auto& 枚=定.参数;
        if(定.形状!=重构_先天形状::基础 || 定.身份!=域 || 枚.size()<2 || 枚.front()!=8){
            回.状态=判::非本类;return;
        }
        auto 合法=[&](std::int64_t v){return std::count(枚.begin()+1,枚.end(),v)==1;};
        if(入 && !合法(入->成员)){回.状态=判::输入非法;return;}
        变化组 组;
        auto 字=词.取键({W},&组);
        if(!字.键)return 错(字);
        auto 约=材料_.读取规范化合同();
        if(!约.信息)return 错(约);
        if(字.键->语言!=语.编码 || 字.键->合同!=约.信息->字节精确.身份.编码){
            回.状态=判::引用冲突;return;
        }
        constexpr std::int64_t 角色=9763;
        const auto& k=词义键_;
        // 沿 W 的具名反引定向定位，避免在语种全部子项上逐个判词。
        读取项 界{目标引用项{W,k[1]},{{k[2],字段内容{域}}}};
        读取请求 求;
        求.项={界,读取项{宿主字段项{语.编码,键_[0]}},词.生存范围(W)};
        读取结果 查;
        if(!取保护(库_,求,查,组,回) || !核引用(查.逐项.at(1),语.编码,键_[0],键_[2],回))return;
        if(!词.核生存(W,查.逐项.at(2),回))return;
        std::set<std::int64_t> 见;
        std::vector<重构_枚举词义> 候;
        for(const auto& 行:查.逐项.front()){
            const auto* 反=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
            if(!反 || 反->键!=k[1] || 反->内容!=字段内容{W}){回.状态=判::损坏;return;}
            const auto 本=反->宿主;
            读取请求 逐;
            逐.项.push_back(读取项{邻接项{本,方向::入向,边类::父子}});
            for(auto 键:{键_[0],k[1],k[2],k[3],k[4]})逐.项.push_back(读取项{宿主字段项{本,键}});
            读取结果 读;
            if(!取保护(库_,逐,读,组,回))return;
            auto& a=读.逐项;
            auto* 父=取边(a.at(0),回);
            if(!父 || !核引用(a.at(1),本,键_[0],k[0],回) || !核引用(a.at(2),本,k[1],W,回) ||
                !核引用(a.at(3),本,k[2],域,回))return;
            auto* 整=取值(a.at(4),本,k[3],回);
            if(!整)return;
            auto* 文=取值(a.at(5),本,k[4],回);
            if(!文)return;
            auto* v=std::get_if<std::int64_t>(整);
            auto* 据=std::get_if<std::string>(文);
            if(父->源!=语.编码 || 父->目标!=本 || 父->角色!=角色 ||
                !v || !据 || 据->empty() || !合法(*v) || !见.insert(*v).second){
                回.状态=判::损坏;return;
            }
            if(入 && 入->成员==*v && 入->出处!=*据){回.状态=判::引用冲突;return;}
            候.push_back({本,W,域,*v,*据});
        }
        if(入 && !见.contains(入->成员)){
            auto 唯=界;
            唯.同宿主.push_back({k[3],字段内容{直接值{入->成员}}});
            组.前提.emplace_back(集合要求{唯,std::vector<记录>{},true});
            const 本片位置 位{0};
            组.项.push_back(变化项{新节点{端点{语.编码},角色}});
            组.项.push_back(变化项{新字段{位,键_[0],端点{k[0]}}});
            组.项.push_back(变化项{新字段{位,k[1],端点{W}}});
            组.项.push_back(变化项{新字段{位,k[2],端点{域}}});
            组.项.push_back(变化项{新字段{位,k[3],直接值{入->成员}}});
            组.项.push_back(变化项{新字段{位,k[4],直接值{入->出处}}});
            if(!准备发表(组,回) || !核发表(库_.发布({std::move(组)}),6,回))return;
            auto 复=办枚举义(词,图,语,W,槽,域,nullptr,nullptr);
            if(!复.项){失败(回,复.状态);return;}
            if(std::none_of(复.项->begin(),复.项->end(),[&](const auto& x){
                return x.身份==回.发表->映射.front().编码 && x.成员==入->成员 && x.出处==入->出处;
            })){失败(回,判::前提变化);return;}
            回.项=std::move(复.项);回.状态=判::新建;
        }else{
            if(联){for(auto& 条:组.前提)联->前提.push_back(std::move(条));}
            else if(!同根复核(库_,组,回))return;
            回.项.emplace(std::move(候));回.状态=入 ? 判::复用 : 判::已读;
        }
        回.步骤=步::交付;
    });
}
}

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
稳定码 重构_语言类::组织范围(std::int64_t 角色,读取项 子类,读取请求& 求) const {
    const auto 根=键_[1];
    求.项={读取项{邻接项{根,方向::出向,边类::父子,角色}},标记项(标记[1]),读取项{宿主字段项{根,键_[0]}},
        std::move(子类),标记项(标记[0]),标记项(标记[6])};
    return 根;
}
bool 重构_语言类::核组织范围(const 读取结果& 读,答& 回) const {
    return 正确标记(读.逐项.at(1),标记[1],键_[1],回) && 核引用(读.逐项.at(2),键_[1],键_[0],键_[6],回)
        && 正确标记(读.逐项.at(4),标记[0],键_[0],回) && 正确标记(读.逐项.at(5),标记[6],键_[6],回);
}
}

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
读取项 重构_语言类::登记键范围(稳定码 语) const {
    return 读取项{宿主字段项{语,键_[3]}};
}
bool 重构_语言类::核语种类型(const std::vector<命中>& 行,稳定码 语,稳定码 类,答& 回) const {
    return 核引用(行,语,类,键_[2],回);
}
bool 重构_语言类::核登记键(const std::vector<命中>& 行,稳定码 语,std::string_view 期,答& 回) const {
    auto* 语名=条文内部::取值(行,语,键_[3],回);
    if(!语名)return false;
    const auto* 文=std::get_if<std::string>(语名);
    if(!文 || *文!=期){回.状态=判::引用冲突;return false;}
    return true;
}
}

namespace 海中鱼巣 {
bool 重构_语言类::按表达取源(稳定码 E,重构_表达来源& 出,变化组& 组,答& 回) const {
    出.emplace<std::monostate>();
    auto 拒=[&](判 错=判::损坏){失败(回,错);return false;};
    if(!就绪_ || E==稳定码{} || !组.项.empty())return 拒(判::输入非法);
    读取请求 求{{读取项{宿主字段项{E,键_[0]}},读取项{目标引用项{E,表达键_[1]}},读取项{宿主字段项{E,表达键_[12]}}}};
    for(auto K:问键_)求.项.emplace_back(读取项{宿主字段项{E,K}});
    // 招呼种类被破坏时，仍不能让残余交往字段混入本问。
    const auto 版始=求.项.size();
    for(auto K:版本键_)求.项.emplace_back(读取项{宿主字段项{E,K}});
    const auto 述始=求.项.size();
    for(auto K:述键_)求.项.emplace_back(读取项{宿主字段项{E,K}});
    const auto 交始=求.项.size();
    for(size_t i=2;i<12;++i)求.项.emplace_back(读取项{宿主字段项{E,表达键_[i]}});
    求.项.emplace_back(读取项{邻接项{E,方向::出向,边类::父子}});
    读取结果 读;
    if(!取保护(库_,求,读,组,回) || !核引用(读.逐项.at(0),E,键_[0],表达键_[0],回) ||
       !核引用(读.逐项.at(1),键_[1],表达键_[1],E,回))return false;
    if(!读.逐项.at(2).empty()){
        for(size_t i=3;i<交始;++i)if(!读.逐项.at(i).empty())return 拒();
        auto 另=办交往(E,nullptr,组);
        if(!另.信息){回=std::move(另);return false;}
        出=std::move(*另.信息);return true;
    }
    for(size_t i=交始;i<求.项.size();++i)if(!读.逐项.at(i).empty())return 拒();
    if(!读.逐项.at(述始).empty()){
        for(size_t i=3;i<述始;++i)if(!读.逐项.at(i).empty())return 拒();
        重构_服务陈述 述;
        std::set<稳定码> 已{E};
        for(size_t i=0;i<述栏.size();++i){
            auto& 列=读.逐项.at(述始+i);
            auto* 字=列.size()==1 && 列.front().全项 ? std::get_if<字段关系>(&*列.front().全项) : nullptr;
            auto* 值=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if(!值 || *值==稳定码{} || !已.insert(*值).second || !核引用(列,E,述键_[i],*值,回))return 拒();
            述.*述栏[i]=*值;
        }
        出=述;return true;
    }
    for(size_t i=述始;i<交始;++i)if(!读.逐项.at(i).empty())return 拒();
    重构_本问 问;
    for(size_t i=0;i<问栏.size();++i){
        const auto& 列=读.逐项.at(3+i);
        auto* 字=列.size()==1 && 列.front().全项 ? std::get_if<字段关系>(&*列.front().全项) : nullptr;
        auto* 点=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
        if(!点 || *点==E)return 拒();
        if(!核引用(列,E,问键_[i],*点,回))return false;
        问.*问栏[i]=*点;
    }
    for(size_t i=0;i<版本栏.size();++i){
        const auto& 列=读.逐项.at(版始+i);
        if(列.empty()){if(问.重述)return 拒();continue;}
        if(!i)问.重述.emplace();
        if(!问.重述 || 列.size()!=1 || !列.front().全项)return 拒();
        auto* 字=std::get_if<字段关系>(&*列.front().全项);
        auto* 点=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
        if(!点 || *点==E || !核引用(列,E,版本键_[i],*点,回))return 拒();
        (*问.重述).*版本栏[i]=*点;
    }
    if(!问齐(问))return 拒();
    读取结果 语;
    if(!取保护(库_,读取请求{{读取项{宿主字段项{问.语言,键_[0]}}}},语,组,回) ||
       !核引用(语.逐项.at(0),问.语言,键_[0],键_[2],回))return false;
    出=问;return true;
}
bool 重构_语言类::办服务陈述(const 重构_服务陈述& 述,稳定码& E,变化组& 联,答& 回,bool 建) const {
    auto 拒=[&](判 因=判::引用冲突){失败(回,因);return false;};
    if(!就绪_ || 联.前提.empty() || !联.项.empty())return 拒(判::输入非法);
    std::set<稳定码> 已;
    for(auto 栏:述栏)if(述.*栏==稳定码{} || !已.insert(述.*栏).second)return 拒();
    读取结果 读;
    if(!取保护(库_,读取请求{{读取项{目标引用项{述.原需求,述键_[0]}},
        读取项{宿主字段项{述.语言,键_[0]}}}},读,联,回) ||
       !核引用(读.逐项.at(1),述.语言,键_[0],键_[2],回))return false;
    const auto& 列=读.逐项.at(0);
    if(!列.empty()){
        auto* 字=列.size()==1 && 列.front().全项 ? std::get_if<字段关系>(&*列.front().全项) : nullptr;
        if(!字 || 字->编码!=列.front().编码 || 字->键!=述键_[0] || 字->内容!=字段内容{述.原需求} ||
           (E!=稳定码{} && 字->宿主!=E))return 拒();
        重构_表达来源 源;
        if(!按表达取源(字->宿主,源,联,回))return false;
        auto* 原=std::get_if<重构_服务陈述>(&源);
        if(!原 || *原!=述)return 拒();
        if(!同根复核(库_,联,回))return false;
        E=字->宿主;return true;
    }
    if(!建 || E!=稳定码{})return 拒(判::材料缺失);
    std::get<集合要求>(联.前提.at(联.前提.size()-2)).最终唯一=true;
    本片位置 位{0};
    联.项.emplace_back(变化项{新节点{}});
    联.项.emplace_back(变化项{新字段{位,键_[0],端点{表达键_[0]}}});
    联.项.emplace_back(变化项{新字段{键_[1],表达键_[1],端点{位}}});
    for(size_t i=0;i<述栏.size();++i)
        联.项.emplace_back(变化项{新字段{位,述键_[i],端点{述.*述栏[i]}}});
    if(!准备发表(联,回) || !核发表(库_.发布({std::move(联)}),3+述栏.size(),回))return false;
    联={};
    读取结果 再;
    if(!取保护(库_,读取请求{{读取项{目标引用项{述.原需求,述键_[0]}}}},再,联,回))return false;
    return 办服务陈述(述,E,联,回,false);
}

bool 重构_语言类::查本问(const 重构_本问& 问,稳定码& 出,变化组& 组,答& 回) const {
    出={};
    if(!就绪_ || !问齐(问) || !组.项.empty()){失败(回,判::输入非法);return false;}
    读取结果 读;
    if(!取保护(库_,读取请求{{读取项{目标引用项{问.原任务,问键_[0]}}}},读,组,回))return false;
    for(const auto& 项:读.逐项.at(0)){
        auto* 字=项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
        if(!字 || 字->编码!=项.编码 || 字->键!=问键_[0] || 字->内容!=字段内容{问.原任务}){
            失败(回,判::损坏);return false;
        }
        重构_表达来源 实源;
        if(!按表达取源(字->宿主,实源,组,回))return false;
        const auto* 原=std::get_if<重构_本问>(&实源);
        if(!原 || 原->原任务!=问.原任务 || 原->补问!=问.补问){失败(回,判::引用冲突);return false;}
        if(*原!=问){
            // 同一单栏不因语种或重新定位双方而产生第二次发问资格。
            if(原->原需求==问.原需求 && 原->字段==问.字段){
                失败(回,判::引用冲突);return false;
            }
            continue;
        }
        if(出!=稳定码{}){失败(回,判::重复);return false;}
        出=字->宿主;
    }
    return true;
}
// 只供任务所有者在同一 X 上核动作后组装，发布权仍在原任务。
bool 重构_语言类::参加本问(const 重构_本问& 问,本片位置& 位,变化组& 组,答& 回) const {
    if(组.前提.empty()){失败(回,判::材料缺失);return false;}
    稳定码 旧{};
    if(!查本问(问,旧,组,回))return false;
    if(旧!=稳定码{}){失败(回,判::前提变化);return false;}
    读取结果 语;
    if(!取保护(库_,读取请求{{读取项{宿主字段项{问.语言,键_[0]}}}},语,组,回) ||
       !核引用(语.逐项.at(0),问.语言,键_[0],键_[2],回))return false;
    位=本片位置{组.项.size()};
    组.项.emplace_back(变化项{新节点{}});
    组.项.emplace_back(变化项{新字段{位,键_[0],端点{表达键_[0]}}});
    组.项.emplace_back(变化项{新字段{键_[1],表达键_[1],端点{位}}});
    for(size_t i=0;i<问栏.size();++i)
        组.项.emplace_back(变化项{新字段{位,问键_[i],端点{问.*问栏[i]}}});
    if(问.重述)for(size_t i=0;i<版本栏.size();++i)
        组.项.emplace_back(变化项{新字段{位,版本键_[i],端点{(*问.重述).*版本栏[i]}}});
    return true;
}
}

namespace 海中鱼巣 {
bool 重构_语言类::办递归来源(const 重构_递归词段& 段,稳定码& 出,变化组& 联,答& 回,bool 建) const {
    const auto& K=递归键_;
    const std::array 引{K[0],段.主动作,段.根材料,段.父,段.语言};
    auto 拒=[&](判 由=判::引用冲突){回.状态=由;return false;};
    if(段.行号<0 || 段.行首<0 || 段.起<0 || 段.止<=段.起 || 段.词面.empty() ||
       段.父消息==稳定码{} || std::find(引.begin(),引.end(),稳定码{})!=引.end())return 拒(判::输入非法);
    auto 定位=段.父消息.转十进制();
    if(auto* 错=std::get_if<结论>(&定位))return 拒(映射失败(*错));
    const std::array<直接值,7> 材{std::get<std::string>(定位),段.行号,段.行首,段.起,段.止,段.词面,std::string{"zh"}};
    读取结果 读;
    if(!取保护(库_,读取请求{{读取项{目标引用项{段.父,K[3]}}}},读,联,回))return false;
    稳定码 本{};
    for(const auto& 行:读.逐项.front()){
        auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
        if(!字 || 字->宿主==稳定码{})return 拒(判::损坏);
        const auto E=字->宿主;
        读取请求 求;读取结果 复;
        for(size_t i=0;i<K.size();++i)求.项.emplace_back(读取项{宿主字段项{E,i ? K[i] : 键_[0]}});
        if(!取保护(库_,求,复,联,回))return false;
        for(size_t i=0;i<引.size();++i)
            if(!核引用(复.逐项.at(i),E,i ? K[i] : 键_[0],引[i],回))return false;
        bool 同=true;
        for(size_t i=0;i<材.size();++i){
            auto* 实=取值(复.逐项.at(5+i),E,K[5+i],回);
            if(!实 || 实->index()!=材[i].index())return 拒(判::损坏);
            if(*实!=材[i]){
                if(i==0 || i==1 || i==3 || i==4)同=false;
                else if(同 && i>=5)return 拒();
                else if(i==2 && 同)return 拒();
            }
        }
        if(!同)continue;
        if(本!=稳定码{})return 拒(判::重复);
        本=E;
    }
    if(本!=稳定码{}){
        if(出!=稳定码{} && 出!=本)return 拒();
        if(!同根复核(库_,联,回))return false;
        出=本;return true;
    }
    if(!建 || 出!=稳定码{})return 拒(判::未找到);
    if(!联.项.empty())return 拒(判::输入非法);
    本片位置 位{0};
    联.项.emplace_back(变化项{新节点{}});
    for(size_t i=0;i<引.size();++i)联.项.emplace_back(变化项{新字段{位,i ? K[i] : 键_[0],端点{引[i]}}});
    for(size_t i=0;i<材.size();++i)联.项.emplace_back(变化项{新字段{位,K[5+i],材[i]}});
    if(!准备发表(联,回))return false;
    const auto 总=联.项.size();
    if(!核发表(库_.发布({std::move(联)}),总,回))return false;
    出=回.发表->映射.at(0).编码;联={};
    return 办递归来源(段,出,联,回,false);
}
}
