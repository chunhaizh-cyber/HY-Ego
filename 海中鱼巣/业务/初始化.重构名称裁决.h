#pragma once
#include "../领域/结构.名称.h"
#include "世界树.引用组合.h"
#include "初始化.概念名称.h"
#include "解释.初始化最小结构.h"
#include "初始化.二次定义.h"
#include "初始化.语法.h"
#include "../领域/结构.先天概念.h"
#include <sstream>

namespace 海中鱼巣 {
enum class 重构_名称原件 { 最小结构, 存在组成, 交互场景 };
struct 重构_名称批结果 : 重构_结构回执 {
    std::vector<重构_名称结果> 逐项;
    std::vector<重构_材料结果> 词面;
    std::vector<重构_词条结果> 词条;
    std::size_t 完成数{};
};

struct 重构_字段名称 {
    基础数据::稳定码 字段{},范围{};
    std::vector<重构_名称身份> 中文;
};
struct 重构_字段名称结果 : 重构_名称批结果 {
    std::map<int,重构_字段名称> 字段;
};
struct 重构_二次命名结果 : 重构_名称批结果 { 重构_二次结果 定义; };
struct 重构_颜色命名结果 : 重构_名称批结果 {
    重构_概念身份 精确点{};
    重构_颜色成员结果 有限域;
};
struct 重构_计量命名结果 : 重构_名称批结果 {
    std::vector<重构_计量结果> 计量;
    std::vector<重构_规则身份> 引用;
    重构_先天类型结果 数量;
};

struct 重构_声明命名结果 : 重构_名称批结果 { 重构_待完善结果 概念; };

struct 重构_种子名称 {
    std::size_t 定义编号;
    初始化源范围 范围;
    重构_概念身份 目标{};
};
struct 重构_结构化声明 {
    重构_概念身份 父{};
    重构_三分量区间 区间{};
    std::array<bool,3> 已给{};
    std::vector<std::size_t> 定义编号;
    std::vector<重构_种子名称> 名称;
    重构_结构子域结果 子;
};
struct 重构_种子名称结果 : 重构_名称批结果 {
    重构_材料结果 原件;
    std::vector<重构_种子名称> 来源;
    std::vector<重构_结构化声明> 声明组;
    std::size_t 已核定义{};
    std::optional<初始化解释诊断> 诊断;
};

// 初始化.概念名称的显式先天标准词面与别名。仅开放已具备同库定义的目标。
class 重构_名称初始化 final {
    using 判=重构_结构结论;
    using 款=重构_条款;
    using 答=重构_结构回执;
    using 件=重构_名称原件;
    using 型=重构_非标量来源;
    struct 声明 { 件 原件; 款 词面; 型 目标; 重构_名称角色 角色; };
    // 原初始化的名称关系角色均为别名。类型来自登记槽，原文只证明词面。
    static constexpr std::array 批{
        声明{件::最小结构,款::种子标准,型::RGB颜色,重构_名称角色::别名},
        声明{件::最小结构,款::种子十四,型::RGB颜色,重构_名称角色::别名},
        声明{件::最小结构,款::种子十五,型::RGB颜色,重构_名称角色::别名},
        声明{件::存在组成,款::组成词面,型::所属整体,重构_名称角色::别名},
        声明{件::交互场景,款::交互词面,型::交互者,重构_名称角色::别名},
        声明{件::交互场景,款::场景词面,型::所在场景,重构_名称角色::别名},
        声明{件::交互场景,款::参与词面,型::参与交互者,重构_名称角色::别名}
    };
    friend class 重构_权限人初始化;
    static bool 同源服务(const 重构_名称类& 名称,const 重构_词条类& 词条,const 重构_不可变材料类& 材料,
        const 重构_组成服务& 服务,bool 建) noexcept {
        return 名称.就绪_ && &名称.词_==&词条 && &词条.材料_==&材料 && &词条.类型_==&服务.类型 &&
            &词条.场景_==&服务.场景 && &词条.特征_==&服务.特征 && &名称.状态_==&服务.状态 &&
            (!建 || 名称.首建_);
    }
    static auto 中文(const 重构_词条类& 词条) noexcept { return 词条.语言_.按登记键查询("zh-CN"); }
    static 重构_名称结果 核交(重构_名称类& 名称,const 重构_名称裁决& 决,bool 建) noexcept {
        return 定键内部::受理<重构_名称结果>([&](重构_名称结果& 回){
            if(建){回=重构_世界树引用组合::首次绑定(名称,决);return;}
            auto 列=名称.按词条(决.词条);
            if(!列.项){static_cast<答&>(回)=std::move(列);return;}
            std::optional<重构_名称身份> 码;
            for(const auto& 名:*列.项){
                const auto& 据=名.裁决;
                if(据.目标!=决.目标 || 据.语言.编码!=决.语言.编码 || 据.角色!=决.角色)continue;
                if(码){回.状态=判::重复;return;}
                码=名.身份;
            }
            if(!码){回.状态=判::未找到;return;}
            基础数据::变化组 保护;
            重构_名称类::已核名称 核{};
            回=重构_世界树引用组合::核绑定(名称,*码,决,保护,核,false);
        });
    }
    // 先由同一语言和合同限定上位词面，再把完整候选域带入声明身份的保护。
    static bool 核声明上位(重构_名称类& 名称,重构_语言身份 语,重构_材料身份 合同,
        重构_概念身份 上位,基础数据::变化组& 保护,答& 回) {
        const auto& 词条=名称.词_;
        重构_条文来源 来源{};
        auto 词=词条.查域内片段(语,合同,装配温度声明::类型,&保护,&来源);
        if(!词.信息){回=std::move(词);return false;}
        std::map<基础数据::稳定码,重构_非标量类型信息> 特征组;
        std::map<基础数据::稳定码,重构_指代定义> 指代组;
        重构_名称类::已核词 证{*词.信息,来源,装配温度声明::类型,保护,特征组,指代组};
        auto 列=名称.列出(词.信息->身份.编码,false,&证);
        if(!列.项){回=std::move(列);return false;}
        if(列.项->empty()){回.状态=判::材料缺失;return false;}
        if(列.项->size()!=1){回.状态=判::重复;return false;}
        const auto& 实=列.项->front().裁决;
        const auto* 父=std::get_if<重构_概念身份>(&实.目标);
        if(!父 || *父!=上位 || 实.语言.编码!=语.编码){回.状态=判::引用冲突;return false;}
        return true;
    }

