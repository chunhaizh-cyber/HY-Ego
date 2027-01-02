#include "世界树.词典组合.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
判 正文错误(重构_特征值结论 结果){
    using 原=重构_特征值结论;
    switch(结果){
    case 原::资源失败:return 判::资源失败;
    case 原::前提变化:return 判::前提变化;
    case 原::并发冲突:return 判::并发冲突;
    case 原::未初始化:return 判::未初始化;
    case 原::未开放或已停门:return 判::停门;
    case 原::未找到:case 原::材料缺失:return 判::材料缺失;
    case 原::内部不一致:return 判::内部不一致;
    case 原::保存故障:return 判::保存故障;
    case 原::发布未定:return 判::发布未定;
    default:return 判::损坏;
    }
}
bool 同据(const 重构_查询记录& 实,const 重构_查询记录& 据){
    if(实.来源!=据.来源 || 实.说话者!=据.说话者 || 实.语种!=据.语种 || 实.词面!=据.词面 ||
        实.批次!=据.批次 || 实.原包!=据.原包 || 实.时基!=据.时基 || 实.纳秒!=据.纳秒 ||
        实.结局!=据.结局 || 实.义项.size()!=据.义项.size() ||
        (据.身份!=稳定码{} && 实.身份!=据.身份))return false;
    for(std::size_t i=0;i<实.义项.size();++i){
        const auto& 原=实.义项[i];
        const auto& 入=据.义项[i];
        if(原.内容!=入.内容 || (入.消息!=稳定码{} && 原.消息!=入.消息) ||
            (入.正文!=稳定码{} && 原.正文!=入.正文))return false;
    }
    return true;
}
}
重构_查询结果 重构_世界树词典组合::取(const 重构_词典读口& 环,码 根,码 消,
    const 重构_查询来源* 来,const 重构_查询记录* 据) noexcept {
    return 受理<重构_查询结果>([&](重构_查询结果& 回){
        const auto& 记=环.记录;
        if(!记.库_){回.状态=判::未初始化;return;}
        if(!来 && 根==码{} && 消==码{}){回.状态=判::输入非法;return;}
        变化组 联;
        回.步骤=步::定位;
        if(来){
            if(!记.定位(*来,根,联,回))return;
            if(根==码{}){
                if(记.核键(联,回)&&同根复核(*记.库_,联,回))回.状态=判::未找到;
                return;
            }
        }
        重构_词典记录类::原件 原;
        if(!记.读(根,消,原,联,回)){
            if(来 && 回.状态==判::未找到)回.状态=判::前提变化;
            return;
        }
        auto& 实=原.查询;
        if(来 && 实.来源!=*来){回.状态=判::引用冲突;return;}
        回.步骤=步::核验;
        auto 源=重构_世界树引用组合::办理来源(环.存在,环.服务,环.值,nullptr,nullptr,实.来源.场景,记.库_,&联);
        if(!源.信息){static_cast<答&>(回)=std::move(源);return;}
        if(源.信息->目标.成员().编码!=实.说话者 || 源.信息->批次原文!=实.批次){
            回.状态=判::引用冲突;return;
        }
        std::optional<std::size_t> 位置;
        for(std::size_t i=0;i<实.义项.size();++i){
            auto& 行=实.义项[i];
            if(行.消息==消)位置=i+1;
            auto 读=环.值.获取特征值(行.正文);
            if(!读.信息){
                回.状态=正文错误(读.状态);回.正文回执=std::move(读);return;
            }
            auto* 文=std::get_if<std::string>(&读.信息->内容.材料);
            if(!文 || 文->empty() || 读.信息->内容.类型!=重构_材料类型::UTF8字符串){
                回.状态=判::损坏;return;
            }
            行.内容.汉语释义=std::move(*文);
        }
        if(消!=码{} && !位置){回.状态=判::非本类;return;}
        if(!同根复核(*记.库_,联,回))return;
        if(据 && !同据(实,*据)){回.状态=判::引用冲突;return;}
        回.信息.emplace(std::move(实));回.义项序=位置;
        回.步骤=步::交付;回.状态=据 ? 判::复用 : 判::已读;
    });
}
重构_查询结果 重构_世界树词典组合::按调用读取(const 重构_词典读口& 环,const 重构_查询来源& 来) noexcept {
    return 取(环,{},{},&来,nullptr);
}
重构_查询结果 重构_世界树词典组合::按记录读取(const 重构_词典读口& 环,码 根) noexcept {
    return 取(环,根,{},nullptr,nullptr);
}
重构_查询结果 重构_世界树词典组合::按义项读取(const 重构_词典读口& 环,码 消) noexcept {
    return 取(环,{},消,nullptr,nullptr);
}
重构_查询结果 重构_世界树词典组合::核原回执(const 重构_词典读口& 环,const 重构_查询记录& 据) noexcept {
    return 取(环,{},{},&据.来源,&据);
}
}