#include "结构.复合参与.h"
#include "结构.颜色参与.h"
#include "结构.方法登记.h"
#include "结构.不可变材料.h"
#include "结构.特征.h"
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*, 7> 标记{类型标记, "HY-Ego/4110/实例特征节点类型/v1",
    "HY-Ego/4110/所属特征概念字段/v1", "HY-Ego/4110/当前值字段/v1",
    "HY-Ego/1130/标准值/v1", "HY-Ego/1130/历史准确值/v1", "HY-Ego/1130/命中次数/v1"};
}

namespace 特征结构内部 {
bool 提取准确值(const std::vector<命中>& 组, const 稳定码& 点, const 稳定码& 键,
    std::optional<重构_准确值载体>& 值, 答& 回) {
    值.reset();
    if (组.empty()) return true;
    const auto* 字 = 单字段(组, 点, 键, 回);
    if (!字) return false;
    if (auto* 码 = std::get_if<稳定码>(&字->内容)) {
        if (*码 != 稳定码{}) { 值.emplace(*码); return true; }
    } else if (auto* 直 = std::get_if<直接值>(&字->内容)) {
        if (auto* 数 = std::get_if<std::int64_t>(直)) { 值.emplace(*数); return true; }
    }
    回.状态 = 判::损坏;
    return false;
}
} // namespace 特征结构内部

答 重构_特征类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = 实例域就绪_ = false;
    return 受理<答>([&](答& 回) { 就绪_ = 初始化键(库_, 方式, 标记, 键_, 回); });
}

重构_当前结果 重构_特征类::读取当前投影(重构_特征身份 身份) const noexcept {
    return 受理<重构_当前结果>([&](重构_当前结果& 回) {
        auto 组 = 读取当前组({&身份,1});
        static_cast<答&>(回) = std::move(static_cast<答&>(组));
        if (组.信息) 回.信息 = 组.信息->at(0);
    });
}

重构_当前组结果 重构_特征类::读取当前组(std::span<const 重构_特征身份> 身份组) const noexcept {
    return 投影组(身份组,nullptr);
}

