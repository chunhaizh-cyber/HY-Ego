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
    return 就绪_ && 概念_.就绪_ && 概念_.类型键_ == 键_[0] && &库_ == &概念_.库_;
}

答 重构_存在类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = 组成就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (&库_ != &概念_.库_) { 回.状态 = 判::输入非法; return; }
        if (!概念_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!初始化键(库_, 方式, 标记, 键_, 回)) return;
        if (概念_.类型键_ != 键_[0]) { 失败(回, 判::前提变化); return; }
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
    auto* 字 = 定键内部::单字段(读.逐项.at(起+2), 点, 概念_.键_[0], 回);
    if (!字) return false;
    auto* 指 = std::get_if<稳定码>(&字->内容);
    if (!指 || *指 == 概念_.根_ || *指 == 稳定码{} || *指 == 点) { 回.状态 = 判::损坏; return false; }
    类 = *指;
    return true;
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
        出 = {选, "7150/存在概念引用", 概念_.键_[0], 重构_连接约束::唯一存在概念,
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
重构_文本成员结果 重构_存在类::现实文本成员(const 重构_组成服务& 服务, const 重构_特征值类& 材料,
    稳定码 场, const char* 锚, std::span<const 重构_文本初项> 初, bool 可建,
    std::optional<重构_存在身份> 指定,const 身份凭据* 据) const noexcept {
    return 受理<重构_文本成员结果>([&](重构_文本成员结果& 回) {
        auto& 型 = 服务.类型;
        auto& 特 = 服务.特征;
        auto& 态 = 服务.状态;
        auto 拒 = [&](判 因 = 判::损坏) { 回.状态 = 因; };
        if(据 && (初.size()!=5 || 据->键==稳定码{} || 据->来源==稳定码{}))return 拒(判::材料缺失);
        if (!锚 || !*锚 || 初.empty() || 场 == 稳定码{} ||
            (指定 && (可建 || 指定->编码 == 稳定码{}))) return 拒(判::输入非法);
        if (!核文本服务(服务, 材料, 可建, 回)) return;
        std::set<稳定码> 类型;
        for (const auto& 项 : 初) {
            if (项.类型.编码 == 稳定码{} || 项.所属.编码 == 稳定码{}) return 拒(判::输入非法);
            if (!类型.insert(项.类型.编码).second) return 拒(判::重复);
        }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项 = {标记项(锚)};
        变化组 组;
        读取结果 读;
        if (!取保护(库_, 求, 读, 组, 回)) return;
        const auto& 候 = 读.逐项[0];
        const bool 建 = 候.empty();
        端点 本{}, 专{};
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
            if (!正确标记(候, 锚, 点, 回)) return;
            if (指定 && 指定->编码 != 点) return 拒(判::引用冲突);
            本 = 点;
        }
        回.步骤 = 步::核验;
        重构_文本成员 实{};
        实.场景 = 场;
        if (!服务.场景.参加现实成员(场, 本, 实.成员关系, 组, 回)) return;
        求.项.clear();
        for (std::size_t i = 0; i < 3; ++i) 求.项.push_back(标记项(组成名[i]));
        if (!取保护(库_, 求, 读, 组, 回)) return;
        for (std::size_t i = 0; i < 3; ++i)
            if (!正确标记(读.逐项[i], 组成名[i], 组成键_[i], 回)) return;

        std::vector<端点> 特征;
        if (建) {
            const auto 时 = 条文内部::创建时间();
            if (时 <= 0) return 拒(判::内部不一致);
            for (const auto& 项 : 初) {
                std::optional<稳定码> 值;
                std::int64_t 次{};
                if (const auto* 原 = std::get_if<稳定码>(&项.值)) {
                    auto 子 = 型.取文本单点(材料, 项.类型, 项.所属.编码, true, false, &组);
                    if (!子.信息) { static_cast<答&>(回) = std::move(static_cast<答&>(子)); return; }
                    if (*原 != 子.信息->成员) return 拒(判::引用冲突);
                    值 = *原;
                    次 = 子.信息->引用实例数;
                } else {
                    auto 根 = 型.按码取非标量(项.类型, &组);
                    if (!根.信息) { 词条内部::交付概念失败(根, 回); return; }
                    if (项.类型 != 项.所属 || 根.信息->材料 != 重构_特征材料::UTF8字符串 ||
                        !std::holds_alternative<重构_全材料域>(根.信息->值域)) return 拒(判::非本类);
                    次 = 根.信息->引用实例数;
                }
                if (!型.增实例引用(库_, 项.所属.编码, 次, 组, 回)) return;
                const 本片位置 位{组.项.size()};
                特征.emplace_back(位);
                if (!特.参加文本首值(std::get<本片位置>(本), 项.所属.编码, 值, 组, 回)) return;
                if (值) 态.参加首次(场, 位, *值, 时, 组);
            }
            if (!概念_.持有专属(本, 特征, 组成键_, 专, 组, 回)) return;
            if(据)组.项.emplace_back(变化项{新字段{特征.back(),据->键,端点{据->来源}}});
            const auto 数 = 组.项.size();
            回.步骤 = 步::发布;
            if (!核发表(库_.发布({std::move(组)}), 数, 回)) return;
            回.步骤 = 步::独读;
            const auto& 映 = 回.发表->映射;
            auto 查 = 现实文本成员(服务, 材料, 场, 锚, 初, false, 重构_存在身份{映.at(0).编码},据);
            回.底座 = std::move(查.底座);
            if (!查.信息) { 失败(回, 查.状态); return; }
            if (查.信息->专属.编码 != 映.at(std::get<本片位置>(专).序位).编码) {
                失败(回, 判::前提变化); return;
            }
            for (std::size_t i = 0; i < 特征.size(); ++i)
                if (查.信息->特征组.at(i).值史.当前.特征.编码 != 映.at(std::get<本片位置>(特征[i]).序位).编码) {
                    失败(回, 判::前提变化); return;
                }
            回.信息 = std::move(查.信息);
            回.状态 = 判::新建;
            回.步骤 = 步::交付;
            return;
        }

        const auto 点 = std::get<稳定码>(本);
        实.存在 = {点};
        求.项.clear();
        取证(求, 点, true);
        if (!取保护(库_, 求, 读, 组, 回) || !核子身份(读, 0, 点, 实.专属.编码, 回)) return;
        if (读.逐项[1].size() != 初.size()) return 拒(判::引用冲突);
        std::map<稳定码,重构_特征身份> 依属;
        if (!特.核持有组(点, 读.逐项[1], 依属, 组, 回)) return;
        std::vector<重构_特征身份> 序;
        for (const auto& 项 : 初) {
            auto 找 = 依属.find(项.所属.编码);
            if (找 == 依属.end()) return 拒(判::引用冲突);
            序.push_back(找->second);
            特征.emplace_back(找->second.编码);
        }
        专 = 实.专属.编码;
        if (!概念_.持有专属(本, 特征, 组成键_, 专, 组, 回)) return;
        std::vector<重构_值史投影> 史;
        if (!特.核值史组(型, 材料, 序, 史, 组, 回)) return;
        std::int64_t 同时{};
        for (std::size_t i = 0; i < 初.size(); ++i) {
            auto& 行 = 实.特征组.emplace_back();
            行.值史 = std::move(史.at(i));
            const auto& 值史 = 行.值史;
            if (值史.类型根 != 初[i].类型.编码 || 值史.当前.持有者 != 点 ||
                值史.材料 != 重构_特征材料::UTF8字符串) return 拒(判::引用冲突);
            if (!态.取直属状态(序[i].编码, 行.状态组, 组, 回)) return;
            if (const auto* 原 = std::get_if<稳定码>(&初[i].值)) {
                if (值史.实例全域 || 值史.当前.当前值 != 重构_准确值载体{*原} ||
                    值史.标准 != 值史.当前.当前值 || 值史.历史.size() != 1 ||
                    值史.历史[0].次数 != 1 || 行.状态组.size() != 1) return 拒(判::引用冲突);
                const auto& 首 = 行.状态组[0];
                if (!同时) 同时 = 首.实例绝对UTC纳秒;
                if (首.发生场景 != 场 || 首.固定值 != 值史.当前.当前值 || 首.实例绝对UTC纳秒 != 同时 ||
                    首.首次形成UTC纳秒 != 同时 || 首.引用计数 != 1) return 拒();
            } else if (!值史.实例全域 || !行.状态组.empty()) return 拒(判::引用冲突);
        }
        if(据){
            auto 类=型.取先天类别(重构_先天存在类目::人类,false,&组);
            if(!类.信息){static_cast<答&>(回)=std::move(类);return;}
            if(类.信息->条件.编码!=初.back().所属.编码)return 拒(判::引用冲突);
            auto F=序.back().编码;
            求.项={读取项{宿主字段项{F,据->键}},读取项{邻接项{实.专属.编码,方向::入向,边类::父子}}};
            if(!取保护(库_,求,读,组,回) || !核引用(读.逐项[0],F,据->键,据->来源,回))return;
            auto* 父=条文内部::取边(读.逐项[1],回);
            if(!父)return;
            if(父->源!=概念_.根_ && 父->源!=类.信息->概念.编码)return 拒(判::引用冲突);
        }
        if (!同根复核(库_, 组, 回)) return;
        if(据 && 据->联)for(auto& 条:组.前提)据->联->前提.emplace_back(std::move(条));
        回.信息.emplace(std::move(实));
        回.状态 = 可建 ? 判::复用 : 判::已读;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
namespace {
判 批次材料失败(重构_特征值回执& 失,答& 回) {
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
}

// 真实批次可在收发集合开放前形成来源结构，不据此签发收发资格。
重构_外设来源结果 重构_存在类::办理来源(const 重构_组成服务& 服务,const 重构_特征值类& 值,
    const std::string* 批次,重构_特征值类* 写入,std::optional<稳定码> 指定) const noexcept {
    return 受理<重构_外设来源结果>([&](重构_外设来源结果& 回){
        auto 拒=[&](判 因=判::损坏){回.状态=因;};
        const bool 建=写入!=nullptr;
        if((建 && 写入!=&值) || (指定 ? (建 || 批次 || *指定==稳定码{}) : (!批次 || 批次->empty())))
            return 拒(判::输入非法);
        if(!核文本服务(服务,值,建,回))return;
        const auto& 景=服务.场景;
        const auto& 型=服务.类型;
        const auto& 特=服务.特征;
        const auto& 态=服务.状态;
        回.步骤=步::定位;
        auto 世界=景.查询世界根({景.键_[12]});
        if(!世界.信息){static_cast<答&>(回)=std::move(static_cast<答&>(世界));return;}
        const auto 根=世界.信息->场景.编码;
        auto 定=型.读取非标量类型(重构_非标量来源::词典来源批次);
        if(!定.信息){词条内部::交付概念失败(定,回);return;}
        const auto FT=定.信息->身份;
        变化组 组;
        稳定码 FC{},V{},E{},EC{},直接F{};
        std::int64_t 实例数{};
        // 既有 C 先取直接成员和持有范围。不经包、批次内容或全库查找取得场景。
        auto 取场=[&](稳定码 点)->bool {
            读取请求 查;
            查.项={读取项{宿主字段项{点,景.键_[3]}},读取项{宿主字段项{点,景.成员键_[0]}}};
            取证(查,点,true);
            读取结果 实;
            if(!取保护(库_,查,实,组,回))return false;
            if(点==根 || 实.逐项.at(0).empty()){拒(判::引用冲突);return false;}
            if(!核引用(实.逐项.at(0),点,景.键_[3],景.键_[4],回))return false;
            auto* 字=定键内部::单字段(实.逐项.at(1),点,景.成员键_[0],回);
            if(!字)return false;
            auto* 引=std::get_if<稳定码>(&字->内容);
            if(!引 || *引==稳定码{} || *引==点){拒();return false;}
            E=*引;
            if(!核子身份(实,2,点,EC,回))return false;
            if(!景.核外设路径(根,点,E,组,回))return false;
            const auto& 持有=实.逐项.at(3);
            if(持有.size()!=1){拒(持有.empty() ? 判::材料缺失 : 判::范围未开放);return false;}
            std::map<稳定码,重构_特征身份> 依属;
            if(!特.核持有组(点,持有,依属,组,回))return false;
            if(依属.size()!=1){拒(判::内部不一致);return false;}
            if(FC!=稳定码{} && FC!=依属.begin()->first){拒(判::前提变化);return false;}
            FC=依属.begin()->first;
            直接F=依属.begin()->second.编码;
            return true;
        };
        if(指定){
            if(!取场(*指定))return;
        }else{
            重构_材料输入 入{重构_材料类型::UTF8字符串,*批次};
            if(建){
                回.保存=写入->保存或取得特征值(入);
                if(!回.保存->节点)return 拒(批次材料失败(*回.保存,回));
                V=*回.保存->节点;
                回.准确=型.建立或取得文本单点(值,FT,V);
                if(!回.准确->信息){static_cast<答&>(回)=static_cast<const 答&>(*回.准确);return;}
            }else{
                auto 材=值.查询特征值(入);
                if(!材.信息)return 拒(批次材料失败(材,回));
                if(材.信息->内容.材料!=入.材料 || 材.信息->内容.类型!=入.类型)return 拒();
                V=材.信息->节点;
            }
            auto 子=型.取文本单点(值,FT,V,false,false,&组);
            if(!子.信息){static_cast<答&>(回)=std::move(static_cast<答&>(子));return;}
            FC=子.信息->身份.编码;
            实例数=子.信息->引用实例数;
            if(子.信息->类型.来源!=重构_非标量来源::词典来源批次 || 子.信息->成员!=V ||
                (建 && 回.准确->信息->身份.编码!=FC))return 拒(判::前提变化);
        }

        回.步骤=步::核验;
        读取请求 求;
        求.项={读取项{目标引用项{FC,特.键_[2]}}};
        for(std::size_t i=0;i<3;++i)求.项.push_back(标记项(组成名[i]));
        for(auto 名:标记)求.项.push_back(标记项(名));
        读取结果 读;
        if(!取保护(库_,求,读,组,回))return;
        for(std::size_t i=0;i<3;++i)
            if(!正确标记(读.逐项.at(i+1),组成名[i],组成键_[i],回))return;
        for(std::size_t i=0;i<标记.size();++i)
            if(!正确标记(读.逐项.at(i+4),标记[i],键_[i],回))return;
        // 只看持有同一精确 FC 的 F。现实入口也可持有这项，不可据此排斥合法外设来源。
        std::vector<稳定码> 候;
        求.项.clear();
        for(const auto& 项:读.逐项.at(0)){
            auto* 字=项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
            if(!字 || 字->编码!=项.编码 || 字->键!=特.键_[2] || 字->内容!=字段内容{FC})return 拒();
            候.push_back(字->宿主);
            求.项.emplace_back(读取项{邻接项{字->宿主,方向::入向,边类::父子}});
        }
        if(!候.empty() && !取保护(库_,求,读,组,回))return;
        std::vector<稳定码> 宿;
        求.项.clear();
        for(std::size_t i=0;i<候.size();++i){
            auto* 边=条文内部::取边(读.逐项.at(i),回);
            if(!边)return;
            if(边->角色!=特征结构内部::持有角色 || 边->目标!=候[i])return 拒();
            宿.push_back(边->源);
            求.项.emplace_back(读取项{宿主字段项{边->源,景.键_[3]}});
            求.项.emplace_back(读取项{邻接项{边->源,方向::入向,边类::父子}});
        }
        if(!宿.empty() && !取保护(库_,求,读,组,回))return;
        稳定码 C{},F{};
        for(std::size_t i=0;i<宿.size();++i){
            const auto& 类=读.逐项.at(2*i);
            const auto& 上=读.逐项.at(2*i+1);
            if(类.empty() && 上.empty())continue;
            auto* 边=条文内部::取边(上,回);
            if(!边)return;
            if(边->源!=根)continue;
            if(边->目标!=宿[i] || 边->角色!=3)return 拒();
            if(!核引用(类,宿[i],景.键_[3],景.键_[4],回))return;
            if(C!=稳定码{})return 拒(判::重复);
            C=宿[i];F=候[i];
        }
        if(C==稳定码{}){
            if(!建){
                if(同根复核(库_,组,回))拒(指定 ? 判::材料缺失 : 判::未找到);
                return;
            }
            if(!景.核外设路径(根,{},{},组,回))return;
            const auto 时=条文内部::创建时间();
            if(时<=0)return 拒(判::内部不一致);
            if(!型.增实例引用(库_,FC,实例数,组,回))return;
            const 本片位置 场{组.项.size()};
            组.项.emplace_back(变化项{新节点{端点{根},3}});
            组.项.emplace_back(变化项{新字段{场,景.键_[3],端点{景.键_[4]}}});
            组.项.emplace_back(变化项{新字段{场,键_[0],端点{键_[1]}}});
            const 本片位置 本{组.项.size()};
            if(!特.参加文本首值(场,FC,V,组,回))return;
            const 本片位置 首{组.项.size()};
            态.参加首次(场,本,V,时,组);
            const std::array 持{端点{本}};
            端点 专{};
            if(!概念_.持有专属(场,持,组成键_,专,组,回))return;
            const 本片位置 人{组.项.size()};
            组.项.emplace_back(变化项{新节点{}});
            if(!同组建立(组,人,回))return;
            组.项.emplace_back(变化项{新字段{场,景.成员键_[0],端点{人}}});
            const auto 数=组.项.size();
            回.步骤=步::发布;
            if(!核发表(库_.发布({std::move(组)}),数,回))return;
            回.步骤=步::独读;
            const auto& 映=回.发表->映射;
            auto 查=按场景读取词典来源(服务,值,映.at(场.序位).编码);
            回.底座=std::move(查.底座);
            if(!查.信息){失败(回,查.状态);return;}
            const auto& 实=*查.信息;
            if(实.批次原文!=*批次 || 实.批次.值史.当前.所属特征概念!=FC ||
                实.批次.值史.当前.当前值!=重构_准确值载体{V} ||
                实.场景专属.编码!=映.at(std::get<本片位置>(专).序位).编码 ||
                实.目标.成员().编码!=映.at(人.序位).编码 ||
                实.批次.值史.当前.特征.编码!=映.at(本.序位).编码 ||
                实.批次.状态组.at(0).状态.编码!=映.at(首.序位).编码){
                失败(回,判::前提变化);return;
            }
            回.信息=std::move(查.信息);
            回.状态=判::新建;回.步骤=步::交付;return;
        }
        if(指定 && *指定!=C)return 拒(判::引用冲突);
        if(!指定 && !取场(C))return;
        if(直接F!=F)return 拒(判::前提变化);
        端点 专{EC};
        const std::array 持{端点{F}};
        if(!概念_.持有专属(C,持,组成键_,专,组,回))return;
        const std::array 序{重构_特征身份{F}};
        std::vector<重构_值史投影> 史;
        std::string 原文;
        if(!特.核值史组(型,值,序,史,组,回,&原文))return;
        重构_值史状态 记录项{std::move(史.at(0)),{}};
        const auto& 行=记录项.值史;
        if(原文.empty() || !行.当前.当前值)return 拒(判::材料缺失);
        auto* 原码=std::get_if<稳定码>(&*行.当前.当前值);
        if(!原码 || *原码==稳定码{})return 拒();
        if(指定)V=*原码;
        else if(原文!=*批次)return 拒(判::引用冲突);
        if(行.类型根!=FT.编码 || 行.当前.持有者!=C || 行.当前.所属特征概念!=FC ||
            行.当前.当前值!=重构_准确值载体{V} || 行.标准!=行.当前.当前值 ||
            行.历史.size()!=1 || 行.历史[0].次数!=1 || 行.历史[0].值!=重构_准确值载体{V})return 拒();
        if(!态.取直属状态(F,记录项.状态组,组,回))return;
        if(记录项.状态组.size()!=1)return 拒();
        const auto& 首=记录项.状态组.front();
        if(首.发生场景!=C || 首.固定值!=行.当前.当前值 || 首.实例绝对UTC纳秒<=0 ||
            首.首次形成UTC纳秒!=首.实例绝对UTC纳秒 || 首.引用计数<1)return 拒();
        if(!同根复核(库_,组,回))return;
        回.信息=重构_外设来源信息{重构_外设目标{景,根,C,E},{EC},std::move(记录项),std::move(原文)};
        回.状态=建 ? 判::复用 : 判::已读;
        回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
重构_单例结果 重构_存在类::单例场景(const 重构_组成服务& 服务, const 重构_特征值类& 材料,
    稳定码 现实, const char* 角色名, const char* 原名, std::span<const 重构_单例初项> 初, bool 可建, 变化组* 联) const noexcept {
    return 受理<重构_单例结果>([&](重构_单例结果& 回) {
        auto 拒 = [&](判 因) { 回.状态 = 因; };
        if (!角色名 || !*角色名 || !原名 || !*原名 || 现实 == 稳定码{} || 初.empty())
            return 拒(判::输入非法);
        if (!核文本服务(服务, 材料, 可建, 回)) return;
        const std::array 名{角色名, "HY-Ego/7150/单例目标字段/v1", 原名};
        std::array<稳定码, 3> 键{};
        答 定;
        if (!初始化键(库_, 可建 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开, 名, 键, 定)) {
            static_cast<答&>(回) = std::move(定);
            return;
        }
        回.步骤 = 步::定位;
        读取请求 求;
        求.项 = {读取项{宿主字段项{键[0], 键[1]}}};
        for (auto 文 : 名) 求.项.push_back(标记项(文));
        for (auto 文 : 标记) 求.项.push_back(标记项(文));
        for (std::size_t i = 0; i < 3; ++i) 求.项.push_back(标记项(组成名[i]));
        if (可建 && 联) return 拒(判::输入非法);
        变化组 局;
        auto& 组 = 联 ? *联 : 局;
        读取结果 读;
        if (!取保护(库_, 求, 读, 组, 回)) return;
        std::size_t 序 = 1;
        for (std::size_t i = 0; i < 名.size(); ++i)
            if (!正确标记(读.逐项[序++], 名[i], 键[i], 回)) return;
        for (std::size_t i = 0; i < 标记.size(); ++i)
            if (!正确标记(读.逐项[序++], 标记[i], 键_[i], 回)) return;
        for (std::size_t i = 0; i < 3; ++i)
            if (!正确标记(读.逐项[序++], 组成名[i], 组成键_[i], 回)) return;
        const bool 新 = 读.逐项[0].empty();
        端点 本{本片位置{0}};
        重构_单例信息 实{};
        实.角色 = 键[0];
        实.原场景 = 现实;
        if (新) {
            if (!可建) {
                if (同根复核(库_, 组, 回)) 拒(判::未找到);
                return;
            }
            std::get<集合要求>(组.前提.front()).最终唯一 = true;
        } else {
            const auto* 字 = 定键内部::单字段(读.逐项[0], 键[0], 键[1], 回);
            if (!字) return;
            const auto* 点 = std::get_if<稳定码>(&字->内容);
            if (!点 || *点 == 稳定码{} || *点 == 现实) return 拒(判::损坏);
            本 = *点;
            实.身份 = {*点};
        }
        回.步骤 = 步::核验;
        if (!服务.场景.参加单例场景(现实, 键[2], 本, 实.所属, 实.层级边, 实.专属.编码, 组, 回)) return;
        if (新) {
            组.项.emplace_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
            组.项.emplace_back(变化项{新字段{端点{键[0]}, 键[1], 本}});
        }
        auto& 型 = 服务.类型;
        auto& 特 = 服务.特征;
        auto& 态 = 服务.状态;
        std::vector<稳定码> 类型, 所属;
        std::vector<重构_准确值载体> 首值;
        std::set<稳定码> 已见;
        for (const auto& 项 : 初) {
            稳定码 码{};
            std::int64_t 次{};
            if (const auto* 源 = std::get_if<重构_非标量来源>(&项.来源)) {
                auto 类 = 型.取非标量(*源, false, &组);
                if (!类.信息) { 词条内部::交付概念失败(类, 回); return; }
                码 = 类.信息->身份.编码;
                次 = 类.信息->引用实例数;
                if (*源 == 重构_非标量来源::交互对象) {
                    if (!std::holds_alternative<重构_首次空集>(项.初值) ||
                        类.信息->材料 != 重构_特征材料::存在引用集合) return 拒(判::非本类);
                    if (型.成员服务_ != this) return 拒(判::未初始化);
                    auto 法 = 型.取二次定义(重构_二次算法::存在集合判等, {}, false, &组);
                    if (!法.信息) { static_cast<答&>(回) = std::move(法); return; }
                    if (法.信息->输入类型 != 码) return 拒(判::引用冲突);
                    if (!已见.insert(码).second) return 拒(判::重复);
                    类型.push_back(码);
                    // 只有角色下尚无 E 时，才能据首建合同取初空。已有 E 从实际 F 读回。
                    if (新) {
                        auto 空 = 型.保存存在集合(重构_存在快照{});
                        if (!空.信息) { static_cast<答&>(回) = std::move(空); return; }
                        const auto 快 = 空.信息->身份;
                        auto 域 = 型.保存存在集合(重构_快照有限域{{快}});
                        if (!域.信息) { static_cast<答&>(回) = std::move(域); return; }
                        auto 证 = 型.取集合(域.信息->身份, nullptr, &组);
                        if (!证.信息) { static_cast<答&>(回) = std::move(证); return; }
                        if (证.信息->内容 != 域.信息->内容 || 证.信息->类型 != 码) return 拒(判::前提变化);
                        if (!型.增实例引用(库_, 证.信息->身份, 证.信息->引用实例数, 组, 回)) return;
                        首值.emplace_back(快);
                        所属.push_back(证.信息->身份);
                    }
                    continue;
                }
                const auto* 引 = std::get_if<稳定码>(&项.初值);
                if (*源 != 重构_非标量来源::所在场景 || !引 || *引 != 现实 ||
                    类.信息->材料 != 重构_特征材料::存在节点引用) return 拒(判::非本类);
                if (新) 首值.emplace_back(*引);
            } else {
                auto 类 = 型.取类型(std::get<重构_治理类型来源>(项.来源), false, &组);
                if (!类.信息) { 词条内部::交付概念失败(类, 回); return; }
                const auto* 数 = std::get_if<std::int64_t>(&项.初值);
                if (!数 || 类.信息->材料 != 重构_特征材料::I64标量 ||
                    *数 < 类.信息->下界 || *数 > 类.信息->上界) return 拒(判::输入非法);
                码 = 类.信息->身份.编码;
                次 = 类.信息->引用实例数;
                if (新) 首值.emplace_back(*数);
            }
            if (新) 所属.push_back(码);
            if (!已见.insert(码).second) return 拒(判::重复);
            类型.push_back(码);
            if (新 && !型.增实例引用(库_, 码, 次, 组, 回)) return;
            if (!新 && 次 < 1) return 拒(判::引用冲突);
        }
        std::vector<端点> 全;
        端点 专{实.专属.编码};
        if (新) {
            const auto 时 = 条文内部::创建时间();
            if (时 <= 0) return 拒(判::内部不一致);
            std::vector<std::size_t> 状态位;
            for (std::size_t i = 0; i < 初.size(); ++i) {
                const 本片位置 位{组.项.size()};
                全.emplace_back(位);
                特.参加未知(std::get<本片位置>(本), 所属.at(i), 组);
                if (auto* 引 = std::get_if<稳定码>(&首值.at(i))) {
                    特.参加首次命中(位, *引, 组);
                    状态位.push_back(组.项.size());
                    态.参加首次(现实, 位, *引, 时, 组);
                } else {
                    auto 数值 = std::get<std::int64_t>(首值.at(i));
                    特.参加数值首值(位, 数值, 组);
                    状态位.push_back(组.项.size());
                    态.参加数值首态(现实, 位, 数值, 时, 组);
                }
            }
            if (!概念_.持有专属(本, 全, 组成键_, 专, 组, 回)) return;
            const auto 数 = 组.项.size();
            回.步骤 = 步::发布;
            if (!核发表(库_.发布({std::move(组)}), 数, 回)) return;
            auto 查 = 单例场景(服务, 材料, 现实, 角色名, 原名, 初, false);
            回.底座 = std::move(查.底座);
            if (!查.信息) { 失败(回, 查.状态); return; }
            const auto& 后 = *查.信息;
            const auto& 映 = 回.发表->映射;
            if (后.角色 != 实.角色 || 后.身份.编码 != 映.at(0).编码 || 后.所属 != 现实 ||
                后.层级边 != 映.at(0).父边 || 后.专属.编码 != 映.at(std::get<本片位置>(专).序位).编码) {
                失败(回, 判::前提变化); return;
            }
            for (std::size_t i = 0; i < 初.size(); ++i) {
                const auto& 行 = 后.各项.at(i);
                if (行.值史.当前.特征.编码 != 映.at(std::get<本片位置>(全[i]).序位).编码 ||
                    行.值史.当前.当前值 != 首值.at(i) || 行.值史.历史.size() != 1 ||
                    行.值史.历史[0].次数 != 1 || 行.状态组.size() != 1 ||
                    行.状态组[0].状态.编码 != 映.at(状态位[i]).编码 || 行.状态组[0].实例绝对UTC纳秒 != 时) {
                    失败(回, 判::前提变化); return;
                }
            }
            回.信息 = std::move(查.信息);
            回.状态 = 判::新建;
            回.步骤 = 步::交付;
            return;
        }
        // EC 覆盖全部持有投影，值史与状态只读签发方指定的必要类型。
        const auto 点 = 实.身份.编码;
        求.项 = {读取项{邻接项{点, 方向::出向, 边类::父子, 特征结构内部::持有角色}}};
        std::map<稳定码, 重构_特征身份> 依属;
        if (!取保护(库_, 求, 读, 组, 回) || !特.核持有组(点, 读.逐项[0], 依属, 组, 回)) return;
        std::map<稳定码, 重构_特征身份> 必须;
        for (const auto& 项 : 依属) {
            全.emplace_back(项.second.编码);
            稳定码 根 = 项.first;
            if (!已见.contains(根) && !型.追溯所属(项.first, 根, 组, 回)) return;
            if (已见.contains(根) && !必须.emplace(根, 项.second).second) return 拒(判::重复);
        }
        if (!概念_.持有专属(本, 全, 组成键_, 专, 组, 回)) return;
        std::vector<重构_特征身份> 指定;
        for (auto 码 : 类型) {
            auto 找 = 必须.find(码);
            if (找 == 必须.end()) return 拒(判::材料缺失);
            指定.push_back(找->second);
        }
        std::vector<重构_值史投影> 史;
        if (!特.核值史组(型, 材料, 指定, 史, 组, 回)) return;
        std::int64_t 同时{};
        for (std::size_t i = 0; i < 初.size(); ++i) {
            auto& 行 = 实.各项.emplace_back();
            行.值史 = std::move(史.at(i));
            const auto& 项 = 行.值史;
            const bool 集合 = std::holds_alternative<重构_首次空集>(初[i].初值);
            if (项.类型根 != 类型[i] || 项.当前.持有者 != 点 || (!集合 && !项.当前.当前值) ||
                !项.标准 || 项.实例全域 || 项.历史.empty()) return 拒(判::引用冲突);
            if (std::holds_alternative<稳定码>(初[i].初值) &&
                项.当前.当前值 != 重构_准确值载体{实.所属}) return 拒(判::引用冲突);
            if (!态.取直属状态(指定[i].编码, 行.状态组, 组, 回)) return;
            if (行.状态组.empty()) return 拒(判::材料缺失);
            std::sort(行.状态组.begin(), 行.状态组.end(), [](const auto& 左, const auto& 右) {
                return 左.实例绝对UTC纳秒 < 右.实例绝对UTC纳秒;
            });
            const auto& 首 = 行.状态组.front();
            if (!同时) 同时 = 首.实例绝对UTC纳秒;
            if (首.发生场景 != 现实 || !首.固定值 || 首.实例绝对UTC纳秒 != 同时 ||
                行.状态组.back().固定值 != 项.当前.当前值) return 拒(判::引用冲突);
            if (集合) {
                std::set<稳定码> 快照;
                for (const auto& 命 : 项.历史) 快照.insert(std::get<稳定码>(命.值));
                for (const auto& 固 : 行.状态组) {
                    if (!固.固定值) continue;
                    auto* 引 = std::get_if<稳定码>(&*固.固定值);
                    if (!引 || !快照.contains(*引)) return 拒(判::引用冲突);
                }
                auto 空 = 型.取集合(std::get<稳定码>(*首.固定值), nullptr, &组);
                if (!空.信息) { static_cast<答&>(回) = std::move(空); return; }
                auto* 快 = std::get_if<重构_存在快照>(&空.信息->内容);
                if (!快 || !快->成员.empty()) return 拒(判::引用冲突);
            } else if (const auto* 数 = std::get_if<std::int64_t>(&初[i].初值)) {
                if (*首.固定值 != 重构_准确值载体{*数}) return 拒(判::引用冲突);
            } else if (*首.固定值 != 重构_准确值载体{现实}) return 拒(判::引用冲突);
        }
        if (!联 && !同根复核(库_, 组, 回)) return;
        回.信息.emplace(std::move(实));
        回.状态 = 可建 ? 判::复用 : 判::已读;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
// 公开会话与窗口键是 C 的两个正式 F。首建以窗口键 FC 的反向持有范围防并发重复。
重构_外设窗口结果 重构_存在类::办理外设窗口(const 重构_组成服务& 服务,const 重构_特征值类& 值,
    稳定码 C,const std::array<std::string,2>* 来源,重构_特征值类* 写,变化组* 联) const noexcept {
    return 受理<重构_外设窗口结果>([&](重构_外设窗口结果& 回){
        auto 拒=[&](判 因=判::损坏){回.状态=因;};
        const bool 建=写!=nullptr;
        if(建 ? (联 || C!=稳定码{} || 写!=&值 || !来源 || 来源->at(0).empty() || 来源->at(1).empty())
              : (C==稳定码{} || 来源))return 拒(判::输入非法);
        if(!核文本服务(服务,值,false,回))return;
        const auto& 景=服务.场景;
        const auto& 型=服务.类型;
        const auto& 特=服务.特征;
        const auto& 态=服务.状态;
        using 类=重构_非标量来源;
        using 数类=重构_治理类型来源;
        constexpr std::array 文类{类::外设公开会话,类::外设窗口键,类::外设接收内容,类::外设发送内容,
            类::接收消息,类::发送消息,类::输出队列};
        constexpr std::array<std::size_t,7> 文位{0,1,3,5,6,7,8};
        std::array<稳定码,9> FT{},属{},首值{};
        std::array<std::int64_t,9> 次{};
        变化组 局;
        auto& 组=联 ? *联 : 局;
        回.步骤=步::定位;
        auto 世界=景.查询世界根({景.键_[12]});
        if(!世界.信息){static_cast<答&>(回)=std::move(static_cast<答&>(世界));return;}
        const auto 根=世界.信息->场景.编码;
        if(C==根)return 拒(判::非本类);
        if(!景.核外设路径(根,C,{},组,回))return;
        for(std::size_t j=0;j<文位.size();++j){
            const auto i=文位[j];
            auto 定=型.取非标量(文类[j],false,&组);
            if(!定.信息){词条内部::交付概念失败(定,回);return;}
            FT[i]=属[i]=定.信息->身份.编码;
            次[i]=定.信息->引用实例数;
            if(i>=6 && 建){
                auto 空=型.办消息快照(文类[j],{},true,false,&组);
                if(!空.信息){static_cast<答&>(回)=std::move(空);return;}
                首值[i]=空.信息->身份;
            }
        }
        for(auto i:{2,4}){
            auto 定=型.取类型(i==2 ? 数类::外设接收数量 : 数类::外设发送数量,false,&组);
            if(!定.信息){词条内部::交付概念失败(定,回);return;}
            FT[i]=属[i]=定.信息->身份.编码;
            次[i]=定.信息->引用实例数;
        }
        if(std::set<稳定码>(FT.begin(),FT.end()).size()!=FT.size())return 拒(判::重复);
        读取请求 求;
        for(auto 文:标记)求.项.push_back(标记项(文));
        for(std::size_t i=0;i<3;++i)求.项.push_back(标记项(组成名[i]));
        读取结果 读;
        if(!取保护(库_,求,读,组,回))return;
        for(std::size_t i=0;i<标记.size();++i)
            if(!正确标记(读.逐项.at(i),标记[i],键_[i],回))return;
        for(std::size_t i=0;i<3;++i)
            if(!正确标记(读.逐项.at(i+标记.size()),组成名[i],组成键_[i],回))return;
        if(建){
            for(std::size_t i=0;i<2;++i){
                auto& 存=回.原值[i];
                存=写->保存或取得特征值({重构_材料类型::UTF8字符串,来源->at(i)});
                if(!存.节点)return 拒(批次材料失败(存,回));
                首值[i]=*存.节点;
                auto& 单=回.单点[i];
                单=型.取文本单点(值,{FT[i]},首值[i],false,true,nullptr,nullptr,true);
                if(!单.信息){static_cast<答&>(回)=static_cast<const 答&>(单);return;}
                auto 核=型.取文本单点(值,{FT[i]},首值[i],false,false,&组);
                if(!核.信息){static_cast<答&>(回)=std::move(static_cast<答&>(核));return;}
                if(核.信息->身份.编码!=单.信息->身份.编码 || 核.信息->成员!=首值[i])return 拒(判::前提变化);
                属[i]=核.信息->身份.编码;
                次[i]=核.信息->引用实例数;
            }
            求.项={读取项{目标引用项{属[1],特.键_[2]}}};
            if(!取保护(库_,求,读,组,回))return;
            std::vector<稳定码> 候;
            求.项.clear();
            for(auto& 命:读.逐项.at(0)){
                auto* 字=命.全项 ? std::get_if<字段关系>(&*命.全项) : nullptr;
                if(!字 || 字->编码!=命.编码 || 字->键!=特.键_[2] || 字->内容!=字段内容{属[1]})return 拒();
                候.push_back(字->宿主);
                求.项.emplace_back(读取项{邻接项{字->宿主,方向::入向,边类::父子}});
            }
            if(!候.empty() && !取保护(库_,求,读,组,回))return;
            for(std::size_t i=0;i<候.size();++i){
                auto* 边=条文内部::取边(读.逐项.at(i),回);
                if(!边)return;
                if(边->角色!=特征结构内部::持有角色 || 边->目标!=候[i])return 拒();
                auto 宿=边->源;
                读取请求 局;
                局.项={读取项{邻接项{宿,方向::出向,边类::父子,特征结构内部::持有角色}}};
                读取结果 行;
                std::map<稳定码,重构_特征身份> 持;
                if(!取保护(库_,局,行,组,回) || !特.核持有组(宿,行.逐项.at(0),持,组,回))return;
                if(!持.contains(属[1]) || 持.at(属[1]).编码!=候[i])return 拒();
                if(持.contains(属[0]))return 拒(判::重复);
            }
            for(std::size_t i=0;i<属.size();++i)
                if(!型.增实例引用(库_,属[i],次[i],组,回))return;
            auto 时=条文内部::创建时间();
            if(时<=0)return 拒(判::内部不一致);
            const 本片位置 场{组.项.size()};
            组.项.emplace_back(变化项{新节点{端点{根},3}});
            组.项.emplace_back(变化项{新字段{场,景.键_[3],端点{景.键_[4]}}});
            组.项.emplace_back(变化项{新字段{场,键_[0],端点{键_[1]}}});
            const 本片位置 窗{组.项.size()};
            组.项.emplace_back(变化项{新节点{}});
            组.项.emplace_back(变化项{新字段{窗,键_[0],端点{键_[1]}}});
            const 本片位置 人{组.项.size()};
            组.项.emplace_back(变化项{新节点{}});
            if(!同组建立(组,人,回))return;
            for(auto 点:{窗,人})组.项.emplace_back(变化项{新字段{场,景.成员键_[0],端点{点}}});
            std::array<端点,9> 持;
            std::array<std::size_t,9> 状态位{};
            for(std::size_t i=0;i<属.size();++i){
                const 本片位置 F{组.项.size()};
                持[i]=F;
                if(i<2 || i==3 || i==5){
                    std::optional<稳定码> 准;
                    if(i<2)准=首值[i];
                    if(!特.参加文本首值(i<2 ? 场 : 窗,属[i],准,组,回))return;
                    if(!准)continue;
                }else{
                    特.参加未知(窗,属[i],组);
                    if(i<6)特.参加数值首值(F,0,组);
                    else 特.参加首次命中(F,首值[i],组);
                }
                状态位[i]=组.项.size();
                if(i==2 || i==4)态.参加数值首态(场,F,0,时,组);
                else 态.参加首次(场,F,首值[i],时,组);
            }
            端点 场专{},窗专{};
            if(!概念_.持有专属(场,std::span{持}.first(2),组成键_,场专,组,回) ||
               !概念_.持有专属(窗,std::span{持}.subspan(2),组成键_,窗专,组,回))return;
            回.步骤=步::发布;
            auto 数=组.项.size();
            if(!核发表(库_.发布({std::move(组)}),数,回))return;
            回.步骤=步::独读;
            auto& 映=回.发表->映射;
            auto 后=按场景读取外设窗口(服务,值,映.at(场.序位).编码);
            回.底座=std::move(后.底座);
            if(!后.信息){失败(回,后.状态);return;}
            const auto& 实=*后.信息;
            if(实.来源!=*来源 || 实.窗口!=映.at(窗.序位).编码 || 实.本窗对端!=映.at(人.序位).编码){
                失败(回,判::前提变化);return;
            }
            for(std::size_t i=0;i<持.size();++i){
                const auto& 行=实.特征[i];
                const auto& 史=行.值史;
                bool 匹配=史.当前.特征.编码==映.at(std::get<本片位置>(持[i]).序位).编码 &&
                    史.当前.所属特征概念==属[i];
                if(!状态位[i])匹配=匹配 && 史.实例全域 && !史.当前.当前值 && 史.历史.empty() && !史.标准 && 行.状态组.empty();
                else {
                    重构_准确值载体 准{首值[i]};
                    if(i==2 || i==4)准=std::int64_t{0};
                    匹配=匹配 && 史.当前.当前值==准 && 史.标准==准 && 史.历史.size()==1 &&
                        史.历史.front().值==准 && 史.历史.front().次数==1 && 行.状态组.size()==1 &&
                        行.状态组.front().状态.编码==映.at(状态位[i]).编码 && 行.状态组.front().实例绝对UTC纳秒==时;
                }
                if(!匹配){失败(回,判::前提变化);return;}
            }
            回.信息=std::move(后.信息);回.步骤=步::交付;回.状态=判::新建;return;
        }

        回.步骤=步::核验;
        重构_外设窗口 实{};
        实.场景=C;
        求.项={读取项{宿主字段项{C,景.成员键_[0]}}};
        if(!取保护(库_,求,读,组,回))return;
        if(读.逐项.at(0).size()!=2)return 拒(判::引用冲突);
        std::set<稳定码> 成员;
        for(const auto& 命:读.逐项[0]){
            auto* 字=命.全项 ? std::get_if<字段关系>(&*命.全项) : nullptr;
            auto* 指=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if(!指 || 字->编码!=命.编码 || 字->宿主!=C || 字->键!=景.成员键_[0] ||
                *指==C || *指==稳定码{} || !成员.insert(*指).second)return 拒();
        }
        std::array<bool,9> 已见{};
        auto 核宿=[&](稳定码 主,bool 场)->bool{
            if(!场 && !景.核外设路径(根,C,主,组,回))return false;
            读取请求 查;
            取证(查,主,true);
            读取结果 取;
            if(!取保护(库_,查,取,组,回))return false;
            稳定码 EC{};
            if(!核子身份(取,0,主,EC,回))return false;
            const auto& 持有=取.逐项.at(1);
            if(!场 && 持有.empty()){
                if(实.本窗对端!=稳定码{}){拒(判::重复);return false;}
                实.本窗对端=主;return true;
            }
            if(持有.size()!=(场 ? 2u : 7u) || (!场 && 实.窗口!=稳定码{})){拒(判::引用冲突);return false;}
            if(!场)实.窗口=主;
            std::map<稳定码,重构_特征身份> 依属;
            if(!特.核持有组(主,持有,依属,组,回))return false;
            std::vector<端点> 全;
            for(auto& [所属,F]:依属){
                全.emplace_back(F.编码);
                稳定码 型根{};
                if(!型.追溯所属(所属,型根,组,回))return false;
                auto i=static_cast<std::size_t>(std::find(FT.begin(),FT.end(),型根)-FT.begin());
                if(i==FT.size() || (i<2)!=场 || 已见[i]){拒(判::引用冲突);return false;}
                已见[i]=true;
                std::vector<重构_值史投影> 史;
                const std::array 序{F};
                if(!特.核值史组(型,值,序,史,组,回,场 ? &实.来源[i] : nullptr))return false;
                auto& 行=实.特征[i];
                行.值史=std::move(史.at(0));
                const auto& 投=行.值史;
                if(投.类型根!=型根 || 投.当前.持有者!=主 || 投.当前.所属特征概念!=所属 ||
                    (场 && (实.来源[i].empty() || 投.历史.size()!=1 || 投.标准!=投.当前.当前值))){
                    拒();return false;
                }
                if(!态.取直属状态(F.编码,行.状态组,组,回))return false;
                if(行.状态组.empty()){
                    if((i!=3 && i!=5) || !投.实例全域 || 投.当前.当前值 || !投.历史.empty() || 投.标准){
                        拒(判::材料缺失);return false;
                    }
                    continue;
                }
                std::sort(行.状态组.begin(),行.状态组.end(),[](auto& a,auto& b){return a.实例绝对UTC纳秒<b.实例绝对UTC纳秒;});
                std::int64_t 上次{};
                for(auto& 固:行.状态组){
                    if(固.发生场景!=C || 固.特征.编码!=F.编码 || 固.实例绝对UTC纳秒<=上次 || 固.引用计数<1){
                        拒();return false;
                    }
                    上次=固.实例绝对UTC纳秒;
                    if(固.固定值 && std::none_of(投.历史.begin(),投.历史.end(),[&](auto& 项){return 项.值==*固.固定值;})){
                        拒();return false;
                    }
                }
                if(行.状态组.back().固定值!=投.当前.当前值 || (场 && 行.状态组.size()!=1)){
                    拒(判::引用冲突);return false;
                }
            }
            端点 专{EC};
            return 概念_.持有专属(主,全,组成键_,专,组,回);
        };
        if(!核宿(C,true))return;
        for(auto 点:成员)if(!核宿(点,false))return;
        if(实.窗口==稳定码{} || 实.本窗对端==稳定码{} || std::find(已见.begin(),已见.end(),false)!=已见.end())
            return 拒(判::材料缺失);
        if(!联 && !同根复核(库_,组,回))return;
        回.信息.emplace(std::move(实));回.状态=判::已读;回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_存在类::核内窗参与(const 重构_组成服务& 服务,const 重构_外设窗口& 页,
    const 重构_内窗参与& 内,bool 需关注,变化组& 组,重构_结构回执& 回) const {
    using 类=重构_非标量来源;
    using 判定=重构_结构结论;
    auto 拒=[&](判定 因=判定::引用冲突){回.状态=因;return false;};
    std::set<稳定码> 身份{内.场景,内.窗口副本,内.本窗对端,内.自我,页.场景,页.窗口,页.本窗对端};
    if(身份.size()!=7 || 身份.contains(稳定码{}))return 拒();
    const auto& 特=服务.特征;
    const auto 成员=服务.场景.成员键_[0];
    constexpr std::array 名{"HY-Ego/7130/唯一自我/v1","HY-Ego/7150/单例目标字段/v1","HY-Ego/4202/临时交互自我字段/v1"};
    std::array<稳定码,3> 键{};
    答 定;
    if(!初始化键(库_,重构_引导方式::原库重开,名,键,定)){回=std::move(定);return false;}
    读取请求 求;
    求.项={标记项(名[0]),标记项(名[1]),读取项{宿主字段项{键[0],键[1]}},
        读取项{目标引用项{内.窗口副本,成员}},读取项{目标引用项{内.本窗对端,成员}},
        读取项{邻接项{内.场景,方向::入向,边类::父子,3}},读取项{邻接项{内.自我,方向::入向,边类::父子,3}},
        标记项(名[2]),读取项{宿主字段项{内.场景,键[2]}}};
    读取结果 读;
    if(!取保护(库_,求,读,组,回))return false;
    for(std::size_t i=0;i<2;++i)if(!正确标记(读.逐项.at(i),名[i],键[i],回))return false;
    if(!正确标记(读.逐项.at(7),名[2],键[2],回) ||
       !核引用(读.逐项.at(8),内.场景,键[2],内.自我,回) ||
       !核引用(读.逐项.at(2),键[0],键[1],内.自我,回) ||
       !核引用(读.逐项.at(3),内.场景,成员,内.窗口副本,回) ||
       !核引用(读.逐项.at(4),内.场景,成员,内.本窗对端,回))return false;
    auto* 场父=条文内部::取边(读.逐项.at(5),回);
    if(!场父)return false;
    auto* 我父=条文内部::取边(读.逐项.at(6),回);
    if(!我父)return false;
    if(场父->源!=我父->源 || 身份.contains(场父->源) || 场父->源==稳定码{} ||
       场父->目标!=内.场景 || 我父->目标!=内.自我)return 拒();
    auto 核=[&](稳定码 主,类 项,稳定码 目标){
        auto 型=服务.类型.取非标量(项,false,&组);
        if(!型.信息){词条内部::交付概念失败(型,回);return false;}
        读取请求 查{{读取项{邻接项{主,方向::出向,边类::父子,特征结构内部::持有角色}}}};
        读取结果 集;
        std::map<稳定码,重构_特征身份> 持;
        if(!取保护(库_,查,集,组,回) || !特.核持有组(主,集.逐项.at(0),持,组,回))return false;
        auto 位=持.find(型.信息->身份.编码);
        if(位==持.end())return 拒(判定::材料缺失);
        std::vector<重构_特征类::值史行> 行;
        if(!特.取值史(std::array{位->second},行,组,回))return false;
        const auto& 实=行.at(0).实.当前;
        if(实.持有者!=主 || 实.特征.编码!=位->second.编码 || !实.当前值 ||
           *实.当前值!=重构_准确值载体{目标})return 拒(判定::前提变化);
        std::vector<重构_固定投影> 态;
        if(!服务.状态.取直属状态(位->second.编码,态,组,回))return false;
        const 重构_固定投影* 末=nullptr;
        std::set<std::int64_t> 时间;
        for(const auto& S:态){
            if(S.特征.编码!=位->second.编码 || S.引用计数<=0 || S.实例绝对UTC纳秒<=0)return 拒();
            if(!时间.insert(S.实例绝对UTC纳秒).second)return 拒(判定::重复);
            if(!末 || 末->实例绝对UTC纳秒<S.实例绝对UTC纳秒)末=&S;
        }
        if(!末 || 末->固定值!=实.当前值)return 拒(判定::材料缺失);
        return true;
    };
    return 核(内.场景,类::外设场景标识,页.场景) && 核(内.窗口副本,类::外设存在标识,页.窗口) &&
        核(内.场景,类::参与交互者,内.本窗对端) && (!需关注 || 核(内.自我,类::关注交互场景,内.场景));
}
}

#include "结构.窗口消息.h"
namespace 海中鱼巣 {
重构_内窗结果 重构_存在类::办理内窗(const 重构_窗口出站环境& 环,const 重构_交互确认& 原,
    稳定码 我,bool 采用,变化组 组) const noexcept {
    return 受理<重构_内窗结果>([&](重构_内窗结果& 回){
        using 类=重构_非标量来源;
        auto 拒=[&](判 因=判::引用冲突){回.状态=因;};
        if(!组.项.empty() || &环.存在!=this || 环.消息.库_!=&库_ || 我==稳定码{} ||
           原.确认==稳定码{} || !组成就绪_)return 拒(判::输入非法);
        const auto& 页=环.页;
        const auto& 景=环.服务.场景;
        const auto& 特=环.服务.特征;
        const auto& 型=环.服务.类型;
        const auto& 态=环.服务.状态;
        const auto 参与键=环.消息.键_[33];
        回.步骤=步::定位;
        auto 证=环.消息.办理交互确认(*this,环.服务,环.值,页,std::nullopt,&组);
        if(!证.信息){static_cast<答&>(回)=std::move(证);return;}
        if(*证.信息!=原)return 拒(判::前提变化);
        读取请求 求{{读取项{邻接项{我,方向::入向,边类::父子}}}};
        读取结果 读;
        if(!取保护(库_,求,读,组,回))return;
        auto* 边=条文内部::取边(读.逐项.at(0),回);
        if(!边)return;
        const auto 父=边->源;
        if(父==稳定码{} || 边->目标!=我 || 边->角色!=3)return 拒();
        auto 类别=型.取先天类别(重构_先天存在类目::临时交互场景,false,&组);
        if(!类别.信息){static_cast<答&>(回)=std::move(类别);return;}
        const auto 上位=类别.信息->概念.编码;
        std::array<稳定码,3> FT{};
        std::array<std::int64_t,3> 次{};
        constexpr std::array 类组{类::外设场景标识,类::外设存在标识,类::参与交互者};
        for(std::size_t i=0;i<类组.size();++i){
            auto 定=型.取非标量(类组[i],false,&组);
            if(!定.信息){词条内部::交付概念失败(定,回);return;}
            FT[i]=定.信息->身份.编码;次[i]=定.信息->引用实例数;
        }
        if(上位==稳定码{} || 类别.信息->条件.编码!=FT[2] || std::set<稳定码>(FT.begin(),FT.end()).size()!=3)return 拒();
        // 两个定向反查均以原目标及指定 FT 为限。不能按公开会话或姓名合并对端。
        const std::array 外{页.场景,页.窗口};
        std::array<稳定码,2> 宿{};
        for(std::size_t i=0;i<外.size();++i){
            读取项 范围{目标引用项{外[i],特.键_[3]},{{特.键_[2],字段内容{FT[i]}}}};
            if(!取保护(库_,读取请求{{范围}},读,组,回))return;
            const auto& 列=读.逐项.at(0);
            if(列.empty()){
                if(采用)std::get<集合要求>(组.前提.back()).最终唯一=true;
                continue;
            }
            if(列.size()!=1)return 拒(判::重复);
            auto* 字=列.front().全项 ? std::get_if<字段关系>(&*列.front().全项) : nullptr;
            if(!字 || 字->编码!=列.front().编码 || 字->内容!=字段内容{外[i]} || 字->键!=特.键_[3])return 拒();
            const auto F=字->宿主;
            求.项={读取项{邻接项{F,方向::入向,边类::父子}}};
            if(!取保护(库_,求,读,组,回))return;
            auto* 持=条文内部::取边(读.逐项.at(0),回);
            if(!持)return;
            if(持->目标!=F || 持->源==稳定码{} || 持->角色!=特征结构内部::持有角色)return 拒();
            宿[i]=持->源;
        }
        if((宿[0]==稳定码{})!=(宿[1]==稳定码{}))return 拒(判::损坏);
        if(宿[0]==稳定码{}){
            if(!采用){if(同根复核(库_,组,回))回.状态=判::未找到;return;}
            const auto 时=条文内部::创建时间();
            if(时<=0 || 时<原.确认UTC纳秒)return 拒(判::前提变化);
            for(std::size_t i=0;i<FT.size();++i)if(!型.增实例引用(库_,FT[i],次[i],组,回))return;
            const 本片位置 场{组.项.size()};
            if(!景.参加内窗组织(父,我,参与键,场,组,回))return;
            组.项.emplace_back(变化项{新字段{场,键_[0],端点{键_[1]}}});
            const 本片位置 窗{组.项.size()};
            组.项.emplace_back(变化项{新节点{}});
            组.项.emplace_back(变化项{新字段{窗,键_[0],端点{键_[1]}}});
            const 本片位置 人{组.项.size()};
            组.项.emplace_back(变化项{新节点{}});
            if(!同组建立(组,人,回))return;
            for(auto 点:{窗,人})组.项.emplace_back(变化项{新字段{场,景.成员键_[0],端点{点}}});
            const std::array<端点,3> 原值{页.场景,页.窗口,人};
            std::array<端点,3> 持{};
            for(std::size_t i=0;i<FT.size();++i){
                持[i]=本片位置{组.项.size()};
                特.参加未知(i==1 ? 窗 : 场,FT[i],组);
                特.参加首次命中(持[i],原值[i],组);
                态.参加首次(场,持[i],原值[i],时,组);
            }
            端点 场专{},窗专{};
            if(!概念_.持有专属(场,std::array{持[0],持[2]},组成键_,场专,组,回,上位) ||
               !概念_.持有专属(窗,std::array{持[1]},组成键_,窗专,组,回))return;
            if(!定键内部::准备发表(组,回))return;
            回.步骤=步::发布;
            const auto 数=组.项.size();
            if(!核发表(库_.发布({std::move(组)}),数,回))return;
            回.步骤=步::独读;
            const auto& 映=回.发表->映射;
            auto 后=办理内窗(环,原,我,false,{});
            回.底座=std::move(后.底座);
            if(!后.信息){失败(回,后.状态);return;}
            if(后.信息->场景!=映.at(场.序位).编码 || 后.信息->窗口副本!=映.at(窗.序位).编码 ||
               后.信息->本窗对端!=映.at(人.序位).编码){失败(回,判::前提变化);return;}
            回.信息=后.信息;回.状态=判::新建;回.步骤=步::交付;return;
        }
        回.步骤=步::核验;
        if(!景.参加内窗组织(父,我,参与键,宿[0],组,回))return;
        重构_内窗参与 内{宿[0],宿[1],我,{}};
        for(std::size_t i=0;i<宿.size();++i){
            读取请求 查;取证(查,宿[i],true);
            if(!取保护(库_,查,读,组,回))return;
            稳定码 专{};
            if(!核子身份(读,0,宿[i],专,回))return;
            std::map<稳定码,重构_特征身份> 持;
            if(!特.核持有组(宿[i],读.逐项.at(1),持,组,回))return;
            if(!持.contains(FT[i]) || (!i && !持.contains(FT[2])))return 拒(判::材料缺失);
            std::vector<端点> 全;
            for(const auto& 项:持)全.emplace_back(项.second.编码);
            端点 专码{专};
            if(!概念_.持有专属(宿[i],全,组成键_,专码,组,回,i ? 稳定码{} : 上位))return;
            if(!i){
                求.项={读取项{宿主字段项{持.at(FT[2]).编码,特.键_[3]}}};
                if(!取保护(库_,求,读,组,回))return;
                auto* 字=定键内部::单字段(读.逐项.at(0),持.at(FT[2]).编码,特.键_[3],回);
                if(!字)return;
                auto* 人=std::get_if<稳定码>(&字->内容);
                if(!人)return 拒();
                内.本窗对端=*人;
            }
        }
        读取请求 人证;取证(人证,内.本窗对端,true);
        稳定码 人专{};
        if(!取保护(库_,人证,读,组,回) || !核子身份(读,0,内.本窗对端,人专,回) ||
           !核内窗参与(环.服务,页,内,false,组,回) || !同根复核(库_,组,回))return;
        回.信息=内;回.状态=采用 ? 判::复用 : 判::已读;回.步骤=步::交付;
    });
}
}
namespace 海中鱼巣 {
// 仅接受语言所有者已核同的本次说话者，直接分支不以单成员集合代替。
bool 重构_存在类::参加说话者指代(const 重构_组成服务& 服,const 重构_特征值类& 值,端点 场,
    端点& 指,稳定码 目标,稳定码 名键,稳定码 词,变化组& 组,答& 回) const {
    const auto& 特=服.特征;
    const auto& 态=服.状态;
    const auto& 型=服.类型;
    const auto& 景=服.场景;
    auto 拒=[&](判 因){回.状态=因;return false;};
    if(!核文本服务(服,值,false,回))return false;
    if(目标==稳定码{} || 词==稳定码{} || 名键==稳定码{})return 拒(判::材料缺失);
    auto 类=型.取非标量(重构_非标量来源::指代关系,false,&组);
    if(!类.信息){词条内部::交付概念失败(类,回);return false;}
    auto& 实=*类.信息;
    if(实.材料!=重构_特征材料::信息节点引用 || 实.比较!=重构_特征比较::信息引用身份精确 ||
        !std::holds_alternative<重构_信息对象引用域>(实.值域))return 拒(判::引用冲突);
    auto FT=实.身份.编码;
    读取请求 求;
    for(std::size_t i=0;i<3;++i)求.项.push_back(标记项(组成名[i]));
    读取结果 读;
    if(!取保护(库_,求,读,组,回))return false;
    for(std::size_t i=0;i<3;++i)if(!正确标记(读.逐项[i],组成名[i],组成键_[i],回))return false;
    端点 专{};
    if(std::holds_alternative<本片位置>(场)){
        if(!型.增实例引用(库_,FT,实.引用实例数,组,回))return false;
        const 本片位置 E{组.项.size()};
        指=E;
        组.项.emplace_back(变化项{新节点{}});
        组.项.emplace_back(变化项{新字段{E,键_[0],端点{键_[1]}}});
        组.项.emplace_back(变化项{新字段{场,景.成员键_[0],端点{E}}});
        const 本片位置 F{组.项.size()};
        特.参加未知(E,FT,组);
        组.项.emplace_back(变化项{新字段{F,名键,端点{词}}});
        特.参加首次命中(F,目标,组);
        const auto 时=条文内部::创建时间();
        if(时<=0)return 拒(判::资源失败);
        态.参加首次(场,F,目标,时,组);
        const std::array 持{端点{F}};
        return 概念_.持有专属(E,持,组成键_,专,组,回);
    }
    const auto E=std::get<稳定码>(指);
    const auto 景码=std::get<稳定码>(场);
    if(E==稳定码{} || E==目标 || E==景码 || 实.引用实例数<1)return 拒(判::损坏);
    if(!景.核直接工作成员(景码,E,组,回))return false;
    求.项={读取项{邻接项{E,方向::出向,边类::父子,特征结构内部::持有角色}}};
    std::map<稳定码,重构_特征身份> 持有;
    if(!取保护(库_,求,读,组,回) || !特.核持有组(E,读.逐项[0],持有,组,回))return false;
    if(持有.size()!=1 || !持有.contains(FT))return 拒(判::引用冲突);
    const auto F=持有.at(FT);
    稳定码 EC{};
    求.项.clear();
    取证(求,E,true);
    if(!取保护(库_,求,读,组,回) || !核子身份(读,0,E,EC,回))return false;
    if(读.逐项.at(1).size()!=1)return 拒(判::引用冲突);
    专=EC;
    const std::array 持{端点{F.编码}};
    if(!概念_.持有专属(E,持,组成键_,专,组,回))return false;
    求.项={读取项{宿主字段项{F.编码,名键}}};
    if(!取保护(库_,求,读,组,回) || !核引用(读.逐项[0],F.编码,名键,词,回))return false;
    std::vector<重构_特征类::值史行> 行;
    if(!特.取值史({&F,1},行,组,回))return false;
    const auto& 史=行.at(0).实;
    const 重构_准确值载体 应{目标};
    if(史.当前.持有者!=E || 史.当前.所属特征概念!=FT || 史.当前.当前值!=应 ||
       史.标准!=应 || 史.历史.size()!=1 || 史.历史[0].值!=应 || 史.历史[0].次数!=1)return 拒(判::引用冲突);
    std::vector<重构_固定投影> 态组;
    if(!态.取直属状态(F.编码,态组,组,回))return false;
    if(态组.size()!=1 || 态组[0].固定值!=应 || 态组[0].发生场景!=景码 ||
       态组[0].特征.编码!=F.编码 || 态组[0].实例绝对UTC纳秒<=0 ||
       态组[0].首次形成UTC纳秒!=态组[0].实例绝对UTC纳秒)return 拒(判::损坏);
    return true;
}
}
