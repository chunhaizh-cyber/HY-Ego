#include "语言.表达材料.h"
#include "校验.语言文本.h"
#include <algorithm>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>

namespace 海中鱼巣 {
std::string_view 去横向间隔(std::string_view 文面) {
    const auto 首 = 文面.find_first_not_of(" \t");
    return 首 == std::string_view::npos ? std::string_view{} :
        文面.substr(首, 文面.find_last_not_of(" \t") - 首 + 1);
}

namespace {
using 表达组成 = 新语言表达组成种类;
using 表达槽定义表 = std::map<std::string,const 新语言表达模式槽位*,std::less<>>;

bool 核配对边界(std::string_view 文面, const std::optional<新表达槽配对边界>& 边界) {
    if (!边界) return true;
    const auto& [左,右] = *边界;
    if (左.empty() || 右.empty() || 左.starts_with(右) || 右.starts_with(左))
        throw std::logic_error("formal expression slot delimiter is invalid");
    std::size_t 深度 = 0, 位置 = 0;
    while (位置 < 文面.size()) {
        const auto 开始 = 文面.find(左,位置), 结束 = 文面.find(右,位置);
        if (开始 == std::string_view::npos && 结束 == std::string_view::npos) break;
        if (开始 < 结束) { ++深度; 位置 = 开始 + 左.size(); }
        else {
            if (深度 == 0) return false;
            --深度;
            位置 = 结束 + 右.size();
        }
    }
    return 深度 == 0;
}

表达槽定义表 读模式槽定义(const 新语言表达模式定义& 模式) {
    if (模式.组成项组.empty()) throw std::logic_error("formal expression pattern is empty");
    表达槽定义表 槽;
    for (const auto& 项 : 模式.槽位表) {
        if (!槽.emplace(项.字母,&项).second || 项.字母.empty())
            throw std::logic_error("formal expression slot definition is not unique");
    }
    for (const auto& 项 : 模式.组成项组) {
        const bool 正式词面=!项.词面.empty() && 严格语言文本(项.词面);
        if (项.种类 == 表达组成::固定词面 && 正式词面) continue;
        if (槽.contains(项.槽位字母) && (项.种类==表达组成::模式槽位
            || (项.种类==表达组成::词条约束槽位 && 正式词面))) continue;
        throw std::logic_error("formal expression component is invalid");
    }
    return 槽;
}

bool 语法角色出现符合(const 新语言表达模式信息& 正式, std::span<const 表达槽出现> 出现组,
    const std::set<std::string_view>& 缺失角色 = {}) {
    const auto& 模式=正式.定义;
    std::map<std::string,std::size_t> 次数;
    for (const auto& 出现 : 出现组) {
        const auto& 项=模式.组成项组.at(出现.模式项);
        const auto 映射=std::ranges::find(模式.映射组,项.槽位字母,&新语言槽位含义映射::槽位字母);
        if (映射==模式.映射组.end()) throw std::logic_error("formal grammar role mapping missing");
        if (出现.字节长度 || 缺失角色.contains(映射->含义角色局部编号))
            ++次数[映射->含义角色局部编号];
    }
    return std::ranges::all_of(正式.可执行语法,[&](const auto& 规则) {
        if (const auto* 序 = std::get_if<新语法角色先后约束>(&规则)) {
            const 表达槽出现* 前 = nullptr;
            const 表达槽出现* 后 = nullptr;
            for (const auto& 出现 : 出现组) {
                const auto& 槽 = 模式.组成项组.at(出现.模式项).槽位字母;
                const auto& 名 = std::ranges::find(模式.映射组,槽,&新语言槽位含义映射::槽位字母)->含义角色局部编号;
                if (名 == 序->前角色) {
                    if (前) return false;
                    前 = &出现;
                }
                if (名 == 序->后角色) {
                    if (后) return false;
                    后 = &出现;
                }
            }
            // 缺项观察保留零长度位置，完整匹配仍由必需槽及出现数核完备性。
            return 前 && 后 && 前->模式项 < 后->模式项 && 前->字节起点 <= 后->字节起点
                && 前->字节长度 <= 后->字节起点 - 前->字节起点;
        }
        const auto* 约束 = std::get_if<新语法角色出现数约束>(&规则);
        if (!约束) return true;
        const auto n=次数[约束->局部角色];
        return std::cmp_greater_equal(n,约束->最少) && std::cmp_less_equal(n,约束->最多);
    });
}

}

bool 有子项语法条件(const 新语言表达模式信息& 正式) {
    return std::ranges::any_of(正式.可执行语法, [](const auto& 规则) {
        return !std::holds_alternative<新语法角色出现数约束>(规则) && !std::holds_alternative<新语法角色先后约束>(规则);
    });
}

表达模式匹配结果 匹配正式表达模式(std::string_view 正文, const 新语言表达模式信息& 正式,
    bool 忽略横向间隔, std::stop_token 停止) {
    const auto& 模式=正式.定义;
    using S = 表达模式匹配状态;
    try {
        if (!严格语言文本(std::string(正文))) return {S::输入不合法};
        const auto 槽定义 = 读模式槽定义(模式);
        表达槽取材 已绑定;
        std::vector<表达槽出现> 出现组;
        const auto 按原文区间 = [](const 表达模式候选& 左, const 表达模式候选& 右) {
            return std::lexicographical_compare(左.出现组.begin(), 左.出现组.end(),
                右.出现组.begin(), 右.出现组.end(), [](const auto& a,const auto& b) {
                    return std::tie(a.模式项,a.字节起点,a.字节长度) < std::tie(b.模式项,b.字节起点,b.字节长度);
                });
        };
        std::set<表达模式候选,decltype(按原文区间)> 候选组(按原文区间);
        struct 匹配帧 final {
            std::string_view 余文;
            std::size_t 下一边界 = 0;
            bool 已尝试 = false;
            const std::string* 进入时绑定 = nullptr;
            bool 进入时记录出现 = false;
        };
        std::vector<匹配帧> 栈{{正文}};
        const auto 回退 = [&] {
            if (const auto* 槽 = 栈.back().进入时绑定) 已绑定.erase(*槽);
            if (栈.back().进入时记录出现) 出现组.pop_back();
            栈.pop_back();
        };
        while (!栈.empty()) {
            if (停止.stop_requested()) return {S::停止};
            auto& 帧 = 栈.back();
            const auto i = 栈.size()-1;
            auto 余文 = 帧.余文;
            if (i == 模式.组成项组.size()) {
                if ((忽略横向间隔 ? 去横向间隔(余文) : 余文).empty()) {
                    if (正式.可执行语法.size()!=模式.适用语法编号组.size()) return {S::语法未支持};
                    if (语法角色出现符合(正式,出现组)) 候选组.insert({已绑定,出现组});
                }
                回退();
                continue;
            }
            const auto& 项 = 模式.组成项组[i];
            if (项.种类 == 表达组成::固定词面 || 项.种类 == 表达组成::词条约束槽位) {
                if (帧.已尝试) { 回退(); continue; }
                帧.已尝试 = true;
                if (忽略横向间隔) {
                    const auto 起点 = 余文.find_first_not_of(" \t");
                    if (起点 == std::string_view::npos) continue;
                    余文.remove_prefix(起点);
                }
                if (!余文.starts_with(项.词面)) continue;
                auto 后文=余文.substr(项.词面.size());
                if (项.种类==表达组成::固定词面) {
                    栈.push_back({后文});
                } else {
                    const auto 材料=余文.substr(0,项.词面.size());
                    if (!核配对边界(材料,槽定义.at(项.槽位字母)->配对边界)) continue;
                    const auto [已知,新增]=已绑定.try_emplace(项.槽位字母,材料);
                    if (新增 || 已知->second==材料) {
                        const auto 字节起点=static_cast<std::size_t>(材料.data()-正文.data());
                        出现组.push_back({i,字节起点,材料.size()});
                        栈.push_back({后文,0,false,新增 ? &项.槽位字母 : nullptr,true});
                    }
                }
                continue;
            }

            std::size_t 边界 = std::string_view::npos;
            if (i+1 == 模式.组成项组.size()) {
                if (!帧.已尝试) 边界 = 余文.size();
                帧.已尝试 = true;
            } else if (const auto& 后项 = 模式.组成项组[i+1]; 后项.种类 == 表达组成::固定词面
                || 后项.种类 == 表达组成::词条约束槽位) {
                边界 = 余文.find(后项.词面, 帧.下一边界);
                if (边界 != std::string_view::npos) 帧.下一边界 = 边界+1;
            } else if (帧.下一边界 <= 余文.size()) {
                边界 = 帧.下一边界++;
                if (边界 != 余文.size() && (static_cast<unsigned char>(余文[边界]) & 0xc0u) == 0x80u)
                    continue;
            }
            if (边界 == std::string_view::npos) { 回退(); continue; }

            auto 材料 = 余文.substr(0,边界);
            if (忽略横向间隔) {
                const auto 修剪 = 去横向间隔(材料);
                材料 = 修剪.empty() ? 材料.substr(材料.size()) : 修剪;
            }
            const auto& 定义 = *槽定义.at(项.槽位字母);
            if ((材料.empty() && !定义.可选) || !核配对边界(材料, 定义.配对边界)) continue;
            const auto [已知,新增] = 已绑定.try_emplace(项.槽位字母,材料);
            if (新增 || 已知->second == 材料) {
                const auto 字节起点 = 正文.empty() ? 0 : static_cast<std::size_t>(材料.data() - 正文.data());
                出现组.push_back({i,字节起点,材料.size()});
                栈.push_back({余文.substr(边界),0,false,新增 ? &项.槽位字母 : nullptr,true});
            }
        }
        表达模式匹配结果 结果;
        结果.候选组.reserve(候选组.size());
        while (!候选组.empty())
            结果.候选组.push_back(std::move(候选组.extract(候选组.begin()).value()));
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}

表达模式匹配结果 匹配正式表达缺项(std::string_view 正文, const 新语言表达模式信息& 正式,
    std::span<const 新语言结构含义角色> 角色组, bool 忽略横向间隔, std::stop_token 停止) {
    using S = 表达模式匹配状态;
    try {
        if (正式.可执行语法.size() != 正式.定义.适用语法编号组.size()
            || 有子项语法条件(正式)) return {S::语法未支持};
        auto 观察模式 = 正式;
        auto& 定义 = 观察模式.定义;
        std::set<std::string_view> 必需文面角色;
        for (auto& 槽 : 定义.槽位表) {
            const auto 映射 = std::ranges::find(定义.映射组, 槽.字母, &新语言槽位含义映射::槽位字母);
            if (映射 == 定义.映射组.end()) throw std::logic_error("formal observation slot lacks mapping");
            const auto 角色 = std::ranges::find(角色组, 映射->含义角色局部编号, &新语言结构含义角色::局部编号);
            if (角色 == 角色组.end()) throw std::logic_error("formal observation role missing");
            if (!槽.可选 && !角色->可选) 必需文面角色.insert(角色->局部编号);
        }
        for (auto& 槽 : 定义.槽位表) {
            const auto 映射 = std::ranges::find(定义.映射组, 槽.字母, &新语言槽位含义映射::槽位字母);
            if (必需文面角色.contains(映射->含义角色局部编号)) 槽.可选 = true;
        }
        for (auto& 规则 : 观察模式.可执行语法) {
            if (std::holds_alternative<新语法角色先后约束>(规则)) continue;
            auto& 约束 = std::get<新语法角色出现数约束>(规则);
            if (必需文面角色.contains(约束.局部角色)) 约束.最少 = 0;
        }
        auto 结果 = 匹配正式表达模式(正文, 观察模式, 忽略横向间隔, 停止);
        if (结果.状态 != S::已完成) return 结果;
        std::erase_if(结果.候选组, [&](const auto& 候选) {
            const auto 材料 = 绑定正式模式局部角色(正式.定义, 候选.材料);
            if (!材料) return true;
            std::set<std::string_view> 缺项;
            bool 有必需材料 = false;
            for (const auto& 角色 : 必需文面角色) {
                const auto 项 = 材料->find(角色);
                if (项 != 材料->end() && !项->second.empty()) 有必需材料 = true;
                else 缺项.insert(角色);
            }
            // 复核模式允许的角色次数，缺项的原文区间仍保持零长度。
            return !有必需材料 || 缺项.empty() || !语法角色出现符合(正式, 候选.出现组, 缺项);
        });
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}

std::optional<std::string> 成文正式模式文面(const 新语言表达模式信息& 正式, const 表达槽取材& 材料,
    std::vector<表达槽出现>* 实际出现) {
    const auto& 模式=正式.定义;
    if (正式.可执行语法.size()!=模式.适用语法编号组.size()) return {};
    const auto 槽定义 = 读模式槽定义(模式);
    for (const auto& [槽, 值] : 材料)
        if (!槽定义.contains(槽) || !严格语言文本(std::string(值))
            || !核配对边界(值, 槽定义.at(槽)->配对边界)) return {};
    std::string 正文;
    std::vector<表达槽出现> 出现组;
    for (std::size_t i=0; i<模式.组成项组.size(); ++i) {
        const auto& 项=模式.组成项组[i];
        if (项.种类 == 表达组成::固定词面) 正文.append(项.词面);
        else {
            const auto 槽 = 材料.find(项.槽位字母);
            if (项.种类==表达组成::词条约束槽位 && (槽==材料.end() || 槽->second!=项.词面)) return {};
            if ((槽 == 材料.end() || 槽->second.empty()) && !槽定义.at(项.槽位字母)->可选) return {};
            if (槽 != 材料.end()) {
                出现组.push_back({i,正文.size(),槽->second.size()});
                正文.append(槽->second);
            }
        }
    }
    if (!语法角色出现符合(正式,出现组)) return {};
    if (实际出现) *实际出现 = std::move(出现组);
    return 正文;
}

std::optional<std::string> 按正式表达模式成文(const 新语言表达模式信息& 正式, const 表达槽取材& 材料) {
    if (有子项语法条件(正式)) return {};
    return 成文正式模式文面(正式,材料);
}

std::optional<表达槽取材> 绑定正式模式局部角色(const 新语言表达模式定义& 模式, const 表达槽取材& 材料) {
    表达槽取材 角色材料;
    for (const auto& [槽, 字面] : 材料) {
        const auto 映射 = std::ranges::find(模式.映射组, 槽, &新语言槽位含义映射::槽位字母);
        if (映射 == 模式.映射组.end()) throw std::logic_error("formal expression slot mapping missing");
        const auto [位置, 新增] = 角色材料.try_emplace(映射->含义角色局部编号, 字面);
        if (!新增 && 位置->second != 字面) return {};
    }
    return 角色材料;
}
} // namespace 海中鱼巣