// 独读一次取得当前栏。跨类型组合先取全部持有和概念身份，完成定位后只取命中项的当前栏。
重构_当前组结果 重构_特征类::投影组(std::span<const 重构_特征身份> 身份组,变化组* 延取当前) const noexcept {
    using namespace 特征结构内部;
    return 受理<重构_当前组结果>([&](重构_当前组结果& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        读取请求 求;
        std::set<稳定码> 已见;
        for (auto& 身份 : 身份组) {
            const auto 点 = 身份.编码;
            if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
            if (!已见.insert(点).second) { 回.状态 = 判::重复; return; }
            求.项.push_back(读取项{按码项{种类::节点, 点}});
            求.项.push_back(读取项{宿主字段项{点, 键_[0]}});
            求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
            求.项.push_back(读取项{宿主字段项{点, 键_[2]}});
            if (!延取当前) 求.项.push_back(读取项{宿主字段项{点, 键_[3]}});
        }
        回.步骤 = 步::定位;
        读取结果 全, 读;
        if (!求.项.empty()) {
            if (延取当前) {
                if (!取保护(库_,求,全,*延取当前,回)) return;
            } else if (!取(库_,求,全,回)) return;
        }
        回.步骤 = 步::核验;
        std::vector<重构_当前投影> 输出;
        输出.reserve(身份组.size());
        读.逐项.resize(延取当前 ? 4 : 5);
        std::size_t 位 = 0;
        for (const auto& 身份 : 身份组) {
            const auto 点 = 身份.编码;
            for (auto& 项 : 读.逐项) 项 = std::move(全.逐项.at(位++));
            if (!核类型(读, 点, 键_[0], 键_[1], 回)) return;
            const auto& 组 = 读.逐项[2];
            if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return; }
            auto* 边 = 组[0].全项 ? std::get_if<外部关系>(&*组[0].全项) : nullptr;
            if (!边 || 边->类型 != 边类::父子 || 边->角色 != 持有角色 || 边->目标 != 点
                || 边->源 == 点 || 边->源 == 稳定码{} || 边->编码 == 稳定码{} || 边->编码 != 组[0].编码) {
                回.状态 = 判::损坏;
                return;
            }
            auto* 字 = 单字段(读.逐项[3], 点, 键_[2], 回);
            if (!字) return;
            auto* 类 = std::get_if<稳定码>(&字->内容);
            if (!类 || *类 == 稳定码{} || *类 == 点) { 回.状态 = 判::损坏; return; }
            重构_当前投影 实{身份, 边->源, 边->编码, *类, {}};
            if (!延取当前 && !提取准确值(读.逐项[4], 点, 键_[3], 实.当前值, 回)) return;
            输出.push_back(实);
        }
        回.信息 = std::move(输出);
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_特征类::补当前组(std::span<重构_当前投影> 项组, 变化组& 组, 答& 回) const {
    if (项组.empty()) return true;
    读取请求 求;
    for (const auto& 项:项组) 求.项.push_back(读取项{宿主字段项{项.特征.编码,键_[3]}});
    读取结果 读;
    if (!取保护(库_,求,读,组,回)) return false;
    for (std::size_t i=0;i<项组.size();++i) {
        auto& 项=项组[i];
        if (!特征结构内部::提取准确值(读.逐项[i],项.特征.编码,键_[3],项.当前值,回)) return false;
    }
    return true;
}

重构_标量当前组结果 重构_特征类::按持有者读取标量当前组(const 重构_特征概念类& 类型,
    稳定码 主, std::span<const 重构_概念身份> 根组) const noexcept {
    return 取受保护标量(类型,主,根组,nullptr);
}
重构_标量当前组结果 重构_特征类::取受保护标量(const 重构_特征概念类& 类型,
    稳定码 主,std::span<const 重构_概念身份> 根组,变化组* 联) const noexcept {
    return 受理<重构_标量当前组结果>([&](重构_标量当前组结果& 回) {
        if (!就绪_ || !类型.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!类型.同库(库_) || 主 == 稳定码{}) { 回.状态 = 判::输入非法; return; }
        变化组 组;
        auto 核同=[&](){
            if(联){
                联->前提.insert(联->前提.end(),组.前提.begin(),组.前提.end());
                return 同根复核(库_,*联,回);
            }
            return 同根复核(库_,组,回);
        };
        std::map<稳定码, std::size_t> 所求;
        std::vector<重构_先天类型信息> 定义;
        回.步骤 = 步::定位;
        for (const auto& 根 : 根组) {
            if (!所求.emplace(根.编码, 定义.size()).second) { 回.状态 = 判::重复; return; }
            auto 定 = 类型.按码取标量(根, &组);
            if (!定.信息) { 词条内部::交付概念失败(定, 回); return; }
            定义.push_back(*定.信息);
        }
        if (定义.empty()) { 回.信息.emplace(); 回.状态 = 判::已读; 回.步骤 = 步::交付; return; }
        读取请求 求;
        求.项 = {读取项{按码项{种类::节点, 主}},
            读取项{邻接项{主, 方向::出向, 边类::父子, 特征结构内部::持有角色}}};
        读取结果 读;
        if (!取保护(库_, 求, 读, 组, 回)) return;
        const auto& 行 = 读.逐项[1];
        if (读.逐项.at(0).size()!=1 || 读.逐项.at(0).front().编码!=主) { 回.状态=判::引用冲突; return; }
        if (行.empty()) {
            if (核同()) { 回.未持有=根组.front(); 回.状态=判::未找到; }
            return;
        }
        std::map<稳定码, 重构_特征身份> 直属;
        if (!核持有组(主, 行, 直属, 组, 回)) return;
        std::map<稳定码, 稳定码> 父边;
        for (const auto& 项 : 行) {
            const auto& 边 = std::get<外部关系>(*项.全项);
            if (边.编码 == 稳定码{} || !父边.emplace(边.目标, 边.编码).second) { 回.状态 = 判::损坏; return; }
        }
        std::vector<重构_标量当前> 输出(定义.size());
        for (const auto& [所属, 身份] : 直属) {
            auto 根 = 所属;
            if (!所求.contains(根) && !类型.追溯所属(所属, 根, 组, 回)) return;
            auto 位 = 所求.find(根);
            if (位 == 所求.end()) continue;
            auto& 项 = 输出[位->second];
            if (项.当前.特征.编码 != 稳定码{}) { 回.状态 = 判::重复; return; }
            项.类型根 = {根};
            项.当前 = {身份, 主, 父边.at(身份.编码), 所属, {}};
        }
        // 先确认类型中的唯一实例，再按原请求顺序只补取命中的当前栏。
        求.项.clear();
        for (size_t i=0;i<输出.size();++i) {
            const auto& 项=输出[i];
            if (项.当前.特征.编码 == 稳定码{}) {
                if (核同()) { 回.未持有=根组[i]; 回.状态 = 判::未找到; }
                return;
            }
            求.项.push_back(读取项{宿主字段项{项.当前.特征.编码, 键_[3]}});
        }
        if (!取保护(库_, 求, 读, 组, 回)) return;
        回.步骤 = 步::核验;
        for (std::size_t i = 0; i < 输出.size(); ++i) {
            auto& 项 = 输出[i].当前;
            if (!特征结构内部::提取准确值(读.逐项[i], 项.特征.编码, 键_[3], 项.当前值, 回)) return;
            if (!项.当前值) continue;
            auto* 数 = std::get_if<std::int64_t>(&*项.当前值);
            if (!数 || *数 < 定义[i].下界 || *数 > 定义[i].上界) { 回.状态 = 判::损坏; return; }
        }
        if (!核同()) return;
        回.信息.emplace(std::move(输出));
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_特征类::核持有组(稳定码 主,const std::vector<命中>& 行,
    std::map<稳定码,重构_特征身份>& 出,变化组& 组,答& 回) const {
    if(!就绪_){回.状态=判::未初始化;return false;}
    if(行.empty()){回.状态=判::材料缺失;return false;}
    读取请求 求;
    for(const auto& 项:行){
        auto* 边=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
        if(!边 || 边->源!=主 || 边->目标==稳定码{} || 边->编码!=项.编码 ||
            边->类型!=边类::父子 || 边->角色!=特征结构内部::持有角色){回.状态=判::损坏;return false;}
        求.项.push_back(读取项{邻接项{边->目标,方向::入向,边类::父子}});
        for(auto i:{0,2})求.项.push_back(读取项{宿主字段项{边->目标,键_[i]}});
    }
    读取结果 读;
    if(!取保护(库_,求,读,组,回))return false;
    for(std::size_t i=0;i<行.size();++i){
        auto& 反=读.逐项[3*i];
        if(反.size()!=1 || 反[0].全项!=行[i].全项){回.状态=判::前提变化;return false;}
        auto 点=std::get<外部关系>(*行[i].全项).目标;
        if(!核引用(读.逐项[3*i+1],点,键_[0],键_[1],回))return false;
        auto* 字=定键内部::单字段(读.逐项[3*i+2],点,键_[2],回);
        if(!字)return false;
        auto* 型=std::get_if<稳定码>(&字->内容);
        if(!型 || *型==稳定码{} || *型==点){回.状态=判::损坏;return false;}
        if(!出.emplace(*型,重构_特征身份{点}).second){回.状态=判::重复;return false;}
    }
    return true;
}

// 仅用于本组新建的不可变快照。首次命中不替换已有标准。
void 重构_特征类::参加新快照(稳定码 特征, 稳定码 当前字段, 本片位置 新值, 变化组& 组) const {
    追加首次历史(特征, 端点{新值}, 组);
    组.项.emplace_back(变化项{改字段{当前字段, 端点{新值}}});
}

void 重构_特征类::参加未知(端点 持有者, 稳定码 类, 变化组& 组) const {
    本片位置 本{组.项.size()};
    组.项.push_back(变化项{新节点{持有者, 特征结构内部::持有角色}});
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
    组.项.push_back(变化项{新字段{本, 键_[2], 端点{类}}});
}

bool 重构_特征类::取值史(std::span<const 重构_特征身份> 身份组, std::vector<值史行>& 行,
    变化组& 组, 答& 回) const {
    using namespace 特征结构内部;
    if (!就绪_) { 回.状态 = 判::未初始化; return false; }
    if (身份组.empty()) return true;
    读取请求 求;
    std::set<稳定码> 已见;
    for (auto [点] : 身份组) {
        if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return false; }
        if (!已见.insert(点).second) { 回.状态 = 判::重复; return false; }
        求.项.push_back(读取项{宿主字段项{点, 键_[0]}});
        求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
        for (auto i : {2,3,4}) 求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
        求.项.push_back(读取项{邻接项{点, 方向::出向, 边类::父子, 9409}});
    }
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    auto 拒 = [&](判 因 = 判::损坏) { 回.状态 = 因; return false; };
    读取请求 子;
    行.reserve(身份组.size());
    for (std::size_t i = 0; i < 身份组.size(); ++i) {
        const auto 点 = 身份组[i].编码;
        const auto* 项 = 读.逐项.data() + 6*i;
        if (项[0].empty()) {
            // 仅缺类型时补点读。按码项不进入写前提。
            读取请求 查;
            查.项 = {读取项{按码项{种类::节点, 点}}, 求.项[6*i]};
            读取结果 验;
            if (!取(库_, 查, 验, 回)) return false;
            return 拒(验.逐项[1].empty() ? 判::非本类 : 判::前提变化);
        }
        auto* 类 = 单字段(项[0], 点, 键_[0], 回);
        if (!类) return false;
        auto* 标 = std::get_if<稳定码>(&类->内容);
        if (!标 || *标 == 稳定码{}) return 拒();
        if (*标 != 键_[1]) return 拒(判::非本类);
        auto* 父 = 条文内部::取边(项[1], 回);
        if (!父) return false;
        if (父->类型 != 边类::父子 || 父->角色 != 持有角色 || 父->目标 != 点
            || 父->源 == 点 || 父->源 == 稳定码{} || 父->编码 == 稳定码{} || 父->编码 != 项[1][0].编码) return 拒();
        auto* 栏 = 单字段(项[2], 点, 键_[2], 回);
        if (!栏) return false;
        auto* 型 = std::get_if<稳定码>(&栏->内容);
        if (!型 || *型 == 稳定码{} || *型 == 点) return 拒();
        auto& 本 = 行.emplace_back();
        本.实.当前 = {身份组[i], 父->源, 父->编码, *型, {}};
        本.所属字段 = 栏->编码;
        if (!提取准确值(项[3], 点, 键_[3], 本.实.当前.当前值, 回)
            || !提取准确值(项[4], 点, 键_[4], 本.实.标准, 回)) return false;
        if (!项[3].empty()) 本.当前字段 = 项[3][0].编码;
        if (!项[4].empty()) 本.标准字段 = 项[4][0].编码;
        if (项[5].empty()) {
            if (本.实.标准) return 拒();
            if (本.实.当前.当前值) return 拒(判::范围未开放);
            continue;
        }
        if (!本.实.标准) return 拒(判::材料缺失);
        for (const auto& 命 : 项[5]) {
            const auto* 下 = 命.全项 ? std::get_if<外部关系>(&*命.全项) : nullptr;
            if (!下 || 下->编码 != 命.编码 || 下->编码 == 稳定码{} || 下->源 != 点 || 下->类型 != 边类::父子
                || 下->角色 != 9409 || 下->目标 == 稳定码{} || !已见.insert(下->目标).second) return 拒();
            子.项.push_back(读取项{邻接项{下->目标, 方向::入向, 边类::父子}});
            for (auto k : {5,6}) 子.项.push_back(读取项{宿主字段项{下->目标, 键_[k]}});
        }
    }
    // 只对指定 F 下的实际历史点补读，连同父边、准确值和次数一并保护。
    读取结果 子读;
    if (!子.项.empty() && !取保护(库_, 子, 子读, 组, 回)) return false;
    std::size_t 位 = 0;
    for (std::size_t i = 0; i < 行.size(); ++i) {
        auto& 实 = 行[i].实;
        std::set<重构_准确值载体> 值集;
        std::int64_t 最大 = 0, 标准数 = 0;
        for (const auto& 命 : 读.逐项[6*i+5]) {
            const auto& 下 = std::get<外部关系>(*命.全项);
            const auto* 上 = 条文内部::取边(子读.逐项[位++], 回);
            if (!上) return false;
            if (*上 != 下) return 拒(判::前提变化);
            std::optional<重构_准确值载体> 值;
            if (!提取准确值(子读.逐项[位++], 下.目标, 键_[5], 值, 回)) return false;
            if (!值) return 拒(判::材料缺失);
            if (值->index() != 实.标准->index() || !值集.insert(*值).second) return 拒();
            auto* 数 = 条文内部::取值(子读.逐项[位], 下.目标, 键_[6], 回);
            if (!数) return false;
            auto* 次 = std::get_if<std::int64_t>(数);
            if (!次 || *次 <= 0) return 拒();
            最大 = (std::max)(最大, *次);
            if (值 == 实.标准) 标准数 = *次;
            实.历史.push_back({下.目标, *值, *次});
            行[i].计数栏.push_back(子读.逐项[位++].front().编码);
        }
        if (标准数 != 最大 || (实.当前.当前值 && !值集.contains(*实.当前.当前值))) return 拒();
    }
    return true;
}

bool 重构_特征类::核单史(稳定码 点, 变化组& 组, 单史& 史, 答& 回) const {
    const 重构_特征身份 本{点};
    std::vector<值史行> 行;
    if (!取值史({&本,1}, 行, 组, 回)) return false;
    const auto& 实 = 行.front().实;
    史.点 = 点;
    史.持有者 = 实.当前.持有者;
    史.类型 = 实.当前.所属特征概念;
    if (实.历史.empty()) return true;
    if (实.历史.size() != 1) { 回.状态 = 判::范围未开放; return false; }
    const auto& 项 = 实.历史.front();
    auto* 引 = std::get_if<稳定码>(&项.值);
    if (!引) { 回.状态 = 判::损坏; return false; }
    史.值 = *引;
    史.当前有值 = 实.当前.当前值.has_value();
    史.历史 = 项.历史;
    史.命中次数 = 项.次数;
    史.计数栏 = 行.front().计数栏.front();
    return true;
}

bool 重构_特征类::核值史组(const 重构_特征概念类& 类型, const 重构_特征值类& 材料,
    std::span<const 重构_特征身份> 身份, std::vector<重构_值史投影>& 输出, 变化组& 组, 答& 回,
    std::string* 单项原文) const {
    if (单项原文 && 身份.size()!=1) { 回.状态=判::输入非法; return false; }
    if (!类型.核值史服务(库_, 材料, 回)) return false;
    回.步骤 = 步::定位;
    std::vector<值史行> 行;
    if (!取值史(身份, 行, 组, 回)) return false;
    回.步骤 = 步::核验;
    if (实例域就绪_ && !核实例全域(行, 组, 回)) return false;
    输出.reserve(行.size());
    for (auto& 本 : 行) {
        if (!类型.核值史类型(库_, 材料, 本.实, 组, 回, 单项原文)) return false;
        if (本.实.材料 == 重构_特征材料::UTF8字符串 && !实例域就绪_) {
            回.状态 = 判::未初始化; return false;
        }
        if (本.实.实例全域 && (本.实.材料 != 重构_特征材料::UTF8字符串 ||
            本.实.当前.所属特征概念 != 本.实.类型根)) { 回.状态 = 判::损坏; return false; }
        if (本.实.材料 == 重构_特征材料::存在引用集合 &&
            本.实.当前集合.has_value() != 本.实.当前.当前值.has_value()) { 回.状态 = 判::损坏; return false; }
        if(本.实.材料==重构_特征材料::I64标量){
            auto 定=类型.按码取标量({本.实.类型根},&组);
            if(!定.信息){词条内部::交付概念失败(定,回);return false;}
            const auto 源=定.信息->来源;
            if((源==重构_治理类型来源::外设接收数量 || 源==重构_治理类型来源::外设发送数量)
                && !数量归组(类型,本.实,组,回))return false;
        }
        输出.push_back(std::move(本.实));
    }
    return true;
}

重构_值史组结果 重构_特征类::读取值史组(const 重构_特征概念类& 类型, const 重构_特征值类& 材料,
    std::span<const 重构_特征身份> 身份) const noexcept {
    return 受理<重构_值史组结果>([&](重构_值史组结果& 回) {
        变化组 组;
        std::vector<重构_值史投影> 输出;
        if (!核值史组(类型, 材料, 身份, 输出, 组, 回)
            || (!输出.empty() && !同根复核(库_, 组, 回))) return;
        回.信息.emplace(std::move(输出));
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_特征类::参加挂接(const 值史行& 行, 稳定码 值, bool 退出, 变化组& 组, 答& 回) const {
    const auto& 史 = 行.实;
    const auto 点 = 史.当前.特征.编码;
    if (退出) {
        if (史.当前.当前值 != 重构_准确值载体{值}) return true;
        return 清除当前(点, 值, 组, 回);
    }
    if (史.历史.empty()) { 参加首次命中(点, 值, 组); return true; }
    std::int64_t 最大{}, 次{};
    for (std::size_t i = 0; i < 史.历史.size(); ++i) {
        const auto& 命 = 史.历史[i];
        if (!std::holds_alternative<稳定码>(命.值)) { 回.状态 = 判::损坏; return false; }
        if (命.次数 > 最大) 最大 = 命.次数;
        if (命.值 != 重构_准确值载体{值}) continue;
        if (命.次数 == INT64_MAX) { 回.状态 = 判::资源失败; return false; }
        次 = 命.次数 + 1;
        组.项.emplace_back(变化项{改字段{行.计数栏.at(i), 直接值{次}}});
    }
    if (!次) {
        const 本片位置 历{组.项.size()};
        组.项.emplace_back(变化项{新节点{端点{点}, 9409}});
        组.项.emplace_back(变化项{新字段{历, 键_[5], 端点{值}}});
        组.项.emplace_back(变化项{新字段{历, 键_[6], 直接值{std::int64_t{1}}}});
    }
    if (!史.当前.当前值) 组.项.emplace_back(变化项{新字段{点, 键_[3], 端点{值}}});
    else if (史.当前.当前值 != 重构_准确值载体{值})
        组.项.emplace_back(变化项{改字段{行.当前字段, 端点{值}}});
    if (次 > 最大 && 史.标准 != 重构_准确值载体{值})
        组.项.emplace_back(变化项{改字段{行.标准字段, 端点{值}}});
    return true;
}

重构_首次历史结果 重构_特征类::读取首次历史(重构_特征身份 特征) const noexcept {
    return 受理<重构_首次历史结果>([&](重构_首次历史结果& 回) {
        变化组 组;
        单史 史{};
        if(!核单史(特征.编码,组,史,回) || !同根复核(库_,组,回))return;
        if(!史.命中次数){回.状态=判::未找到;return;}
        回.概念=史.值;回.历史=史.历史;回.命中次数=史.命中次数;回.当前有值=史.当前有值;
        回.状态=判::已读;回.步骤=步::交付;
    });
}

bool 重构_特征类::取颜色值史(重构_颜色参与& 事, 命中准备& 准备) const {
    if (!就绪_ || &库_ != &事.库) return 事.拒(判::未初始化);
    auto& 旧 = 事.旧;
    读取请求 求;
    求.项.push_back(读取项{邻接项{事.主体, 方向::出向, 边类::父子, 特征结构内部::持有角色}});
    读取结果 读;
    if (!事.读(求, 读)) return false;
    if (事.整体 != 稳定码{}) {
        auto& 全 = 读.逐项[0];
        if (全.size() > 2) return 事.拒(判::范围未开放);
        if (std::erase_if(全, [&](const auto& 项) {
            auto* 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
            return 边 && 边->目标 == 事.整体;
        }) != 1) return 事.拒(判::前提变化);
    }
    事.所属键 = 键_[2];
    事.新建 = 读.逐项[0].empty();
    稳定码 点{};
    auto& [当前字段, 标准字段, 命中字段, 最大, 本次数] = 准备;
    if (!事.新建) {
        auto* 边 = 条文内部::取边(读.逐项[0], 事.回);
        if (!边) return false;
        点 = 边->目标;
        事.特征 = 点;
        旧.特征 = {点};
        std::vector<值史行> 行;
        if (!取值史({&旧.特征,1}, 行, 事.组, 事.回)) return false;
        const auto& 本 = 行.front();
        const auto& 实 = 本.实;
        if (实.当前.持有者 != 事.主体 || 实.当前.持有边 != 边->编码) return 事.拒(判::前提变化);
        if (!实.当前.当前值 || !实.标准 || !std::holds_alternative<稳定码>(*实.标准)) return 事.拒();
        旧.准确.编码 = 实.当前.所属特征概念;
        旧.当前.编码 = std::get<稳定码>(*实.当前.当前值);
        旧.标准.编码 = std::get<稳定码>(*实.标准);
        事.所属字段 = 本.所属字段;
        当前字段 = 本.当前字段;
        标准字段 = 本.标准字段;
        for (std::size_t i = 0; i < 实.历史.size(); ++i) {
            const auto& 命 = 实.历史[i];
            重构_颜色命中 项{};
            项.值.编码 = std::get<稳定码>(命.值);
            项.次数 = 命.次数;
            if (事.输入 == 项.值) {
                命中字段 = 本.计数栏[i];
                本次数 = 项.次数;
            }
            最大 = (std::max)(最大, 项.次数);
            旧.历史.push_back(项);
        }
    }
    if (事.输入) {
        事.改变 = 事.新建 || 旧.当前 != *事.输入;
    }
    return true;
}

bool 重构_特征类::准备颜色命中(重构_颜色参与& 事, const 命中准备& 准备) const {
    const auto& [当前字段, 标准字段, 命中字段, 最大, 本次数] = 准备;
    const auto& 旧 = 事.旧;
    if (!事.输入) return true;
    const auto 值 = 事.输入->编码;
    if (事.新建) {
        事.特征 = 事.建(事.主体, 特征结构内部::持有角色);
        事.加(事.特征, 键_[0], 键_[1]);
        事.加(事.特征, 键_[2], 事.准确);
        事.加(事.特征, 键_[3], 值);
        事.加(事.特征, 键_[4], 值);
    } else {
        if (事.改变) 事.改(当前字段, 端点{值});
        if (本次数 == INT64_MAX) return 事.拒(判::范围未开放);
        if (本次数+1 > 最大 && 旧.标准.编码 != 值) 事.改(标准字段, 端点{值});
    }
    if (本次数) 事.改(命中字段, 直接值{本次数+1});
    else {
        auto 历 = 事.建(事.特征, 9409);
        事.加(历, 键_[5], 值);
        事.记(历, 键_[6], 1);
    }
    return true;
}

bool 重构_特征类::清除当前(稳定码 点, 稳定码 原, 变化组& 组, 答& 回) const {
    读取请求 求;
    求.项.push_back(读取项{宿主字段项{点, 键_[3]}});
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回) || !核引用(读.逐项[0], 点, 键_[3], 原, 回)) return false;
    组.项.push_back(变化项{删除项{按码项{种类::字段, 读.逐项[0].front().编码}}});
    return true;
}

bool 重构_特征类::定整体(const std::vector<命中>& 列, const 重构_特征概念类& 类型,
    稳定码& 本, 变化组& 组, 答& 回) const {
    if (列.size() <= 1) {
        auto* 边 = 条文内部::取边(列, 回);
        if (!边) return false;
        本 = 边->目标;
        return true;
    }
    auto 定 = 类型.取非标量(重构_非标量来源::所属整体, false, &组);
    if (!定.信息) {
        回.底座 = std::move(定.底座);
        回.状态 = 定.状态 == 重构_概念结论::资源失败 ? 判::资源失败 :
            定.状态 == 重构_概念结论::已停门 ? 判::停门 : 判::材料缺失;
        return false;
    }
    读取请求 求;
    读取结果 读;
    std::vector<稳定码> 候;
    for (auto& 行 : 列) {
        auto* 边 = 行.全项 ? std::get_if<外部关系>(&*行.全项) : nullptr;
        if (!边) { 回.状态 = 判::损坏; return false; }
        候.push_back(边->目标);
        求.项.push_back(读取项{宿主字段项{边->目标, 键_[2]}});
    }
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    求.项.clear();
    for (std::size_t i=0; i<候.size(); ++i) {
        auto* 字 = 定键内部::单字段(读.逐项[i], 候[i], 键_[2], 回);
        if (!字) return false;
        auto* 类 = std::get_if<稳定码>(&字->内容);
        if (!类) { 回.状态 = 判::损坏; return false; }
        求.项.push_back(读取项{邻接项{*类, 方向::入向, 边类::父子}});
    }
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    for (std::size_t i=0; i<候.size(); ++i) {
        auto* 边 = 条文内部::取边(读.逐项[i], 回);
        if (!边) return false;
        if (边->源 != 定.信息->身份.编码) continue;
        if (本 != 稳定码{}) { 回.状态 = 判::重复; return false; }
        本 = 候[i];
    }
    if (本 != 稳定码{}) return true;
    回.状态 = 判::材料缺失;
    return false;
}

bool 重构_特征类::更新整体(重构_变化参与& 事, 稳定码 本, 稳定码 原, 稳定码 新) const {
    读取结果 读;
    if (原 != 新) {
        if (!事.取字段(本, {键_[3]}, 读) || !事.核(读, 0, 本, 键_[3], 原)) return false;
        事.改(读.逐项[0][0].编码, 端点{新});
        auto 历 = 事.建(本, 9409);
        事.加(历, 键_[5], 新);
        事.记(历, 键_[6], 1);
    } else {
        读取请求 求;
        求.项 = {读取项{邻接项{本, 方向::出向, 边类::父子, 9409}}};
        if (!事.读(求, 读)) return false;
        auto* 边 = 条文内部::取边(读.逐项[0], 事.回);
        if (!边) return false;
        const auto 历 = 边->目标;
        if (!事.取字段(历, {键_[6]}, 读) || !事.等(读, 0, 历, 键_[6], 1)) return false;
        事.改(读.逐项[0][0].编码, 直接值{std::int64_t{2}});
        事.加(本, 键_[3], 新);
    }
    return true;
}

bool 重构_特征类::整体首值(稳定码 子, 稳定码 父, 端点 类, 端点 本,
    bool 建, 变化组& 组, 答& 回, bool 已解除, 稳定码 另一, bool 复归) const {
    if (建) {
        组.项.push_back(变化项{新节点{端点{子}, 特征结构内部::持有角色}});
        组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
        组.项.push_back(变化项{新字段{本, 键_[2], 类}});
        for (auto i : {3,4}) 组.项.push_back(变化项{新字段{本, 键_[i], 端点{父}}});
        const 本片位置 历{组.项.size()};
        组.项.push_back(变化项{新节点{本, 9409}});
        组.项.push_back(变化项{新字段{历, 键_[5], 端点{父}}});
        组.项.push_back(变化项{新字段{历, 键_[6], 直接值{std::int64_t{1}}}});
        return true;
    }
    const 重构_特征身份 点{std::get<稳定码>(本)};
    std::vector<值史行> 行;
    if (!取值史({&点,1}, 行, 组, 回)) return false;
    const auto& 实 = 行.front().实;
    const bool 双 = 另一 != 稳定码{};
    if (实.当前.持有者 != 子 || 实.当前.所属特征概念 != std::get<稳定码>(类)
        || 实.标准 != 重构_准确值载体{双 ? 另一 : 父}
        || 实.历史.size() != (双 ? 2u : 1u) || (双 && 另一 == 父)) {
        回.状态 = 判::损坏; return false;
    }
    if (已解除 ? 实.当前.当前值.has_value() : 实.当前.当前值 != 重构_准确值载体{父}) {
        回.状态 = 判::前提变化; return false;
    }
    for (const auto& 命 : 实.历史) {
        if ((命.值 != 重构_准确值载体{父} && (!双 || 命.值 != 重构_准确值载体{另一}))
            || 命.次数 != (复归 ? 2 : 1)) { 回.状态 = 判::损坏; return false; }
    }
    return true;
}

bool 重构_特征类::签发连接(重构_规范连接 选, 重构_连接签名& 出, 变化组& 组, 答& 回) const {
    using 位 = 重构_关系参数位;
    using 类 = 重构_关系参数类;
    using 向 = 重构_关系方向;
    if (!就绪_) { 回.状态 = 判::未初始化; return false; }
    if (选.所有者 != 重构_关系所有者::特征 || 选.选择器 < 1 || 选.选择器 > 1) {
        回.状态 = 判::输入非法; return false;
    }
    读取请求 求;
    读取结果 读;
    求.项 = {标记项(标记[1]), 标记项(标记[2])};
    if (!取保护(库_, 求, 读, 组, 回) || !正确标记(读.逐项[0], 标记[1], 键_[1], 回)
        || !正确标记(读.逐项[1], 标记[2], 键_[2], 回)) return false;
    稳定码 特征根{};
    if (!连接内部::核范围(库_, "HY-Ego/2220/特征根/v1", "HY-Ego/2220/特征根类型/v1",
        键_[0], 特征根, 组, 回)) return false;
    出 = {选, "4110/读取当前投影", 键_[2], 重构_连接约束::唯一所属概念,
        {{位::特征, 类::实例特征, 向::源, 键_[1]}, {位::所属概念, 类::特征概念, 向::目标, 特征根}}};
    return true;
}
bool 重构_特征类::参加复合(重构_复合参与& 事) const {
    if (&库_!=&事.库 || !就绪_) return 事.拒(判::未初始化);
    auto& 键=事.键;
    constexpr auto 持有=特征结构内部::持有角色;
    std::map<稳定码,稳定码> 对应;
    if (!事.写) {
        auto 本=事.实.身份.编码;
        读取结果 见;
        if (!事.读(读取项{邻接项{本,方向::出向,边类::父子,持有}},见)) return false;
        if (见.逐项[0].size()!=事.域.size()) return 事.拒();
        for (auto& 项:见.逐项[0]) {
            auto* 边=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
            稳定码 域{};
            if (!边 || 边->源!=本 || 边->角色!=持有) return 事.拒();
            if (!事.父核(边->目标,本,持有) || !事.取引(边->目标,键_[2],域)) return false;
            if (!对应.emplace(域,边->目标).second) return 事.拒(判::重复);
        }
    }
    for (size_t i=0;i<事.域.size();++i) {
        auto& 对=事.实.期间.时间对.at(i);
        端点 点;
        if (事.写) 点=事.建(事.动,持有);
        else {
            auto it=对应.find(std::get<稳定码>(事.域[i]));
            if (it==对应.end()) return 事.拒(判::材料缺失);
            点=it->second;
            事.实.结果.at(i).特征=it->second;
        }
        if (!事.引(点,键_[0],键_[1]) || !事.引(点,键_[2],事.域[i]) || !事.记(点,键_[3],对.时间差纳秒)
            || !事.引(点,键[4],对.前.状态) || !事.引(点,键[5],对.后.状态)
            || !事.记(点,键[6],对.已饱和) || !事.记(点,键[7],2)) return false;
    }
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_特征类::参加方法(重构_治理参与& 事) const {
    if(!就绪_ || &库_!=&事.库)return 事.拒(判::未初始化);
    if(事.建){
        for(std::size_t i=0;i<3;++i){
            auto& 点=事.特征[i];
            点=事.新(事.虚拟,特征结构内部::持有角色);
            if(!事.字(点,键_[0],端点{键_[1]}) || !事.字(点,键_[2],端点{事.类型[i]}))return false;
            for(auto j:{3,4})if(!事.字(点,键_[j],直接值{事.初值[i]}))return false;
            端点 历{};
            if(!事.子(点,9409,历) || !事.字(历,键_[5],直接值{事.初值[i]})
                || !事.字(历,键_[6],直接值{std::int64_t{1}}))return false;
        }
        return true;
    }
    const auto 主=std::get<稳定码>(事.虚拟);
    读取请求 求;
    求.项.push_back(读取项{邻接项{主,方向::出向,边类::父子,特征结构内部::持有角色}});
    读取结果 读;
    if(!取保护(库_,求,读,事.组,事.回))return false;
    std::map<稳定码,重构_特征身份> 列;
    if(!核持有组(主,读.逐项[0],列,事.组,事.回))return false;
    事.符合首态=列.size()==3;
    std::array<重构_特征身份,3> 指定{};
    for(std::size_t i=0;i<指定.size();++i){
        auto 位=列.find(事.类型[i]);
        if(位==列.end())return 事.拒(判::材料缺失);
        指定[i]=位->second;
        事.特征[i]=位->second.编码;
    }
    std::vector<值史行> 行;
    if(!取值史(指定,行,事.组,事.回))return false;
    std::array<std::int64_t,3> 当前{};
    for(std::size_t i=0;i<指定.size();++i){
        auto& 实=行.at(i).实;
        if(实.当前.持有者!=主 || 实.当前.所属特征概念!=事.类型[i])return 事.拒(判::引用冲突);
        if(!实.当前.当前值 || !实.标准 || 实.历史.empty())return 事.拒(判::材料缺失);
        // 取值史已核当前命中、标准最大次数和历史值唯一。三项类型由特征概念所有者同组核定。
        for(const auto& 命:实.历史){
            auto 数=std::get_if<std::int64_t>(&命.值);
            if(!数 || *数<0 || (i==0 && *数>1))return 事.拒();
        }
        当前[i]=std::get<std::int64_t>(*实.当前.当前值);
        事.符合首态=事.符合首态 && 当前[i]==事.初值[i] && 实.历史.size()==1 && 实.历史.front().次数==1;
        实.类型根=事.类型[i];
        实.材料=重构_特征材料::I64标量;
        事.实况.各项[i].值史=std::move(实);
    }
    if(当前[2]>当前[1])return 事.拒();
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
namespace {
constexpr std::array<const char*,3> 实例全域名{"HY-Ego/4110/实例区间全材料域/v1",
    "HY-Ego/4110/归组子特征标记/v1","HY-Ego/4115/子特征成员历史/v1"};
}
答 重构_特征类::初始化实例全域(重构_引导方式 方式) noexcept {
    实例域就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (!就绪_) { 回.状态 = 判::未初始化; return; }
        实例域就绪_ = 初始化键(库_, 方式, 实例全域名, 全域键_, 回);
    });
}

bool 重构_特征类::参加文本首值(本片位置 宿, 稳定码 类, std::optional<稳定码> 值,
    变化组& 组, 答& 回) const {
    if (!就绪_ || !实例域就绪_) { 回.状态 = 判::未初始化; return false; }
    const 本片位置 本{组.项.size()};
    参加未知(宿, 类, 组);
    if (!值) {
        // B025-3 实例明确有区间，域取原 FT 全材料。无准确值、标准、历史或首次状态。
        读取请求 求;
        求.项 = {标记项(实例全域名[0])};
        读取结果 读;
        if (!取保护(库_, 求, 读, 组, 回) || !正确标记(读.逐项[0], 实例全域名[0], 全域键_[0], 回)) return false;
        组.项.emplace_back(变化项{新字段{本, 全域键_[0], 端点{类}}});
        return true;
    }
    参加首次命中(本, *值, 组);
    return true;
}

void 重构_特征类::追加首次历史(端点 本, 写入内容 值, 变化组& 组) const {
    const 本片位置 历{组.项.size()};
    组.项.emplace_back(变化项{新节点{本, 9409}});
    组.项.emplace_back(变化项{新字段{历, 键_[5], std::move(值)}});
    组.项.emplace_back(变化项{新字段{历, 键_[6], 直接值{std::int64_t{1}}}});
}

void 重构_特征类::参加数值首值(端点 本, std::int64_t 值, 变化组& 组) const {
    追加首次历史(本, 直接值{值}, 组);
    for (auto i : {3,4}) 组.项.emplace_back(变化项{新字段{本, 键_[i], 直接值{值}}});
}

void 重构_特征类::参加首次命中(端点 本, 端点 值, 变化组& 组) const {
    追加首次历史(本, 值, 组);
    for (auto i : {3,4}) 组.项.emplace_back(变化项{新字段{本, 键_[i], 端点{值}}});
}

bool 重构_特征类::核实例全域(std::span<值史行> 行, 变化组& 组, 答& 回) const {
    if (行.empty()) return true;
    读取请求 求;
    求.项.push_back(标记项(实例全域名[0]));
    for (auto& 本 : 行) 求.项.emplace_back(读取项{宿主字段项{本.实.当前.特征.编码, 全域键_[0]}});
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回) || !正确标记(读.逐项[0], 实例全域名[0], 全域键_[0], 回)) return false;
    for (std::size_t i = 0; i < 行.size(); ++i) {
        auto& 实 = 行[i].实;
        if (读.逐项[i+1].empty()) continue;
        if (!核引用(读.逐项[i+1], 实.当前.特征.编码, 全域键_[0], 实.当前.所属特征概念, 回)) return false;
        if (实.当前.当前值 || 实.标准 || !实.历史.empty()) { 回.状态 = 判::损坏; return false; }
        实.实例全域.emplace();
    }
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
// 3100。持有者身份只在需求首次共同发布时为局部槽。方向 F 存在且无值。
bool 重构_特征类::根目标组(端点 主, const std::array<稳定码,6>& 型,
    std::array<重构_特征身份,6>& 身份, std::array<std::optional<重构_准确值载体>,6>& 值,
    变化组& 组, 答& 回,bool 指定内容) const {
    if(!就绪_){回.状态=判::未初始化;return false;}
    if(auto* 槽=std::get_if<本片位置>(&主)){
        for(std::size_t i=0;i<型.size();++i){
            const 本片位置 位{组.项.size()};
            参加未知(*槽,型[i],组);
            if(!值[i])continue;
            if(auto* 码=std::get_if<稳定码>(&*值[i]))参加首次命中(位,*码,组);
            else 参加数值首值(位,std::get<std::int64_t>(*值[i]),组);
        }
        return true;
    }
    const auto D=std::get<稳定码>(主);
    读取请求 求;
    求.项={读取项{邻接项{D,方向::出向,边类::父子,特征结构内部::持有角色}}};
    读取结果 读;
    std::map<稳定码,重构_特征身份> 属;
    if(!取保护(库_,求,读,组,回) || !核持有组(D,读.逐项[0],属,组,回))return false;
    for(std::size_t i=0;i<型.size();++i){
        auto j=属.find(型[i]);
        if(j==属.end()){回.状态=判::材料缺失;return false;}
        身份[i]=j->second;
    }
    std::vector<值史行> 行;
    if(!取值史(身份,行,组,回))return false;
    for(std::size_t i=0;i<型.size();++i){
        const auto& 实=行.at(i).实;
        const auto& 今=实.当前;
        if(今.所属特征概念!=型[i] || 今.持有者!=D || 今.当前值!=实.标准 ||
            ((i==4 || (指定内容 && i==3)) ? (今.当前值 || !实.历史.empty()) :
                (!今.当前值 || 实.历史.size()!=1 || 实.历史.front().值!=*今.当前值))){
            回.状态=判::损坏;return false;
        }
        值[i]=今.当前值;
    }
    return true;
}
}

namespace 海中鱼巣 {
bool 重构_特征类::追加消息快照(const 重构_特征概念类& 型,const 重构_值史投影& 原,
    端点 后,变化组& 组,答& 回) const {
    const auto F=原.当前.特征;
    std::vector<值史行> 行;
    if(!取值史(std::array{F},行,组,回))return false;
    auto& 本=行.at(0);
    if(!原.当前.当前值 || 本.实.当前.当前值!=原.当前.当前值 ||
        本.实.当前.所属特征概念!=原.当前.所属特征概念 || 本.实.历史.size()!=原.历史.size()){
        回.状态=判::前提变化;return false;
    }
    if(auto* 已=std::get_if<稳定码>(&后)){
        // 领取最后一项时只能回到本 FT 已命中的空快照，累计命中并依原规则调整标准。
        if(原.当前.当前值==重构_准确值载体{*已} ||
            std::none_of(原.历史.begin(),原.历史.end(),[&](auto& 项){return 项.值==重构_准确值载体{*已};})){
            回.状态=判::引用冲突;return false;
        }
        return 参加挂接(本,*已,false,组,回);
    }
    if(!型.扩消息域(原,本.所属字段,后,组,回))return false;
    const 本片位置 历{组.项.size()};
    组.项.emplace_back(变化项{新节点{端点{F.编码},9409}});
    组.项.emplace_back(变化项{新字段{历,键_[5],后}});
    组.项.emplace_back(变化项{新字段{历,键_[6],直接值{std::int64_t{1}}}});
    组.项.emplace_back(变化项{改字段{本.当前字段,后}});
    return true;
}
}

namespace 海中鱼巣 {
bool 重构_特征类::数量归组(const 重构_特征概念类& 型,const 重构_值史投影& 投,变化组& 组,
    答& 回,const 端点* 新史,const 端点* 新父) const {
    using namespace 特征结构内部;
    auto 拒=[&](判 因=判::损坏){回.状态=因;return false;};
    if(!实例域就绪_)return 拒(判::未初始化);
    const auto F=投.当前.特征.编码,FT=投.类型根;
    auto* 末=投.当前.当前值 ? std::get_if<std::int64_t>(&*投.当前.当前值) : nullptr;
    if(!末 || *末<0 || std::uint64_t(*末)+1!=投.历史.size() || 投.标准!=重构_准确值载体{std::int64_t{0}})return 拒();
    const auto n=*末;
    if(新史 && (!新父 || n==INT64_MAX))return 拒(判::资源失败);
    std::vector<稳定码> 历(投.历史.size());
    for(auto& 项:投.历史){
        auto* v=std::get_if<std::int64_t>(&项.值);
        if(!v || *v<0 || *v>n || 项.次数!=1 || 项.历史==稳定码{} || 历[*v]!=稳定码{})return 拒();
        历[*v]=项.历史;
    }
    auto 定=型.按码取标量({FT},&组);
    if(!定.信息){词条内部::交付概念失败(定,回);return false;}
    auto 核域=[&](稳定码 点,std::int64_t a,std::int64_t b){
        重构_特征概念类::标量层 层{点};
        稳定码 根{};
        if(!型.追溯所属(点,根,组,回) || !型.核标量层(*定.信息,{&层,1},组,回))return false;
        return (根==FT && 层.下界==a && 层.上界==b && 层.引用实例数>0) || 拒();
    };
    if(投.当前.所属特征概念==FT){if(n)return 拒();}
    else if(!核域(投.当前.所属特征概念,0,n))return false;
    读取请求 求;
    for(auto i:{1,2})求.项.push_back(标记项(实例全域名[i]));
    求.项.emplace_back(读取项{邻接项{F,方向::出向,边类::父子,持有角色}});
    读取结果 读;
    if(!取保护(库_,求,读,组,回))return false;
    for(auto i:{1,2})if(!正确标记(读.逐项.at(i-1),实例全域名[i],全域键_[i],回))return false;
    // 4181 §4.3 相邻值之差恒为一，按本次正式阈值取第一个可连续连接的前值。
    constexpr std::int64_t 阈值=9000;
    constexpr auto 连首=10000/(10000-阈值+1);
    auto& 子=读.逐项.at(2);
    if(子.size()!=(n ? std::size_t((std::min)(n,连首)+1) : 0u))return 拒();
    std::set<std::int64_t> 起;
    稳定码 旧子{},旧域{},所属栏{},当前栏{};
    for(auto& 命:子){
        auto* 边=命.全项 ? std::get_if<外部关系>(&*命.全项) : nullptr;
        if(!边 || 边->编码!=命.编码 || 边->源!=F || 边->角色!=持有角色)return 拒();
        auto 点=边->目标;
        读取请求 查;
        for(auto k:{键_[0],全域键_[1],键_[2],键_[3],键_[4],全域键_[2]})
            查.项.emplace_back(读取项{宿主字段项{点,k}});
        读取结果 行;
        if(!取保护(库_,查,行,组,回) || !核引用(行.逐项.at(0),点,键_[0],键_[1],回)
            || !核引用(行.逐项.at(1),点,全域键_[1],全域键_[1],回))return false;
        auto* 属=单字段(行.逐项.at(2),点,键_[2],回);
        if(!属)return false;
        auto* 域=std::get_if<稳定码>(&属->内容);
        auto* 当前=条文内部::取值(行.逐项.at(3),点,键_[3],回);
        if(!当前)return false;
        auto* 标准=条文内部::取值(行.逐项.at(4),点,键_[4],回);
        if(!标准)return false;
        auto* a=std::get_if<std::int64_t>(标准);
        if(!域 || !a || *a<0 || *a>n || *a>连首 || !起.insert(*a).second)return 拒();
        const auto b=*a==连首 ? n : *a;
        if(*当前!=直接值{b} || 行.逐项.at(5).size()!=std::size_t(b-*a+1))return 拒();
        if(!核域(*域,*a,b))return false;
        std::set<稳定码> 成员(历.begin()+*a,历.begin()+b+1);
        for(auto& 证:行.逐项[5]){
            auto* 字=证.全项 ? std::get_if<字段关系>(&*证.全项) : nullptr;
            auto* 引=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
            if(!引 || 字->宿主!=点 || 字->键!=全域键_[2] || !成员.erase(*引))return 拒();
        }
        if(*a==连首){旧子=点;旧域=*域;所属栏=属->编码;当前栏=行.逐项[3].front().编码;}
    }
    if(!新史)return true;
    auto 加组=[&](std::int64_t a,std::int64_t b,端点 史,bool 延){
        端点 本=旧子,域{};
        if(!延){
            本=本片位置{组.项.size()};
            组.项.emplace_back(变化项{新节点{端点{F},持有角色}});
            组.项.emplace_back(变化项{新字段{本,键_[0],端点{键_[1]}}});
            组.项.emplace_back(变化项{新字段{本,全域键_[1],端点{全域键_[1]}}});
        }
        if(!型.收发准确域(FT,*新父,旧域,所属栏,本,a,b,{},域,组,回))return false;
        if(延)组.项.emplace_back(变化项{改字段{当前栏,直接值{b}}});
        else{
            组.项.emplace_back(变化项{新字段{本,键_[2],域}});
            组.项.emplace_back(变化项{新字段{本,键_[3],直接值{b}}});
            组.项.emplace_back(变化项{新字段{本,键_[4],直接值{a}}});
        }
        组.项.emplace_back(变化项{新字段{本,全域键_[2],史}});
        return true;
    };
    if(!n && !加组(0,0,历[0],false))return false;
    return 加组((std::min)(n+1,连首),n+1,*新史,n>=连首);
}

bool 重构_特征类::累计收发(const 重构_特征概念类& 型,const 重构_值史投影& 数,
    const 重构_值史投影& 文,std::int64_t n,稳定码 内容,变化组& 组,答& 回) const {
    auto 拒=[&](判 因=判::损坏){回.状态=因;return false;};
    if(n<0 || n==INT64_MAX)return 拒(判::资源失败);
    if(数.当前.当前值!=重构_准确值载体{n} || 文.实例全域.has_value()!=(n==0))return 拒();
    std::vector<值史行> 行;
    if(!取值史(std::array{数.当前.特征,文.当前.特征},行,组,回))return false;
    for(auto i:{0u,1u}){
        auto& 原=i ? 文 : 数;
        auto& 现=行.at(i).实;
        if(原.当前.当前值!=现.当前.当前值 || 原.当前.所属特征概念!=现.当前.所属特征概念 ||
            原.历史.size()!=现.历史.size() || 原.标准!=现.标准)return 拒(判::前提变化);
    }
    auto F=数.当前.特征.编码,W=文.当前.特征.编码;
    const 端点 历=本片位置{组.项.size()};
    组.项.emplace_back(变化项{新节点{端点{F},9409}});
    组.项.emplace_back(变化项{新字段{历,键_[5],直接值{n+1}}});
    组.项.emplace_back(变化项{新字段{历,键_[6],直接值{std::int64_t{1}}}});
    组.项.emplace_back(变化项{改字段{行[0].当前字段,直接值{n+1}}});
    端点 父{};
    if(!型.收发准确域(数.类型根,数.类型根,数.当前.所属特征概念,行[0].所属字段,F,0,n+1,{},父,组,回)
        || !数量归组(型,数,组,回,&历,&父))return false;
    std::vector<稳定码> 域;
    auto 余=n;
    for(auto& 命:文.历史){
        auto* 引=std::get_if<稳定码>(&命.值);
        if(!引 || 命.次数<=0 || 命.次数>余)return 拒();
        余-=命.次数;
        域.push_back(*引);
    }
    if(余)return 拒();
    if(!n){
        读取结果 行域;
        if(!取保护(库_,读取请求{{读取项{宿主字段项{W,全域键_[0]}}}},行域,组,回) ||
           !核引用(行域.逐项.at(0),W,全域键_[0],文.类型根,回))return false;
        组.项.emplace_back(变化项{删除项{按码项{种类::字段,行域.逐项[0].front().编码}}});
    }
    if(std::find(域.begin(),域.end(),内容)==域.end()){
        域.push_back(内容);std::sort(域.begin(),域.end());
        端点 准{};
        if(!型.收发准确域(文.类型根,文.类型根,文.当前.所属特征概念,行[1].所属字段,W,0,0,域,准,组,回))return false;
    }
    return 参加挂接(行[1],内容,false,组,回);
}
}

namespace 海中鱼巣 {
// 类型、持有者和前态已经同根核实。只接受原管理合同中的确定枚举到不同确定枚举。
bool 重构_特征类::参加枚举变化(稳定码 F,稳定码 FT,std::int64_t 前,std::int64_t 后,变化组& 组,答& 回) const {
    auto 拒=[&](判 原因=判::损坏){回.状态=原因;return false;};
    if(F==稳定码{} || FT==稳定码{} || 前==后 || 组.前提.empty())return 拒(判::输入非法);
    std::vector<值史行> 行;
    if(!取值史(std::array{重构_特征身份{F}},行,组,回))return false;
    const auto& 字=行.at(0);
    const auto& 史=字.实;
    if(史.当前.特征.编码!=F || 史.当前.所属特征概念!=FT ||
       史.当前.当前值!=重构_准确值载体{前})return 拒(判::前提变化);
    if(!史.标准 || 字.标准字段==稳定码{} || 字.当前字段==稳定码{} ||
       史.历史.empty() || 史.历史.size()!=字.计数栏.size())return 拒();
    std::int64_t 最大{},标准次{},后次{};
    稳定码 栏{};
    std::set<std::int64_t> 见;
    for(std::size_t i=0;i<史.历史.size();++i){
        const auto& 项=史.历史[i];
        auto* 值=std::get_if<std::int64_t>(&项.值);
        if(!值 || 项.次数<=0 || !见.insert(*值).second)return 拒();
        if(项.次数>最大)最大=项.次数;
        if(*史.标准==项.值)标准次=项.次数;
        if(*值==后){栏=字.计数栏[i];后次=项.次数;}
    }
    if(!见.contains(前) || 标准次!=最大)return 拒();
    if(后次==INT64_MAX)return 拒(判::资源失败);
    if(!后次)追加首次历史(端点{F},直接值{后},组);
    else {
        if(栏==稳定码{})return 拒();
        组.项.emplace_back(变化项{改字段{栏,直接值{后次+1}}});
    }
    组.项.emplace_back(变化项{改字段{字.当前字段,直接值{后}}});
    if(后次+1>最大 && *史.标准!=重构_准确值载体{后})
        组.项.emplace_back(变化项{改字段{字.标准字段,直接值{后}}});
    return true;
}
}

namespace 海中鱼巣 {
bool 重构_特征类::取历史引用(稳定码 主,稳定码 FT,std::vector<稳定码>& 出,变化组& 组,答& 回) const {
    读取结果 读;
    读取请求 求{{读取项{邻接项{主,方向::出向,边类::父子,特征结构内部::持有角色}}}};
    std::map<稳定码,重构_特征身份> 属;
    if(!取保护(库_,求,读,组,回))return false;
    出.clear();
    if(读.逐项.at(0).empty())return true;
    if(!核持有组(主,读.逐项.at(0),属,组,回))return false;
    auto 位=属.find(FT);
    if(位==属.end())return true;
    std::vector<值史行> 行;
    if(!取值史(std::array{位->second},行,组,回))return false;
    const auto& 实=行.at(0).实;
    if(实.当前.持有者!=主 || 实.当前.所属特征概念!=FT){回.状态=判::引用冲突;return false;}
    for(const auto& 史:实.历史){
        const auto* 引=std::get_if<稳定码>(&史.值);
        if(!引 || *引==稳定码{} || std::find(出.begin(),出.end(),*引)!=出.end()){回.状态=判::损坏;return false;}
        出.push_back(*引);
    }
    return true;
}
}