    static 重构_声明命名结果 办理装配(重构_名称类& 名称,重构_词条类& 词条,
        重构_不可变材料类& 材料,bool 建,bool 待定) noexcept {
        return 定键内部::受理<重构_声明命名结果>([&](重构_声明命名结果& 回){
            if(!名称.就绪_){回.状态=判::未初始化;return;}
            if(&名称.词_!=&词条 || &词条.材料_!=&材料 || (建 && !名称.首建_)){回.状态=判::输入非法;return;}
            auto 语=中文(词条);
            if(!语.信息){static_cast<答&>(回)=std::move(语);return;}
            auto 合=材料.读取规范化合同();
            if(!合.信息){static_cast<答&>(回)=std::move(合);return;}
            const auto 中文码=语.信息->身份;
            const auto 合同=合.信息->字节精确.身份;
            const auto& 类型=词条.类型_;
            auto 父=类型.读取先天类型(重构_治理类型来源::温度);
            if(!父.信息){词条内部::交付概念失败(父,回);return;}
            if(!父.信息->单位){回.状态=判::损坏;return;}
            std::array 目标{*父.信息->单位,父.信息->身份};
            using 温=装配温度声明;
            const auto 文字=待定 ? std::array{温::主名,温::别名} : std::array{温::单位,温::类型};
            const auto 证=待定 ? "装配.普通应用.初始化水温具名概念" : "装配.普通应用.首版温度";
            基础数据::变化组 保护;
            if(待定 && !核声明上位(名称,中文码,合同,父.信息->身份,保护,回))return;
            回.逐项.resize(2);回.词面.resize(2);回.词条.resize(2);
            for(std::size_t i=0;i<文字.size();++i){
                auto& 文=回.词面[i];
                auto& 词=回.词条[i];
                文=材料.取声明词面(证,"首版温度定义",static_cast<std::int64_t>(i+1),文字[i],建);
                if(!文.信息){static_cast<答&>(回)=文;return;}
                重构_规范化输入 入{中文码,合同,文.信息->身份,文.信息->原文};
                词=建 ? 重构_世界树引用组合::建立或取得词条(词条,入) : 词条.查询(入);
                if(!词.信息){static_cast<答&>(回)=词;return;}
            }
            bool 新=false;
            if(待定){
                if(建){
                    auto 文=材料.取声明原文(证,温::原文,true,nullptr);
                    if(!文.信息){static_cast<答&>(回)=std::move(文);return;}
                    auto 源=词条.语言_.收取先天来源(中文码,*文.信息,true);
                    if(!源.身份){static_cast<答&>(回)=std::move(源);return;}
                }
                auto 文=材料.取声明原文(证,温::原文,false,&保护);
                if(!文.信息){static_cast<答&>(回)=std::move(文);return;}
                auto 源=词条.语言_.收取先天来源(中文码,*文.信息,false,&保护);
                if(!源.身份){static_cast<答&>(回)=std::move(源);return;}
                auto 主=词条.依赖读取(回.词条[0].信息->身份,&保护);
                if(!主.信息){static_cast<答&>(回)=std::move(主);return;}
                重构_待完善声明 入{{},父.信息->身份,源.身份->编码,主.信息->身份.编码};
                auto& 身=回.概念;
                身=类型.取待完善(入.来源,{},建 ? &入 : nullptr,&保护);
                if(!身.信息){static_cast<答&>(回)=身;return;}
                if(!建 && !定键内部::同根复核(词条.库_,保护,回))return;
                入.身份=身.信息->身份;
                if(入!=*身.信息){回.状态=判::引用冲突;return;}
                新=身.状态==判::新建;
                目标.fill(入.身份);
                auto 有=名称.按概念(入.身份);
                if(!有.项){static_cast<答&>(回)=std::move(有);return;}
                for(const auto& 名:*有.项){
                    const auto W=名.裁决.词条.编码;
                    if(W!=入.词条 && W!=回.词条[1].信息->身份.编码){回.状态=判::引用冲突;return;}
                }
            }
            for(std::size_t i=0;i<目标.size();++i){
                auto W=回.词条[i].信息->身份;
                auto 旧=名称.按词条(W);
                if(!旧.项){static_cast<答&>(回)=std::move(旧);return;}
                for(const auto& 名:*旧.项){
                    const auto* 类=std::get_if<重构_概念身份>(&名.裁决.目标);
                    if(!类 || *类!=目标[i] || 旧.项->size()!=1 || 名.裁决.角色!=重构_名称角色::别名){
                        回.状态=判::引用冲突;return;
                    }
                }
                auto& 项=回.逐项[i];
                项=核交(名称,{目标[i],W,中文码,重构_名称角色::别名,回.词面[i].信息->来源},建);
                if(!项.信息){static_cast<答&>(回)=项;return;}
                auto 正=名称.按词条(W);
                auto 反=名称.按概念(目标[i]);
                const auto N=项.信息->身份.编码;
                const auto 错=[&](判 因){项.信息.reset();定键内部::失败(项,因);static_cast<答&>(回)=项;};
                if(!正.项 || !反.项){错(!正.项 ? 正.状态 : 反.状态);return;}
                std::size_t 数=0,同语=0;
                for(const auto& 名:*反.项){
                    if(名.身份.编码==N)++数;
                    if(名.裁决.语言.编码==中文码.编码)++同语;
                }
                if(正.项->size()!=1 || 正.项->front().身份.编码!=N || 数!=1 || (!待定 && !i && 同语!=1)){
                    错(判::引用冲突);return;
                }
                新|=项.状态==判::新建;
                ++回.完成数;
            }
            回.状态=建 ? (新 ? 判::新建 : 判::复用) : 判::已读;
            回.步骤=重构_结构步骤::交付;
        });
    }
public:
    static 重构_声明命名结果 办理计量名称(重构_名称类& 名称,重构_词条类& 词条,
        重构_不可变材料类& 材料,bool 建) noexcept { return 办理装配(名称,词条,材料,建,false); }
    static 重构_声明命名结果 办理声明名称(重构_名称类& 名称,重构_词条类& 词条,
        重构_不可变材料类& 材料,bool 建) noexcept { return 办理装配(名称,词条,材料,建,true); }

