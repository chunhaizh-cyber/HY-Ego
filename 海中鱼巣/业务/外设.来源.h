#pragma once
#include "../领域/结构.场景.h"
#include "../适配/词典.离线数据源.h"

namespace 海中鱼巣 {
// 外设事实所有者只取得通过原离线提供者完整核验的批次。没有调用方手填批次入口。
class 重构_外设来源 final {
    static 重构_外设来源结果 办理(const 离线词典数据源& 源,const 重构_存在类& 存在,
        const 重构_组成服务& 服务,重构_特征值类& 值,bool 建,
        std::optional<基础数据::稳定码> 指定) noexcept {
        return 定键内部::受理<重构_外设来源结果>([&](重构_外设来源结果& 回){
            auto 批次=源.读取可信批次标识();
            if(!批次 || 批次->empty()){回.状态=重构_结构结论::材料缺失;return;}
            回=存在.办理来源(服务,值,*批次,建,指定);
        });
    }
public:
    static 重构_外设来源结果 建立或取得词典端点(const 离线词典数据源& 源,const 重构_存在类& 存在,
        const 重构_组成服务& 服务,重构_特征值类& 值) noexcept {
        return 办理(源,存在,服务,值,true,{});
    }
    static 重构_外设来源结果 读取词典端点(const 离线词典数据源& 源,const 重构_存在类& 存在,
        const 重构_组成服务& 服务,重构_特征值类& 值,std::optional<基础数据::稳定码> 场={}) noexcept {
        return 办理(源,存在,服务,值,false,场);
    }
};
} // namespace 海中鱼巣
