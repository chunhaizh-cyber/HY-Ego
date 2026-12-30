#include "结构.定键.h"
#include "结构.方法登记.h"
#include "结构.任务承接.h"
#include "结构.需求.h"
#include <algorithm>
#include <string_view>

namespace 海中鱼巣::定键内部 {
using namespace 基础数据;
namespace {
判 底座失败(结论 原因) noexcept {
    switch (原因) {
    case 结论::入口非法: case 结论::空编码: return 判::输入非法;
    case 结论::对象未找到: return 判::未找到;
    case 结论::对象类别不符: return 判::非本类;
    case 结论::材料不完整: return 判::材料缺失;
    case 结论::重复或基数冲突: return 判::重复;
    case 结论::引用目标未找到: case 结论::仍被引用: return 判::引用冲突;
    case 结论::必要前提变化: return 判::前提变化;
    case 结论::并发冲突: return 判::并发冲突;
    case 结论::资源失败: return 判::资源失败;
    case 结论::未开放或已停门: return 判::停门;
    case 结论::保存故障: return 判::保存故障;
    case 结论::提交未定: return 判::发布未定;
    default: return 判::内部不一致;
    }
}

const 字段关系* 唯一标记(const std::vector<命中>& 组, const char* 文, 答& 回) {
    if (组.size() != 1) {
        回.状态 = 组.empty() ? 判::材料缺失 : 判::重复;
        return nullptr;
    }
    const auto& 项 = 组.front();
    auto* 字 = 项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
    auto* 直 = 字 ? std::get_if<直接值>(&字->内容) : nullptr;
    auto* 串 = 直 ? std::get_if<std::string>(直) : nullptr;
    if (!串 || *串 != 文 || 字->宿主 == 稳定码{} || 字->宿主 != 字->键 || 字->编码 == 稳定码{}
        || 字->编码 != 项.编码 || 字->宿主 != 项.对应节点 || 字->编码 == 字->宿主) {
        回.状态 = 判::损坏;
        return nullptr;
    }
    return 字;
}
} // namespace

判 映射失败(结论 原因) noexcept { return 底座失败(原因); }

读取项 标记项(const char* 文) {
    return 读取项{自键项{直接值{std::string{文}}}};
}

void 失败(答& 回, 判 原因) noexcept {
    if (回.发表 && (回.发表->发表情况 == 确定性::未定 || 回.发表->结果状态 == 结论::提交未定))
        回.状态 = 判::发布未定;
    else if (回.发表 && 回.发表->发表情况 == 确定性::已发表) {
        回.读回原因 = 原因;
        回.状态 = 判::已发表读回失败;
    } else 回.状态 = 原因;
}

bool 取(新_基础数据集& 库, const 读取请求& 求, 读取结果& 读, 答& 回) {
    读 = 库.读取(求);
    回.底座.emplace(std::move(static_cast<回执&>(读)));
    if (回.底座->结果状态 != 结论::完整已读) {
        失败(回, 底座失败(回.底座->结果状态));
        return false;
    }
    if (读.逐项.size() != 求.项.size()) { 失败(回, 判::内部不一致); return false; }
    return true;
}

bool 取保护(新_基础数据集& 库, const 读取请求& 求, 读取结果& 读, 变化组& 组, 答& 回) {
    if (!取(库, 求, 读, 回)) return false;
    for (std::size_t i = 0; i < 求.项.size(); ++i) {
        std::vector<记录> 原;
        for (const auto& 项 : 读.逐项[i]) {
            if (!项.全项) { 回.状态 = 判::内部不一致; return false; }
            原.push_back(*项.全项);
        }
        组.前提.emplace_back(集合要求{求.项[i], std::move(原), false});
    }
    return true;
}

bool 正确标记(const std::vector<命中>& 组, const char* 文, const 稳定码& 码, 答& 回) {
    auto* 字 = 唯一标记(组, 文, 回);
    if (!字) return false;
    if (字->宿主 != 码) { 回.状态 = 判::前提变化; return false; }
    return true;
}

bool 核引用(const std::vector<命中>& 组, const 稳定码& 宿主, const 稳定码& 键, const 稳定码& 目标, 答& 回) {
    if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return false; }
    auto* 字 = 组.front().全项 ? std::get_if<字段关系>(&*组.front().全项) : nullptr;
    if (!字 || 字->宿主 != 宿主 || 字->键 != 键 || 字->内容 != 字段内容{目标}
        || 字->编码 == 稳定码{} || 字->编码 != 组.front().编码) { 回.状态 = 判::损坏; return false; }
    return true;
}