    static 重构_名称结果 签发(重构_名称类& 名称,重构_词条身份 词,款 依据) noexcept {
        return 定键内部::受理<重构_名称结果>([&](重构_名称结果& 回){
            if(!名称.就绪_){回.状态=判::未初始化;return;}
            const 声明* 项=nullptr;
            for(const auto& 条:批)if(条.词面==依据){项=&条;break;}
            if(!项){回.状态=判::范围未开放;return;}
            auto& 词条=名称.词_;
            auto 文=词条.材料_.读取原文(依据);
            if(!文.信息){static_cast<答&>(回)=std::move(文);return;}
            auto 实=词条.获取词条(词);
            if(!实.信息){static_cast<答&>(回)=std::move(实);return;}
            // 材料所有者已核整文、位置、版本及片段。词条所有者已核zh-CN与规范化合同。
            if(文.信息->身份.编码!=实.信息->词面.编码 || 文.信息->来源.节点!=实.信息->来源 ||
                文.信息->用途!=依据){回.状态=判::输入非法;return;}
            auto 类=词条.类型_.读取非标量类型(项->目标);
            if(!类.信息){词条内部::交付概念失败(类,回);return;}
            回=重构_世界树引用组合::首次绑定(名称,{类.信息->身份,词,实.信息->语言,项->角色,文.信息->来源});
        });
    }

