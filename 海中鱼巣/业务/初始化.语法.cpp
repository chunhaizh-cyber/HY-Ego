#include "初始化.语法.h"
#include <charconv>
#include <set>
#include <sstream>

namespace 海中鱼巣 {
using namespace 定键内部;
重构_语法签发结果 重构_语法初始化::签发中文基础组(const 重构_语言类& 语言, 重构_材料身份 原文) noexcept {
    return 受理<重构_语法签发结果>([&](重构_语法签发结果& 回) {
        auto 中=语言.按登记键查询("zh-CN");
        if (!中.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(中)); return; }
        auto 文=语言.材料_.获取材料(原文);
        if (!文.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(文)); return; }
        回.状态=判::输入非法;
        回.步骤=步::核验;
        if (文.信息->用途!=重构_条款::接入原文 || 文.信息->来源.文档!="最小语言知识种子" ||
            文.信息->原文.find('\0')!=std::string::npos) return;
        重构_规则组 组;
        组.归属_=&语言;
        组.语种_=中.信息->身份;
        组.原文_=原文;
        using 类=重构_语法种类;
        std::map<std::string,类> 已见;
        std::set<std::array<std::string,4>> 计量;
        std::istringstream 流(文.信息->原文);
        bool 结束=false;
        std::size_t 总数{};
        for (std::string 行;std::getline(流,行);) {
            if (++回.当前行==1 && 行.starts_with("\xEF\xBB\xBF")) 行.erase(0,3);
            std::istringstream 字(行);
            std::string 令,余;
            if (!(字>>令)) continue;
            if (令=="语法种子组") {
                std::string 数;
                if (!组.版本_.empty() || !(字>>组.版本_>>数) || 字>>余) return;
                auto 尾=数.data()+数.size();
                auto 解=std::from_chars(数.data(),尾,总数);
                if (解.ec!=std::errc{} || 解.ptr!=尾 || !总数) return;
                continue;
            }
            if (令=="语法种子结束") {
                if (组.版本_.empty() || 结束 || 字>>余) return;
                结束=true;
                continue;
            }
            if (组.版本_.empty() || 结束) continue;
            if (令=="概念单选") {
                std::string a,b,c;
                if (!(字>>a>>b>>c)) return;
                continue;
            }
            if (令=="计量用名") {
                std::array<std::string,4> 名;
                for (auto& 项 : 名) if (!(字>>项)) return;
                std::string 形;
                if ((字>>形 && (形!="离散个体" || 字>>余)) || !已见.contains(名[0]) ||
                    已见.at(名[0])!=类::一致 || !计量.insert(名).second) return;
                continue;
            }
            重构_规则声明 项;
            auto& 定=项.定义;
            std::string 类名;
            if (令!="语法" || !(字>>定.编号>>类名>>定.条件>>定.结果文本) || 字>>余) return;
            if (类名=="语序") 定.种类=类::语序;
            else if (类名=="形态") 定.种类=类::形态;
            else if (类名=="一致") 定.种类=类::一致;
            else return;
            if (!已见.emplace(定.编号,定.种类).second) { 回.状态=判::重复; return; }
            项.来源行=回.当前行;
            组.项_.push_back(std::move(项));
        }
        if (流.bad() || !结束 || 总数!=组.项_.size()) { 回.状态=判::材料缺失; return; }
        回.声明=std::move(组);
        回.状态=判::就绪;
        回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣
