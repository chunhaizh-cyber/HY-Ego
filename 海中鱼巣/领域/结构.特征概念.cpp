#include "结构.复合参与.h"
#include "结构.方法登记.h"
#include "结构.先天概念.h"
#include "结构.概念.h"
#include "结构.场景.h"
#include <algorithm>
#include <set>
#include <new>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using namespace 基础数据;
using 判 = 重构_概念结论;
using 步 = 重构_概念步骤;
using 概念 = 重构_概念类;
using 定义源 = 重构_治理类型来源;

constexpr std::array<const char*, 17> 字段标记{
    "HY-Ego/7160/特征概念类型/v1", "HY-Ego/7160/材料物理类型/v1",
    "HY-Ego/7160/闭区间下界/v1", "HY-Ego/7160/闭区间上界/v1",
    "HY-Ego/7160/比较规则/v1", "HY-Ego/7160/聚合规则/v1",
    "HY-Ego/7160/当前引用实例数量/v1", "HY-Ego/7140/概念生命周期/v1",
    "HY-Ego/7160/单位/v1", "HY-Ego/7160/名称关系/v1",
    "HY-Ego/7160/引用语义字段/v1", "HY-Ego/7160/概念定义引用域/v1",
    "HY-Ego/7160/I64分量节点类型/v1", "HY-Ego/7160/分量角色字段/v1",
    "HY-Ego/7160/红分量/v1", "HY-Ego/7160/绿分量/v1", "HY-Ego/7160/蓝分量/v1"
};
constexpr const char* 材料域键名 = "HY-Ego/7160/完整材料有限域成员/v1";
constexpr std::array<const char*,29> 非标量标记{
    "HY-Ego/7160/5.5/概念名称挂接/v1", "HY-Ego/7160/先天/RGB颜色/v1", "HY-Ego/7150/先天/所属整体/v1",
    "HY-Ego/5380/先天/交互者/v1", "HY-Ego/5380/先天/所在场景/v1", "HY-Ego/5380/先天/参与交互者/v1",
    "HY-Ego/8121/权限人/登录名特征概念节点/v1", "HY-Ego/8121/权限人/姓名特征概念节点/v1",
    "HY-Ego/8121/权限人/权限角色特征概念节点/v1", "HY-Ego/8121/权限人/性别特征概念节点/v1",
    "HY-Ego/7160/先天/三维空间坐标/v1","HY-Ego/7160/先天/三维空间尺寸/v1",
    "HY-Ego/7160/先天/二维轮廓/v1","HY-Ego/7160/先天/三维体素/v1",
    "HY-Ego/7160/先天/1502/词典材料/v1","HY-Ego/7160/先天/1503/词典来源批次/v1",
    "HY-Ego/7160/先天/1506/分词候选材料/v1","HY-Ego/7160/先天/1507/分界依据/v1",
    "HY-Ego/7160/先天/1508/有效分界结果/v1","HY-Ego/7160/先天/1509/词条准入结果/v1",
    "HY-Ego/7160/先天/1516/待学习方法信息引用/v1","HY-Ego/7160/先天/1517/复合关系定义引用/v1",
    "HY-Ego/7160/先天/1519/本次句式/v1",
    "HY-Ego/4202/外设场景标识/v1","HY-Ego/4202/外设存在标识/v1",
    "HY-Ego/7160/先天/1504/归类目标词条/v1","HY-Ego/7160/先天/1505/归类采用概念/v1",
    "HY-Ego/7160/先天/1518/本次词义/v1","HY-Ego/7160/5.2/交互对象集合/v1"
};
using 非标=重构_非标量来源;
using 领域键=重构_独立领域;
// 原装配先天槽决定语义。四个分界类型可共享范围，不共享 FT。
constexpr std::array 对象范围{
    std::pair{非标::归类目标词条,领域键::词条},
    std::pair{非标::词典材料,领域键::词典材料},
    std::pair{非标::分词候选材料,领域键::语言分界材料},
    std::pair{非标::分界依据,领域键::语言分界材料},
    std::pair{非标::有效分界结果,领域键::语言分界材料},
    std::pair{非标::词条准入结果,领域键::语言分界材料},
    std::pair{非标::待学习方法信息引用,领域键::待学习方法},
    std::pair{非标::复合关系定义引用,领域键::关系定义},
    std::pair{非标::本次句式,领域键::表达模式}
};
static_assert([]{
    for(std::size_t i=0;i<非标量标记.size();++i){
        if(!非标量标记[i])return false;
        for(std::size_t j=0;j<i;++j)if(std::string_view{非标量标记[i]}==非标量标记[j])return false;
        if(i<static_cast<std::size_t>(非标::词典材料))continue;
        std::size_t 计{};
        for(const auto& 项:对象范围)if(static_cast<std::size_t>(项.first)==i)++计;
        const auto 类=static_cast<非标>(i);
        const bool 独立=类==非标::词典来源批次 || 类==非标::外设场景标识 || 类==非标::外设存在标识 ||
            类==非标::归类采用概念 || 类==非标::本次词义 || 类==非标::交互对象;
        if(计!=(独立 ? 0u : 1u))return false;
    }
    return true;
}());
constexpr const char* 时间条款="4212/实例绝对UTC纳秒；4211/状态出现时间间隔";
using 二次定义内部::时间对象;
using 二次定义内部::纳秒口径;
constexpr const char* 长度条款="场景三维坐标和尺寸接口规定的毫米";
constexpr const char* 用名条款="7270 §5 最小语言知识种子计量用名";
constexpr const char* 温度条款="用户裁决：首版温度定义";
struct 标量合同 {
    定义源 来源;
    const char* 自键;
    std::int64_t 下界,上界;
};
constexpr 标量合同 标量表[]{
    {定义源::安全值,"HY-Ego/8121/治理基础/安全值特征类型根/v1",0,INT64_MAX},
    {定义源::服务值,"HY-Ego/8121/治理基础/服务值特征类型根/v1",INT64_MIN,INT64_MAX},
    {定义源::方法启用,"HY-Ego/5350/方法启用特征类型根/v1",0,1},
    {定义源::条件结果配对数,"HY-Ego/5350/条件结果配对数特征类型根/v1",0,INT64_MAX},
    {定义源::已知结果配对数,"HY-Ego/5350/已知结果配对数特征类型根/v1",0,INT64_MAX},
    {定义源::任务状态,"HY-Ego/5260/任务状态特征类型根/v1",1,15},
    {定义源::任务服务值,"HY-Ego/5260/任务服务值特征类型根/v1",INT64_MIN,INT64_MAX},
    {定义源::任务承接依据,"HY-Ego/5260/任务承接依据特征类型根/v1",1,8},
    {定义源::任务候选结论,"HY-Ego/5260/任务候选结论特征类型根/v1",1,2},
    {定义源::任务条件结论,"HY-Ego/5260/任务条件结论特征类型根/v1",1,3},
    {定义源::任务执行进入结论,"HY-Ego/5260/任务执行进入结论特征类型根/v1",1,2},
    {定义源::任务影响评估结论,"HY-Ego/5260/任务影响评估结论特征类型根/v1",1,21},
    {定义源::任务后继决议,"HY-Ego/5260/任务后继决议特征类型根/v1",1,5},
    {定义源::方法运行次数,"HY-Ego/5350/方法运行次数特征类型根/v1",0,INT64_MAX},
    {定义源::方法成功次数,"HY-Ego/5350/方法成功次数特征类型根/v1",0,INT64_MAX},
    {定义源::方法可靠度,"HY-Ego/5350/方法可靠度特征类型根/v1",0,10000},
    {定义源::温度,"HY-Ego/7160/先天/温度特征类型根/v1",-273,INT64_MAX},
    {定义源::安全值目标差异,"HY-Ego/4182/目标判断/安全值差异输出类型根/v1",INT64_MIN,INT64_MAX},
    {定义源::服务值目标差异,"HY-Ego/4182/目标判断/服务值差异输出类型根/v1",INT64_MIN,INT64_MAX},
    {定义源::离散个体数量,"HY-Ego/8121/离散个体数量类型根/v1",0,INT64_MAX},
    {定义源::名称对应方向,"HY-Ego/7160/先天/1515/名称对应方向/v1",-1,1}
};
static_assert([] {
    for (size_t i=0;i<std::size(标量表);++i) {
        if (static_cast<size_t>(标量表[i].来源)!=i || 标量表[i].下界>标量表[i].上界) return false;
        for (size_t j=0;j<i;++j) if (std::string_view(标量表[i].自键)==标量表[j].自键) return false;
    }
    return true;
}());

std::array<std::int64_t, 7> 正式定义(const 标量合同& 定) noexcept {
    return {static_cast<std::int64_t>(重构_特征材料::I64标量),定.下界,定.上界,
        static_cast<std::int64_t>(重构_特征比较::I64数值),
        static_cast<std::int64_t>(定.来源 == 定义源::安全值 || 定.来源 == 定义源::服务值 || 定.来源 == 定义源::温度
            ? 重构_特征聚合::I64连续值归组 : 重构_特征聚合::不自动聚合), 0,
        static_cast<std::int64_t>(重构_概念生命周期::活跃)};
}
} // namespace

重构_概念回执 重构_特征概念类::初始化(重构_引导方式 方式) noexcept {
    成员服务_ = nullptr;
    重构_概念回执 回;
    就绪_ = 允许建立_ = false;
    声明值_ = nullptr;
    声明键_ = {};
    if (!所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    const bool 首建 = 方式 == 重构_引导方式::受控首建;
    if ((首建 && !所属_.首建_) || (!首建 && 方式 != 重构_引导方式::原库重开)) {
        回.状态 = 判::输入非法;
        return 回;
    }
    try {
        std::array<稳定码, 17> 新{};
        auto& 库 = 所属_.库_;
        if (!概念::定位(库, 字段标记, 新, 回)) return 回;
        const auto 缺 = std::count(新.begin(), 新.end(), 稳定码{});
        if (缺) {
            if (缺 != 新.size() || !首建 || 键_[0] != 稳定码{}) {
                回.状态 = 判::材料缺失;
                return 回;
            }
            变化组 组;
            for (auto 标 : 字段标记) 概念::加标记(组, 标);
            if (!概念::提交(库, std::move(组), 回)) return 回;
            if (!概念::定位(库, 字段标记, 新, 回)) { 概念::失败(回, 回.状态); return 回; }
            for (std::size_t i = 0; i < 新.size(); ++i) {
                if (新[i] == 稳定码{} || (回.发表->发表情况 == 确定性::已发表
                    && 新[i] != 回.发表->映射[2*i].编码)) {
                    概念::失败(回, 判::前提变化);
                    return 回;
                }
            }
        }
        if (键_[0] != 稳定码{} && 键_ != 新) { 回.状态 = 判::前提变化; return 回; }
        for (const auto& 码 : 新) for (const auto& 已有 : 所属_.键_)
            if (码 == 已有) { 概念::失败(回, 判::重复身份); return 回; }
        键_ = 新;
        就绪_ = true;
        允许建立_ = 首建;
        回.状态 = 判::就绪;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}

重构_先天类型结果 重构_特征概念类::取类型(定义源 来源, bool 新建, 变化组* 联合,const 重构_概念身份* 离散) const noexcept {
    重构_先天类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    const auto 位 = static_cast<std::size_t>(来源);
    if (位 >= std::size(标量表)) { 回.状态 = 判::输入非法; return 回; }
    auto& 库 = 所属_.库_;
    const auto& 类型键 = 所属_.键_[0];
    const auto& 根 = 所属_.键_[6];
    const auto 定义 = 正式定义(标量表[位]);
    const bool 温 = 来源==定义源::温度;
    const bool 量 = 来源==定义源::离散个体数量;
    if(量 && (!声明值_ || 离散键_==稳定码{})){回.状态=判::未初始化;return 回;}
    if(量 && 新建 && !离散){回.状态=判::材料缺失;return 回;}
    const bool 差 = 来源==定义源::安全值目标差异 || 来源==定义源::服务值目标差异;
    try {
        变化组 合;
        auto* 保护=联合 ? 联合 : (温 || 差 || 量) ? &合 : nullptr;
        std::optional<重构_概念身份> 用途;
        if(离散)用途=*离散;
        std::optional<重构_概念身份> 单位;
        auto 前置=[&](变化组& 证) -> 判 {
            if(差){
                auto 入=取类型(来源==定义源::安全值目标差异 ? 定义源::安全值 : 定义源::服务值,false,&证);
                if(!入.信息){回.底座=std::move(入.底座);return 入.状态==判::未找到 ? 判::材料缺失 : 入.状态;}
                if(入.信息->单位 || 入.信息->材料!=重构_特征材料::I64标量)return 判::结构损坏;
            }
            if(!温 && (!量 || !用途))return 判::已读取;
            auto 依据=温 ? 取计量(重构_计量出处::摄氏整数量值,false,&证) : 取计量点(*用途,&证);
            if(依据.信息){
                if(量)return 判::已读取;
                if(单位 && *单位!=依据.信息->概念)return 判::前提变化;
                单位=依据.信息->概念;return 判::已读取;
            }
            回.底座=std::move(依据.底座);
            using 结=重构_结构结论;
            switch(依据.状态){
            case 结::未初始化:return 判::未初始化;
            case 结::未找到:case 结::材料缺失:return 判::材料缺失;
            case 结::重复:return 判::重复身份;
            case 结::损坏:return 判::结构损坏;
            case 结::前提变化:return 判::前提变化;
            case 结::并发冲突:return 判::并发冲突;
            case 结::资源失败:return 判::资源失败;
            case 结::停门:return 判::已停门;
            case 结::保存故障:return 判::保存故障;
            default:return 判::内部不一致;
            }
        };
        std::array<稳定码, 1> 位置{};
        auto 找 = [&] { return 概念::定位(库, std::span(&标量表[位].自键,1), 位置, 回); };
        if (!找()) return 回;
        auto& 本 = 位置[0];
        if (本 == 稳定码{}) {
            if (!新建 || !允许建立_) { 回.状态 = 判::未找到; return 回; }
            变化组 组;
            const auto 具备=前置(组);
            if(具备!=判::已读取){回.状态=具备;return 回;}
            重构_四本体根 依据{};
            if (!所属_.核根(1, 2, 所属_.键_, 依据, 回, &组)) return 回;
            读取请求 求;
            for (auto 标 : 字段标记) 求.项.push_back(概念::标记项(标));
            读取结果 取;
            if (!概念::读(库, 求, 取, 回)) return 回;
            for (std::size_t i = 0; i < 键_.size(); ++i) {
                if (!概念::核标记(取.逐项[i], 字段标记[i], 键_[i], 回)) return 回;
                组.前提.emplace_back(集合要求{std::move(求.项[i]),
                    std::vector<记录>{*取.逐项[i].front().全项}, true});
            }
            概念::加标记(组, 标量表[位].自键, 端点{根});
            const 端点 新{本片位置{0}};
            组.项.push_back(变化项{新字段{新, 类型键, 端点{键_[0]}}});
            for (std::size_t i = 0; i < 定义.size(); ++i)
                组.项.push_back(变化项{新字段{新, 键_[i+1], 直接值{定义[i]}}});
            if(量)组.项.emplace_back(变化项{新字段{新,离散键_,端点{用途->编码}}});
            if(温){
                组.项.push_back(变化项{新字段{新,键_[8],端点{单位->编码}}});
                组.项.push_back(变化项{新字段{新,声明键_[9],直接值{std::string{温度条款}}}});
            }
            if (!概念::提交(库, std::move(组), 回)) return 回;
            if (回.发表->发表情况 == 确定性::已发表) 本 = 回.发表->映射.front().编码;
            else if (!找() || 本 == 稳定码{}) return 回;
        }
        auto 核定义 = [&]() -> 判 {
            回.步骤 = 步::独读;
            读取请求 求;
            if(保护){
                const auto 具备=前置(*保护);
                if(具备!=判::已读取)return 具备;
            }
            求.项.push_back(概念::标记项(标量表[位].自键));
            求.项.push_back(读取项{邻接项{本, 方向::入向, 边类::父子}});
            求.项.push_back(读取项{宿主字段项{根, 类型键}});
            求.项.push_back(读取项{宿主字段项{本, 类型键}});
            for (std::size_t i = 1; i <= 10; ++i) {
                if(i!=9)求.项.push_back(读取项{宿主字段项{本, 键_[i]}});
            }
            if(温)求.项.push_back(读取项{宿主字段项{本,声明键_[9]}});
            if(量)求.项.push_back(读取项{宿主字段项{本,离散键_}});
            读取结果 取;
            if (!概念::读(库, 求, 取, 回) || !概念::核标记(取.逐项[0], 标量表[位].自键, 本, 回))
                return 回.状态;
            if (保护) {
                for (std::size_t i = 0; i < 求.项.size(); ++i) {
                    std::vector<记录> 原;
                    for (const auto& 项 : 取.逐项.at(i)) {
                        if (!项.全项) return 判::内部不一致;
                        原.push_back(*项.全项);
                    }
                    保护->前提.emplace_back(集合要求{求.项[i], std::move(原), false});
                }
            }
            const auto& 组 = 取.逐项;
            for (std::size_t i = 1; i < 11; ++i) {
                if (组[i].empty()) return 判::材料缺失;
                if (组[i].size() != 1) return 判::重复身份;
                if (!组[i].front().全项) return 判::内部不一致;
            }
            if(!组[12].empty() || (!温 && !组[11].empty()))return 判::结构损坏;
            if(量){
                重构_结构回执 验;
                auto* 字=特征结构内部::单字段(组[13],本,离散键_,验);
                auto* 引=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
                if(!引 || *引==稳定码{})return 判::结构损坏;
                if(用途 && 用途->编码!=*引)return 判::引用冲突;
                if(!用途){
                    用途=重构_概念身份{*引};
                    const auto 果=前置(*保护);
                    if(果!=判::已读取)return 果;
                }
            }
            if(温){
                重构_结构回执 验;
                if(!定键内部::核引用(组[11],本,键_[8],单位->编码,验))return 判::结构损坏;
                auto* 源=条文内部::取值(组[13],本,声明键_[9],验);
                if(!源 || *源!=直接值{std::string{温度条款}})return 判::结构损坏;
            }
            auto* 边 = std::get_if<外部关系>(&*组[1].front().全项);
            if (!边 || 边->类型 != 边类::父子 || 边->源 != 根 || 边->目标 != 本 || 边->角色)
                return 判::结构损坏;
            if (回.发表 && 回.发表->发表情况 == 确定性::已发表 && 回.发表->映射[0].父边 != 边->编码)
                return 判::内部不一致;
            auto 当前 = 定义;
            for (std::size_t i = 2; i < 11; ++i) {
                auto* 字 = std::get_if<字段关系>(&*组[i].front().全项);
                if (!字 || 字->宿主 != (i == 2 ? 根 : 本)
                    || 字->键 != (i <= 3 ? 类型键 : 键_[i-3])) return 判::结构损坏;
                if (i <= 3) {
                    if (字->内容 != 字段内容{i == 2 ? 所属_.键_[2] : 键_[0]}) return 判::结构损坏;
                } else {
                    auto* 值 = std::get_if<直接值>(&字->内容);
                    auto* 数 = 值 ? std::get_if<std::int64_t>(值) : nullptr;
                    if (!数 || (i == 9 ? *数 < 0 : *数 != 定义[i-4])) return 判::结构损坏;
                    当前[i-4] = *数;
                }
            }
            if(!联合 && 保护){
                重构_结构回执 验;
                if(!定键内部::同根复核(库,合,验)){
                    回.底座=std::move(验.底座);
                    using 结=重构_结构结论;
                    switch(验.状态){
                    case 结::前提变化:return 判::前提变化;
                    case 结::资源失败:return 判::资源失败;
                    case 结::停门:return 判::已停门;
                    case 结::保存故障:return 判::保存故障;
                    case 结::损坏:return 判::结构损坏;
                    default:return 判::内部不一致;
                    }
                }
            }
            回.信息.emplace(重构_先天类型信息{{本}, {根}, 来源, static_cast<重构_特征材料>(当前[0]),
                当前[1], 当前[2], static_cast<重构_特征比较>(当前[3]), static_cast<重构_特征聚合>(当前[4]),
                当前[5], static_cast<重构_概念生命周期>(当前[6]), 单位, 用途});
            return 判::已读取;
        };
        auto 状态 = 核定义();
        if (状态 != 判::已读取) { 概念::失败(回, 状态); return 回; }
        回.状态 = !新建 ? 判::已读取 :
            回.发表 && 回.发表->发表情况 == 确定性::已发表 ? 判::已建立 : 判::已复用;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}

bool 重构_特征概念类::核方法规格(新_基础数据集& 库, 定义源 源, 变化组& 组, 稳定码& 出, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (&库 != &所属_.库_) { 回.状态 = 结::输入非法; return false; }
    auto 取 = 取类型(源, false, &组);
    if (取.信息) { 出 = 取.信息->身份.编码; return true; }
    回.底座 = std::move(取.底座);
    switch (取.状态) {
    case 判::未初始化: 回.状态 = 结::未初始化; break;
    case 判::输入非法: 回.状态 = 结::输入非法; break;
    case 判::未找到: case 判::材料缺失: 回.状态 = 结::材料缺失; break;
    case 判::已停门: 回.状态 = 结::停门; break;
    case 判::前提变化: 回.状态 = 结::前提变化; break;
    case 判::重复身份: 回.状态 = 结::重复; break;
    case 判::资源失败: 回.状态 = 结::资源失败; break;
    case 判::内部不一致: 回.状态 = 结::内部不一致; break;
    default: 回.状态 = 结::损坏;
    }
    return false;
}

重构_先天类型结果 重构_特征概念类::读取先天类型(定义源 来源) const noexcept {
    return 取类型(来源, false);
}

重构_先天类型结果 重构_特征概念类::建立或取得先天类型(定义源 来源) noexcept {
    return 取类型(来源, true);
}

重构_先天类型结果 重构_特征概念类::获取先天类型(const 重构_概念身份& 身份) const noexcept {
    return 按码取标量(身份, nullptr);
}

重构_先天类型结果 重构_特征概念类::按码取标量(重构_概念身份 身份, 变化组* 保护) const noexcept {
    重构_先天类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return 回; }
    try {
        回.步骤 = 步::定位;
        读取请求 求;
        求.项.push_back(读取项{宿主字段项{身份.编码, 身份.编码}});
        读取结果 取;
        if (!概念::读(所属_.库_, 求, 取, 回)) return 回;
        const auto& 组 = 取.逐项.front();
        回.状态 = 判::非本类;
        if (组.empty()) return 回;
        if (组.size() != 1 || !组.front().全项) { 回.状态 = 判::结构损坏; return 回; }
        auto* 字 = std::get_if<字段关系>(&*组.front().全项);
        auto* 直 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
        auto* 文 = 直 ? std::get_if<std::string>(直) : nullptr;
        if (文) for (std::size_t i = 0; i < std::size(标量表); ++i) if (*文 == 标量表[i].自键) {
            auto 查 = 取类型(static_cast<定义源>(i), false, 保护);
            if (查.信息 && 查.信息->身份 != 身份) {
                查.状态 = 判::前提变化;
                查.信息.reset();
            }
            return 查;
        }
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}
重构_非标量类型结果 重构_特征概念类::取非标量(重构_非标量来源 来源, bool 建立, 变化组* 联合,
    const 重构_先天图结果* 同组范围) const noexcept {
    重构_非标量类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    const auto 序 = static_cast<std::size_t>(来源);
    if (序 >= 非标量标记.size()) { 回.状态 = 判::输入非法; return 回; }
    using 域源 = 重构_非标量来源;
    const bool 集合 = 来源 == 域源::交互对象;
    const bool 引用存在 = 集合 || 来源 == 域源::所属整体 || 来源 == 域源::交互者 ||
        来源 == 域源::所在场景 || 来源 == 域源::参与交互者;
    const bool 尺寸=来源==域源::三维空间尺寸;
    const bool 空间=来源==域源::三维空间坐标 || 尺寸;
    const bool 分量=空间 || 来源==域源::RGB颜色;
    const auto 下=空间 && !尺寸 ? INT64_MIN : std::int64_t{0};
    const auto 上=空间 ? INT64_MAX : std::int64_t{255};
    const bool 格=来源==域源::二维轮廓 || 来源==域源::三维体素;
    std::optional<领域键> 对象;
    for(const auto& [槽,范围]:对象范围)if(槽==来源){对象=范围;break;}
    const bool 批次=来源==域源::词典来源批次;
    const bool 外设成员=来源==域源::外设存在标识;
    const bool 外设=外设成员 || 来源==域源::外设场景标识;
    const bool 早期=来源==域源::本次词义 || 来源==域源::概念名称挂接;
    const bool 定义域=早期 || 来源==域源::归类采用概念;
    const bool 要前置=空间 || 对象 || 外设 || 定义域;
    const bool 全域 = 批次 || 格 || 来源 == 域源::登录名 || 来源 == 域源::姓名 || 来源 == 域源::权限角色 || 来源 == 域源::性别;
    auto 域根 = 引用存在 ? 所属_.键_[5] : (对象 || 外设 || 定义域) ? 稳定码{} : 键_[11];
    const auto 材料 = 集合 ? 重构_特征材料::存在引用集合 : (引用存在 || 外设成员) ? 重构_特征材料::存在节点引用 :
        来源==域源::二维轮廓 ? 重构_特征材料::二维二值格 : 来源==域源::三维体素 ? 重构_特征材料::三维二值格 :
        全域 ? 重构_特征材料::UTF8字符串 : 分量 ? 重构_特征材料::I64数组 : 重构_特征材料::信息节点引用;
    const auto 比较 = 集合 ? 重构_特征比较::存在集合判等 : (引用存在 || 外设成员) ? 重构_特征比较::存在身份精确 : (分量 || 全域) ? 重构_特征比较::完整材料精确 : 重构_特征比较::信息引用身份精确;
    const auto 聚合 = (集合 || 分量 || (全域 && !批次)) ? 重构_特征聚合::完整材料精确集合 : 重构_特征聚合::不自动聚合;
    constexpr auto 活跃 = 重构_概念生命周期::活跃;
    constexpr std::int64_t 首分量 = 9300;
    auto& 库 = 所属_.库_;
    const auto& 类键 = 所属_.键_[0];
    const auto& 根 = 所属_.键_[6];
    const auto 标 = 非标量标记[序];
    try {
        变化组 局部;
        auto* 保护=联合 ? 联合 : 要前置 ? &局部 : nullptr;
        std::optional<重构_概念身份> 单位;
        auto 转=[&](重构_结构回执& 验){
            回.底座=std::move(验.底座);
            using 结=重构_结构结论;
            switch(验.状态){
            case 结::未初始化:return 判::未初始化;
            case 结::未找到:case 结::材料缺失:return 判::材料缺失;
            case 结::重复:return 判::重复身份;
            case 结::损坏:return 判::结构损坏;
            case 结::引用冲突:return 判::引用冲突;
            case 结::前提变化:return 判::前提变化;
            case 结::并发冲突:return 判::并发冲突;
            case 结::资源失败:return 判::资源失败;
            case 结::停门:return 判::已停门;
            case 结::保存故障:return 判::保存故障;
            case 结::发布未定:return 判::发布未定;
            case 结::已发表读回失败:return 判::已发表读回失败;
            case 结::输入非法:return 判::输入非法;
            default:return 判::内部不一致;
            }
        };
        auto 前置=[&](变化组& 证,bool 首建=false){
            if(外设){
                重构_结构回执 验;
                if(!重构_场景类::核外设类型(库,域根,证,验))return 转(验);
                return 判::已读取;
            }
            if(同组范围){
                if(建立 || !联合 || 联合!=&证 || 对象!=领域键::语言分界材料 ||
                    同组范围->状态!=重构_结构结论::已读 || 同组范围->保护.前提.empty())return 判::输入非法;
                const auto 位=同组范围->定义.find(static_cast<int>(*对象));
                if(位==同组范围->定义.end() || 位->second.身份==稳定码{})return 判::结构损坏;
                域根=位->second.身份;
                return 判::已读取;
            }
            if(对象 || 定义域){
                auto 核=定义域 ? 重构_先天概念类::核基础引用域(所属_,406,首建 && 早期)
                    : 重构_先天概念类::核独立范围(所属_,*对象);
                using 结=重构_结构结论;
                if(核.状态!=结::已读 && 核.状态!=结::新建 && 核.状态!=结::复用){
                    const auto 果=转(核);
                    if(核.发表)回.范围回执.emplace(std::move(static_cast<重构_结构回执&>(核)));
                    return 果;
                }
                if(核.发表)回.范围回执.emplace(std::move(static_cast<重构_结构回执&>(核)));
                auto 位=核.定义.find(定义域 ? 406 : static_cast<int>(*对象));
                if(位==核.定义.end() || 位->second.身份==稳定码{} || 核.保护.前提.empty())return 判::结构损坏;
                if(域根!=稳定码{} && 域根!=位->second.身份)return 判::前提变化;
                域根=位->second.身份;
                for(auto& 项:核.保护.前提)证.前提.push_back(std::move(项));
                return 判::已读取;
            }
            auto 量=取计量(重构_计量出处::场景毫米,false,&证);
            if(!量.信息)return 转(量);
            if(单位 && *单位!=量.信息->概念)return 判::前提变化;
            单位=量.信息->概念;
            return 判::已读取;
        };
        const auto 角色=[&](std::size_t i){return 空间 ? 空间键_[i+(尺寸 ? 3 : 0)] : 键_[14+i];};
        std::array<稳定码,1> 码{};
        auto 找 = [&] { return 概念::定位(库, std::span(非标量标记).subspan(序, 1), 码, 回); };
        if (!找()) return 回;
        auto& 本 = 码[0];
        bool 新 = false;
        std::array<std::size_t,3> 分量位{};
        std::array<稳定码,1> 成员键{};
        if (全域 && !概念::定位(库, std::array{材料域键名}, 成员键, 回)) return 回;
        std::optional<std::size_t> 新键;
        if (本 == 稳定码{}) {
            if (!建立 || !允许建立_) { 回.状态 = 判::未找到; return 回; }
            变化组 组;
            if(要前置 && (回.状态=前置(组,true))!=判::已读取)return 回;
            重构_四本体根 依据{};
            if (!所属_.核根(引用存在 ? 0 : 1, 2, 所属_.键_, 依据, 回, &组)) return 回;
            读取请求 求;
            for (auto 名 : 字段标记) 求.项.push_back(概念::标记项(名));
            读取结果 读;
            if (!概念::读(库, 求, 读, 回)) return 回;
            for (std::size_t i = 0; i < 键_.size(); ++i) {
                if (!概念::核标记(读.逐项[i], 字段标记[i], 键_[i], 回)) return 回;
                组.前提.emplace_back(集合要求{std::move(求.项[i]), std::vector<记录>{*读.逐项[i][0].全项}, true});
            }
            概念::加标记(组, 标, 端点{根});
            const 本片位置 主{0};
            auto 写数 = [&](本片位置 点, std::size_t i, std::int64_t 值) {
                组.项.push_back(变化项{新字段{点, 键_[i], 直接值{值}}});
            };
            组.项.push_back(变化项{新字段{主, 类键, 端点{键_[0]}}});
            写数(主, 1, static_cast<std::int64_t>(材料));
            写数(主, 4, static_cast<std::int64_t>(比较));
            写数(主, 5, static_cast<std::int64_t>(聚合));
            写数(主, 6, 0);
            写数(主, 7, static_cast<std::int64_t>(活跃));
            if (全域) {
                if (成员键[0] == 稳定码{}) {
                    新键 = 组.项.size();
                    概念::加标记(组, 材料域键名);
                }
            } else if (!分量) 组.项.push_back(变化项{新字段{主, 键_[10], 端点{域根}}});
            else for (std::size_t i = 0; i < 3; ++i) {
                分量位[i] = 组.项.size();
                const 本片位置 子{分量位[i]};
                组.项.push_back(变化项{新节点{端点{主}, 首分量+static_cast<std::int64_t>(i)}});
                组.项.push_back(变化项{新字段{子, 类键, 端点{键_[12]}}});
                组.项.push_back(变化项{新字段{子, 键_[13], 端点{角色(i)}}});
                写数(子, 2, 下);
                写数(子, 3, 上);
                if(单位)组.项.emplace_back(变化项{新字段{子,键_[8],端点{单位->编码}}});
            }
            if (!概念::提交(库, std::move(组), 回)) return 回;
            新 = 回.发表->发表情况 == 确定性::已发表;
            if (新) 本 = 回.发表->映射[0].编码;
            else if (!找() || 本 == 稳定码{}) return 回;
        }
        if (全域 && 成员键[0] == 稳定码{}) {
            if (新 && 新键) 成员键[0] = 回.发表->映射.at(*新键).编码;
            else if (!概念::定位(库, std::array{材料域键名}, 成员键, 回)) return 回;
            if (成员键[0] == 稳定码{}) { 概念::失败(回, 判::材料缺失); return 回; }
        }
        重构_非标量类型信息 实{{本},{根},来源,材料,重构_概念定义引用域{键_[11]},比较,聚合,0,活跃,{}};
        auto 核 = [&]() -> 判 {
            回.步骤 = 步::独读;
            if(要前置){
                const auto 果=前置(*保护);
                if(果!=判::已读取)return 果;
            }
            读取请求 求;
            for (std::int64_t i = 0; i < 3; ++i)
                求.项.push_back(读取项{邻接项{本, 方向::出向, 边类::父子, 首分量+i}});
            读取结果 读;
            重构_三分量域 域{};
            std::array<外部关系,3> 边{};
            if (分量) {
                if (!概念::读(库, 求, 读, 回)) return 回.状态;
                for (std::size_t i = 0; i < 3; ++i) {
                    const auto& 组 = 读.逐项[i];
                    if (组.size() != 1) return 组.empty() ? 判::材料缺失 : 判::重复身份;
                    auto* 链 = 组[0].全项 ? std::get_if<外部关系>(&*组[0].全项) : nullptr;
                    if (!链 || 链->源 != 本 || 链->类型 != 边类::父子 || 链->角色 != 首分量+static_cast<std::int64_t>(i)
                        || 链->编码 != 组[0].编码 || 链->目标 == 本 || 链->目标 == 稳定码{}) return 判::结构损坏;
                    if (新) {
                        const auto& 映 = 回.发表->映射.at(分量位[i]);
                        if (映.编码 != 链->目标 || 映.父边 != 链->编码) return 判::内部不一致;
                    }
                    边[i] = *链;
                    域[i] = {链->目标, 角色(i), 下, 上, 单位};
                }
            }
            求.项.push_back(概念::标记项(标));
            求.项.push_back(读取项{邻接项{本, 方向::入向, 边类::父子}});
            auto 加 = [&](const 稳定码& 点, const 稳定码& 键) {
                求.项.push_back(读取项{宿主字段项{点, 键}});
            };
            加(根, 类键);
            加(本, 类键);
            for (std::size_t i = 1; i <= 8; ++i) 加(本, 键_[i]);
            加(本, 键_[10]);
            if (引用存在) 加(域根, 类键);
            if (全域) {
                求.项.push_back(概念::标记项(材料域键名));
                加(本, 成员键[0]);
            }
            if (分量) for (const auto& 项 : 域) {
                const auto& 点 = 项.节点;
                求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
                加(点, 类键);
                for (std::size_t j : std::array<std::size_t,4>{13,2,3,8}) 加(点, 键_[j]);
            }
            if (!概念::读(库, 求, 读, 回)) return 回.状态;
            if (保护) {
                for (std::size_t i = 0; i < 求.项.size(); ++i) {
                    std::vector<记录> 原;
                    for (auto& 项 : 读.逐项.at(i)) {
                        if (!项.全项) return 判::内部不一致;
                        原.push_back(*项.全项);
                    }
                    保护->前提.emplace_back(集合要求{求.项[i], std::move(原), true});
                }
            }
            const auto& 组 = 读.逐项;
            if (!概念::核标记(组[3], 标, 本, 回)) return 回.状态;
            auto 单 = [&](std::size_t i) -> const 记录* {
                const auto& 见 = 组.at(i);
                if (见.size() != 1 || !见[0].全项) return nullptr;
                return &*见[0].全项;
            };
            auto 核边 = [&](std::size_t i, const 外部关系& 期望) {
                auto* 项 = 单(i);
                return 项 && std::get_if<外部关系>(项) && std::get<外部关系>(*项) == 期望
                    && 组[i][0].编码 == 期望.编码;
            };
            auto 字 = [&](std::size_t i, const 稳定码& 点, const 稳定码& 键) -> const 字段内容* {
                auto* 项 = 单(i);
                auto* 值 = 项 ? std::get_if<字段关系>(项) : nullptr;
                return 值 && 值->宿主 == 点 && 值->键 == 键 && 组[i][0].编码 == 值->编码 ? &值->内容 : nullptr;
            };
            auto 合 = [&](std::size_t i, const 稳定码& 点, const 稳定码& 键, 字段内容 期望) {
                auto* 值 = 字(i, 点, 键);
                return 值 && *值 == 期望;
            };
            for (std::size_t i = 0; i < 组.size(); ++i) {
                const bool 空 = (i < 3 && !分量) || i == 8 || i == 9 || i == 14 || (i == 15 && (分量 || 全域)) || (全域 && i == 17)
                    || (!空间 && i >= 16 && (i-16)%6 == 5);
                if (空 && !组[i].empty()) return 判::结构损坏;
                if (!空 && 组[i].size() != 1) return 组[i].empty() ? 判::材料缺失 : 判::重复身份;
            }
            if (!核边(4, {组[4][0].编码, 根, 本, 边类::父子, 0}) ||
                (新 && 回.发表->映射[0].父边 != 组[4][0].编码)) return 判::结构损坏;
            if (!合(5, 根, 类键, 所属_.键_[2]) || !合(6, 本, 类键, 键_[0])
                || !合(7, 本, 键_[1], 直接值{static_cast<std::int64_t>(材料)})
                || !合(10, 本, 键_[4], 直接值{static_cast<std::int64_t>(比较)})
                || !合(11, 本, 键_[5], 直接值{static_cast<std::int64_t>(聚合)})
                || !合(13, 本, 键_[7], 直接值{static_cast<std::int64_t>(活跃)})) return 判::结构损坏;
            auto* 数 = 字(12, 本, 键_[6]);
            auto* 直 = 数 ? std::get_if<直接值>(数) : nullptr;
            auto* 次 = 直 ? std::get_if<std::int64_t>(直) : nullptr;
            if (!次 || *次 < 0) return 判::结构损坏;
            实.引用实例数 = *次;
            if (全域) {
                if (!概念::核标记(组[16], 材料域键名, 成员键[0], 回)) return 回.状态;
                实.值域 = 重构_全材料域{};
            } else if (!分量 && !合(15, 本, 键_[10], 域根)) return 判::结构损坏;
            if(对象 || 外设 || 定义域){
                if(外设)实.值域=重构_外设定位域{域根};
                else if(定义域)实.值域=重构_概念定义引用域{键_[11],域根};
                else 实.值域=重构_信息对象引用域{域根};
                if(!联合){
                    重构_结构回执 验;
                    if(!定键内部::同根复核(库,局部,验))return 转(验);
                }
            }
            if (引用存在) {
                if (!合(16, 域根, 类键, 所属_.键_[1])) return 判::结构损坏;
                if (集合) 实.值域 = 重构_存在集合域{域根};
                else 实.值域 = 重构_存在引用域{域根};
            }
            if (分量) {
                for (std::size_t i = 0; i < 3; ++i) {
                    const auto 起 = 16+i*6;
                    const auto& 点 = 域[i].节点;
                    if (!核边(i, 边[i]) || !核边(起, 边[i])
                        || !合(起+1, 点, 类键, 键_[12]) || !合(起+2, 点, 键_[13], 域[i].角色)
                        || !合(起+3, 点, 键_[2], 直接值{域[i].下界})
                        || !合(起+4, 点, 键_[3], 直接值{域[i].上界})
                        || (单位 && !合(起+5,点,键_[8],单位->编码))) return 判::结构损坏;
                }
                实.值域 = 域;
                if(空间 && !联合){
                    重构_结构回执 验;
                    if(!定键内部::同根复核(库,局部,验))return 转(验);
                }
            }
            return 判::已读取;
        };
        const auto 结 = 核();
        if (结 != 判::已读取) { 概念::失败(回, 结); return 回; }
        回.信息 = 实;
        回.状态 = 建立 ? (新 ? 判::已建立 : 判::已复用) : 判::已读取;
        回.步骤 = 步::交付;
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}

bool 重构_特征概念类::同库(const 新_基础数据集& 库) const noexcept { return &所属_.库_==&库; }

重构_非标量类型结果 重构_特征概念类::读取非标量类型(重构_非标量来源 来源) const noexcept {
    return 取非标量(来源, false);
}

重构_非标量类型结果 重构_特征概念类::建立或取得非标量类型(重构_非标量来源 来源) noexcept {
    return 取非标量(来源, true);
}

重构_非标量类型结果 重构_特征概念类::获取非标量类型(const 重构_概念身份& 身份) const noexcept {
    return 按码取非标量(身份,nullptr);
}

重构_非标量类型结果 重构_特征概念类::按码取非标量(const 重构_概念身份& 身份,变化组* 保护) const noexcept {
    重构_非标量类型结果 回;
    if (!就绪_ || !所属_.就绪_) { 回.状态 = 判::未初始化; return 回; }
    if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return 回; }
    try {
        回.步骤 = 步::定位;
        读取请求 求;
        求.项.push_back(读取项{宿主字段项{身份.编码, 身份.编码}});
        读取结果 取;
        if (!概念::读(所属_.库_, 求, 取, 回)) return 回;
        const auto& 组 = 取.逐项.front();
        回.状态 = 判::非本类;
        if (组.empty()) return 回;
        if (组.size() != 1 || !组.front().全项) { 回.状态 = 判::结构损坏; return 回; }
        auto* 字 = std::get_if<字段关系>(&*组.front().全项);
        auto* 直 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
        auto* 文 = 直 ? std::get_if<std::string>(直) : nullptr;
        if (文) for (std::size_t i = 0; i < 非标量标记.size(); ++i) if (*文 == 非标量标记[i]) {
            // 自键只决定到哪一条定义核验。正式取型会重核自键并保护完整定义。
            auto 查 = 取非标量(static_cast<重构_非标量来源>(i),false,保护);
            if (查.信息 && 查.信息->身份 != 身份) {
                查.状态 = 判::前提变化;
                查.信息.reset();
            }
            return 查;
        }
    } catch (const std::bad_alloc&) { 概念::失败(回, 判::资源失败); }
    catch (const std::length_error&) { 概念::失败(回, 判::资源失败); }
    catch (...) { 概念::失败(回, 判::内部不一致); }
    return 回;
}

bool 重构_特征概念类::参加计数(新_基础数据集& 库, const 重构_非标量类型信息& 类,
    变化组& 组, 重构_结构回执& 回) const {
    return 增实例引用(库, 类.身份.编码, 类.引用实例数, 组, 回);
}

bool 重构_特征概念类::增实例引用(新_基础数据集& 库, 稳定码 点, std::int64_t 次数,
    变化组& 组, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (&所属_.库_ != &库 || 次数 < 0) { 回.状态 = 结::输入非法; return false; }
    if (次数 == INT64_MAX) { 回.状态 = 结::资源失败; return false; }
    读取请求 求;
    求.项.push_back(读取项{宿主字段项{点, 键_[6]}});
    读取结果 读;
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    const auto& 项 = 读.逐项.front();
    auto* 字 = 项.size() == 1 && 项[0].全项 ? std::get_if<字段关系>(&*项[0].全项) : nullptr;
    if (!字 || 字->内容 != 字段内容{直接值{次数}}) { 回.状态 = 结::前提变化; return false; }
    组.项.push_back(变化项{改字段{字->编码, 直接值{次数+1}}});
    return true;
}
bool 重构_特征概念类::参加解除反向(稳定码 点,稳定码 名,稳定码& 字段,变化组& 组,重构_结构回执& 回) const {
    读取请求 求;
    求.项.push_back(读取项{目标引用项{名,键_[9]}});
    读取结果 读;
    if(!定键内部::取保护(所属_.库_,求,读,组,回) || !定键内部::核引用(读.逐项[0],点,键_[9],名,回))return false;
    字段=读.逐项[0].front().编码;
    组.项.push_back(变化项{删除项{按码项{种类::字段,字段}}});
    return true;
}
void 重构_特征概念类::参加反向(稳定码 点, 本片位置 名, 变化组& 组) const {
    组.项.push_back(变化项{新字段{点, 键_[9], 端点{名}}});
}
namespace {
using 问题 = 重构_颜色问题;
using 颜色码 = 重构_颜色材料身份;
using 色值 = 重构_颜色准确值;

template<class 结果, class 操作>
结果 颜色计算(操作 执行) noexcept {
    结果 回;
    try {
        if (执行(回)) {
            回.状态 = 判::已读取;
            回.步骤 = 步::交付;
            回.失败项.reset();
        }
    } catch (const std::bad_alloc&) { 回.状态 = 判::资源失败; }
    catch (const std::length_error&) { 回.状态 = 判::资源失败; }
    catch (...) { 回.状态 = 判::内部不一致; }
    return 回;
}

bool 取颜色(const 重构_特征值类& 服务, const 重构_三分量域& 域, 颜色码 码, std::size_t 序,
    色值& 实, 重构_颜色回执& 回) {
    回.失败项 = 序;
    回.步骤 = 步::定位;
    if (码.编码 == 稳定码{}) { 回.状态 = 判::输入非法; 回.问题 = 问题::空码; return false; }
    auto 取 = 服务.获取特征值(码.编码);
    if (!取.信息) {
        回.问题 = 问题::取材;
        回.取材结论 = 取.状态;
        回.底座 = std::move(取.底座);
        using 材 = 重构_特征值结论;
        switch (取.状态) {
        case 材::未初始化: 回.状态 = 判::未初始化; break;
        case 材::输入非法: 回.状态 = 判::输入非法; break;
        case 材::未找到: 回.状态 = 判::未找到; break;
        case 材::类别不符: case 材::非本类: 回.状态 = 判::非本类; break;
        case 材::材料缺失: 回.状态 = 判::材料缺失; break;
        case 材::资源失败: 回.状态 = 判::资源失败; break;
        case 材::未开放或已停门: 回.状态 = 判::已停门; break;
        case 材::前提变化: 回.状态 = 判::前提变化; break;
        case 材::并发冲突: 回.状态 = 判::并发冲突; break;
        case 材::重复身份: 回.状态 = 判::重复身份; break;
        case 材::结构损坏: case 材::关系损坏: 回.状态 = 判::结构损坏; break;
        default: 回.状态 = 判::内部不一致;
        }
        return false;
    }
    回.步骤 = 步::复核;
    const auto& 文 = 取.信息->内容;
    auto* 数组 = std::get_if<std::vector<std::int64_t>>(&文.材料);
    if (文.类型 != 重构_材料类型::I64数组 || !数组) {
        回.问题 = 问题::物理类型; 回.状态 = 判::输入非法; return false;
    }
    if (数组->size() != 域.size()) { 回.问题 = 问题::分量数; 回.状态 = 判::输入非法; return false; }
    for (std::size_t i = 0; i < 域.size(); ++i) {
        auto 分量 = 数组->at(i);
        if (分量 < 域[i].下界 || 分量 > 域[i].上界) {
            回.问题 = 问题::越域; 回.状态 = 判::输入非法; return false;
        }
        实[i] = 分量;
    }
    return true;
}
} // namespace

bool 重构_特征概念类::核颜色规则(const 重构_特征值类& 服务, 重构_三分量域& 域, 重构_颜色回执& 回) const {
    if (&服务.数据集_ != &所属_.库_) { 回.状态 = 判::输入非法; 回.问题 = 问题::跨库; return false; }
    if (!服务.就绪_) { 回.状态 = 判::未初始化; return false; }
    auto 定 = 读取非标量类型(重构_非标量来源::RGB颜色);
    if (!定.信息) {
        static_cast<重构_概念回执&>(回) = std::move(static_cast<重构_概念回执&>(定));
        回.问题 = 问题::类型定义;
        return false;
    }
    auto* 项 = std::get_if<重构_三分量域>(&定.信息->值域);
    if (!项 || 定.信息->材料 != 重构_特征材料::I64数组 ||
        定.信息->比较 != 重构_特征比较::完整材料精确 || 定.信息->聚合 != 重构_特征聚合::完整材料精确集合) {
        回.状态 = 判::结构损坏; 回.问题 = 问题::类型定义; return false;
    }
    域 = *项;
    return true;
}

重构_颜色结果 重构_特征概念类::核颜色材料(const 重构_特征值类& 服务, 颜色码 码) const noexcept {
    return 颜色计算<重构_颜色结果>([&](重构_颜色结果& 回) {
        重构_三分量域 域{};
        色值 实{};
        if (!核颜色规则(服务, 域, 回) || !取颜色(服务, 域, 码, 0, 实, 回)) return false;
        回.值 = 实;
        return true;
    });
}

重构_颜色比较结果 重构_特征概念类::比较颜色材料(const 重构_特征值类& 服务, 颜色码 左, 颜色码 右) const noexcept {
    return 颜色计算<重构_颜色比较结果>([&](重构_颜色比较结果& 回) {
        重构_三分量域 域{};
        色值 甲{}, 乙{};
        if (!核颜色规则(服务, 域, 回) || !取颜色(服务, 域, 左, 0, 甲, 回)) return false;
        if (左 == 右) 乙 = 甲;
        else if (!取颜色(服务, 域, 右, 1, 乙, 回)) return false;
        if (甲 == 乙 && 左 != 右) { 回.问题 = 问题::同值异码; 回.状态 = 判::重复身份; return false; }
        回.相等 = 甲 == 乙;
        return true;
    });
}

重构_颜色聚合结果 重构_特征概念类::聚合颜色材料(const 重构_特征值类& 服务,
    std::span<const 颜色码> 组) const noexcept {
    return 颜色计算<重构_颜色聚合结果>([&](重构_颜色聚合结果& 回) {
        重构_三分量域 域{};
        if (!核颜色规则(服务, 域, 回)) return false;
        std::set<颜色码> 身份;
        std::set<色值> 已核;
        for (std::size_t i = 0; i < 组.size(); ++i) {
            if (!身份.insert(组[i]).second) continue;
            色值 实{};
            if (!取颜色(服务, 域, 组[i], i, 实, 回)) return false;
            if (!已核.insert(实).second) {
                回.问题 = 问题::同值异码; 回.状态 = 判::重复身份; return false;
            }
        }
        回.失败项.reset();
        回.有序域.emplace(身份.begin(), 身份.end());
        return true;
    });
}
重构_文本单点结果 重构_特征概念类::建立或取得文本单点(const 重构_特征值类& 值,
    重构_概念身份 根, 稳定码 成员) const noexcept {
    return 取文本单点(值, 根, 成员, false, true);
}
重构_文本单点结果 重构_特征概念类::按值读取文本单点(const 重构_特征值类& 值,
    重构_概念身份 根, 稳定码 成员) const noexcept {
    return 取文本单点(值, 根, 成员, false, false);
}
重构_文本单点结果 重构_特征概念类::按码读取文本单点(const 重构_特征值类& 值,
    重构_概念身份 根, 重构_概念身份 子域) const noexcept {
    return 取文本单点(值, 根, 子域.编码, true, false);
}

重构_文本单点结果 重构_特征概念类::取文本单点(const 重构_特征值类& 值, 重构_概念身份 根,
    稳定码 输入, bool 按码, bool 建立, 变化组* 联合, std::string* 单项原文) const noexcept {
    using 结 = 重构_结构结论;
    using 阶 = 重构_结构步骤;
    using 材 = 重构_特征值结论;
    return 定键内部::受理<重构_文本单点结果>([&](重构_文本单点结果& 回) {
        auto& 库 = 所属_.库_;
        if (!核值史服务(库, 值, 回)) return;
        if (输入 == 稳定码{} || 输入 == 根.编码) { 回.状态 = 结::输入非法; return; }
        回.步骤 = 阶::定位;
        变化组 本组;
        auto& 组 = 联合 ? *联合 : 本组;
        if (联合 && 建立) { 回.状态 = 结::输入非法; return; }
        auto 定 = 按码取非标量(根, &组);
        if (!定.信息) { 词条内部::交付概念失败(定, 回); return; }
        const auto& 型 = *定.信息;
        if (型.材料 != 重构_特征材料::UTF8字符串 || !std::holds_alternative<重构_全材料域>(型.值域)) {
            回.状态 = 结::非本类; return;
        }
        读取请求 求;
        求.项.push_back(定键内部::标记项(材料域键名));
        读取结果 读;
        if (!定键内部::取保护(库, 求, 读, 组, 回)) return;
        if (读.逐项[0].empty()) { 回.状态 = 结::材料缺失; return; }
        if (读.逐项[0].size() != 1) { 回.状态 = 结::重复; return; }
        const auto 对应 = 读.逐项[0].front().对应节点;
        if (!对应 || *对应 == 稳定码{}) { 回.状态 = 结::损坏; return; }
        const auto 键 = *对应;
        if (!定键内部::正确标记(读.逐项[0], 材料域键名, 键, 回)) return;
        稳定码 点{}, 成员{}, 父边{};
        auto 取材失败 = [&](重构_读取结果& 失) {
            回.底座 = std::move(失.底座);
            switch (失.状态) {
            case 材::未初始化: 回.状态 = 结::未初始化; break;
            case 材::未找到: case 材::材料缺失: 回.状态 = 结::材料缺失; break;
            case 材::类别不符: case 材::非本类: 回.状态 = 结::非本类; break;
            case 材::前提变化: 回.状态 = 结::前提变化; break;
            case 材::重复候选: case 材::重复身份: 回.状态 = 结::重复; break;
            case 材::资源失败: 回.状态 = 结::资源失败; break;
            case 材::未开放或已停门: 回.状态 = 结::停门; break;
            case 材::保存故障: 回.状态 = 结::保存故障; break;
            case 材::内部不一致: 回.状态 = 结::内部不一致; break;
            default: 回.状态 = 结::损坏;
            }
        };
        if (按码) {
            点 = 输入;
            求.项 = {读取项{邻接项{点, 方向::入向, 边类::父子}}, 读取项{宿主字段项{点, 键}}};
            if (!定键内部::取保护(库, 求, 读, 组, 回)) return;
            if (读.逐项[0].empty() && 读.逐项[1].empty()) { 回.状态 = 结::未找到; return; }
            auto* 上 = 条文内部::取边(读.逐项[0], 回);
            if (!上) return;
            if (上->源 != 根.编码 || 上->角色 != 0) { 回.状态 = 结::非本类; return; }
            if (读.逐项[1].size() > 1) { 回.状态 = 结::范围未开放; return; }
            auto* 字 = 特征结构内部::单字段(读.逐项[1], 点, 键, 回);
            if (!字) return;
            auto* 引 = std::get_if<稳定码>(&字->内容);
            if (!引 || *引 == 稳定码{}) { 回.状态 = 结::损坏; return; }
            成员 = *引;
        } else 成员 = 输入;

        // 成员由原值所有者按完整材料确认。再用 FT 下的单一成员引用定位，不复制字节。
        auto 材料 = 值.获取特征值(成员);
        if (!材料.信息) { 取材失败(材料); return; }
        const auto& 原 = 材料.信息->内容;
        if (原.类型 != 重构_材料类型::UTF8字符串) { 回.状态 = 结::非本类; return; }
        if (单项原文) {
            // 已知 FC 的只读投影。成员 V 由其持有引用保护，原值不可变。
            if (!按码 || !联合 || 建立) { 回.状态 = 结::输入非法; return; }
            if (材料.信息->节点 != 成员 || !std::holds_alternative<std::string>(原.材料)) {
                回.状态 = 结::损坏; return;
            }
        } else {
            auto 同值 = 值.查询特征值(原);
            if (!同值.信息) { 取材失败(同值); return; }
            if (同值.信息->节点 != 成员 || 同值.信息->内容.材料 != 原.材料) { 回.状态 = 结::损坏; return; }
        }
        读取项 限{邻接项{根.编码, 方向::出向, 边类::父子, 0}};
        限.同宿主.push_back({键, 字段内容{成员}});
        求.项 = {限};
        if (!定键内部::取保护(库, 求, 读, 组, 回)) return;
        if (读.逐项.front().empty()) {
            if (按码) { 回.状态 = 结::前提变化; return; }
            if (!建立 || !允许建立_) {
                if (定键内部::同根复核(库, 组, 回)) 回.状态 = 结::未找到;
                return;
            }
            std::get<集合要求>(组.前提.back()).最终唯一 = true;
            const 本片位置 新{0};
            组.项.push_back(变化项{新节点{端点{根.编码}, 0}});
            组.项.push_back(变化项{新字段{新, 所属_.键_[0], 端点{键_[0]}}});
            auto 记 = [&](std::size_t 位, std::int64_t 数) {
                组.项.push_back(变化项{新字段{新, 键_[位], 直接值{数}}});
            };
            记(1, static_cast<std::int64_t>(型.材料));
            记(4, static_cast<std::int64_t>(型.比较));
            记(5, static_cast<std::int64_t>(型.聚合));
            记(6, 0);
            记(7, static_cast<std::int64_t>(重构_概念生命周期::活跃));
            组.项.push_back(变化项{新字段{新, 键, 端点{成员}}});
            回.步骤 = 阶::发布;
            const auto 数量 = 组.项.size();
            if (!定键内部::核发表(库.发布({std::move(组)}), 数量, 回)) return;
            const auto& 映 = 回.发表->映射.front();
            if (!映.父边) { 定键内部::失败(回, 结::内部不一致); return; }
            auto 查 = 按码读取文本单点(值, 根, {映.编码});
            回.底座 = std::move(查.底座);
            if (!查.信息) { 定键内部::失败(回, 查.状态); return; }
            if (查.信息->成员 != 成员) { 定键内部::失败(回, 结::前提变化); return; }
            回.信息 = std::move(查.信息);
            回.状态 = 结::新建;
            回.步骤 = 阶::交付;
            return;
        }
        auto* 下 = 条文内部::取边(读.逐项.front(), 回);
        if (!下) return;
        if (下->源 != 根.编码 || 下->目标 == 稳定码{} || 下->角色 || 下->类型 != 边类::父子) {
            回.状态 = 结::损坏; return;
        }
        if (按码 && 下->目标 != 点) { 回.状态 = 结::前提变化; return; }
        点 = 下->目标;
        父边 = 下->编码;
        回.步骤 = 阶::核验;
        求.项 = {读取项{邻接项{点, 方向::入向, 边类::父子}}, 读取项{宿主字段项{点, 所属_.键_[0]}},
            读取项{宿主字段项{点, 键}}};
        for (auto i : {1,4,5,6,7,2,3,8,10}) 求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
        if (!定键内部::取保护(库, 求, 读, 组, 回)) return;
        const auto& 行 = 读.逐项;
        auto* 上 = 条文内部::取边(行[0], 回);
        if (!上) return;
        if (上->编码 != 父边 || 上->源 != 根.编码 || 上->目标 != 点 || 上->角色 || 上->类型 != 边类::父子) {
            回.状态 = 结::前提变化; return;
        }
        if (行[2].size() > 1) { 回.状态 = 结::范围未开放; return; }
        if (!定键内部::核引用(行[1], 点, 所属_.键_[0], 键_[0], 回)
            || !定键内部::核引用(行[2], 点, 键, 成员, 回)) return;
        std::array<std::int64_t,5> 数{};
        constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
        for (std::size_t i = 0; i < 位.size(); ++i) {
            auto* 直 = 条文内部::取值(行[i+3], 点, 键_[位[i]], 回);
            if (!直) return;
            auto* 量 = std::get_if<std::int64_t>(直);
            if (!量) { 回.状态 = 结::损坏; return; }
            数[i] = *量;
        }
        if (数[0] != static_cast<std::int64_t>(型.材料) || 数[1] != static_cast<std::int64_t>(型.比较)
            || 数[2] != static_cast<std::int64_t>(型.聚合) || 数[3] < 0
            || 数[4] != static_cast<std::int64_t>(重构_概念生命周期::活跃)) { 回.状态 = 结::损坏; return; }
        for (std::size_t i = 8; i < 行.size(); ++i) if (!行[i].empty()) { 回.状态 = 结::损坏; return; }
        if (!联合 && !定键内部::同根复核(库, 组, 回)) return;
        回.信息 = 重构_文本单点信息{{点}, 型, 成员, 数[3]};
        if (单项原文) *单项原文=std::move(std::get<std::string>(材料.信息->内容.材料));
        回.状态 = 建立 ? 结::复用 : 结::已读;
        回.步骤 = 阶::交付;
    });
}

bool 重构_特征概念类::核标量层(const 重构_先天类型信息& 型, std::span<标量层> 层,
    变化组& 组, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (层.empty()) return true;
    auto 拒 = [&](结 因 = 结::损坏) { 回.状态 = 因; return false; };
    const auto 类键 = 所属_.键_[0];
    读取请求 求;
    for (const auto& 行 : 层) {
        求.项.push_back(读取项{邻接项{行.点, 方向::入向, 边类::父子}});
        求.项.push_back(读取项{宿主字段项{行.点, 类键}});
        for (auto i : {1,2,3,4,5,6,7,8,10}) 求.项.push_back(读取项{宿主字段项{行.点, 键_[i]}});
    }
    读取结果 读;
    if (!定键内部::取保护(所属_.库_, 求, 读, 组, 回)) return false;
    std::size_t 位 = 0;
    for (auto& 行 : 层) {
        const auto 点 = 行.点;
        const auto* 项 = 读.逐项.data()+位;
        位 += 11;
        if (项[1].empty() && 项[0].empty()) return 拒(结::未找到);
        auto* 字 = 特征结构内部::单字段(项[1], 点, 类键, 回);
        if (!字) return false;
        if (字->内容 != 字段内容{键_[0]}) return 拒(结::非本类);
        auto* 边 = 条文内部::取边(项[0], 回);
        if (!边) return false;
        if (边->角色 || 边->类型 != 边类::父子 || 边->目标 != 点 || 边->源 == 稳定码{}
            || 边->编码 == 稳定码{} || 边->编码 != 项[0][0].编码 || 边->源 == 点) return 拒();
        if (边->源 == 所属_.键_[6]) return 拒(结::非本类);
        if (行.父边 != 稳定码{} && (行.父边 != 边->编码 || 行.父 != 边->源)) return 拒(结::前提变化);
        行.父 = 边->源;
        行.父边 = 边->编码;
        if (!项[10].empty()) return 拒(结::范围未开放);
        if(型.单位){
            if(!定键内部::核引用(项[9],点,键_[8],型.单位->编码,回))return false;
        }else if(!项[9].empty())return 拒();
        std::array<std::int64_t,7> 数{};
        for (std::size_t j = 0; j < 数.size(); ++j) {
            auto* 值 = 条文内部::取值(项[j+2], 点, 键_[j+1], 回);
            if (!值) return false;
            auto* 实 = std::get_if<std::int64_t>(值);
            if (!实) return 拒();
            数[j] = *实;
        }
        if (数[0] != static_cast<std::int64_t>(型.材料) || 数[1] > 数[2]
            || 数[1] < 型.下界 || 数[2] > 型.上界 || 数[3] != static_cast<std::int64_t>(型.比较)
            || 数[4] != static_cast<std::int64_t>(型.聚合) || 数[5] < 0
            || 数[6] != static_cast<std::int64_t>(重构_概念生命周期::活跃)) return 拒();
        行.下界 = 数[1]; 行.上界 = 数[2]; 行.引用实例数 = 数[5];
    }
    return true;
}

重构_标量单点结果 重构_特征概念类::按码读取标量单点(重构_概念身份 根, 重构_概念身份 子域) const noexcept {
    return 核单点(根, 子域, nullptr);
}
重构_标量单点结果 重构_特征概念类::核单点(重构_概念身份 根, 重构_概念身份 子域, 变化组* 联) const noexcept {
    using 结 = 重构_结构结论;
    using 阶 = 重构_结构步骤;
    return 定键内部::受理<重构_标量单点结果>([&](重构_标量单点结果& 回) {
        if (子域.编码 == 稳定码{} || 子域 == 根) { 回.状态 = 结::输入非法; return; }
        变化组 本;
        auto& 组 = 联 ? *联 : 本;
        回.步骤 = 阶::定位;
        auto 定 = 按码取标量(根, &组);
        if (!定.信息) { 词条内部::交付概念失败(定, 回); return; }
        const auto& 型 = *定.信息;
        std::set<稳定码> 路;
        标量层 行{}, 首{};
        auto 点 = 子域.编码;
        回.步骤 = 阶::核验;
        for (;;) {
            if (!路.insert(点).second) { 回.状态 = 结::损坏; return; }
            const auto 下 = 行;
            行 = 标量层{点};
            if (!核标量层(型, {&行,1}, 组, 回)) return;
            if (行.点 == 子域.编码) {
                if (行.下界 != 行.上界) { 回.状态 = 结::非本类; return; }
                首 = 行;
            } else if (行.下界 > 下.下界 || 行.上界 < 下.上界
                || (行.下界 == 下.下界 && 行.上界 == 下.上界)) { 回.状态 = 结::损坏; return; }
            if (行.父 == 根.编码) break;
            点 = 行.父;
        }
        if (行.下界 == 型.下界 && 行.上界 == 型.上界) { 回.状态 = 结::损坏; return; }
        if (!联 && !定键内部::同根复核(所属_.库_, 组, 回)) return;
        回.信息 = 重构_标量单点信息{子域, {首.父}, 型, 首.下界, 首.引用实例数};
        回.状态 = 结::已读;
        回.步骤 = 阶::交付;
    });
}

重构_标量单点结果 重构_特征概念类::取单点(重构_概念身份 根, std::int64_t 值, bool 建立) const noexcept {
    using 结 = 重构_结构结论;
    using 阶 = 重构_结构步骤;
    return 定键内部::受理<重构_标量单点结果>([&](重构_标量单点结果& 回) {
        变化组 组;
        回.步骤 = 阶::定位;
        auto 定 = 按码取标量(根, &组);
        if (!定.信息) { 词条内部::交付概念失败(定, 回); return; }
        const auto& 型 = *定.信息;
        if (值 < 型.下界 || 值 > 型.上界 || 型.下界 == 型.上界) { 回.状态 = 结::输入非法; return; }
        auto& 库 = 所属_.库_;
        标量层 父{根.编码, {}, {}, 型.下界, 型.上界};
        std::set<稳定码> 已见{根.编码};
        // 只查当前父的直接值域。用完整兄弟范围保护查无，防止另一发布同时插入。
        for (;;) {
            读取请求 求;
            求.项.push_back(读取项{邻接项{父.点, 方向::出向, 边类::父子, 0}});
            读取结果 读;
            if (!定键内部::取保护(库, 求, 读, 组, 回)) return;
            std::vector<标量层> 层;
            for (const auto& 项 : 读.逐项.front()) {
                auto* 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
                if (!边 || 边->类型 != 边类::父子 || 边->角色 || 边->源 != 父.点
                    || 边->目标 == 稳定码{} || 边->编码 == 稳定码{} || 边->编码 != 项.编码
                    || !已见.insert(边->目标).second) { 回.状态 = 结::损坏; return; }
                层.push_back({边->目标, 父.点, 边->编码});
            }
            if (!核标量层(型, 层, 组, 回)) return;
            std::optional<标量层> 下;
            for (const auto& 行 : 层) {
                if (行.下界 < 父.下界 || 行.上界 > 父.上界 ||
                    (行.下界 == 父.下界 && 行.上界 == 父.上界)) { 回.状态 = 结::损坏; return; }
                if (值 < 行.下界 || 值 > 行.上界) continue;
                if (下) { 回.状态 = 结::重复; return; }
                下 = 行;
            }
            if (!下) break;
            if (下->下界 == 下->上界) {
                if (!定键内部::同根复核(库, 组, 回)) return;
                回.信息 = 重构_标量单点信息{{下->点}, {父.点}, 型, 值, 下->引用实例数};
                回.状态 = 建立 ? 结::复用 : 结::已读;
                回.步骤 = 阶::交付;
                return;
            }
            父 = *下;
        }
        if (!建立 || !允许建立_) {
            if (定键内部::同根复核(库, 组, 回)) 回.状态 = 结::未找到;
            return;
        }
        const 本片位置 本{0};
        组.项.push_back(变化项{新节点{端点{父.点}, 0}});
        组.项.push_back(变化项{新字段{本, 所属_.键_[0], 端点{键_[0]}}});
        auto 数 = 正式定义(标量表[static_cast<std::size_t>(型.来源)]);
        数[1] = 数[2] = 值;
        for (std::size_t i = 0; i < 数.size(); ++i)
            组.项.push_back(变化项{新字段{本, 键_[i+1], 直接值{数[i]}}});
        if(型.单位)组.项.push_back(变化项{新字段{本,键_[8],端点{型.单位->编码}}});
        回.步骤 = 阶::发布;
        const auto 数量 = 组.项.size();
        if (!定键内部::核发表(库.发布({std::move(组)}), 数量, 回)) return;
        const auto& 映 = 回.发表->映射.front();
        if (!映.父边) { 定键内部::失败(回, 结::内部不一致); return; }
        auto 查 = 按码读取标量单点(根, {映.编码});
        回.底座 = std::move(查.底座);
        if (!查.信息) { 定键内部::失败(回, 查.状态); return; }
        if (查.信息->值 != 值 || 查.信息->直接上位.编码 != 父.点) { 定键内部::失败(回, 结::前提变化); return; }
        回.信息 = std::move(查.信息);
        回.状态 = 结::新建;
        回.步骤 = 阶::交付;
    });
}

重构_标量单点结果 重构_特征概念类::建立或取得标量单点(重构_概念身份 根, std::int64_t 值) const noexcept {
    return 取单点(根, 值, true);
}
重构_标量单点结果 重构_特征概念类::按值读取标量单点(重构_概念身份 根, std::int64_t 值) const noexcept {
    return 取单点(根, 值, false);
}

bool 重构_特征概念类::追溯所属(稳定码 点, 稳定码& 根, 变化组& 组, 重构_结构回执& 回) const {
    auto 拒 = [&] { 回.状态 = 重构_结构结论::损坏; return false; };
    auto& 库 = 所属_.库_;
    const auto 类键 = 所属_.键_[0];
    std::set<稳定码> 路;
    // 精确概念只沿唯一父边回到 FT。无需读取同域的其它概念和实例。
    for (;;) {
        if (!路.insert(点).second) return 拒();
        读取请求 求;
        求.项 = {读取项{宿主字段项{点, 类键}}, 读取项{邻接项{点, 方向::入向, 边类::父子}},
            读取项{宿主字段项{点, 键_[7]}}};
        读取结果 读;
        if (!定键内部::取保护(库, 求, 读, 组, 回)
            || !定键内部::核引用(读.逐项[0], 点, 类键, 键_[0], 回)) return false;
        auto* 边 = 条文内部::取边(读.逐项[1], 回);
        if (!边) return false;
        if (边->目标 != 点 || 边->类型 != 边类::父子 || 边->角色 || 边->源 == 稳定码{}) return 拒();
        auto* 生 = 条文内部::取值(读.逐项[2], 点, 键_[7], 回);
        if (!生) return false;
        if (*生 != 直接值{static_cast<std::int64_t>(重构_概念生命周期::活跃)}) return 拒();
        if (边->源 == 所属_.键_[6]) break;
        点 = 边->源;
    }
    根 = 点;
    return true;
}

bool 重构_特征概念类::核值史服务(新_基础数据集& 库, const 重构_特征值类& 材料, 重构_结构回执& 回) const {
    if (!同库(库) || &材料.数据集_ != &库) { 回.状态 = 重构_结构结论::输入非法; return false; }
    if (!就绪_ || !所属_.就绪_ || !材料.就绪_) { 回.状态 = 重构_结构结论::未初始化; return false; }
    return true;
}

bool 重构_特征概念类::核普通目标(稳定码 点, bool& 专属, 变化组& 组, 重构_结构回执& 回,
    std::map<稳定码,重构_非标量类型信息>* 类型组) const {
    using 结 = 重构_结构结论;
    专属 = false;
    if (类型组 && 类型组->contains(点)) return true;
    读取请求 求;
    求.项 = {读取项{宿主字段项{点, 所属_.键_[0]}}};
    读取结果 读;
    if (!定键内部::取保护(所属_.库_, 求, 读, 组, 回)) return false;
    auto* 字 = 特征结构内部::单字段(读.逐项[0], 点, 所属_.键_[0], 回);
    if (!字) return false;
    auto* 类 = std::get_if<稳定码>(&字->内容);
    if (!类) { 回.状态 = 结::损坏; return false; }
    if (二次就绪_ && *类==二次键_[0]) {
        auto 定=取二次定义({},点,false,&组);
        if(!定.信息){回=std::move(定);return false;}
        return true;
    }
    if (声明值_ && *类 == 声明键_[4]) {
        auto 定=取待完善({},点,nullptr,&组);
        if(!定.信息){回=std::move(定);return false;}
        return true;
    }
    if (声明值_ && *类 == 声明键_[1]) {
        专属=true;
        auto 量=取计量点({点},&组);
        if(!量.信息){回=std::move(量);return false;}
        if(量.信息->概念.编码!=点){回.状态=结::引用冲突;return false;}
        return true;
    }
    if (*类 != 键_[0]) {
        专属 = true;
        return 所属_.存在引用_.核专属目标(点, *类, 组, 回);
    }
    稳定码 根{};
    if (!追溯所属(点, 根, 组, 回)) return false;
    auto 型 = 按码取非标量({根}, &组);
    if (!型.信息 && 型.状态==判::非本类 && 根==点) {
        auto 标=按码取标量({点},&组);
        if(!标.信息){词条内部::交付概念失败(标,回);return false;}
        return true;
    }
    if (!型.信息) { 词条内部::交付概念失败(型, 回); return false; }
    if (根 == 点) {
        if (类型组) 类型组->emplace(根, std::move(*型.信息));
        return true;
    }
    if(型.信息->材料==重构_特征材料::I64数组){
        auto 子=取结构子域({根},{点},nullptr,false,&组,&*型.信息);
        if(!子.信息 && 子.状态==结::非本类 && 型.信息->来源==重构_非标量来源::RGB颜色){
            auto 域=取颜色成员域({点},{},{},{},&组);
            if(!域.信息){回=std::move(域);return false;}
            return true;
        }
        if(!子.信息){回=std::move(子);return false;}
        return true;
    }
    // 命名只核已发布文本单点的独立身份、成员和活跃父链。完整值由签发方按原值入口核交。
    if (型.信息->材料 != 重构_特征材料::UTF8字符串) { 回.状态 = 结::范围未开放; return false; }
    求.项 = {定键内部::标记项(材料域键名)};
    if (!定键内部::取保护(所属_.库_, 求, 读, 组, 回)) return false;
    auto 域 = 读.逐项[0].empty() ? 稳定码{} : 读.逐项[0][0].对应节点.value_or(稳定码{});
    if (!定键内部::正确标记(读.逐项[0], 材料域键名, 域, 回)) return false;
    求.项 = {读取项{宿主字段项{点,域}},读取项{邻接项{点,方向::入向,边类::父子}}};
    if (!定键内部::取保护(所属_.库_, 求, 读, 组, 回)) return false;
    auto* 成员 = 特征结构内部::单字段(读.逐项[0], 点, 域, 回);
    if (!成员) return false;
    auto* 引 = std::get_if<稳定码>(&成员->内容);
    auto* 父 = 条文内部::取边(读.逐项[1], 回);
    if (!父) return false;
    if (!引 || *引 == 稳定码{} || 父->源 != 根 || 父->目标 != 点 || 父->角色) {
        回.状态 = 结::损坏; return false;
    }
    return true;
}

bool 重构_特征概念类::核值史类型(新_基础数据集& 库, const 重构_特征值类& 材料, 重构_值史投影& 实,
    变化组& 组, 重构_结构回执& 回, std::string* 单项原文) const {
    using 结 = 重构_结构结论;
    auto 拒 = [&](结 因 = 结::损坏) { 回.状态 = 因; return false; };
    const auto 类键 = 所属_.键_[0];
    if (!追溯所属(实.当前.所属特征概念, 实.类型根, 组, 回)) return false;
    const auto 点 = 实.类型根;
    auto 定 = 按码取非标量({点}, &组);
    if (单项原文 && ((定.信息 && (定.信息->材料!=重构_特征材料::UTF8字符串 ||
        实.当前.所属特征概念==点)) || (!定.信息 && 定.状态==判::非本类)))return 拒(结::非本类);
    if (!定.信息) {
        if (定.状态 != 判::非本类) { 词条内部::交付概念失败(定, 回); return false; }
        auto 标 = 按码取标量({点}, &组);
        if (!标.信息) {
            if (标.状态 == 判::非本类) return 拒(结::范围未开放);
            词条内部::交付概念失败(标, 回); return false;
        }
        实.材料 = 标.信息->材料;
        if (实.材料 != 重构_特征材料::I64标量) return 拒(结::范围未开放);
        for (const auto& 命 : 实.历史) {
            auto* 数 = std::get_if<std::int64_t>(&命.值);
            if (!数 || *数 < 标.信息->下界 || *数 > 标.信息->上界) return 拒();
        }
        return true;
    }
    实.材料 = 定.信息->材料;
    if (实.材料 == 重构_特征材料::存在引用集合) return 核集合史(实, 组, 回);
    // 端点必须由原场景服务核对外设世界和成员归属，不能经泛存在类型放行。
    if (std::holds_alternative<重构_外设定位域>(定.信息->值域)) return 拒(结::范围未开放);
    if (实.材料 == 重构_特征材料::UTF8字符串) {
        if (实.当前.所属特征概念 == 点)
            return (实.历史.empty() && 定.信息->引用实例数 > 0) || 拒(结::范围未开放);
        if (实.历史.size() != 1) return 拒(结::范围未开放);
        auto 子 = 取文本单点(材料, {点}, 实.当前.所属特征概念, true, false, &组, 单项原文);
        if (!子.信息) { 回 = std::move(static_cast<重构_结构回执&>(子)); return false; }
        return (子.信息->引用实例数 > 0 && 实.历史[0].值 == 重构_准确值载体{子.信息->成员}) || 拒();
    }
    std::vector<重构_颜色材料身份> 色;
    读取请求 求;
    for (const auto& 命 : 实.历史) {
        auto* 引 = std::get_if<稳定码>(&命.值);
        if (!引) return 拒();
        if (定.信息->来源 == 重构_非标量来源::RGB颜色) 色.push_back({*引});
        else 求.项.push_back(读取项{宿主字段项{*引, 类键}});
    }
    if (!色.empty()) {
        auto 聚 = 聚合颜色材料(材料, 色);
        if (!聚.有序域) { 词条内部::交付概念失败(聚, 回); return false; }
        return 聚.有序域->size() == 色.size() || 拒();
    }
    if (求.项.empty()) return true;
    const bool 存在 = 实.材料 == 重构_特征材料::存在节点引用;
    if (!存在 && 定.信息->来源 != 重构_非标量来源::概念名称挂接) return 拒(结::范围未开放);
    读取结果 读;
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    std::optional<稳定码> 类型码;
    for (std::size_t i = 0; i < 实.历史.size(); ++i) {
        const auto 引 = std::get<稳定码>(实.历史[i].值);
        auto* 字 = 特征结构内部::单字段(读.逐项[i], 引, 类键, 回);
        if (!字) return false;
        auto* 类 = std::get_if<稳定码>(&字->内容);
        if (!类 || *类 == 稳定码{}) return 拒();
        if (!存在) {
            bool 专属{};
            重构_结构回执 证;
            if (核普通目标(引, 专属, 组, 证)) continue;
            if (!专属 || 证.状态 != 结::非本类) { 回 = std::move(证); return false; }
        }
        if (类型码 && *类型码 != *类) return 拒();
        类型码 = *类;
    }
    if (!类型码) return true;
    const char* 名 = 存在 ? "HY-Ego/1140/存在节点类型/v1" : "HY-Ego/1110/代词定义类型/v1";
    求.项 = {定键内部::标记项(名)};
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    return 定键内部::正确标记(读.逐项.front(), 名, *类型码, 回);
}

bool 重构_特征概念类::参加颜色(重构_颜色参与& 事) const {
    using 结 = 重构_结构结论;
    if (&所属_.库_ != &事.库 || !就绪_) return 事.拒(结::未初始化);
    auto& 旧 = 事.旧;
    std::vector<重构_颜色材料身份> 材;
    for (auto& 项 : 旧.历史) 材.push_back(项.值);
    if (事.输入) 材.push_back(*事.输入);
    auto 聚 = 聚合颜色材料(事.服务.材料, 材);
    if (!聚.有序域) {
        事.回.底座 = std::move(聚.底座);
        if (聚.状态 == 判::资源失败) return 事.拒(结::资源失败);
        if (聚.状态 == 判::已停门) return 事.拒(结::停门);
        if (聚.状态 == 判::未找到) return 事.拒(结::未找到);
        return 事.拒(聚.失败项 && *聚.失败项 == 旧.历史.size() ? 结::输入非法 : 结::损坏);
    }
    事.新域 = std::move(*聚.有序域);
    if (事.新建 && !事.输入) return true;
    读取请求 求;
    读取结果 读;
    // 只取命中本次材料的有限域。范围空集也参加最终发布前提。
    for (auto 值 : 事.新域) 求.项.push_back(读取项{目标引用项{值.编码, 事.键[2]}});
    if (!事.读(求, 读)) return false;
    std::set<稳定码> 候选;
    for (std::size_t i=0; i<事.新域.size(); ++i) {
        for (const auto& 项 : 读.逐项[i]) {
            auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (!字 || 字->编码 != 项.编码 || 字->键 != 事.键[2] ||
                字->内容 != 字段内容{事.新域[i].编码}) return 事.拒();
            候选.insert(字->宿主);
        }
    }
    constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
    constexpr std::array<std::int64_t,5> 数{static_cast<std::int64_t>(重构_特征材料::I64数组),
        static_cast<std::int64_t>(重构_特征比较::完整材料精确),
        static_cast<std::int64_t>(重构_特征聚合::完整材料精确集合), 1, 1};
    auto 建域 = [&](稳定码 上) {
        事.准确 = 事.建(上, 0);
        事.加(事.准确, 事.类型键, 键_[0]);
        for (std::size_t i = 0; i < 位.size(); ++i) 事.记(事.准确, 键_[位[i]], 数[i]);
        for (auto 值 : 事.新域) 事.加(事.准确, 事.键[2], 值.编码);
        return true;
    };
    if (候选.empty()) return 事.新建 ? 建域(事.类型) : 事.拒();
    struct 域项 {
        稳定码 点{}, 父{}, 入边{}, 计数字{};
        std::int64_t 数量{};
        std::vector<重构_颜色材料身份> 值;
        std::vector<稳定码> 自有;
        std::vector<命中> 下位;
    };
    auto 取域 = [&](稳定码 点, 域项& 域) {
        域.点 = 点;
        读取请求 核;
        核.项 = {读取项{宿主字段项{点, 事.类型键}}, 读取项{宿主字段项{点, 事.键[2]}},
            读取项{邻接项{点, 方向::出向, 边类::父子, 0}}};
        for (auto i : 位) 核.项.push_back(读取项{宿主字段项{点, 键_[i]}});
        核.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
        核.项.push_back(读取项{目标引用项{点, 事.所属键}});
        读取结果 验;
        if (!事.读(核, 验) || !事.核(验, 0, 点, 事.类型键, 键_[0])) return false;
        auto& 行 = 验.逐项;
        auto* 边 = 条文内部::取边(行[3+位.size()], 事.回);
        if (!边) return false;
        if (边->目标 != 点 || 边->角色) return 事.拒();
        域.父 = 边->源;
        域.入边 = 边->编码;
        域.自有.push_back(行[0][0].编码);
        for (std::size_t i = 0; i < 位.size(); ++i) {
            if (位[i] == 6) {
                if (!事.数(验, i+3, 点, 键_[6], 域.数量)) return false;
                域.计数字 = 行[i+3][0].编码;
            } else if (!事.等(验, i+3, 点, 键_[位[i]], 数[i])) return false;
            域.自有.push_back(行[i+3][0].编码);
        }
        if (域.数量 < 0 || static_cast<std::size_t>(域.数量) != 行.back().size()) return 事.拒();
        bool 当前 = false;
        for (const auto& 项 : 行.back()) {
            auto 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (!字 || 字->编码 != 项.编码 || 字->键 != 事.所属键 || 字->内容 != 字段内容{点}) return 事.拒();
            if (字->编码 == 事.所属字段 && 字->宿主 == 旧.特征.编码) 当前 = true;
        }
        if (当前 != (点 == 旧.准确.编码)) return 事.拒();
        for (auto& 项 : 行[1]) {
            auto 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            auto 码 = 字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if (!码 || 字->编码 != 项.编码 || 字->宿主 != 点 || 字->键 != 事.键[2]) return 事.拒();
            域.值.push_back({*码});
            域.自有.push_back(项.编码);
        }
        if (域.值.empty()) return 事.拒();
        std::sort(域.值.begin(), 域.值.end());
        auto 实 = 聚合颜色材料(事.服务.材料, 域.值);
        if (!实.有序域) {
            事.回.底座 = std::move(实.底座);
            if (实.状态 == 判::资源失败) return 事.拒(结::资源失败);
            if (实.状态 == 判::已停门) return 事.拒(结::停门);
            return 事.拒();
        }
        if (*实.有序域 != 域.值) return 事.拒();
        域.下位 = std::move(行[2]);
        return true;
    };
    std::vector<域项> 域组;
    域组.reserve(候选.size());
    for (auto 点 : 候选) if (!取域(点, 域组.emplace_back())) return false;
    域项* 原 = nullptr;
    域项* 准 = nullptr;
    域项* 容 = nullptr;
    std::vector<域项*> 上界;
    std::set<std::vector<重构_颜色材料身份>> 签;
    for (auto& 域 : 域组) {
        if (!签.insert(域.值).second) return 事.拒(结::重复);
        if (域.值.size() == 1 && !域.下位.empty()) return 事.拒();
        if (域.父 != 事.类型) {
            auto 上 = std::find_if(域组.begin(), 域组.end(), [&](const auto& 项){ return 项.点 == 域.父; });
            if (上 == 域组.end() || 上->值.size() <= 域.值.size() ||
                !std::includes(上->值.begin(), 上->值.end(), 域.值.begin(), 域.值.end()) ||
                std::none_of(上->下位.begin(), 上->下位.end(), [&](const auto& 边){ return 边.编码 == 域.入边; }))
                return 事.拒();
        }
        if (域.点 == 旧.准确.编码) 原 = &域;
        if (域.值 == 事.新域) 准 = &域;
        else if (std::includes(域.值.begin(), 域.值.end(), 事.新域.begin(), 事.新域.end()))
            上界.push_back(&域);
    }
    if (!准) {
        for (auto* 甲 : 上界) {
            if (std::any_of(上界.begin(), 上界.end(), [&](auto* 乙) {
                return 甲->值.size() > 乙->值.size() &&
                    std::includes(甲->值.begin(),甲->值.end(),乙->值.begin(),乙->值.end());
            })) continue;
            if (容) return 事.拒(结::引用冲突);
            容=甲;
        }
    }
    auto 增加 = [&](const 域项& 域) {
        if (域.数量 == INT64_MAX) return 事.拒(结::范围未开放);
        事.准确 = 域.点;
        事.改(域.计数字, 直接值{域.数量+1});
        return true;
    };
    if (事.新建) {
        if (准) return 增加(*准);
        return 建域(容 ? 容->点 : 事.类型);
    }
    材.resize(旧.历史.size());
    std::sort(材.begin(), 材.end());
    if (!原 || 原->值 != 材 || 原->数量 <= 0) return 事.拒();
    旧.聚合 = 原->值;
    事.准确 = 原->点;
    if (!事.改变 || 准 == 原) return true;
    if (事.新域.size() != 原->值.size()+1) return 事.拒();

    // 仍有下位或被其他定义引用的域保留原义。
    auto& 下 = *原;
    bool 保护 = !下.下位.empty();
    if (下.数量 == 1 && !保护) {
        读取请求 闭;
        闭.项.push_back(读取项{闭包项{下.点}});
        if (!事.读(闭, 读)) return false;
        std::set<稳定码> 必有(下.自有.begin(), 下.自有.end());
        必有.insert(下.入边);
        必有.insert(事.所属字段);
        for (auto& 项 : 读.逐项[0]) {
            if (必有.erase(项.编码)) continue;
            auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (字 && 字->宿主 == 下.点 && 字->键 == 声明键_[9]) { 保护=true; continue; }
            if (!字 || 字->内容 != 字段内容{下.点} || 字->键 == 事.所属键)
                return 事.拒(结::引用冲突);
            保护 = true;
        }
        if (!必有.empty()) return 事.拒();
    }
    const bool 可删 = 下.数量 == 1 && !保护;
    const auto 新父 = 容 ? 容->点 : 事.类型;
    const bool 原位 = !准 && 可删 && 下.父 == 新父;
    if (准) {
        if (!增加(*准)) return false;
    } else {
        if (原位) 事.加(事.准确, 事.键[2], 事.输入->编码);
        else if (!建域(新父)) return false;
        // 仅迁移同父且被新域严格包含的直接子域。交叠不推包含。
        for (const auto& 叶 : 域组) {
            if (叶.父 != 新父 || (叶.点 == 下.点 && 可删) || 叶.值.size() >= 事.新域.size() ||
                !std::includes(事.新域.begin(),事.新域.end(),叶.值.begin(),叶.值.end())) continue;
            事.组.项.push_back(变化项{改边{叶.入边, 新边{事.准确, 叶.点, 边类::父子, 0}}});
        }
        if (原位) return true;
    }
    事.改(事.所属字段, 事.准确);
    if (!可删) {
        事.改(下.计数字, 直接值{下.数量-1});
        return true;
    }
    auto 解除 = [&](种类 类, 稳定码 码) {
        事.组.项.push_back(变化项{删除项{按码项{类, 码}}});
    };
    for (auto 码 : 下.自有) 解除(种类::字段, 码);
    解除(种类::边, 下.入边);
    解除(种类::节点, 下.点);
    return true;
}

bool 重构_特征概念类::参加单点约束(稳定码 父, 稳定码 类型键, 稳定码 成员键,
    const std::array<稳定码,2>& 值, bool 建, 变化组& 组, std::array<端点,2>& 出, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    读取请求 求;
    // 调用者已在同组核实父域及命中实际两值的所有同类型域。
    // 相交二值域共享单点身份，不按每个父另造一份定义。
    for (auto 码 : 值) 求.项.push_back(读取项{目标引用项{码, 成员键}});
    读取结果 读;
    if (!定键内部::取保护(所属_.库_, 求, 读, 组, 回)) return false;
    for (std::size_t i = 0; i < 2; ++i) {
        稳定码 单{};
        bool 见父 = false;
        std::size_t 上位数{};
        for (const auto& 项 : 读.逐项[i]) {
            auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if (!字 || 字->内容 != 字段内容{值[i]} || 字->键 != 成员键) { 回.状态 = 结::损坏; return false; }
            读取请求 找;
            找.项 = {读取项{宿主字段项{字->宿主, 成员键}}};
            读取结果 见;
            if (!定键内部::取保护(所属_.库_, 找, 见, 组, 回)) return false;
            if (见.逐项[0].size() == 2) {
                if (字->宿主 == 父) 见父 = true;
                ++上位数;
            } else if (见.逐项[0].size() == 1 && 单 == 稳定码{}) 单 = 字->宿主;
            else { 回.状态 = 结::损坏; return false; }
        }
        if (!见父) { 回.状态 = 结::前提变化; return false; }
        if (单 != 稳定码{}) { 出[i] = 单; continue; }
        if (!建) { 回.状态 = 结::损坏; return false; }
        if (上位数 > 1) { 回.状态 = 结::引用冲突; return false; }
        本片位置 点{组.项.size()};
        出[i] = 点;
        组.项.push_back(变化项{新节点{端点{父}, 0}});
        组.项.push_back(变化项{新字段{点, 类型键, 端点{键_[0]}}});
        auto 记 = [&](int j, std::int64_t 数) {
            组.项.push_back(变化项{新字段{点, 键_[j], 直接值{数}}});
        };
        记(1, static_cast<std::int64_t>(重构_特征材料::I64数组));
        记(4, static_cast<std::int64_t>(重构_特征比较::完整材料精确));
        记(5, static_cast<std::int64_t>(重构_特征聚合::完整材料精确集合));
        记(6, 0);
        记(7, 1);
        组.项.push_back(变化项{新字段{点, 成员键, 端点{值[i]}}});

    }
    return true;
}

bool 重构_特征概念类::扩整体(重构_颜色参与& 事, 稳定码 点, 稳定码 原, 稳定码 新, 稳定码 单键) const {
    using 结 = 重构_结构结论;
    const auto 域键 = 事.键[2];
    读取请求 求;
    求.项 = {读取项{目标引用项{新, 单键}}, 读取项{目标引用项{新, 域键}},
        读取项{宿主字段项{点, 单键}}, 读取项{宿主字段项{点, 键_[6]}},
        读取项{邻接项{点, 方向::出向, 边类::父子}}, 读取项{宿主字段项{点, 域键}}};
    读取结果 读;
    if (!事.读(求, 读) || !事.核(读, 2, 点, 单键, 原)) return false;
    std::int64_t 数{};
    if (!事.数(读, 3, 点, 键_[6], 数)) return false;
    if (数 != 1 || !读.逐项[0].empty() || !读.逐项[1].empty() ||
        !读.逐项[4].empty() || !读.逐项[5].empty()) return 事.拒(结::范围未开放);
    事.组.项.push_back(变化项{删除项{按码项{种类::字段, 读.逐项[2][0].编码}}});
    事.加(点, 域键, 原);
    事.加(点, 域键, 新);
    return true;
}

bool 重构_特征概念类::整体单点(新_基础数据集& 库, 稳定码 父, 稳定码 成员键, 稳定码 域键, 稳定码& 另一, bool 建,
    变化组& 组, 端点& 出, 重构_结构回执& 回) const {
    using 结 = 重构_结构结论;
    if (&库 != &所属_.库_) { 回.状态 = 结::输入非法; return false; }
    auto 定 = 取非标量(重构_非标量来源::所属整体, false, &组);
    if (!定.信息) {
        回.底座 = std::move(定.底座);
        switch (定.状态) {
        case 判::未初始化: 回.状态 = 结::未初始化; break;
        case 判::未找到: case 判::材料缺失: 回.状态 = 结::材料缺失; break;
        case 判::资源失败: 回.状态 = 结::资源失败; break;
        case 判::已停门: 回.状态 = 结::停门; break;
        case 判::前提变化: 回.状态 = 结::前提变化; break;
        case 判::重复身份: 回.状态 = 结::重复; break;
        default: 回.状态 = 结::损坏;
        }
        return false;
    }
    const auto 根 = 定.信息->身份.编码;
    const auto 类键 = 所属_.键_[0];
    读取请求 求;
    求.项.push_back(读取项{目标引用项{父, 域键}});
    求.项.push_back(读取项{目标引用项{父, 成员键}});
    读取结果 读;
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    const bool 双 = !读.逐项[0].empty();
    if (双 && (建 || !读.逐项[1].empty())) { 回.状态 = 结::范围未开放; return false; }
    if (双) 成员键 = 域键;
    const auto& 项 = 读.逐项.at(双 ? 0 : 1);
    std::get<集合要求>(组.前提.back()).最终唯一 = true;
    constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
    const std::array<std::int64_t,5> 数{static_cast<std::int64_t>(定.信息->材料),
        static_cast<std::int64_t>(定.信息->比较), static_cast<std::int64_t>(定.信息->聚合), 1, 1};
    if (项.empty()) {
        if (!建) { 回.状态 = 结::材料缺失; return false; }
        出 = 本片位置{组.项.size()};
        组.项.push_back(变化项{新节点{端点{根}, 0}});
        组.项.push_back(变化项{新字段{出, 类键, 端点{键_[0]}}});
        for (std::size_t i = 0; i < 位.size(); ++i)
            组.项.push_back(变化项{新字段{出, 键_[位[i]], 直接值{数[i]}}});
        组.项.push_back(变化项{新字段{出, 成员键, 端点{父}}});
        return true;
    }
    if (项.size() != 1) { 回.状态 = 结::重复; return false; }
    auto* 引 = 项[0].全项 ? std::get_if<字段关系>(&*项[0].全项) : nullptr;
    if (!引 || 引->内容 != 字段内容{父} || 引->键 != 成员键) { 回.状态 = 结::损坏; return false; }
    const auto 点 = 引->宿主;
    出 = 点;
    求.项 = {读取项{邻接项{点, 方向::入向, 边类::父子}}, 读取项{宿主字段项{点, 类键}},
        读取项{宿主字段项{点, 成员键}}, 读取项{宿主字段项{点, 键_[8]}}};
    for (auto i : 位) 求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
    if (!定键内部::取保护(库, 求, 读, 组, 回)) return false;
    auto* 边 = 条文内部::取边(读.逐项[0], 回);
    if (!边) return false;
    if (边->源 != 根 || 边->目标 != 点 || 边->角色 || !读.逐项[3].empty()) {
        回.状态 = 结::损坏; return false;
    }
    if (!定键内部::核引用(读.逐项[1], 点, 类键, 键_[0], 回)) return false;
    if (双) {
        auto& 列 = 读.逐项[2];
        if (列.size() != 2) { 回.状态 = 结::损坏; return false; }
        bool 命中父 = false;
        for (const auto& 行 : 列) {
            auto* 字 = 行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
            auto* 值 = 字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if (!值 || *值 == 稳定码{}) { 回.状态 = 结::损坏; return false; }
            if (*值 == 父) 命中父 = true;
            else 另一 = *值;
        }
        if (!命中父 || 另一 == 稳定码{}) { 回.状态 = 结::损坏; return false; }
    } else if (!定键内部::核引用(读.逐项[2], 点, 成员键, 父, 回)) return false;
    for (std::size_t i = 0; i < 位.size(); ++i) {
        auto* 字 = 特征结构内部::单字段(读.逐项[4+i], 点, 键_[位[i]], 回);
        if (!字) return false;
        if (位[i] != 6) {
            if (字->内容 != 字段内容{直接值{数[i]}}) { 回.状态 = 结::损坏; return false; }
            continue;
        }
        auto* 值 = std::get_if<直接值>(&字->内容);
        auto* 次 = 值 ? std::get_if<std::int64_t>(值) : nullptr;
        if (!次 || *次 < 1) { 回.状态 = 结::损坏; return false; }
        if (建) {
            if (*次 == INT64_MAX) { 回.状态 = 结::范围未开放; return false; }
            组.项.push_back(变化项{改字段{字->编码, 直接值{*次+1}}});
        }
    }
    return true;
}
bool 重构_特征概念类::参加复合(重构_复合参与& 事) const {
    using namespace 基础数据;
    using 结=重构_结构结论;
    using 端=端点;
    auto& 值=事.服务.材料;
    if (&事.库!=&所属_.库_ || &值.数据集_!=&事.库 || (事.写 && 事.保存!=&值)) return 事.拒(结::输入非法);
    if (!就绪_ || !值.就绪_) return 事.拒(结::未初始化);
    auto& k=事.键;
    const auto 根=所属_.键_[6],存在根=所属_.键_[5],类=事.动键[13];
    auto 物=[&](端 点,重构_特征材料 材,重构_特征比较 比,重构_特征聚合 聚) {
        return 事.引(点,类,键_[0]) && 事.记(点,键_[1],static_cast<std::int64_t>(材))
            && 事.记(点,键_[4],static_cast<std::int64_t>(比)) && 事.记(点,键_[5],static_cast<std::int64_t>(聚))
            && 事.记(点,键_[7],1);
    };
    // 原计量概念的两个定义属性。仅在正式计时口径内复用。
    const std::array<std::string,2> 属性{std::string("计量对象=")+时间对象,std::string("计量口径=")+纳秒口径};
    std::array<端,2> 依据{};
    for (std::size_t i=0;i<属性.size();++i) {
        重构_材料输入 入{重构_材料类型::UTF8字符串,属性[i]};
        auto 失败值=[&](auto& 项) {
            using 码=重构_特征值结论;
            事.回.底座=std::move(项.底座);
            switch (项.状态) {
            case 码::未找到: case 码::材料缺失: return 事.拒(结::材料缺失);
            case 码::资源失败: return 事.拒(结::资源失败);
            case 码::未开放或已停门: return 事.拒(结::停门);
            case 码::前提变化: return 事.拒(结::前提变化);
            case 码::并发冲突: return 事.拒(结::并发冲突);
            case 码::保存故障: return 事.拒(结::保存故障);
            case 码::发布未定: return 事.拒(结::发布未定);
            case 码::已发表读回失败: return 事.拒(结::已发表读回失败);
            default: return 事.拒();
            }
        };
        稳定码 原{};
        if (事.写) {
            auto 存=事.保存->保存或取得特征值(入);
            if (!存.节点) return 失败值(存);
            原=*存.节点;
        } else {
            auto 查=值.查询特征值(入);
            if (!查.信息) return 失败值(查);
            原=查.信息->节点;
        }
        if (!事.字(原,值.键_[5],直接值{属性[i]}) || !事.子(根,7161001+static_cast<std::int64_t>(i),依据[i],true)
            || !物(依据[i],重构_特征材料::UTF8字符串,重构_特征比较::完整材料精确,重构_特征聚合::完整材料精确集合)
            || !事.记(依据[i],键_[6],0) || !事.引(依据[i],k[9],原)) return false;
    }
    if (!事.子(存在根,7161001,事.单位,true) || !事.引(事.单位,类,k[10]) || !事.记(事.单位,键_[7],1)
        || !事.字(事.单位,k[12],直接值{std::string(时间条款)})) return false;
    if (事.写 && std::holds_alternative<本片位置>(事.单位)) {
        for (auto& 项:依据) if (!事.引(事.单位,k[11],项)) return false;
    } else {
        const auto 本=std::get<稳定码>(事.单位);
        事.实.计量=本;
        读取结果 见;
        if (!事.读(读取项{宿主字段项{本,k[11]}},见)) return false;
        std::set<稳定码> 余;
        for (auto& 项:依据) {
            auto* 码=std::get_if<稳定码>(&项);
            if (!码 || !余.insert(*码).second) return 事.拒();
        }
        for (auto& 行:见.逐项[0]) {
            auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
            auto* 指=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if (!指 || !余.erase(*指)) return 事.拒();
        }
        if (!余.empty()) return 事.拒(结::材料缺失);
    }
    std::map<std::pair<稳定码,稳定码>,端> 已定;
    auto 标量=[&](端 点,std::int64_t 下,std::int64_t 上) {
        return 物(点,重构_特征材料::I64标量,重构_特征比较::I64数值,重构_特征聚合::I64连续值归组)
            && 事.记(点,键_[2],下) && 事.记(点,键_[3],上) && 事.引(点,键_[8],事.单位);
    };
    for (auto& 对:事.实.期间.时间对) {
        auto 左=对.前.特征类型,右=对.后.特征类型;
        auto [位,初]=已定.try_emplace({左,右});
        auto& 型=位->second;
        if (初) {
            读取结果 见;
            if (!事.读(读取项{逆查项{k[1],字段内容{左}},{{k[2],字段内容{右}}}},见)) return false;
            if (见.逐项[0].empty()) {
                if (!事.写) return 事.拒(结::材料缺失);
                std::get<集合要求>(事.组.前提.back()).最终唯一=true;
                型=事.建(根,0);
            } else {
                if (见.逐项[0].size()!=1) return 事.拒(结::重复);
                auto& 行=见.逐项[0].front();
                auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
                if (!字 || !事.父核(字->宿主,根,0)) return 事.拒();
                型=字->宿主;
            }
            if (!标量(型,INT64_MIN,INT64_MAX) || !事.引(型,k[1],左) || !事.引(型,k[2],右)
                || !事.引(型,k[3],k[0]) || !事.记(型,键_[6],0)) return false;
        }
        端 域{};
        if (!事.子(型,对.时间差纳秒,域,true) || !标量(域,对.时间差纳秒,对.时间差纳秒)) return false;
        if (auto* 点=std::get_if<稳定码>(&域)) {
            读取结果 见;
            if (!事.读(读取项{目标引用项{*点,k[15]}},见)) return false;
            auto 数=static_cast<std::int64_t>(见.逐项[0].size());
            if (!事.记(域,键_[6],数)) return false;
            if (事.写) {
                auto& 前=std::get<集合要求>(事.组.前提.back());
                auto& 字=std::get<字段关系>(std::get<std::vector<记录>>(前.预期).front());
                if (数==INT64_MAX) return 事.拒(结::范围未开放);
                事.组.项.push_back(变化项{改字段{字.编码,直接值{数+1}}});
            } else 事.实.结果.push_back({{},std::get<稳定码>(型),*点});
        } else if (!事.记(域,键_[6],1)) return false;
        事.域.push_back(域);
    }
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_特征概念类::参加方法(重构_治理参与& 事) const {
    using 源=重构_治理类型来源;
    using 结=重构_结构结论;
    if(!同库(事.库))return 事.拒(结::输入非法);
    constexpr std::array 序{源::方法启用,源::条件结果配对数,源::已知结果配对数};
    for(std::size_t i=0;i<序.size();++i){
        auto 定=取类型(序[i],false,&事.组);
        if(!定.信息){词条内部::交付概念失败(定,事.回);return false;}
        auto& 实=*定.信息;
        事.类型[i]=实.身份.编码;
        if(!事.建){
            if(实.引用实例数<1)return 事.拒();
            continue;
        }
        if(实.引用实例数==INT64_MAX)return 事.拒(结::资源失败);
        读取请求 求;
        求.项.push_back(读取项{宿主字段项{实.身份.编码,键_[6]}});
        读取结果 读;
        if(!定键内部::取保护(事.库,求,读,事.组,事.回))return false;
        auto* 字=特征结构内部::单字段(读.逐项[0],实.身份.编码,键_[6],事.回);
        if(!字)return false;
        if(字->内容!=字段内容{直接值{实.引用实例数}})return 事.拒(结::前提变化);
        事.组.项.push_back(变化项{改字段{字->编码,直接值{实.引用实例数+1}}});
    }
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
namespace {
using 结构码 = 重构_结构结论;
结构码 计量材料状态(重构_特征值结论 码) noexcept {
    using 结=重构_特征值结论;
    switch(码){
    case 结::未找到:return 结构码::未找到;
    case 结::未初始化:return 结构码::未初始化;
    case 结::材料缺失:return 结构码::材料缺失;
    case 结::重复身份:case 结::重复候选:return 结构码::重复;
    case 结::未开放或已停门:return 结构码::停门;
    case 结::资源失败:return 结构码::资源失败;
    case 结::前提变化:return 结构码::前提变化;
    case 结::并发冲突:return 结构码::并发冲突;
    case 结::保存故障:return 结构码::保存故障;
    case 结::发布未定:return 结构码::发布未定;
    case 结::已发表读回失败:return 结构码::已发表读回失败;
    case 结::关系损坏:case 结::结构损坏:return 结构码::损坏;
    default:return 结构码::内部不一致;
    }
}
}
重构_结构回执 重构_特征概念类::初始化声明(重构_特征值类& 值, 重构_引导方式 方式) noexcept {
    声明值_=nullptr;
    return 定键内部::受理<重构_结构回执>([&](auto& 回){
        if(!核值史服务(所属_.库_,值,回))return;
        if(允许建立_!=(方式==重构_引导方式::受控首建)){回.状态=结构码::输入非法;return;}
        constexpr std::array 名{材料域键名,"HY-Ego/7100/普通存在概念类型/v1","HY-Ego/7100/自身特征投影/v1",
            "HY-Ego/7161/计量依据/v1","HY-Ego/7160/待完善特征概念节点类型/v1",
            "HY-Ego/7160/待完善特征概念登记字段/v1","HY-Ego/7160/待完善特征概念来源字段/v1",
            "HY-Ego/7160/待完善特征概念词条字段/v1","HY-Ego/7160/待完善I64声明上位字段/v1",
            "HY-Ego/7160/规范条款字段/v1"};
        if(!定键内部::初始化键(所属_.库_,方式,名,声明键_,回))return;
        constexpr std::array 分量{"HY-Ego/7160/三维坐标X角色/v1","HY-Ego/7160/三维坐标Y角色/v1",
            "HY-Ego/7160/三维坐标Z角色/v1","HY-Ego/7160/三维尺寸X跨度角色/v1",
            "HY-Ego/7160/三维尺寸Y跨度角色/v1","HY-Ego/7160/三维尺寸Z跨度角色/v1"};
        if(!定键内部::初始化键(所属_.库_,方式,分量,空间键_,回))return;
        constexpr std::array 计量{"HY-Ego/8121/离散数量适用计量/v1"};
        if(!定键内部::初始化键(所属_.库_,方式,计量,std::span(&离散键_,1),回))return;
        声明值_=&值;
    });
}

重构_计量结果 重构_特征概念类::取计量(重构_计量出处 据,bool 建,变化组* 共同) const noexcept {
    if(据==重构_计量出处::摄氏整数量值)return 取计量定义("温度","摄氏温标，摄氏度整数量值",温度条款,建,共同);
    if(据==重构_计量出处::时间差纳秒)return 取计量定义(时间对象,纳秒口径,时间条款,建,共同);
    if(据==重构_计量出处::场景毫米)return 取计量定义("长度","场景三维坐标和尺寸接口规定的毫米",长度条款,建,共同);
    重构_计量结果 回;回.状态=重构_结构结论::输入非法;return 回;
}
重构_计量结果 重构_特征概念类::取计量定义(std::string_view 对象,std::string_view 口径,const char* 据,
    bool 建,变化组* 共同) const noexcept {
    using 结=重构_结构结论;
    using 阶=重构_结构步骤;
    using namespace 定键内部;
    return 受理<重构_计量结果>([&](重构_计量结果& 回){
        if(!声明值_){回.状态=结::未初始化;return;}
        if(建 && (共同 || !允许建立_)){回.状态=结::范围未开放;return;}
        if(!据 || 对象.empty() || 口径.empty()){回.状态=结::输入非法;return;}
        auto& 库=所属_.库_;
        auto& 值=*声明值_;
        if(!核值史服务(库,值,回))return;
        重构_计量信息 实{};
        实.对象=对象;实.口径=口径;
        const std::array<std::string,2> 文{"计量对象="+实.对象,"计量口径="+实.口径};
        变化组 局部;
        auto& 组=共同 ? *共同 : 局部;
        重构_四本体根 证{};
        重构_概念回执 验;
        if(!所属_.核根(1,2,所属_.键_,证,验,&组)){词条内部::交付概念失败(验,回);return;}
        const auto 根=所属_.键_[6],类=所属_.键_[0],域=声明键_[0];
        const bool 纳秒=std::string_view{据}==时间条款;
        if(!纳秒 && 对象==时间对象 && 口径==纳秒口径){回.状态=结::引用冲突;return;}
        constexpr std::array<std::int64_t,5> 数{static_cast<std::int64_t>(重构_特征材料::UTF8字符串),
            static_cast<std::int64_t>(重构_特征比较::完整材料精确),
            static_cast<std::int64_t>(重构_特征聚合::完整材料精确集合),0,1};
        const std::array 键{键_[1],键_[4],键_[5],键_[6],键_[7]};
        std::array<端点,2> 属性{};
        回.步骤=阶::定位;
        for(std::size_t i=0;i<2;++i){
            重构_材料输入 入{重构_材料类型::UTF8字符串,文[i]};
            auto& 原=实.材料[i];
            if(建){
                auto 存=值.保存或取得特征值(入);
                if(!存.节点){
                    回.底座=std::move(存.底座);回.发表=std::move(存.发表);
                    回.状态=计量材料状态(存.状态);
                    if(存.读回失败原因)回.读回原因=计量材料状态(*存.读回失败原因);
                    return;
                }
                原=*存.节点;
            }else{
                auto 查=值.查询特征值(入);
                if(!查.信息){回.底座=std::move(查.底座);回.状态=计量材料状态(查.状态);return;}
                原=查.信息->节点;
            }
            读取请求 求;
            // 复合期间原有纳秒属性按各自专属角色唯一，不能按材料过滤后另建同角色。
            const std::int64_t 角色=纳秒 ? 7161001+static_cast<std::int64_t>(i) : 7161003;
            读取项 候选{邻接项{根,方向::出向,边类::父子,角色}};
            if(!纳秒)候选.同宿主.push_back({域,字段内容{原}});
            求.项={读取项{宿主字段项{原,值.键_[5]}},读取项{宿主字段项{原,类}},
                读取项{宿主字段项{原,值.键_[4]}},std::move(候选)};
            读取结果 读;
            if(!取保护(库,求,读,组,回) || !核引用(读.逐项[1],原,类,值.键_[1],回))return;
            auto* 材=条文内部::取值(读.逐项[0],原,值.键_[5],回);
            if(!材)return;
            auto* 型=条文内部::取值(读.逐项[2],原,值.键_[4],回);
            if(!型)return;
            if(*材!=直接值{文[i]} || *型!=直接值{static_cast<std::int64_t>(入.类型)}){回.状态=结::损坏;return;}
            if(读.逐项[3].empty()){
                if(!建){回.状态=结::未找到;return;}
                std::get<集合要求>(组.前提.back()).最终唯一=true;
                const 本片位置 位{组.项.size()};
                属性[i]=位;
                组.项.emplace_back(变化项{新节点{端点{根},角色}});
                组.项.emplace_back(变化项{新字段{位,类,端点{键_[0]}}});
                组.项.emplace_back(变化项{新字段{位,域,端点{原}}});
                for(std::size_t j=0;j<数.size();++j)
                    组.项.emplace_back(变化项{新字段{位,键[j],直接值{数[j]}}});
                continue;
            }
            auto* 边=条文内部::取边(读.逐项[3],回);
            if(!边)return;
            const auto 正=*边;
            const auto 本=正.目标;
            属性[i]=实.属性[i]=本;
            求.项={读取项{邻接项{本,方向::入向,边类::父子}},读取项{宿主字段项{本,类}},读取项{宿主字段项{本,域}}};
            for(auto 字:键)求.项.push_back(读取项{宿主字段项{本,字}});
            for(auto j:{2,3,8,10})求.项.push_back(读取项{宿主字段项{本,键_[j]}});
            if(!取保护(库,求,读,组,回) || !核引用(读.逐项[1],本,类,键_[0],回) || !核引用(读.逐项[2],本,域,原,回))return;
            auto* 反=条文内部::取边(读.逐项[0],回);
            if(!反)return;
            if(*反!=正 || 正.源!=根 || 正.角色!=角色){回.状态=结::损坏;return;}
            for(std::size_t j=0;j<数.size();++j){
                auto* 项=条文内部::取值(读.逐项[3+j],本,键[j],回);
                if(!项)return;
                if(*项!=直接值{数[j]}){回.状态=结::损坏;return;}
            }
            for(std::size_t j=3+数.size();j<读.逐项.size();++j)
                if(!读.逐项[j].empty()){回.状态=结::损坏;return;}
        }
        端点 本{};
        if(!所属_.存在引用_.计量类别(属性,声明键_,键_[7],据,纳秒,建,本,组,回))return;
        if(auto* 位=std::get_if<本片位置>(&本)){
            const auto 数量=组.项.size();
            回.步骤=阶::发布;
            if(!核发表(库.发布({std::move(组)}),数量,回))return;
            回.步骤=阶::独读;
            auto 独=取计量点({回.发表->映射.at(位->序位).编码},nullptr);
            if(!独.信息){失败(回,独.状态);return;}
            if(独.信息->概念.编码!=回.发表->映射.at(位->序位).编码 || 独.信息->材料!=实.材料 || 独.信息->对象!=对象 || 独.信息->口径!=口径){
                失败(回,结::前提变化);return;
            }
            回.信息=*独.信息;回.状态=结::新建;
        }else{
            if(!共同 && !同根复核(库,组,回))return;
            实.概念.编码=std::get<稳定码>(本);
            回.信息=实;回.状态=建 ? 结::复用 : 结::已读;
        }
        回.步骤=阶::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
重构_待完善结果 重构_特征概念类::取待完善(稳定码 来源,稳定码 点,const 重构_待完善声明* 入,变化组* 联合) const noexcept {
    using 结=重构_结构结论;
    using 阶=重构_结构步骤;
    using namespace 定键内部;
    return 受理<重构_待完善结果>([&](重构_待完善结果& 回){
        if(!声明值_ || !就绪_){回.状态=结::未初始化;return;}
        if((来源==稳定码{})==(点==稳定码{}) || (入 && (!联合 || !允许建立_ || 来源!=入->来源 ||
            入->身份.编码!=稳定码{} || 入->声明上位.编码==稳定码{} || 入->词条==稳定码{}))){
            回.状态=结::输入非法;return;
        }
        auto& 库=所属_.库_;
        const auto 根=所属_.键_[6],类=所属_.键_[0];
        const auto& k=声明键_;
        变化组 局部;
        auto& 组=联合 ? *联合 : 局部;
        回.步骤=阶::定位;
        读取请求 求;
        读取结果 读;
        auto 引用=[&](const auto& 行,稳定码 本,稳定码 名,稳定码& 出){
            auto* 字=特征结构内部::单字段(行,本,名,回);
            if(!字)return false;
            auto* 引=std::get_if<稳定码>(&字->内容);
            if(!引 || *引==稳定码{}){回.状态=结::损坏;return false;}
            出=*引;return true;
        };
        const bool 按码=点!=稳定码{};
        if(按码){
            求.项={读取项{宿主字段项{点,类}},读取项{宿主字段项{点,k[6]}}};
            if(!取保护(库,求,读,组,回))return;
            if(读.逐项[0].empty()){回.状态=结::未找到;return;}
            auto* 字=特征结构内部::单字段(读.逐项[0],点,类,回);
            if(!字)return;
            if(字->内容!=字段内容{k[4]}){回.状态=结::非本类;return;}
            if(!引用(读.逐项[1],点,k[6],来源))return;
        }
        求.项={读取项{目标引用项{来源,k[6]}}};
        if(!取保护(库,求,读,组,回))return;
        const bool 新=读.逐项[0].empty();
        if(新 && !入){回.状态=按码 ? 结::前提变化 : 结::未找到;return;}
        重构_待完善声明 实{};
        if(新){
            std::get<集合要求>(组.前提.back()).最终唯一=true;
            实=*入;
        }else{
            if(读.逐项[0].size()!=1){回.状态=结::重复;return;}
            auto 本=读.逐项[0][0].对应节点.value_or(稳定码{});
            if(按码 && 点!=本){回.状态=结::前提变化;return;}
            if(!核引用(读.逐项[0],本,k[6],来源,回))return;
            实.身份={本};实.来源=来源;
            求.项={读取项{邻接项{本,方向::入向,边类::父子}},读取项{宿主字段项{本,类}},
                读取项{宿主字段项{本,k[6]}},读取项{宿主字段项{本,k[7]}},读取项{宿主字段项{本,k[8]}},
                读取项{目标引用项{本,k[5]}},读取项{宿主字段项{本,键_[7]}}};
            for(auto i:{1,2,3,4,5,6,8,10})求.项.push_back(读取项{宿主字段项{本,键_[i]}});
            if(!取保护(库,求,读,组,回) || !核引用(读.逐项[1],本,类,k[4],回) ||
                !核引用(读.逐项[2],本,k[6],来源,回) || !引用(读.逐项[3],本,k[7],实.词条) ||
                !引用(读.逐项[4],本,k[8],实.声明上位.编码) || !核引用(读.逐项[5],根,k[5],本,回))return;
            auto* 边=条文内部::取边(读.逐项[0],回);
            if(!边)return;
            auto* 生=条文内部::取值(读.逐项[6],本,键_[7],回);
            if(!生)return;
            if(边->源!=根 || 边->目标!=本 || 边->角色 || *生!=直接值{std::int64_t{1}}){回.状态=结::损坏;return;}
            for(std::size_t i=7;i<读.逐项.size();++i)if(!读.逐项[i].empty()){回.状态=结::损坏;return;}
            if(入 && (入->词条!=实.词条 || 入->声明上位!=实.声明上位)){回.状态=结::引用冲突;return;}
        }
        auto 父=按码取标量(实.声明上位,&组);
        if(!父.信息){词条内部::交付概念失败(父,回);return;}
        if(父.信息->材料!=重构_特征材料::I64标量){回.状态=结::非本类;return;}
        constexpr std::array 标记{"HY-Ego/2340/经确认先天定义来源/v1","HY-Ego/4240/词条类型/v1",
            "HY-Ego/4240/词条语言/v1","HY-Ego/2340/知识来源原文/v1"};
        std::array<稳定码,4> 身{};
        if(!初始化键(库,重构_引导方式::原库重开,标记,身,回))return;
        求.项={读取项{宿主字段项{来源,类}},读取项{宿主字段项{实.词条,类}},
            读取项{邻接项{来源,方向::入向,边类::父子}},读取项{宿主字段项{实.词条,身[2]}},
            读取项{宿主字段项{来源,身[3]}}};
        if(!取保护(库,求,读,组,回) || !核引用(读.逐项[0],来源,类,身[0],回) ||
            !核引用(读.逐项[1],实.词条,类,身[1],回))return;
        auto* 语=条文内部::取边(读.逐项[2],回);
        if(!语)return;
        if(语->角色!=9762 || 语->目标!=来源){回.状态=结::损坏;return;}
        稳定码 文{};
        if(!核引用(读.逐项[3],实.词条,身[2],语->源,回) || !引用(读.逐项[4],来源,身[3],文))return;
        if(新){
            const 本片位置 位{组.项.size()};
            组.项.emplace_back(变化项{新节点{端点{根},0}});
            组.项.emplace_back(变化项{新字段{位,类,端点{k[4]}}});
            组.项.emplace_back(变化项{新字段{位,k[6],端点{来源}}});
            组.项.emplace_back(变化项{新字段{位,k[7],端点{实.词条}}});
            组.项.emplace_back(变化项{新字段{位,k[8],端点{实.声明上位.编码}}});
            组.项.emplace_back(变化项{新字段{位,键_[7],直接值{std::int64_t{1}}}});
            组.项.emplace_back(变化项{新字段{根,k[5],端点{位}}});
            const auto 数=组.项.size();
            回.步骤=阶::发布;
            if(!核发表(库.发布({std::move(组)}),数,回))return;
            实.身份={回.发表->映射.at(位.序位).编码};
            回.步骤=阶::独读;
            auto 独=按码读取待完善(实.身份);
            if(!独.信息 || *独.信息!=实){失败(回,独.信息 ? 结::前提变化 : 独.状态);return;}
            回.状态=结::新建;
        }else{
            if((!联合 || 入) && !同根复核(库,组,回))return;
            回.状态=入 ? 结::复用 : 结::已读;
        }
        回.信息=实;回.步骤=阶::交付;
    });
}
} // namespace 海中鱼巣
namespace 海中鱼巣 {
重构_结构子域结果 重构_特征概念类::取结构子域(重构_概念身份 父,重构_概念身份 子,
    const 重构_三分量区间* 条件,bool 建,变化组* 联合,const 重构_非标量类型信息* 已核父) const noexcept {
    using 结=重构_结构结论;
    using 阶=重构_结构步骤;
    using namespace 定键内部;
    return 受理<重构_结构子域结果>([&](重构_结构子域结果& 回){
        if(!就绪_ || !声明值_){回.状态=结::未初始化;return;}
        const bool 点读=子.编码!=稳定码{};
        if(父.编码==稳定码{} || (点读==(条件!=nullptr)) || (建 && (点读 || 联合)) ||
            (已核父 && (!联合 || 已核父->身份!=父))){回.状态=结::输入非法;return;}
        if(建 && !允许建立_){回.状态=结::范围未开放;return;}
        变化组 局部;
        auto& 组=联合 ? *联合 : 局部;
        auto& 库=所属_.库_;
        const auto 类=所属_.键_[0];
        重构_非标量类型结果 型;
        if(!已核父){
            型=按码取非标量(父,&组);
            if(!型.信息){词条内部::交付概念失败(型,回);return;}
            已核父=&*型.信息;
        }
        auto* 基=std::get_if<重构_三分量域>(&已核父->值域);
        if(!基 || 已核父->材料!=重构_特征材料::I64数组){回.状态=结::非本类;return;}
        const auto 合法=[&](const 重构_三分量区间& 区){
            bool 缩=false;
            for(std::size_t i=0;i<区.size();++i){
                const auto& 大=(*基)[i];
                if(区[i].下界>区[i].上界 || 区[i].下界<大.下界 || 区[i].上界>大.上界)return false;
                缩|=区[i].下界!=大.下界 || 区[i].上界!=大.上界;
            }
            return 缩;
        };
        if(条件 && !合法(*条件)){回.状态=结::输入非法;return;}
        constexpr std::int64_t 首=9300;
        constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
        const std::array<std::int64_t,5> 定{static_cast<std::int64_t>(已核父->材料),
            static_cast<std::int64_t>(已核父->比较),static_cast<std::int64_t>(已核父->聚合),0,
            static_cast<std::int64_t>(重构_概念生命周期::活跃)};
        读取请求 求;
        读取结果 读;
        回.步骤=阶::定位;
        std::vector<稳定码> 候;
        if(点读)候.push_back(子.编码);
        else{
            // 保护明示父的直属域，包括空域。各概念共有同一父，不设全域最终唯一。
            求.项={读取项{邻接项{父.编码,方向::出向,边类::父子,0}}};
            if(!取保护(库,求,读,组,回))return;
            for(const auto& 行:读.逐项[0]){
                auto* 边=行.全项 ? std::get_if<外部关系>(&*行.全项) : nullptr;
                if(!边 || 边->编码!=行.编码 || 边->源!=父.编码 || 边->角色 ||
                    边->目标==稳定码{} || 边->目标==父.编码){回.状态=结::损坏;return;}
                候.push_back(边->目标);
            }
        }
        回.步骤=阶::核验;
        std::optional<重构_非标量类型信息> 中;
        // 首次联读取形态及有序边。有限材料集合有自己的成员，不把集合单点当作三分量区间。
        求.项.clear();
        for(auto 本:候){
            求.项.push_back(读取项{宿主字段项{本,声明键_[0]}});
            for(std::int64_t i=0;i<3;++i)求.项.push_back(读取项{邻接项{本,方向::出向,边类::父子,首+i}});
        }
        读取结果 形;
        if(!候.empty() && !取保护(库,求,形,组,回))return;
        for(std::size_t 序=0;序<候.size();++序){
            const auto 本=候[序];
            auto 偏=序*4;
            if(!形.逐项[偏].empty()){
                for(std::size_t j=1;j<=3;++j)if(!形.逐项[偏+j].empty()){回.状态=结::损坏;return;}
                if(点读){回.状态=结::非本类;return;}
                continue;
            }
            auto 域=*基;
            重构_三分量区间 区{};
            求.项.clear();
            for(std::size_t i=0;i<3;++i){
                auto& 行=形.逐项[偏+1+i];
                if(点读 && i==0 && 行.empty()){
                    求.项={读取项{宿主字段项{本,类}}};
                    if(!取保护(库,求,读,组,回))return;
                    回.状态=读.逐项[0].empty() ? 结::未找到 : 结::非本类;return;
                }
                auto* 边=条文内部::取边(行,回);
                if(!边)return;
                const auto 点=边->目标;
                if(边->源!=本 || 边->角色!=首+static_cast<std::int64_t>(i) || 点==本 || 点==稳定码{}){
                    回.状态=结::损坏;return;
                }
                域[i].节点=点;
                求.项.push_back(读取项{宿主字段项{点,键_[2]}});
                求.项.push_back(读取项{宿主字段项{点,键_[3]}});
            }
            if(!取保护(库,求,读,组,回))return;
            auto 数=[&](std::size_t j,稳定码 点,std::size_t 字,std::int64_t& 值){
                auto* 项=条文内部::取值(读.逐项.at(j),点,键_[字],回);
                if(!项)return false;
                auto* 真=std::get_if<std::int64_t>(项);
                if(!真){回.状态=结::损坏;return false;}
                值=*真;return true;
            };
            for(std::size_t i=0;i<3;++i){
                auto& 分=域[i];
                if(!数(i*2,分.节点,2,分.下界) || !数(i*2+1,分.节点,3,分.上界))return;
                区[i]={分.下界,分.上界};
            }
            if(!合法(区)){回.状态=结::损坏;return;}
            if(条件 && 区!=*条件)continue;
            求.项={读取项{邻接项{本,方向::入向,边类::父子}},读取项{宿主字段项{本,类}}};
            for(auto i:位)求.项.push_back(读取项{宿主字段项{本,键_[i]}});
            for(auto i:{2,3,8,10})求.项.push_back(读取项{宿主字段项{本,键_[i]}});
            for(const auto& 分:域){
                求.项.push_back(读取项{邻接项{分.节点,方向::入向,边类::父子}});
                for(auto 名:{类,键_[13],键_[8]})求.项.push_back(读取项{宿主字段项{分.节点,名}});
            }
            if(!取保护(库,求,读,组,回) || !核引用(读.逐项[1],本,类,键_[0],回))return;
            auto* 上=条文内部::取边(读.逐项[0],回);
            if(!上)return;
            if(上->源!=父.编码 || 上->目标!=本 || 上->角色){回.状态=点读 ? 结::引用冲突 : 结::前提变化;return;}
            auto 实=*已核父;
            实.身份={本};实.直接上位=父;实.值域=域;
            for(std::size_t j=0;j<位.size();++j){
                std::int64_t 值{};
                if(!数(j+2,本,位[j],值))return;
                if(位[j]==6)实.引用实例数=值;
                if(位[j]==6 ? 值<0 : 值!=定[j]){回.状态=结::损坏;return;}
            }
            for(std::size_t j=7;j<11;++j)if(!读.逐项[j].empty()){回.状态=结::损坏;return;}
            for(std::size_t j=0;j<3;++j){
                auto 起=11+4*j;
                const auto& 分=域[j];
                auto* 边=条文内部::取边(读.逐项[起],回);
                if(!边)return;
                if(边->编码!=形.逐项[偏+1+j][0].编码 || 边->源!=本 || 边->目标!=分.节点){
                    回.状态=结::前提变化;return;
                }
                if(!核引用(读.逐项[起+1],分.节点,类,键_[12],回) ||
                    !核引用(读.逐项[起+2],分.节点,键_[13],分.角色,回))return;
                if(分.单位){
                    if(!核引用(读.逐项[起+3],分.节点,键_[8],分.单位->编码,回))return;
                }else if(!读.逐项[起+3].empty()){回.状态=结::损坏;return;}
            }
            if(中){回.状态=结::重复;return;}
            中=实;
        }
        if(中 || !建){
            if(!联合 && !同根复核(库,组,回))return;
            if(!中){回.状态=结::未找到;return;}
            回.信息=std::move(中);回.状态=建 ? 结::复用 : 结::已读;
        }else{
            const 本片位置 主{组.项.size()};
            组.项.emplace_back(变化项{新节点{端点{父.编码},0}});
            组.项.emplace_back(变化项{新字段{主,类,端点{键_[0]}}});
            for(std::size_t j=0;j<位.size();++j)
                组.项.emplace_back(变化项{新字段{主,键_[位[j]],直接值{定[j]}}});
            std::array<本片位置,3> 位置{};
            for(std::size_t j=0;j<3;++j){
                const auto& 分=(*基)[j];
                const 本片位置 点{组.项.size()};
                位置[j]=点;
                组.项.emplace_back(变化项{新节点{端点{主},首+static_cast<std::int64_t>(j)}});
                组.项.emplace_back(变化项{新字段{点,类,端点{键_[12]}}});
                组.项.emplace_back(变化项{新字段{点,键_[13],端点{分.角色}}});
                组.项.emplace_back(变化项{新字段{点,键_[2],直接值{(*条件)[j].下界}}});
                组.项.emplace_back(变化项{新字段{点,键_[3],直接值{(*条件)[j].上界}}});
                if(分.单位)组.项.emplace_back(变化项{新字段{点,键_[8],端点{分.单位->编码}}});
            }
            回.步骤=阶::发布;
            const auto 数量=组.项.size();
            if(!核发表(库.发布({std::move(组)}),数量,回))return;
            回.步骤=阶::独读;
            auto 独=按域读取结构子域(父,*条件);
            if(!独.信息){失败(回,独.状态);return;}
            if(独.信息->身份.编码!=回.发表->映射.at(主.序位).编码){失败(回,结::前提变化);return;}
            const auto& 域=std::get<重构_三分量域>(独.信息->值域);
            for(std::size_t i=0;i<3;++i)if(域[i].节点!=回.发表->映射.at(位置[i].序位).编码){
                失败(回,结::前提变化);return;
            }
            回.信息=std::move(独.信息);回.状态=结::新建;
        }
        回.步骤=阶::交付;
    });
}
} // namespace 海中鱼巣
namespace 海中鱼巣 {
重构_计量结果 重构_特征概念类::取计量点(重构_概念身份 点,变化组* 联合) const noexcept {
    using 结=重构_结构结论;
    using namespace 定键内部;
    return 受理<重构_计量结果>([&](重构_计量结果& 回){
        if(!声明值_ || !就绪_){回.状态=结::未初始化;return;}
        const auto 本=点.编码;
        if(本==稳定码{}){回.状态=结::输入非法;return;}
        auto& 库=所属_.库_;
        const auto& 值=*声明值_;
        if(!核值史服务(库,值,回))return;
        const auto 类=所属_.键_[0];
        变化组 局部;
        auto& 组=联合 ? *联合 : 局部;
        回.步骤=重构_结构步骤::定位;
        重构_四本体根 根{};
        重构_概念回执 验;
        if(!所属_.核根(0,2,所属_.键_,根,验,&组)){词条内部::交付概念失败(验,回);return;}
        读取请求 求;
        求.项={读取项{宿主字段项{本,类}},读取项{邻接项{本,方向::入向,边类::父子}},
            读取项{宿主字段项{本,键_[7]}},读取项{宿主字段项{本,声明键_[2]}},读取项{宿主字段项{本,声明键_[3]}}};
        读取结果 读;
        if(!取保护(库,求,读,组,回))return;
        if(读.逐项[0].empty()){回.状态=结::未找到;return;}
        auto* 种=特征结构内部::单字段(读.逐项[0],本,类,回);
        if(!种)return;
        if(种->内容!=字段内容{声明键_[1]} || 读.逐项[4].empty()){回.状态=结::非本类;return;}
        auto* 上=条文内部::取边(读.逐项[1],回);
        if(!上)return;
        auto* 生=条文内部::取值(读.逐项[2],本,键_[7],回);
        if(!生)return;
        auto* 项=条文内部::取值(读.逐项[4],本,声明键_[3],回);
        if(!项)return;
        auto* 据=std::get_if<std::string>(项);
        const bool 纳秒=据 && *据==时间条款;
        if(!据 || 上->源!=所属_.键_[5] || 上->目标!=本 || 上->角色!=(纳秒 ? 7161001 : 7161002) ||
            *生!=直接值{std::int64_t{1}} || 读.逐项[3].size()!=2){回.状态=结::损坏;return;}
        if(!纳秒 && *据!=温度条款 && *据!=长度条款 && *据!=用名条款){回.状态=结::范围未开放;return;}
        const auto 出处=*据;
        std::array<稳定码,2> 属性{},原值{};
        std::array<std::int64_t,2> 属性角色{};
        constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
        constexpr std::array<std::int64_t,5> 数{static_cast<std::int64_t>(重构_特征材料::UTF8字符串),
            static_cast<std::int64_t>(重构_特征比较::完整材料精确),
            static_cast<std::int64_t>(重构_特征聚合::完整材料精确集合),0,1};
        求.项.clear();
        for(std::size_t i=0;i<2;++i){
            const auto& 命=读.逐项[3][i];
            auto* 字=命.全项 ? std::get_if<字段关系>(&*命.全项) : nullptr;
            auto* 引=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if(!引 || *引==稳定码{} || 字->宿主!=本 || 字->键!=声明键_[2] || 命.编码!=字->编码){回.状态=结::损坏;return;}
            属性[i]=*引;
            求.项.push_back(读取项{邻接项{*引,方向::入向,边类::父子}});
            for(auto 名:{类,声明键_[0]})求.项.push_back(读取项{宿主字段项{*引,名}});
            for(auto j:位)求.项.push_back(读取项{宿主字段项{*引,键_[j]}});
            for(auto j:{2,3,8,10})求.项.push_back(读取项{宿主字段项{*引,键_[j]}});
        }
        if(!取保护(库,求,读,组,回))return;
        求.项.clear();
        for(std::size_t i=0;i<2;++i){
            const auto p=i*12;
            auto* 边=条文内部::取边(读.逐项[p],回);
            if(!边 || !核引用(读.逐项[p+1],属性[i],类,键_[0],回))return;
            auto* 字=特征结构内部::单字段(读.逐项[p+2],属性[i],声明键_[0],回);
            if(!字)return;
            auto* 引=std::get_if<稳定码>(&字->内容);
            属性角色[i]=边->角色;
            if(!引 || *引==稳定码{} || 边->源!=所属_.键_[6] || 边->目标!=属性[i] || (!纳秒 && 边->角色!=7161003)){
                回.状态=结::损坏;return;
            }
            for(std::size_t j=0;j<位.size();++j){
                auto* 直=条文内部::取值(读.逐项[p+3+j],属性[i],键_[位[j]],回);
                if(!直)return;
                if(*直!=直接值{数[j]}){回.状态=结::损坏;return;}
            }
            for(std::size_t j=8;j<12;++j)if(!读.逐项[p+j].empty()){回.状态=结::损坏;return;}
            原值[i]=*引;
            for(auto 名:{类,值.键_[4],值.键_[5]})求.项.push_back(读取项{宿主字段项{*引,名}});
        }
        if(!取保护(库,求,读,组,回))return;
        重构_计量信息 实{};
        实.概念=点;
        constexpr std::array<std::string_view,2> 前{"计量对象=","计量口径="};
        for(std::size_t i=0;i<2;++i){
            if(!核引用(读.逐项[i*3],原值[i],类,值.键_[1],回))return;
            auto* 型=条文内部::取值(读.逐项[i*3+1],原值[i],值.键_[4],回);
            if(!型)return;
            auto* 字=条文内部::取值(读.逐项[i*3+2],原值[i],值.键_[5],回);
            if(!字)return;
            auto* 文=std::get_if<std::string>(字);
            if(*型!=直接值{static_cast<std::int64_t>(重构_材料类型::UTF8字符串)} || !文){回.状态=结::损坏;return;}
            const std::size_t j=文->starts_with(前[0]) ? 0 : 1;
            if(!文->starts_with(前[j]) || 文->size()==前[j].size() || 实.属性[j]!=稳定码{}){回.状态=结::损坏;return;}
            if(纳秒 && 属性角色[i]!=7161001+static_cast<std::int64_t>(j)){回.状态=结::损坏;return;}
            实.属性[j]=属性[i];实.材料[j]=原值[i];
            (j ? 实.口径 : 实.对象)=文->substr(前[j].size());
        }
        if(纳秒){
            if(实.对象!=时间对象 || 实.口径!=纳秒口径){回.状态=结::损坏;return;}
            求.项.clear();
            for(std::size_t i=0;i<3;++i)
                求.项.push_back(读取项{邻接项{所属_.键_[i ? 6 : 5],方向::出向,边类::父子,
                    i==2 ? 7161002 : 7161001}});
            if(!取保护(库,求,读,组,回))return;
            for(std::size_t i=0;i<3;++i){
                auto* 唯一=条文内部::取边(读.逐项[i],回);
                if(!唯一)return;
                if(唯一->目标!=(i ? 实.属性[i-1] : 本)){回.状态=结::前提变化;return;}
            }
        }
        if((出处==温度条款 && (实.对象!="温度" || 实.口径!="摄氏温标，摄氏度整数量值")) ||
            (出处==长度条款 && (实.对象!="长度" || 实.口径!="场景三维坐标和尺寸接口规定的毫米"))){
            回.状态=结::损坏;return;
        }
        if(!联合 && !同根复核(库,组,回))return;
        回.信息=std::move(实);回.状态=结::已读;回.步骤=重构_结构步骤::交付;
    });
}
重构_计量结果 重构_特征概念类::取用名计量(std::string_view 对象,std::string_view 口径) const noexcept {
    return 取计量定义(对象,口径,用名条款,true,nullptr);
}
} // namespace 海中鱼巣
namespace 海中鱼巣 {
重构_颜色成员结果 重构_特征概念类::取颜色成员域(重构_概念身份 点,重构_概念身份 精确点,
    const 重构_颜色准确值* 输入,std::string_view 依据,变化组* 联合) const noexcept {
    using 结=重构_结构结论;
    using 阶=重构_结构步骤;
    using namespace 定键内部;
    return 受理<重构_颜色成员结果>([&](重构_颜色成员结果& 回){
        if(!声明值_ || !就绪_){回.状态=结::未初始化;return;}
        const bool 建=精确点.编码!=稳定码{};
        稳定码 材料{};
        if(建 ? (点.编码!=稳定码{} || !输入 || 依据.empty() || 联合) :
            (点.编码==稳定码{} || 输入 || !依据.empty())){回.状态=结::输入非法;return;}
        if(建 && !允许建立_){回.状态=结::范围未开放;return;}
        变化组 局部;
        auto& 组=联合 ? *联合 : 局部;
        auto& 库=所属_.库_;
        const auto 类=所属_.键_[0],域=声明键_[0],据=声明键_[9];
        const auto& 值=*声明值_;
        if(!核值史服务(库,值,回))return;
        回.步骤=阶::定位;
        auto 型=取非标量(重构_非标量来源::RGB颜色,false,&组);
        if(!型.信息){词条内部::交付概念失败(型,回);return;}
        const auto 父=型.信息->身份;
        auto* 基=std::get_if<重构_三分量域>(&型.信息->值域);
        if(!基){回.状态=结::损坏;return;}
        读取请求 求;
        读取结果 读;
        重构_结构子域结果 精;
        if(建){
            精=取结构子域(父,精确点,nullptr,false,&组,&*型.信息);
            if(!精.信息){static_cast<重构_结构回执&>(回)=std::move(精);return;}
            const auto& 子=std::get<重构_三分量域>(精.信息->值域);
            for(std::size_t i=0;i<子.size();++i)if(子[i].下界!=(*输入)[i] || 子[i].上界!=(*输入)[i]){
                回.状态=结::引用冲突;return;
            }
            auto 存=声明值_->保存或取得特征值({重构_材料类型::I64数组,
                std::vector<std::int64_t>(输入->begin(),输入->end())});
            if(!存.节点){
                回.底座=std::move(存.底座);回.发表=std::move(存.发表);
                回.状态=计量材料状态(存.状态);
                if(存.读回失败原因)回.读回原因=计量材料状态(*存.读回失败原因);
                return;
            }
            材料=*存.节点;
            // 同值可能另有包含它的聚合。只以完整集合确认身份，不能把成员引用整体限为唯一。
            求.项={读取项{目标引用项{材料,域}}};
            if(!取保护(库,求,读,组,回))return;
            std::set<稳定码> 候;
            for(const auto& 行:读.逐项[0]){
                auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
                if(!字 || 字->编码!=行.编码 || 字->键!=域 || 字->内容!=字段内容{材料} ||
                    !候.insert(字->宿主).second){回.状态=结::损坏;return;}
            }
            求.项.clear();
            for(auto 本:候)求.项.push_back(读取项{宿主字段项{本,域}});
            if(!候.empty() && !取保护(库,求,读,组,回))return;
            std::size_t 序{};
            for(auto 本:候){
                const auto& 行=读.逐项[序++];
                if(行.empty()){回.状态=结::前提变化;return;}
                if(行.size()!=1)continue;
                if(!核引用(行,本,域,材料,回))return;
                if(点.编码!=稳定码{}){回.状态=结::重复;return;}
                点.编码=本;
            }
            // 首建只签发直属首成员。已有包含域不得绕过其合法上位另挂根。
            if(!候.empty() && 点.编码==稳定码{}){回.状态=结::引用冲突;return;}
        }
        回.步骤=阶::核验;
        constexpr std::array<std::size_t,5> 位{1,4,5,6,7};
        constexpr std::array<std::int64_t,5> 定{static_cast<std::int64_t>(重构_特征材料::I64数组),
            static_cast<std::int64_t>(重构_特征比较::完整材料精确),
            static_cast<std::int64_t>(重构_特征聚合::完整材料精确集合),0,1};
        const auto 本=点.编码;
        重构_颜色成员域 实{};
        实.身份=点;实.类型=父;
        if(本!=稳定码{}){
            求.项={读取项{宿主字段项{本,类}},读取项{宿主字段项{本,域}},读取项{宿主字段项{本,据}},
                读取项{邻接项{本,方向::入向,边类::父子}}};
            for(auto j:位)求.项.push_back(读取项{宿主字段项{本,键_[j]}});
            for(auto j:{2,3,8,10})求.项.push_back(读取项{宿主字段项{本,键_[j]}});
            求.项.push_back(读取项{邻接项{本,方向::出向,边类::父子}});
            if(!取保护(库,求,读,组,回))return;
            auto& 行=读.逐项;
            if(行[0].empty()){回.状态=结::未找到;return;}
            if(行[1].size()!=1 || 行[2].empty()){回.状态=建 ? 结::引用冲突 : 结::非本类;return;}
            if(!核引用(行[0],本,类,键_[0],回))return;
            auto* 字=特征结构内部::单字段(行[1],本,域,回);
            if(!字)return;
            auto* 引=std::get_if<稳定码>(&字->内容);
            auto* 源=条文内部::取值(行[2],本,据,回);
            if(!源)return;
            auto* 文=std::get_if<std::string>(源);
            auto* 边=条文内部::取边(行[3],回);
            if(!边)return;
            if(!引 || *引==稳定码{} || !文 || 文->empty() || 边->目标!=本 || 边->角色){回.状态=结::损坏;return;}
            if(建 && (*引!=材料 || *文!=依据 || 本==精确点.编码)){回.状态=结::引用冲突;return;}
            材料=*引;实.依据=*文;实.直接上位={边->源};
            for(std::size_t i=0;i<位.size();++i){
                auto* 值项=条文内部::取值(行[i+4],本,键_[位[i]],回);
                if(!值项)return;
                auto* 数=std::get_if<std::int64_t>(值项);
                if(!数 || (位[i]==6 ? *数<0 : *数!=定[i])){回.状态=结::损坏;return;}
                if(位[i]==6)实.引用实例数=*数;
            }
            for(std::size_t i=4+位.size();i<行.size();++i)if(!行[i].empty()){回.状态=结::损坏;return;}
            稳定码 所归{};
            if(!追溯所属(本,所归,组,回))return;
            if(所归!=父.编码){回.状态=结::非本类;return;}
        }
        求.项={读取项{宿主字段项{材料,类}},读取项{宿主字段项{材料,值.键_[4]}},读取项{宿主字段项{材料,值.键_[5]}}};
        if(!取保护(库,求,读,组,回) || !核引用(读.逐项[0],材料,类,值.键_[1],回))return;
        auto* 物=条文内部::取值(读.逐项[1],材料,值.键_[4],回);
        if(!物)return;
        auto* 项=条文内部::取值(读.逐项[2],材料,值.键_[5],回);
        if(!项)return;
        auto* 组值=std::get_if<std::vector<std::int64_t>>(项);
        if(*物!=直接值{static_cast<std::int64_t>(重构_材料类型::I64数组)} || !组值 || 组值->size()!=基->size()){
            回.状态=结::损坏;return;
        }
        for(std::size_t i=0;i<基->size();++i){
            const auto 数=(*组值)[i];
            if(数<(*基)[i].下界 || 数>(*基)[i].上界){回.状态=结::损坏;return;}
            if(建){
                const auto& 段=std::get<重构_三分量域>(精.信息->值域)[i];
                if(段.下界!=数 || 段.上界!=数){回.状态=结::引用冲突;return;}
            }
        }
        if(本!=稳定码{}){
            if(!联合 && !同根复核(库,组,回))return;
            实.成员=材料;回.信息=std::move(实);回.状态=建 ? 结::复用 : 结::已读;
        }else{
            const 本片位置 主{组.项.size()};
            组.项.emplace_back(变化项{新节点{端点{父.编码},0}});
            组.项.emplace_back(变化项{新字段{主,类,端点{键_[0]}}});
            组.项.emplace_back(变化项{新字段{主,域,端点{材料}}});
            组.项.emplace_back(变化项{新字段{主,据,直接值{std::string{依据}}}});
            for(std::size_t i=0;i<位.size();++i)
                组.项.emplace_back(变化项{新字段{主,键_[位[i]],直接值{定[i]}}});
            回.步骤=阶::发布;
            const auto 数量=组.项.size();
            if(!核发表(库.发布({std::move(组)}),数量,回))return;
            回.步骤=阶::独读;
            auto 独=按码读取颜色成员域({回.发表->映射.at(主.序位).编码});
            if(!独.信息){失败(回,独.状态);return;}
            if(独.信息->成员!=材料 || 独.信息->依据!=依据 || 独.信息->类型!=父){失败(回,结::前提变化);return;}
            回.信息=std::move(独.信息);回.状态=结::新建;
        }
        回.步骤=阶::交付;
    });
}
} // namespace 海中鱼巣
