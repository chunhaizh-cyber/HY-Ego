#pragma once
#include "结构.关系概念.h"
#include "../业务/世界树.特征组合.h"

namespace 海中鱼巣 {
enum class 重构_取值判定 { 无对应特征, 歧义, 未知, 取得, 匹配, 不匹配 };
struct 重构_取值结果 : 重构_结构回执 {
    std::optional<重构_取值判定> 判定;
    std::optional<重构_当前投影> 见证;
    std::optional<重构_颜色回执> 材料失败;
};

// 关系处理层只求当前视图，不产生关系实例或写入领域事实。
class 重构_当前取值服务 final {
public:
    static 重构_取值结果 求值(const 重构_关系概念类& 关系,const 重构_签发服务& 主,
        const 重构_特征概念类& 类型,const 重构_特征值类& 值,重构_关系定义身份 定义,
        重构_存在身份 宿主,重构_非标量来源 类型源,std::optional<基础数据::稳定码> 待比={}) noexcept {
        using namespace 定键内部;
        using 论=重构_取值判定;
        using 源=重构_非标量来源;
        return 受理<重构_取值结果>([&](重构_取值结果& 回){
            auto 交付=[&](论 结) { 回.状态=判::已读; 回.步骤=步::交付; 回.判定=结; };
            auto 实=重构_世界树特征组合::读取直接类型组(关系,主,定义,宿主,类型,类型源,待比);
            static_cast<答&>(回)=std::move(static_cast<答&>(实));
            if (实.多候选) { 交付(论::歧义); return; }
            if (!实.信息) return;
            const bool 唯一=实.仅单项;
            auto 材料错=[&](重构_颜色回执& 错) {
                using 码=重构_概念结论;
                回.步骤=步::核验;
                switch (错.状态) {
                case 码::资源失败: 回.状态=判::资源失败; break;
                case 码::已停门: 回.状态=判::停门; break;
                case 码::前提变化: 回.状态=判::前提变化; break;
                case 码::未找到: case 码::材料缺失: 回.状态=判::材料缺失; break;
                case 码::输入非法: 回.状态=判::输入非法; break;
                case 码::重复身份: 回.状态=判::重复; break;
                default: 回.状态=判::引用冲突;
                }
                回.材料失败=std::move(错);
            };
            if (类型源==源::RGB颜色 && 待比) {
                auto 验=类型.核颜色材料(值,{*待比});
                if (!验.值) { 材料错(验); return; }
            }
            if (实.信息->empty()) { 交付(唯一 ? 论::无对应特征 : 论::不匹配); return; }
            bool 缺=false;
            for (auto& 项:*实.信息) {
                if (!项.当前值) { 缺=true; continue; }
                auto 码=std::get<基础数据::稳定码>(*项.当前值);
                bool 相同=!待比 || 码==*待比;
                if (类型源==源::RGB颜色) {
                    auto 比=类型.比较颜色材料(值,{码},{待比.value_or(码)});
                    if (!比.相等) { 材料错(比); return; }
                    相同=*比.相等;
                }
                if (唯一 || 相同) {
                    回.见证=项;
                    交付(!待比 ? 论::取得 : 相同 ? 论::匹配 : 论::不匹配);
                    return;
                }
            }
            if (唯一) 回.见证=实.信息->front();
            交付(缺 ? 论::未知 : 论::不匹配);
        });
    }
};
} // namespace 海中鱼巣