    static 重构_名称批结果 办理(重构_名称类& 名称,重构_词条类& 词条,重构_不可变材料类& 材料,
        件 原件,std::string_view 种子,bool 建立) noexcept {
        return 定键内部::受理<重构_名称批结果>([&](重构_名称批结果& 回){
            if(!名称.就绪_){回.状态=判::未初始化;return;}
            if(&名称.词_!=&词条 || &词条.材料_!=&材料 || 建立==种子.empty() || (建立 && !名称.首建_)){
                回.状态=判::输入非法;return;
            }
            auto 语=词条.语言_.按登记键查询("zh-CN");
            if(!语.信息){static_cast<答&>(回)=std::move(语);return;}
            auto 合=材料.读取规范化合同();
            if(!合.信息){static_cast<答&>(回)=std::move(合);return;}
            bool 新=false;
            std::size_t 数=0;
            for(const auto& 条:批)if(条.原件==原件)++数;
            if(!数){回.状态=判::范围未开放;return;}
            回.逐项.resize(数);
            回.词面.resize(数);
            回.词条.resize(数);
            for(const auto& 条:批){
                if(条.原件!=原件)continue;
                const auto 据=条.词面;
                auto& 项=回.逐项.at(回.完成数);
                auto& 文=回.词面.at(回.完成数);
                auto& 词=回.词条.at(回.完成数);
                auto 类=词条.类型_.读取非标量类型(条.目标);
                if(!类.信息){词条内部::交付概念失败(类,项);static_cast<答&>(回)=项;return;}
                文=建立 ? 材料.登记原文(据,种子) : 材料.读取原文(据);
                if(!文.信息){static_cast<答&>(项)=文;static_cast<答&>(回)=项;return;}
                重构_规范化输入 入{语.信息->身份,合.信息->字节精确.身份,文.信息->身份,文.信息->原文};
                词=建立 ? 重构_世界树引用组合::建立或取得词条(词条,入) : 词条.查询(入);
                if(!词.信息){static_cast<答&>(项)=词;static_cast<答&>(回)=项;return;}
                if(建立)项=重构_世界树引用组合::首次绑定(名称,{类.信息->身份,词.信息->身份,语.信息->身份,条.角色,文.信息->来源});
                else {
                    auto 列=名称.按词条(词.信息->身份);
                    if(!列.项){static_cast<答&>(项)=std::move(列);static_cast<答&>(回)=项;return;}
                    for(auto& 名:*列.项){
                        if(名.裁决.来源.节点!=文.信息->来源.节点 || 名.裁决.角色!=条.角色)continue;
                        auto* 目标=std::get_if<重构_概念身份>(&名.裁决.目标);
                        if(!目标 || *目标!=类.信息->身份)continue;
                        if(项.信息){项.信息.reset();回.状态=项.状态=判::重复;return;}
                        项.信息=std::move(名);
                    }
                    if(!项.信息){回.状态=项.状态=判::未找到;return;}
                    项.状态=判::已读;项.步骤=重构_结构步骤::交付;
                }
                if(!项.信息){static_cast<答&>(回)=项;return;}
                新=新 || 项.状态==判::新建;
                ++回.完成数;
            }
            回.状态=!建立 ? 判::已读 : 新 ? 判::新建 : 判::复用;
            回.步骤=重构_结构步骤::交付;
        });
    }
private:
    using 种=重构_种子名称结果;
    using 模=初始化最小模板;
    static bool 正确范围(const 初始化定义材料& 实,const 初始化定义项& 项,
        const 初始化源范围& 界,std::string_view 文) noexcept {
        return 项.局部编号<实.定义组.size() && &项==&实.定义组[项.局部编号] &&
            界.行号==项.来源.行号 && 界.字节起点>=项.来源.字节起点 && 界.字节终点<=项.来源.字节终点 &&
            界.字节起点<界.字节终点 && 界.字节终点<=实.原文.size() &&
            std::string_view{实.原文}.substr(界.字节起点,界.字节终点-界.字节起点)==文;
    }
    static bool 核子声明(const 初始化定义材料& 实,const std::array<重构_概念身份,3>& 父,种& 回) {
        constexpr std::array<std::string_view,3> 直属{"RGB颜色","三维空间坐标","三维空间尺寸"};
        std::map<std::string,std::size_t> 声明序;
        auto 符号=[&](初始化符号引用 引)->const 初始化词面符号* {
            if(引.局部编号>=实.符号组.size())return nullptr;
            const auto& 符=实.符号组[引.局部编号];
            return 符.引用.局部编号==引.局部编号 && 符.角色类型==初始化符号角色类型::概念引用 ? &符 : nullptr;
        };
        for(const auto& 项:实.定义组){
            if(项.模板==模::结构化分量区间 || 项.模板==模::显式别名)continue;
            if(项.模板!=模::概念归类)return false;
            const auto& 属=std::get<初始化概念归类材料>(项.载荷);
            auto* 下=符号(属.下位);
            auto* 上=符号(属.上位);
            if(!下 || !上 || !正确范围(实,项,下->来源,下->词面) || !正确范围(实,项,上->来源,上->词面))return false;
            std::size_t 序=直属.size();
            for(std::size_t i=0;i<直属.size();++i){
                if(下->词面==直属[i])return false;
                if(上->词面==直属[i])序=i;
            }
            if(序==直属.size() || !声明序.emplace(下->词面,回.声明组.size()).second)return false;
            auto& 新=回.声明组.emplace_back();
            新.父=父[序];
            新.定义编号.push_back(项.局部编号);
            新.名称.push_back({项.局部编号,下->来源});
        }
        if(回.声明组.empty())return false;
        for(const auto& 项:实.定义组){
            if(项.模板==模::概念归类)continue;
            const bool 别=项.模板==模::显式别名;
            auto* 主=符号(别 ? std::get<初始化名称提议材料>(项.载荷).概念 :
                std::get<初始化结构化分量区间材料>(项.载荷).主体概念);
            if(!主 || !正确范围(实,项,主->来源,主->词面))return false;
            auto 找=声明序.find(主->词面);
            if(找==声明序.end())return false;
            auto& 声=回.声明组.at(找->second);
            声.定义编号.push_back(项.局部编号);
            if(别){
                const auto& 词=std::get<初始化名称提议材料>(项.载荷).别名词面;
                const 初始化源范围* 界=nullptr;
                for(const auto& 位:项.角色来源组)if(位.角色==初始化源角色::别名词面 && 位.行内词序==2){
                    if(界)return false;
                    界=&位.来源;
                }
                if(!界 || !正确范围(实,项,*界,词))return false;
                声.名称.push_back({项.局部编号,*界});
            }else{
                const auto& 区=std::get<初始化结构化分量区间材料>(项.载荷);
                if(区.分量序号<0 || 区.分量序号>2 || 区.下界>区.上界)return false;
                auto i=static_cast<std::size_t>(区.分量序号);
                if(声.已给[i])return false;
                声.已给[i]=true;
                声.区间[i]={区.下界,区.上界};
            }
        }
        for(const auto& 声:回.声明组)for(bool 齐:声.已给)if(!齐)return false;
        return true;
    }
    static bool 核空间名称(const 初始化定义材料& 实,const 重构_特征概念类& 类型,种& 回) {
        constexpr std::array<std::string_view,4> 词{"三维空间坐标","三维空间尺寸","二维轮廓","三维体素"};
        constexpr std::array 源{型::三维空间坐标,型::三维空间尺寸,型::二维轮廓,型::三维体素};
        for(std::size_t i=0;i<词.size();++i){
            auto 类=类型.读取非标量类型(源[i]);
            if(!类.信息){词条内部::交付概念失败(类,回);return false;}
            bool 命中=false;
            for(const auto& 项:实.定义组){
                auto* 特=std::get_if<初始化特征定义材料>(&项.载荷);
                if(!特)continue;
                const auto& 符=实.符号组.at(特->主体概念.局部编号);
                if(符.词面!=词[i])continue;
                if(符.角色类型!=初始化符号角色类型::概念引用 || !正确范围(实,项,符.来源,符.词面)){
                    回.状态=判::输入非法;return false;
                }
                回.来源.push_back({项.局部编号,符.来源,类.信息->身份});
                命中=true;break;
            }
            if(!命中){回.状态=判::材料缺失;return false;}
        }
        return true;
    }
    static 种 办理定义名称(重构_名称类& 名称,重构_词条类& 词条,重构_不可变材料类& 材料,
        重构_特征概念类& 类型,const std::string& 原文,bool 建,bool 子域) noexcept {
        return 定键内部::受理<种>([&](种& 回){
            if(!名称.就绪_){回.状态=判::未初始化;return;}
            if(&名称.词_!=&词条 || &词条.材料_!=&材料 || &词条.类型_!=&类型 || (建 && !名称.首建_)){
                回.状态=判::输入非法;return;
            }
            auto 解=解释初始化标准文本(原文,{});
            回.诊断=解.诊断;
            if(解.工程控制!=初始化工程控制::已完成){回.状态=判::资源失败;return;}
            if(解.解释状态!=初始化解释状态::已完整解释 || !解.材料 || 解.材料->原文!=原文){
                回.状态=判::输入非法;return;
            }
            auto 语=中文(词条);
            if(!语.信息){static_cast<答&>(回)=std::move(语);return;}
            auto 合=材料.读取规范化合同();
            if(!合.信息){static_cast<答&>(回)=std::move(合);return;}
            const auto& 实=*解.材料;
            if(子域){
                constexpr std::array 源{型::RGB颜色,型::三维空间坐标,型::三维空间尺寸};
                std::array<重构_概念身份,3> 父{};
                for(std::size_t i=0;i<父.size();++i){
                    auto 类=类型.读取非标量类型(源[i]);
                    if(!类.信息){词条内部::交付概念失败(类,回);return;}
                    父[i]=类.信息->身份;
                    for(std::size_t j=0;j<i;++j)if(父[j]==父[i]){回.状态=判::重复;return;}
                }
                if(!核子声明(实,父,回)){回.状态=判::输入非法;return;}
                for(auto& 项:回.声明组){
                    项.子=类型.按域读取结构子域(项.父,项.区间);
                    if(!项.子.信息 && (!建 || 项.子.状态!=判::未找到)){static_cast<答&>(回)=项.子;return;}
                }
            }else if(!核空间名称(实,类型,回))return;
            const auto 证=子域 ? "结构化子概念种子" : "最小结构定义种子";
            回.原件=材料.取声明原文(证,原文,建,nullptr);
            if(!回.原件.信息){static_cast<答&>(回)=回.原件;return;}
            bool 新=false;
            for(auto& 项:回.声明组){
                if(建 && !项.子.信息)项.子=类型.建立或取得结构子域(项.父,项.区间);
                if(!项.子.信息){static_cast<答&>(回)=项.子;return;}
                const auto& 定=*项.子.信息;
                auto 独=类型.按码读取结构子域(项.父,定.身份);
                if(!独.信息 || 独.信息->身份!=定.身份 || 独.信息->直接上位!=项.父 ||
                    std::get<重构_三分量域>(独.信息->值域)!=std::get<重构_三分量域>(定.值域)){
                    定键内部::失败(项.子,独.信息 ? 判::前提变化 : 独.状态);
                    项.子.信息.reset();static_cast<答&>(回)=项.子;return;
                }
                for(auto& 名:项.名称){名.目标=定.身份;回.来源.push_back(名);}
                ++回.已核定义;
                新|=项.子.状态==判::新建;
            }
            const auto 数=回.来源.size();
            回.词面.resize(数);回.词条.resize(数);回.逐项.resize(数);
            for(std::size_t i=0;i<数;++i){
                const auto& 名=回.来源[i];
                const auto& 界=名.范围;
                auto 面=std::string_view{实.原文}.substr(界.字节起点,界.字节终点-界.字节起点);
                auto& 文=回.词面[i];
                文=材料.取声明词面(证,回.原件.信息->摘要,static_cast<std::int64_t>(界.行号),面,建);
                if(!文.信息){static_cast<答&>(回)=文;return;}
                auto& 词=回.词条[i];
                重构_规范化输入 入{语.信息->身份,合.信息->字节精确.身份,文.信息->身份,面};
                词=建 ? 重构_世界树引用组合::建立或取得词条(词条,入) : 词条.查询(入);
                if(!词.信息){static_cast<答&>(回)=词;return;}
                auto& 项=回.逐项[i];
                项=核交(名称,{名.目标,词.信息->身份,语.信息->身份,重构_名称角色::别名,文.信息->来源},建);
                if(!项.信息){static_cast<答&>(回)=项;return;}
                新|=项.状态==判::新建;
                ++回.完成数;
            }
            回.状态=!建 ? 判::已读 : 新 ? 判::新建 : 判::复用;
            回.步骤=重构_结构步骤::交付;
        });
    }
public:
    // 只由先天名称所有者签发。恢复从同一库的已存定义出发，不按词面补建。
    static 重构_二次命名结果 办理二次定义(重构_名称类& 名称,重构_词条类& 词条,
        重构_不可变材料类& 材料,重构_二次算法 算法,std::optional<重构_概念身份> 原码) noexcept {
        return 定键内部::受理<重构_二次命名结果>([&](重构_二次命名结果& 回){
            const bool 建=!原码;
            if(!名称.就绪_){回.状态=判::未初始化;return;}
            if(&名称.词_!=&词条 || &词条.材料_!=&材料){回.状态=判::输入非法;return;}
            if(建 && !名称.首建_){回.状态=判::范围未开放;return;}
            auto 语=中文(词条);
            if(!语.信息){static_cast<答&>(回)=std::move(语);return;}
            auto 合=材料.读取规范化合同();
            if(!合.信息){static_cast<答&>(回)=std::move(合);return;}
            const auto 中文码=语.信息->身份;
            const auto 合同=合.信息->字节精确.身份;
            const bool 取得=算法==重构_二次算法::服务任务来源新增数;
            if(!取得 && 算法!=重构_二次算法::治理时间窗口余量 && 算法!=重构_二次算法::语言语义结构差异){
                回.状态=判::范围未开放;return;
            }
            auto& 定=回.定义;
            const auto& 类型=词条.类型_;
            定=建 ? 类型.取二次定义(算法,{},true) : 类型.按码读取二次定义(*原码);
            if(!定.信息){static_cast<答&>(回)=定;return;}
            const auto& 实=*定.信息;
            const bool 时间=算法==重构_二次算法::治理时间窗口余量;
            if(实.算法!=算法 || 实.域.size()!=(时间 ? 4u : 3u) ||
                (原码 && 原码->编码!=实.域.front().节点)){回.状态=判::引用冲突;return;}
            const auto 据=取得 ? "治理二次特征.应用服务.初始化服务取得概念" : 时间 ? "治理二次特征.应用服务.初始化" : "装配.普通应用.建立确认二次特征概念";
            const auto 版=取得 ? "服务任务来源新增数" : 时间 ? "治理时间窗口余量" : "语言语义结构差异";
            const auto 量=取得 ? 装配二次声明::服务取得词面.size() : 时间 ? 装配二次声明::治理时间词面.size() : 装配二次声明::确认词面.size();
            回.词面.resize(量);回.词条.resize(量);回.逐项.resize(量);
            bool 新=定.状态==判::新建;
            for(std::size_t i=0;i<量;++i){
                const std::string_view 面=取得 ? 装配二次声明::服务取得词面[i] : 时间 ? 装配二次声明::治理时间词面[i] : 装配二次声明::确认词面[i];
                const 重构_概念身份 目标{实.域[(时间 || 取得) ? i : i+1].节点};
                auto& 文=回.词面[i];
                auto& 词=回.词条[i];
                auto& 项=回.逐项[i];
                if(建){
                    文=材料.取声明词面(据,版,static_cast<std::int64_t>(i+1),面,true);
                    if(!文.信息){static_cast<答&>(回)=文;return;}
                    词=重构_世界树引用组合::建立或取得词条(词条,{中文码,合同,文.信息->身份,面});
                    if(!词.信息){static_cast<答&>(回)=词;return;}
                    项=核交(名称,{目标,词.信息->身份,中文码,重构_名称角色::别名,文.信息->来源},true);
                    if(!项.信息){static_cast<答&>(回)=项;return;}
                    新|=项.状态==判::新建;
                }
                auto 反=名称.按概念(目标);
                if(!反.项){static_cast<答&>(回)=std::move(反);return;}
                std::optional<重构_名称信息> 命中;
                for(const auto& 名:*反.项){
                    if(名.裁决.语言.编码!=中文码.编码 || 名.裁决.角色!=重构_名称角色::别名)continue;
                    if(建 && 名.身份.编码!=项.信息->身份.编码)continue;
                    if(!建){
                        auto 读=词条.获取词条(名.裁决.词条);
                        if(!读.信息){static_cast<答&>(回)=std::move(读);return;}
                        if(读.信息->合同.编码!=合同.编码)continue;
                        auto 原=材料.获取材料(读.信息->词面);
                        if(!原.信息){static_cast<答&>(回)=std::move(原);return;}
                        if(原.信息->原文!=面)continue;
                        文=std::move(原);词=std::move(读);
                    }
                    if(命中){回.状态=判::重复;return;}
                    命中=名;
                }
                if(!命中){回.状态=判::材料缺失;return;}
                if(!建){
                    项=名称.获取名称(命中->身份);
                    if(!项.信息){static_cast<答&>(回)=项;return;}
                }
                const auto& 决=项.信息->裁决;
                const auto* 交=std::get_if<重构_概念身份>(&决.目标);
                if(!交 || *交!=目标 || 决.词条.编码!=词.信息->身份.编码 || 决.角色!=重构_名称角色::别名 ||
                    决.语言.编码!=中文码.编码){回.状态=判::引用冲突;return;}
                ++回.完成数;
            }
            回.状态=!建 ? 判::已读 : 新 ? 判::新建 : 判::复用;
            回.步骤=重构_结构步骤::交付;
        });
    }

