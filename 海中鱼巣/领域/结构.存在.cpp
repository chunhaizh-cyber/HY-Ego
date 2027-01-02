#include "结构.颜色参与.h"
#include "结构.存在.h"
#include "结构.词条.h"
#include <algorithm>
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*, 2> 标记{类型标记, "HY-Ego/1140/存在节点类型/v1"};
}

bool 重构_存在类::可用() const noexcept {
    return 就绪_ && 概念_.就绪_ && 概念_.同类型字段(键_[0]) && &库_ == &概念_.库_;
}

答 重构_存在类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = 组成就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (&库_ != &概念_.库_) { 回.状态 = 判::输入非法; return; }
        if (!概念_.就绪_) { 回.状态 = 判::未初始化; return; }
        constexpr std::array 对应{"HY-Ego/6120/本窗当前认知对应/v1","HY-Ego/6120/本窗采用身份主张/v1"};
        if (!初始化键(库_, 方式, 标记, 键_, 回) || !初始化键(库_,方式,对应,对应键_,回)) return;
        if (!概念_.同类型字段(键_[0])) { 失败(回, 判::前提变化); return; }
        就绪_ = true;
    });
}

void 重构_存在类::参加专属投影(稳定码 专属, 本片位置 特征, 变化组& 组) const {
    组.项.emplace_back(变化项{新字段{端点{专属}, 组成键_[1], 端点{特征}}});
}

bool 重构_存在类::同组建立(变化组& 组, 本片位置 本, 答& 回) const {
    if (!可用()) { 回.状态 = 判::未初始化; return false; }
    读取请求 求;
    for (auto 文 : 标记) 求.项.push_back(标记项(文));
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    for (std::size_t i = 0; i < 键_.size(); ++i)
        if (!正确标记(读.逐项[i], 标记[i], 键_[i], 回)) return false;
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
    return 概念_.签发(组, 本, 回);
}

bool 重构_存在类::准备空存在(变化组& 组, 本片位置& 本, 答& 回) const {
    本 = 本片位置{组.项.size()};
    组.项.push_back(变化项{新节点{}});
    return 同组建立(组, 本, 回);
}

bool 重构_存在类::核成员身份组(std::span<const 重构_存在身份> 身份,
    std::vector<稳定码>& 类, 变化组& 组, 答& 回) const {
    if (!可用()) { 回.状态 = 判::未初始化; return false; }
    读取请求 求;
    std::vector<std::size_t> 位;
    位.reserve(身份.size());
    for (auto 本 : 身份) {
        if (本.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return false; }
        位.push_back(求.项.size());
        取证(求, 本.编码, true);
    }
    读取结果 读;
    if (!求.项.empty() && !取保护(库_, 求, 读, 组, 回)) return false;
    类.resize(身份.size());
    for (std::size_t i = 0; i < 身份.size(); ++i)
        if (!核子身份(读, 位[i], 身份[i].编码, 类[i], 回)) return false;
    return true;
}

void 重构_存在类::取证(读取请求& 求, const 稳定码& 点, bool 已取根) const {
    求.项.push_back(读取项{宿主字段项{点, 键_[0]}});
    求.项.push_back(读取项{邻接项{点, 方向::出向, 边类::父子, 特征结构内部::持有角色}});
    if (已取根) 概念_.取同根引用(求, 点);
    else 概念_.取证(求, 点);
}

bool 重构_存在类::核世界身份(const 读取结果& 读,std::size_t 起,稳定码 点,重构_世界存在身份& 出,答& 回) const {
    const auto& 持=读.逐项.at(起+1);
    if(持.empty()){
        重构_零特征身份 实{};
        if(!核验(读,起,点,实,回))return false;
        出={实.存在,实.存在根,实.存在根};return true;
    }
    if(!核引用(读.逐项.at(起),点,键_[0],键_[1],回) || !概念_.核验(读,起+2,{},回))return false;
    std::set<稳定码> 实例;
    for(const auto& 项:持){
        auto* 边=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
        if(!边 || 边->编码!=项.编码 || 边->源!=点 || 边->目标==稳定码{} || 边->目标==点 ||
           边->类型!=边类::父子 || 边->角色!=特征结构内部::持有角色 || !实例.insert(边->目标).second){
            回.状态=判::损坏;return false;
        }
    }
    稳定码 专{};
    if(!概念_.取专属引用(读.逐项.at(起+7),点,专,回))return false;
    出={{点},概念_.根_,专};return true;
}

