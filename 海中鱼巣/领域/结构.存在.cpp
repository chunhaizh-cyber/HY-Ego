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
// 公开会话与窗口键是 C 的两个正式 F。首建以窗口键 FC 的反向持有范围防并发重复。
重构_外设窗口结果 重构_存在类::办理外设窗口(const 重构_组成服务& 服务,const 重构_特征值类& 值,
    稳定码 C,const std::array<std::string,2>* 来源,重构_特征值类* 写,变化组* 联) const noexcept {
    return 受理<重构_外设窗口结果>([&](重构_外设窗口结果& 回){
        auto 拒=[&](判 因=判::损坏){回.状态=因;};
        if(C==稳定码{} || 来源 || 写)return 拒(判::输入非法);
        if(!核文本服务(服务,值,false,回))return;
        const auto& 景=服务.场景;
        const auto& 型=服务.类型;
        const auto& 特=服务.特征;
        const auto& 态=服务.状态;
        std::array<稳定码,9> FT{};
        变化组 局;
        auto& 组=联 ? *联 : 局;
        回.步骤=步::定位;
        auto 世界=景.查询外设根();
        if(!世界.信息){static_cast<答&>(回)=std::move(static_cast<答&>(世界));return;}
        const auto 根=世界.信息->场景.编码;
        if(C==根)return 拒(判::非本类);
        if(!景.核外设路径(根,C,{},组,回))return;
        if(!型.取窗口类型(FT,nullptr,nullptr,组,回))return;
        读取请求 求;
        for(auto 文:标记)求.项.push_back(标记项(文));
        for(std::size_t i=0;i<3;++i)求.项.push_back(标记项(组成名[i]));
        读取结果 读;
        if(!取保护(库_,求,读,组,回))return;
        for(std::size_t i=0;i<标记.size();++i)
            if(!正确标记(读.逐项.at(i),标记[i],键_[i],回))return;
        for(std::size_t i=0;i<3;++i)
            if(!正确标记(读.逐项.at(i+标记.size()),组成名[i],组成键_[i],回))return;


        回.步骤=步::核验;
        重构_外设窗口 实{};
        实.场景=C;
        求.项={景.直属成员项(C)};
        if(!取保护(库_,求,读,组,回))return;
        if(读.逐项.at(0).size()!=2)return 拒(判::引用冲突);
        std::set<稳定码> 成员;
        for(const auto& 命:读.逐项[0]){
            稳定码 人{};
            if(!景.核成员行(命,C,人) || !成员.insert(人).second)return 拒();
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
    const auto& 归属=服务.场景;
    constexpr std::array 名{"HY-Ego/7130/唯一自我/v1","HY-Ego/7150/单例目标字段/v1","HY-Ego/4202/临时交互自我字段/v1"};
    std::array<稳定码,3> 键{};
    答 定;
    if(!初始化键(库_,重构_引导方式::原库重开,名,键,定)){回=std::move(定);return false;}
    读取请求 求;
    求.项={标记项(名[0]),标记项(名[1]),读取项{宿主字段项{键[0],键[1]}},
        归属.反查成员项(内.窗口副本),归属.反查成员项(内.本窗对端),
        读取项{邻接项{内.场景,方向::入向,边类::父子,3}},读取项{邻接项{内.自我,方向::入向,边类::父子,3}},
        标记项(名[2]),读取项{宿主字段项{内.场景,键[2]}}};
    读取结果 读;
    if(!取保护(库_,求,读,组,回))return false;
    for(std::size_t i=0;i<2;++i)if(!正确标记(读.逐项.at(i),名[i],键[i],回))return false;
    if(!正确标记(读.逐项.at(7),名[2],键[2],回) ||
       !核引用(读.逐项.at(8),内.场景,键[2],内.自我,回) ||
       !核引用(读.逐项.at(2),键[0],键[1],内.自我,回) ||
       !归属.核成员反向(读.逐项.at(3),内.场景,内.窗口副本,回) ||
       !归属.核成员反向(读.逐项.at(4),内.场景,内.本窗对端,回))return false;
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

namespace 海中鱼巣 {
// 仅接受语言所有者已核同的本次说话者，直接分支不以单成员集合代替。
bool 重构_存在类::核指代归属(变化组& 组,答& 回) const {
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