    static 种 办理空间名称(重构_名称类& 名称,重构_词条类& 词条,重构_不可变材料类& 材料,
        重构_特征概念类& 类型,const std::string& 原文,bool 建) noexcept {
        return 办理定义名称(名称,词条,材料,类型,原文,建,false);
    }
    static 种 办理结构化种子(重构_名称类& 名称,重构_词条类& 词条,重构_不可变材料类& 材料,
        重构_特征概念类& 类型,const std::string& 原文,bool 建) noexcept {
        return 办理定义名称(名称,词条,材料,类型,原文,建,true);
    }
private:
    static bool 签发别名(重构_名称类& 名称,重构_词条类& 词条,重构_不可变材料类& 材料,
        重构_语言身份 语,重构_材料身份 合同,重构_概念身份 目标,std::string_view 据,std::string_view 版,
        std::int64_t 行,std::string_view 面,重构_名称批结果& 回){
        auto& 文=回.词面.emplace_back(材料.取声明词面(据,版,行,面,true));
        if(!文.信息){static_cast<答&>(回)=文;return false;}
        auto& 词=回.词条.emplace_back(重构_世界树引用组合::建立或取得词条(词条,{语,合同,文.信息->身份,面}));
        if(!词.信息){static_cast<答&>(回)=词;return false;}
        auto& 项=回.逐项.emplace_back(核交(名称,{目标,词.信息->身份,语,重构_名称角色::别名,文.信息->来源},true));
        if(!项.信息){static_cast<答&>(回)=项;return false;}
        return true;
    }
    static bool 核计量用名(重构_名称类& 名称,重构_材料身份 合同,const 重构_计量行& 项,
        const 重构_名称信息& 已签,答& 回){
        auto& 词条=名称.词_;
        基础数据::变化组 保护;
        重构_条文来源 源{};
        const auto& 面=项.内容[1];
        auto 词=词条.查域内片段(已签.裁决.语言,合同,面,&保护,&源);
        if(!词.信息){回=std::move(词);return false;}
        if(词.信息->身份.编码!=已签.裁决.词条.编码){回.状态=判::前提变化;return false;}
        std::map<基础数据::稳定码,重构_非标量类型信息> 特征组;
        std::map<基础数据::稳定码,重构_指代定义> 指代组;
        重构_名称类::已核词 证{*词.信息,源,面,保护,特征组,指代组};
        auto 列=名称.列出(词.信息->身份.编码,false,&证);
        if(!列.项){回=std::move(列);return false;}
        std::optional<重构_名称身份> 匹配;
        for(const auto& 名:*列.项){
            auto* 点=std::get_if<重构_概念身份>(&名.裁决.目标);
            if(!点)continue;
            auto 量=词条.类型_.取计量点(*点,&保护);
            if(!量.信息){
                if(量.状态==判::非本类)continue;
                回=std::move(量);return false;
            }
            if(量.信息->对象!=项.内容[2] || 量.信息->口径!=项.内容[3])continue;
            if(匹配){回.状态=判::重复;return false;}
            匹配=名.身份;
        }
        if(!定键内部::同根复核(词条.库_,保护,回))return false;
        if(!匹配 || 匹配->编码!=已签.身份.编码){回.状态=判::前提变化;return false;}
        return true;
    }
public:
    static 重构_颜色命名结果 签发首个颜色成员(重构_名称类& 名称,重构_词条类& 词条,
        重构_不可变材料类& 材料) noexcept {
        return 定键内部::受理<重构_颜色命名结果>([&](重构_颜色命名结果& 回){
            if(!名称.就绪_){回.状态=判::未初始化;return;}
            if(!名称.首建_ || &名称.词_!=&词条 || &词条.材料_!=&材料){回.状态=判::输入非法;return;}
            auto 语=中文(词条);
            if(!语.信息){static_cast<答&>(回)=std::move(语);return;}
            auto 合=材料.读取规范化合同();
            if(!合.信息){static_cast<答&>(回)=std::move(合);return;}
            const auto 中=语.信息->身份;
            const auto 约=合.信息->字节精确.身份;
            using 色=装配颜色声明;
            const auto& 类型=词条.类型_;
            // 只用装配的精确点名称限定候选。逐项核同库 RGB 根、分量及上下界，不从词面解码。
            auto 根=类型.读取非标量类型(型::RGB颜色);
            if(!根.信息){词条内部::交付概念失败(根,回);return;}
            auto 词=词条.查域内片段(中,约,色::精确点,nullptr,nullptr);
            if(!词.信息){static_cast<答&>(回)=std::move(词);return;}
            auto 列=名称.按词条(词.信息->身份);
            if(!列.项){static_cast<答&>(回)=std::move(列);return;}
            std::optional<重构_概念身份> 点;
            for(const auto& 名:*列.项){
                auto* 子=std::get_if<重构_概念身份>(&名.裁决.目标);
                if(!子 || 名.裁决.语言.编码!=中.编码 || 名.裁决.角色!=重构_名称角色::别名)continue;
                auto 实=类型.按码读取结构子域(根.信息->身份,*子);
                if(!实.信息){
                    if(实.状态==判::非本类)continue;
                    static_cast<答&>(回)=std::move(实);return;
                }
                const auto& 分=std::get<重构_三分量域>(实.信息->值域);
                bool 同=true;
                for(std::size_t i=0;i<分.size();++i)同&=分[i].下界==色::成员[i] && 分[i].上界==色::成员[i];
                if(!同)continue;
                if(点){回.状态=判::重复;return;}
                点=*子;
            }
            if(!点){回.状态=判::材料缺失;return;}
            回.精确点=*点;
            回.有限域=类型.取颜色成员域({},*点,&色::成员,色::依据);
            if(!回.有限域.信息){static_cast<答&>(回)=回.有限域;return;}
            if(!签发别名(名称,词条,材料,中,约,回.有限域.信息->身份,色::依据,色::精确点,1,色::名称,回))return;
            回.状态=回.逐项.back().状态==判::新建 || 回.有限域.状态==判::新建 ? 判::新建 : 判::复用;
            回.完成数=1;回.步骤=重构_结构步骤::交付;
        });
    }
    static 重构_字段名称结果 办理需求字段(重构_名称类& 名称,重构_词条类& 词条,
        重构_不可变材料类& 材料,const 重构_先天概念类& 图,重构_材料身份 首建源) noexcept {
        using 码=基础数据::稳定码;
        using 角=重构_定义角色;
        return 定键内部::受理<重构_字段名称结果>([&](重构_字段名称结果& 回){
            const bool 建=首建源.编码!=码{};
            if(!名称.就绪_ || 名称.首建_!=建 || &名称.词_!=&词条 || &词条.材料_!=&材料 ||
               !图.同库(词条.库_)){回.状态=判::输入非法;return;}
            auto 错=[&](答& r){static_cast<答&>(回)=std::move(r);};
            auto 定=图.办(false,1,{},false,true,true);
            if(定.状态!=判::已读)return 错(定);
            auto 语=词条.语言_.按登记键查询("zh-CN");
            if(!语.信息)return 错(语);
            auto 约=材料.读取规范化合同();
            if(!约.信息)return 错(约);
            const auto 合=约.信息->字节精确.身份;
            // 20261030 DEMAND-FIELD-QUESTION 的正式键与命名并读回先天信息概念逐项相符。
            struct 对 {int 槽,父,域;std::string_view 标,面;};
            constexpr 对 表[]{
                {1003,1,405,"DEMAND-TARGET-EXISTENCE","需求目标存在"},
                {1004,1,402,"DEMAND-TARGET-FEATURE","需求目标FT"},
                {1005,1,412,"DEMAND-TARGET-FORM","需求目标形式"},
                {1008,204,403,"DEMAND-TARGET-RANGE","目标域"},
                {1009,204,404,"DEMAND-TARGET-COMPARISON","目标比较"},
                {1010,205,414,"DEMAND-TARGET-DIRECTION","目标方向"}};
            std::map<int,重构_字段名称> 组;
            回.状态=判::引用冲突;
            for(auto& x:表){
                const auto& ft=定.定义.at(x.槽);
                const auto& 范=定.定义.at(x.域);
                const auto& 引=定.定义.at(x.父).引用;
                const auto& 项=引.at(角::项目);
                const auto& 内容=引.at(角::内容);
                auto it=std::find(项.begin(),项.end(),ft.身份);
                if(ft.形状!=重构_先天形状::特征类型 || 范.形状!=重构_先天形状::基础 ||
                   it==项.end() || std::count(项.begin(),项.end(),ft.身份)!=1 ||
                   内容.size()!=项.size() || 内容.at(it-项.begin())!=范.身份)return;
                if(x.槽==1005 && (ft.参数!=std::vector<std::int64_t>{1,2} ||
                    范.参数!=std::vector<std::int64_t>{8,1,2}))return;
                auto& 物=组[x.槽];物.字段=ft.身份;物.范围=范.身份;
            }
            if(建){
                auto 文=材料.获取材料(首建源);
                if(!文.信息)return 错(文);
                if(文.信息->用途!=款::接入原文 || 文.信息->来源.文档!="最小语言知识种子" ||
                   文.信息->摘要!="262FC593E475F890F48F40C67623084EDBE7FAC4CEE1E08A98C28A754E48CAD3")return;
                std::istringstream 流(文.信息->原文);
                std::map<int,std::pair<std::int64_t,std::string>> 原;
                std::int64_t 号{};
                for(std::string 行;std::getline(流,行);){
                    ++号;
                    if(!行.starts_with("名称 "))continue;
                    std::istringstream 列(行);
                    std::string 令,键,面,余;
                    if(!(列>>令>>键))continue;
                    for(auto& x:表)if(x.标==键){
                        if(!(列>>面) || 面!=x.面 || 列>>余 || !原.emplace(x.槽,std::make_pair(号,面)).second)return;
                    }
                }
                if(原.size()!=组.size()){回.状态=判::材料缺失;return;}
                for(auto& x:表){
                    auto& [行,面]=原.at(x.槽);
                    if(!签发别名(名称,词条,材料,语.信息->身份,合,{组.at(x.槽).字段},
                        文.信息->来源.文档,文.信息->来源.版本,行,面,回))return;
                }
            }
            for(auto& x:表){
                auto& 物=组.at(x.槽);
                auto 反=名称.按概念({物.字段});
                if(!反.项)return 错(反);
                bool 有原名=false;
                for(auto& n:*反.项){
                    const auto& 决=n.裁决;
                    if(决.语言.编码!=语.信息->身份.编码)continue;
                    auto W=词条.读取不可变键(决.词条);
                    if(!W.键)return 错(W);
                    if(W.键->语言!=决.语言.编码 || W.键->合同!=合.编码)return;
                    物.中文.push_back(n.身份);
                    if(W.键->原规范化词面!=x.面)continue;
                    if(有原名 || 决.角色!=重构_名称角色::别名)return;
                    有原名=true;
                }
                if(!有原名){回.状态=判::材料缺失;return;}
                ++回.完成数;
            }
            回.字段=std::move(组);
            回.状态=判::已读;回.步骤=重构_结构步骤::交付;
        });
    }
    static 重构_计量命名结果 签发计量用名(重构_名称类& 名称,重构_词条类& 词条,重构_不可变材料类& 材料,
        const 重构_语法类& 语法,const 重构_规则组& 源) noexcept {
        return 定键内部::受理<重构_计量命名结果>([&](重构_计量命名结果& 回){
            if(!名称.就绪_){回.状态=判::未初始化;return;}
            if(!名称.首建_ || &名称.词_!=&词条 || &词条.材料_!=&材料 || 源.归属_!=&词条.语言_ ||
                &语法.语言_!=源.归属_){回.状态=判::输入非法;return;}
            auto 合=材料.读取规范化合同();
            if(!合.信息){static_cast<答&>(回)=std::move(合);return;}
            const auto 约=合.信息->字节精确.身份;
            std::map<std::string_view,const 重构_规则声明*> 所需;
            std::size_t 离散{};
            for(const auto& 行:源.计量声明()){
                所需.emplace(行.内容[0],nullptr);
                if(行.离散)++离散;
            }
            if(离散!=1){回.状态=离散 ? 判::重复 : 判::材料缺失;return;}
            for(const auto& 项:源.规则()){
                auto 位=所需.find(项.定义.编号);
                if(位!=所需.end())位->second=&项;
            }
            std::map<std::string_view,重构_规则身份> 规则;
            for(const auto& [号,定]:所需){
                if(!定 || 定->定义.种类!=重构_语法种类::一致){回.状态=判::材料缺失;return;}
                auto 实=语法.按编号读取(源.语种_,号);
                if(!实.信息){static_cast<答&>(回)=std::move(实);return;}
                if(实.信息->语种.编码!=源.语种_.编码 || 实.信息->原文.编码!=源.原文_.编码 ||
                    实.信息->版本!=源.版本_ || 实.信息->声明.定义!=定->定义 ||
                    实.信息->声明.来源行!=定->来源行){回.状态=判::引用冲突;return;}
                规则.emplace(号,实.信息->身份);
            }
            const auto& 类型=词条.类型_;
            bool 新=false;
            for(const auto& 行:源.计量声明()){
                const auto& 项=行.内容;
                回.引用.push_back(规则.at(项[0]));
                auto& 量=回.计量.emplace_back(类型.取用名计量(项[2],项[3]));
                if(!量.信息){static_cast<答&>(回)=量;return;}
                const auto EC=量.信息->概念;
                if(!签发别名(名称,词条,材料,源.语种_,约,EC,"最小语言知识种子",源.版本_,行.来源行,项[1],回))return;
                if(!核计量用名(名称,约,行,*回.逐项.back().信息,回))return;
                新|=量.状态==判::新建 || 回.逐项.back().状态==判::新建;
                if(行.离散){
                    回.数量=类型.取类型(重构_治理类型来源::离散个体数量,true,nullptr,&EC);
                    if(!回.数量.信息){词条内部::交付概念失败(回.数量,回);return;}
                    if(回.数量.信息->离散计量!=EC){回.状态=判::前提变化;return;}
                    新|=回.数量.状态==重构_概念结论::已建立;
                }
                ++回.完成数;
            }
            回.状态=新 ? 判::新建 : 判::复用;回.步骤=重构_结构步骤::交付;
        });
    }
};
} // namespace 海中鱼巣