bool 重构_存在类::核验(const 读取结果& 读, std::size_t 起, const 稳定码& 点,
    重构_零特征身份& 结果, 答& 回, bool 已核根) const {
    if (!核引用(读.逐项.at(起), 点, 键_[0], 键_[1], 回)) return false;
    if (!读.逐项.at(起+1).empty()) { 回.状态 = 判::范围未开放; return false; }
    if (!(已核根 ? 概念_.核同根引用(读, 起+2, 点, 回) : 概念_.核验(读, 起+2, 点, 回))) return false;
    结果 = {{点}, 概念_.根_};
    return true;
}

重构_零特征结果 重构_存在类::核零特征身份(const 重构_存在身份& 身份) const noexcept {
    return 受理<重构_零特征结果>([&](重构_零特征结果& 回) {
        if (!可用()) { 回.状态 = 判::未初始化; return; }
        if (身份.编码 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        回.步骤 = 步::核验;
        读取请求 求;
        取证(求, 身份.编码);
        读取结果 读;
        重构_零特征身份 实{};
        if (!取(库_, 求, 读, 回) || !核验(读, 0, 身份.编码, 实, 回)) return;
        回.信息 = 实;
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_存在类::核存在引用组(std::span<const 稳定码> 点组, 变化组& 组, 答& 回) const {
    if (点组.empty()) return true;
    读取请求 求;
    for (auto 点 : 点组) {
        if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return false; }
        求.项.push_back(读取项{宿主字段项{点,键_[0]}});
    }
    读取结果 读;
    if (!取保护(库_,求,读,组,回)) return false;
    for (std::size_t i=0; i<点组.size(); ++i)
        if (!核引用(读.逐项[i],点组[i],键_[0],键_[1],回)) return false;
    return true;
}

重构_直接特征结果 重构_存在类::读取直接特征身份(重构_存在身份 身份) const noexcept {
    return 直接范围(身份,nullptr);
}
重构_直接特征结果 重构_存在类::直接范围(重构_存在身份 身份,变化组* 保护) const noexcept {
    return 受理<重构_直接特征结果>([&](重构_直接特征结果& 回) {
        if (!可用()) { 回.状态 = 判::未初始化; return; }
        const auto& 点 = 身份.编码;
        if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项 = {读取项{按码项{种类::节点, 点}}, 读取项{宿主字段项{点, 键_[0]}},
            读取项{邻接项{点, 方向::出向, 边类::父子, 特征结构内部::持有角色}}};
        读取结果 读;
        if (保护) {
            if (!取保护(库_,求,读,*保护,回)) return;
        } else if (!取(库_, 求, 读, 回)) return;
        回.步骤 = 步::核验;
        if (!定键内部::核类型(读, 点, 键_[0], 键_[1], 回)) return;
        std::set<稳定码> 码组;
        for (const auto& 项 : 读.逐项[2]) {
            auto* 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
            if (!边 || 边->类型 != 边类::父子 || 边->角色 != 特征结构内部::持有角色
                || 边->源 != 点 || 边->目标 == 点 || 边->目标 == 稳定码{}
                || 边->编码 != 项.编码 || 边->编码 == 稳定码{}) { 回.状态 = 判::损坏; return; }
            if (!码组.insert(边->目标).second) { 回.状态 = 判::重复; return; }
        }
        std::vector<重构_特征身份> 组;
        for (const auto& 码 : 码组) 组.push_back({码});
        回.身份组.emplace(std::move(组));
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_存在类::核子身份(const 读取结果& 读, std::size_t 起, 稳定码 点, 稳定码& 类, 答& 回) const {
    if (读.逐项.at(起+1).empty()) {
        重构_零特征身份 实{};
        if (!核验(读, 起, 点, 实, 回, true)) return false;
        类 = 实.存在根;
        return true;
    }
    if (!核引用(读.逐项.at(起), 点, 键_[0], 键_[1], 回)) return false;
    return 概念_.取专属引用(读.逐项.at(起+2),点,类,回);
}


namespace {
constexpr std::array<const char*,4> 组成名{"HY-Ego/7100/专属存在概念类型/v1",
    "HY-Ego/7100/自身特征投影/v1", "HY-Ego/7140/概念生命周期/v1", "HY-Ego/7150/所属整体单点成员/v1"};
constexpr std::int64_t 子存在 = 2;
}

答 重构_存在类::初始化组成(重构_引导方式 方式) noexcept {
    组成就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (!可用()) { 回.状态 = 判::未初始化; return; }
        constexpr std::array<const char*,1> 域名{"HY-Ego/7160/完整材料有限域成员/v1"};
        组成就绪_ = 初始化键(库_, 方式, 组成名, 组成键_, 回) && 初始化键(库_, 方式, 域名, 域键_, 回);
    });
}

bool 重构_存在类::取直接组成边(稳定码 父,std::vector<std::pair<稳定码,稳定码>>& 出,变化组& 组,答& 回) const {
    if(!可用() || !组成就绪_){回.状态=判::未初始化;return false;}
    if(父==稳定码{} || !出.empty()){回.状态=判::输入非法;return false;}
    读取结果 读;
    if(!取保护(库_,读取请求{{读取项{邻接项{父,方向::出向,边类::父子,子存在}}}},读,组,回))return false;
    std::set<稳定码> 见;
    for(const auto& 行:读.逐项.at(0)){
        auto* 边=行.全项 ? std::get_if<外部关系>(&*行.全项) : nullptr;
        if(!边 || 边->编码!=行.编码 || 行.编码==稳定码{} || 边->源!=父 || 边->目标==父 ||
           边->类型!=边类::父子 || 边->角色!=子存在 || 边->目标==稳定码{} || !见.insert(边->目标).second){
            回.状态=判::损坏;return false;
        }
        出.emplace_back(边->目标,边->编码);
    }
    return true;
}

bool 重构_存在类::取组成父(稳定码 上, std::optional<稳定码>& 下一, 变化组& 组, 答& 回) const {
    读取请求 求;
    读取结果 读;
    求.项 = {读取项{邻接项{上, 方向::入向, 边类::父子}}};
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    下一.reset();
    if (读.逐项[0].empty()) return true;
    auto* 边 = 条文内部::取边(读.逐项[0], 回);
    if (!边) return false;
    if (边->角色 != 子存在 || 边->目标 != 上) { 回.状态 = 判::损坏; return false; }
    下一 = 边->源;
    return true;
}

bool 重构_存在类::核组成标记(std::optional<稳定码> 点, 组成范围& 范围, 变化组& 组, 答& 回) const {
    读取请求 求;
    for (auto 名 : 组成名) 求.项.push_back(标记项(名));
    if (点) 追加父及持有(*点, 求);
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    for (std::size_t i = 0; i < 组成名.size(); ++i)
        if (!正确标记(读.逐项[i], 组成名[i], 组成键_[i], 回)) return false;
    if (!点) return true;
    auto& 行 = 读.逐项[组成名.size()];
    范围.持有 = std::move(读.逐项[组成名.size()+1]);
    if (行.empty()) return true;
    auto* 边 = 条文内部::取边(行, 回);
    if (!边) return false;
    if (边->角色 != 子存在 || 边->目标 != *点) { 回.状态 = 判::损坏; return false; }
    范围.父 = 边->源;
    范围.关系 = 边->编码;
    return true;
}

void 重构_存在类::追加父及持有(稳定码 点, 读取请求& 求) const {
    求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
    求.项.push_back(读取项{邻接项{点, 方向::出向, 边类::父子, 特征结构内部::持有角色}});
}

bool 重构_存在类::取已解除持有(稳定码 点, 组成范围& 范围, 变化组& 组, 答& 回) const {
    读取请求 求;
    追加父及持有(点, 求);
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    if (!读.逐项[0].empty() || 读.逐项[1].empty()) { 回.状态 = 判::未找到; return false; }
    范围.持有 = std::move(读.逐项[1]);
    return true;
}

bool 重构_存在类::核原父(稳定码 旧, 变化组& 组, 答& 回) const {
    读取请求 求;
    求.项 = {读取项{宿主字段项{旧, 键_[0]}}};
    读取结果 读;
    return 取保护(库_, 求, 读, 组, 回) && 核引用(读.逐项[0], 旧, 键_[0], 键_[1], 回);
}

void 重构_存在类::准备撤边(稳定码 本, 变化组& 组) const {
    组.项.push_back(变化项{删除项{按码项{种类::边, 本}}});
}

bool 重构_存在类::签发连接(重构_规范连接 选, 重构_连接签名& 出, 变化组& 组, 答& 回) const {
    using 位 = 重构_关系参数位;
    using 类 = 重构_关系参数类;
    using 向 = 重构_关系方向;
    if (!可用()) { 回.状态 = 判::未初始化; return false; }
    if (选.所有者 != 重构_关系所有者::存在 || 选.选择器 < 1 || 选.选择器 > 4) {
        回.状态 = 判::输入非法; return false;
    }
    读取请求 求;
    读取结果 读;
    概念_.取证(求, {});
    if (!取保护(库_, 求, 读, 组, 回) || !概念_.核验(读, 0, {}, 回)) return false;
    const auto 根 = 概念_.根_;
    if (选.选择器 == 1) {
        出 = {选, "7150/读取直接组成", 重构_边连接{边类::父子, 子存在}, 重构_连接约束::同场不同体且唯一父,
            {{位::整体, 类::存在, 向::源, 根}, {位::部分, 类::存在, 向::目标, 根, 0, -1}}};
        return true;
    }
    if (选.选择器 == 4) {
        出 = {选, "7280/B003-1/存在归类", 重构_关系判断::存在归类, 重构_连接约束::已绑定实例归类,
            {{位::实例存在, 类::存在, 向::源, 根}, {位::实例类别, 类::存在概念, 向::目标, 根}}};
        return true;
    }
    if (选.选择器 == 3) {
        出 = {选, "7150/存在概念引用", 概念_.引用字段(), 重构_连接约束::唯一存在概念,
            {{位::实例存在, 类::存在, 向::源, 根}, {位::所属存在概念, 类::存在概念, 向::目标, 根}}};
        return true;
    }
    稳定码 特征根{};
    if (!连接内部::核范围(库_, "HY-Ego/2220/特征根/v1", "HY-Ego/2220/特征根类型/v1",
        键_[0], 特征根, 组, 回)) return false;
    出 = {选, "7150/读取直接特征身份", 重构_边连接{边类::父子, 特征结构内部::持有角色},
        重构_连接约束::唯一持有且同类型唯一,
        {{位::持有者, 类::存在, 向::源, 根}, {位::所持特征, 类::实例特征, 向::目标, 特征根, 0, -1}}};
    return true;
}

bool 重构_存在类::同域(const 重构_场景类& 场) const noexcept {
    return 场.投影域匹配(域键_[0]);
}

void 重构_存在类::准备组成边(变化组& 组, 稳定码 新, 稳定码 点, std::optional<稳定码> 原边) const {
    新边 边{端点{新}, 端点{点}, 边类::父子, 子存在};
    if (原边) 组.项.push_back(变化项{改边{*原边, 边}});
    else 组.项.push_back(变化项{边});
}

} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_存在类::核文本服务(const 重构_组成服务& 服务, const 重构_特征值类& 材料,
    bool 可建, 答& 回) const {
    if (!可用() || !组成就绪_ || !服务.特征.就绪_ || !服务.特征.实例域就绪_ ||
        !服务.状态.就绪_ || !服务.场景.成员就绪_) { 回.状态 = 判::未初始化; return false; }
    if (&服务.场景.存在_ != this || &服务.状态.场景_ != &服务.场景 ||
        &服务.特征.库_ != &库_ || &服务.场景.库_ != &库_) { 回.状态 = 判::输入非法; return false; }
    if (!服务.类型.核值史服务(库_, 材料, 回)) return false;
    if (可建 && !服务.类型.允许建立_) { 回.状态 = 判::范围未开放; return false; }
    return true;
}

// 结构键只由装配声明的所有者交入。给定身份时仅复核，禁止从指定编码产生新成员。
bool 重构_存在类::定位现实本体(const char* 锚,bool 可建,std::optional<重构_存在身份> 指定,
    变化组& 组,端点& 本,bool& 建,答& 回) const {
    auto 拒=[&](判 因){回.状态=因;return false;};
    读取请求 求;
    求.项 = {标记项(锚)};
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    const auto& 候 = 读.逐项[0];
    建 = 候.empty();
    if (建) {
        if (!可建) return 拒(判::未找到);
        std::get<集合要求>(组.前提.back()).最终唯一 = true;
        本 = 本片位置{0};
        组.项.emplace_back(变化项{新节点{}});
        组.项.emplace_back(变化项{新字段{本, 本, 直接值{std::string{锚}}}});
        组.项.emplace_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
    } else {
        if (候.size() != 1) return 拒(判::重复);
        const auto 点 = 候[0].对应节点.value_or(稳定码{});
        if (!正确标记(候, 锚, 点, 回)) return false;
        if (指定 && 指定->编码 != 点) return 拒(判::引用冲突);
        本 = 点;
    }
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
判 重构_存在类::批次材料失败(重构_特征值回执& 失,答& 回) {
    using 材=重构_特征值结论;
    回.底座=std::move(失.底座);
    switch(失.状态){
    case 材::未初始化:return 判::未初始化;
    case 材::未找到:return 判::未找到;
    case 材::材料缺失:return 判::材料缺失;
    case 材::前提变化:return 判::前提变化;
    case 材::并发冲突:return 判::并发冲突;
    case 材::重复身份:case 材::重复候选:return 判::重复;
    case 材::未开放或已停门:return 判::停门;
    case 材::资源失败:return 判::资源失败;
    case 材::发布未定:return 判::发布未定;
    case 材::保存故障:return 判::保存故障;
    case 材::已发表读回失败:return 判::已发表读回失败;
    case 材::内部不一致:return 判::内部不一致;
    default:return 判::损坏;
    }
}

void 重构_存在类::取专属标记(读取请求& 求) const {
    for(std::size_t i=0;i<3;++i)求.项.push_back(标记项(组成名[i]));
    for(auto 名:标记)求.项.push_back(标记项(名));
}
bool 重构_存在类::核专属标记(const 读取结果& 读,std::size_t 起,答& 回) const {
    for(std::size_t i=0;i<3;++i)
        if(!正确标记(读.逐项.at(起+i),组成名[i],组成键_[i],回))return false;
    for(std::size_t i=0;i<标记.size();++i)
        if(!正确标记(读.逐项.at(起+3+i),标记[i],键_[i],回))return false;
    return true;
}
void 重构_存在类::准备本体类型(本片位置 点,变化组& 组) const {
    组.项.emplace_back(变化项{新字段{点,键_[0],端点{键_[1]}}});
}
bool 重构_存在类::参加专属核定(端点 本,std::span<const 端点> 持,端点& 专,变化组& 组,答& 回,稳定码 上位) const {
    return 概念_.持有专属(本,持,组成键_,专,组,回,上位);
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_存在类::定位单例(稳定码 现实,const char* 角色名,const char* 原名,bool 可建,
    变化组& 组,端点& 本,重构_单例信息& 实,稳定码& 原键,稳定码& 目标键,bool& 新,答& 回) const {
    auto 拒=[&](判 因){回.状态=因;return false;};
    const std::array 名{角色名, "HY-Ego/7150/单例目标字段/v1", 原名};
    std::array<稳定码, 3> 键{};
    答 定;
    if (!初始化键(库_, 可建 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开, 名, 键, 定)) {
        static_cast<答&>(回) = std::move(定);
        return false;
    }
    回.步骤 = 步::定位;
    读取请求 求;
    求.项 = {读取项{宿主字段项{键[0], 键[1]}}};
    for (auto 文 : 名) 求.项.push_back(标记项(文));
    for (auto 文 : 标记) 求.项.push_back(标记项(文));
    for (std::size_t i = 0; i < 3; ++i) 求.项.push_back(标记项(组成名[i]));
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    std::size_t 序 = 1;
    for (std::size_t i = 0; i < 名.size(); ++i)
        if (!正确标记(读.逐项[序++], 名[i], 键[i], 回)) return false;
    for (std::size_t i = 0; i < 标记.size(); ++i)
        if (!正确标记(读.逐项[序++], 标记[i], 键_[i], 回)) return false;
    for (std::size_t i = 0; i < 3; ++i)
        if (!正确标记(读.逐项[序++], 组成名[i], 组成键_[i], 回)) return false;
    新 = 读.逐项[0].empty();
    原键=键[2];目标键=键[1];
    实.角色 = 键[0];
    实.原场景 = 现实;
    if (新) {
        if (!可建) {
            if (同根复核(库_, 组, 回)) 拒(判::未找到);
            return false;
        }
        std::get<集合要求>(组.前提.front()).最终唯一 = true;
    } else {
        const auto* 字 = 定键内部::单字段(读.逐项[0], 键[0], 键[1], 回);
        if (!字) return false;
        const auto* 点 = std::get_if<稳定码>(&字->内容);
        if (!点 || *点 == 稳定码{} || *点 == 现实) return 拒(判::损坏);
        本 = *点;
        实.身份 = {*点};
    }
    return true;
}
void 重构_存在类::准备单例角色(稳定码 角色,稳定码 单例目标键,端点 本,变化组& 组) const {
    准备本体类型(std::get<本片位置>(本),组);
    组.项.emplace_back(变化项{新字段{端点{角色},单例目标键,本}});
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_存在类::核窗口本体标记(变化组& 组,答& 回) const {
        读取请求 求;
        for(auto 文:标记)求.项.push_back(标记项(文));
        for(std::size_t i=0;i<3;++i)求.项.push_back(标记项(组成名[i]));
        读取结果 读;
        if(!取保护(库_,求,读,组,回))return false;
        for(std::size_t i=0;i<标记.size();++i)
            if(!正确标记(读.逐项.at(i),标记[i],键_[i],回))return false;
        for(std::size_t i=0;i<3;++i)
            if(!正确标记(读.逐项.at(i+标记.size()),组成名[i],组成键_[i],回))return false;
        return true;
}
}

namespace 海中鱼巣 {
// 联合建立与读取专属前核同一组归属标记。
bool 重构_存在类::核专属归属(变化组& 组,答& 回) const {
    读取请求 求;
    for(std::size_t i=0;i<3;++i)求.项.push_back(标记项(组成名[i]));
    读取结果 读;
    if(!取保护(库_,求,读,组,回))return false;
    for(std::size_t i=0;i<3;++i)if(!正确标记(读.逐项[i],组成名[i],组成键_[i],回))return false;
    return true;
}

本片位置 重构_存在类::准备本体节点(变化组& 组) const {
    const 本片位置 E{组.项.size()};
    组.项.emplace_back(变化项{新节点{}});
    准备本体类型(E,组);
    return E;
}

bool 重构_存在类::核指代身份(稳定码 E,稳定码& EC,变化组& 组,答& 回) const {
    读取请求 求;
    读取结果 读;
    取证(求,E,true);
    if(!取保护(库_,求,读,组,回) || !核子身份(读,0,E,EC,回))return false;
    if(读.逐项.at(1).size()!=1){回.状态=判::引用冲突;return false;}
    return true;
}
}

namespace 海中鱼巣 {
bool 重构_存在类::核本窗对应(稳定码 本,稳定码 E,稳定码 据,变化组& 组,bool 建,bool& 新,答& 回) const {
    新=false;
    if(!可用() || 本==稳定码{} || E==稳定码{} || 本==E || 据==稳定码{} || 组.前提.empty() || !组.项.empty()){
        回.状态=判::输入非法;return false;
    }
    稳定码 本类{},实类{};
    auto 核端=[&](稳定码 点,稳定码& 类){
        读取请求 项;读取结果 结果;
        取证(项,点,true);
        return 取保护(库_,项,结果,组,回) && 核子身份(结果,0,点,类,回);
    };
    if(!核端(本,本类) || !核端(E,实类))return false;
    读取结果 读;
    读取请求 求{{读取项{宿主字段项{本,对应键_[0]}},读取项{宿主字段项{本,对应键_[1]}},
        读取项{目标引用项{据,对应键_[1]}}}};
    if(!取保护(库_,求,读,组,回))return false;
    auto& 行=读.逐项;
    if(行.at(0).empty() && 行.at(1).empty() && 行.at(2).empty()){
        if(!建){回.状态=判::未找到;return false;}
        std::get<集合要求>(组.前提.back()).最终唯一=true;
        组.项.emplace_back(变化项{新字段{端点{本},对应键_[0],端点{E}}});
        组.项.emplace_back(变化项{新字段{端点{本},对应键_[1],端点{据}}});
        新=true;return true;
    }
    return 核引用(行.at(0),本,对应键_[0],E,回) && 核引用(行.at(1),本,对应键_[1],据,回) &&
        核引用(行.at(2),本,对应键_[1],据,回);
}
}

namespace 海中鱼巣 {
bool 重构_存在类::取认知来源(稳定码 点,稳定码& 据,变化组& 组,答& 回) const {
    据={};
    读取结果 读;
    if(!取保护(库_,读取请求{{读取项{宿主字段项{点,对应键_[0]}},读取项{宿主字段项{点,对应键_[1]}}}},读,组,回))return false;
    if(读.逐项.at(0).empty() && 读.逐项.at(1).empty())return true;
    auto* 对=定键内部::单字段(读.逐项.at(0),点,对应键_[0],回);
    auto* 原=定键内部::单字段(读.逐项.at(1),点,对应键_[1],回);
    if(!对 || !原)return false;
    auto* E=std::get_if<稳定码>(&对->内容);
    auto* U=std::get_if<稳定码>(&原->内容);
    if(!E || !U || *E==点 || *E==稳定码{} || *U==稳定码{}){回.状态=判::损坏;return false;}
    据=*U;return true;
}
}