bool 核发表(发布结果&& 结果, std::size_t 数, 答& 回) {
    auto& 发 = 回.发表.emplace(std::move(结果));
    回.底座.reset();
    回.底座.emplace(static_cast<const 回执&>(发));
    if (发.发表情况 != 确定性::已发表 || 发.结果状态 != 结论::已发表) {
        失败(回, 底座失败(发.结果状态));
        return false;
    }
    if (数 != 发.映射.size()) { 失败(回, 判::内部不一致); return false; }
    for (std::size_t i = 0; i < 数; ++i) {
        const auto& 项 = 发.映射[i];
        if (项.片序 || 项.项序 != i || !项.有变化 || 项.编码 == 稳定码{}) {
            失败(回, 判::内部不一致);
            return false;
        }
        for (std::size_t j = 0; j < i; ++j) if (项.编码 == 发.映射[j].编码) {
            失败(回, 判::内部不一致);
            return false;
        }
    }
    回.步骤 = 步::独读;
    return true;
}

读取项 编号范围(稳定码 键, std::string_view 名, std::vector<同项条件> 限定组) {
    return 读取项{逆查项{键,字段内容{直接值{std::string(名)}},true},std::move(限定组)};
}

稳定码 核编号(const std::vector<命中>& 候选, 稳定码 键, std::string_view 名, 答& 回) {
    if (候选.size()!=1) { 回.状态=候选.empty() ? 判::前提变化 : 判::重复; return {}; }
    const auto& 项=候选.front();
    auto* 字=项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
    auto* 值=字 ? std::get_if<直接值>(&字->内容) : nullptr;
    auto* 串=值 ? std::get_if<std::string>(值) : nullptr;
    if (!串 || *串!=名 || 字->编码!=项.编码 || 字->键!=键 || 字->宿主==稳定码{} || 字->宿主==键) {
        回.状态=判::损坏;
        return {};
    }
    return 字->宿主;
}

bool 初始化键(新_基础数据集& 库, 重构_引导方式 方式, std::span<const char* const> 标,
    std::span<稳定码> 键, 答& 回, std::span<const std::size_t> 类型位, std::span<const std::size_t> 有序位) {
    for (auto i : 有序位) if (i>=标.size()) { 回.状态=判::内部不一致; return false; }
    if (标.empty() || 标.size() != 键.size() || (!类型位.empty() && (类型位.size() != 标.size()
        || std::string_view(标[0]) != 类型标记))
        || (方式 != 重构_引导方式::受控首建 && 方式 != 重构_引导方式::原库重开)) {
        回.状态 = 判::输入非法;
        return false;
    }
    读取请求 求;
    for (auto 文 : 标) 求.项.push_back(标记项(文));
    读取结果 读;
    回.步骤 = 步::定位;
    if (!取(库, 求, 读, 回)) return false;
    变化组 组;
    std::vector<稳定码> 新(标.size());
    std::vector<std::size_t> 位(标.size());
    for (std::size_t i = 0; i < 标.size(); ++i) {
        if (!读.逐项[i].empty()) continue;
        if (方式 != 重构_引导方式::受控首建 || 键[i] != 稳定码{} || std::string_view(标[i]) == 类型标记) {
            回.状态 = 判::材料缺失;
            return false;
        }
        位[i] = 组.项.size() + 1;
        端点 本{本片位置{组.项.size()}};
        组.前提.emplace_back(集合要求{求.项[i], std::vector<记录>{}, true});
        const bool 有序=std::ranges::find(有序位,i)!=有序位.end();
        组.项.push_back(变化项{新节点{std::nullopt,0,有序}});
        组.项.push_back(变化项{新字段{本, 本, 直接值{std::string{标[i]}}}});
    }
    auto 检查 = [&](bool 跳空) {
        for (std::size_t i = 0; i < 标.size(); ++i) {
            if (跳空 && 位[i]) continue;
            auto* 字 = 唯一标记(读.逐项[i], 标[i], 回);
            if (!字) return false;
            if ((键[i] != 稳定码{} && 键[i] != 字->宿主)
                || (新[i] != 稳定码{} && 新[i] != 字->宿主)) { 回.状态 = 判::前提变化; return false; }
            新[i] = 字->宿主;
            for (std::size_t j = 0; j < i; ++j)
                if (新[i] == 新[j]) { 回.状态 = 判::重复; return false; }
        }
        return true;
    };
    if (!检查(true)) return false;
    if (!组.项.empty()) {
        for (std::size_t i = 0; i < 类型位.size(); ++i) {
            if (!位[i] || !类型位[i]) continue;
            const auto 类 = 类型位[i];
            if (类 >= 标.size() || 类 == i) { 回.状态 = 判::内部不一致; return false; }
            const 端点 目标 = 位[类] ? 端点{本片位置{位[类]-1}} : 端点{新[类]};
            组.项.push_back(变化项{新字段{本片位置{位[i]-1}, 新[0], 目标}});
        }
        if (!类型位.empty()) for (std::size_t i = 0; i < 标.size(); ++i) {
            if (!位[i]) 组.前提.emplace_back(集合要求{求.项[i], std::vector<记录>{*读.逐项[i].front().全项}, true});
        }
        回.步骤 = 步::发布;
        auto 数 = 组.项.size();
        if (核发表(库.发布({std::move(组)}), 数, 回)) {
            for (std::size_t i = 0; i < 标.size(); ++i)
                if (位[i]) 新[i] = 回.发表->映射[位[i]-1].编码;
        } else if (回.发表->发表情况 != 确定性::未发表
            || (回.状态 != 判::前提变化 && 回.状态 != 判::并发冲突 && 回.状态 != 判::重复)) return false;
        if (!取(库, 求, 读, 回)) return false;
        if (!检查(false)) { 失败(回, 回.状态); return false; }
    }
    if (!类型位.empty()) {
        读取请求 验;
        for (std::size_t i = 0; i < 标.size(); ++i)
            if (类型位[i]) 验.项.push_back(读取项{宿主字段项{新[i], 新[0]}});
        if (!验.项.empty()) {
            读取结果 验读;
            if (!取(库, 验, 验读, 回)) return false;
            std::size_t 序 = 0;
            for (std::size_t i = 0; i < 标.size(); ++i)
                if (类型位[i] && !核引用(验读.逐项[序++], 新[i], 新[0], 新.at(类型位[i]), 回)) {
                    失败(回, 回.状态);
                    return false;
                }
        }
    }
    for (auto i : 有序位) {
        读取结果 验;
        if (!取(库,读取请求{{编号范围(新[i],标[i])}},验,回)) return false;
        if (std::ranges::none_of(验.逐项[0],[&](const 命中& 项){ return 项.编码==读.逐项[i].front().编码; })) {
            失败(回,判::损坏);
            return false;
        }
    }
    std::copy(新.begin(), 新.end(), 键.begin());
    回.状态 = 判::就绪;
    回.步骤 = 步::交付;
    return true;
}
bool 准备发表(变化组& 组,答& 回){
    // L1 发布的单记录前提用原记录核等，按码读不能作为集合前提。
    for(auto& 条:组.前提){
        auto* 项=std::get_if<集合要求>(&条);
        if(!项 || !std::holds_alternative<按码项>(项->范围.范围))continue;
        auto* 原=std::get_if<std::vector<记录>>(&项->预期);
        if(!原 || 原->size()!=1 || 项->范围.只取身份 || !项->范围.附带键.empty() || 项->最终唯一){回.状态=判::内部不一致;return false;}
        auto 记录值=std::move(原->front());
        条=std::move(记录值);
    }
    return true;
}

