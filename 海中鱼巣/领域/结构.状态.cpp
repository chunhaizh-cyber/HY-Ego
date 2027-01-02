#include "结构.颜色参与.h"
#include "结构.方法登记.h"
#include "结构.不可变材料.h"
#include "结构.场景.h"
#include <set>
#include <algorithm>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
using 特征结构内部::提取准确值;
using 特征结构内部::持有角色;
namespace {
constexpr std::array<const char*, 7> 标记{类型标记, "HY-Ego/4212/状态节点类型/v1",
    "HY-Ego/4212/实例特征字段/v1", "HY-Ego/4212/固定值字段/v1",
    "HY-Ego/4212/实例绝对UTC纳秒/v1", "HY-Ego/4212/首次形成UTC纳秒/v1", "HY-Ego/4212/引用计数字段/v1"};
}

答 重构_状态类::初始化(重构_引导方式 方式) noexcept {
    就绪_ = false;
    return 受理<答>([&](答& 回) {
        if (&库_ != &场景_.库_) { 回.状态 = 判::输入非法; return; }
        if (!场景_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (!初始化键(库_, 方式, 标记, 键_, 回)) return;
        if (!场景_.同类型标记(键_[0])) { 失败(回, 判::前提变化); return; }
        就绪_ = true;
    });
}

重构_固定结果 重构_状态类::读取固定投影(重构_状态身份 身份) const noexcept {
    return 受理<重构_固定结果>([&](重构_固定结果& 回) {
        重构_固定投影 实{};
        if (!读取固定组({&身份, 1}, {&实, 1}, 回)) return;
        回.信息 = 实;
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_状态类::读取固定组(std::span<const 重构_状态身份> 身份组,
    std::span<重构_固定投影> 输出, 答& 回, 变化组* 保护) const {
    if (!就绪_ || !场景_.就绪_) { 回.状态 = 判::未初始化; return false; }
    if (身份组.empty() || 输出.size() != 身份组.size()) { 回.状态 = 判::输入非法; return false; }
    回.步骤 = 步::定位;
    读取请求 求;
    const auto& 列表键 = 场景_.状态列表键();
    for (const auto& 身份 : 身份组) {
        const auto& 点 = 身份.编码;
        if (点 == 稳定码{}) { 回.状态 = 判::输入非法; return false; }
        求.项.push_back(读取项{按码项{种类::节点, 点}});
        求.项.push_back(读取项{宿主字段项{点, 键_[0]}});
        for (std::size_t i = 2; i < 键_.size(); ++i) 求.项.push_back(读取项{宿主字段项{点, 键_[i]}});
        求.项.push_back(读取项{目标引用项{点, 列表键}});
    }
    读取结果 全;
    if (!(保护 ? 取保护(库_, 求, 全, *保护, 回) : 取(库_, 求, 全, 回))) return false;
    回.步骤 = 步::核验;
    读取结果 读;
    读.逐项.resize(键_.size()+1);
    std::size_t 位 = 0, 序 = 0;
    for (const auto& 身份 : 身份组) {
        const auto& 点 = 身份.编码;
        for (auto& 项 : 读.逐项) 项 = std::move(全.逐项.at(位++));
        if (!核类型(读, 点, 键_[0], 键_[1], 回)) return false;
        auto* 字 = 单字段(读.逐项[2], 点, 键_[2], 回);
        if (!字) return false;
        auto* 特征 = std::get_if<稳定码>(&字->内容);
        if (!特征 || *特征 == 稳定码{} || *特征 == 点) { 回.状态 = 判::损坏; return false; }
        重构_固定投影 实{};
        实.状态 = 身份;
        实.特征 = {*特征};
        if (!提取准确值(读.逐项[3], 点, 键_[3], 实.固定值, 回)) return false;
        auto 取数 = [&](std::size_t i, std::int64_t& 数) {
            auto* 字段 = 单字段(读.逐项[i], 点, 键_[i], 回);
            if (!字段) return false;
            auto* 直 = std::get_if<直接值>(&字段->内容);
            auto* 值 = 直 ? std::get_if<std::int64_t>(直) : nullptr;
            if (!值 || *值 < 0) { 回.状态 = 判::损坏; return false; }
            数 = *值;
            return true;
        };
        if (!取数(4, 实.实例绝对UTC纳秒) || !取数(5, 实.首次形成UTC纳秒) || !取数(6, 实.引用计数)) return false;
        const auto& 组 = 读.逐项.back();
        if (组.size() != 1) { 回.状态 = 组.empty() ? 判::材料缺失 : 判::重复; return false; }
        auto* 挂 = 组[0].全项 ? std::get_if<字段关系>(&*组[0].全项) : nullptr;
        if (!挂 || 挂->宿主 == 稳定码{} || 挂->宿主 == 点 || 挂->键 != 列表键 || 挂->内容 != 字段内容{点}
            || 挂->编码 != 组[0].编码 || 挂->编码 == 稳定码{} || 实.引用计数 < 1) {
            回.状态 = 判::损坏;
            return false;
        }
        实.发生场景 = 挂->宿主;
        实.挂接 = 挂->编码;
        输出[序++] = 实;
    }
    return true;
}

void 重构_状态类::参加首次(端点 根, 端点 特征, 端点 值, std::int64_t 时, 变化组& 组) const {
    参加固定态(根, 特征, 值, 时, 组);
}

void 重构_状态类::参加数值首态(端点 根, 端点 特征, std::int64_t 值,
    std::int64_t 时, 变化组& 组) const {
    本片位置 本{组.项.size()};
    组.项.push_back(变化项{新节点{端点{特征}, 9410}});
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
    组.项.push_back(变化项{新字段{本, 键_[2], 端点{特征}}});
    组.项.push_back(变化项{新字段{本, 键_[3], 直接值{值}}});
    for (auto i : {4,5,6}) 组.项.push_back(变化项{新字段{本, 键_[i], 直接值{i == 6 ? 1 : 时}}});
    场景_.参加状态(根, 本, 组);
}

void 重构_状态类::参加固定态(端点 根, 端点 特征, std::optional<端点> 值,
    std::int64_t 时, 变化组& 组, std::int64_t 引用) const {
    auto 本 = 准备固定态(特征, 值, 时, 组, 引用);
    场景_.参加状态(根, 本, 组);
}

本片位置 重构_状态类::准备固定态(端点 特征, std::optional<端点> 值,
    std::int64_t 时, 变化组& 组, std::int64_t 引用) const {
    本片位置 本{组.项.size()};
    组.项.push_back(变化项{新节点{端点{特征}, 9410}});
    组.项.push_back(变化项{新字段{本, 键_[0], 端点{键_[1]}}});
    组.项.push_back(变化项{新字段{本, 键_[2], 端点{特征}}});
    if (值) 组.项.push_back(变化项{新字段{本, 键_[3], 端点{*值}}});
    for (auto i : {4,5,6}) 组.项.push_back(变化项{新字段{本, 键_[i], 直接值{i == 6 ? 引用 : 时}}});
    return 本;
}

bool 重构_状态类::取直属状态(稳定码 特征, std::vector<重构_固定投影>& 状态组, 变化组& 组, 答& 回) const {
    if (!就绪_ || !场景_.就绪_) { 回.状态 = 判::未初始化; return false; }
    读取请求 求;
    求.项 = {读取项{邻接项{特征, 方向::出向, 边类::父子, 9410}}};
    读取结果 读;
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    std::map<稳定码, 稳定码> 父边;
    for (const auto& 项 : 读.逐项.front()) {
        auto* 边 = 项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
        if (!边 || 边->编码 != 项.编码 || 边->编码 == 稳定码{} || 边->源 != 特征
            || 边->角色 != 9410 || 边->类型 != 边类::父子 || 边->目标 == 稳定码{} || 边->目标 == 特征
            || !父边.emplace(边->目标, 边->编码).second) { 回.状态 = 判::损坏; return false; }
    }
    状态组.resize(父边.size());
    if (父边.empty()) return true;
    求.项.clear();
    std::vector<重构_状态身份> 身份;
    for (const auto& [点, 边] : 父边) {
        身份.push_back({点});
        求.项.push_back(读取项{邻接项{点, 方向::入向, 边类::父子}});
    }
    if (!取保护(库_, 求, 读, 组, 回)) return false;
    for (std::size_t i = 0; i < 身份.size(); ++i) {
        auto* 边 = 条文内部::取边(读.逐项[i], 回);
        if (!边) return false;
        const auto 点 = 身份[i].编码;
        if (边->编码 != 父边.at(点) || 边->源 != 特征 || 边->目标 != 点 || 边->角色 != 9410
            || 边->类型 != 边类::父子) { 回.状态 = 判::前提变化; return false; }
    }
    if (!读取固定组(身份, 状态组, 回, &组)) return false;
    for (const auto& 项 : 状态组) {
        if (项.特征.编码 != 特征 || 项.实例绝对UTC纳秒 <= 0 || 项.首次形成UTC纳秒 <= 0) {
            回.状态 = 判::损坏; return false;
        }
    }
    return true;
}

重构_值史状态组结果 重构_状态类::读取值史状态组(const 重构_特征类& 特征, const 重构_特征概念类& 类型,
    const 重构_特征值类& 材料, std::span<const 重构_特征身份> 身份) const noexcept {
    return 受理<重构_值史状态组结果>([&](重构_值史状态组结果& 回) {
        if (!就绪_ || !场景_.就绪_) { 回.状态 = 判::未初始化; return; }
        if (&库_ != &特征.库_) { 回.状态 = 判::输入非法; return; }
        变化组 组;
        std::vector<重构_值史投影> 值史;
        if (!特征.核值史组(类型, 材料, 身份, 值史, 组, 回)) return;
        std::vector<重构_值史状态> 输出;
        输出.reserve(值史.size());
        for (auto& 实 : 值史) {
            auto& 行 = 输出.emplace_back();
            if (!取直属状态(实.当前.特征.编码, 行.状态组, 组, 回)) return;
            std::set<重构_准确值载体> 值集;
            for (const auto& 命 : 实.历史) 值集.insert(命.值);
            for (const auto& 态 : 行.状态组) {
                if (态.固定值 && !值集.contains(*态.固定值)) { 回.状态 = 判::损坏; return; }
            }
            行.值史 = std::move(实);
        }
        if (!输出.empty() && !同根复核(库_, 组, 回)) return;
        回.信息.emplace(std::move(输出));
        回.状态 = 判::已读;
        回.步骤 = 步::交付;
    });
}

bool 重构_状态类::增引原态(重构_变化参与& 事, 稳定码 号, std::int64_t 应引) const {
    读取结果 读;
    if (!事.取字段(号, {键_[6]}, 读) || !事.等(读, 0, 号, 键_[6], 应引)) return false;
    if (应引 == INT64_MAX) return 事.拒(判::范围未开放);
    事.改(读.逐项[0][0].编码, 直接值{应引+1});
    return true;
}

bool 重构_状态类::参加颜色(重构_颜色参与& 事) const {
    if (!就绪_ || &库_ != &事.库) return 事.拒(判::未初始化);
    auto& 旧 = 事.旧;
    if (!事.新建) {
        if (!取直属状态(旧.特征.编码, 旧.状态组, 事.组, 事.回)) return false;
        if (旧.状态组.empty() || 旧.状态组.size() < 旧.历史.size()) return 事.拒();
        std::sort(旧.状态组.begin(), 旧.状态组.end(), [](const auto& 甲, const auto& 乙) {
            return 甲.实例绝对UTC纳秒 < 乙.实例绝对UTC纳秒;
        });
        std::map<稳定码,std::int64_t> 余;
        for (auto& 项 : 旧.历史) 余.emplace(项.值.编码,项.次数);
        for (std::size_t i=0; i<旧.状态组.size(); ++i) {
            auto& 实 = 旧.状态组[i];
            // 场景持有一次，每个相邻动态各引用一次。
            const auto 应引 = 1 + (i>0) + (i+1<旧.状态组.size());
            if (实.特征.编码 != 旧.特征.编码 || 实.发生场景 != 事.场 || 实.首次形成UTC纳秒 != 实.实例绝对UTC纳秒
                || 实.引用计数 != 应引 || !实.固定值) return 事.拒();
            auto* 值 = std::get_if<稳定码>(&*实.固定值);
            if (!值 || !余.contains(*值) || --余.at(*值)<0) return 事.拒();
        }
        auto& 前 = 旧.状态组.back();
        if (前.固定值 != 重构_准确值载体{旧.当前.编码}) return 事.拒();
        if (事.改变) {
            if (事.时间 <= 前.实例绝对UTC纳秒) return 事.拒(判::前提变化);
            if (!增引原态(事, 前.状态.编码, 前.引用计数)) return false;
        }
    }
    if (!事.改变) return true;
    auto 本 = 事.建(事.特征, 9410);
    事.后态 = 本;
    事.加(本, 键_[0], 键_[1]);
    事.加(本, 键_[2], 事.特征);
    事.加(本, 键_[3], 事.输入->编码);
    for (auto i : {4,5}) 事.记(本, 键_[i], 事.时间);
    事.记(本, 键_[6], 事.新建 ? 1 : 2);
    return true;
}

bool 重构_状态类::签发连接(重构_规范连接 选, 重构_连接签名& 出, 变化组& 组, 答& 回) const {
    using 位 = 重构_关系参数位;
    using 类 = 重构_关系参数类;
    using 向 = 重构_关系方向;
    if (!就绪_) { 回.状态 = 判::未初始化; return false; }
    if (选.所有者 != 重构_关系所有者::状态 || 选.选择器 < 1 || 选.选择器 > 1) {
        回.状态 = 判::输入非法; return false;
    }
    读取请求 求;
    读取结果 读;
    求.项 = {标记项(标记[1]), 标记项(标记[2])};
    if (!取保护(库_, 求, 读, 组, 回) || !正确标记(读.逐项[0], 标记[1], 键_[1], 回)
        || !正确标记(读.逐项[1], 标记[2], 键_[2], 回)) return false;
    constexpr std::array<const char*,1> 名{"HY-Ego/4110/实例特征节点类型/v1"};
    std::array<稳定码,1> 类码{};
    if (!初始化键(库_, 重构_引导方式::原库重开, 名, 类码, 回)) return false;
    求.项 = {标记项(名[0])};
    if (!取保护(库_, 求, 读, 组, 回) || !正确标记(读.逐项[0], 名[0], 类码[0], 回)) return false;
    出 = {选, "4212/读取固定投影", 键_[2], 重构_连接约束::固定态唯一特征,
        {{位::固定态, 类::状态, 向::源, 键_[1]}, {位::原特征, 类::实例特征, 向::目标, 类码[0]}}};
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_状态类::参加方法(重构_治理参与& 事) const {
    if(!就绪_ || &库_!=&事.库)return 事.拒(判::未初始化);
    if(事.建){
        const auto 时=条文内部::创建时间();
        if(时<=0)return 事.拒(判::资源失败);
        for(std::size_t i=0;i<3;++i){
            auto& 点=事.状态[i];
            if(!事.子(事.特征[i],9410,点) || !事.字(点,键_[0],端点{键_[1]})
                || !事.字(点,键_[2],事.特征[i]) || !事.字(点,键_[3],直接值{事.初值[i]})
                || !事.字(点,键_[5],直接值{时}) || !事.字(点,键_[6],直接值{std::int64_t{1}})
                || !事.字(点,键_[4],直接值{时}) || !事.字(事.场景,场景_.状态列表键(),点))return false;
        }
        return true;
    }
    const auto 场=std::get<稳定码>(事.场景);
    std::int64_t 首时{};
    for(std::size_t i=0;i<事.实况.各项.size();++i){
        auto& 行=事.实况.各项[i];
        auto& 列=行.状态组;
        if(!取直属状态(std::get<稳定码>(事.特征[i]),列,事.组,事.回))return false;
        // 4212 允许清理未受保护状态，当前值只取原 F。留存状态仍须逐项核同一场景及历史。
        std::set<重构_准确值载体> 值集;
        for(auto& 命:行.值史.历史)值集.insert(命.值);
        std::sort(列.begin(),列.end(),[](const auto& 甲,const auto& 乙){
            return 甲.实例绝对UTC纳秒<乙.实例绝对UTC纳秒;
        });
        std::int64_t 上次{};
        for(auto& 实:列){
            if(实.发生场景!=场 || !实.固定值 || !值集.contains(*实.固定值) ||
                实.实例绝对UTC纳秒<=上次)return 事.拒();
            上次=实.实例绝对UTC纳秒;
        }
        if(列.size()!=1){事.符合首态=false;continue;}
        const auto& 首=列.front();
        if(!i)首时=首.实例绝对UTC纳秒;
        事.符合首态=事.符合首态 && 首.实例绝对UTC纳秒==首时 && 首.首次形成UTC纳秒==首时 &&
            首.引用计数==1 && 首.固定值==重构_准确值载体{事.初值[i]};
    }
    return true;
}
bool 重构_状态类::追加引用状态(稳定码 场, 稳定码 特征, 稳定码 原, 稳定码 新, std::int64_t 时,
    重构_固定投影& 前, std::size_t& 位, 变化组& 组, 答& 回) const {
    std::vector<重构_固定投影> 全;
    if (!取直属状态(特征, 全, 组, 回)) return false;
    std::set<std::int64_t> 时序;
    for (const auto& 项 : 全) {
        if (项.发生场景 != 场 || !时序.insert(项.实例绝对UTC纳秒).second) { 回.状态 = 判::损坏; return false; }
        if (项.实例绝对UTC纳秒 > 前.实例绝对UTC纳秒) 前 = 项;
    }
    if (时 <= 前.实例绝对UTC纳秒) { 回.状态 = 判::前提变化; return false; }
    const bool 换 = 原 != 稳定码{} && 新 != 稳定码{};
    if (原 != 稳定码{} ? 前.固定值 != 重构_准确值载体{原} : 前.固定值.has_value()) {
        回.状态 = 判::前提变化; return false;
    }
    if (换) {
        if (前.引用计数 == INT64_MAX) { 回.状态 = 判::资源失败; return false; }
        读取请求 求;
        求.项 = {读取项{宿主字段项{前.状态.编码, 键_[6]}}};
        读取结果 读;
        if (!取保护(库_, 求, 读, 组, 回)) return false;
        auto* 数 = 单字段(读.逐项[0], 前.状态.编码, 键_[6], 回);
        if (!数) return false;
        if (数->内容 != 字段内容{直接值{前.引用计数}}) { 回.状态 = 判::前提变化; return false; }
        组.项.emplace_back(变化项{改字段{数->编码, 直接值{前.引用计数 + 1}}});
    }
    位 = 组.项.size();
    std::optional<稳定码> 值;
    if (新 != 稳定码{}) 值 = 新;
    准备固定态(特征, 值, 时, 组, 换 ? 2 : 1);
    return true;
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 重构_状态类::追加队列态(const 重构_固定投影& 前,写入内容 值,std::int64_t 时,
    本片位置& 后,变化组& 组,答& 回) const {
    if(!准备队列态(前,std::move(值),时,后,组,回))return false;
    场景_.参加状态(前.发生场景,后,组);
    return true;
}

bool 重构_状态类::调整续接计数(const 重构_固定投影& 前,std::int64_t 差,变化组& 组,答& 回) const {
    if((差!=1 && 差!=-1) || (差<0 && 前.引用计数<2)){回.状态=判::引用冲突;return false;}
    if(差>0 && 前.引用计数==INT64_MAX){回.状态=判::资源失败;return false;}
    const auto 原=前.状态.编码;
    读取结果 读;
    if(!取保护(库_,读取请求{{读取项{宿主字段项{原,键_[6]}}}},读,组,回))return false;
    auto* 数=单字段(读.逐项.at(0),原,键_[6],回);
    if(!数)return false;
    if(数->内容!=字段内容{直接值{前.引用计数}}){回.状态=判::前提变化;return false;}
    组.项.emplace_back(变化项{改字段{数->编码,直接值{前.引用计数+差}}});
    return true;
}
bool 重构_状态类::准备队列态(const 重构_固定投影& 前,写入内容 值,std::int64_t 时,
    本片位置& 后,变化组& 组,答& 回) const {
    if(!前.固定值 || 时<=前.实例绝对UTC纳秒){回.状态=判::引用冲突;return false;}
    if(!调整续接计数(前,1,组,回))return false;
    后=本片位置{组.项.size()};
    auto F=前.特征.编码;
    组.项.emplace_back(变化项{新节点{端点{F},9410}});
    组.项.emplace_back(变化项{新字段{后,键_[0],端点{键_[1]}}});
    组.项.emplace_back(变化项{新字段{后,键_[2],端点{F}}});
    组.项.emplace_back(变化项{新字段{后,键_[3],值}});
    for(auto i:{4,5,6})组.项.emplace_back(变化项{新字段{后,键_[i],直接值{i==6 ? 2 : 时}}});
    return true;
}
}

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
读取项 重构_状态类::状态类型范围() const { return 标记项(标记[1]); }

bool 重构_状态类::核状态类型(const std::vector<命中>& 行,稳定码& 域,答& 回) const {
    if(!正确标记(行,标记[1],键_[1],回))return false;
    域=键_[1];
    return true;
}
}
