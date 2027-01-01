#include "世界树.特征组合.h"
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;

重构_类型组结果 重构_世界树特征组合::读取直接类型组(const 重构_存在类& 存,重构_存在身份 宿,const 重构_特征类& 特,
    const 重构_特征概念类& 类,重构_非标量来源 所求,bool 仅单项,std::optional<重构_存在身份> 对比) noexcept {
    using 源=重构_非标量来源;
    auto& 库_=存.库_;
    return 受理<重构_类型组结果>([&](重构_类型组结果& 回){
        if (!特.就绪_ || !类.就绪_) { 回.状态=判::未初始化; return; }
        if (&特.库_!=&库_ || !类.同库(库_) || (对比 && 所求!=源::所属整体)) { 回.状态=判::输入非法; return; }
        if (所求!=源::所属整体 && 所求!=源::RGB颜色) { 回.状态=判::范围未开放; return; }
        变化组 组;
        auto 范围=存.直接范围(宿,&组);
        if (!范围.身份组) { static_cast<答&>(回)=std::move(static_cast<答&>(范围)); return; }
        回.步骤=步::核验;
        auto 定=类.取非标量(所求,false,&组);
        if (!定.信息) {
            回.底座=std::move(定.底座);
            using 码=重构_概念结论;
            switch (定.状态) {
            case 码::未找到: case 码::材料缺失: 回.状态=判::材料缺失; break;
            case 码::已停门: 回.状态=判::停门; break;
            case 码::资源失败: 回.状态=判::资源失败; break;
            case 码::前提变化: 回.状态=判::前提变化; break;
            case 码::并发冲突: 回.状态=判::并发冲突; break;
            case 码::重复身份: 回.状态=判::重复; break;
            case 码::结构损坏: 回.状态=判::损坏; break;
            default: 回.状态=判::内部不一致;
            }
            return;
        }
        auto 头=特.投影组(*范围.身份组,&组);
        if (!头.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(头)); return; }
        std::vector<重构_当前投影> 候;
        for (const auto& 项:*头.信息) {
            if (项.持有者!=宿.编码) { 回.状态=判::损坏; return; }
            bool 属=false;
            if (!类.核单上位类型(*定.信息,项.所属特征概念,属,组,回)) return;
            if (属) 候.push_back(项);
        }
        // 唯一性只依赖类型与持有范围，不能用期待值选择实例。
        if (仅单项 && 候.size()>1) {
            if (同根复核(库_,组,回)) { 回.状态=判::重复; 回.多候选=true; 回.步骤=步::交付; }
            return;
        }
        if (对比 && !存.核存在引用组(std::span{&对比->编码,1},组,回)) return;
        if (!特.补当前组(候,组,回)) return;
        std::set<稳定码> 已见;
        std::vector<稳定码> 引用;
        for (const auto& 项:候) {
            if (!项.当前值) continue;
            auto* 引=std::get_if<稳定码>(&*项.当前值);
            if (!引 || *引==稳定码{}) { 回.状态=判::损坏; return; }
            if (所求==源::所属整体 && (!对比 || 对比->编码!=*引) && 已见.insert(*引).second)
                引用.push_back(*引);
        }
        if (!存.核存在引用组(引用,组,回) || !同根复核(库_,组,回)) return;
        回.信息=std::move(候);
        回.状态=判::已读;
        回.步骤=步::交付;
    });
}
}