bool 同根复核(新_基础数据集& 库, const 变化组& 组, 答& 回) {
    读取请求 求;
    for (const auto& 项 : 组.前提) 求.项.push_back(std::get<集合要求>(项).范围);
    读取结果 读;
    if (!取(库, 求, 读, 回)) return false;
    for (std::size_t i = 0; i < 求.项.size(); ++i) {
        const auto& 原 = std::get<std::vector<记录>>(std::get<集合要求>(组.前提[i]).预期);
        const auto& 今 = 读.逐项.at(i);
        if (原.size() != 今.size()) { 回.状态 = 判::前提变化; return false; }
        for (std::size_t j = 0; j < 原.size(); ++j)
            if (!今[j].全项 || *今[j].全项 != 原[j]) { 回.状态 = 判::前提变化; return false; }
    }
    return true;
}
} // namespace 海中鱼巣::定键内部

#include <set>
#include "结构.特征.h"
#include "结构.不可变材料.h"
namespace 海中鱼巣 {
using namespace 定键内部;
using namespace 基础数据;

重构_结构回执 重构_根读证::复核() noexcept {
    const bool 齐 = 当前_ == 进度::世界已取;
    当前_ = 进度::已结束;
    return 受理<答>([&](答& 回) {
        if (!齐) { 回.状态 = 判::输入非法; return; }
        if (联_.前提.empty() || !联_.项.empty()) { 回.状态 = 判::内部不一致; return; }
        回.步骤 = 步::核验;
        if (!同根复核(库_, 联_, 回)) return;
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

namespace {
using 种 = 重构_登记种;
using 栏 = 重构_登记栏;
using 项型 = 重构_登记节点;
constexpr const char* 类名表[]{
    "HY-Ego/5350/方法节点类型/v1",
    "HY-Ego/治理/方法虚拟存在类型/v1",
    "HY-Ego/治理/存在规格类型/v1",
    "HY-Ego/治理/特征规格类型/v1",
    "HY-Ego/治理/其它规格类型/v1",
    "HY-Ego/治理/必需特征类型/v1",
    "HY-Ego/治理/条件类型/v1",
    "HY-Ego/治理/条件项类型/v1",
    "HY-Ego/治理/结果类型/v1",
    "HY-Ego/治理/结果项类型/v1",
    "HY-Ego/治理/被认知需求类型/v1",
    "HY-Ego/治理/任务类型/v1",
    "HY-Ego/治理/任务虚拟存在类型/v1",
    "HY-Ego/治理/词条规格类型/v1"};
constexpr const char* 栏名表[]{
    "HY-Ego/治理/函数绑定字段/v1",
    "HY-Ego/治理/出处字段/v1",
    "HY-Ego/治理/作用域字段/v1",
    "HY-Ego/治理/动作字段/v1",
    "HY-Ego/治理/参数映射字段/v1",
    "HY-Ego/治理/共同约束字段/v1",
    "HY-Ego/治理/登记结果字段/v1",
    "HY-Ego/治理/信息类型字段/v1",
    "HY-Ego/治理/范围概念字段/v1",
    "HY-Ego/治理/特征类型字段/v1",
    "HY-Ego/治理/条件定义字段/v1",
    "HY-Ego/治理/对象字段/v1",
    "HY-Ego/治理/判定定义字段/v1",
    "HY-Ego/治理/值域字段/v1",
    "HY-Ego/治理/时间约束字段/v1",
    "HY-Ego/治理/联合约束字段/v1",
    "HY-Ego/治理/主体字段/v1",
    "HY-Ego/治理/目标字段/v1",
    "HY-Ego/治理/比较关系字段/v1",
    "HY-Ego/治理/建立需求字段/v1","HY-Ego/5260/任务表达需求字段/v1"};
bool 适用栏(种 类, 栏 名) {
    if (类 == 种::方法) return 名 <= 栏::联合约束;
    if (类 == 种::任务) return 名 == 栏::出处 || 名 == 栏::建立需求 || 名 == 栏::表达需求;
    return 名 == 栏::出处 || 名 == 栏::作用域 || 名 == 栏::信息类型 || 名 == 栏::特征类型 ||
        名 == 栏::范围概念 || 名 == 栏::值域 || 名 == 栏::主体 || 名 == 栏::目标 || 名 == 栏::比较关系;
}
const 字段关系* 单栏(const std::vector<命中>& 行, 答& 回) {
    if (行.size()!=1) { 回.状态 = 行.empty() ? 判::材料缺失 : 判::重复; return nullptr; }
    auto* 字 = 行[0].全项 ? std::get_if<字段关系>(&*行[0].全项) : nullptr;
    if (!字 || 字->编码 != 行[0].编码) { 回.状态 = 判::损坏; return nullptr; }
    return 字;
}
}

bool 重构_登记节点::核栏(std::initializer_list<栏> 必, std::initializer_list<栏> 可) const noexcept {
    for (auto 名 : 必) if (!引用.contains(名)) return false;
    for (auto& [名,值] : 引用)
        if (值==稳定码{} || (std::find(必.begin(),必.end(),名)==必.end()
            && std::find(可.begin(),可.end(),名)==可.end())) return false;
    return true;
}

答 重构_登记定键::初始化(新_基础数据集& 库, 重构_引导方式 方式, 种 根, 栏 定位,
    核法 核, 码 组织, 码 成员) noexcept {
    库_ = nullptr;
    return 受理<答>([&](答& 回) {
        类_.clear();
        栏_.clear();
        std::vector<const char*> 名{类型标记, "HY-Ego/治理/位置或方向/v1"};
        auto 末 = 根 == 种::方法 ? 种::结果项 : 根 == 种::任务 ? 种::任务虚拟存在 : 根;
        for (auto i = static_cast<size_t>(根); i<=static_cast<size_t>(末); ++i) {
            名.push_back(类名表[i]);
            类_.emplace(static_cast<种>(i),码{});
        }
        if (根==种::方法) {
            名.push_back(类名表[static_cast<size_t>(种::词条规格)]);
            类_.emplace(种::词条规格,码{});
        }
        for (size_t i=0; i<std::size(栏名表); ++i) if (适用栏(根,static_cast<栏>(i))) {
            名.push_back(根==种::被认知需求 && static_cast<栏>(i)==栏::出处 ? "HY-Ego/3100/需求来源项/v1" : 栏名表[i]);
            栏_.emplace(static_cast<栏>(i),码{});
        }
        std::vector<码> 键(名.size());
        if (!初始化键(库,方式,名,键,回)) return;
        类型_=键[0]; 数值_=键[1];
        size_t 位=2;
        for (auto& 对 : 类_) 对.second=键.at(位++);
        for (auto& 对 : 栏_) 对.second=键.at(位++);
        根类_=根; 定位_=定位; 核_=核; 组织_=组织; 成员_=成员; 库_=&库;
    });
}

重构_登记定位结果 重构_登记定键::定位(码 点,码 据,const char* 绑定键,变化组* 共同) const noexcept {
    return 受理<重构_登记定位结果>([&](重构_登记定位结果& 回){
        if(!库_){回.状态=判::未初始化;return;}
        if((点!=码{})+(据!=码{})+(绑定键!=nullptr)!=1 || (绑定键 && 根类_!=种::方法)){
            回.状态=判::输入非法;return;
        }
        变化组 临时;
        auto& 保护=共同 ? *共同 : 临时;
        auto 栏键=栏_.at(定位_);
        bool 表达=false;
        回.步骤=步::定位;
        if(绑定键){
            读取请求 求;
            求.项.push_back(标记项(绑定键));
            读取结果 读;
            if(!取保护(*库_,求,读,保护,回))return;
            if(读.逐项[0].empty()){回.状态=判::未找到;return;}
            auto* 字=唯一标记(读.逐项[0],绑定键,回);
            if(!字)return;
            据=字->宿主;
        }
        auto 类别相符=[&](const std::vector<命中>& 组,码 主,码 所需,判 异类){
            if(组.empty()){回.状态=异类;return false;}
            auto* 字=单栏(组,回);
            if(!字)return false;
            // 公共类型字段节点本身有直接自键。其他宿主的类型必须为正式引用。
            if(主==类型_){
                if(正确标记(组,类型标记,类型_,回))回.状态=异类;
                return false;
            }
            auto* 引=std::get_if<码>(&字->内容);
            if(!引 || *引==码{}){回.状态=判::损坏;return false;}
            if(!核引用(组,主,类型_,*引,回))return false;
            if(*引!=所需){回.状态=异类;return false;}
            return true;
        };
        auto 核依据=[&](){
            读取请求 求;
            求.项.push_back(读取项{按码项{种类::节点,据}});
            const auto D=表达 ? 重构_表达需求类型键 : "HY-Ego/3100/需求类型/v1";
            if(根类_==种::任务){
                求.项.push_back(读取项{宿主字段项{据,类型_}});
                求.项.push_back(标记项(D));
                求.项.push_back(读取项{邻接项{据,方向::入向,边类::父子}});
            }
            读取结果 读;
            if(!取保护(*库_,求,读,保护,回))return false;
            if(读.逐项[0].size()!=1){回.状态=判::材料缺失;return false;}
            if(根类_!=种::任务)return true;
            auto* 标=唯一标记(读.逐项[2],D,回);
            if(!标 || !类别相符(读.逐项[1],据,标->宿主,判::非本类))return false;
            // 定位只核正式 D 类型和单父基数。完整父链、列表与业务域由需求所有者联读。
            if(读.逐项[3].size()>1){回.状态=判::损坏;return false;}
            return true;
        };
        const bool 按点=点!=码{};
        const bool 有虚=根类_!=种::被认知需求;
        auto 核逆=[&](){
            读取请求 求;
            求.项.push_back(读取项{目标引用项{据,栏键}});
            读取结果 读;
            if(!取保护(*库_,求,读,保护,回))return false;
            if(读.逐项[0].empty()){
                回.状态=按点 ? 判::前提变化 : 判::未找到;
                if(!按点)同根复核(*库_,保护,回);
                return false;
            }
            auto* 字=单栏(读.逐项[0],回);
            if(!字)return false;
            if(!按点)点=字->宿主;
            if(点==码{} || 点==据){回.状态=判::损坏;return false;}
            return 核引用(读.逐项[0],点,栏键,据,回);
        };
        if(!按点 && (!核依据() || !核逆()))return;
        回.步骤=步::核验;
        读取请求 求;
        求.项={读取项{按码项{种类::节点,点}},读取项{宿主字段项{点,类型_}},
            读取项{宿主字段项{点,栏键}},读取项{邻接项{点,方向::入向,边类::父子}}};
        if(有虚)求.项.push_back(读取项{邻接项{点,方向::出向,边类::父子,-1}});
        if(根类_==种::任务)求.项.push_back(读取项{宿主字段项{点,栏_.at(栏::表达需求)}});
        if(组织_!=码{})求.项.push_back(读取项{目标引用项{点,成员_}});
        读取结果 读;
        if(!取保护(*库_,求,读,保护,回))return;
        const auto& 行=读.逐项;
        if(行[0].empty()){回.状态=按点 ? 判::未找到 : 判::前提变化;return;}
        if(!类别相符(行[1],点,类_.at(根类_),按点 ? 判::非本类 : 判::损坏))return;
        if(!行[3].empty()){回.状态=判::损坏;return;}
        if(根类_==种::任务){
            if(行[2].empty()==行[5].empty()){回.状态=判::损坏;return;}
            表达=!行[5].empty();
            if(表达){
                if(!按点){回.状态=判::引用冲突;return;}
                栏键=栏_.at(栏::表达需求);
            }
        }
        if(按点){
            auto* 字=单栏(行[表达 ? 5 : 2],回);
            if(!字)return;
            auto* 引=std::get_if<码>(&字->内容);
            if(!引 || *引==码{} || *引==点){回.状态=判::损坏;return;}
            据=*引;
            if(!核依据() || !核逆())return;
        }
        if(!核引用(行[表达 ? 5 : 2],点,栏键,据,回))return;
        if(组织_!=码{} && !核引用(行.back(),组织_,成员_,点,回))return;
        重构_登记定位 实{根类_,点,据,{},表达};
        if(有虚){
            auto* 下=条文内部::取边(行[4],回);
            if(!下)return;
            auto 虚=下->目标;
            if(下->源!=点 || 下->角色!=-1 || 虚==码{} || 虚==点 || 虚==据){回.状态=判::损坏;return;}
            读取请求 反;
            反.项={读取项{邻接项{虚,方向::入向,边类::父子}},读取项{宿主字段项{虚,类型_}}};
            读取结果 查;
            if(!取保护(*库_,反,查,保护,回))return;
            auto* 上=条文内部::取边(查.逐项[0],回);
            if(!上)return;
            if(*下!=*上){回.状态=判::前提变化;return;}
            const auto 种别=根类_==种::方法 ? 种::方法虚拟存在 : 种::任务虚拟存在;
            if(!核引用(查.逐项[1],虚,类型_,类_.at(种别),回))return;
            实.虚拟存在=虚;
        }
        if(!共同 && !同根复核(*库_,保护,回))return;
        回.信息=实;
        回.状态=判::已读;
        回.步骤=步::交付;
    });
}

重构_登记结果 重构_登记定键::办(码 点, const 项型* 新, const 重构_登记所有者* 主,变化组* 联读) const noexcept {
    return 受理<重构_登记结果>([&](重构_登记结果& 回) {
        if (!库_) { 回.状态=判::未初始化; return; }
        if (联读 && (新 || !联读->项.empty() || (根类_!=种::任务 &&
            !(根类_==种::被认知需求 && dynamic_cast<const 重构_需求类::待完善参与*>(主))))) { 回.状态=判::输入非法; return; }
        if (!新 && 点==码{}) { 回.状态=判::输入非法; return; }
        变化组 组;
        读取请求 求;
        读取结果 读;
        auto 定位栏=根类_==种::任务 && 新 && 新->引用.contains(栏::表达需求) ? 栏::表达需求 : 定位_;
        auto 键=栏_.at(定位栏);
        auto 逆查=[&](码 标) {
            求.项={读取项{目标引用项{标,键}}};
            return 取保护(*库_,求,读,组,回);
        };
        回.步骤=步::定位;
        if (新) {
            if (新->类别!=根类_ || 新->身份!=码{}) { 回.状态=判::输入非法; return; }
            回.状态=核_(*新);
            if (回.状态!=判::就绪) return;
            if (!主) { 回.状态=判::材料缺失; return; }
            auto 标=新->引用.at(定位栏);
            if (标==码{}) { 回.状态=判::材料缺失; return; }
            if (!逆查(标)) return;
            if (读.逐项[0].empty()) std::get<集合要求>(组.前提.back()).最终唯一=true;
            else {
                auto* 字=单栏(读.逐项[0],回);
                if (!字) return;
                点=字->宿主;
                if (点==码{}) { 回.状态=判::损坏; return; }
            }
        }
        const bool 建=点==码{};
        项型 实;
        if (建) 实=*新;
        std::set<码> 见, 外引, 持有;
        constexpr auto 持有位=特征结构内部::持有角色;
        const bool 认知=根类_==种::被认知需求 && dynamic_cast<const 重构_需求类::待完善参与*>(主);
        std::vector<本片位置> 槽;
        std::vector<项型*> 行;
        回.步骤=步::核验;
        auto 遍历=[&](auto&& 自, 项型& 项, 码 本, 码 父, std::int64_t 序,
            const 项型* 应, std::optional<端点> 上, int 深)->bool {
            if (深>4) { 回.状态=判::损坏; return false; }
            行.push_back(&项);
            if (建) {
                if (项.身份!=码{}) { 回.状态=判::输入非法; return false; }
                const 本片位置 位{组.项.size()};
                槽.push_back(位);
                组.项.push_back(变化项{新节点{上,-序}});
                组.项.push_back(变化项{新字段{位,类型_,端点{类_.at(项.类别)}}});
                if (项.数值) 组.项.push_back(变化项{新字段{位,数值_,直接值{*项.数值}}});
                for (auto& [名,值] : 项.引用) 组.项.push_back(变化项{新字段{位,栏_.at(名),端点{值}}});
                if (!深 && 组织_!=码{}) 组.项.push_back(变化项{新字段{组织_,成员_,端点{位}}});
                std::int64_t i=0;
                for (auto& 子 : 项.子项) if (!自(自,子,码{},码{},++i,nullptr,端点{位},深+1)) return false;
            } else {
                if (!见.insert(本).second) { 回.状态=判::重复; return false; }
                求.项={读取项{宿主字段项{本,类型_}},读取项{邻接项{本,方向::入向,边类::父子}},
                    读取项{邻接项{本,方向::出向,边类::父子}},读取项{宿主字段项{本,数值_}}};
                for (auto& 对 : 栏_) 求.项.push_back(读取项{宿主字段项{本,对.second}});
                if (!深 && 组织_!=码{}) 求.项.push_back(读取项{目标引用项{本,成员_}});
                if (!取保护(*库_,求,读,组,回)) return false;
                auto& 组读=读.逐项;
                if (组读[0].empty() && !深) { 回.状态=判::未找到; return false; }
                auto* 字=单栏(组读[0],回);
                if (!字) return false;
                auto 类=std::find_if(类_.begin(),类_.end(),[&](auto& 对){return 字->内容==字段内容{对.second};});
                if (类==类_.end() || (!深 && 类->first!=根类_)) { 回.状态=判::非本类; return false; }
                项={类->first,本};
                if (!深) {
                    if (!组读[1].empty()) { 回.状态=判::损坏; return false; }
                    if (组织_!=码{} && !核引用(组读.back(),组织_,成员_,本,回)) return false;
                } else {
                    auto* 边=组读[1].size()==1 ? std::get_if<外部关系>(&*组读[1][0].全项) : nullptr;
                    if (!边 || 边->源!=父 || 边->角色!=-序 || 边->目标!=本) { 回.状态=判::损坏; return false; }
                }
                if (!组读[3].empty()) {
                    字=单栏(组读[3],回);
                    if (!字) return false;
                    auto* 原=std::get_if<直接值>(&字->内容);
                    auto* 值=原 ? std::get_if<std::int64_t>(原) : nullptr;
                    if (!值) { 回.状态=判::损坏; return false; }
                    项.数值=*值;
                }
                size_t j=4;
                for (auto& 对 : 栏_) {
                    auto& 格=组读[j++];
                    if (格.empty()) continue;
                    字=单栏(格,回);
                    if (!字) return false;
                    auto* 值=std::get_if<码>(&字->内容);
                    if (!值) { 回.状态=判::损坏; return false; }
                    项.引用.emplace(对.first,*值);
                }
                // 负角色给直属有序定义，虚拟存在另持正式F。
                std::vector<码> 子码(组读[2].size());
                size_t 数=0;
                for (auto& 命 : 组读[2]) {
                    auto* 边=std::get_if<外部关系>(&*命.全项);
                    if (!边 || 边->源!=本 || 边->目标==码{}) { 回.状态=判::损坏; return false; }
                    if (边->角色==持有位 && (项.类别==种::方法虚拟存在 || 项.类别==种::任务虚拟存在 || (认知 && 项.类别==种::被认知需求))) {
                        if (!持有.insert(边->目标).second) { 回.状态=判::重复; return false; }
                        continue;
                    }
                    if (边->角色>=0 || 边->角色 < -static_cast<std::int64_t>(子码.size())
                        || 子码[-边->角色-1]!=码{}) { 回.状态=判::损坏; return false; }
                    子码[-边->角色-1]=边->目标;
                    ++数;
                }
                for (size_t i=0;i<数;++i) if (子码[i]==码{}) { 回.状态=判::损坏; return false; }
                子码.resize(数);
                if (应 && (应->身份!=码{} || 应->类别!=项.类别 || 应->数值!=项.数值 ||
                    应->引用!=项.引用 || 应->子项.size()!=子码.size())) { 回.状态=判::引用冲突; return false; }
                项.子项.resize(子码.size());
                for (size_t i=0;i<子码.size();++i)
                    if (!自(自,项.子项[i],子码[i],本,i+1,应 ? &应->子项[i] : nullptr,{},深+1)) return false;
            }
            for (auto& 对 : 项.引用) {
                if (对.second==码{}) { 回.状态=判::材料缺失; return false; }
                外引.insert(对.second);
            }
            return true;
        };
        if (!遍历(遍历,实,点,码{},0,新,{},0)) return;
        if (!建) {
            回.状态=核_(实);
            if (回.状态!=判::就绪) return;
            if(!新 && 根类_==种::任务 && 实.引用.contains(栏::表达需求)){
                定位栏=栏::表达需求;键=栏_.at(定位栏);
            }
            if (!新 && !逆查(实.引用.at(定位栏))) return;
            if (!新 && !核引用(读.逐项[0],点,键,实.引用.at(定位栏),回)) return;
        }

        if (!主) { 回.状态=判::材料缺失; return; }
        求.项.clear();
        for (auto 引 : 外引) {
            if (见.contains(引)) { 回.状态=判::引用冲突; return; }
            求.项.push_back(读取项{按码项{种类::节点,引}});
        }
        // 按码点读不能装成集合前提。发表保护由下方各所有者的原字段或边承担。
        if (!取(*库_,求,读,回)) return;
        for (auto& 集 : 读.逐项) if (集.size()!=1) { 回.状态=判::材料缺失; return; }
        变化组 附;
        std::optional<端点> 特征;
        // 仅具名内部所有者能参加原组，复用各结构类的原位次及计数修改。
        if(根类_==种::被认知需求 && !认知){回.状态=判::范围未开放;return;}
        const bool 具名=认知 || (根类_==种::方法 && dynamic_cast<const 重构_方法登记*>(主)) ||
            (根类_==种::任务 && dynamic_cast<const 重构_任务承接*>(主));
        if(建 && 根类_==种::任务 && !具名){回.状态=判::范围未开放;return;}
        const bool 原组=建 && 具名;
        const auto 起位=组.项.size();
        if(原组)附.项.swap(组.项);
        回.状态=主->核交(*库_,实,槽,起位,附,特征);
        if (回.状态!=判::就绪) {
            if (回.状态==判::已读 || 回.状态==判::新建 || 回.状态==判::复用) 回.状态=判::内部不一致;
            return;
        }
        if (建==附.项.empty()) { 回.状态=建 ? 判::材料缺失 : 判::引用冲突; return; }
        std::set<码> 待证=外引;
        if (根类_!=种::被认知需求) {
            if (!特征) { 回.状态=判::材料缺失; return; }
            if (建) {
                auto* 位=std::get_if<本片位置>(&*特征);
                if (!位 || 位->序位<起位 || 位->序位-组.项.size()>=附.项.size()) {
                    回.状态=判::引用冲突; return;
                }
                auto* 节=std::get_if<新节点>(&附.项[位->序位-组.项.size()].操作);
                auto* 父=节 && 节->父 ? std::get_if<本片位置>(&*节->父) : nullptr;
                if (!父 || 父->序位!=槽.at(1).序位 || 节->角色!=持有位) { 回.状态=判::引用冲突; return; }
            } else {
                auto* 编=std::get_if<码>(&*特征);
                if (!编 || !持有.contains(*编)) { 回.状态=判::引用冲突; return; }
                待证.insert(*编);
            }
        } else if (特征) { 回.状态=判::输入非法; return; }
        for (auto& 前 : 附.前提) {
            auto* 要=std::get_if<集合要求>(&前);
            auto* 原=要 ? std::get_if<std::vector<记录>>(&要->预期) : nullptr;
            if (!原) { 回.状态=判::输入非法; return; }
            if (std::holds_alternative<按码项>(要->范围.范围)) {
                if (!具名 ||
                    原->size()!=1 || 要->最终唯一 || 要->范围.只取身份 || !要->范围.附带键.empty()) {
                    回.状态=判::输入非法; return;
                }
                // 点读仅保护原记录，不抵消外引的字段或关系证明。
                组.前提.push_back(std::move(前));
                continue;
            }
            for (auto& 记 : *原) {
                if (auto* 字=std::get_if<字段关系>(&记)) 待证.erase(字->宿主);
                if (auto* 边=std::get_if<外部关系>(&记)) { 待证.erase(边->源); 待证.erase(边->目标); }
            }
            组.前提.push_back(std::move(前));
        }
        if (!待证.empty()) { 回.状态=判::材料缺失; return; }
        std::optional<码> 特征码;
        if (!建) {
            if (特征) 特征码=std::get<码>(*特征);
            if(联读){
                for(auto& 前:组.前提)联读->前提.push_back(std::move(前));
            }else if (!同根复核(*库_,组,回)) return;
            回.状态=新 ? 判::复用 : 判::已读;
        } else {
            bool 挂接=false;
            for (auto& 变 : 附.项) {
                auto 指根=[&](const 端点& 端) {
                    auto* 位=std::get_if<本片位置>(&端);
                    return 位 && 位->序位==槽.front().序位;
                };
                if (auto* 字=std::get_if<新字段>(&变.操作)) {
                    auto* 引=std::get_if<端点>(&字->内容);
                    挂接 |= 指根(字->宿主) || (引 && 指根(*引));
                } else if (auto* 边=std::get_if<新边>(&变.操作)) {
                    挂接 |= 指根(边->源) || 指根(边->目标);
                } else if (!std::holds_alternative<新节点>(变.操作) && !(原组 && std::holds_alternative<改字段>(变.操作))) {
                    回.状态=判::范围未开放; return;
                }
                组.项.push_back(std::move(变));
            }
            if (根类_==种::被认知需求 && !挂接) { 回.状态=判::材料缺失; return; }
            auto 数=组.项.size();
            回.步骤=步::发布;
            if (原组 && !准备发表(组,回)) return;
            if (!核发表(库_->发布({std::move(组)}),数,回)) return;
            for (size_t i=0;i<行.size();++i) 行[i]->身份=回.发表->映射.at(槽.at(i).序位).编码;
            auto 验=办(实.身份,nullptr,主);
            回.底座=std::move(验.底座);
            if (验.状态!=判::已读 || !验.信息) { 失败(回,验.状态); return; }
            if (特征) 特征码=回.发表->映射.at(std::get<本片位置>(*特征).序位).编码;
            if (*验.信息!=实 || 特征码!=验.启用或状态特征) { 失败(回,判::前提变化); return; }
            回.状态=判::新建;
        }
        回.信息=std::move(实);
        回.启用或状态特征=特征码;
        回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣
